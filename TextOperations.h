// просто бестолковый коментарий
//Бестолковый коментари для 3 лабы
#ifdef _WIN64
    #ifdef TEXT_OPERATIONS_EXPORTS
        #define DLL_EXPORT __declspec(dllexport)
    #else
        #define DLL_EXPORT __declspec(dllimport)
    #endif
#else
    #define DLL_EXPORT
#endif

#include <vector>
#include <string>

namespace TextLibrary {
    DLL_EXPORT std::vector<std::string> ConcatFiles(const std::vector<std::string>& inputFiles);
    DLL_EXPORT std::vector<std::string> ReadWordsFromFile(const std::string& filename);
    DLL_EXPORT void WriteWordsToFile(const std::string& filename, const std::vector<std::string>& words);
    DLL_EXPORT std::vector<std::string> CutWords(const std::vector<std::string>& words, size_t length);
    DLL_EXPORT std::vector<std::string> ReverseWords(const std::vector<std::string>& words);
}
