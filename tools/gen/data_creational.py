# -*- coding: utf-8 -*-
"""创建型 5 模式 × 7 实现单元的领域代码片段（由 gen_all.py 注入模板）。
每个片段须在其命名空间内定义 `inline std::string demo()`。
"""

def p(**kw):
    return kw

PATTERNS = [
p(id="singleton", name="Singleton", group="creational",
  intent="保证一个类仅有一个实例，并提供一个访问它的全局点",
  when=["全局唯一的配置/日志/连接池", "实例化代价高且需共享状态"],
  avoid=["需要多实例或可测试性优先", "分布式/多进程场景（进程内单例不成立）"],
  roles=["Singleton(Config)"], topic="进程内配置中心", expect="singleton",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
class Config {
public:
  static Config& instance() { static Config c; return c; }
  Config(const Config&) = delete; Config& operator=(const Config&) = delete;
  void set(std::string k, std::string v) { data_[std::move(k)] = std::move(v); }
  std::string get(std::string_view k) const {
    auto it = data_.find(std::string(k)); return it == data_.end() ? "?" : it->second; }
private:
  Config() = default;
  std::map<std::string, std::string> data_;
};
inline std::string demo() {
  auto& a = Config::instance(); auto& b = Config::instance();
  a.set("mode", "singleton");
  return "classic singleton same=" + std::string(&a == &b ? "yes" : "no") + " mode=" + b.get("mode");
}''',
  concepts=r'''
template <class T>
concept SingletonLike = requires(T& t, std::string_view k) {
  { t.set(std::string(k), std::string(k)) } -> std::same_as<void>;
  { t.get(k) } -> std::convertible_to<std::string>;
};
template <SingletonLike T> struct InstanceOf { static T& get() { static T t; return t; } };
struct Registry {
  void set(std::string k, std::string v) { m_[std::move(k)] = std::move(v); }
  std::string get(std::string_view k) const { auto i = m_.find(std::string(k)); return i == m_.end() ? "?" : i->second; }
  std::map<std::string, std::string> m_;
};
static_assert(SingletonLike<Registry>);
inline std::string demo() {
  InstanceOf<Registry>::get().set("mode", "concepts");
  return "concepts singleton mode=" + InstanceOf<Registry>::get().get("mode");
}''',
  crtp=r'''
template <class Derived> struct SingletonBase {
  static Derived& instance() { static Derived d; return d; }
  SingletonBase(const SingletonBase&) = delete;
protected: SingletonBase() = default;
};
struct Registry : SingletonBase<Registry> {
  void put(std::string v) { value_ = std::move(v); }
  std::string value() const { return value_; }
  std::string value_ = "crtp";
};
inline std::string demo() {
  auto& r = Registry::instance();
  return "crtp singleton value=" + r.value() + " same=" + (&r == &SingletonBase<Registry>::instance() ? "yes" : "no");
}''',
  ranges=r'''
struct Registry {
  std::vector<std::pair<std::string, std::string>> items{{"mode", "ranges"}, {"tier", "23"}};
  static Registry& instance() { static Registry r; return r; }
};
inline std::string demo() {
  auto& r = Registry::instance();
  std::string out = "ranges singleton";
  auto keys = r.items | std::views::transform([](auto& kv) { return kv.first; });
  for (auto&& k : keys) out += " " + std::string(k);
  return out;
}''',
  modules=r'''
inline std::string demo() {
  // 命名模块内同样可持有函数局部静态实例
  static int hits = 0;
  return "modules singleton hits=" + std::to_string(++hits);
}''',
  coroutine=r'''
cpp23p::compat::generator<std::string> config_stream() {
  co_yield "mode=coroutine";
  co_yield "tier=23";
}
inline std::string demo() {
  static auto& src = *new std::vector<std::string>{};  // 单例式惰性数据源
  for (auto&& s : config_stream()) src.push_back(s);
  return "coroutine singleton items=" + std::to_string(src.size());
}''',
  value_semantics=r'''
struct ConfigSnapshot {
  std::map<std::string, std::string> data;
  cpp23p::compat::expected<std::string, std::string> get(std::string_view k) const {
    auto i = data.find(std::string(k));
    if (i == data.end()) return cpp23p::compat::unexpected<std::string>("missing key");
    return i->second;
  }
};
inline std::string demo() {
  const ConfigSnapshot snap{{{"mode", "value"}}};  // 不可变值替代全局可变单例
  auto v = snap.get("mode");
  return "value_semantics singleton mode=" + (v ? *v : v.error());
}'''),

p(id="factory_method", name="Factory Method", group="creational",
  intent="定义创建对象的接口，让子类决定实例化哪一个类",
  when=["产品族已知但运行时定具体类型", "把 new 与业务逻辑解耦"],
  avoid=["只有一种产品且不会扩展", "创建逻辑简单到一行 lambda 即够"],
  roles=["Creator", "ConcreteCreator", "Product", "ConcreteProduct"], topic="跨平台对话框按钮", expect="factory",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Button { virtual ~Button() = default; virtual std::string render() const = 0; };
struct WinButton : Button { std::string render() const override { return "win-button"; } };
struct MacButton : Button { std::string render() const override { return "mac-button"; } };
struct Dialog {
  virtual ~Dialog() = default;
  virtual std::unique_ptr<Button> create_button() const = 0;
  std::string render() const { return create_button()->render(); }
};
struct WinDialog : Dialog { std::unique_ptr<Button> create_button() const override { return std::make_unique<WinButton>(); } };
struct MacDialog : Dialog { std::unique_ptr<Button> create_button() const override { return std::make_unique<MacButton>(); } };
inline std::string demo() {
  WinDialog w; MacDialog m;
  return "classic factory_method " + w.render() + " " + m.render();
}''',
  concepts=r'''
template <class T> concept ButtonLike = requires(const T& t) { { t.render() } -> std::convertible_to<std::string>; };
template <class F> struct Dialog {
  F make;
  std::string render() const {
    static_assert(ButtonLike<decltype(make())>);
    return make().render();
  }
};
struct WinButton { std::string render() const { return "win"; } };
struct MacButton { std::string render() const { return "mac"; } };
struct WinMaker { WinButton operator()() const { return {}; } };
inline std::string demo() {
  Dialog<WinMaker> d{WinMaker{}};
  static_assert(ButtonLike<MacButton>);
  return "concepts factory_method " + d.render();
}''',
  crtp=r'''
template <class Derived> struct Dialog {
  auto make() const { return static_cast<const Derived*>(this)->create_button(); }
  std::string render() const { return make().render(); }
};
struct WinDialog : Dialog<WinDialog> {
  struct Btn { std::string render() const { return "win"; } };
  Btn create_button() const { return {}; }
};
inline std::string demo() { return "crtp factory_method " + WinDialog{}.render(); }''',
  ranges=r'''
struct Btn { std::string name; std::string render() const { return name; } };
inline std::string demo() {
  auto specs = std::views::iota(0, 3)
    | std::views::transform([](int i) { return Btn{"btn" + std::to_string(i)}; });
  std::string out = "ranges factory_method";
  for (auto&& b : specs) out += " " + b.render();
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules factory_method win-button (exported creator)"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> button_stream() {
  co_yield "win-button"; co_yield "mac-button";
}
inline std::string demo() {
  std::string out = "coroutine factory_method";
  for (auto&& b : button_stream()) out += " " + b;
  return out;
}''',
  value_semantics=r'''
struct Button { std::string name; std::string render() const { return name; } };
using MakeResult = cpp23p::compat::expected<Button, std::string>;
inline MakeResult make_button(std::string_view os) {
  if (os == "win") return Button{"win-button"};
  if (os == "mac") return Button{"mac-button"};
  return cpp23p::compat::unexpected<std::string>("unknown os");
}
inline std::string demo() {
  auto b = make_button("win");
  return "value_semantics factory_method " + (b ? b->render() : b.error());
}'''),

p(id="abstract_factory", name="Abstract Factory", group="creational",
  intent="提供一个创建一系列相关或相互依赖对象的接口，无需指定具体类",
  when=["同一产品族需一起切换（主题/平台）", "要保证族内一致性"],
  avoid=["产品族只有一个维度", "新增产品种类频繁（接口会膨胀）"],
  roles=["AbstractFactory", "ConcreteFactory", "AbstractProductA/B"], topic="UI 主题（按钮+复选框）", expect="factory",
  recs=["concepts","crtp","ranges","modules","value_semantics"],
  classic=r'''
struct Button { virtual ~Button() = default; virtual std::string label() const = 0; };
struct Checkbox { virtual ~Checkbox() = default; virtual std::string mark() const = 0; };
struct BtnLight : Button { std::string label() const override { return "light-btn"; } };
struct BtnDark : Button { std::string label() const override { return "dark-btn"; } };
struct BoxLight : Checkbox { std::string mark() const override { return "light-box"; } };
struct BoxDark : Checkbox { std::string mark() const override { return "dark-box"; } };
struct ThemeFactory {
  virtual ~ThemeFactory() = default;
  virtual std::unique_ptr<Button> button() const = 0;
  virtual std::unique_ptr<Checkbox> checkbox() const = 0;
};
struct LightFactory : ThemeFactory {
  std::unique_ptr<Button> button() const override { return std::make_unique<BtnLight>(); }
  std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<BoxLight>(); }
};
struct DarkFactory : ThemeFactory {
  std::unique_ptr<Button> button() const override { return std::make_unique<BtnDark>(); }
  std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<BoxDark>(); }
};
inline std::string demo() {
  LightFactory l; DarkFactory d;
  return "classic abstract_factory " + l.button()->label() + " " + d.checkbox()->mark();
}''',
  concepts=r'''
template <class F> concept ThemeKit = requires(const F& f) {
  { f.button() } -> std::convertible_to<std::string>;
  { f.checkbox() } -> std::convertible_to<std::string>;
  { f.name() } -> std::convertible_to<std::string>;
};
struct LightKit {
  std::string button() const { return "light-btn"; }
  std::string checkbox() const { return "light-box"; }
  std::string name() const { return "light"; }
};
template <ThemeKit K> std::string render(K k) { return k.name() + ":" + k.button() + "+" + k.checkbox(); }
inline std::string demo() { static_assert(ThemeKit<LightKit>); return "concepts abstract_factory " + render(LightKit{}); }''',
  crtp=r'''
template <class Derived> struct Kit {
  std::string describe() const {
    const auto& d = static_cast<const Derived&>(*this);
    return d.name() + ":" + d.button() + "+" + d.checkbox();
  }
};
struct DarkKit : Kit<DarkKit> {
  std::string name() const { return "dark"; }
  std::string button() const { return "dark-btn"; }
  std::string checkbox() const { return "dark-box"; }
};
inline std::string demo() { return "crtp abstract_factory " + DarkKit{}.describe(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> parts{"btn", "box", "menu"};
  auto themed = parts | std::views::transform([](std::string s) { return "light-" + s; });
  std::string out = "ranges abstract_factory";
  for (auto&& s : themed) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules abstract_factory light-kit exported"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> kit_parts() {
  co_yield "dark-btn"; co_yield "dark-box"; co_yield "dark-menu";
}
inline std::string demo() {
  std::string out = "coroutine abstract_factory";
  for (auto&& p : kit_parts()) out += " " + p;
  return out;
}''',
  value_semantics=r'''
struct Kit { std::string button, checkbox; };
using KitResult = cpp23p::compat::expected<Kit, std::string>;
inline KitResult make_kit(std::string_view theme) {
  if (theme == "light") return Kit{"light-btn", "light-box"};
  if (theme == "dark") return Kit{"dark-btn", "dark-box"};
  return cpp23p::compat::unexpected<std::string>("unknown theme");
}
inline std::string demo() {
  auto k = make_kit("dark");
  return "value_semantics abstract_factory " + (k ? k->button + "+" + k->checkbox : k.error());
}'''),

p(id="builder", name="Builder", group="creational",
  intent="将一个复杂对象的构建与表示分离，使同样的构建过程可创建不同表示",
  when=["对象有大量可选参数", "需要分步骤、可校验地构造"],
  avoid=["字段少且必填", "一次性构造即可且无需校验"],
  roles=["Builder", "ConcreteBuilder", "Director", "Product"], topic="HTTP 请求构造", expect="builder",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Request { std::string method, url, body, headers; };
class RequestBuilder {
public:
  RequestBuilder& method(std::string m) { r_.method = std::move(m); return *this; }
  RequestBuilder& url(std::string u) { r_.url = std::move(u); return *this; }
  RequestBuilder& body(std::string b) { r_.body = std::move(b); return *this; }
  Request build() { return std::move(r_); }   // 链式返回左值也可调用；deducing this 变体见 crtp
private: Request r_{"GET", "/", "", ""};
};
inline std::string demo() {
  auto r = RequestBuilder{}.method("POST").url("/api").body("{}").build();
  return "classic builder " + r.method + " " + r.url + " " + r.body;
}''',
  concepts=r'''
template <class B> concept Buildable = requires(B& b, std::string s) {
  { b.with(s) } -> std::same_as<B&>;
  { b.build() } -> std::convertible_to<std::string>;
};
struct Request {
  std::string method = "GET", url = "/", body;
  Request& with(std::string m) { method = std::move(m); return *this; }
  std::string build() const { return method + " " + url; }
};
template <Buildable B> std::string finish(B& b) { return b.build(); }
inline std::string demo() {
  static_assert(Buildable<Request>);
  Request r; r.with("PUT");
  return "concepts builder " + finish(r);
}''',
  crtp=r'''
template <class D> struct BuilderBase {
  D& method(std::string m) { self().m_ = std::move(m); return self(); }
  D& url(std::string u) { self().u_ = std::move(u); return self(); }
  std::string build() const { return self().m_ + " " + self().u_; }
  D& self() { return static_cast<D&>(*this); }
  const D& self() const { return static_cast<const D&>(*this); }
  std::string m_ = "GET", u_ = "/";
};
struct ReqBuilder : BuilderBase<ReqBuilder> {};
inline std::string demo() {
  return "crtp builder " + ReqBuilder{}.method("PATCH").url("/v2").build();
}''',
  ranges=r'''
struct Req { std::string method = "GET"; std::vector<std::string> parts; };
inline std::string demo() {
  std::vector<std::string> raw{"POST", "/api", "json", "auth"};
  Req r; r.method = raw.front();
  auto rest = raw | std::views::drop(1) | std::views::transform([](std::string s) { return "[" + s + "]"; });
  for (auto&& s : rest) r.parts.push_back(s);
  std::string out = "ranges builder " + r.method;
  for (auto& p : r.parts) out += " " + p;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules builder exported fluent api"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> steps() {
  co_yield "method=POST"; co_yield "url=/api"; co_yield "body={}";
}
inline std::string demo() {
  std::string req = "coroutine builder";
  for (auto&& s : steps()) req += " " + s;   // 惰性分步构造
  return req;
}''',
  value_semantics=r'''
struct Request { std::string method, url, body; };
inline cpp23p::compat::expected<Request, std::string> build(Request r) {
  if (r.url.empty()) return cpp23p::compat::unexpected<std::string>("url required");
  return r;   // 返回不可变值，错误进 expected 通道
}
inline std::string demo() {
  auto r = build(Request{"POST", "/api", "{}"});
  return "value_semantics builder " + (r ? r->method + " " + r->url : r.error());
}'''),

p(id="prototype", name="Prototype", group="creational",
  intent="用原型实例指定创建对象的种类，并通过拷贝原型创建新对象",
  when=["创建成本高（配置/图/大对象）", "运行时动态注册与克隆"],
  avoid=["对象浅拷贝即够且无状态", "克隆语义含资源句柄需谨慎"],
  roles=["Prototype", "ConcretePrototype", "PrototypeRegistry"], topic="图形形状注册表", expect="prototype",
  recs=["concepts","crtp","ranges","modules","value_semantics"],
  classic=r'''
struct Shape { virtual ~Shape() = default; virtual std::unique_ptr<Shape> clone() const = 0; virtual std::string draw() const = 0; };
struct Circle : Shape {
  int r = 1;
  std::unique_ptr<Shape> clone() const override { return std::make_unique<Circle>(*this); }
  std::string draw() const override { return "circle(" + std::to_string(r) + ")"; }
};
inline std::string demo() {
  Circle proto; proto.r = 7;
  auto copy = proto.clone();
  return "classic prototype " + copy->draw();
}''',
  concepts=r'''
template <class T> concept Clonable = requires(const T& t) {
  { t.clone() } -> std::same_as<T>;
  { t.draw() } -> std::convertible_to<std::string>;
};
struct Square { int side = 2; Square clone() const { return *this; } std::string draw() const { return "square(" + std::to_string(side) + ")"; } };
template <Clonable T> T duplicate(const T& t) { return t.clone(); }
inline std::string demo() { static_assert(Clonable<Square>); return "concepts prototype " + duplicate(Square{9}).draw(); }''',
  crtp=r'''
template <class D> struct Prototype {
  D clone() const { return static_cast<const D&>(*this); }
  D with_scale(int s) const { D d = clone(); d.scale = s; return d; }
};
struct Dot : Prototype<Dot> { int scale = 1; std::string draw() const { return "dot*" + std::to_string(scale); } };
inline std::string demo() { return "crtp prototype " + Dot{}.with_scale(4).draw(); }''',
  ranges=r'''
struct Glyph { std::string name; std::string draw() const { return name; } };
inline std::string demo() {
  std::vector<Glyph> protos{{"box"}, {"line"}};
  auto copies = protos | std::views::transform([](Glyph g) { g.name += "-copy"; return g; });
  std::string out = "ranges prototype";
  for (auto&& g : copies) out += " " + g.draw();
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules prototype exported clone"; }''',
  coroutine=r'''
template <class T> cpp23p::compat::generator<T> replicate(const T& proto, int n) {
  for (int i = 0; i < n; ++i) co_yield proto;
}
inline std::string demo() {
  std::string out = "coroutine prototype";
  int n = 0;
  for (auto&& s : replicate(std::string{"shape"}, 3)) { out += " " + s; ++n; }
  return out + " n=" + std::to_string(n);
}''',
  value_semantics=r'''
using Shape = std::variant<std::string, int>;
inline Shape clone(Shape s) { return s; }   // 值语义天然可复制，无需虚 clone
inline std::string demo() {
  auto s = clone(Shape{"triangle"});
  return "value_semantics prototype " + std::get<std::string>(s);
}'''),
]
