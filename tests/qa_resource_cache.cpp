#include "../src/win32/Neu_ResourceCache.hpp"
#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <climits>
#include <set>
using namespace neutrino::detail;
struct Resource {
    static int live,created,destroyed;
    int id;
    explicit Resource(int value):id(value){++live;++created;}
    ~Resource(){--live;++destroyed;}
};
int Resource::live=0;int Resource::created=0;int Resource::destroyed=0;
int main() {
 {
  PinnedResourceCache<int,Resource,64> cache;
  auto pin=cache.acquire(0,[]{return std::make_shared<Resource>(0);});
  for(int i=0;i<10000;++i) {
   auto hit=cache.acquire(0,[]{throw std::runtime_error("cache miss");return std::shared_ptr<Resource>{};});
   assert(hit==pin && cache.size()==1 && Resource::created==1);
  }
  for(int i=1;i<=10000;++i) {
   auto value=cache.acquire(i,[&]{return std::make_shared<Resource>(i);});
   assert(value->id==i && cache.size()<=64 && Resource::live<=65);
  }
  assert(pin->id==0 && cache.size()==64 && Resource::live==65);
  auto missing=cache.acquire(10001,[]{return std::shared_ptr<Resource>{};});
  assert(!missing && cache.size()==64 && Resource::live==65);
  try {cache.acquire(10002,[]()->std::shared_ptr<Resource>{throw std::runtime_error("allocation failure");});assert(false);}
  catch(const std::runtime_error&) {}
  assert(cache.size()==64 && Resource::live==65);
  cache.clear();assert(cache.size()==0 && Resource::live==1 && pin->id==0);
  pin.reset();assert(Resource::live==0);
 }
 {
  PinnedResourceCache<int,Resource,2> cache;
  auto a=cache.acquire(1,[]{return std::make_shared<Resource>(1);});
  auto b=cache.acquire(2,[]{return std::make_shared<Resource>(2);});b.reset();
  cache.acquire(1,[]()->std::shared_ptr<Resource>{assert(false);return {};});
  cache.acquire(3,[]{return std::make_shared<Resource>(3);});
  // Key 2 was least recently used; a reacquire must create it again.
  int before=Resource::created;
  cache.acquire(2,[]{return std::make_shared<Resource>(2);});
  assert(Resource::created==before+1 && a->id==1);
 }
 assert(Resource::live==0 && Resource::created==Resource::destroyed);
 std::set<std::pair<int,unsigned>> keys;
 for(int flags=0;flags<32;++flags)for(int heading=0;heading<=7;++heading) {
  auto k=textFontKey(flags&1,flags&2,flags&4,flags&8,flags&16,heading);
  assert(k.height==(heading?heading*2-34:-16));
  assert(k.flags==unsigned(flags));keys.emplace(k.height,k.flags);
 }
 assert(keys.size()==256);
 assert(textFontKey(false,false,false,false,false,INT_MAX).height==INT_MAX);
 assert(textFontKey(false,false,false,false,false,INT_MIN).height==-16);
 printf("PASS: 10000 cache hits; 10000 churn keys; 64 resident/65 pinned bound; failure/LRU/clear lifetimes; 256 style keys; created=%d destroyed=%d\n",Resource::created,Resource::destroyed);
}
