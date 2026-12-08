#include "bigint.h"
#include <stdexcept>

void BigInt::append_char(const uint64_t digit) {
    uint64_t mask = 0xFFFFFFFF;                     // sets 32 lower bits to 0
    uint64_t parts[4] = { BigInt::lower & mask, lower >> 32, upper & mask, upper >> 32};

    uint64_t carry = digit;

    // iterate over 32 bit parts and shift digits 'forward' by carry-over
    for (uint64_t& part : parts) {
        uint64_t product = part * 10 + carry;
        part = product & mask;                      // fill lower 32 bits
        carry = product >> 32;                      // shift carry into lower 32 bits
    }

    // check if carry of last part exists -> overflow
    if (carry != 0) throw std::overflow_error("BigInt: overflow! Exceeds 128bits");

    lower = parts[0] | (parts[1] << 32);
    upper = parts[2] | (parts[3] << 32);
}

BigInt::BigInt(std::string_view s) {
    for (char sym : s) {
        if (sym > '9' || sym < '0') throw std::invalid_argument("BigInt: decimal digits only");
        BigInt::append_char(sym - '0');
    }
}

// constexpr ?
// UDL (User-Defined-Literal)
BigInt operator""_big(const char *s) {
    return BigInt(s);
}

bool BigInt::operator<(const BigInt& b) const {
    return (this->upper < b.upper || (this->upper == b.upper && this->lower < b.lower));
}

bool BigInt::operator>(const BigInt& b) const {
    return (this->upper > b.upper || (this->upper == b.upper && this->lower > b.lower));
}

bool BigInt::operator<=(const BigInt& b) const {
    return !(*this > b);
}

bool BigInt::operator>=(const BigInt& b) const {
    return !(*this < b);
}

bool BigInt::operator==(const BigInt& b) const {
    return this->upper == b.upper && this->lower == b.lower;
}

bool BigInt::operator!=(const BigInt& b) const {
    return !(*this == b);
}

BigInt BigInt::operator+(const BigInt& b) const {
    BigInt result = *this;

    result.lower += b.lower;
    bool carry = result.lower < b.lower;            // 1 if addition overflowed lower

    bool overflow = result.upper == UINT64_MAX && carry;         // 1 if carry overflowed upper
    result.upper += carry;
    result.upper += b.upper;
    overflow = overflow | (result.upper < b.upper); // 1 if addition or carry overflowed upper

    if (overflow) throw std::overflow_error("BigInt: overflow! Addition result exceeds 128bits");

    return result;
}

BigInt BigInt::operator-(const BigInt& b) const {
    if (*this < b) throw std::underflow_error("BigInt: underflow! Subtraction result is negative");

    BigInt result = *this;
    uint64_t borrow = result.lower < b.lower;
    result.lower -= b.lower;                        // handles wraparound. ex: 05 - 20 = 85
    result.upper -= (b.upper + borrow);
    return result;
}
