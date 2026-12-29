#include "../src/win32/Neu_Coordinate.hpp"
#include <cassert>
#include <cstdio>
using namespace neutrino::detail;
int main(){
 const int lo=std::numeric_limits<int>::min(),hi=std::numeric_limits<int>::max();
 const int values[]={lo,lo+1,-100,0,100,hi-1,hi};int cases=0;
 for(int px:values)for(int py:values)for(int cx:values)for(int cy:values){
  if(cx>=px && cy>=py){assert(contentCoordinate(cx,px)==int(std::min<int64_t>(hi,int64_t(cx)-px)));assert(contentCoordinate(cy,py)==int(std::min<int64_t>(hi,int64_t(cy)-py)));}
  ++cases;
 }
 assert(boundedCoordinate(INT64_MIN)==lo);assert(boundedCoordinate(INT64_MAX)==hi);
 assert(boundedCoordinate(int64_t(lo)-100)==lo);assert(boundedCoordinate(int64_t(hi)+100)==hi);
 puts("PASS production coordinate policy: 2401 boundary combinations plus int64 saturation");return cases==2401?0:1;
}
