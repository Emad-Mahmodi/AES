#pragma once
#include "aes/aes.hpp"
#include <span>
#include <vector>
namespace aes {
std::vector<std::uint8_t> pkcs7_pad(std::span<const std::uint8_t> data);
std::vector<std::uint8_t> pkcs7_unpad(std::span<const std::uint8_t> data);
std::vector<std::uint8_t> cbc_encrypt(std::span<const std::uint8_t> data, const AES&, const Block& iv);
std::vector<std::uint8_t> cbc_decrypt(std::span<const std::uint8_t> data, const AES&, const Block& iv);
std::vector<std::uint8_t> ctr_crypt(std::span<const std::uint8_t> data, const AES&, Block counter);
}
