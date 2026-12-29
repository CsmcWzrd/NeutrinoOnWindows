#include <Neutrino/Neutrino.hpp>
#include "../src/win32/Neu_FontCache.hpp"
#include <cassert>
#include <cstdio>
using namespace neutrino;
using namespace neutrino::detail;
int main() {
 textFontCache().clear();
 const DWORD baseline=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
 HDC dc=CreateCompatibleDC(nullptr);assert(dc);
 HGDIOBJ original=GetCurrentObject(dc,OBJ_FONT);
 for(int cycle=0;cycle<8;++cycle) {
  auto pin=acquireTextFont(false,false,false,false,false,0);assert(pin);
  HFONT pinned=pin->handle;
  {
   SelectedFont selection(dc,pin);
   assert(GetCurrentObject(dc,OBJ_FONT)==pinned);
   for(int i=0;i<10000;++i)assert(acquireTextFont(false,false,false,false,false,0)==pin);
   for(int i=1;i<=1000;++i) {
    auto font=acquireTextFont(i&1,i&2,i&4,i&8,i&16,(i/32)%8);
    assert(font && GetObjectType(font->handle)==OBJ_FONT);
   }
   assert(GetObjectType(pinned)==OBJ_FONT);
   assert(GetCurrentObject(dc,OBJ_FONT)==pinned);
   textFontCache().clear();
   assert(GetObjectType(pinned)==OBJ_FONT);
  }
  assert(GetCurrentObject(dc,OBJ_FONT)==original);
  try {
   SelectedFont selection(dc,pin);
   pin.reset();
   assert(GetObjectType(pinned)==OBJ_FONT);
   throw 7;
  } catch(int) {}
  assert(GetCurrentObject(dc,OBJ_FONT)==original);
  pin.reset();
  assert(GetObjectType(pinned)==0);
 }
 DeleteDC(dc);textFontCache().clear();
 const DWORD final=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
 assert(final<=baseline);
 printf("PASS: Windows GDI font selection/restoration, pinned eviction/clear, 80000 hits, 8000 churn requests; GDI delta %ld\n",long(final)-long(baseline));
}
