#include "common/hex.hpp"
#include <stdexcept>
namespace common
{
    static int v(char c)
    {
        if (c >= '0' && c <= '9')
            return c - '0';
        if (c >= 'a' && c <= 'f')
            return c - 'a' + 10;
        if (c >= 'A' && c <= 'F')
            return c - 'A' + 10;
        return -1;
    }
    std::vector<uint8_t> hex_decode(const std::string &s)
    {
        if (s.size() % 2)
            throw std::invalid_argument("hex length must be even");
        std::vector<uint8_t> o(s.size() / 2);
        for (size_t i = 0; i < o.size(); i++)
        {
            int a = v(s[2 * i]), b = v(s[2 * i + 1]);
            if (a < 0 || b < 0)
                throw std::invalid_argument("invalid hex");
            o[i] = uint8_t(a * 16 + b);
        }
        return o;
    }
    std::string hex_encode(std::span<const uint8_t> d)
    {
        static const char *h = "0123456789abcdef";
        std::string s;
        for (auto x : d)
        {
            s += h[x >> 4];
            s += h[x & 15];
        }
        return s;
    }
}
