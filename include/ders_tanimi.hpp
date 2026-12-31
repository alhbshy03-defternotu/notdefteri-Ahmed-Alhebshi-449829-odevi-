#pragma once

#include <ostream>
#include <string>

namespace okul {

struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;
};

std::ostream& operator<<(std::ostream& os, const DersTanimi& d);

}  // namespace okul
