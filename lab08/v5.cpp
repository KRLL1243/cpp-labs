#include <cstddef>
#include <iostream>
#include <string>

const std::string separators = " ,.!?:;";
const std::string digits = "0123456789";

int compareNum(const std::string& left, const std::string& right)
{
    std::size_t left_begin = left.find_first_not_of('0');
    std::size_t right_begin = right.find_first_not_of('0');
    if (left_begin == std::string::npos)
    {
        left_begin = left.size();
    }
    if (right_begin == std::string::npos)
    {
        right_begin = right.size();
    }

    const std::size_t left_length = left.size() - left_begin;
    const std::size_t right_length = right.size() - right_begin;
    if (left_length < right_length)
    {
        return -1;
    }
    if (left_length > right_length)
    {
        return 1;
    }
    return left.compare(left_begin, left_length, right, right_begin, right_length);
}

bool swapNum(std::string& text)
{
    std::size_t max_pos = std::string::npos;
    std::size_t min_pos = std::string::npos;
    std::string max_word;
    std::string min_word;

    std::size_t begin = text.find_first_not_of(separators);
    while (begin != std::string::npos)
    {
        std::size_t end = text.find_first_of(separators, begin);
        if (end == std::string::npos)
        {
            end = text.size();
        }

        const std::string word = text.substr(begin, end - begin);
        if (word.find_first_not_of(digits) == std::string::npos)
        {
            if (max_pos == std::string::npos || compareNum(word, max_word) > 0)
            {
                max_pos = begin;
                max_word = word;
            }
            if (min_pos == std::string::npos || compareNum(word, min_word) <= 0)
            {
                min_pos = begin;
                min_word = word;
            }
        }

        begin = text.find_first_not_of(separators, end);
    }

    if (max_pos == min_pos)
    {
        return false;
    }

    if (max_pos < min_pos)
    {
        text.replace(min_pos, min_word.size(), max_word);
        text.replace(max_pos, max_word.size(), min_word);
    }
    else
    {
        text.replace(max_pos, max_word.size(), min_word);
        text.replace(min_pos, min_word.size(), max_word);
    }
    return true;
}

int main()
{
    std::string text;
    std::cout << "Введите строку: ";
    if (!std::getline(std::cin, text))
    {
        std::cerr << "Не удалось прочитать строку.\n";
        return 1;
    }

    if (!swapNum(text))
    {
        std::cout << "Для перестановки нужны как минимум два слова-числа.\n";
    }
    std::cout << "Результат перестановки: " << text << '\n';
}
