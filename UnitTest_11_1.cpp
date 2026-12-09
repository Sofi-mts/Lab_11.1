// Юніт-тест до лабораторної роботи № 11.1, варіант 8
// Запуск: відкрити цей файл у VS Code і натиснути F5.

#define main lab_main          // беремо функції з лаби, але без її main()
#include "Lab_11_1.cpp"
#undef main

int passed = 0, failed = 0;

#define CHECK_EQ(expected, actual)                                   \
    if ((expected) == (actual)) passed++;                            \
    else { failed++; cout << "FAIL line " << __LINE__ << endl; }

// створює тестовий текстовий файл із заданим вмістом
void MakeFile(const char* fname, const char* text) {
    ofstream fout(fname);
    fout << text;
}

void TestContainsAllLetters() {
    MakeFile("test1.txt", "Hello world,\nit is fine");   // є w, h, i, l, e
    ifstream f1("test1.txt");
    CHECK_EQ(true, ContainsAllLetters(f1, "while"));
    f1.close();

    MakeFile("test2.txt", "Hello world");                // немає букви i
    ifstream f2("test2.txt");
    CHECK_EQ(false, ContainsAllLetters(f2, "while"));
    f2.close();

    remove("test1.txt"); remove("test2.txt");
}

int main() {
    TestContainsAllLetters();

    cout << "Checks passed: " << passed << ", failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    system("pause");
    return failed == 0 ? 0 : 1;
}
