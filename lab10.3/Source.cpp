#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <windows.h> // Для коректного відображення кирилиці в консолі

using namespace std;

// Структура згідно з умовою завдання
struct Employee {
    string surnameInitials;
    string position;
    int hireYear;
    double salary;
};

// --- Допоміжні функції вводу ---
int inputInt(const string& text, int min, int max) {
    int x;
    while (true) {
        cout << text;
        if (cin >> x && x >= min && x <= max) break;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка вводу! Діапазон: [" << min << ".." << max << "]\n";
    }
    return x;
}

double inputDouble(const string& text, double min) {
    double x;
    while (true) {
        cout << text;
        if (cin >> x && x >= min) break;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка вводу! Число має бути не менше " << min << endl;
    }
    return x;
}

string inputString(const string& text) {
    string s;
    cout << text;
    cin.ignore(cin.rdbuf()->in_avail(), '\n'); // Очищення буфера
    getline(cin, s);
    return s;
}

// --- Функції для роботи зі списком ---

void printHeader() {
    cout << "\n===============================================================================\n";
    cout << "| № | Прізвище та ініціали    | Посада              | Рік   | Оклад         |\n";
    cout << "===============================================================================\n";
}

void printEmployee(const Employee& e, int index) {
    cout << left << "| " << setw(2) << index + 1
        << "| " << setw(23) << e.surnameInitials
        << "| " << setw(20) << e.position
        << "| " << setw(6) << e.hireYear
        << "| " << setw(13) << fixed << setprecision(2) << e.salary << "|\n";
}

// 1. ПЕРЕГЛЯД списку
void viewEmployees(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок службовців порожній.\n";
        return;
    }
    printHeader();
    for (int i = 0; i < size; i++) printEmployee(arr[i], i);
    cout << "===============================================================================\n";
}

// 2. ПОПОВНЕННЯ списку (додавання одного)
void addEmployee(Employee*& arr, int& size) {
    Employee* newArr = new Employee[size + 1];
    for (int i = 0; i < size; i++) newArr[i] = arr[i];

    cout << "\n--- Додавання нового службовця ---\n";
    newArr[size].surnameInitials = inputString("Прізвище та ініціали: ");
    newArr[size].position = inputString("Посада: ");
    newArr[size].hireYear = inputInt("Рік прийому: ", 1900, 2026);
    newArr[size].salary = inputDouble("Оклад: ", 0);

    delete[] arr;
    arr = newArr;
    size++;
    cout << "Службовця успішно додано!\n";
}

// 3. ПОШУК за прізвищем
int findEmployeeBySurname(Employee* arr, int size, string surname) {
    for (int i = 0; i < size; i++) {
        // Перевірка на повний збіг або входження підрядка
        if (arr[i].surnameInitials == surname) {
            return i; // Повертаємо номер у масиві
        }
    }
    return -1; // Якщо не знайдено
}

void showEmployeeBySurname(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    string surname = inputString("Введіть прізвище для пошуку: ");
    int index = findEmployeeBySurname(arr, size, surname);

    if (index == -1) {
        cout << "Службовця не знайдено.\n";
    }
    else {
        printHeader();
        printEmployee(arr[index], index);
        cout << "===============================================================================\n";
    }
}

// 4. ФАЙЛОВІ ОПЕРАЦІЇ
void saveToFile(Employee* arr, int size) {
    ofstream fout("employees.txt");
    fout << size << endl;
    for (int i = 0; i < size; i++) {
        fout << arr[i].surnameInitials << "\n" << arr[i].position << "\n"
            << arr[i].hireYear << "\n" << arr[i].salary << endl;
    }
    cout << "Дані збережено у файл 'employees.txt'.\n";
}

void loadFromFile(Employee*& arr, int& size) {
    ifstream fin("employees.txt");
    if (!fin) {
        cout << "Файл не знайдено. Починаємо з порожнього списку.\n";
        return;
    }
    delete[] arr;
    fin >> size;
    fin.ignore();
    arr = new Employee[size];
    for (int i = 0; i < size; i++) {
        getline(fin, arr[i].surnameInitials);
        getline(fin, arr[i].position);
        fin >> arr[i].hireYear >> arr[i].salary;
        fin.ignore();
    }
    cout << "Дані зчитано успішно (" << size << " записів).\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Employee* arr = nullptr;
    int size = 0;

    // Автоматичне завантаження при старті
    loadFromFile(arr, size);

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Переглянути список\n";
        cout << "2. Поповнити список (додати службовця)\n";
        cout << "3. Пошук службовця за прізвищем\n";
        cout << "4. Зберегти зміни у файл\n";
        cout << "0. Вихід\n";
        choice = inputInt("Ваш вибір: ", 0, 4);

        switch (choice) {
        case 1: viewEmployees(arr, size); break;
        case 2: addEmployee(arr, size); break;
        case 3: showEmployeeBySurname(arr, size); break;
        case 4: saveToFile(arr, size); break;
        }
    } while (choice != 0);

    delete[] arr;
    return 0;
}