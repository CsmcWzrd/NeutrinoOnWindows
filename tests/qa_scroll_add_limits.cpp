// Private Neutrino arithmetic regression; original proprietary notice applies.
#include <Neutrino/Neutrino.hpp>
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <cstdio>
using namespace neutrino;
static int bounded(int64_t n){return int(std::max(int64_t(std::numeric_limits<int>::min()),std::min(int64_t(std::numeric_limits<int>::max()),n)));}
int main(){const int low=std::numeric_limits<int>::min(),high=std::numeric_limits<int>::max();const int values[]={low,low+1,-100,0,100,high-1,high};int cases=0,failures=0,converted=0,clamped=0;
for(int px:values)for(int py:values)for(int cx:values)for(int cy:values){
 auto scroll=std::make_shared<Neu_ScrollWindow>(Neu_Layout{px,py,100,100});auto child=std::make_shared<Neu_Label>(Neu_Layout{cx,cy,13,17});const bool convert=cx>=px&&cy>=py;const int ex=convert?bounded(int64_t(cx)-px):cx,ey=convert?bounded(int64_t(cy)-py):cy;converted+=convert;clamped+=convert&&(int64_t(cx)-px>high||int64_t(cy)-py>high);
 scroll->add(child);const auto actual=child->layout();bool ok=actual.left==ex&&actual.top==ey&&actual.width==13&&actual.height==17&&scroll->children().size()==1&&scroll->children()[0]==child;
 if(!ok&&failures<12)printf("parent=(%d,%d) child=(%d,%d) expected=(%d,%d) actual=(%d,%d)\n",px,py,cx,cy,ex,ey,actual.left,actual.top);++cases;failures+=!ok;
}
printf("scroll_add_cases=%d conversions=%d saturated_cases=%d failures=%d\n",cases,converted,clamped,failures);return failures?1:0;}
