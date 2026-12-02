#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

template <typename T>
void replaceElement(T* arr, int size, int idx, T newValue)
{
    if (idx < 0 || idx >= size) {
        cout << "Помилка: індекс поза межами масиву" << endl;
        return;
    }
    arr[idx] = newValue;
}

template <typename T>
void swapElements(T* arr, int size, int i, int j)
{
    if (i < 0 || i >= size || j < 0 || j >= size) {
        cout << "Помилка: індекс поза межами масиву" << endl;
        return;
    }
    T tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

template <typename T>
void printArray(const T* arr, int size)
{
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << endl;
}

void task1()
{
    cout << "===== ЗАВДАННЯ 1 =====" << endl;

    int a[5] = {1, 2, 3, 4, 5};
    cout << "Комплект 1 (int):" << endl;
    printArray(a, 5);
    swapElements(a, 5, 0, 4);
    cout << "Після обміну a[0] <-> a[4]: ";
    printArray(a, 5);
    replaceElement(a, 5, 2, 99);
    cout << "Після заміни a[2] на 99: ";
    printArray(a, 5);

    double b[4] = {1.5, 2.5, 3.5, 4.5};
    cout << "\nКомплект 2 (double):" << endl;
    printArray(b, 4);
    swapElements(b, 4, 1, 3);
    cout << "Після обміну b[1] <-> b[3]: ";
    printArray(b, 4);
    replaceElement(b, 4, 0, 10.25);
    cout << "Після заміни b[0] на 10.25: ";
    printArray(b, 4);

    char c[3] = {'A', 'B', 'C'};
    cout << "\nКомплект 3 (char):" << endl;
    printArray(c, 3);
    swapElements(c, 3, 0, 2);
    cout << "Після обміну c[0] <-> c[2]: ";
    printArray(c, 3);
}

template <class T>
class FileHandler
{
private:
    fstream file;
    string fileName;

public:
    FileHandler() {}
    ~FileHandler() { close(); }

    bool open(const string& name)
    {
        return open(name, ios::out | ios::trunc);
    }

    bool open(const string& name, ios::openmode mode)
    {
        close();
        fileName = name;
        file.open(name, mode);
        if (!file.is_open()) {
            cout << "Помилка відкриття файлу: " << name << endl;
            return false;
        }
        return true;
    }

    void close()
    {
        if (file.is_open()) file.close();
    }

    bool write(const T& value)
    {
        if (!file.is_open()) return false;
        file << value << '\n';
        return file.good();
    }

    bool write(const T* arr, int size)
    {
        for (int i = 0; i < size; i++)
            if (!write(arr[i])) return false;
        return true;
    }

    bool write(const vector<T>& v)
    {
        for (const T& x : v)
            if (!write(x)) return false;
        return true;
    }

    bool read(T& value)
    {
        if (!file.is_open()) return false;
        return static_cast<bool>(file >> value);
    }

    vector<T> read()
    {
        vector<T> result;
        T value;
        while (read(value)) result.push_back(value);
        return result;
    }
};

template <class T>
void testFile(const string& fname, const vector<T>& data)
{
    FileHandler<T> fh;

    if (!fh.open(fname)) return;
    fh.write(data);
    fh.close();

    if (!fh.open(fname, ios::in)) return;
    vector<T> res = fh.read();
    fh.close();

    cout << "Файл " << fname << ": ";
    for (const T& x : res) cout << x << " ";
    cout << endl;
}

void task2()
{
    cout << "\n===== ЗАВДАННЯ 2 =====" << endl;

    testFile<int>("ints.txt", {10, 20, 30, 40, 50});
    testFile<double>("doubles.txt", {1.5, 2.25, 3.75});
    testFile<string>("words.txt", {"alpha", "beta", "gamma"});

    int arr[3] = {7, 8, 9};
    FileHandler<int> fh;
    fh.open("ints2.txt");
    fh.write(arr, 3);
    fh.write(100);
    fh.close();

    fh.open("ints2.txt", ios::in);
    int x;
    cout << "ints2.txt (по одному): ";
    while (fh.read(x)) cout << x << " ";
    cout << endl;
    fh.close();
}

int main()
{
    task1();
    task2();
    return 0;
}
