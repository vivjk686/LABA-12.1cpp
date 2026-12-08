#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
    {
        cout << "Помилка створення файлу!" << endl;
        return;
    }

    char ch;
    int x;
    do
    {
        cout << "Введіть ціле число: ";
        cin >> x;
        fout.write((char*)&x, sizeof(x));
        cout << "Продовжити? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }

    int x;
    while (fin.read((char*)&x, sizeof(x)))
        cout << x << " ";
    cout << endl;

    fin.close();
}

void ProcessBIN(const char* fname, const char* gname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return;

    bool hasOdd = false, hasEven = false;
    int maxOdd = 0, minEven = 0;
    int x;

    while (fin.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)
        {
            if (!hasOdd || x > maxOdd)
            {
                maxOdd = x;
                hasOdd = true;
            }
        }
        else
        {
            if (!hasEven || x < minEven)
            {
                minEven = x;
                hasEven = true;
            }
        }
    }
    fin.close();

    ofstream gout(gname, ios::binary);
    if (!gout)
        return;

    if (hasOdd)
        gout.write((char*)&maxOdd, sizeof(maxOdd));
    if (hasEven)
        gout.write((char*)&minEven, sizeof(minEven));

    gout.close();
}

#ifndef UNIT_TEST
int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char fname[100], gname[100];
    cout << "Введіть ім'я вхідного файлу (наприклад f.dat): ";
    cin >> fname;

    CreateBIN(fname);

    cout << "\nВміст вхідного файлу " << fname << ": ";
    PrintBIN(fname);

    cout << "Введіть ім'я результуючого файлу (наприклад g.dat): ";
    cin >> gname;

    ProcessBIN(fname, gname);

    cout << "\nВміст результуючого файлу " << gname << " (макс. непарне, мін. парне): ";
    PrintBIN(gname);

    return 0;
}
#endif
