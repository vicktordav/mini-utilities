// Проект «Мини-утилиты». Release 1
// Модули: 1 - Часы, 2 - Шифр Цезаря, 3 - Черепашья графика
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------- Модуль 1. Часы ----------
// Вывод числа с ведущим нулём (5 -> 05)
void print2(int x) {
    if (x < 10) cout << 0;
    cout << x;
}

void clockModule() {
    int format = 0, count = 0;
    cout << "Формат времени (1 - 24 часа, 2 - 12 часов): ";
    cin >> format;
    cout << "Сколько раз обновить время (1-60): ";
    cin >> count;
    if ((format != 1 && format != 2) || count < 1 || count > 60) {
        cout << "Ошибка: неверные данные" << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        time_t now = time(0);
        tm* t = localtime(&now);
        int h = t->tm_hour;
        if (format == 2) {
            h = h % 12;
            if (h == 0) h = 12;
        }
        cout << "\r";
        print2(h);
        cout << ":";
        print2(t->tm_min);
        cout << ":";
        print2(t->tm_sec);
        if (format == 2) {
            if (t->tm_hour < 12) cout << " AM";
            else cout << " PM";
        }
        cout << flush;
        while (time(0) == now) { }   // ждём следующую секунду
    }
    cout << endl;
}

// ---------- Модуль 2. Шифр Цезаря ----------
string caesar(string text, int key, bool encrypt) {
    if (!encrypt) key = 26 - key;
    for (int i = 0; i < text.length(); i++) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z')
            text[i] = 'A' + (c - 'A' + key) % 26;
        else if (c >= 'a' && c <= 'z')
            text[i] = 'a' + (c - 'a' + key) % 26;
    }
    return text;
}

void caesarModule() {
    int mode = 0, key = 0;
    cout << "Режим (1 - шифрование, 2 - дешифрование): ";
    cin >> mode;
    cout << "Ключ (1-25): ";
    cin >> key;
    if ((mode != 1 && mode != 2) || key < 1 || key > 25) {
        cout << "Ошибка: неверные данные" << endl;
        return;
    }
    string text;
    cin.ignore(10000, '\n');
    cout << "Введите текст (латинские буквы): ";
    getline(cin, text);
    cout << "Результат: " << caesar(text, key, mode == 1) << endl;
}


// ---------- Модуль 3. Черепашья графика ----------
void turtleModule() {
    cout << "Модуль в разработке" << endl;
}

// ---------- Главное меню ----------
int main() {
    setlocale(LC_ALL, "Russian");
    int choice = -1;
    while (choice != 0) {
        cout << endl << "=== Мини-утилиты ===" << endl;
        cout << "1 - Часы" << endl;
        cout << "2 - Шифр Цезаря" << endl;
        cout << "3 - Черепашья графика" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (choice == 1) clockModule();
        else if (choice == 2) caesarModule();
        else if (choice == 3) turtleModule();
        else if (choice != 0) cout << "Ошибка: нет такого пункта" << endl;
    }
    return 0;
}
