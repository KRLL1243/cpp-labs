#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

const std::string separators = " \r\n";

std::size_t findWord(const std::string& text, const std::string& word)
{
    std::size_t begin = text.find_first_not_of(separators);
    while (begin != std::string::npos)
    {
        std::size_t end = text.find_first_of(separators, begin);
        if (end == std::string::npos)
        {
            end = text.size();
        }

        if (text.compare(begin, end - begin, word) == 0)
        {
            return begin;
        }
        begin = text.find_first_not_of(separators, end);
    }
    return std::string::npos;
}

bool swapWords(std::string& text, const std::string& first, const std::string& second)
{
    const std::size_t first_pos = findWord(text, first);
    const std::size_t second_pos = findWord(text, second);
    if (first_pos == std::string::npos || second_pos == std::string::npos)
    {
        return false;
    }

    if (first_pos < second_pos)
    {
        text.replace(second_pos, second.size(), first);
        text.replace(first_pos, first.size(), second);
    }
    else
    {
        text.replace(first_pos, first.size(), second);
        text.replace(second_pos, second.size(), first);
    }
    return true;
}

int main()
{
    std::ifstream fin("input.txt");
    if (!fin)
    {
        std::cerr << "Не удалось открыть input.txt.\n";
        return 1;
    }

    std::string header;
    if (!std::getline(fin, header))
    {
        std::cerr << "Не удалось прочитать первую строку input.txt.\n";
        return 1;
    }

    std::istringstream words(header);
    std::string first, second, extra;
    if (!(words >> first >> second) || words >> extra)
    {
        std::cerr << "В первой строке должно быть ровно два слова.\n";
        return 1;
    }

    std::string text;
    char symbol;
    while (fin.get(symbol))
    {
        text += symbol;
    }
    if (fin.bad() || !fin.eof())
    {
        std::cerr << "Ошибка чтения из input.txt.\n";
        return 1;
    }

    if (!swapWords(text, first, second))
    {
        std::cout << "В тексте нет искомых слов.\n";
    }

    std::ofstream fout("output.txt");
    if (!fout)
    {
        std::cerr << "Не удалось открыть output.txt.\n";
        return 1;
    }

    fout << text;
    fout.close();
    if (!fout)
    {
        std::cerr << "Ошибка записи в output.txt.\n";
        return 1;
    }

    std::cout << "Результат записан в output.txt.\n";
}
