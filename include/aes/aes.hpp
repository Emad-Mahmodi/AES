#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace aes {

using Block = std::array<std::uint8_t, 16>;

enum class KeySize { AES128 = 16, AES192 = 24, AES256 = 32 };

class AES {
public:
    explicit AES(std::span<const std::uint8_t> key);
    Block encrypt_block(const Block& input) const;
    Block decrypt_block(const Block& input) const;
    std::size_t rounds() const noexcept { return nr_; }

private:
    std::vector<std::uint8_t> round_key_;
    std::size_t nr_{};
    static std::uint8_t sbox(std::uint8_t x);
    static std::uint8_t inv_sbox(std::uint8_t x);
    static std::uint8_t xtime(std::uint8_t x);
    static std::uint8_t gf_mul(std::uint8_t a, std::uint8_t b);
    static void sub_bytes(Block&);
    static void inv_sub_bytes(Block&);
    static void shift_rows(Block&);
    static void inv_shift_rows(Block&);
    static void mix_columns(Block&);
    static void inv_mix_columns(Block&);
    void add_round_key(Block&, std::size_t round) const;
    void expand_key(std::span<const std::uint8_t> key);
};

} // namespace aes
