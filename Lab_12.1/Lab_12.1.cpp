#include <iostream>
#include <fstream>
#include <string>
#include <windows.h> // ! ВАЖЛИВО: Бібліотека для налаштування консолі Windows

using namespace std;

// Функція перевірки, чи входить символ у слово "інформатика"
bool IsInfoChar(char c)
{
    // Набір символів для перевірки. 
    // Важливо: тут мають бути і малі, і великі літери.
    string target = "інформатикаІНФОРМАТИКА";
    for (unsigned i = 0; i < target.length(); i++)
    {
        if (c == target[i])
            return true;
    }
    return false;
}

void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);
    char ch;
    string s;
    do
    {
        if (cin.peek() == '\n') cin.ignore();

        cout << "enter line: ";
        getline(cin, s); // Вводимо рядок (наприклад, "інформатика")

        for (unsigned i = 0; i < s.length(); i++)
        {
            fout.write((char*)&s[i], sizeof(char));
        }
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
    fout.close();
}

void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);
    char c;

    if (!fin) {
        cout << "Error opening file: " << fname << endl;
        return;
    }

    cout << "--- File Content: " << fname << " ---" << endl;

    while (fin.read((char*)&c, sizeof(c)))
    {
        cout << c;
    }
    cout << endl << endl;
    fin.close();
}

void ProcessBIN(char* fname, char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);
    char c;

    while (f.read((char*)&c, sizeof(c)))
    {
        if (IsInfoChar(c))
            g.write((char*)&c, sizeof(c));
    }
    f.close();
    g.close();
}

int main()
{
    // !!! НАЛАШТУВАННЯ КОДУВАННЯ ДЛЯ WINDOWS !!!
    SetConsoleCP(1251);       // Налаштовуємо введення на кирилицю
    SetConsoleOutputCP(1251); // Налаштовуємо виведення на кирилицю

    char fname[100];
    cout << "enter file name 1: "; cin >> fname;
    CreateBIN(fname);

    PrintBIN(fname);

    char gname[100];
    cout << "enter result file name: "; cin >> gname;

    ProcessBIN(fname, gname);

    PrintBIN(gname);

    return 0;
}