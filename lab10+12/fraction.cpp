#include "fraction.hpp"

#include <istream>
#include <limits>
#include <numeric>
#include <ostream>

Fraction::Fraction(std::int32_t num, std::int32_t den)
{
    assign_normalized(num, den);
}

void Fraction::assign_normalized(std::int64_t num, std::int64_t den)
{
    if (den == 0)
    {
        throw FractionError("Знаменатель не может быть равен нулю.");
    }

    const std::int64_t divisor = std::gcd(num, den);
    num /= divisor;
    den /= divisor;
    if (den < 0)
    {
        num = -num;
        den = -den;
    }

    if (num < std::numeric_limits<std::int32_t>::min() ||
        num > std::numeric_limits<std::int32_t>::max() ||
        den > std::numeric_limits<std::int32_t>::max())
    {
        throw FractionError("Сокращённая дробь выходит за диапазон int32_t.");
    }
    num_ = static_cast<std::int32_t>(num);
    den_ = static_cast<std::int32_t>(den);
}

Fraction& Fraction::operator+=(const Fraction& other)
{
    const std::int64_t num = std::int64_t{num_} * other.den_ + std::int64_t{other.num_} * den_;
    const std::int64_t den = std::int64_t{den_} * other.den_;
    assign_normalized(num, den);
    return *this;
}

Fraction& Fraction::operator-=(const Fraction& other)
{
    const std::int64_t num = std::int64_t{num_} * other.den_ - std::int64_t{other.num_} * den_;
    const std::int64_t den = std::int64_t{den_} * other.den_;
    assign_normalized(num, den);
    return *this;
}

Fraction& Fraction::operator*=(const Fraction& other)
{
    assign_normalized(std::int64_t{num_} * other.num_, std::int64_t{den_} * other.den_);
    return *this;
}

Fraction& Fraction::operator/=(const Fraction& other)
{
    if (other.num_ == 0)
    {
        throw FractionError("Деление на нулевую дробь.");
    }
    assign_normalized(std::int64_t{num_} * other.den_, std::int64_t{den_} * other.num_);
    return *this;
}

Fraction& Fraction::operator%=(const Fraction& other)
{
    if (other.num_ == 0)
    {
        throw FractionError("Нельзя найти остаток от деления на ноль.");
    }

    const std::int64_t left = std::int64_t{num_} * other.den_;
    const std::int64_t right = std::int64_t{other.num_} * den_;
    assign_normalized(left % right, std::int64_t{den_} * other.den_);
    return *this;
}

Fraction operator+(Fraction left, const Fraction& right)
{
    left += right;
    return left;
}

Fraction operator-(Fraction left, const Fraction& right)
{
    left -= right;
    return left;
}

Fraction operator*(Fraction left, const Fraction& right)
{
    left *= right;
    return left;
}

Fraction operator/(Fraction left, const Fraction& right)
{
    left /= right;
    return left;
}

Fraction operator%(Fraction left, const Fraction& right)
{
    left %= right;
    return left;
}

Fraction Fraction::operator+() const
{
    return *this;
}

Fraction Fraction::operator-() const
{
    Fraction result;
    result.assign_normalized(-std::int64_t{num_}, den_);
    return result;
}

Fraction Fraction::operator!() const
{
    if (num_ == 0)
    {
        throw FractionError("У нуля нет обратной дроби.");
    }
    return Fraction(den_, num_);
}

Fraction::operator double() const
{
    return static_cast<double>(num_) / den_;
}

Fraction& Fraction::operator++()
{
    return *this += 1;
}

Fraction Fraction::operator++(int)
{
    Fraction previous = *this;
    ++(*this);
    return previous;
}

Fraction& Fraction::operator--()
{
    return *this -= 1;
}

Fraction Fraction::operator--(int)
{
    Fraction previous = *this;
    --(*this);
    return previous;
}

bool operator==(const Fraction& left, const Fraction& right)
{
    return left.num_ == right.num_ && left.den_ == right.den_;
}

bool operator<(const Fraction& left, const Fraction& right)
{
    return std::int64_t{left.num_} * right.den_ < std::int64_t{right.num_} * left.den_;
}

bool operator!=(const Fraction& left, const Fraction& right)
{
    return !(left == right);
}

bool operator>(const Fraction& left, const Fraction& right)
{
    return right < left;
}

bool operator<=(const Fraction& left, const Fraction& right)
{
    return !(right < left);
}

bool operator>=(const Fraction& left, const Fraction& right)
{
    return !(left < right);
}

std::ostream& operator<<(std::ostream& out, const Fraction& value)
{
    return out << value.num_ << '/' << value.den_;
}

std::istream& operator>>(std::istream& in, Fraction& value)
{
    std::int32_t num{}, den{};
    char slash{};
    if (!(in >> num >> slash))
    {
        return in;
    }
    if (slash != '/')
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    if (in >> den)
    {
        value = Fraction(num, den);
    }
    return in;
}
