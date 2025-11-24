#include "TextOperations.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
// Просто бестолковый коментарий
//Бестолковый коментари для 3 лабы
namespace TextLibrary
{
    std::vector<std::string> ReadWordsFromFile(const std::string& filename)
    {
        std::vector<std::string> words;
        std::ifstream file(filename);
        std::string word;

        while (file >> word)
        {
            words.push_back(word);
        }

        return words;
    }

    void WriteWordsToFile(const std::string& filename, const std::vector<std::string>& words)
    {
        std::ofstream file(filename);
        for (const auto& word : words)
        {
            file << word << " ";
        }
    }

    std::vector<std::string> ConcatFiles(const std::vector<std::string>& filenames)
    {
        std::vector<std::string> result;
        for (const auto& filename : filenames)
        {
            auto words = ReadWordsFromFile(filename);
            result.insert(result.end(), words.begin(), words.end());
        }
        return result;
    }

    std::vector<std::string> CutWords(const std::vector<std::string>& words, size_t length)
    {
        std::vector<std::string> result;
        for (auto word : words)
        {
            if (word.length() > length)
            {
                word = word.substr(0, length);
            }
            result.push_back(word);
        }
        return result;
    }

    std::vector<std::string> ReverseWords(const std::vector<std::string>& words)
    {
        std::vector<std::string> result = words;
        std::reverse(result.begin(), result.end());
        return result;
    }
}
