#include <iostream>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>
#include <limits>
#include <stdexcept>
#include <iomanip>
#include <algorithm>

double first_function(double x)
{
    return 1.0 / ((x + 1.0) * std::sqrt(x * x + 1.0));
}

double second_function(double x)
{
    return (std::sqrt(std::pow(2.0, x) - 1.0));
}

double third_function(double x)
{
    return (std::sqrt(std::exp(x) - 1.0));
}

double midpoint(double (*f)(double), double a, double b, double eps, std::int32_t &final_n)
{
    std::int32_t n = 4;
    double h = (b - a) / n;
    double prev_sum = 0.0;
    double current_sum = 0.0;

    for (std::int32_t i = 0; i < n; i++)
    {
        double x = a + (i + 0.5) * h;
        current_sum += f(x) * h;
    }

    while (n == 4 || std::abs(current_sum - prev_sum) >= eps)
    {
        if (n > std::numeric_limits<std::int32_t>::max() / 2)
        {
            throw std::overflow_error("Ошибка: достигнут предел количества разбиений.");
        }
        n *= 2;

        prev_sum = current_sum;
        h = (b - a) / n;
        current_sum = 0.0;

        for (std::int32_t i = 0; i < n; i++)
        {
            double x = a + (i + 0.5) * h;
            current_sum += f(x) * h;
        }
    }

    final_n = n;
    return current_sum;
}

double left_rect(double (*f)(double), double a, double b, double eps, std::int32_t &final_n)
{
    std::int32_t n = 4;
    double h = (b - a) / n;
    double prev_sum = 0.0;
    double current_sum = 0.0;

    for (std::int32_t i = 0; i < n; i++)
    {
        double x = a + i * h;
        current_sum += f(x) * h;
    }

    while (n == 4 || std::abs(current_sum - prev_sum) >= eps)
    {
        if (n > std::numeric_limits<std::int32_t>::max() / 2)
        {
            throw std::overflow_error("Ошибка: достигнут предел количества разбиений.");
        }
        n *= 2;

        prev_sum = current_sum;
        h = (b - a) / n;
        current_sum = 0.0;

        for (std::int32_t i = 0; i < n; i++)
        {
            double x = a + i * h;
            current_sum += f(x) * h;
        }
    }

    final_n = n;
    return current_sum;
}

double right_rect(double (*f)(double), double a, double b, double eps, std::int32_t &final_n)
{
    std::int32_t n = 4;
    double h = (b - a) / n;
    double prev_sum = 0.0;
    double current_sum = 0.0;

    for (std::int32_t i = 0; i < n; i++)
    {
        double x = a + (i + 1) * h;
        current_sum += f(x) * h;
    }

    while (n == 4 || std::abs(current_sum - prev_sum) >= eps)
    {
        if (n > std::numeric_limits<std::int32_t>::max() / 2)
        {
            throw std::overflow_error("Ошибка: достигнут предел количества разбиений.");
        }
        n *= 2;

        prev_sum = current_sum;
        h = (b - a) / n;
        current_sum = 0.0;

        for (std::int32_t i = 0; i < n; i++)
        {
            double x = a + (i + 1) * h;
            current_sum += f(x) * h;
        }
    }

    final_n = n;
    return current_sum;
}

double trapz(double (*f)(double), double a, double b, double eps, std::int32_t &final_n)
{
    std::int32_t n = 4;
    double h = (b - a) / n;
    double prev_sum = 0.0;
    double current_sum = 0.0;

    for (std::int32_t i = 0; i < n; i++)
    {
        double x1 = a + i * h;
        double x2 = a + (i + 1) * h;
        current_sum += (f(x1) + f(x2)) / 2.0 * h;
    }

    while (n == 4 || std::abs(current_sum - prev_sum) >= eps)
    {
        if (n > std::numeric_limits<std::int32_t>::max() / 2)
        {
            throw std::overflow_error("Ошибка: достигнут предел количества разбиений.");
        }
        n *= 2;

        prev_sum = current_sum;
        h = (b - a) / n;
        current_sum = 0.0;

        for (std::int32_t i = 0; i < n; i++)
        {
            double x1 = a + i * h;
            double x2 = a + (i + 1) * h;
            current_sum += (f(x1) + f(x2)) / 2.0 * h;
        }
    }

    final_n = n;
    return current_sum;
}

double simpson(double (*f)(double), double a, double b, double eps, std::int32_t &final_n)
{
    std::int32_t n = 4;
    double h = (b - a) / n;
    double prev_sum = 0.0;
    double current_sum = f(a) + f(b);

    for (std::int32_t i = 1; i < n; i++)
    {
        double x = a + i * h;
        double weight = (i % 2 == 0) ? 2.0 : 4.0;
        current_sum += weight * f(x);
    }
    current_sum *= h / 3.0;

    while (n == 4 || std::abs(current_sum - prev_sum) >= eps)
    {
        if (n > std::numeric_limits<std::int32_t>::max() / 2)
        {
            throw std::overflow_error("Ошибка: достигнут предел количества разбиений.");
        }
        n *= 2;

        prev_sum = current_sum;
        h = (b - a) / n;
        current_sum = f(a) + f(b);

        for (std::int32_t i = 1; i < n; i++)
        {
            double x = a + i * h;
            double weight = (i % 2 == 0) ? 2.0 : 4.0;
            current_sum += weight * f(x);
        }
        current_sum *= h / 3.0;
    }

    final_n = n;
    return current_sum;
}

bool readEps(double &eps)
{
    std::cout << "Введите точность: ";
    std::string line;

    while (std::getline(std::cin, line))
    {
        std::istringstream input(line);
        double value;
        char extra;
        if ((input >> value) && std::isfinite(value) && value > 0.0 && !(input >> extra))
        {
            eps = value;
            return true;
        }

        std::cout << "Ошибка: введите положительное число для точности: ";
    }

    return false;
}

int main()
{
    double eps{};
    std::int32_t final_n;

    if (!readEps(eps))
    {
        std::cerr << "Ошибка: не удалось прочитать точность." << '\n';
        return 1;
    }

    const int digits = std::clamp(static_cast<int>(std::ceil(-std::log10(eps))) + 1, 1, std::numeric_limits<double>::max_digits10);

    std::cout << "Заданная точность: " << eps << '\n';
    std::cout << std::fixed << std::setprecision(digits);

    try
    {
        std::cout << "\nИнтеграл 1 на промежутке [0, 0.6]:\n";
        std::cout << "Метод средних прямоугольников: " << midpoint(first_function, 0.0, 0.6, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод левых прямоугольников: " << left_rect(first_function, 0.0, 0.6, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод правых прямоугольников: " << right_rect(first_function, 0.0, 0.6, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод трапеций: " << trapz(first_function, 0.0, 0.6, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод Симпсона: " << simpson(first_function, 0.0, 0.6, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';

        std::cout << "\nИнтеграл 2 на промежутке [0.2, 1.0]:\n";
        std::cout << "Метод средних прямоугольников: " << midpoint(second_function, 0.2, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод левых прямоугольников: " << left_rect(second_function, 0.2, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод правых прямоугольников: " << right_rect(second_function, 0.2, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод трапеций: " << trapz(second_function, 0.2, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод Симпсона: " << simpson(second_function, 0.2, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';

        std::cout << "\nИнтеграл 3 на промежутке [0.1, 1.0]:\n";
        std::cout << "Метод средних прямоугольников: " << midpoint(third_function, 0.1, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод левых прямоугольников: " << left_rect(third_function, 0.1, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод правых прямоугольников: " << right_rect(third_function, 0.1, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод трапеций: " << trapz(third_function, 0.1, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
        std::cout << "Метод Симпсона: " << simpson(third_function, 0.1, 1.0, eps, final_n) << " " << "Количество разбиений: " << final_n << '\n';
    }
    catch (const std::overflow_error &err)
    {
        std::cerr << err.what() << '\n';
        return 1;
    }

    return 0;
}