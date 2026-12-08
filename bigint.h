#ifndef BIGINT_H
#define BIGINT_H

#include <cstdint>
#include <string_view>

class BigInt {
    private:
        uint64_t upper = 0;
        uint64_t lower = 0;

        void append_char(const uint64_t);

    public:
        BigInt(std::string_view s);
        BigInt operator+(const BigInt&) const;
        BigInt operator-(const BigInt&) const;
        // BigInt operator*(const BigInt&) const;
        // BigInt operator/(const BigInt&) const;

        bool operator==(const BigInt&) const;
        bool operator!=(const BigInt&) const;
        bool operator>=(const BigInt&) const;
        bool operator<=(const BigInt&) const;
        bool operator>(const BigInt&) const;
        bool operator<(const BigInt&) const;

    

};

BigInt operator""_big(const char *s);

#endif
