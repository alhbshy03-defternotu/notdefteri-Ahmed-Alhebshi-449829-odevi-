#include "ders_tanimi.hpp"

namespace okul {

std::ostream& operator<<(std::ostream& os, const DersTanimi& d) {
    return os << d.kod << ' ' << d.ad << " (" << d.kredi << " kredi)";
}

}  // namespace okul
