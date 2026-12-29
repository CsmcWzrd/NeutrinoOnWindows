// Private renderer support; covered by the package's proprietary notice.
#pragma once
#include <cstddef>
#include <cstdint>
#include <list>
#include <memory>
#include <utility>
#include <algorithm>
#include <limits>

namespace neutrino { namespace detail {
// Cache residency is bounded. Returned shared leases pin resources across
// eviction/clear, until the caller has restored any native selection.
template<class Key, class Resource, std::size_t Capacity>
class PinnedResourceCache {
    static_assert(Capacity > 0, "cache capacity must be positive");
    std::list<std::pair<Key, std::shared_ptr<Resource>>> entries_;
public:
    template<class Factory>
    std::shared_ptr<Resource> acquire(const Key& key, Factory factory) {
        for(auto i=entries_.begin();i!=entries_.end();++i) {
            if(i->first==key) {
                auto value=i->second;
                entries_.splice(entries_.begin(),entries_,i);
                return value;
            }
        }
        auto value=factory();
        if(!value)return {};
        entries_.emplace_front(key,value);
        if(entries_.size()>Capacity)entries_.pop_back();
        return value;
    }
    void clear() noexcept { entries_.clear(); }
    std::size_t size() const noexcept { return entries_.size(); }
};
struct FontKey {
    int height;
    unsigned flags;
    bool operator==(const FontKey& rhs) const noexcept {
        return height==rhs.height && flags==rhs.flags;
    }
};
inline FontKey textFontKey(bool bold,bool italic,bool underline,bool strike,
                           bool mono,int heading) noexcept {
    // Preserve normal/H1-H7 metrics and avoid overflow for arbitrary integers.
    const int64_t height=heading>0?int64_t(heading)*2-34:-16;
    return {static_cast<int>(std::clamp<int64_t>(height,
                std::numeric_limits<int>::min(),std::numeric_limits<int>::max())),
            unsigned(bold)|(unsigned(italic)<<1)|(unsigned(underline)<<2)|
            (unsigned(strike)<<3)|(unsigned(mono)<<4)};
}
} }
