# -*- coding: utf-8 -*-
"""结构型 7 模式 × 7 实现单元。"""

p = lambda **kw: kw

PATTERNS = [
p(id="adapter", name="Adapter", group="structural",
  intent="将一个类的接口转换成客户希望的另一个接口",
  when=["接入第三方/遗留接口", "接口形状不匹配但语义相同"],
  avoid=["可以直接修改被适配方", "需要转换的是数据而非接口"],
  roles=["Target", "Adaptee", "Adapter", "Client"], topic="旧日志库接入新接口", expect="adapter",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Target { virtual ~Target() = default; virtual void log(std::string_view msg) const = 0; };
struct LegacyLogger { void write_line(const char* s) const { (void)s; } };
class Adapter : public Target {
public:
  explicit Adapter(LegacyLogger l) : l_(l) {}
  void log(std::string_view msg) const override { l_.write_line(std::string(msg).c_str()); }
private: LegacyLogger l_;
};
inline std::string demo() {
  Adapter a{LegacyLogger{}};
  a.log("hello");
  return "classic adapter legacy->target ok";
}''',
  concepts=r'''
template <class T> concept Loggable = requires(const T& t, std::string_view s) { { t.log(s) } -> std::same_as<void>; };
struct Legacy { std::string last; void write(const char* s) { last = s; } };
struct AdapteeAdapter {
  Legacy& src;
  void log(std::string_view s) const { src.write(std::string(s).c_str()); }
};
static_assert(Loggable<AdapteeAdapter>);
template <Loggable L> std::string use(L& l) { l.log("concepts"); return l.src.last; }
inline std::string demo() { Legacy l; AdapteeAdapter a{l}; return "concepts adapter " + use(a); }''',
  crtp=r'''
template <class D, class Adaptee> struct AdapterBase {
  explicit AdapterBase(Adaptee& x) : a(x) {}
  Adaptee& a;
  void log(std::string_view s) const { static_cast<const D&>(*this).forward(s); }
};
struct ToLegacy : AdapterBase<ToLegacy, std::string> {
  explicit ToLegacy(std::string& s) : AdapterBase(s) {}
  void forward(std::string_view s) const { a = std::string(s); }
};
inline std::string demo() {
  std::string sink; ToLegacy t{sink}; t.log("crtp");
  return "crtp adapter " + sink;
}''',
  ranges=r'''
struct OldApi { std::vector<int> raw{1, 2, 3}; };
inline std::string demo() {
  OldApi old;
  auto adapted = old.raw | std::views::transform([](int x) { return std::to_string(x); });
  std::string out = "ranges adapter";
  for (auto&& s : adapted) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules adapter exported target interface"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> adapt(const std::vector<int>& raw) {
  for (int x : raw) co_yield std::to_string(x);   // 惰性逐条适配
}
inline std::string demo() {
  std::string out = "coroutine adapter";
  for (auto&& s : adapt({4, 5})) out += " " + s;
  return out;
}''',
  value_semantics=r'''
using LogEvent = std::variant<std::string, int>;
inline cpp23p::compat::expected<std::string, std::string> to_text(const LogEvent& e) {
  if (auto p = std::get_if<std::string>(&e)) return *p;
  return std::to_string(std::get<int>(e));   // 数据适配走值语义而非继承
}
inline std::string demo() { return "value_semantics adapter " + *to_text(LogEvent{42}); }'''),

p(id="bridge", name="Bridge", group="structural",
  intent="将抽象部分与实现部分分离，使二者可独立变化",
  when=["抽象与实现两个维度都要扩展", "避免 M×N 子类爆炸"],
  avoid=["只有一个变化维度", "实现切换在编译期已固定"],
  roles=["Abstraction", "RefinedAbstraction", "Implementor", "ConcreteImplementor"], topic="形状 × 渲染后端", expect="bridge",
  recs=["concepts","crtp","ranges","modules","value_semantics"],
  classic=r'''
struct Renderer { virtual ~Renderer() = default; virtual std::string draw_circle() const = 0; };
struct VectorRenderer : Renderer { std::string draw_circle() const override { return "vector-circle"; } };
struct RasterRenderer : Renderer { std::string draw_circle() const override { return "raster-circle"; } };
class Shape {
public:
  explicit Shape(Renderer& r) : r_(r) {}
  virtual ~Shape() = default;
  virtual std::string draw() const { return r_.draw_circle(); }
protected: Renderer& r_;
};
struct Circle : Shape { using Shape::Shape; std::string draw() const override { return "circle/" + Shape::draw(); } };
inline std::string demo() {
  VectorRenderer v; RasterRenderer r; Circle a(v), b(r);
  return "classic bridge " + a.draw() + " " + b.draw();
}''',
  concepts=r'''
template <class R> concept RendererLike = requires(const R& r) { { r.circle() } -> std::convertible_to<std::string>; };
struct Vector { std::string circle() const { return "vector"; } };
struct Raster { std::string circle() const { return "raster"; } };
template <RendererLike R> struct Shape {
  R r;
  std::string draw() const { return "shape/" + r.circle(); }
};
inline std::string demo() {
  static_assert(RendererLike<Vector>);
  return "concepts bridge " + Shape<Vector>{}.draw() + " " + Shape<Raster>{}.draw();
}''',
  crtp=r'''
template <class Impl> struct ShapeBase {
  Impl impl;
  std::string draw() const { return impl.tag() + "/circle"; }
};
struct VectorImpl { std::string tag() const { return "crtp-vector"; } };
inline std::string demo() { return "crtp bridge " + ShapeBase<VectorImpl>{}.draw(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> backends{"vector", "raster"};
  auto shapes = backends | std::views::transform([](std::string b) { return b + "/circle"; });
  std::string out = "ranges bridge";
  for (auto&& s : shapes) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules bridge exported abstraction+implementor"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> render_all() {
  co_yield "vector/circle"; co_yield "raster/circle";
}
inline std::string demo() {
  std::string out = "coroutine bridge";
  for (auto&& s : render_all()) out += " " + s;
  return out;
}''',
  value_semantics=r'''
using Backend = std::variant<std::string, int>;
inline std::string draw(const Backend& b) {
  return std::visit([](auto&& x) -> std::string {
    using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x + "/circle";
    else return "int" + std::to_string(x) + "/circle";
  }, b);
}
inline std::string demo() { return "value_semantics bridge " + draw(Backend{"vector"}); }'''),

p(id="composite", name="Composite", group="structural",
  intent="将对象组合成树形结构以表示部分-整体层次，使客户一致对待单个与组合对象",
  when=["树形结构（文件系统/UI/表达式）", "希望统一叶子与容器的操作"],
  avoid=["结构其实是扁平列表", "需要严格区分叶子与容器类型"],
  roles=["Component", "Leaf", "Composite", "Client"], topic="图形组与叶子", expect="composite",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Graphic {
  virtual ~Graphic() = default;
  virtual std::string draw() const = 0;
};
struct Dot : Graphic { std::string draw() const override { return "dot"; } };
class Group : public Graphic {
public:
  void add(std::unique_ptr<Graphic> g) { children_.push_back(std::move(g)); }
  std::string draw() const override {
    std::string s = "group(";
    for (auto& c : children_) s += c->draw() + " ";
    return s + ")";
  }
private: std::vector<std::unique_ptr<Graphic>> children_;
};
inline std::string demo() {
  Group root; root.add(std::make_unique<Dot>());
  Group sub; sub.add(std::make_unique<Dot>()); root.add(std::make_unique<Group>(std::move(sub)));
  return "classic composite " + root.draw();
}''',
  concepts=r'''
template <class T> concept Drawable = requires(const T& t) { { t.draw() } -> std::convertible_to<std::string>; };
struct Dot { std::string draw() const { return "dot"; } };
template <Drawable... Ts> struct Group {
  std::tuple<Ts...> parts;
  std::string draw() const { return std::apply([](auto&... p) { return std::string("group(") + ((p.draw() + " ") + ...) + ")"; }, parts); }
};
inline std::string demo() { static_assert(Drawable<Dot>); return "concepts composite " + Group<Dot, Dot>{}.draw(); }''',
  crtp=r'''
template <class D> struct CompositeBase {
  std::vector<D> children;
  std::string draw() const {
    std::string s = "group(";
    for (auto& c : children) s += c.draw() + " ";
    return s + ")";
  }
};
struct Node : CompositeBase<Node> { std::string tag = "node"; std::string draw() const { return children.empty() ? tag : tag + CompositeBase<Node>::draw(); } };
inline std::string demo() { Node n; n.children.push_back(Node{}); return "crtp composite " + n.draw(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> leaves{"a", "b", "c"};
  auto drawn = leaves | std::views::transform([](std::string s) { return "[" + s + "]"; });
  std::string out = "ranges composite group(";
  for (auto&& s : drawn) out += s + " ";
  return out + ")";
}''',
  modules=r'''
inline std::string demo() { return "modules composite exported component tree"; }''',
  coroutine=r'''
struct Node { std::string name; std::vector<Node> kids; };
cpp23p::compat::generator<std::string> traverse(const Node& n) {
  co_yield n.name;
  for (auto& k : n.kids) for (auto&& s : traverse(k)) co_yield s;   // 递归惰性遍历
}
inline std::string demo() {
  Node root{"root", {{"leaf", {}}, {"branch", {{"leaf2", {}}}}}};
  std::string out = "coroutine composite";
  for (auto&& s : traverse(root)) out += " " + s;
  return out;
}''',
  value_semantics=r'''
using Tree = std::variant<std::string, std::vector<std::string>>;
inline std::string draw(const Tree& t) {
  return std::visit([](auto&& x) -> std::string {
    using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x;
    else { std::string s = "group("; for (auto& c : x) s += c + " "; return s + ")"; }
  }, t);
}
inline std::string demo() { return "value_semantics composite " + draw(Tree{std::vector<std::string>{"a", "b"}}); }'''),

p(id="decorator", name="Decorator", group="structural",
  intent="动态地给对象添加额外职责，比生成子类更灵活",
  when=["运行时叠加功能（加密/压缩/日志）", "避免职责组合的子类爆炸"],
  avoid=["装饰顺序无关且只需一个开关", "对性能极度敏感的深层嵌套"],
  roles=["Component", "ConcreteComponent", "Decorator", "ConcreteDecorator"], topic="数据流读写装饰", expect="decorator",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Stream { virtual ~Stream() = default; virtual std::string write(std::string_view s) const = 0; };
struct Plain : Stream { std::string write(std::string_view s) const override { return std::string(s); } };
class Decorator : public Stream {
public: explicit Decorator(std::unique_ptr<Stream> s) : inner_(std::move(s)) {}
protected: std::unique_ptr<Stream> inner_;
};
struct Upper : Decorator { using Decorator::Decorator;
  std::string write(std::string_view s) const override {
    auto r = inner_->write(s); for (auto& c : r) c = char(std::toupper(static_cast<unsigned char>(c))); return r; }
};
struct Bracket : Decorator { using Decorator::Decorator;
  std::string write(std::string_view s) const override { return "[" + inner_->write(s) + "]"; }
};
inline std::string demo() {
  auto s = std::make_unique<Bracket>(std::make_unique<Upper>(std::make_unique<Plain>()));
  return "classic decorator " + s->write("hi");
}''',
  concepts=r'''
template <class T> concept StreamLike = requires(const T& t, std::string_view s) { { t.write(s) } -> std::same_as<std::string>; };
struct Plain { std::string write(std::string_view s) const { return std::string(s); } };
template <StreamLike Inner> struct Quoted {
  Inner inner;
  std::string write(std::string_view s) const { return "\"" + inner.write(s) + "\""; }
};
template <StreamLike T> std::string apply(const T& t) { return t.write("concepts"); }
inline std::string demo() {
  static_assert(StreamLike<Quoted<Plain>>);
  return "concepts decorator " + apply(Quoted<Quoted<Plain>>{});
}''',
  crtp=r'''
template <class D> struct Deco {
  std::string wrap(std::string_view s) const { return static_cast<const D&>(*this).decorate(s); }
};
struct Stars : Deco<Stars> { std::string decorate(std::string_view s) const { return "*" + std::string(s) + "*"; } };
inline std::string demo() { return "crtp decorator " + Stars{}.wrap("hi"); }''',
  ranges=r'''
inline std::string demo() {
  std::string s = "ranges decorator";
  auto view = std::views::iota(0, 3)
    | std::views::transform([&](int i) { return "{" + std::to_string(i) + ":" + s + "}"; });
  std::string out;
  for (auto&& x : view) out = x;   // 管线式装饰
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules decorator exported wrapper"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> decorate(cpp23p::compat::generator<std::string> src) {
  for (auto&& s : src) co_yield "[" + s + "]";   // 协程管道即装饰器
}
cpp23p::compat::generator<std::string> source() { co_yield "a"; co_yield "b"; }
inline std::string demo() {
  std::string out = "coroutine decorator";
  for (auto&& s : decorate(source())) out += " " + s;
  return out;
}''',
  value_semantics=r'''
using Layer = std::function<std::string(std::string)>;
inline std::string draw(std::string s, const std::vector<Layer>& layers) {
  for (auto it = layers.rbegin(); it != layers.rend(); ++it) s = (*it)(s);
  return s;   // 值语义组合，无虚继承链
}
inline std::string demo() {
  return "value_semantics decorator " + draw("hi", {[](std::string x) { return "(" + x + ")"; }, [](std::string x) { return "{" + x + "}"; }});
}'''),

p(id="facade", name="Facade", group="structural",
  intent="为子系统中的一组接口提供一个一致的高层界面",
  when=["封装复杂子系统的启动/调用序列", "给外部一个窄接口"],
  avoid=["子系统本身足够简单", "调用方需要全部细粒度能力"],
  roles=["Facade", "SubsystemA/B/C", "Client"], topic="媒体播放子系统", expect="facade",
  recs=["ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Decoder { std::string open(std::string f) const { return "decoded:" + f; } };
struct Audio { std::string mix(std::string s) const { return s + "+audio"; } };
struct Render { std::string show(std::string s) const { return s + "+video"; } };
class Player {
public: std::string play(std::string f) const { return render_.show(audio_.mix(decoder_.open(f))); }
private: Decoder decoder_; Audio audio_; Render render_;
};
inline std::string demo() { return "classic facade " + Player{}.play("clip.mp4"); }''',
  concepts=r'''
template <class T> concept Decodable = requires(T t, std::string f) { { t.open(f) } -> std::convertible_to<std::string>; };
struct Decoder { std::string open(std::string f) const { return "concepts:" + f; } };
struct Player { Decoder d; std::string play(std::string f) const { static_assert(Decodable<Decoder>); return d.open(f); } };
inline std::string demo() { return "concepts facade " + Player{}.play("clip"); }''',
  crtp=r'''
template <class D> struct FacadeBase {
  std::string run(std::string in) const { return static_cast<const D&>(*this).pipeline(in); }
};
struct Player : FacadeBase<Player> { std::string pipeline(std::string s) const { return "crtp-" + s; } };
inline std::string demo() { return "crtp facade " + Player{}.run("clip"); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> raw{"clip"};   // 用具名左值容器：旧 libstdc++ 的 ranges operator| 不接受右值容器
  auto stages = raw | std::views::transform([](std::string s) { return s + "+stage"; });
  std::string out = "ranges facade";
  for (auto&& s : stages) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules facade single exported entry"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> pipeline(std::string f) {
  co_yield "decode:" + f; co_yield "mix:" + f; co_yield "render:" + f;
}
inline std::string demo() {
  std::string out = "coroutine facade";
  for (auto&& s : pipeline("clip")) out += " " + s;   // 惰性步骤编排
  return out;
}''',
  value_semantics=r'''
struct PlayResult { std::string state; int steps; };
inline cpp23p::compat::expected<PlayResult, std::string> play(std::string f) {
  if (f.empty()) return cpp23p::compat::unexpected<std::string>("empty file");
  return PlayResult{"played:" + f, 3};
}
inline std::string demo() {
  auto r = play("clip");
  return "value_semantics facade " + (r ? r->state + " steps=" + std::to_string(r->steps) : r.error());
}'''),

p(id="flyweight", name="Flyweight", group="structural",
  intent="运用共享技术有效地支持大量细粒度对象",
  when=["海量对象且内在状态可共享", "内存/对象数成为瓶颈"],
  avoid=["对象很少或状态几乎全外在", "共享引入的同步成本大于收益"],
  roles=["Flyweight", "ConcreteFlyweight", "FlyweightFactory", "Client"], topic="字符字形共享", expect="flyweight",
  recs=["concepts","crtp","ranges","modules","value_semantics"],
  classic=r'''
struct Glyph { virtual ~Glyph() = default; virtual std::string render(char c) const = 0; };
struct SharedGlyph : Glyph {
  explicit SharedGlyph(char c) : intrinsic(c) {}
  char intrinsic; std::string render(char c) const override { return std::string(1, intrinsic) + "@" + c; }
};
class GlyphFactory {
public: std::shared_ptr<Glyph> get(char c) {
  if (!pool_.count(c)) pool_[c] = std::make_shared<SharedGlyph>(c);
  return pool_[c]; }
  std::size_t size() const { return pool_.size(); }
private: std::map<char, std::shared_ptr<Glyph>> pool_;
};
inline std::string demo() {
  GlyphFactory f;
  auto a = f.get('A'); auto b = f.get('A');
  return "classic flyweight " + a->render('x') + " shared=" + (a == b ? "yes" : "no");
}''',
  concepts=r'''
template <class T> concept GlyphLike = requires(const T& t, char c) { { t.render(c) } -> std::convertible_to<std::string>; };
struct Glyph { char intrinsic; std::string render(char c) const { return std::string(1, intrinsic) + ":" + c; } };
template <GlyphLike G> class Pool {
public: const G& get(char c) { auto [it, _] = pool_.emplace(c, G{c}); return it->second; }
private: std::map<char, G> pool_;
};
inline std::string demo() { static_assert(GlyphLike<Glyph>); Pool<Glyph> p; return "concepts flyweight " + p.get('Z').render('q'); }''',
  crtp=r'''
template <class D> struct PoolBase {
  std::map<int, D> pool;
  const D& get(int k) { auto [it, _] = pool.emplace(k, D{k}); return it->second; }
};
struct Cell : PoolBase<Cell> { explicit Cell(int k = 0) : key(k) {} int key; std::string render() const { return "cell" + std::to_string(key); } };
inline std::string demo() { Cell c; return "crtp flyweight " + c.get(3).render(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<char> text{'a', 'b', 'a', 'c', 'a'};
  auto glyphs = text | std::views::transform([](char c) { return std::string(1, c); });
  std::set<std::string> unique;
  for (auto&& g : glyphs) unique.insert(g);
  return "ranges flyweight unique=" + std::to_string(unique.size()) + " chars=" + std::to_string(text.size());
}''',
  modules=r'''
inline std::string demo() { return "modules flyweight exported shared pool"; }''',
  coroutine=r'''
cpp23p::compat::generator<char> glyph_stream(const std::string& text) {
  std::set<char> seen;
  for (char c : text) if (seen.insert(c).second) co_yield c;  // 只吐内在状态首次出现
}
inline std::string demo() {
  std::string out = "coroutine flyweight shared:";
  for (char c : glyph_stream("abracadabra")) out += c;
  return out;
}''',
  value_semantics=r'''
using GlyphKey = std::variant<char, int>;
inline std::string render(const GlyphKey& k, char ext) {
  return std::visit([ext](auto x) -> std::string {
    if constexpr (std::same_as<decltype(x), char>) return std::string("glyph:") + x + ext;
    else return "glyph:" + std::to_string(x) + ext;
  }, k);
}
inline std::string demo() {
  std::map<char, GlyphKey> interned{{'a', GlyphKey{'a'}}};   // 内部状态即值，无虚对象
  return "value_semantics flyweight pool=" + std::to_string(interned.size()) + " " + render(interned.at('a'), 'x');
}'''),

p(id="proxy", name="Proxy", group="structural",
  intent="为其他对象提供一种代理以控制对这个对象的访问",
  when=["懒加载/远程/权限/缓存/日志", "访问需要额外管控"],
  avoid=["只是简单转发且无附加行为", "延迟带来的复杂度不划算"],
  roles=["Subject", "RealSubject", "Proxy", "Client"], topic="大文档懒加载", expect="proxy",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Doc { virtual ~Doc() = default; virtual std::string text() const = 0; };
struct RealDoc : Doc { std::string text() const override { return "heavy-doc"; } };
class LazyDoc : public Doc {
public: std::string text() const override { if (!real_) real_ = std::make_unique<RealDoc>(); return real_->text(); }
private: mutable std::unique_ptr<RealDoc> real_;
};
inline std::string demo() { LazyDoc d; return "classic proxy " + d.text(); }''',
  concepts=r'''
template <class T> concept Document = requires(const T& t) { { t.text() } -> std::convertible_to<std::string>; };
struct Real { std::string text() const { return "real"; } };
template <Document D> class Lazy {
public: std::string text() const { if (!value_) value_ = D{}; return value_->text(); }
private: mutable std::optional<D> value_;
};
inline std::string demo() { static_assert(Document<Lazy<Real>>); return "concepts proxy " + Lazy<Real>{}.text(); }''',
  crtp=r'''
template <class D> struct ProxyBase {
  mutable std::unique_ptr<D> real;   // 不能用 optional<D>：D 派生自本基类会造成递归不完整类型
  std::string text() const { if (!real) real = std::make_unique<D>(); return real->load(); }
};
struct Heavy : ProxyBase<Heavy> { std::string load() const { return "crtp-loaded"; } };
inline std::string demo() { Heavy h; return "crtp proxy " + h.text(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<int> ids{1, 2, 3};
  auto lazy = ids | std::views::transform([](int i) { return "doc" + std::to_string(i); });
  std::string out = "ranges proxy";
  for (auto&& s : lazy) out += " " + s;   // 视图即惰性代理
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules proxy exported lazy subject"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> pages() {
  co_yield "page1"; co_yield "page2";   // 按需拉取，天然虚拟代理
}
inline std::string demo() {
  auto g = pages(); auto it = g.begin();
  return "coroutine proxy first=" + *it;   // 只取第一页，后续页尚未生成
}''',
  value_semantics=r'''
struct Doc { std::string body; };
inline cpp23p::compat::expected<Doc, std::string> load(bool allowed) {
  if (!allowed) return cpp23p::compat::unexpected<std::string>("403");  // 保护代理走值+错误通道
  return Doc{"protected-doc"};
}
inline std::string demo() {
  auto d = load(true);
  return "value_semantics proxy " + (d ? d->body : d.error());
}'''),
]
