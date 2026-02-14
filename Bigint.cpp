#include "Bigint.h"
#include <iostream>
#include<string>
#include<algorithm>
using namespace std;

BigInt1024::BigInt1024() {
    clear();
}

BigInt1024::BigInt1024(string x) {
    clear();
    negative = false;

    if(x[0] == '-') {
        negative = true;
        readDecimal(x.substr(1));
    } else {
        readDecimal(x);
    }
}


void BigInt1024::clear() {
    for (int i = 0; i < LIMBS; i++) {
        a[i] = 0;
    }
}

bool BigInt1024::isZero() const {
    for (int i = 0; i < LIMBS; i++) {
        if (a[i] != 0) return false;
    }
    return true;
}

void BigInt1024::readDecimal(const string& s) {
    clear();
    for(int k=0;k<s.size();k++)
    {
        uint64_t carry=0;
        for(int i=0;i<LIMBS;i++) {
            uint64_t temp=(uint64_t)a[i]*10+carry;
            a[i]=(uint32_t)temp;
            carry=temp>>32;
        }
        uint64_t sum=(uint64_t)a[0]+(s[k]-'0');
        a[0]=(uint32_t)sum;
        carry=sum>>32;
        for(int i=1; i<LIMBS; i++) {
        sum=(uint64_t)a[i]+carry;
        a[i]=(uint32_t)sum;
        carry=sum>>32;
        }
    }
}
uint32_t BigInt1024::divideBy10() {
    uint64_t remainder = 0;

    for(int i = LIMBS - 1; i >= 0; i--) {
        uint64_t cur = (remainder << 32) | a[i];
        a[i] = (uint32_t)(cur / 10);
        remainder = cur % 10;
    }

    return (uint32_t)remainder;
}

void BigInt1024::print() const {
    if(isZero()) {
        cout << "0\n";
        return;
    }

    if(negative)
        cout << "-";

    BigInt1024 temp = *this;
    temp.negative = false;   // print magnitude only

    string result = "";

    while(!temp.isZero()) {
        uint32_t digit = temp.divideBy10();
        result.push_back('0' + digit);
    }

    reverse(result.begin(), result.end());
    cout << result << endl;
}


BigInt1024 BigInt1024::operator+(const BigInt1024& b) const {

    BigInt1024 ans;

    if(negative == b.negative) {
        // Same sign → normal addition
        uint64_t carry = 0;
        for(int i = 0; i < LIMBS; i++) {
            uint64_t sum = (uint64_t)a[i] + b.a[i] + carry;
            ans.a[i] = (uint32_t)sum;
            carry = sum >> 32;
        }
        ans.negative = negative;
    }
    else {
        // Different signs → magnitude subtraction only
        if(compareAbs(b) >= 0) {
            ans = absSubtract(b);
            ans.negative = negative;
        }
        else {
            ans = b.absSubtract(*this);
            ans.negative = b.negative;
        }
    }

    if(ans.isZero())
        ans.negative = false;

    return ans;
}


BigInt1024 BigInt1024::operator-(const BigInt1024& b) const {

    BigInt1024 temp = b;

    // Flip sign of b
    temp.negative = !b.negative;

    // A - B = A + (-B)
    return (*this) + temp;
}

BigInt1024 BigInt1024::absSubtract(const BigInt1024& b) const {
    BigInt1024 ans;
    int64_t borrow = 0;

    for(int i = 0; i < LIMBS; i++) {
        int64_t diff = (int64_t)a[i] - b.a[i] - borrow;
        if(diff < 0) {
            diff += (1LL << 32);
            borrow = 1;
        } else borrow = 0;
        ans.a[i] = (uint32_t)diff;
    }

    return ans;
}


BigInt1024 BigInt1024::operator*(const BigInt1024& b) const {

    uint64_t temp[64] = {0};

    for(int i = 0; i < LIMBS; i++) {
        for(int j = 0; j < LIMBS; j++) {
            temp[i+j] += (uint64_t)a[i] * b.a[j];
        }
    }

    for(int i = 0; i < 63; i++) {
        uint64_t carry = temp[i] >> 32;
        temp[i] &= 0xFFFFFFFF;
        temp[i+1] += carry;
    }

    BigInt1024 ans;
    for(int i = 0; i < LIMBS; i++) {
        ans.a[i] = (uint32_t)temp[i];
    }

    // 🔥 SIGN FIX
    ans.negative = (negative != b.negative);

    if(ans.isZero())
        ans.negative = false;

    return ans;
}


void BigInt1024::shiftLeft1() {
    uint32_t carry = 0;

    for(int i = 0; i < LIMBS; i++) {
        uint64_t temp = ((uint64_t)a[i] << 1) | carry;
        carry = (a[i] >> 31) & 1;
        a[i] = (uint32_t)temp;
    }
}

int BigInt1024::getBit(int pos) const {
    int block = pos / 32;
    int offset = pos % 32;
    return (a[block] >> offset) & 1;
}

void BigInt1024::setBit(int pos) {
    int block = pos / 32;
    int offset = pos % 32;
    a[block] |= (1U << offset);
}

BigInt1024 BigInt1024::operator/(const BigInt1024& divisor) const {

    // 🔴 Division by zero check
    if(divisor.isZero()) {
        throw std::runtime_error("Division by zero");
    }

    BigInt1024 dividend = *this;
    BigInt1024 div = divisor;

    // Work only with magnitudes
    dividend.negative = false;
    div.negative = false;

    BigInt1024 quotient;
    BigInt1024 remainder;

    for(int i = LIMBS * 32 - 1; i >= 0; i--) {

        // remainder <<= 1
        remainder.shiftLeft1();

        // bring current bit from dividend
        if(dividend.getBit(i))
            remainder.a[0] |= 1;

        // if remainder >= divisor
        if(remainder.compareAbs(div) >= 0) {
            remainder = remainder.absSubtract(div);
            quotient.setBit(i);
        }
    }

    // 🔥 SIGN FIX (XOR rule)
    quotient.negative = (negative != divisor.negative);

    if(quotient.isZero())
        quotient.negative = false;

    return quotient;
}

BigInt1024 BigInt1024::operator%(const BigInt1024& divisor) const {

    BigInt1024 remainder;

    for(int i = LIMBS * 32 - 1; i >= 0; i--) {

        remainder.shiftLeft1();

        if(getBit(i))
            remainder.a[0] |= 1;

        if(remainder.compareAbs(divisor) >= 0) {
            remainder = remainder - divisor;
        }
    }

    return remainder;
}


int BigInt1024::compareAbs(const BigInt1024& b) const {
    for (int i = LIMBS - 1; i >= 0; i--) {
        if (a[i] < b.a[i]) return -1;
        if (a[i] > b.a[i]) return 1;
    }
    return 0;
}

