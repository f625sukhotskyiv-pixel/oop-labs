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


class RectangleException : public std::exception {
protected:
    std::string message;
public:
    explicit RectangleException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidDimensionException : public RectangleException {
public:
    explicit InvalidDimensionException(const std::string& msg)
        : RectangleException("Помилка встановлення параметрів: " + msg) {}
};

class UninitializedRectangleException : public RectangleException {
public:
    explicit UninitializedRectangleException(const std::string& msg)
        : RectangleException("Помилка читання полів: " + msg) {}
};

class Rectangle {
private:
    double a; 
    double b;      
    double diagonal;    
    double perimeter;
    double area;        
    bool initialized;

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

    void ensureInitialized() const {
        if (!initialized) {
            throw UninitializedRectangleException(
                "об'єкт прямокутника не ініціалізовано (сторони a та b не задані)."
            );
        }
    }

    void recalculate() {
        diagonal = std::hypot(a, b);   
        perimeter = 2.0 * (a + b);
        area = a * b;
    }

public:
    Rectangle()
        : a(0.0), b(0.0), diagonal(0.0), perimeter(0.0), area(0.0), initialized(false) {}

    Rectangle(double sideA, double sideB)
        : a(0.0), b(0.0), diagonal(0.0), perimeter(0.0), area(0.0), initialized(false) {
        setSides(sideA, sideB);
    }

    Rectangle(const Rectangle& other)
        : a(other.a), b(other.b), diagonal(other.diagonal),
          perimeter(other.perimeter), area(other.area), initialized(other.initialized) {}

    ~Rectangle() = default;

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

    Rectangle operator++(int) {
        Rectangle temp = *this;
        ++(*this);
        return temp;
    }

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

    Rectangle operator--(int) {
        Rectangle temp = *this;
        --(*this);
        return temp;
    }

    double calculateArea() const {
        ensureInitialized();
        return a * b;
    }

    double calculateArea(double scaleFactor) const {
        ensureInitialized();
        validateValue(scaleFactor, "коефіцієнт масштабування");
        return (a * scaleFactor) * (b * scaleFactor);
    }

    double calculateArea(double customA, double customB) const {
        validateValue(customA, "customA");
        validateValue(customB, "customB");
        return customA * customB;
    }

    void printInfo() const {
        ensureInitialized();
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  Сторона a   : " << a << "\n"
                  << "  Сторона b   : " << b << "\n"
                  << "  Діагональ d : " << diagonal << "\n"
                  << "  Периметр P  : " << perimeter << "\n"
                  << "  Площа S     : " << area << "\n";
    }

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

    void printInfo(const std::string& label) const {
        ensureInitialized();
        std::cout << "=== " << label << " ===\n";
        printInfo();
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::cout << "ЛАБОРАТОРНА РОБОТА №3. ВАРІАНТ 11 (КЛАС ПРЯМОКУТНИК)\n";
    std::cout << "-----------------------------------------------------\n\n";

    try {
        Rectangle rect1(3.0, 4.0);
        rect1.printInfo("Комплект №1: Початковий прямокутник (a = 3, b = 4)");

        ++rect1;
        rect1.printInfo("Комплект №1: Після префіксного ++rect1");

        --rect1;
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

    try {
        Rectangle rect2;
        rect2.setSides(5.5, 8.2);
        std::cout << "Комплект №2 (стислий формат): ";
        rect2.printInfo(true);

        Rectangle beforeInc = rect2++;
        std::cout << "Комплект №2 до постфіксного rect2++ : ";
        beforeInc.printInfo(true);
        std::cout << "Комплект №2 після постфіксного rect2++: ";
        rect2.printInfo(true);
        std::cout << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "[Виняток у Комплекті №2]: " << ex.what() << "\n\n";
    }

    std::cout << "=== Тестування виняткових ситуацій ===\n";

    try {
        Rectangle emptyRect;
        std::cout << "Спроба прочитати площу порожнього прямокутника...\n";
        double s = emptyRect.getArea();
        std::cout << "Площа: " << s << "\n";
    }
    catch (const UninitializedRectangleException& ex) {
        std::cerr << "  [Перехоплено UninitializedRectangleException] " << ex.what() << "\n";
    }
    catch (const RectangleException& ex) {
        std::cerr << "  [Перехоплено базовий виняток] " << ex.what() << "\n";
    }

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
