// RC23 C-compatible API showcase; original proprietary notice applies.
#include "neutrino_c.h"
#include <cstdio>
int main(){
 auto s=neutrino_open();if(s<=0){puts(neutrino_last_error());return 1;}
 auto w=neutrino_window(s,1100,820,"Neutrino GUI for Windows - RC23");
 const char* names[]={"","Label","Button","Textbox","Multiline\ntext","Check box","Progress square","Radio button","Toggle","Slider","Spinner","Password","Multiline\nlabel","Progress bar","List box","Combo box","Scroll window","Rich text code\nint main() { return 0; }","Link label","Separator"};
 for(int k=1;k<=19;++k){int column=(k-1)%4,row=(k-1)/4;auto c=neutrino_control(s,w,k,20+column*265,20+row*155,245,130,names[k]);
  if(c<0){puts(neutrino_last_error());neutrino_close(s);return 1;}
  if(k==6||k==13)neutrino_set_value(s,c,67);
  if(k==9||k==10){neutrino_set_range(s,c,-10,100);neutrino_set_value(s,c,42);}
  if(k==14||k==15)for(int i=0;i<12;++i){char item[80];std::snprintf(item,sizeof(item),"Windows RC23 item %d",i+1);neutrino_append_item(s,c,item);}
  if(k==16){neutrino_set_content_size(s,c,600,500);neutrino_control(s,c,2,30,30,150,35,"Nested button");neutrino_control(s,c,18,30,100,150,30,"Nested link");}
 }
 neutrino_show(s,w);neutrino_run(s);return neutrino_close(s);
}
