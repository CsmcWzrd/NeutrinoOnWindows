#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
namespace neutrino { namespace detail {
inline int boundedCoordinate(int64_t n) {
    return int(std::clamp<int64_t>(n,std::numeric_limits<int>::min(),std::numeric_limits<int>::max()));
}
inline int contentCoordinate(int value,int origin) {return boundedCoordinate(int64_t(value)-origin);}
}}
