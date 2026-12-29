#include "neutrino_c.h"
#include <cassert>
#include <cstring>
#include <thread>
#include <cstdio>
int main() {
    for(int i=0;i<4;++i) {
        auto session=neutrino_open();assert(session>0);
        assert(neutrino_open()==0);assert(std::strlen(neutrino_last_error())>0);
        assert(neutrino_window(session,0,20,"bad")<0);
        assert(neutrino_window(session,20,20,nullptr)<0);
        assert(neutrino_window(-1,20,20,"bad")<0);
        auto w=neutrino_window(session,400,300,"Bridge QA");assert(w>0);
        assert(neutrino_control(session,w,99,1,1,20,20,"bad")<0);
        for(int kind=1;kind<=6;++kind) {
            auto c=neutrino_control(session,w,kind,5,kind*30,200,25,"hello");assert(c>0);
            assert(neutrino_set_text(session,c,"updated")==0);
            assert(neutrino_set_text(session,c,nullptr)<0);
            assert(neutrino_show(session,c)<0);
        }
        std::thread worker([&]{assert(neutrino_show(session,w)<0);});worker.join();
        assert(neutrino_close(session)==0);assert(neutrino_close(session)<0);
        assert(neutrino_show(session,w)<0);
    }
    puts("PASS: bridge lifetime, stale handles, wrong kinds, budgets, null text and UI-thread ownership");
}
