#include "aes/modes.hpp"
#include <algorithm>
namespace aes
{
    static void inc(Block &c)
    {
        for (int i = 15; i >= 0; i--)
            if (++c[i])
                break;
    }
    std::vector<uint8_t> ctr_crypt(std::span<const uint8_t> d, const AES &a, Block c)
    {
        std::vector<uint8_t> o(d.size());
        for (size_t i = 0; i < d.size(); i += 16)
        {
            auto k = a.encrypt_block(c);
            inc(c);
            auto n = std::min<size_t>(16, d.size() - i);
            for (size_t j = 0; j < n; j++)
                o[i + j] = d[i + j] ^ k[j];
        }
        return o;
    }
}
