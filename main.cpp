// main.cpp
#include <iostream>
#include <cassert>
#include "Matrix.h"

using namespace std;

// Допоміжна структура для демонстрації pragma pack(1)
#pragma pack(push, 1)
class MatrixPacked {
    int K;
    int N;
    int size;
    int count;
    int* data;
};
#pragma pack(pop)

// Функція з юніт-тестами
void runUnitTests() {
    // 1. Тест конструкторів
    Matrix m1(2, 2);
    m1[0][0] = 1; m1[0][1] = 2;
    m1[1][0] = 3; m1[1][1] = 4;
    assert(m1.getK() == 2 && m1.getN() == 2);

    // 2. Тест рядка та порівняння
    Matrix m2("2 2 1 2 3 4");
    assert(m1 == m2);

    // 3. Тест множення на скаляр
    Matrix m3 = m1 * 2;
    assert(m3[0][0] == 2 && m3[1][1] == 8);

    // 4. Тест норми
    assert(m1.norm() == 3); // |4 - 1| = 3

    // 5. Тест інкременту
    Matrix m4 = m1;
    m4++;
    assert(m4[0][0] == 2 && m4[1][1] == 5);
}

int main() {
    setlocale(LC_ALL, "ukr");

    // Запуск юніт-тестів
    runUnitTests();
    cout << "✅ Всі юніт-тести успішно пройдено!\n";
    cout << "-----------------------------------\n";

    // Демонстрація розміру класу
    cout << "Розмір класу Matrix без #pragma pack(1): " << sizeof(Matrix) << " байт" << endl;
    cout << "Розмір класу Matrix з #pragma pack(1): " << sizeof(MatrixPacked) << " байт" << endl;
    cout << "-----------------------------------\n";

    // Демонстрація масиву об'єктів
    cout << "\n=== Демонстрація масиву об'єктів ===\n";
    Matrix arr[2];
    arr[0] = Matrix("2 2 1 1 1 1");
    arr[1] = Matrix("2 2 5 5 5 5");
    cout << "Матриця arr[0]:\n" << arr[0];
    cout << "Матриця arr[1]:\n" << arr[1];

    // Інтерактивна частина (робота з твоїми даними)
    cout << "\n=== Робота з вашою матрицею ===\n";
    Matrix myMatrix;
    cin >> myMatrix;

    cout << "\nВи ввели матрицю:\n" << myMatrix;

    // Обчислення норми
    cout << "-> Норма вашої матриці: " << myMatrix.norm() << endl;

    // Множення на скаляр
    int scalar;
    cout << "\nВведіть ціле число (скаляр) для множення: ";
    cin >> scalar;
    Matrix multipliedMatrix = myMatrix * scalar;
    cout << "Ваша матриця, помножена на " << scalar << ":\n" << multipliedMatrix;

    // Порівняння матриць
    cout << "-> Порівнюємо початкову матрицю з помноженою (myMatrix == multipliedMatrix):\n";
    if (myMatrix == multipliedMatrix) {
        cout << "Результат: Матриці однакові.\n";
    } else {
        cout << "Результат: Матриці різні.\n";
    }

    return 0;
}