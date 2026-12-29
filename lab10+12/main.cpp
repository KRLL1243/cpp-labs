#include "fraction.hpp"

#include <iostream>
#include <limits>
#include <sstream>

int main()
{
    // Проверяем потоковый ввод, сокращение, перенос знака и представление нуля.
    std::istringstream input("2/4 -3/-9 6/-8 0/15");
    Fraction a, b, negative, zero;
    if (!(input >> a >> b >> negative >> zero))
    {
        std::cerr << "Ошибка чтения дробей.\n";
        return 1;
    }
    std::cout << "После сокращения: " << a << ", " << b << ", " << negative << ", " << zero << "\n\n";

    // Проверяем арифметику, унарные операции и преобразование в double.
    std::cout << a << " + " << b << " = " << a + b << '\n'
              << a << " - " << b << " = " << a - b << '\n'
              << a << " * " << b << " = " << a * b << '\n'
              << a << " / " << b << " = " << a / b << '\n'
              << a << " % " << b << " = " << a % b << '\n'
              << "+a = " << +a << ", -a = " << -a << ", !a = " << !a << '\n'
              << "a как double = " << static_cast<double>(a) << "\n\n";

    // Проверяем все шесть сравнений для a = 1/2 и b = 1/3.
    std::cout << std::boolalpha
              << "a == b: " << (a == b) << ", a != b: " << (a != b) << '\n'
              << "a < b: " << (a < b) << ", a > b: " << (a > b) << '\n'
              << "a <= b: " << (a <= b) << ", a >= b: " << (a >= b) << '\n'
              << "1/2 == 2/4: " << (a == Fraction(2, 4)) << "\n\n";

    // Проверяем присваивание и последовательное изменение одной дроби.
    Fraction x;
    x = a;
    std::cout << "x = a: " << x << '\n';
    x += b;
    std::cout << "x += b: " << x << '\n';
    x -= b;
    std::cout << "x -= b: " << x << '\n';
    x *= b;
    std::cout << "x *= b: " << x << '\n';
    x /= b;
    std::cout << "x /= b: " << x << '\n';
    x %= b;
    std::cout << "x %= b: " << x << "\n\n";

    // Сравниваем значение выражения и состояние x после каждого вызова.
    x = a;
    std::cout << "Начальное x = " << x << '\n';
    std::cout << "x++ вернул " << x++ << ", теперь x = " << x << '\n';
    std::cout << "++x вернул " << ++x << ", теперь x = " << x << '\n';
    std::cout << "x-- вернул " << x-- << ", теперь x = " << x << '\n';
    std::cout << "--x вернул " << --x << ", теперь x = " << x << "\n\n";

    // Примеры исключений.
    try
    {
        x = Fraction(1, 0);
    }
    catch (const FractionError& error)
    {
        std::cout << "1/0: " << error.what() << '\n';
    }
    try
    {
        x /= zero;
    }
    catch (const FractionError& error)
    {
        std::cout << "x /= 0: " << error.what() << " x = " << x << '\n';
    }
    try
    {
        x %= zero;
    }
    catch (const FractionError& error)
    {
        std::cout << "x %= 0: " << error.what() << '\n';
    }
    try
    {
        x = !zero;
    }
    catch (const FractionError& error)
    {
        std::cout << "!0: " << error.what() << '\n';
    }
    try
    {
        Fraction largest(std::numeric_limits<std::int32_t>::max());
        ++largest;
    }
    catch (const FractionError& error)
    {
        std::cout << "Переполнение: " << error.what() << '\n';
    }

    // Проверяем, что при ошибке формата прежнее значение сохраняется.
    std::istringstream invalid("3:4");
    if (!(invalid >> x))
    {
        std::cout << "Запись 3:4 отклонена, x = " << x << '\n';
    }
    return 0;
}
