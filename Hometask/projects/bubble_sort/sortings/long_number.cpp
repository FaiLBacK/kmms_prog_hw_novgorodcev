#include "long_number.hpp"
#include <cstring>
#include <algorithm>

using Nov::LongNumber;

LongNumber::LongNumber() : numbers(nullptr), length(0), sign(0) {
    numbers = new int[1]{0};
    length = 1;
}

LongNumber::LongNumber(int length, int sign) : numbers(nullptr), length(0), sign(0) {
    if (length <= 0) {
        throw std::invalid_argument("Length must be positive");
    }
    numbers = new int[length]{0};
    this->length = length;
    this->sign = sign;
}

LongNumber::LongNumber(const char* const str) : numbers(nullptr), length(0), sign(0) {
    if (str == nullptr) {
        throw std::invalid_argument("String pointer is nullptr");
    }
    
    int index = 0;
    
    if (str[0] == '-') {
        sign = 1;
        index = 1;
    } else {
        sign = 0;
    }
    
    if (str[index] == '\0') {
        throw std::invalid_argument("Empty string after sign");
    }
    
    while (str[index] == '0') {
        index++;
    }
    
    int start_index = index;
    
    if (str[index] == '\0') {
        numbers = new int[1]{0};
        length = 1;
        sign = 0;
        return;
    }
    
    int digit_count = 0;
    int temp_index = index;
    while (str[temp_index] != '\0') {
        if (str[temp_index] < '0' || str[temp_index] > '9') {
            throw std::invalid_argument("Invalid character in number string");
        }
        digit_count++;
        temp_index++;
    }
    
    length = digit_count;
    numbers = new int[length];
    
    for (int i = 0; i < length; i++) {
        numbers[i] = str[start_index + length - 1 - i] - '0';
    }
}

LongNumber::LongNumber(const LongNumber& x) : numbers(nullptr), length(0), sign(0) {
    length = x.length;
    sign = x.sign;
    
    if (length > 0) {
        numbers = new int[length];
        for (int i = 0; i < length; i++) {
            numbers[i] = x.numbers[i];
        }
    }
}

LongNumber::LongNumber(LongNumber&& x) noexcept 
    : numbers(x.numbers), length(x.length), sign(x.sign) {
    x.numbers = nullptr;
    x.length = 0;
    x.sign = 0;
}

LongNumber::~LongNumber() {
    delete[] numbers;
}

LongNumber& LongNumber::operator = (const char* const str) {
    LongNumber temp(str);
    *this = std::move(temp);
    return *this;
}

LongNumber& LongNumber::operator = (const LongNumber& x) {
    if (this != &x) {
        delete[] numbers;
        
        length = x.length;
        sign = x.sign;
        
        if (length > 0) {
            numbers = new int[length];
            for (int i = 0; i < length; i++) {
                numbers[i] = x.numbers[i];
            }
        } else {
            numbers = nullptr;
        }
    }
    return *this;
}

LongNumber& LongNumber::operator = (LongNumber&& x) noexcept {
    if (this != &x) {
        delete[] numbers;
        
        numbers = x.numbers;
        length = x.length;
        sign = x.sign;
        
        x.numbers = nullptr;
        x.length = 0;
        x.sign = 0;
    }
    return *this;
}

bool LongNumber::operator == (const LongNumber& x) const {
    if (sign != x.sign || length != x.length) {
        return false;
    }
    
    for (int i = 0; i < length; i++) {
        if (numbers[i] != x.numbers[i]) {
            return false;
        }
    }
    return true;
}

bool LongNumber::operator != (const LongNumber& x) const {
    return !(*this == x);
}

bool LongNumber::operator > (const LongNumber& x) const {
    if (sign < x.sign) return true;
    if (sign > x.sign) return false;
    
    if (sign == 0) {
        if (length > x.length) return true;
        if (length < x.length) return false;
        
        for (int i = length - 1; i >= 0; i--) {
            if (numbers[i] > x.numbers[i]) return true;
            if (numbers[i] < x.numbers[i]) return false;
        }
        return false;
    } else {
        if (length > x.length) return false;
        if (length < x.length) return true;
        
        for (int i = length - 1; i >= 0; i--) {
            if (numbers[i] > x.numbers[i]) return false;
            if (numbers[i] < x.numbers[i]) return true;
        }
        return false;
    }
}

bool LongNumber::operator < (const LongNumber& x) const {
    return x > *this;
}

LongNumber LongNumber::operator + (const LongNumber& x) const {
    if (sign != x.sign) {
        if (sign == 0 && x.sign == 1) {
            return *this - (-x);
        } else {
            return x - (-*this);
        }
    }
    
    int max_len = std::max(length, x.length) + 1;
    LongNumber result(max_len, sign);
    
    int carry = 0;
    for (int i = 0; i < max_len - 1; i++) {
        int digit1 = (i < length) ? numbers[i] : 0;
        int digit2 = (i < x.length) ? x.numbers[i] : 0;
        
        int sum = digit1 + digit2 + carry;
        result.numbers[i] = sum % 10;
        carry = sum / 10;
    }
    result.numbers[max_len - 1] = carry;
    
    result.normalize();
    
    return result;
}

LongNumber LongNumber::operator - (const LongNumber& x) const {
    if (sign == 0 && x.sign == 1) {
        LongNumber temp = x;
        temp.sign = 0;
        return *this + temp;
    }
    
    if (sign == 1 && x.sign == 0) {
        LongNumber temp1 = *this;
        temp1.sign = 0;
        LongNumber temp2 = x;
        LongNumber sum = temp1 + temp2;
        sum.sign = 1;
        return sum;
    }
    
    if (sign == 1 && x.sign == 1) {
        LongNumber temp1 = *this;
        temp1.sign = 0;
        LongNumber temp2 = x;
        temp2.sign = 0;
        
        if (temp1 > temp2) {
            LongNumber result = temp1 - temp2;
            result.sign = 1;
            return result;
        } else {
            LongNumber result = temp2 - temp1;
            result.sign = 0;
            return result;
        }
    }
    
    if (*this < x) {
        LongNumber result = x - *this;
        result.sign = 1;
        return result;
    }
    
    LongNumber result(length, 0);
    int borrow = 0;
    
    for (int i = 0; i < length; i++) {
        int digit1 = numbers[i];
        int digit2 = (i < x.length) ? x.numbers[i] : 0;
        
        int diff = digit1 - digit2 - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.numbers[i] = diff;
    }
    
    result.normalize();
    return result;
}

LongNumber LongNumber::operator * (const LongNumber& x) const {
    LongNumber result(length + x.length, 0);
    
    for (int i = 0; i < length; i++) {
        int carry = 0;
        for (int j = 0; j < x.length; j++) {
            int product = numbers[i] * x.numbers[j] + result.numbers[i + j] + carry;
            result.numbers[i + j] = product % 10;
            carry = product / 10;
        }
        if (carry > 0) {
            result.numbers[i + x.length] += carry;
        }
    }
    
    result.sign = (sign != x.sign) ? 1 : 0;
    result.normalize();
    
    return result;
}

LongNumber LongNumber::operator / (const LongNumber& x) const {
    if (x.length == 1 && x.numbers[0] == 0) {
        throw std::runtime_error("Division by zero");
    }
    
    LongNumber dividend = *this;
    dividend.sign = 0;
    LongNumber divisor = x;
    divisor.sign = 0;
    
    if (dividend < divisor) {
        return LongNumber("0");
    }
    
    LongNumber quotient(std::max(length - x.length + 1, 1), 0);
    LongNumber remainder("0");
    
    for (int i = length - 1; i >= 0; i--) {
        remainder = remainder * LongNumber("10") + LongNumber(std::to_string(numbers[i]).c_str());
        
        int digit = 0;
        while (remainder >= divisor) {
            remainder = remainder - divisor;
            digit++;
        }
        quotient.numbers[i] = digit;
    }
    
    quotient.sign = (sign != x.sign) ? 1 : 0;
    quotient.normalize();
    
    return quotient;
}

LongNumber LongNumber::operator % (const LongNumber& x) const {
    if (x.length == 1 && x.numbers[0] == 0) {
        throw std::runtime_error("Division by zero");
    }
    
    LongNumber dividend = *this;
    dividend.sign = 0;
    LongNumber divisor = x;
    divisor.sign = 0;
    
    LongNumber remainder("0");
    
    for (int i = length - 1; i >= 0; i--) {
        remainder = remainder * LongNumber("10") + LongNumber(std::to_string(numbers[i]).c_str());
        
        while (remainder >= divisor) {
            remainder = remainder - divisor;
        }
    }
    
    remainder.sign = sign;
    return remainder;
}

LongNumber LongNumber::operator - () const {
    LongNumber result(*this);
    if (result.length == 1 && result.numbers[0] == 0) {
        result.sign = 0;
    } else {
        result.sign = (sign == 0) ? 1 : 0;
    }
    return result;
}

bool LongNumber::is_negative() const noexcept {
    return sign == 1;
}

int LongNumber::get_length(const char* const str) const noexcept {
    if (str == nullptr) return 0;
    
    int index = 0;
    if (str[0] == '-') index = 1;
    
    while (str[index] == '0') index++;
    
    int count = 0;
    while (str[index + count] >= '0' && str[index + count] <= '9') {
        count++;
    }
    
    return (count == 0) ? 1 : count;
}

void LongNumber::normalize() {
    while (length > 1 && numbers[length - 1] == 0) {
        length--;
    }
    
    if (length == 1 && numbers[0] == 0) {
        sign = 0;
    }
}

namespace Nov {
    std::ostream& operator << (std::ostream &os, const LongNumber& x) {
        if (x.length == 0) {
            os << "0";
            return os;
        }
        
        if (x.sign == 1) {
            os << '-';
        }
        
        for (int i = x.length - 1; i >= 0; i--) {
            os << x.numbers[i];
        }
        
        return os;
    }
}