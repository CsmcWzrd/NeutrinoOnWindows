#include <Neutrino/Neutrino.hpp>
#include <cassert>
#include <cstdio>
using namespace neutrino;
struct Probe : Neu_Control {
    int paints=0;
    void draw(Display*,Drawable dc,GC,const Neu_Theme& theme) override {
        ++paints; SetTextColor(dc,RGB(255,0,0));
        HGDIOBJ original=GetCurrentObject(dc,OBJ_FONT);
        for(int i=0;i<8;++i)
            drawTextColored(nullptr,dc,0,theme,"Renderer font cache",10,10+i*22,
                theme.text,i&1,i&2,false,false,false,i&4,i);
        assert(GetCurrentObject(dc,OBJ_FONT)==original);
        requestRedraw();
    }
};
int main() {
    Neu_Application app;assert(app.open());
    Neu_Window w(app,320,200,"Neutrino Windows QA");assert(w.create());
    auto p=std::make_shared<Probe>();w.add(p);w.show();
    w.redraw(); // Warm the bounded font cache before measuring steady-state handles.
    DWORD before=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
    for(int i=0;i<500;++i) { w.redraw();assert(!w.hasPendingRedraw()); }
    DWORD after=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
    assert(after<=before+2); assert(!GetUpdateRect(w.xid(),nullptr,FALSE));
    HWND id=w.xid();assert(w.create()&&w.xid()==id);
    w.close();assert(w.create());w.close();
    printf("PASS: 500 paints, no repaint loop; GDI delta %ld\n",long(after)-long(before));
}
