#include <string>
#include <cstdint>

#include "utils.hh"

std::uint32_t parseInt32(std::string &str_int) {
    std::size_t idx;
    uint32_t i = std::stoi(str_int, &idx);
    if (idx != str_int.size()) { // `stoi` did not use up all characters in str_int. A malformed integer is here.
        std::string errMsg = "[ERROR] Given string is not a pure integer: " + str_int;
        throw std::invalid_argument(errMsg);
    }
    return i;
}