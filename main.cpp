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
const int N = 20;

void turtleModule() {
    char field[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            field[i][j] = '.';
    int x = 0, y = 0;     // x - столбец, y - строка
    int dir = 0;          // 0 - вправо, 1 - вниз, 2 - влево, 3 - вверх
    bool pen = false;     // перо опущено?
    int dx[4] = { 1, 0, -1, 0 };
    int dy[4] = { 0, 1, 0, -1 };

    cout << "Команды: 1 - перо вверх, 2 - перо вниз, 3 - вправо, 4 - влево," << endl;
    cout << "5 n - вперёд на n, 7 n - назад на n, 6 - показать поле, 9 - выход" << endl;
    int cmd = 0;
    while (cmd != 9) {
        cout << "Команда: ";
        cin >> cmd;
        if (cmd == 1) {
            pen = false;
        } else if (cmd == 2) {
            pen = true;
            field[y][x] = '*';
        } else if (cmd == 3) {
            dir = (dir + 1) % 4;
        } else if (cmd == 4) {
            dir = (dir + 3) % 4;
        } else if (cmd == 5 || cmd == 7) {
            int n;
            cin >> n;
            if (n < 0) {
                cout << "Ошибка: неверное число шагов" << endl;
                continue;
            }
            int step = 1;
            if (cmd == 7) step = -1;
            for (int k = 0; k < n; k++) {
                int nx = x + dx[dir] * step;
                int ny = y + dy[dir] * step;
                if (nx < 0 || nx >= N || ny < 0 || ny >= N)
                    break;                 // край поля
                x = nx;
                y = ny;
                if (pen) field[y][x] = '*';
            }
        } else if (cmd == 6) {
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++)
                    cout << field[i][j] << ' ';
                cout << endl;
            }
        } else if (cmd != 9) {
            cout << "Ошибка: неизвестная команда" << endl;
        }
    }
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
