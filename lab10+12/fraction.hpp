#ifndef FRACTION_HPP
#define FRACTION_HPP

#include <cstdint>
#include <iosfwd>
#include <stdexcept>

class FractionError : public std::runtime_error
{
public:
    explicit FractionError(const char* message) : std::runtime_error(message)
    {
    }
};

class Fraction
{
private:
    std::int32_t num_;
    std::int32_t den_;

    void assign_normalized(std::int64_t num, std::int64_t den);

public:
    Fraction(std::int32_t num = 0, std::int32_t den = 1);
    Fraction(const Fraction&) = default;
    Fraction& operator=(const Fraction&) = default;

    Fraction& operator+=(const Fraction& other);
    Fraction& operator-=(const Fraction& other);
    Fraction& operator*=(const Fraction& other);
    Fraction& operator/=(const Fraction& other);
    Fraction& operator%=(const Fraction& other);

    Fraction operator+() const;
    Fraction operator-() const;
    Fraction operator!() const;
    explicit operator double() const;

    Fraction& operator++();
    Fraction operator++(int);
    Fraction& operator--();
    Fraction operator--(int);

    friend bool operator==(const Fraction& left, const Fraction& right);
    friend bool operator<(const Fraction& left, const Fraction& right);
    friend std::ostream& operator<<(std::ostream& out, const Fraction& value);
};

Fraction operator+(Fraction left, const Fraction& right);
Fraction operator-(Fraction left, const Fraction& right);
Fraction operator*(Fraction left, const Fraction& right);
Fraction operator/(Fraction left, const Fraction& right);
Fraction operator%(Fraction left, const Fraction& right);

bool operator!=(const Fraction& left, const Fraction& right);
bool operator>(const Fraction& left, const Fraction& right);
bool operator<=(const Fraction& left, const Fraction& right);
bool operator>=(const Fraction& left, const Fraction& right);

std::istream& operator>>(std::istream& in, Fraction& value);

#endif
