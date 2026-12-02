#include <iostream>
#include <string>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif

class Worker {
protected:
    std::string fullName;
    std::string position;

public:
    Worker(const std::string& fullName = "", const std::string& position = "")
        : fullName(fullName), position(position) {}
    virtual ~Worker() = default;

    virtual double calculateSalary() const {
        return 0.0;
    }

    virtual void printInfo() const {
        std::cout << "Працівник: " << fullName << " | Посада: " << position << std::endl;
    }
};

class HourlyWorker : public Worker {
private:
    double hourlyRate;
    int hoursWorked;

public:
    HourlyWorker(const std::string& fullName, const std::string& position, double hourlyRate, int hoursWorked)
        : Worker(fullName, position), hourlyRate(hourlyRate), hoursWorked(hoursWorked) {}

    double calculateSalary() const override {
        return hourlyRate * hoursWorked;
    }

    void printInfo() const override {
        std::cout << "[Погодинна оплата] " << fullName
                  << " | Посада: " << position
                  << " | Ставка: " << hourlyRate << " грн/год"
                  << " | Годин: " << hoursWorked
                  << " | Зарплата: " << calculateSalary() << " грн" << std::endl;
    }
};

class SalariedWorker : public Worker {
private:
    double baseSalary;
    double bonus;

public:
    SalariedWorker(const std::string& fullName, const std::string& position, double baseSalary, double bonus)
        : Worker(fullName, position), baseSalary(baseSalary), bonus(bonus) {}

    double calculateSalary() const override {
        return baseSalary + bonus;
    }

    void printInfo() const override {
        std::cout << "[Оклад] " << fullName
                  << " | Посада: " << position
                  << " | Оклад: " << baseSalary << " грн"
                  << " | Премія: " << bonus << " грн"
                  << " | Зарплата: " << calculateSalary() << " грн" << std::endl;
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::string name1, pos1;
    double rate;
    int hours;

    std::cout << "=== Введення даних для службовця з погодинною оплатою ===" << std::endl;
    std::cout << "ПІБ: ";
    std::getline(std::cin, name1);
    std::cout << "Посада: ";
    std::getline(std::cin, pos1);
    std::cout << "Погодинна ставка (грн): ";
    std::cin >> rate;
    std::cout << "Кількість відпрацьованих годин: ";
    std::cin >> hours;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string name2, pos2;
    double salary, bonus;

    std::cout << "\n=== Введення даних для службовця з окладом ===" << std::endl;
    std::cout << "ПІБ: ";
    std::getline(std::cin, name2);
    std::cout << "Посада: ";
    std::getline(std::cin, pos2);
    std::cout << "Місячний оклад (грн): ";
    std::cin >> salary;
    std::cout << "Премія (грн): ";
    std::cin >> bonus;

    if (rate < 0 || hours < 0 || salary < 0 || bonus < 0) {
        std::cout << "\nПомилка: числові значення не можуть бути від'ємними." << std::endl;
        return 1;
    }

    HourlyWorker hourlyObj(name1, pos1, rate, hours);
    SalariedWorker salariedObj(name2, pos2, salary, bonus);

    std::cout << "\n=== 1. Раннє зв'язування (виклик через об'єкти) ===" << std::endl;
    std::cout << "Зарплата (погодинно): " << hourlyObj.calculateSalary() << " грн" << std::endl;
    std::cout << "Зарплата (оклад): " << salariedObj.calculateSalary() << " грн" << std::endl;

    std::cout << "\n=== 2. Пізнє зв'язування (вказівники базового класу Worker*) ===" << std::endl;
    Worker* staff[2];
    staff[0] = new HourlyWorker(name1, pos1, rate, hours);
    staff[1] = new SalariedWorker(name2, pos2, salary, bonus);

    double totalPayroll = 0.0;
    for (int i = 0; i < 2; ++i) {
        staff[i]->printInfo();
        totalPayroll += staff[i]->calculateSalary();
    }

    std::cout << "\nЗагальний фонд оплати праці: " << totalPayroll << " грн" << std::endl;

    std::cout << "\n=== 3. Пізнє зв'язування (посилання базового класу Worker&) ===" << std::endl;
    Worker& refWorker = hourlyObj;
    std::cout << "Виклик через посилання Worker&: " << refWorker.calculateSalary() << " грн" << std::endl;

    for (int i = 0; i < 2; ++i) {
        delete staff[i];
    }

    return 0;
}
