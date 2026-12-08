#include <iostream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const double PI = 3.14159265358979323846;

class Circle {
protected:
    double radius;

public:
    Circle(double r = 0.0) : radius(r > 0 ? r : 0.0) {}
    virtual ~Circle() {}

    void setRadius(double r) {
        radius = (r > 0) ? r : 0.0;
    }

    double getRadius() const {
        return radius;
    }

    virtual double getLength() const {
        return 2.0 * PI * radius;
    }

    virtual double getArea() const {
        return 0.0;
    }

    virtual double getVolume() const {
        return 0.0;
    }

    virtual void show() const {
        cout << fixed << setprecision(2);
        cout << "Фігура: Коло" << endl;
        cout << "Радіус (r): " << radius << endl;
        cout << "Довжина кола (L): " << getLength() << endl;
    }
};

class Disk : public Circle {
public:
    Disk(double r = 0.0) : Circle(r) {}
    virtual ~Disk() {}

    double getArea() const override {
        return PI * radius * radius;
    }

    void show() const override {
        cout << fixed << setprecision(2);
        cout << "Фігура: Круг" << endl;
        cout << "Радіус (r): " << radius << endl;
        cout << "Довжина кола (L): " << getLength() << endl;
        cout << "Площа круга (S): " << getArea() << endl;
    }
};

class Cylinder : public Disk {
private:
    double height;

public:
    Cylinder(double r = 0.0, double h = 0.0) : Disk(r), height(h > 0 ? h : 0.0) {}
    virtual ~Cylinder() {}

    void setHeight(double h) {
        height = (h > 0) ? h : 0.0;
    }

    double getHeight() const {
        return height;
    }

    double getVolume() const override {
        return getArea() * height;
    }

    void show() const override {
        cout << fixed << setprecision(2);
        cout << "Фігура: Циліндр" << endl;
        cout << "Радіус основи (r): " << radius << endl;
        cout << "Висота (h): " << height << endl;
        cout << "Довжина кола основи (L): " << getLength() << endl;
        cout << "Площа основи (S): " << getArea() << endl;
        cout << "Об'єм циліндра (V): " << getVolume() << endl;
    }
};

void demonstratePolymorphism(Circle* ptr) {
    ptr->show();
    cout << "Виклик через вказівник базового класу -> "
         << "L = " << ptr->getLength()
         << ", S = " << ptr->getArea()
         << ", V = " << ptr->getVolume() << endl;
    cout << "--------------------------------------------------" << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    cout << fixed << setprecision(2);

    for (int testSet = 1; testSet <= 2; ++testSet) {
        double rCircle, rDisk, rCylinder, hCylinder;

        cout << "\n=== НАБІР ВХІДНИХ ДАНИХ №" << testSet << " ===" << endl;

        do {
            cout << "Введіть радіус кола (r > 0): ";
            cin >> rCircle;
        } while (rCircle <= 0);

        do {
            cout << "Введіть радіус круга (r > 0): ";
            cin >> rDisk;
        } while (rDisk <= 0);

        do {
            cout << "Введіть радіус основи циліндра (r > 0): ";
            cin >> rCylinder;
        } while (rCylinder <= 0);

        do {
            cout << "Введіть висоту циліндра (h > 0): ";
            cin >> hCylinder;
        } while (hCylinder <= 0);

        Circle* shapes[3];
        shapes[0] = new Circle(rCircle);
        shapes[1] = new Disk(rDisk);
        shapes[2] = new Cylinder(rCylinder, hCylinder);

        cout << "\n--- Демонстрація пізнього зв'язування ---" << endl;
        for (int i = 0; i < 3; ++i) {
            demonstratePolymorphism(shapes[i]);
        }

        for (int i = 0; i < 3; ++i) {
            delete shapes[i];
        }
    }

    return 0;
}
