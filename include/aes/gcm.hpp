#pragma once
#include "aes/aes.hpp"
#include <span>
#include <vector>
namespace aes {
struct GCMResult { std::vector<std::uint8_t> ciphertext; std::array<std::uint8_t,16> tag{}; };
GCMResult gcm_encrypt(std::span<const std::uint8_t> plaintext, std::span<const std::uint8_t> aad,
                      const AES& cipher, std::span<const std::uint8_t> nonce);
std::vector<std::uint8_t> gcm_decrypt(std::span<const std::uint8_t> ciphertext, std::span<const std::uint8_t> aad,
                      std::span<const std::uint8_t,16> tag, const AES& cipher, std::span<const std::uint8_t> nonce);
}
