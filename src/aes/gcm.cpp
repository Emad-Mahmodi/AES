#include "aes/gcm.hpp"
#include <stdexcept>
#include <algorithm>
namespace aes
{
    static Block xorblock(const Block &a, const Block &b)
    {
        Block r;
        for (int i = 0; i < 16; i++)
            r[i] = a[i] ^ b[i];
        return r;
    }
    static Block gmul(Block X, Block Y)
    {
        Block Z{};
        for (int i = 0; i < 128; i++)
        {
            if ((X[i / 8] >> (7 - i % 8)) & 1)
                Z = xorblock(Z, Y);
            bool lsb = Y[15] & 1;
            for (int j = 15; j > 0; j--)
                Y[j] = (Y[j] >> 1) | ((Y[j - 1] & 1) << 7);
            Y[0] >>= 1;
            if (lsb)
                Y[0] ^= 0xe1;
        }
        return Z;
    }
    static Block ghash(std::span<const uint8_t> x, const Block &H)
    {
        Block y{};
        for (size_t i = 0; i < x.size(); i += 16)
        {
            Block b{};
            auto n = std::min<size_t>(16, x.size() - i);
            std::copy_n(x.begin() + i, n, b.begin());
            y = gmul(xorblock(y, b), H);
        }
        return y;
    }
    static void put64(Block &b, int off, uint64_t v)
    {
        for (int i = 7; i >= 0; i--)
            b[off + 7 - i] = uint8_t(v >> (8 * i));
    }
    GCMResult gcm_encrypt(std::span<const uint8_t> p, std::span<const uint8_t> aad, const AES &a, std::span<const uint8_t> nonce)
    {
        Block H = a.encrypt_block(Block{}), J0{};
        if (nonce.size() == 12)
        {
            std::copy(nonce.begin(), nonce.end(), J0.begin());
            J0[15] = 1;
        }
        else
        {
            std::vector<uint8_t> v(nonce.begin(), nonce.end());
            size_t pad = (16 - v.size() % 16) % 16;
            v.insert(v.end(), pad, 0);
            Block len{};
            put64(len, 8, nonce.size() * 8);
            v.insert(v.end(), len.begin(), len.end());
            J0 = ghash(v, H);
        }
        Block ctr = J0;
        auto inc = [&](Block &b)
        {for(int i=15;i>=12;i--)if(++b[i])break; };
        GCMResult r;
        r.ciphertext.resize(p.size());
        for (size_t i = 0; i < p.size(); i += 16)
        {
            inc(ctr);
            auto k = a.encrypt_block(ctr);
            auto n = std::min<size_t>(16, p.size() - i);
            for (size_t j = 0; j < n; j++)
                r.ciphertext[i + j] = p[i + j] ^ k[j];
        }
        std::vector<uint8_t> s(aad.begin(), aad.end());
        s.insert(s.end(), (16 - s.size() % 16) % 16, 0);
        s.insert(s.end(), r.ciphertext.begin(), r.ciphertext.end());
        s.insert(s.end(), (16 - r.ciphertext.size() % 16) % 16, 0);
        Block lens{};
        put64(lens, 0, aad.size() * 8);
        put64(lens, 8, r.ciphertext.size() * 8);
        s.insert(s.end(), lens.begin(), lens.end());
        auto tag = ghash(s, H);
        auto e = a.encrypt_block(J0);
        for (int i = 0; i < 16; i++)
            r.tag[i] = tag[i] ^ e[i];
        return r;
    }
    std::vector<uint8_t> gcm_decrypt(std::span<const uint8_t> c, std::span<const uint8_t> aad, std::span<const uint8_t, 16> tag, const AES &a, std::span<const uint8_t> nonce)
    {
        auto r = gcm_encrypt(c, aad, a, nonce); // derive expected tag via CTR involution is not valid; recompute GHASH on ciphertext below
        Block H = a.encrypt_block(Block{}), J0{};
        if (nonce.size() == 12)
        {
            std::copy(nonce.begin(), nonce.end(), J0.begin());
            J0[15] = 1;
        }
        else
            throw std::invalid_argument("non-12-byte nonce decryption not supported");
        std::vector<uint8_t> s(aad.begin(), aad.end());
        s.insert(s.end(), (16 - s.size() % 16) % 16, 0);
        s.insert(s.end(), c.begin(), c.end());
        s.insert(s.end(), (16 - c.size() % 16) % 16, 0);
        Block lens{};
        put64(lens, 0, aad.size() * 8);
        put64(lens, 8, c.size() * 8);
        s.insert(s.end(), lens.begin(), lens.end());
        auto g = ghash(s, H), e = a.encrypt_block(J0);
        for (int i = 0; i < 16; i++)
            if (uint8_t(g[i] ^ e[i]) != tag[i])
                throw std::runtime_error("GCM authentication failed");
        Block ctr = J0;
        auto inc = [&](Block &b)
        {for(int i=15;i>=12;i--)if(++b[i])break; };
        std::vector<uint8_t> p(c.size());
        for (size_t i = 0; i < c.size(); i += 16)
        {
            inc(ctr);
            auto k = a.encrypt_block(ctr);
            auto n = std::min<size_t>(16, c.size() - i);
            for (size_t j = 0; j < n; j++)
                p[i + j] = c[i + j] ^ k[j];
        }
        return p;
    }
}
