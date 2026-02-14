#ifndef BIGINT_H
#define BIGINT_H
#include <string>
#include <cstdint>
using namespace std;
using u32 = uint32_t;
using u64 = uint64_t;
class BigInt1024 {
private:
    static const int LIMBS = 32;      // 32 * 32 = 1024 bits
    u32 a[LIMBS];
    bool negative; // For future extension to signed integers

public:
    /* ---------- CONSTRUCTORS ---------- */
    BigInt1024();
    BigInt1024(string x);

    /* ---------- BASIC ---------- */
    void clear();
    bool isZero() const;

    /* ---------- INPUT ---------- */
    void readDecimal(const string& s);

    /* ---------- OUTPUT ---------- */
    void print() const;
    uint32_t divideBy10();
    /* ---------- COMPARISON ---------- */
    int compareAbs(const BigInt1024& b) const;
    void shiftLeft1();
    int getBit(int pos) const;
    void setBit(int pos);

    /* ---------- ARITHMETIC ---------- */
    BigInt1024 absSubtract(const BigInt1024& b) const;
    BigInt1024 operator+(const BigInt1024& b) const;
    BigInt1024 operator-(const BigInt1024& b) const;
    BigInt1024 operator*(const BigInt1024& b) const;
    BigInt1024 operator/(const BigInt1024& b) const;
    BigInt1024 operator%(const BigInt1024& b) const;

};

#endif