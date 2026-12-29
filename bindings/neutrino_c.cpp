#include "neutrino_c.h"
#include <Neutrino/Neutrino.hpp>
#include <map>
#include <deque>
#include <mutex>
#include <thread>
#include <stdexcept>
#include <limits>
#include <cstdio>
using namespace neutrino;
namespace {
thread_local char diagnostic[512]{};
struct Session;
struct Target { Session* session; int64_t id; };
struct Event { int type=0; int64_t control=0, a=0, b=0; };
struct Session {
    // Window close can enqueue blur. Close before callbacks/queues are destroyed.
    ~Session() { for (auto& entry : windows) entry.second->close(); }
    std::thread::id owner=std::this_thread::get_id();
    Neu_Application app;
    std::map<int64_t,std::unique_ptr<Neu_Window>> windows;
    std::map<int64_t,std::unique_ptr<Target>> targets;
    std::map<int64_t,std::shared_ptr<Neu_Control>> controls;
    std::deque<Event> events;
    Event last;
    int64_t dropped=0;
};
void enqueue(void* data,int type,int64_t a=0,int64_t b=0) noexcept {
    auto& target=*static_cast<Target*>(data);auto& s=*target.session;
    try {
        if(s.events.size()<1024) {s.events.push_back({type,target.id,a,b});return;}
    } catch(...) {}
    if(s.dropped<INT64_MAX) ++s.dropped;
}
void click(Neu_Control*,void* p){enqueue(p,1);}
void focus(Neu_Control*,void* p){enqueue(p,2);}
void blur(Neu_Control*,void* p){enqueue(p,3);}
void changed(Neu_Control*,const char*,void* p){enqueue(p,4);}
void selection(Neu_Control*,int row,int column,const char*,void* p){enqueue(p,5,row,column);}
void key(Neu_Control*,KeySym value,unsigned int state,void* p){enqueue(p,6,value,state);}
void scroll(Neu_Control*,int x,int y,void* p){enqueue(p,7,x,y);}
Neu_Control& control(Session& s,int64_t id) {
    auto i=s.controls.find(id);
    if(i==s.controls.end())throw std::runtime_error("stale or wrong-session control");
    return *i->second;
}
std::map<int64_t,std::unique_ptr<Session>> sessions;
std::recursive_mutex registryMutex;
int64_t nextId=1;
int64_t newId() {
    std::lock_guard<std::recursive_mutex> lock(registryMutex);
    if(nextId==std::numeric_limits<int64_t>::max())throw std::runtime_error("handle space exhausted");
    return nextId++;
}
Session& get(int64_t id) {
    std::lock_guard<std::recursive_mutex> lock(registryMutex);
    auto i=sessions.find(id);
    if(i==sessions.end())throw std::runtime_error("stale or invalid session");
    if(i->second->owner!=std::this_thread::get_id())throw std::runtime_error("GUI call from a different thread");
    return *i->second;
}
Neu_Window& window(Session& s,int64_t id) {
    auto i=s.windows.find(id);
    if(i==s.windows.end()||!i->second->xid())throw std::runtime_error("stale or wrong-session window");
    return *i->second;
}
std::string text(const char *p) {
    if(!p)throw std::runtime_error("null text");
    size_t n=0;while(n<1048577&&p[n])++n;
    if(n>1048576)throw std::runtime_error("text exceeds 1 MiB");
    return std::string(p,n);
}
void dimensions(int w,int h) {
    if(w<1||h<1||w>16384||h>16384)throw std::runtime_error("dimensions outside 1..16384");
}
template<class F> int64_t guarded(F f,int64_t failure=-1) noexcept {
    diagnostic[0]=0;
    try { return f(); }
    catch(const std::exception& e) { std::snprintf(diagnostic,sizeof(diagnostic),"%s",e.what()); }
    catch(...) { std::snprintf(diagnostic,sizeof(diagnostic),"unexpected GUI exception"); }
    return failure;
}
}
extern "C" {
const char *neutrino_last_error(void) { return diagnostic; }
int64_t neutrino_open(void) {
    return guarded([]()->int64_t {
        std::lock_guard<std::recursive_mutex> lock(registryMutex);
        if(!sessions.empty())throw std::runtime_error("one live GUI session is supported");
        auto s=std::make_unique<Session>();
        if(!s->app.open())throw std::runtime_error("cannot open GUI display");
        auto id=newId();sessions.emplace(id,std::move(s));return id;
    },0);
}
int neutrino_close(int64_t id) {
    return int(guarded([&]()->int64_t { get(id);std::lock_guard<std::recursive_mutex> lock(registryMutex);sessions.erase(id);return 0; }));
}
int64_t neutrino_window(int64_t id,int w,int h,const char *title) {
    return guarded([&]()->int64_t {
        auto& s=get(id);dimensions(w,h);
        if(s.windows.size()>=128)throw std::runtime_error("window budget exceeded");
        auto p=std::make_unique<Neu_Window>(s.app,w,h,text(title));
        if(!p->create())throw std::runtime_error("window creation failed");
        auto token=newId();s.windows.emplace(token,std::move(p));return token;
    });
}
int64_t neutrino_control(int64_t id,int64_t wid,int kind,int x,int y,int w,int h,const char *value) {
    return guarded([&]()->int64_t {
        auto& s=get(id);dimensions(w,h);
        Neu_Window* win=nullptr;Neu_ScrollWindow* container=nullptr;
        auto wi=s.windows.find(wid);
        if(wi!=s.windows.end())win=&window(s,wid);
        else {
            auto ci=s.controls.find(wid);
            if(ci==s.controls.end() || !(container=dynamic_cast<Neu_ScrollWindow*>(ci->second.get())))
                throw std::runtime_error("parent is not a window or scroll window");
            win=container->parent();
            if(!win || !win->xid())throw std::runtime_error("stale parent window");
        }
        if(x < -16384 || x > 16384 || y < -16384 || y > 16384)throw std::runtime_error("position outside bounds");
        if(s.controls.size()>=4096)throw std::runtime_error("control budget exceeded");
        Neu_Layout layout{x,y,w,h};std::shared_ptr<Neu_Control> p;
        switch(kind) {
        case 1:p=std::make_shared<Neu_Label>(layout);break;
        case 2:p=std::make_shared<Neu_Button>(layout);break;
        case 3:p=std::make_shared<Neu_Textbox>(layout);break;
        case 4:p=std::make_shared<Neu_Multilinetextbox>(layout);break;
        case 5:p=std::make_shared<Neu_CheckBox>(layout);break;
        case 6:p=std::make_shared<Neu_ProgressSquare>(layout);break;
        case 7:p=std::make_shared<Neu_RadioButton>(layout);break;
        case 8:p=std::make_shared<Neu_ToggleButton>(layout);break;
        case 9:p=std::make_shared<Neu_Slider>(layout);break;
        case 10:p=std::make_shared<Neu_Spinner>(layout);break;
        case 11:p=std::make_shared<Neu_Passwordbox>(layout);break;
        case 12:p=std::make_shared<Neu_MultilineLabel>(layout);break;
        case 13:p=std::make_shared<Neu_ProgressBar>(layout);break;
        case 14:p=std::make_shared<Neu_Listbox>(layout);break;
        case 15:p=std::make_shared<Neu_ComboBox>(layout);break;
        case 16:p=std::make_shared<Neu_ScrollWindow>(layout);break;
        case 17:p=std::make_shared<Neu_RichTextCode>(layout);break;
        case 18:p=std::make_shared<Neu_LinkLabel>(layout);break;
        case 19:p=std::make_shared<Neu_Separator>(layout);break;
        default:throw std::runtime_error("unknown control kind");
        }
        p->setText(text(value));auto token=newId();s.controls.emplace(token,p);
        auto target=std::make_unique<Target>(Target{&s,token});
        Neu_Callbacks cb{};cb.onClick=click;cb.onFocus=focus;cb.onBlur=blur;
        cb.onTextChanged=changed;cb.onSelectionChanged=selection;cb.onKeyDown=key;
        cb.onScroll=scroll;cb.userData=target.get();
        s.targets.emplace(token,std::move(target));p->setCallbacks(cb);
        // Bridge child coordinates are always content-relative. Bypass the
        // C++ ScrollWindow::add legacy absolute-coordinate heuristic.
        if(container)container->Neu_Placement::add(p);else win->add(p);
        return token;
    });
}
int neutrino_show(int64_t id,int64_t wid) {
    return int(guarded([&]()->int64_t { auto& s=get(id);window(s,wid).show();return 0; }));
}
int neutrino_run(int64_t id) {
    return int(guarded([&]()->int64_t {get(id).app.run();return 0;}));
}
int neutrino_set_text(int64_t id,int64_t control,const char *value) {
    return int(guarded([&]()->int64_t {
        auto& s=get(id);auto i=s.controls.find(control);
        if(i==s.controls.end())throw std::runtime_error("stale or wrong-session control");
        i->second->setText(text(value));return 0;
    }));
}
}

extern "C" {
int neutrino_set_visible(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{control(get(id),cid).setVisible(v!=0);return 0;}));
}
int neutrino_set_enabled(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{control(get(id),cid).setEnabled(v!=0);return 0;}));
}
int neutrino_set_layout(int64_t id,int64_t cid,int x,int y,int w,int h) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);dimensions(w,h);
  if(x < -16384 || x > 16384 || y < -16384 || y > 16384)throw std::runtime_error("position outside bounds");
  c.setLayout(Neu_Layout{x,y,w,h});return 0;}));
}
int neutrino_set_checked(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{
  auto* c=dynamic_cast<Neu_CheckBox*>(&control(get(id),cid));
  if(!c)throw std::runtime_error("control is not checkable");
  c->setChecked(v!=0);return 0;}));
}
int neutrino_set_value(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);
  if(auto* p=dynamic_cast<Neu_Slider*>(&c))p->setValue(v);
  else if(auto* p=dynamic_cast<Neu_Spinner*>(&c))p->setValue(v);
  else if(auto* p=dynamic_cast<Neu_ProgressSquare*>(&c))p->setProgress(float(v)/100);
  else if(auto* p=dynamic_cast<Neu_ProgressBar*>(&c))p->setProgress(float(v)/100);
  else throw std::runtime_error("control does not accept a numeric value");
  return 0;}));
}
const char* neutrino_get_text(int64_t id,int64_t cid) {
 thread_local std::string result;
 if(guarded([&]()->int64_t{result=control(get(id),cid).text();return 0;})<0)return nullptr;
 return result.c_str();
}
int neutrino_pump(int64_t id) {
 return int(guarded([&]()->int64_t{
  auto& s=get(id);
  MSG message{};
  for(int count=0;count<128 && PeekMessageW(&message,nullptr,0,0,PM_REMOVE);++count) {
   if(message.message==WM_QUIT){s.app.quit();break;}
   TranslateMessage(&message);DispatchMessageW(&message);
  }
  int live=0;
  for(auto& entry:s.windows)if(entry.second->xid()) {
   ++live;entry.second->flushPendingRedraw();
  }
  return live;}));
}
int neutrino_poll_event(int64_t id) {
 return int(guarded([&]()->int64_t{
  auto& s=get(id);s.last={};
  if(!s.events.empty()){s.last=s.events.front();s.events.pop_front();}
  return s.last.type;}));
}
int64_t neutrino_event_control(int64_t id){return guarded([&]{return get(id).last.control;});}
int64_t neutrino_event_arg1(int64_t id){return guarded([&]{return get(id).last.a;});}
int64_t neutrino_event_arg2(int64_t id){return guarded([&]{return get(id).last.b;});}
int64_t neutrino_event_dropped(int64_t id){return guarded([&]{return get(id).dropped;});}
}

namespace {
Neu_Listbox& list(Session& s,int64_t cid) {
 auto* p=dynamic_cast<Neu_Listbox*>(&control(s,cid));
 if(!p)throw std::runtime_error("control does not support list data");
 return *p;
}
}
extern "C" {
int neutrino_append_item(int64_t id,int64_t cid,const char* value) {
 return int(guarded([&]()->int64_t{
  auto& c=list(get(id),cid);auto item=text(value);
  if(c.items().size()>=4096)throw std::runtime_error("list item count budget exceeded");
  size_t bytes=item.size();
  for(const auto& s:c.items())bytes+=s.size();
  if(bytes>4*1024*1024)throw std::runtime_error("list text budget exceeded");
  auto items=c.items();items.push_back(std::move(item));
  c.setItems(items);c.requestRedraw();return 0;}));
}
const char* neutrino_get_item(int64_t id,int64_t cid,int index) {
 thread_local std::string result;
 if(guarded([&]()->int64_t{
  auto& c=list(get(id),cid);
  if(index<0 || static_cast<size_t>(index)>=c.items().size())throw std::runtime_error("list index outside bounds");
  result=c.items()[static_cast<size_t>(index)];return 0;})<0)return nullptr;
 return result.c_str();
}
int neutrino_selected_index(int64_t id,int64_t cid) {
 return int(guarded([&]()->int64_t{return list(get(id),cid).selectedIndex();}));
}
int neutrino_set_content_size(int64_t id,int64_t cid,int width,int height) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);
  if(width<0||height<0||width>1048576||height>1048576)throw std::runtime_error("content size outside 0..1048576");
  c.setAutoScroll(true);c.setVirtualSize(width,height);return 0;}));
}
int neutrino_set_scroll(int64_t id,int64_t cid,int x,int y) {
 return int(guarded([&]()->int64_t{control(get(id),cid).setScrollOffset(x,y);return 0;}));
}
}

extern "C" {
int neutrino_get_value(int64_t id,int64_t cid) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);
  if(auto* p=dynamic_cast<Neu_Slider*>(&c))return p->value();
  if(auto* p=dynamic_cast<Neu_Spinner*>(&c))return p->value();
  if(auto* p=dynamic_cast<Neu_ProgressSquare*>(&c))return std::lround(p->progress()*100);
  if(auto* p=dynamic_cast<Neu_ProgressBar*>(&c))return std::lround(p->progress()*100);
  throw std::runtime_error("control has no numeric value");}));
}
int neutrino_get_checked(int64_t id,int64_t cid) {
 return int(guarded([&]()->int64_t{
  auto* p=dynamic_cast<Neu_CheckBox*>(&control(get(id),cid));
  if(!p)throw std::runtime_error("control is not checkable");
  return p->checked()?1:0;}));
}
int neutrino_is_visible(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return control(get(id),cid).visible()?1:0;}));}
int neutrino_is_enabled(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return control(get(id),cid).enabled()?1:0;}));}
int neutrino_item_count(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return list(get(id),cid).items().size();}));}
int neutrino_scroll_x(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return control(get(id),cid).scrollX();}));}
int neutrino_scroll_y(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return control(get(id),cid).scrollY();}));}
int neutrino_selected_count(int64_t id,int64_t cid) {return int(guarded([&]()->int64_t{return list(get(id),cid).selectedIndices().size();}));}
int neutrino_set_range(int64_t id,int64_t cid,int low,int high) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);
  if(low < -10000 || high > 10000 || low>high)throw std::runtime_error("range outside -10000..10000 or reversed");
  if(auto* p=dynamic_cast<Neu_Slider*>(&c)) {
   if(low==high)throw std::runtime_error("slider range must increase");
   p->setRange(low,high);
  } else if(auto* p=dynamic_cast<Neu_Spinner*>(&c))p->setRange(low,high);
  else throw std::runtime_error("control does not support ranges");
  return 0;}));
}
int neutrino_set_vertical(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{
  auto& c=control(get(id),cid);
  if(auto* p=dynamic_cast<Neu_Slider*>(&c))p->setVertical(v!=0);
  else if(auto* p=dynamic_cast<Neu_Separator*>(&c))p->setVertical(v!=0);
  else throw std::runtime_error("control does not support orientation");
  return 0;}));
}
int neutrino_set_multi_select(int64_t id,int64_t cid,int v) {
 return int(guarded([&]()->int64_t{
  auto& c=list(get(id),cid);
  if(dynamic_cast<Neu_ComboBox*>(&c))throw std::runtime_error("combo remains single-select");
  c.setMultiSelect(v!=0);return 0;}));
}
}
