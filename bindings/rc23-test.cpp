#include "neutrino_c.h"
#include <Neutrino/Neutrino.hpp>
#include <windowsx.h>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <thread>
#include <vector>
using namespace neutrino;
int main(){
 for(int cycle=0;cycle<4;++cycle){
 auto s=neutrino_open();assert(s>0);auto w=neutrino_window(s,1000,800,"RC23 bridge QA");assert(w>0);
 std::vector<int64_t> ids(20);
 for(int k=1;k<=19;++k){auto c=neutrino_control(s,w,k,10+(k%4)*220,10+(k/4)*130,200,110,"value");assert(c>0);ids[k]=c;
 assert(neutrino_set_text(s,c,"changed")==0 && !strcmp(neutrino_get_text(s,c),"changed"));
 assert(neutrino_set_visible(s,c,0)==0 && neutrino_is_visible(s,c)==0);assert(neutrino_set_visible(s,c,1)==0 && neutrino_is_visible(s,c)==1);
 assert(neutrino_set_enabled(s,c,0)==0 && neutrino_is_enabled(s,c)==0);assert(neutrino_set_enabled(s,c,1)==0);
 assert(neutrino_set_layout(s,c,10+(k%4)*220,10+(k/4)*130,200,110)==0);
 }
 for(int k:{5,7,8}){assert(neutrino_set_checked(s,ids[k],1)==0 && neutrino_get_checked(s,ids[k])==1);}
 for(int k:{9,10}){assert(neutrino_set_range(s,ids[k],-20,30)==0);assert(neutrino_set_value(s,ids[k],-7)==0 && neutrino_get_value(s,ids[k])==-7);}
 assert(neutrino_set_range(s,ids[9],0,0)<0);assert(neutrino_set_range(s,ids[10],4,4)==0);
 for(int k:{6,13}){assert(neutrino_set_value(s,ids[k],57)==0 && neutrino_get_value(s,ids[k])==57);}
 for(int k:{14,15}){assert(neutrino_append_item(s,ids[k],"one")==0);assert(neutrino_append_item(s,ids[k],"two")==0);assert(neutrino_item_count(s,ids[k])==2);assert(!strcmp(neutrino_get_item(s,ids[k],1),"two"));assert(neutrino_get_item(s,ids[k],-1)==nullptr);assert(neutrino_selected_index(s,ids[k])==-1);assert(neutrino_selected_count(s,ids[k])==0);}
 assert(neutrino_set_multi_select(s,ids[14],0)==0);assert(neutrino_set_multi_select(s,ids[15],1)<0);
 assert(neutrino_set_vertical(s,ids[9],1)==0);assert(neutrino_set_vertical(s,ids[19],1)==0);assert(neutrino_set_vertical(s,ids[18],1)<0);
 assert(neutrino_set_content_size(s,ids[16],2000,1800)==0);assert(neutrino_set_scroll(s,ids[16],40,60)==0);assert(neutrino_scroll_x(s,ids[16])==40 && neutrino_scroll_y(s,ids[16])==60);
 auto nested=neutrino_control(s,ids[16],16,50,50,180,160,"nested");assert(nested>0);assert(neutrino_control(s,nested,17,10,10,100,80,"editor")>0);assert(neutrino_control(s,ids[1],2,0,0,20,20,"bad")<0);
 std::thread foreign([&]{assert(neutrino_get_value(s,ids[9])<0);assert(strstr(neutrino_last_error(),"different thread"));});foreign.join();
 assert(neutrino_pump(s)==1);assert(neutrino_show(s,w)==0);assert(neutrino_pump(s)==1);
 while(neutrino_poll_event(s)){}assert(neutrino_event_control(s)==0 && neutrino_event_arg1(s)==0 && neutrino_event_arg2(s)==0);
 // Bounded event FIFO: 1100 text changes enqueue 1024 and count 76 drops.
 for(int i=0;i<1100;++i)assert(neutrino_set_text(s,ids[1],"event")==0);
 assert(neutrino_event_dropped(s)==76);int n=0;while(neutrino_poll_event(s)){assert(neutrino_event_control(s)==ids[1]);++n;}assert(n==1024);
 assert(neutrino_close(s)==0);assert(neutrino_close(s)<0);
 }
 puts("PASS RC23 bridge: 35 operations, 19 constructors, nested parents, events, state, ownership and teardown");
}
