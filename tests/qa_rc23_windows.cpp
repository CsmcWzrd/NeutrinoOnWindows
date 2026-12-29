// Neutrino Windows RC23 regression; original proprietary notice applies.
#include <Neutrino/Neutrino.hpp>
#include <windowsx.h>
#include <cassert>
#include <cstdio>
#include <limits>
#include <vector>
using namespace neutrino;
static int checks=0;
#define CHECK(x) do{++checks;if(!(x)){printf("FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
struct Events {int focus=0,blur=0,click=0,key=0,text=0,scroll=0;bool disable=false,readonly=false;std::vector<int> order;};
static Neu_Callbacks callbacks(Events& e){Neu_Callbacks c{};c.userData=&e;
 c.onFocus=[](Neu_Control*,void* p){++static_cast<Events*>(p)->focus;};
 c.onBlur=[](Neu_Control*,void* p){++static_cast<Events*>(p)->blur;};
 c.onClick=[](Neu_Control*,void* p){++static_cast<Events*>(p)->click;};
 c.onScroll=[](Neu_Control*,int,int,void* p){++static_cast<Events*>(p)->scroll;};
 c.onTextChanged=[](Neu_Control*,const char*,void* p){auto& e=*static_cast<Events*>(p);++e.text;e.order.push_back(2);};
 c.onKeyDown=[](Neu_Control* c,KeySym,unsigned,void* p){auto& e=*static_cast<Events*>(p);++e.key;e.order.push_back(1);if(e.disable)c->setEnabled(false);if(e.readonly)if(auto* r=dynamic_cast<Neu_RichTextCode*>(c))r->setReadOnly(true);};return c;}
static void event(Neu_Window& w,UINT msg,int x=0,int y=0,WPARAM key=0){XEvent e{};e.message=msg;e.x=x;e.y=y;e.wParam=key;w.handleXEvent(e);}
static void click(Neu_Window& w,int x,int y){event(w,WM_LBUTTONDOWN,x,y);event(w,WM_LBUTTONUP,x,y);}
static void key(Neu_Window& w,WPARAM vk,WPARAM ch=0){event(w,WM_KEYDOWN,0,0,vk);if(ch)event(w,WM_CHAR,0,0,ch);}
struct ClosePaint:Neu_Control{using Neu_Control::Neu_Control;void draw(Display*,Drawable,GC,const Neu_Theme&)override{parent()->close();}};
int main(){
 Neu_Application app;CHECK(app.open());
 {
 Events e;Neu_Window w(app,500,400,"RC23 focus/capture");CHECK(w.create());
 auto b=std::make_shared<Neu_Button>(Neu_Layout{20,20,150,35});b->setCallbacks(callbacks(e));w.add(b);
 event(w,WM_MOUSEMOVE,30,30);CHECK(e.focus==0 && e.blur==0);
 click(w,30,30);CHECK(e.focus==1 && e.click==1 && b->focused());
 event(w,WM_MOUSELEAVE);CHECK(e.blur==0 && b->focused());
 b->setEnabled(false);CHECK(e.blur==1 && !b->focused());
 b->setEnabled(true);event(w,WM_LBUTTONUP,30,30);CHECK(e.click==1 && !b->focused());
 event(w,WM_LBUTTONDOWN,30,30);b->setVisible(false);b->setVisible(true);event(w,WM_LBUTTONUP,30,30);CHECK(e.click==1 && e.blur==2);
 event(w,WM_LBUTTONDOWN,30,30);event(w,WM_CANCELMODE);event(w,WM_LBUTTONUP,30,30);CHECK(e.click==1);
 click(w,30,30);CHECK(e.click==2);
 event(w,WM_LBUTTONDOWN,30,30);event(w,WM_CAPTURECHANGED);event(w,WM_LBUTTONUP,30,30);CHECK(e.click==2);
 event(w,WM_LBUTTONDOWN,30,30);event(w,WM_MOUSEMOVE,400,300);event(w,WM_MOUSELEAVE);event(w,WM_MOUSEMOVE,30,30);event(w,WM_LBUTTONUP,30,30);CHECK(e.click==3);
 int blur=e.blur;w.close();CHECK(e.blur==blur+1);w.close();CHECK(e.blur==blur+1);
 }
 for(int depth=1;depth<=3;++depth){
 Events e;Neu_Window w(app,700,600,"RC23 nested input");CHECK(w.create());
 std::shared_ptr<Neu_ScrollWindow> outer,last;int x=0,y=0;
 for(int level=0;level<depth;++level){auto s=std::make_shared<Neu_ScrollWindow>(Neu_Layout{30,35,400,350});s->setAutoScroll(true);s->setContentSize(900,900);s->setScrollOffset(10,15);
  if(!last){w.add(s);outer=s;}else last->Neu_Placement::add(s);last=s;x+=30+4-10;y+=35+4-15;}
 auto b=std::make_shared<Neu_Button>(Neu_Layout{100,100,140,30});b->setCallbacks(callbacks(e));last->Neu_Placement::add(b);x+=110;y+=110;
 click(w,x,y);CHECK(e.click==1 && e.focus==1);
 event(w,WM_LBUTTONDOWN,x,y);outer->setEnabled(false);CHECK(!b->focused() && e.blur==1);outer->setEnabled(true);event(w,WM_LBUTTONUP,x,y);CHECK(e.click==1);
 click(w,x,y);CHECK(e.click==2);
 event(w,WM_LBUTTONDOWN,x,y);event(w,WM_LBUTTONUP,1,1);CHECK(e.click==2);
 outer->setContentSize(2000,1900);outer->setScrollOffset(17,23);
 HDC dc=CreateCompatibleDC(nullptr);HBITMAP bm=CreateBitmap(700,600,1,32,nullptr);auto old=SelectObject(dc,bm);
 w.paint(dc);CHECK(outer->virtualSize().width>=2000 && outer->scrollX()==17 && outer->scrollY()==23);
 b->setVisible(false);w.paint(dc);CHECK(outer->virtualSize().width>=2000 && outer->scrollX()==17);
 SelectObject(dc,old);DeleteObject(bm);DeleteDC(dc);
 }
 {
 Events e;Neu_Window w(app,500,300,"RC23 text callbacks");CHECK(w.create());auto t=std::make_shared<Neu_Textbox>(Neu_Layout{20,20,300,35});w.add(t);t->setCallbacks(callbacks(e));click(w,40,30);e.order.clear();key(w,'A','a');CHECK(t->text()=="a" && e.key==1 && e.order==std::vector<int>({1,2}));
 e.disable=true;key(w,'B','b');CHECK(t->text()=="a" && e.key==2 && !t->focused());
 }
 for(int kind=0;kind<2;++kind){
 Events e;Neu_Window w(app,600,400,"RC23 editor navigation");CHECK(w.create());std::shared_ptr<Neu_Multilinetextbox> t;
 if(kind)t=std::make_shared<Neu_RichTextCode>(Neu_Layout{20,20,500,300});else t=std::make_shared<Neu_Multilinetextbox>(Neu_Layout{20,20,500,300});
 t->setText("alpha\nbeta\ngamma");w.add(t);t->setCallbacks(callbacks(e));click(w,90,80);
 for(WPARAM vk:{WPARAM(VK_HOME),WPARAM(VK_END),WPARAM(VK_UP),WPARAM(VK_DOWN),WPARAM(VK_PRIOR),WPARAM(VK_NEXT),WPARAM(VK_LEFT),WPARAM(VK_RIGHT),WPARAM(VK_INSERT),WPARAM(VK_DELETE)}){int before=e.key;key(w,vk);CHECK(e.key==before+1);}
 e.order.clear();key(w,VK_BACK,'\b');CHECK(e.key==11);CHECK(!e.order.empty() && e.order.front()==1);
 if(kind){auto* r=static_cast<Neu_RichTextCode*>(t.get());r->setText("unchanged");r->setSelection(0,3);e.readonly=true;
  auto before=r->text();const auto sel=r->selectionEnd();const bool insert=r->insertMode();
  for(WPARAM vk:{WPARAM(VK_BACK),WPARAM(VK_DELETE),WPARAM(VK_INSERT),WPARAM(VK_HOME),WPARAM(VK_UP),WPARAM(VK_RETURN),WPARAM('X')}){
   r->setReadOnly(false);int count=e.key;key(w,vk,vk==VK_BACK?'\b':(vk==VK_RETURN?'\r':(vk=='X'?'x':0)));
   CHECK(r->readOnly() && r->text()==before && r->selectionEnd()==sel && r->insertMode()==insert && e.key==count+1);
  }
 }
 }
 {
 Events e;Neu_Window w(app,500,350,"RC23 widgets");CHECK(w.create());auto list=std::make_shared<Neu_Listbox>(Neu_Layout{20,20,150,65});std::vector<std::string> items(100,"item");list->setItems(items);list->setMultiSelect(false);list->setCallbacks(callbacks(e));w.add(list);
 event(w,WM_MOUSEWHEEL,30,30,MAKEWPARAM(0,short(-WHEEL_DELTA)));CHECK(list->scrollY()>0 && e.scroll==1);
 list->setScrollOffset(0,0);int count=e.scroll;list->setScrollOffset(0,0);CHECK(e.scroll==count);
 click(w,30,30);CHECK(list->selectedIndices().size()==1);
 auto combo=std::make_shared<Neu_ComboBox>(Neu_Layout{210,20,180,30});combo->setItems(items);combo->setCallbacks(callbacks(e));w.add(combo);click(w,220,30);CHECK(combo->isDropDownOpen());
 count=e.scroll;event(w,WM_MOUSEWHEEL,220,70,MAKEWPARAM(0,short(-WHEEL_DELTA)));CHECK(e.scroll==count+1 && combo->isDropDownOpen());
 auto slider=std::make_shared<Neu_Slider>(Neu_Layout{20,160,200,35});w.add(slider);click(w,30,170);event(w,WM_LBUTTONDOWN,60,170);event(w,WM_CANCELMODE);int value=slider->value();event(w,WM_MOUSEMOVE,210,170);CHECK(slider->value()==value);
 }
 {
 Neu_Window w(app,300,200,"RC23 external destroy");CHECK(w.create());Events e;auto t=std::make_shared<Neu_Textbox>(Neu_Layout{10,10,150,35});t->setCallbacks(callbacks(e));w.add(t);click(w,20,20);DestroyWindow(w.xid());CHECK(!w.xid() && e.blur==1 && !t->focused());w.close();
 }
 {
 Events e;Neu_Window w(app,400,300,"RC23 link/separator");CHECK(w.create());
 auto link=std::make_shared<Neu_LinkLabel>(Neu_Layout{20,20,200,30});link->setText("Link");link->setCallbacks(callbacks(e));w.add(link);click(w,30,30);key(w,'Z');CHECK(e.click==1 && e.focus==1 && e.key==1 && link->text()=="Link");
 link->setEnabled(false);CHECK(e.blur==1);click(w,30,30);CHECK(e.click==1);
 Neu_Separator separator(Neu_Layout{0,0,80,80});HDC dc=CreateCompatibleDC(nullptr);HBITMAP bmp=CreateBitmap(80,80,1,32,nullptr);auto old=SelectObject(dc,bmp);RECT r{0,0,80,80};FillRect(dc,&r,GetSysColorBrush(COLOR_WINDOW));separator.draw(nullptr,dc,dc,w.theme());COLORREF horizontal=GetPixel(dc,5,40);FillRect(dc,&r,GetSysColorBrush(COLOR_WINDOW));separator.setVertical(true);separator.draw(nullptr,dc,dc,w.theme());CHECK(GetPixel(dc,5,40)!=horizontal);SelectObject(dc,old);DeleteObject(bmp);DeleteDC(dc);
 }
 {
 Neu_Window w(app,300,200,"RC23 close during paint");CHECK(w.create());w.add(std::make_shared<ClosePaint>(Neu_Layout{10,10,100,30}));HDC dc=CreateCompatibleDC(nullptr);HBITMAP bmp=CreateBitmap(300,200,1,32,nullptr);auto old=SelectObject(dc,bmp);w.paint(dc);CHECK(!w.xid());SelectObject(dc,old);DeleteObject(bmp);DeleteDC(dc);
 }
 printf("PASS RC23 Win32 input/editor/scroll checks=%d\n",checks);return 0;
}
