#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <Windows.h>
#pragma execution_character_set("utf-8")

using namespace std;

void ShowMenu();
int GetMenuChoice();

string InputFileName(const string& prompt);
double InputExchangeRate();

bool OpenInputFile(ifstream& fin, const string& filename);
bool OpenOutputFile(ofstream& fout, const string& filename);

void PrintFile(const string& filename);

bool ParseLine(const string& line, string& firm, string& product, double& priceUSD);
double ConvertToUAH(double priceUSD, double rate);
string BuildOutputLine(const string& firm, const string& product, double priceUSD, double priceUAH);

bool ProcessFile(const string& inputFileName, const string& outputFileName, double rate);

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    string inputFileName;
    string outputFileName;
    double rate = 45.0;
    int choice;

    do
    {
        ShowMenu();
        choice = GetMenuChoice();

        switch (choice)
        {
        case 1:
            inputFileName = InputFileName("Введіть ім'я вхідного файлу: ");
            PrintFile(inputFileName);
            break;

        case 2:
            inputFileName = InputFileName("Введіть ім'я вхідного файлу: ");
            outputFileName = InputFileName("Введіть ім'я вихідного файлу: ");
            rate = InputExchangeRate();

            if (ProcessFile(inputFileName, outputFileName, rate))
                cout << "Файл успішно опрацьовано і записано у новий файл." << endl;
            else
                cout << "Не вдалося опрацювати файл." << endl;
            break;

        case 3:
            outputFileName = InputFileName("Введіть ім'я вихідного файлу: ");
            PrintFile(outputFileName);
            break;

        case 0:
            cout << "Завершення роботи програми." << endl;
            break;

        default:
            cout << "Невірний пункт меню. Спробуйте ще раз." << endl;
        }

        cout << endl;

    } while (choice != 0);

    return 0;
}

void ShowMenu()
{
    cout << "========================================" << endl;
    cout << "1 - Вивести вхідний файл" << endl;
    cout << "2 - Опрацювати файл і створити новий" << endl;
    cout << "3 - Вивести вихідний файл" << endl;
    cout << "0 - Вийти" << endl;
    cout << "========================================" << endl;
}

int GetMenuChoice()
{
    int choice;
    cout << "Оберіть пункт меню: ";
    cin >> choice;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка введення. Введіть ціле число: ";
        cin >> choice;
    }

    cin.ignore(1000, '\n');
    return choice;
}

string InputFileName(const string& prompt)
{
    string filename;

    do
    {
        cout << prompt;
        getline(cin, filename);

        if (filename.empty())
            cout << "Ім'я файлу не може бути порожнім. Спробуйте ще раз." << endl;

    } while (filename.empty());

    return filename;
}

double InputExchangeRate()
{
    double rate;

    cout << "Введіть курс долара: ";
    cin >> rate;

    while (cin.fail() || rate <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка. Введіть додатнє число: ";
        cin >> rate;
    }

    cin.ignore(1000, '\n');
    return rate;
}

bool OpenInputFile(ifstream& fin, const string& filename)
{
    fin.open(filename);

    if (!fin.is_open())
    {
        cout << "Помилка відкриття файлу для читання: " << filename << endl;
        return false;
    }

    return true;
}

bool OpenOutputFile(ofstream& fout, const string& filename)
{
    fout.open(filename);

    if (!fout.is_open())
    {
        cout << "Помилка відкриття файлу для запису: " << filename << endl;
        return false;
    }

    return true;
}

void PrintFile(const string& filename)
{
    ifstream fin;

    if (!OpenInputFile(fin, filename))
        return;

    string line;

    cout << "Вміст файлу " << filename << ":" << endl;
    cout << "----------------------------------------" << endl;

    while (getline(fin, line))
    {
        cout << line << endl;
    }

    cout << "----------------------------------------" << endl;

    fin.close();
}

bool ParseLine(const string& line, string& firm, string& product, double& priceUSD)
{
    size_t p1 = line.find(';');
    size_t p2 = line.find(';', p1 + 1);

    if (p1 == string::npos || p2 == string::npos)
        return false;

    firm = line.substr(0, p1);
    product = line.substr(p1 + 1, p2 - p1 - 1);

    string priceStr = line.substr(p2 + 1);

    if (firm.empty() || product.empty() || priceStr.empty())
        return false;

    stringstream sin(priceStr);
    sin >> priceUSD;

    if (sin.fail())
        return false;

    return true;
}

double ConvertToUAH(double priceUSD, double rate)
{
    return priceUSD * rate;
}

string BuildOutputLine(const string& firm, const string& product, double priceUSD, double priceUAH)
{
    stringstream sout;
    sout << firm << ';'
        << product << ';'
        << fixed << setprecision(2) << priceUSD << ';'
        << fixed << setprecision(2) << priceUAH;

    return sout.str();
}

bool ProcessFile(const string& inputFileName, const string& outputFileName, double rate)
{
    ifstream fin;
    ofstream fout;

    if (!OpenInputFile(fin, inputFileName))
        return false;

    if (!OpenOutputFile(fout, outputFileName))
    {
        fin.close();
        return false;
    }

    string line;
    string firm, product;
    double priceUSD, priceUAH;
    string newLine;
    int lineNumber = 0;

    while (getline(fin, line))
    {
        lineNumber++;

        if (line.empty())
            continue;

        if (!ParseLine(line, firm, product, priceUSD))
        {
            cout << "Помилка у рядку " << lineNumber
                << ". Рядок має неправильний формат і буде пропущений." << endl;
            continue;
        }

        priceUAH = ConvertToUAH(priceUSD, rate);
        newLine = BuildOutputLine(firm, product, priceUSD, priceUAH);

        fout << newLine << endl;
    }

    fin.close();
    fout.close();

    return true;
}