#include <iostream>
#include <cmath>
#include <stdexcept>

template <typename T>
int findElement(const T* arr, int size, const T& key) {
    for (int i = 0; i < size; ++i) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

template <typename T, int N>
class vector {
    static_assert(N > 0, "Size must be greater than zero");

private:
    T* data;

public:
    vector() {
        data = new T[N];
        for (int i = 0; i < N; ++i) {
            data[i] = T();
        }
    }

    vector(const vector<T, N>& other) {
        data = new T[N];
        for (int i = 0; i < N; ++i) {
            data[i] = other.data[i];
        }
    }

    ~vector() {
        delete[] data;
    }

    vector<T, N>& operator=(const vector<T, N>& other) {
        if (this != &other) {
            for (int i = 0; i < N; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    vector<T, N> operator+(const vector<T, N>& other) const {
        vector<T, N> result;
        for (int i = 0; i < N; ++i) {
            result.data[i] = data[i] + other.data[i];
        }
        return result;
    }

    T& operator[](int index) {
        if (index < 0 || index >= N) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= N) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    T findMin() const {
        T minVal = data[0];
        for (int i = 1; i < N; ++i) {
            if (data[i] < minVal) {
                minVal = data[i];
            }
        }
        return minVal;
    }

    T findMax() const {
        T maxVal = data[0];
        for (int i = 1; i < N; ++i) {
            if (data[i] > maxVal) {
                maxVal = data[i];
            }
        }
        return maxVal;
    }

    void sort() {
        for (int i = 0; i < N - 1; ++i) {
            for (int j = 0; j < N - i - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    T temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }

    double euclideanNorm() const {
        double sum = 0.0;
        for (int i = 0; i < N; ++i) {
            sum += static_cast<double>(data[i]) * static_cast<double>(data[i]);
        }
        return std::sqrt(sum);
    }

    friend std::ostream& operator<<(std::ostream& os, const vector<T, N>& v) {
        os << "[";
        for (int i = 0; i < N; ++i) {
            os << v.data[i];
            if (i < N - 1) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, vector<T, N>& v) {
        for (int i = 0; i < N; ++i) {
            is >> v.data[i];
        }
        return is;
    }
};

int main() {
    std::cout << "=== ZAVDANNYA 1 (Poshuk v nevporyadkovanomu masyvi) ===\n";
    int intArr[] = {14, -3, 27, 8, 0, 19};
    int intKey = 8;
    int idx1 = findElement(intArr, 6, intKey);
    std::cout << "Poshuk " << intKey << " v int masyvi: indeks = " << idx1 << "\n";

    double dblArr[] = {3.5, -1.2, 7.8, 4.1};
    double dblKey = 9.0;
    int idx2 = findElement(dblArr, 4, dblKey);
    std::cout << "Poshuk " << dblKey << " v double masyvi: indeks = " << idx2 << "\n\n";

    std::cout << "=== ZAVDANNYA 2: Nabor 1 (vector<int, 4>) ===\n";
    vector<int, 4> v1, v2, v3;
    std::cout << "Vvedit 4 tsili chysla dlya v1: ";
    std::cin >> v1;
    std::cout << "Vvedit 4 tsili chysla dlya v2: ";
    std::cin >> v2;

    v3 = v1 + v2;
    std::cout << "v1 = " << v1 << "\n";
    std::cout << "v2 = " << v2 << "\n";
    std::cout << "v3 (v1 + v2) = " << v3 << "\n";
    std::cout << "Min v3 = " << v3.findMin() << ", Max v3 = " << v3.findMax() << "\n";
    std::cout << "Evklidova norma v3 = " << v3.euclideanNorm() << "\n";

    v3.sort();
    std::cout << "Vidsortovanyy v3 = " << v3 << "\n";

    try {
        std::cout << "v3[1] = " << v3[1] << "\n";
        std::cout << "Sproba dostupu do v3[10]: ";
        std::cout << v3[10] << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "Poymano vyklyuchennya: " << e.what() << "\n\n";
    }

    std::cout << "=== ZAVDANNYA 2: Nabor 2 (vector<double, 3>) ===\n";
    vector<double, 3> d1, d2, d3;
    std::cout << "Vvedit 3 diysni chysla dlya d1: ";
    std::cin >> d1;
    std::cout << "Vvedit 3 diysni chysla dlya d2: ";
    std::cin >> d2;

    d3 = d1 + d2;
    std::cout << "d1 = " << d1 << "\n";
    std::cout << "d2 = " << d2 << "\n";
    std::cout << "d3 (d1 + d2) = " << d3 << "\n";
    std::cout << "Min d3 = " << d3.findMin() << ", Max d3 = " << d3.findMax() << "\n";
    std::cout << "Evklidova norma d3 = " << d3.euclideanNorm() << "\n";

    d3.sort();
    std::cout << "Vidsortovanyy d3 = " << d3 << "\n";

    return 0;
}
