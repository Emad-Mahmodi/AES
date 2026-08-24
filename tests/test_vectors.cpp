#include <algorithm>
#include "aes/aes.hpp"
#include "common/hex.hpp"
#include <cassert>
int main()
{
    auto k = common::hex_decode("000102030405060708090a0b0c0d0e0f1011121314151617");
    auto p = common::hex_decode("00112233445566778899aabbccddeeff");
    aes::Block b;
    copy(p.begin(), p.end(), b.begin());
    aes::AES a(k);
    auto c = a.encrypt_block(b);
    assert(common::hex_encode(c) == "dda97ca4864cdfe06eaf70a0ec0d7191");
}
