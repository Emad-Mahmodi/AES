#include <algorithm>
#include "aes/aes.hpp"
#include "common/hex.hpp"
#include <cassert>
#include <iostream>
int main()
{
    auto k = common::hex_decode("000102030405060708090a0b0c0d0e0f");
    auto p = common::hex_decode("00112233445566778899aabbccddeeff");
    aes::Block b;
    std::copy(p.begin(), p.end(), b.begin());
    aes::AES a(k);
    auto c = a.encrypt_block(b);
    assert(common::hex_encode(c) == "69c4e0d86a7b0430d8cdb78070b4c55a");
    assert(a.decrypt_block(c) == b);
    std::cout << "AES block test: OK\n";
}
