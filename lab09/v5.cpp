#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

constexpr std::size_t max_count = 10;

struct Result
{
    std::string lines[max_count];
    std::size_t numbers[max_count]{};
    std::size_t count = 0;
    std::size_t max_len = 0;
};

std::size_t nextChar(const std::string& line, std::size_t pos)
{
    ++pos;
    while (pos < line.size())
    {
        const unsigned char code = static_cast<unsigned char>(line[pos]);
        if (code < 128 || code > 191)
        {
            break;
        }
        ++pos;
    }
    return pos;
}

std::size_t maxLength(const std::string& line)
{
    if (line.empty())
    {
        return 0;
    }

    std::size_t len = 1;
    std::size_t max_len = 1;
    std::size_t prev = 0;
    std::size_t current = nextChar(line, prev);

    while (current < line.size())
    {
        const std::size_t next = nextChar(line, current);
        if (line.compare(prev, current - prev, line, current, next - current) < 0)
        {
            ++len;
            if (len > max_len)
            {
                max_len = len;
            }
        }
        else
        {
            len = 1;
        }
        prev = current;
        current = next;
    }
    return max_len;
}

Result findLines(std::ifstream& fin)
{
    Result result;
    std::size_t line_num = 0;
    std::string line;

    while (std::getline(fin, line))
    {
        ++line_num;
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        const std::size_t len = maxLength(line);
        if (len > result.max_len)
        {
            result.max_len = len;
            result.count = 0;
        }
        if (len > 0 && len == result.max_len && result.count < max_count)
        {
            result.lines[result.count] = line;
            result.numbers[result.count] = line_num;
            ++result.count;
        }
    }
    return result;
}

void printResult(const Result& result)
{
    if (result.count == 0)
    {
        std::cout << "В файле нет непустых строк.\n";
        return;
    }

    std::cout << "Максимальная длина возрастающей подстроки: " << result.max_len << '\n';
    for (std::size_t i = 0; i < result.count; ++i)
    {
        std::cout << result.numbers[i] << ". " << result.lines[i] << '\n';
    }
}

int main()
{
    std::ifstream fin("input.txt");
    if (!fin)
    {
        std::cerr << "Не удалось открыть input.txt.\n";
        return 1;
    }

    const Result result = findLines(fin);
    if (fin.bad() || !fin.eof())
    {
        std::cerr << "Ошибка чтения input.txt.\n";
        return 1;
    }

    printResult(result);
}
