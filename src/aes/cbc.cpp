#include "aes/modes.hpp"
#include <stdexcept>
namespace aes
{
    std::vector<uint8_t> pkcs7_pad(std::span<const uint8_t> d)
    {
        size_t p = 16 - d.size() % 16;
        std::vector<uint8_t> o(d.begin(), d.end());
        o.insert(o.end(), p, uint8_t(p));
        return o;
    }
    std::vector<uint8_t> pkcs7_unpad(std::span<const uint8_t> d)
    {
        if (d.empty() || d.size() % 16)
            return {};
        uint8_t p = d.back();
        if (!p || p > 16 || p > d.size())
            return {};
        for (size_t i = 0; i < p; i++)
            if (d[d.size() - 1 - i] != p)
                return {};
        return {d.begin(), d.end() - p};
    }
    std::vector<uint8_t> cbc_encrypt(std::span<const uint8_t> d, const AES &a, const Block &iv)
    {
        auto p = pkcs7_pad(d);
        std::vector<uint8_t> o(p.size());
        Block prev = iv;
        for (size_t i = 0; i < p.size(); i += 16)
        {
            Block b;
            for (int j = 0; j < 16; j++)
                b[j] = p[i + j] ^ prev[j];
            b = a.encrypt_block(b);
            for (int j = 0; j < 16; j++)
                o[i + j] = b[j];
            prev = b;
        }
        return o;
    }
    std::vector<uint8_t> cbc_decrypt(std::span<const uint8_t> d, const AES &a, const Block &iv)
    {
        if (d.empty() || d.size() % 16)
            return {};
        std::vector<uint8_t> p(d.size());
        Block prev = iv;
        for (size_t i = 0; i < d.size(); i += 16)
        {
            Block in;
            for (int j = 0; j < 16; j++)
                in[j] = d[i + j];
            auto b = a.decrypt_block(in);
            for (int j = 0; j < 16; j++)
                p[i + j] = b[j] ^ prev[j];
            prev = in;
        }
        return pkcs7_unpad(p);
    }
}
