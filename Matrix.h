// Matrix.h
// Лабораторна робота № 2.4
// Виконала: студентка групи РІ-11 Слободянюк Влада

#pragma once
#include <iostream>
#include <string>

using namespace std;

class Matrix {
private:
    int K;          // кількість рядків
    int N;          // кількість стовпців
    int size;       // максимальна кількість елементів масиву
    int count;      // поточна кількість елементів масиву (K * N)
    int* data;      // вказівник на одновимірний масив, що моделює 2D матрицю

public:
    static const int MAX_SIZE = 1000; // максимально можливий розмір масиву заданий константою

    // Конструктори та деструктор
    Matrix();
    Matrix(int k, int n);
    Matrix(const string& str); // ініціалізація літерним рядком
    Matrix(const Matrix& other);
    ~Matrix();

    // Методи доступу (геттери) константні
    int getK() const;
    int getN() const;
    int getSize() const;
    int getCount() const;

    // Методи модифікації (сеттери з перевіркою)
    void setK(int k);
    void setN(int n);

    // Специфічні методи (Варіант 22)
    int norm() const; // Обчислення норми матриць

    // Перевантаження унарних операцій та індексування (як методи класу)
    Matrix& operator=(const Matrix& other);
    operator string() const;
    int* operator[](int index);             // для доступу m[i][j]
    const int* operator[](int index) const; // для константних об'єктів

    // Інкремент та декремент
    Matrix& operator++();    // префіксний
    Matrix operator++(int);  // постфіксний
    Matrix& operator--();    // префіксний
    Matrix operator--(int);  // постфіксний

    // Перевантаження бінарних операцій (як зовнішні дружні функції)
    friend Matrix operator*(const Matrix& m, int scalar); // множення на скаляр
    friend Matrix operator*(int scalar, const Matrix& m);
    friend bool operator==(const Matrix& m1, const Matrix& m2); // порівняння
    friend bool operator!=(const Matrix& m1, const Matrix& m2);
    friend ostream& operator<<(ostream& out, const Matrix& m);
    friend istream& operator>>(istream& in, Matrix& m);
};