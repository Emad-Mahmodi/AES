#include "aes/aes.hpp"
#include "aes/modes.hpp"
#include "aes/gcm.hpp"
#include "common/hex.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
using namespace std;
int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cerr << "usage: aes_cli <encrypt|decrypt> --key HEX --data HEX [--mode ECB|CBC|CTR]\n";
        return 1;
    }
    string op = argv[1], keyh, datah, mode = "ECB", ivh;
    for (int i = 2; i < argc; i++)
    {
        string x = argv[i];
        auto need = [&]()
        { return i + 1 < argc ? string(argv[++i]) : string(); };
        if (x == "--key")
            keyh = need();
        else if (x == "--data")
            datah = need();
        else if (x == "--mode")
            mode = need();
        else if (x == "--iv")
            ivh = need();
    }
    try
    {
        auto k = common::hex_decode(keyh), d = common::hex_decode(datah);
        aes::AES a(k);
        vector<uint8_t> o;
        if (mode == "ECB")
        {
            if (op == "encrypt")
            {
                auto p = aes::pkcs7_pad(d);
                o.resize(p.size());
                for (size_t i = 0; i < p.size(); i += 16)
                {
                    aes::Block b;
                    copy_n(p.begin() + i, 16, b.begin());
                    auto z = a.encrypt_block(b);
                    copy(z.begin(), z.end(), o.begin() + i);
                }
            }
            else
            {
                if (d.size() % 16)
                    throw runtime_error("ECB ciphertext must be block aligned");
                o.resize(d.size());
                for (size_t i = 0; i < d.size(); i += 16)
                {
                    aes::Block b;
                    copy_n(d.begin() + i, 16, b.begin());
                    auto z = a.decrypt_block(b);
                    copy(z.begin(), z.end(), o.begin() + i);
                }
                o = aes::pkcs7_unpad(o);
            }
        }
        else
        {
            auto iv = common::hex_decode(ivh);
            if (iv.size() != 16)
                throw runtime_error("IV/counter must be 16 bytes");
            aes::Block b;
            copy(iv.begin(), iv.end(), b.begin());
            o = mode == "CBC" ? (op == "encrypt" ? aes::cbc_encrypt(d, a, b) : aes::cbc_decrypt(d, a, b)) : aes::ctr_crypt(d, a, b);
        }
        cout << common::hex_encode(o) << "\n";
        return 0;
    }
    catch (const exception &e)
    {
        cerr << "error: " << e.what() << "\n";
        return 2;
    }
}
