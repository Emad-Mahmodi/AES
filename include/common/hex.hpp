#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <vector>
namespace common {
std::vector<std::uint8_t> hex_decode(const std::string&);
std::string hex_encode(std::span<const std::uint8_t>);
}
