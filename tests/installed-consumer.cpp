#include <Neutrino/Neutrino.hpp>
#include <neutrino_c.h>
#include <cstdio>
int main(){
 auto theme=neutrino::Neu_Theme::MaterialDark();(void)theme;
 const auto s=neutrino_open();if(s<=0)return 1;
 const auto w=neutrino_window(s,300,200,"Installed RC23 consumer");
 const auto c=neutrino_control(s,w,18,20,20,200,35,"RC23 imported libraries");
 if(w<=0 || c<=0 || neutrino_set_enabled(s,c,1)!=0){neutrino_close(s);return 2;}
 if(neutrino_close(s)!=0)return 3;
 puts("PASS installed RC23 Neutrino imported targets");return 0;
}
