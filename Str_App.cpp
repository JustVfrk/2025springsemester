#include <iostream>
#include <vector>
#include <string>
#include <locale>
#include <windows.h>
#include "../TextOperations/TextOperations.h"

using namespace TextLibrary;

void SetWorkDir()
{
    char path[MAX_PATH];
    // Получаем полный путь к исполняемому файлу
    GetModuleFileNameA(NULL, path, MAX_PATH);

    // Находим последний символ '\\', чтобы получить директорию
    std::string::size_type pos = std::string(path).find_last_of("\\/");
    std::string directory = std::string(path).substr(0, pos);

    // Устанавливаем текущую директорию
    SetCurrentDirectoryA(directory.c_str());

}

void ClearInput()
{
    std::cin.clear();                 
    std::cin.ignore(10000, '\n');     // Очищаем буфер ввода
}

void PrintMenu()
{
    std::cout << "Программа для работы с текстовыми файлами\n";
    std::cout << "Операции:\n";
    std::cout << "1. Соединение файлов (concat)\n";
    std::cout << "2. Разрезание слов по длине (cut)\n";
    std::cout << "3. Изменение порядка слов (reverse)\n";
    std::cout << "4. Выход (exit)\n";
    std::cout << "Вы можете также ввести команду '--help' для отображения меню.\n";
}

int main(int argc, char *argv[])
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian_Russia.1251");   
    SetWorkDir();

    // Обработка вызова без аргументов или с --help
    if (argc < 2 || std::string(argv[1]) == "--help") {
        PrintMenu();
        return 0;
    }

    // Проверка минимального количества аргументов
    if (argc < 3) {
        std::cerr << "Ошибка: Недостаточно аргументов!\n";
        PrintMenu();
        return 1;
    }

    std::string operation = argv[1];
    std::vector<std::string> words;
    std::string outputFile;

    
    try
    {
        if (operation == "1") { // Объединение файлов
            if (argc < 5) {
                std::cerr << "Ошибка: Для операции объединения нужно 4 аргумента (1 file1 file2 output)\n";
                return 1;
            }
            std::vector<std::string> inputFiles = { argv[2], argv[3] };
            words = ConcatFiles(inputFiles);
            outputFile = argv[4];
        }
        else if (operation == "2") { // Обрезка слов
            if (argc < 5) {
                std::cerr << "Ошибка: Для операции обрезки нужно 4 аргумента (2 input длина output)\n";
                return 1;
            }
            size_t length = std::stoul(argv[3]);
            words = ReadWordsFromFile(argv[2]);
            words = CutWords(words, length);
            outputFile = argv[4];
        }
        else if (operation == "3") { // Реверс слов
            if (argc < 4) {
                std::cerr << "Ошибка: Для операции реверса нужно 3 аргумента (3 input output)\n";
                return 1;
            }
            words = ReadWordsFromFile(argv[2]);
            words = ReverseWords(words);
            outputFile = argv[3];
        }
        else {
            std::cerr << "Ошибка: Неизвестная операция '" << operation << "'\n";
            PrintMenu();
            return 1;
        }

        WriteWordsToFile(outputFile, words);
        std::cout << "Операция завершена. Результат записан в файл " << outputFile << ".\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
