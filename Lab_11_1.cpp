// Lab_11_1.cpp
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі.
// Варіант 8.
// Виконала: Кучер Софія.
//
// Дано текстовий файл t.
// Вияснити, чи є в цьому файлі всі букви, що входять в слово "while".

#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

bool ContainsAllLetters(ifstream& fin, const string& word);
string AddTxtExtension(const string& fname);
void WaitForEnter();

int main()
{
    string fname;
    cout << "Enter text file name (without .txt): ";
    cin >> fname;
    fname = AddTxtExtension(fname);          // t -> t.txt

    ifstream fin(fname);                     // відкриваємо файл для читання
    if (!fin)
    {
        cout << "Error: cannot open file \"" << fname << "\"" << endl;
        WaitForEnter();
        return 1;
    }

    if (ContainsAllLetters(fin, "while"))
        cout << "The file contains all letters of the word \"while\"" << endl;
    else
        cout << "The file does NOT contain all letters of the word \"while\"" << endl;
    fin.close();

    WaitForEnter();
    return 0;
}

// повертає true, якщо у текстовому файлі є всі букви слова word
// (послідовний перегляд файлу посимвольно; великі й малі букви не розрізняються)
bool ContainsAllLetters(ifstream& fin, const string& word)
{
    bool found[256] = { false };     // found[c] – чи траплявся символ c у файлі
    char c;
    while (fin.get(c))               // читаємо файл посимвольно до кінця
        found[tolower((unsigned char)c)] = true;

    for (size_t i = 0; i < word.length(); i++)
        if (!found[tolower((unsigned char)word[i])])
            return false;            // хоча б однієї букви немає
    return true;
}

// додає до імені файлу розширення ".txt", якщо розширення не вказане
// (наприклад, "t" -> "t.txt"; "t.txt" та "data.dat" залишаються без змін)
string AddTxtExtension(const string& fname)
{
    size_t slash = fname.find_last_of("/\\");                 // початок імені після шляху
    size_t dot   = fname.find_last_of('.');
    if (dot == string::npos || (slash != string::npos && dot < slash))
        return fname + ".txt";                                  // крапки в імені немає
    return fname;
}

// очікування натискання Enter, щоб вікно консолі не закривалося
void WaitForEnter()
{
    cin.clear();                                            // скидаємо можливі помилки потоку
    cin.ignore(numeric_limits<streamsize>::max(), '\n');    // прибираємо залишок рядка після вводу
    cout << "Press Enter to exit...";
    cin.get();
}
