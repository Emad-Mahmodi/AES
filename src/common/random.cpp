#include "common/random.hpp"
#include <random>
namespace common
{
    std::vector<uint8_t> random_bytes(size_t n)
    {
        std::random_device rd;
        std::vector<uint8_t> v(n);
        for (auto &x : v)
            x = uint8_t(rd());
        return v;
    }
}
