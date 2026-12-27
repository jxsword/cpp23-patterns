# -*- coding: utf-8 -*-
"""行为型 11 模式 × 7 实现单元。"""

p = lambda **kw: kw

PATTERNS = [
p(id="chain_of_responsibility", name="Chain of Responsibility", group="behavioral",
  intent="使多个对象都有机会处理请求，避免请求发送者与接收者耦合",
  when=["多级审批/中间件/异常处理", "处理者顺序可运行时编排"],
  avoid=["只有一个处理者", "必须保证有处理者且顺序固定"],
  roles=["Handler", "ConcreteHandler", "Client"], topic="请求审批链", expect="chain",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Handler {
  virtual ~Handler() = default;
  virtual std::string handle(int level) const = 0;
  void set_next(std::unique_ptr<Handler> n) { next_ = std::move(n); }
protected: std::unique_ptr<Handler> next_;
};
struct Level : Handler {
  Level(int c, std::string t) : capacity(c), tag(std::move(t)) {}
  int capacity; std::string tag;
  std::string handle(int lv) const override {
    if (lv <= capacity) return tag + "-approved";
    return next_ ? next_->handle(lv) : "rejected";
  }
};
inline std::string demo() {
  auto head = std::make_unique<Level>(1, "lead");
  head->set_next(std::make_unique<Level>(5, "manager"));
  return "classic chain " + head->handle(3);
}''',
  concepts=r'''
template <class H> concept HandlerLike = requires(const H& h, int lv) { { h.handle(lv) } -> std::convertible_to<std::string>; };
struct Lead { std::string handle(int lv) const { return lv <= 1 ? "lead" : "pass"; } };
template <HandlerLike... Hs> std::string run(int lv, Hs... hs) {
  std::string out = "concepts chain";
  ((out += " " + hs.handle(lv)), ...);
  return out;
}
inline std::string demo() { static_assert(HandlerLike<Lead>); return run(1, Lead{}); }''',
  crtp=r'''
template <class D, class Next> struct HandlerBase {
  Next next;
  std::string handle(int lv) const { return static_cast<const D&>(*this).try_handle(lv, next); }
};
struct Lead : HandlerBase<Lead, int> {
  std::string try_handle(int lv, int) const { return lv <= 1 ? "crtp-lead" : "crtp-pass"; }
};
inline std::string demo() { return "crtp chain " + Lead{}.handle(1); }''',
  ranges=r'''
inline std::string demo() {
  auto caps = std::views::iota(1, 4)
    | std::views::transform([](int c) { return "h" + std::to_string(c); });
  std::string out = "ranges chain";
  for (auto&& h : caps) out += " " + h;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules chain exported handler links"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> pipeline(int lv) {
  co_yield "lead:" + std::to_string(lv);
  if (lv > 1) co_yield "manager:" + std::to_string(lv);
}
inline std::string demo() {
  std::string out = "coroutine chain";
  for (auto&& s : pipeline(3)) out += " " + s;   // 惰性传递请求
  return out;
}''',
  value_semantics=r'''
using Step = std::function<cpp23p::compat::expected<std::string, int>(int)>;
inline std::string run(int lv, const std::vector<Step>& steps) {
  for (auto& s : steps) { auto r = s(lv); if (r) return "value_semantics chain " + *r; }
  return "value_semantics chain rejected";
}
inline std::string demo() {
  return run(2, {[](int x) -> cpp23p::compat::expected<std::string, int> { if (x <= 1) return std::string("lead"); return cpp23p::compat::unexpected<int>(x); }});
}'''),

p(id="command", name="Command", group="behavioral",
  intent="将请求封装为对象，从而支持参数化、排队、日志与撤销",
  when=["撤销/重做、宏、任务队列", "请求需与执行解耦"],
  avoid=["一次调用即可且无需历史", "命令数量极少"],
  roles=["Command", "ConcreteCommand", "Invoker", "Receiver"], topic="文本编辑器命令", expect="command",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Command { virtual ~Command() = default; virtual void execute() = 0; virtual void undo() = 0; };
struct Editor { std::string text; };
struct Append : Command {
  Append(Editor& ed, std::string v) : e(ed), s(std::move(v)) {}
  Editor& e; std::string s;
  void execute() override { e.text += s; }
  void undo() override { e.text.resize(e.text.size() - s.size()); }
};
inline std::string demo() {
  Editor e; Append c{e, "classic"}; c.execute(); c.undo(); c.execute();
  return "classic command " + e.text;
}''',
  concepts=r'''
template <class C> concept CommandLike = requires(C c) { { c.execute() } -> std::same_as<void>; { c.undo() } -> std::same_as<void>; };
struct Append {
  std::string& target; std::string s;
  void execute() { target += s; } void undo() { target.resize(target.size() - s.size()); }
};
template <CommandLike C> void replay(C& c) { c.execute(); c.undo(); c.execute(); }
inline std::string demo() { static_assert(CommandLike<Append>); std::string t; Append a{t, "concepts"}; replay(a); return "concepts command " + t; }''',
  crtp=r'''
template <class D> struct CommandBase {
  void run() { static_cast<D&>(*this).do_execute(); }
  void revert() { static_cast<D&>(*this).do_undo(); }
};
struct Write : CommandBase<Write> { std::string buf; void do_execute() { buf += "crtp"; } void do_undo() { buf.clear(); } };
inline std::string demo() { Write w; w.run(); w.revert(); w.run(); return "crtp command " + w.buf; }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> cmds{"open", "type", "save"};
  auto executed = cmds | std::views::transform([](std::string c) { return c + "!"; });
  std::string out = "ranges command";
  for (auto&& c : executed) out += " " + c;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules command exported invoker"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> command_queue() {
  co_yield "open"; co_yield "type"; co_yield "save";   // 惰性取出待执行命令
}
inline std::string demo() {
  std::string log = "coroutine command";
  for (auto&& c : command_queue()) log += " " + c;
  return log;
}''',
  value_semantics=r'''
using Cmd = std::variant<std::string, int>;
inline std::string apply(std::string buf, const std::vector<Cmd>& cmds) {
  for (auto& c : cmds) std::visit([&](auto&& x) { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) buf += x; else buf.resize(x); }, c);
  return buf;   // 命令即值，可做日志/重放
}
inline std::string demo() { return "value_semantics command " + apply("", {Cmd{"value"}, Cmd{2}}); }'''),

p(id="interpreter", name="Interpreter", group="behavioral",
  intent="给定语言，定义文法表示与解释器来解释句子",
  when=["简单 DSL/表达式/规则", "文法稳定且规模小"],
  avoid=["文法复杂（该用解析器生成器）", "性能敏感的大规模求值"],
  roles=["AbstractExpression", "TerminalExpression", "NonterminalExpression", "Context"], topic="算术表达式求值", expect="interp",
  recs=["concepts","ranges","modules","value_semantics"],
  classic=r'''
struct Expr { virtual ~Expr() = default; virtual int eval() const = 0; };
struct Num : Expr { explicit Num(int x) : v(x) {} int v; int eval() const override { return v; } };
struct Add : Expr {
  std::unique_ptr<Expr> l, r;
  int eval() const override { return l->eval() + r->eval(); }
};
inline std::string demo() {
  auto e = std::make_unique<Add>(); e->l = std::make_unique<Num>(2); e->r = std::make_unique<Num>(3);
  return "classic interpreter 2+3=" + std::to_string(e->eval());
}''',
  concepts=r'''
template <class E> concept Expression = requires(const E& e) { { e.eval() } -> std::convertible_to<int>; };
struct Num { int v; int eval() const { return v; } };
template <Expression L, Expression R> struct Add { L l; R r; int eval() const { return l.eval() + r.eval(); } };
inline std::string demo() {
  static_assert(Expression<Add<Num, Num>>);
  return "concepts interpreter 2+3=" + std::to_string(Add{Num{2}, Num{3}}.eval());
}''',
  crtp=r'''
template <class D> struct ExprBase { int eval() const { return static_cast<const D&>(*this).value(); } };
struct Lit : ExprBase<Lit> { explicit Lit(int x) : v(x) {} int v; int value() const { return v; } };
inline std::string demo() { return "crtp interpreter lit=" + std::to_string(Lit(9).eval()); }''',
  ranges=r'''
inline std::string demo() {
  auto nums = std::views::iota(1, 4) | std::views::transform([](int x) { return x * 2; });
  int sum = 0; for (int x : nums) sum += x;
  return "ranges interpreter sum=" + std::to_string(sum);
}''',
  modules=r'''
inline std::string demo() { return "modules interpreter exported grammar"; }''',
  coroutine=r'''
cpp23p::compat::generator<int> tokenize(const std::vector<int>& ts) { for (int t : ts) co_yield t; }
inline std::string demo() {
  int acc = 0;
  for (int t : tokenize({2, 3, 4})) acc += t;   // 惰性 token 流
  return "coroutine interpreter sum=" + std::to_string(acc);
}''',
  value_semantics=r'''
using Expr = std::variant<int, std::pair<std::string, int>>;
inline cpp23p::compat::expected<int, std::string> eval(const Expr& e) {
  if (auto p = std::get_if<int>(&e)) return *p;
  auto& [op, v] = std::get<std::pair<std::string, int>>(e);
  if (op == "+") return v;
  return cpp23p::compat::unexpected<std::string>("unknown op");
}
inline std::string demo() {
  auto r = eval(Expr{std::pair<std::string, int>{"+", 7}});
  return "value_semantics interpreter " + (r ? std::to_string(*r) : r.error());
}'''),

p(id="iterator", name="Iterator", group="behavioral",
  intent="提供一种方法顺序访问聚合对象各元素，而不暴露其内部表示",
  when=["多种遍历方式/自定义容器", "统一遍历接口"],
  avoid=["标准容器已满足（直接用 ranges）", "只需要一次 for 循环"],
  roles=["Iterator", "ConcreteIterator", "Aggregate"], topic="自定义集合遍历", expect="iterator",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
class IntIter {
public: explicit IntIter(const std::vector<int>& v) : v_(v) {}
  bool has_next() const { return pos_ < v_.size(); }
  int next() { return v_[pos_++]; }
private: const std::vector<int>& v_; std::size_t pos_ = 0;
};
inline std::string demo() {
  std::vector<int> v{1, 2, 3}; IntIter it(v);
  std::string out = "classic iterator";
  while (it.has_next()) out += " " + std::to_string(it.next());
  return out;
}''',
  concepts=r'''
template <class I> concept IteratorLike = requires(I i) { { i.has_next() } -> std::convertible_to<bool>; { i.next() } -> std::convertible_to<int>; };
struct VecIter { const std::vector<int>& v; std::size_t i = 0;
  bool has_next() const { return i < v.size(); } int next() { return v[i++]; } };
template <IteratorLike I> std::string drain(I& i) { std::string s; while (i.has_next()) s += " " + std::to_string(i.next()); return s; }
inline std::string demo() { static_assert(IteratorLike<VecIter>); std::vector<int> v{4, 5}; VecIter it{v}; return "concepts iterator" + drain(it); }''',
  crtp=r'''
template <class D> struct IterBase {
  std::string drain() { std::string s; while (static_cast<D&>(*this).has_next()) s += " " + std::to_string(static_cast<D&>(*this).next()); return s; }
};
struct Count : IterBase<Count> { int i = 0; bool has_next() { return i < 3; } int next() { return ++i; } };
inline std::string demo() { return "crtp iterator" + Count{}.drain(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<int> v{1, 2, 3};
  auto view = v | std::views::filter([](int x) { return x % 2 == 1; }) | std::views::transform([](int x) { return x * 10; });
  std::string out = "ranges iterator";
  for (int x : view) out += " " + std::to_string(x);
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules iterator exported range"; }''',
  coroutine=r'''
cpp23p::compat::generator<int> iterate(const std::vector<int>& v) { for (int x : v) co_yield x; }
inline std::string demo() {
  std::string out = "coroutine iterator";
  for (int x : iterate({6, 7, 8})) out += " " + std::to_string(x);
  return out;
}''',
  value_semantics=r'''
inline cpp23p::compat::expected<int, std::string> at(const std::vector<int>& v, std::size_t i) {
  if (i >= v.size()) return cpp23p::compat::unexpected<std::string>("out of range");  // 边界错误进值通道
  return v[i];
}
inline std::string demo() {
  std::vector<int> v{9}; auto r = at(v, 0);
  return "value_semantics iterator " + (r ? std::to_string(*r) : r.error());
}'''),

p(id="mediator", name="Mediator", group="behavioral",
  intent="用一个中介对象封装一系列对象交互，使对象不必显式相互引用",
  when=["多组件网状通信（对话框/聊天室）", "想降低多对多耦合"],
  avoid=["交互只有两方且简单", "中介可能演变成上帝对象"],
  roles=["Mediator", "ConcreteMediator", "Colleague"], topic="聊天室消息中转", expect="mediator",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Colleague;
struct Mediator { virtual ~Mediator() = default; virtual void send(std::string from, std::string msg) = 0; };
struct Colleague {
  std::string name; Mediator* m = nullptr;
  void say(std::string s) const { if (m) m->send(name, s); }
  void receive(std::string s) { inbox.push_back(s); }
  std::vector<std::string> inbox;
};
struct Room : Mediator {
  std::vector<Colleague*> peers;
  void send(std::string from, std::string msg) override {
    for (auto* p : peers) if (p->name != from) p->receive(from + ":" + msg); }
};
inline std::string demo() {
  Room r; Colleague a{"a", &r, {}}, b{"b", &r, {}}; r.peers = {&a, &b};
  a.say("hi");
  return "classic mediator " + b.inbox.front();
}''',
  concepts=r'''
template <class M> concept MediatorLike = requires(M m, std::string s) { { m.route(s, s) } -> std::same_as<void>; };
struct Bus { std::vector<std::string> log; void route(std::string who, std::string msg) { log.push_back(who + ":" + msg); } };
template <MediatorLike M> struct Peer { M& bus; std::string name; void say(std::string s) { bus.route(name, s); } };
inline std::string demo() { static_assert(MediatorLike<Bus>); Bus b; Peer<Bus> p{b, "concepts"}; p.say("hi"); return "concepts mediator " + b.log.front(); }''',
  crtp=r'''
template <class D> struct PeerBase {
  std::string say(std::string s) { return static_cast<D&>(*this).relay(s); }
};
struct Room : PeerBase<Room> { std::string relay(std::string s) { return "crtp-room:" + s; } };
inline std::string demo() { return "crtp mediator " + Room{}.say("hi"); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::pair<std::string, std::string>> msgs{{"a", "hi"}, {"b", "yo"}};
  auto routed = msgs | std::views::transform([](auto kv) { return kv.first + "->" + kv.second; });
  std::string out = "ranges mediator";
  for (auto&& s : routed) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules mediator exported hub"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> feed(const std::vector<std::string>& msgs) { for (auto& m : msgs) co_yield m; }
inline std::string demo() {
  std::string out = "coroutine mediator";
  for (auto&& m : feed({"a:hi", "b:yo"})) out += " " + m;   // 中介惰性分发
  return out;
}''',
  value_semantics=r'''
struct Envelope { std::string from, body; };
using Route = cpp23p::compat::expected<Envelope, std::string>;
inline Route route(Envelope e) { if (e.body.empty()) return cpp23p::compat::unexpected<std::string>("empty"); return e; }
inline std::string demo() {
  auto r = route(Envelope{"value", "hi"});
  return "value_semantics mediator " + (r ? r->from + ":" + r->body : r.error());
}'''),

p(id="memento", name="Memento", group="behavioral",
  intent="在不破坏封装的前提下捕获对象内部状态，并在之外保存以便恢复",
  when=["撤销/快照/事务回滚", "状态历史需外部保管"],
  avoid=["状态很小且可重建", "快照内存开销不可接受"],
  roles=["Originator", "Memento", "Caretaker"], topic="编辑器快照", expect="memento",
  recs=["concepts","crtp","ranges","modules","value_semantics"],
  classic=r'''
struct Memento { friend class Editor; private: std::string state; };
class Editor {
public: void type(std::string s) { text_ += s; }
  Memento save() const { Memento m; m.state = text_; return m; }
  void restore(const Memento& m) { text_ = m.state; }
  std::string text() const { return text_; }
private: std::string text_;
};
inline std::string demo() {
  Editor e; e.type("classic"); auto snap = e.save(); e.type("+more"); e.restore(snap);
  return "classic memento " + e.text();
}''',
  concepts=r'''
template <class T> concept Snapshotable = requires(T t) { { t.save() } -> std::convertible_to<std::string>; { t.restore(std::string{}) } -> std::same_as<void>; };
struct Editor { std::string text; std::string save() const { return text; } void restore(std::string s) { text = std::move(s); } };
template <Snapshotable T> std::string undo(T& t) { auto m = t.save(); t.text += "x"; t.restore(m); return t.text; }
inline std::string demo() { static_assert(Snapshotable<Editor>); Editor e{"concepts"}; return "concepts memento " + undo(e); }''',
  crtp=r'''
template <class D> struct OriginatorBase {
  std::string snapshot() const { return static_cast<const D&>(*this).text; }
  void rollback(std::string s) { static_cast<D&>(*this).text = std::move(s); }
};
struct Doc : OriginatorBase<Doc> { std::string text = "crtp"; };
inline std::string demo() { Doc d; auto m = d.snapshot(); d.text += "!"; d.rollback(m); return "crtp memento " + d.text; }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> hist{"v1", "v2", "v3"};
  auto snaps = hist | std::views::reverse | std::views::take(2);
  std::string out = "ranges memento";
  for (auto&& s : snaps) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules memento exported caretaker"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> history(const std::vector<std::string>& h) { for (auto& s : h) co_yield s; }
inline std::string demo() {
  std::string out = "coroutine memento";
  for (auto&& s : history({"v1", "v2"})) out += " " + s;   // 惰性回放快照
  return out;
}''',
  value_semantics=r'''
struct Snapshot { std::string text; };
inline cpp23p::compat::expected<Snapshot, std::string> restore(const std::vector<Snapshot>& h, std::size_t i) {
  if (i >= h.size()) return cpp23p::compat::unexpected<std::string>("no such snapshot");
  return h[i];   // 快照即不可变值
}
inline std::string demo() {
  std::vector<Snapshot> h{{"value-v1"}};
  auto r = restore(h, 0);
  return "value_semantics memento " + (r ? r->text : r.error());
}'''),

p(id="observer", name="Observer", group="behavioral",
  intent="定义对象间一对多依赖，一个对象状态改变时所有依赖者得到通知并自动更新",
  when=["事件/信号/发布订阅", "视图随模型刷新"],
  avoid=["订阅者极少且固定", "要求严格的同步顺序与事务"],
  roles=["Subject", "Observer", "ConcreteSubject", "ConcreteObserver"], topic="温度传感订阅", expect="observer",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Observer { virtual ~Observer() = default; virtual void update(int t) = 0; };
struct Subject {
  void attach(std::shared_ptr<Observer> o) { obs_.push_back(std::move(o)); }
  void set(int t) { value_ = t; for (auto& o : obs_) o->update(t); }
  int value() const { return value_; }
private: std::vector<std::shared_ptr<Observer>> obs_; int value_ = 0;
};
struct Display : Observer { std::string seen; void update(int t) override { seen = std::to_string(t); } };
inline std::string demo() {
  Subject s; auto d = std::make_shared<Display>(); s.attach(d); s.set(23);
  return "classic observer " + d->seen;
}''',
  concepts=r'''
template <class O> concept ObserverLike = requires(O o, int t) { { o.on_next(t) } -> std::same_as<void>; };
template <ObserverLike... Os> struct Subject {
  std::tuple<Os...> subs;
  void emit(int t) { std::apply([t](auto&... o) { (o.on_next(t), ...); }, subs); }
};
struct Log { std::string last; void on_next(int t) { last = std::to_string(t); } };
inline std::string demo() {
  static_assert(ObserverLike<Log>);
  Subject<Log, Log> s{}; s.emit(7);
  return "concepts observer " + std::get<0>(s.subs).last;
}''',
  crtp=r'''
template <class D> struct SubjectBase {
  std::vector<D> subs;
  void emit(int t) { for (auto& s : subs) static_cast<D&>(s).on(t); }
};
struct Sink : SubjectBase<Sink> { std::string last; void on(int t) { last = std::to_string(t); } };
inline std::string demo() { Sink s; s.subs.push_back(Sink{}); s.emit(5); return "crtp observer " + s.subs[0].last; }''',
  ranges=r'''
inline std::string demo() {
  std::vector<int> events{1, 2, 3};
  auto labels = events | std::views::transform([](int t) { return "t=" + std::to_string(t); });
  std::string out = "ranges observer";
  for (auto&& s : labels) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules observer exported signal"; }''',
  coroutine=r'''
cpp23p::compat::generator<int> sensor() { co_yield 20; co_yield 21; co_yield 22; }
inline std::string demo() {
  std::string out = "coroutine observer";
  for (int t : sensor()) out += " t=" + std::to_string(t);   // 惰性事件流即观察者模型
  return out;
}''',
  value_semantics=r'''
using Event = std::variant<int, std::string>;
struct View { std::string last; void apply(const Event& e) {
  std::visit([&](auto&& x) { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, int>) last = std::to_string(x); else last = x; }, e); } };
inline std::string demo() { View v; v.apply(Event{23}); return "value_semantics observer " + v.last; }'''),

p(id="state", name="State", group="behavioral",
  intent="允许对象在内部状态改变时改变行为，看起来像修改了类",
  when=["状态机/连接生命周期/订单流转", "大量 if-else 状态分支"],
  avoid=["状态只有两个且永不扩展", "行为与状态无关"],
  roles=["Context", "State", "ConcreteState"], topic="订单状态流转", expect="state",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Order;
struct State { virtual ~State() = default; virtual std::string next(Order&) const = 0; };
struct Order {
  std::unique_ptr<State> s;
  std::string label() const { return tag; }
  std::string tag = "new";
  void advance() { if (s) tag = s->next(*this); }
};
struct Paid : State { std::string next(Order&) const override { return "paid"; } };
inline std::string demo() {
  Order o; o.s = std::make_unique<Paid>(); o.advance();
  return "classic state " + o.label();
}''',
  concepts=r'''
template <class S> concept StateLike = requires(const S& s) { { s.label() } -> std::convertible_to<std::string>; { s.next() } -> std::convertible_to<std::string>; };
struct Paid { std::string label() const { return "paid"; } std::string next() const { return "shipped"; } };
template <StateLike S> std::string tick(S s) { return s.label() + "->" + s.next(); }
inline std::string demo() { static_assert(StateLike<Paid>); return "concepts state " + tick(Paid{}); }''',
  crtp=r'''
template <class D> struct StateBase { std::string run() const { return static_cast<const D&>(*this).label(); } };
struct Shipped : StateBase<Shipped> { std::string label() const { return "crtp-shipped"; } };
inline std::string demo() { return "crtp state " + Shipped{}.run(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::string> states{"new", "paid", "done"};
  auto flow = states | std::views::transform([](std::string s) { return "[" + s + "]"; });
  std::string out = "ranges state";
  for (auto&& s : flow) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules state exported transition table"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> transitions() { co_yield "new"; co_yield "paid"; co_yield "done"; }
inline std::string demo() {
  std::string out = "coroutine state";
  for (auto&& s : transitions()) out += " " + s;   // 惰性状态机
  return out;
}''',
  value_semantics=r'''
using State = std::variant<std::string, int>;
inline State next(const State& s) {
  return std::visit([](auto&& x) -> State { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return State{1}; else return State{"done"}; }, s);
}
inline std::string demo() {
  auto s = next(State{"new"});
  return "value_semantics state " + std::get<std::string>(next(s));   // variant 编译期穷尽
}'''),

p(id="strategy", name="Strategy", group="behavioral",
  intent="定义一系列算法，把它们封装起来并使它们可相互替换",
  when=["运行时切换算法/策略族", "消除算法选择的条件分支"],
  avoid=["算法只有一个且固定", "切换成本高于收益"],
  roles=["Strategy", "ConcreteStrategy", "Context"], topic="排序/压缩策略", expect="strategy",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Strategy { virtual ~Strategy() = default; virtual std::string apply(std::string s) const = 0; };
struct Upper : Strategy { std::string apply(std::string s) const override { for (auto& c : s) c = char(std::toupper(static_cast<unsigned char>(c))); return s; } };
struct Reverse : Strategy { std::string apply(std::string s) const override { std::reverse(s.begin(), s.end()); return s; } };
struct Context { std::unique_ptr<Strategy> s; std::string run(std::string v) const { return s->apply(std::move(v)); } };
inline std::string demo() {
  Context c{std::make_unique<Reverse>()};
  return "classic strategy " + c.run("abc");
}''',
  concepts=r'''
template <class S> concept StrategyLike = requires(const S& s, std::string v) { { s.apply(v) } -> std::same_as<std::string>; };
struct Reverse { std::string apply(std::string s) const { std::reverse(s.begin(), s.end()); return s; } };
template <StrategyLike S> std::string run(S s, std::string v) { return s.apply(std::move(v)); }
inline std::string demo() { static_assert(StrategyLike<Reverse>); return "concepts strategy " + run(Reverse{}, "abc"); }''',
  crtp=r'''
template <class D> struct Context { std::string run(std::string v) const { return static_cast<const D&>(*this).apply(std::move(v)); } };
struct Upper : Context<Upper> { std::string apply(std::string s) const { for (auto& c : s) c = char(std::toupper(static_cast<unsigned char>(c))); return s; } };
inline std::string demo() { return "crtp strategy " + Upper{}.run("abc"); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<int> v{3, 1, 2};
  auto sorted = v | std::views::transform([](int x) { return x * x; });
  std::string out = "ranges strategy";
  for (int x : sorted) out += " " + std::to_string(x);
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules strategy exported policy"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> policies() { co_yield "fast"; co_yield "safe"; }
inline std::string demo() {
  std::string out = "coroutine strategy";
  for (auto&& p : policies()) out += " " + p;   // 惰性候选策略
  return out;
}''',
  value_semantics=r'''
using Policy = std::variant<std::function<std::string(std::string)>, std::string>;
inline std::string apply_policy(const Policy& p, std::string v) {
  return std::visit([&](auto&& x) -> std::string { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, std::string>) return x + v; else return x(v); }, p);
}
inline std::string demo() { return "value_semantics strategy " + apply_policy(Policy{std::string("id:")}, "abc"); }'''),

p(id="template_method", name="Template Method", group="behavioral",
  intent="定义算法骨架，将一些步骤延迟到子类",
  when=["流程固定、步骤可变", "框架钩子/生命周期回调"],
  avoid=["流程本身也需要变化（用 Strategy）", "只有一两个步骤"],
  roles=["AbstractClass", "ConcreteClass"], topic="数据导入流水线", expect="template",
  recs=["concepts","crtp","ranges","modules","coroutine","value_semantics"],
  classic=r'''
class Importer {
public: virtual ~Importer() = default;
  std::string run() { return "open/" + parse() + "/close"; }
protected: virtual std::string parse() const = 0;
};
struct CsvImporter : Importer { std::string parse() const override { return "csv"; } };
inline std::string demo() { return "classic template_method " + CsvImporter{}.run(); }''',
  concepts=r'''
template <class T> concept ParserHook = requires(const T& t) { { t.parse() } -> std::convertible_to<std::string>; };
template <ParserHook P> struct Importer {
  P hook;
  std::string run() const { return "concepts-open/" + hook.parse() + "/close"; }
};
struct Json { std::string parse() const { return "json"; } };
inline std::string demo() { static_assert(ParserHook<Json>); return "concepts template_method " + Importer<Json>{}.run(); }''',
  crtp=r'''
template <class D> struct Importer {
  std::string run() const { return "crtp-open/" + static_cast<const D&>(*this).parse() + "/close"; }
};
struct Xml : Importer<Xml> { std::string parse() const { return "xml"; } };
inline std::string demo() { return "crtp template_method " + Xml{}.run(); }''',
  ranges=r'''
inline std::string demo() {
  auto steps = std::views::iota(0, 3) | std::views::transform([](int i) { return "step" + std::to_string(i); });
  std::string out = "ranges template_method";
  for (auto&& s : steps) out += "/" + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules template_method exported skeleton"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> skeleton() { co_yield "open"; co_yield "parse"; co_yield "close"; }
inline std::string demo() {
  std::string out = "coroutine template_method";
  for (auto&& s : skeleton()) out += "/" + s;   // 惰性固定骨架
  return out;
}''',
  value_semantics=r'''
using Hook = std::function<std::string()>;
inline cpp23p::compat::expected<std::string, std::string> run(const std::vector<Hook>& hooks) {
  if (hooks.empty()) return cpp23p::compat::unexpected<std::string>("no hooks");
  std::string s; for (auto& h : hooks) s += "/" + h();
  return s;   // 钩子即值，骨架由容器编排
}
inline std::string demo() { return "value_semantics template_method" + *run({[] { return "value"; }}); }'''),

p(id="visitor", name="Visitor", group="behavioral",
  intent="表示一个作用于某对象结构中各元素的操作，可在不改变元素类的前提下定义新操作",
  when=["结构稳定、操作频繁新增", "需要对异构元素做类型分派"],
  avoid=["元素类型经常新增（classic 需改 Visitor 接口）", "只有一种元素"],
  roles=["Visitor", "ConcreteVisitor", "Element", "ObjectStructure"], topic="AST 节点导出", expect="visitor",
  recs=["concepts","ranges","modules","coroutine","value_semantics"],
  classic=r'''
struct Num; struct Text;
struct Visitor { virtual ~Visitor() = default; virtual std::string visit_num(const Num&) const = 0; virtual std::string visit_text(const Text&) const = 0; };
struct Element { virtual ~Element() = default; virtual std::string accept(const Visitor& v) const = 0; };
struct Num : Element { int v; std::string accept(const Visitor& vis) const override { return vis.visit_num(*this); } };
struct Text : Element { std::string s; std::string accept(const Visitor& v) const override { return v.visit_text(*this); } };
struct Print : Visitor {
  std::string visit_num(const Num& n) const override { return "num" + std::to_string(n.v); }
  std::string visit_text(const Text& t) const override { return "text" + t.s; }
};
inline std::string demo() { Num n; n.v = 1; Text t; t.s = "a"; Print p; return "classic visitor " + n.accept(p) + " " + t.accept(p); }''',
  concepts=r'''
template <class V, class T>
concept VisitorForOne = requires(const V& v, const T& t) { { v(t) } -> std::convertible_to<std::string>; };
template <class V, class... Ts> concept VisitorFor = (VisitorForOne<V, Ts> && ...);
struct Print {
  std::string operator()(int i) const { return "int" + std::to_string(i); }
  std::string operator()(const std::string& s) const { return "str" + s; }
};
inline std::string demo() {
  static_assert(VisitorFor<Print, int, std::string>);
  std::variant<int, std::string> v{"concepts"};
  return "concepts visitor " + std::visit(Print{}, v);   // 编译期双分派
}''',
  crtp=r'''
template <class D> struct Visitable { std::string accept() const { return static_cast<const D&>(*this).describe(); } };
struct Leaf : Visitable<Leaf> { std::string describe() const { return "crtp-leaf"; } };
inline std::string demo() { return "crtp visitor " + Leaf{}.accept(); }''',
  ranges=r'''
inline std::string demo() {
  std::vector<std::variant<int, std::string>> elems{1, std::string("a"), 2};
  auto printed = elems | std::views::transform([](auto e) {
    return std::visit([](auto x) -> std::string {
      if constexpr (std::same_as<decltype(x), int>) return "e:" + std::to_string(x);
      else return "e:" + std::string(x);
    }, e);
  });
  std::string out = "ranges visitor";
  for (auto&& s : printed) out += " " + s;
  return out;
}''',
  modules=r'''
inline std::string demo() { return "modules visitor exported acyclic visitor"; }''',
  coroutine=r'''
cpp23p::compat::generator<std::string> walk(const std::vector<std::string>& nodes) { for (auto& n : nodes) co_yield n; }
inline std::string demo() {
  std::string out = "coroutine visitor";
  for (auto&& n : walk({"n1", "n2"})) out += " " + n;   // 惰性结构遍历
  return out;
}''',
  value_semantics=r'''
using Node = std::variant<int, std::string>;
inline std::string visit(const Node& n) {
  return std::visit([](auto&& x) -> std::string { using T = std::decay_t<decltype(x)>;
    if constexpr (std::same_as<T, int>) return "value-num" + std::to_string(x);
    else return "value-text" + x; }, n);   // variant + visit 取代 accept 双分派
}
inline std::string demo() { return "value_semantics visitor " + value_semantics::visit(Node{23}); }'''),
]
