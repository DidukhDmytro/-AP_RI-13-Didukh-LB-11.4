#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

void showMenu();
void createFile(const string &filename);
void addFirmData(const string &filename);
void processFile(const string &inputFile, const string &outputFile);
int findMaxPriceInLine(const string &line);
void waitForEnter();

int main() {
    string filename;

    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    int choice = -1;

    do {
        showMenu();
        cout << "Ваш вибір: ";

        while (!(cin >> choice)) {
            cout << "Помилка! Введіть число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                createFile(filename);
                break;

            case 2:
                addFirmData(filename);
                break;

            case 3: {
                string newFile;
                cout << "Введіть назву нового файлу: ";
                cin >> newFile;
                processFile(filename, newFile);
                break;
            }

            case 0:
                cout << "Вихід з програми...\n";
                break;

            default:
                cout << "Невірний пункт меню!\n";
        }

    } while (choice != 0);

    return 0;
}



void showMenu() {
    cout << "\n=========== М Е Н Ю ===========\n";
    cout << "1. Створити файл (очистити)\n";
    cout << "2. Додати інформацію про фірму\n";
    cout << "3. Обробити файл і створити новий\n";
    cout << "0. Вийти\n";
    cout << "================================\n";
}

void createFile(const string &filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Не вдалося створити файл!\n";
        return;
    }
    cout << "Файл успішно створено.\n";
    fout.close();
    waitForEnter();
}

void addFirmData(const string &filename) {
    ofstream fout(filename, ios::app);
    if (!fout.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    string firm;
    cout << "Введіть назву фірми: ";
    cin >> firm;

    fout << firm;

    int count;
    cout << "Скільки автомобілів хочете додати? ";
    while (!(cin >> count) || count <= 0) {
        cout << "Помилка! Введіть додатне число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    for (int i = 0; i < count; i++) {
        string model;
        double price;

        cout << "\nМарка #" << i + 1 << ": ";
        cin >> model;

        cout << "Ціна: ";
        while (!(cin >> price) || price <= 0) {
            cout << "Помилка! Введіть додатне число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        fout << " " << model << " " << price;
    }

    fout << endl;
    cout << "Дані додано!\n";
    fout.close();
    waitForEnter();
}

int findMaxPriceInLine(const string &line) {
    stringstream ss(line);
    string firm;
    ss >> firm;

    double maxPrice = -1;
    string model;
    double price;

    while (ss >> model >> price) {
        if (price > maxPrice)
            maxPrice = price;
    }

    return maxPrice;
}

void processFile(const string &inputFile, const string &outputFile) {
    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cout << "Помилка відкриття вхідного файлу!\n";
        return;
    }

    ofstream fout(outputFile);
    if (!fout.is_open()) {
        cout << "Помилка відкриття вихідного файлу!\n";
        return;
    }

    string line;

    while (getline(fin, line)) {
        int maxPrice = findMaxPriceInLine(line);
        fout << line << " MAX=" << maxPrice << endl;
    }

    fin.close();
    fout.close();

    cout << "Новий файл успішно створено!\n";
    waitForEnter();
}

void waitForEnter() {
    cout << "Натисніть Enter для продовження...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
