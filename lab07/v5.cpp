#include <cstddef>
#include <cstring>
#include <iostream>

constexpr std::size_t max_buff_size = 300;

bool findWords(const char* text, const char* sep, char* result)
{
    char word[max_buff_size + 1];
    std::size_t word_len = 0;
    bool increasing = true;

    std::size_t max_len = 0;
    std::size_t result_len = 0;
    result[0] = '\0';

    for (const char* current = text;; ++current)
    {
        const char symbol = *current;
        if (symbol != '\0' && std::strchr(sep, symbol) == nullptr)
        {
            if (word_len > 0 && static_cast<unsigned char>(word[word_len - 1]) >= static_cast<unsigned char>(symbol))
            {
                increasing = false;
            }
            word[word_len] = symbol;
            ++word_len;
            continue;
        }

        if (word_len > 0 && increasing && word_len >= max_len)
        {
            if (word_len > max_len)
            {
                max_len = word_len;
                result_len = 0;
            }
            if (result_len > 0)
            {
                result[result_len] = ' ';
                ++result_len;
            }
            word[word_len] = '\0';
            std::strcpy(result + result_len, word);
            result_len += word_len;
        }

        if (symbol == '\0')
        {
            break;
        }
        word_len = 0;
        increasing = true;
    }

    return max_len > 0;
}

int main()
{
    char text[max_buff_size + 1];
    char sep[max_buff_size + 1];
    char result[max_buff_size + 1];

    std::cout << "Введите строку (до " << max_buff_size << " символов): ";
    if (!std::cin.getline(text, sizeof(text)))
    {
        std::cerr << "Не удалось прочитать строку.\n";
        return 1;
    }

    std::cout << "Введите символы-разделители: ";
    if (!std::cin.getline(sep, sizeof(sep)))
    {
        std::cerr << "Не удалось прочитать разделители.\n";
        return 1;
    }
    if (sep[0] == '\0')
    {
        sep[0] = ' ';
        sep[1] = '\0';
    }

    if (findWords(text, sep, result))
    {
        std::cout << "Самые длинные слова с возрастающими кодами символов: " << result << '\n';
    }
    else
    {
        std::cout << "Нет подходящих слов.\n";
    }
}
