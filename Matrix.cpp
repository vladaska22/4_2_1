// Matrix.cpp
#include "Matrix.h"
#include <sstream>
#include <cmath>
#include <stdexcept>

using namespace std;

// Конструктор за умовчанням
Matrix::Matrix() {
    size = MAX_SIZE;
    K = 1;
    N = 1;
    count = K * N;
    data = new int[size]{0};
}

// Конструктор ініціалізації
Matrix::Matrix(int k, int n) {
    size = MAX_SIZE;
    setK(k);
    setN(n);
    count = K * N;
    data = new int[size]{0};
}

// Конструктор ініціалізації літерним рядком (формат: "рядки стовпці ел1 ел2 ...")
Matrix::Matrix(const string& str) {
    size = MAX_SIZE;
    stringstream ss(str);
    int k, n;
    ss >> k >> n;
    setK(k);
    setN(n);
    count = K * N;
    data = new int[size]{0};
    for (int i = 0; i < count; ++i) {
        if (!(ss >> data[i])) break;
    }
}

// Конструктор копіювання
Matrix::Matrix(const Matrix& other) {
    K = other.K;
    N = other.N;
    size = other.size;
    count = other.count;
    data = new int[size];
    for (int i = 0; i < count; ++i) {
        data[i] = other.data[i];
    }
}

// Деструктор
Matrix::~Matrix() {
    delete[] data;
}

// Геттери
int Matrix::getK() const { return K; }
int Matrix::getN() const { return N; }
int Matrix::getSize() const { return size; }
int Matrix::getCount() const { return count; }

// Сеттери з перевіркою
void Matrix::setK(int k) {
    if (k <= 0 || k > MAX_SIZE) throw invalid_argument("Некоректна кількість рядків");
    K = k;
    count = K * N;
}

void Matrix::setN(int n) {
    if (n <= 0 || (K * n) > MAX_SIZE) throw invalid_argument("Некоректна кількість стовпців");
    N = n;
    count = K * N;
}

// Норма матриці (модуль різниці макс і мін елементів)
int Matrix::norm() const {
    if (count == 0) return 0;
    int maxEl = data[0], minEl = data[0];
    for (int i = 1; i < count; ++i) {
        if (data[i] > maxEl) maxEl = data[i];
        if (data[i] < minEl) minEl = data[i];
    }
    return abs(maxEl - minEl);
}

// Перевантаження операції присвоєння
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        K = other.K;
        N = other.N;
        count = other.count;
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

// Приведення типу – перетворення у літерний рядок
Matrix::operator string() const {
    stringstream ss;
    for (int i = 0; i < K; ++i) {
        for (int j = 0; j < N; ++j) {
            ss << data[i * N + j] << "\t";
        }
        ss << "\n";
    }
    return ss.str();
}

// Перевантаження індексування
int* Matrix::operator[](int index) {
    if (index < 0 || index >= K) throw out_of_range("Індекс рядка поза межами");
    return &data[index * N];
}

const int* Matrix::operator[](int index) const {
    if (index < 0 || index >= K) throw out_of_range("Індекс рядка поза межами");
    return &data[index * N];
}

// Префіксний інкремент
Matrix& Matrix::operator++() {
    for (int i = 0; i < count; ++i) data[i]++;
    return *this;
}

// Постфіксний інкремент
Matrix Matrix::operator++(int) {
    Matrix temp(*this);
    for (int i = 0; i < count; ++i) data[i]++;
    return temp;
}

// Префіксний декремент
Matrix& Matrix::operator--() {
    for (int i = 0; i < count; ++i) data[i]--;
    return *this;
}

// Постфіксний декремент
Matrix Matrix::operator--(int) {
    Matrix temp(*this);
    for (int i = 0; i < count; ++i) data[i]--;
    return temp;
}

// Множення на скаляр
Matrix operator*(const Matrix& m, int scalar) {
    Matrix res(m);
    for (int i = 0; i < res.count; ++i) res.data[i] *= scalar;
    return res;
}

Matrix operator*(int scalar, const Matrix& m) {
    return m * scalar; // використовуємо вже написаний оператор
}

// Порівняння матриць
bool operator==(const Matrix& m1, const Matrix& m2) {
    if (m1.K != m2.K || m1.N != m2.N) return false;
    for (int i = 0; i < m1.count; ++i) {
        if (m1.data[i] != m2.data[i]) return false;
    }
    return true;
}

bool operator!=(const Matrix& m1, const Matrix& m2) {
    return !(m1 == m2);
}

// Вивід на екран
ostream& operator<<(ostream& out, const Matrix& m) {
    out << string(m);
    return out;
}

// Введення з клавіатури
istream& operator>>(istream& in, Matrix& m) {
    cout << "Введіть кількість рядків (K) та стовпців (N): ";
    int k, n;
    in >> k >> n;
    m.setK(k);
    m.setN(n);
    cout << "Введіть " << m.getCount() << " елементів матриці:\n";
    for (int i = 0; i < m.getCount(); ++i) {
        in >> m.data[i];
    }
    return in;
}