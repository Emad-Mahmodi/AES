#include <vector>
#include "aes/aes.hpp"
#include "aes/modes.hpp"
#include <cassert>
#include <string>
int main()
{
    std::vector<uint8_t> k(32, 0x11), d = {'h', 'e', 'l', 'l', 'o'};
    aes::AES a(k);
    aes::Block iv{};
    auto c = aes::cbc_encrypt(d, a, iv);
    assert(aes::cbc_decrypt(c, a, iv) == d);
    auto x = aes::ctr_crypt(d, a, iv);
    assert(aes::ctr_crypt(x, a, iv) == d);
}
