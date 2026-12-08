#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <iomanip>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#include <windows.h>
#endif

// ============================================================================
// Ієрархія власних класів виняткових ситуацій
// ============================================================================

// Базовий клас винятків для класу Rectangle
class RectangleException : public std::exception {
protected:
    std::string message;
public:
    explicit RectangleException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Похідний виняток: некоректні значення при встановленні чи зміні полів
class InvalidDimensionException : public RectangleException {
public:
    explicit InvalidDimensionException(const std::string& msg)
        : RectangleException("Помилка встановлення параметрів: " + msg) {}
};

// Похідний виняток: спроба читання або використання неініціалізованих полів
class UninitializedRectangleException : public RectangleException {
public:
    explicit UninitializedRectangleException(const std::string& msg)
        : RectangleException("Помилка читання полів: " + msg) {}
};

// ============================================================================
// Клас ПРЯМОКУТНИК (Rectangle)
// ============================================================================
class Rectangle {
private:
    double a;           // Довжина сторони a
    double b;           // Довжина сторони b
    double diagonal;    // Довжина діагоналі
    double perimeter;   // Периметр прямокутника
    double area;        // Площа прямокутника
    bool initialized;   // Ознака коректної ініціалізації об'єкта

    // Допоміжний метод валідації числового значення сторони
    void validateValue(double value, const std::string& paramName) const {
        if (std::isnan(value) || std::isinf(value)) {
            throw InvalidDimensionException(
                "параметр '" + paramName + "' має бути скінченним числом."
            );
        }
        if (value <= 0.0) {
            throw InvalidDimensionException(
                "параметр '" + paramName + "' має бути більшим за 0 (отримано: " +
                std::to_string(value) + ")."
            );
        }
        if (value > 1e150) {
            throw InvalidDimensionException(
                "параметр '" + paramName + "' занадто великий (ризик переповнення)."
            );
        }
    }

    // Перевірка, чи ініціалізовано прямокутник перед читанням його полів
    void ensureInitialized() const {
        if (!initialized) {
            throw UninitializedRectangleException(
                "об'єкт прямокутника не ініціалізовано (сторони a та b не задані)."
            );
        }
    }

    // Автоматичний перерахунок діагоналі, периметра та площі
    void recalculate() {
        diagonal = std::hypot(a, b);   // sqrt(a^2 + b^2) без проміжного переповнення
        perimeter = 2.0 * (a + b);
        area = a * b;
    }

public:
    // 1. Конструктор за замовчуванням (створює неініціалізований об'єкт)
    Rectangle()
        : a(0.0), b(0.0), diagonal(0.0), perimeter(0.0), area(0.0), initialized(false) {}

    // 2. Конструктор з параметрами
    Rectangle(double sideA, double sideB)
        : a(0.0), b(0.0), diagonal(0.0), perimeter(0.0), area(0.0), initialized(false) {
        setSides(sideA, sideB);
    }

    // 3. Конструктор копіювання
    Rectangle(const Rectangle& other)
        : a(other.a), b(other.b), diagonal(other.diagonal),
          perimeter(other.perimeter), area(other.area), initialized(other.initialized) {}

    // Деструктор
    ~Rectangle() = default;

    // --- Методи встановлення значень полів (сеттери) з обробкою винятків ---
    void setSides(double sideA, double sideB) {
        validateValue(sideA, "a");
        validateValue(sideB, "b");
        a = sideA;
        b = sideB;
        initialized = true;
        recalculate();
    }

    void setA(double sideA) {
        validateValue(sideA, "a");
        a = sideA;
        if (b > 0.0) {
            initialized = true;
            recalculate();
        }
    }

    void setB(double sideB) {
        validateValue(sideB, "b");
        b = sideB;
        if (a > 0.0) {
            initialized = true;
            recalculate();
        }
    }

    // --- Методи читання значень полів (геттери) з обробкою винятків ---
    double getA() const {
        ensureInitialized();
        return a;
    }

    double getB() const {
        ensureInitialized();
        return b;
    }

    double getDiagonal() const {
        ensureInitialized();
        return diagonal;
    }

    double getPerimeter() const {
        ensureInitialized();
        return perimeter;
    }

    double getArea() const {
        ensureInitialized();
        return area;
    }

    // --- Перевантаження унарного оператора ++ (пропорційне збільшення сторін) ---
    // Префіксна форма: збільшує сторону 'a' на 1, а 'b' масштабує пропорційно (b_new = b * (a + 1) / a)
    Rectangle& operator++() {
        ensureInitialized();
        double newA = a + 1.0;
        double scale = newA / a;
        double newB = b * scale;

        validateValue(newA, "a");
        validateValue(newB, "b");

        a = newA;
        b = newB;
        recalculate();
        return *this;
    }

    // Постфіксна форма ++
    Rectangle operator++(int) {
        Rectangle temp = *this;
        ++(*this);
        return temp;
    }

    // --- Перевантаження унарного оператора -- (пропорційне зменшення сторін) ---
    // Префіксна форма: зменшує сторону 'a' на 1, а 'b' масштабує пропорційно (b_new = b * (a - 1) / a)
    Rectangle& operator--() {
        ensureInitialized();
        double newA = a - 1.0;
        if (newA <= 0.0) {
            throw InvalidDimensionException(
                "неможливо пропорційно зменшити сторони: нова довжина сторони 'a' <= 0."
            );
        }
        double scale = newA / a;
        double newB = b * scale;

        validateValue(newA, "a");
        validateValue(newB, "b");

        a = newA;
        b = newB;
        recalculate();
        return *this;
    }

    // Постфіксна форма --
    Rectangle operator--(int) {
        Rectangle temp = *this;
        --(*this);
        return temp;
    }

    // --- Перевантаження методів розрахунку площі (calculateArea) ---
    // 1. Площа поточного прямокутника
    double calculateArea() const {
        ensureInitialized();
        return a * b;
    }

    // 2. Площа прямокутника при заданому коефіцієнті масштабування сторін
    double calculateArea(double scaleFactor) const {
        ensureInitialized();
        validateValue(scaleFactor, "коефіцієнт масштабування");
        return (a * scaleFactor) * (b * scaleFactor);
    }

    // 3. Площа для довільних переданих сторін без зміни стану поточного об'єкта
    double calculateArea(double customA, double customB) const {
        validateValue(customA, "customA");
        validateValue(customB, "customB");
        return customA * customB;
    }

    // --- Перевантаження методів виведення даних про фігуру (printInfo) ---
    // 1. Повний вивід усіх параметрів прямокутника
    void printInfo() const {
        ensureInitialized();
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  Сторона a   : " << a << "\n"
                  << "  Сторона b   : " << b << "\n"
                  << "  Діагональ d : " << diagonal << "\n"
                  << "  Периметр P  : " << perimeter << "\n"
                  << "  Площа S     : " << area << "\n";
    }

    // 2. Стислий або повний вивід залежно від прапорця compact
    void printInfo(bool compact) const {
        ensureInitialized();
        if (compact) {
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Прямокутник [" << a << " x " << b << "] -> "
                      << "d = " << diagonal << ", P = " << perimeter << ", S = " << area << "\n";
        } else {
            printInfo();
        }
    }

    // 3. Вивід даних про фігуру із заголовком (міткою)
    void printInfo(const std::string& label) const {
        ensureInitialized();
        std::cout << "=== " << label << " ===\n";
        printInfo();
    }
};

// ============================================================================
// Головна функція програми
// ============================================================================
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::cout << "ЛАБОРАТОРНА РОБОТА №3. ВАРІАНТ 11 (КЛАС ПРЯМОКУТНИК)\n";
    std::cout << "-----------------------------------------------------\n\n";

    // --- КОМПЛЕКТ ВХІДНИХ ДАНИХ №1 (цілочисельні сторони: a = 3.0, b = 4.0) ---
    try {
        Rectangle rect1(3.0, 4.0);
        rect1.printInfo("Комплект №1: Початковий прямокутник (a = 3, b = 4)");

        ++rect1; // Пропорційне збільшення (відношення a/b = 0.75 зберігається)
        rect1.printInfo("Комплект №1: Після префіксного ++rect1");

        --rect1; // Пропорційне зменшення (повернення до початкових розмірів)
        rect1.printInfo("Комплект №1: Після префіксного --rect1");

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\nДемонстрація перевантажених методів calculateArea():\n";
        std::cout << "  1) Поточна площа: " << rect1.calculateArea() << "\n";
        std::cout << "  2) Площа при масштабі k = 2.0: " << rect1.calculateArea(2.0) << "\n";
        std::cout << "  3) Площа для сторін (6.0, 7.0): " << rect1.calculateArea(6.0, 7.0) << "\n\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "[Виняток у Комплекті №1]: " << ex.what() << "\n\n";
    }

    // --- КОМПЛЕКТ ВХІДНИХ ДАНИХ №2 (дробові сторони: a = 5.5, b = 8.2) ---
    try {
        Rectangle rect2;
        rect2.setSides(5.5, 8.2);
        std::cout << "Комплект №2 (стислий формат): ";
        rect2.printInfo(true);

        Rectangle beforeInc = rect2++; // Постфіксне пропорційне збільшення
        std::cout << "Комплект №2 до постфіксного rect2++ : ";
        beforeInc.printInfo(true);
        std::cout << "Комплект №2 після постфіксного rect2++: ";
        rect2.printInfo(true);
        std::cout << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "[Виняток у Комплекті №2]: " << ex.what() << "\n\n";
    }

    // --- ТЕСТУВАННЯ ОБРОБКИ ВИНЯТКОВИХ СИТУАЦІЙ ---
    std::cout << "=== Тестування виняткових ситуацій ===\n";

    // Тест 1: Спроба читання полів неініціалізованого прямокутника
    try {
        Rectangle emptyRect;
        std::cout << "Спроба прочитати площу порожнього прямокутника...\n";
        double s = emptyRect.getArea();
        std::cout << "Площа: " << s << "\n";
    }
    catch (const UninitializedRectangleException& ex) {
        // Похідний виняток перехоплюється раніше за базовий
        std::cerr << "  [Перехоплено UninitializedRectangleException] " << ex.what() << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "  [Перехоплено базовий виняток] " << ex.what() << "\n";
    }

    // Тест 2: Передача некоректної (від'ємної) сторони
    try {
        std::cout << "Спроба створити прямокутник зі сторонами (-4.0, 5.0)...\n";
        Rectangle invalidRect(-4.0, 5.0);
    }
    catch (const InvalidDimensionException& ex) {
        std::cerr << "  [Перехоплено InvalidDimensionException] " << ex.what() << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "  [Перехоплено базовий виняток] " << ex.what() << "\n";
    }

    // Тест 3: Надмірне зменшення сторін оператором --
    try {
        Rectangle smallRect(0.8, 1.6);
        std::cout << "Спроба застосувати -- до прямокутника зі стороною a = 0.8...\n";
        --smallRect;
    }
    catch (const InvalidDimensionException& ex) {
        std::cerr << "  [Перехоплено InvalidDimensionException] " << ex.what() << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "  [Перехоплено базовий виняток] " << ex.what() << "\n";
    }

    // --- ДОДАТКОВЕ ІНТЕРАКТИВНЕ ВВЕДЕННЯ КОРИСТУВАЧА ---
    std::cout << "\n=== Перевірка з власними даними користувача ===\n";
    try {
        double userA, userB;
        std::cout << "Введіть сторони прямокутника a та b через пробіл: ";
        if (!(std::cin >> userA >> userB)) {
            throw InvalidDimensionException("введено нечислові символи замість довжин сторін.");
        }
        Rectangle userRect(userA, userB);
        userRect.printInfo("Ваш прямокутник");
    }
    catch (const RectangleException& ex) {
        std::cerr << "  [Помилка введення] " << ex.what() << "\n";
    }

    return 0;
}
