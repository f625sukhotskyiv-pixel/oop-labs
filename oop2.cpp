#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <Windows.h>

using namespace std;

class ConsolIO
{
public:
    static double GetDouble(istream& is)
    {
        double value;
        while (true)
        {
            is >> value;
            if (!is.fail() && is.peek() == '\n')
            {
                is.get();
                break;
            }
            else
            {
                cout << "\n\tНЕКОРЕКТНИЙ ВВІД! Очікується дійсне число. Повторіть: ";
                is.clear();
                is.ignore((numeric_limits<streamsize>::max)(), '\n');
            }
        }
        return value;
    }

    static int GetPositiveInt(istream& is)
    {
        int value;
        while (true)
        {
            is >> value;
            if (!is.fail() && is.peek() == '\n' && value > 0)
            {
                is.get();
                break;
            }
            else
            {
                cout << "\n\tНЕКОРЕКТНИЙ ВВІД! Очікується ціле число > 0. Повторіть: ";
                is.clear();
                is.ignore((numeric_limits<streamsize>::max)(), '\n');
            }
        }
        return value;
    }
};

class Vector
{
private:
    int size;
    double* data;

public:
    Vector() : size(0), data(nullptr) {}

    Vector(int size, double initVal = 0.0)
    {
        if (size <= 0)
        {
            this->size = 0;
            this->data = nullptr;
            return;
        }
        this->size = size;
        this->data = new double[size];
        for (int i = 0; i < size; i++)
        {
            this->data[i] = initVal;
        }
    }

    Vector(const Vector& other)
    {
        this->size = other.size;
        if (this->size > 0)
        {
            this->data = new double[this->size];
            for (int i = 0; i < this->size; i++)
            {
                this->data[i] = other.data[i];
            }
        }
        else
        {
            this->data = nullptr;
        }
    }

    ~Vector()
    {
        delete[] data;
    }

    Vector& operator=(const Vector& other)
    {
        if (this == &other)
            return *this;

        delete[] data;
        this->size = other.size;
        if (this->size > 0)
        {
            this->data = new double[this->size];
            for (int i = 0; i < this->size; i++)
            {
                this->data[i] = other.data[i];
            }
        }
        else
        {
            this->data = nullptr;
        }
        return *this;
    }

    int getSize() const { return size; }

    void setSize(int newSize)
    {
        if (newSize < 0) return;
        delete[] data;
        size = newSize;
        data = (size > 0) ? new double[size] {0.0} : nullptr;
    }

    double getElement(int index) const
    {
        if (index < 0 || index >= size)
            throw out_of_range("Індекс вектора виходить за межі!");
        return data[index];
    }

    void setElement(int index, double value)
    {
        if (index < 0 || index >= size)
            throw out_of_range("Індекс вектора виходить за межі!");
        data[index] = value;
    }

    double& operator[](int index)
    {
        if (index < 0 || index >= size)
            throw out_of_range("Індекс вектора виходить за межі!");
        return data[index];
    }

    const double& operator[](int index) const
    {
        if (index < 0 || index >= size)
            throw out_of_range("Індекс вектора виходить за межі!");
        return data[index];
    }

    void show() const
    {
        for (int i = 0; i < size; i++)
        {
            cout << setw(8) << fixed << setprecision(2) << data[i] << " ";
        }
        cout << endl;
    }
};

class Matrix
{
private:
    int rowCount;
    int colCount;
    Vector* rows;

public:
    Matrix() : rowCount(0), colCount(0), rows(nullptr) {}

    Matrix(int rCount, int cCount, double initVal = 0.0)
    {
        if (rCount <= 0 || cCount <= 0)
        {
            rowCount = 0;
            colCount = 0;
            rows = nullptr;
            return;
        }
        rowCount = rCount;
        colCount = cCount;
        rows = new Vector[rowCount];
        for (int i = 0; i < rowCount; i++)
        {
            rows[i] = Vector(colCount, initVal);
        }
    }

    Matrix(const Matrix& other)
    {
        rowCount = other.rowCount;
        colCount = other.colCount;
        if (rowCount > 0 && colCount > 0)
        {
            rows = new Vector[rowCount];
            for (int i = 0; i < rowCount; i++)
            {
                rows[i] = other.rows[i];
            }
        }
        else
        {
            rows = nullptr;
        }
    }

    ~Matrix()
    {
        delete[] rows;
    }

    Matrix& operator=(const Matrix& other)
    {
        if (this == &other)
            return *this;

        delete[] rows;
        rowCount = other.rowCount;
        colCount = other.colCount;
        if (rowCount > 0 && colCount > 0)
        {
            rows = new Vector[rowCount];
            for (int i = 0; i < rowCount; i++)
            {
                rows[i] = other.rows[i];
            }
        }
        else
        {
            rows = nullptr;
        }
        return *this;
    }

    int getRowCount() const { return rowCount; }
    int getColCount() const { return colCount; }

    double getElement(int r, int c) const
    {
        if (r < 0 || r >= rowCount || c < 0 || c >= colCount)
            throw out_of_range("Індекс матриці виходить за межі!");
        return rows[r][c];
    }

    void setElement(int r, int c, double value)
    {
        if (r < 0 || r >= rowCount || c < 0 || c >= colCount)
            throw out_of_range("Індекс матриці виходить за межі!");
        rows[r][c] = value;
    }

    Vector& operator[](int rowIndex)
    {
        if (rowIndex < 0 || rowIndex >= rowCount)
            throw out_of_range("Індекс рядка матриці виходить за межі!");
        return rows[rowIndex];
    }

    const Vector& operator[](int rowIndex) const
    {
        if (rowIndex < 0 || rowIndex >= rowCount)
            throw out_of_range("Індекс рядка матриці виходить за межі!");
        return rows[rowIndex];
    }

    Matrix add(const Matrix& other) const
    {
        if (rowCount != other.rowCount || colCount != other.colCount)
            throw invalid_argument("Для додавання матриці повинні мати однакову розмірність!");

        Matrix result(rowCount, colCount);
        for (int i = 0; i < rowCount; i++)
        {
            for (int j = 0; j < colCount; j++)
            {
                result[i][j] = rows[i][j] + other.rows[i][j];
            }
        }
        return result;
    }

    Matrix subtract(const Matrix& other) const
    {
        if (rowCount != other.rowCount || colCount != other.colCount)
            throw invalid_argument("Для віднімання матриці повинні мати однакову розмірність!");

        Matrix result(rowCount, colCount);
        for (int i = 0; i < rowCount; i++)
        {
            for (int j = 0; j < colCount; j++)
            {
                result[i][j] = rows[i][j] - other.rows[i][j];
            }
        }
        return result;
    }

    Vector multiplyByVector(const Vector& vec) const
    {
        if (colCount != vec.getSize())
            throw invalid_argument("Кількість стовпців матриці має дорівнювати розміру вектора!");

        Vector result(rowCount, 0.0);
        for (int i = 0; i < rowCount; i++)
        {
            double sum = 0.0;
            for (int j = 0; j < colCount; j++)
            {
                sum += rows[i][j] * vec[j];
            }
            result[i] = sum;
        }
        return result;
    }

    Matrix multiplyByMatrix(const Matrix& other) const
    {
        if (colCount != other.rowCount)
            throw invalid_argument("Кількість стовпців першої матриці має дорівнювати кількості рядків другої!");

        Matrix result(rowCount, other.colCount, 0.0);
        for (int i = 0; i < rowCount; i++)
        {
            for (int j = 0; j < other.colCount; j++)
            {
                double sum = 0.0;
                for (int k = 0; k < colCount; k++)
                {
                    sum += rows[i][k] * other.rows[k][j];
                }
                result[i][j] = sum;
            }
        }
        return result;
    }

    void show() const
    {
        if (rowCount == 0 || colCount == 0)
        {
            cout << "\t[Порожня матриця]\n";
            return;
        }
        for (int i = 0; i < rowCount; i++)
        {
            rows[i].show();
        }
    }
};

class MatrixIO
{
public:
    static Matrix InputMatrix(const char* name)
    {
        cout << "\n--- Введення матриці " << name << " ---\n";
        cout << "Введіть кількість рядків: ";
        int r = ConsolIO::GetPositiveInt(cin);
        cout << "Введіть кількість стовпців: ";
        int c = ConsolIO::GetPositiveInt(cin);

        Matrix mat(r, c);
        for (int i = 0; i < r; i++)
        {
            for (int j = 0; j < c; j++)
            {
                cout << "\t" << name << "[" << i + 1 << "][" << j + 1 << "] = ";
                double val = ConsolIO::GetDouble(cin);
                mat.setElement(i, j, val);
            }
        }
        return mat;
    }

    static void OutputMatrix(const Matrix& mat, const char* title)
    {
        cout << "\n" << title << " (" << mat.getRowCount() << "x" << mat.getColCount() << "):\n";
        mat.show();
    }

    static Vector InputVector(const char* name)
    {
        cout << "\n--- Введення вектора " << name << " ---\n";
        cout << "Введіть розмірність вектора: ";
        int n = ConsolIO::GetPositiveInt(cin);

        Vector vec(n);
        for (int i = 0; i < n; i++)
        {
            cout << "\t" << name << "[" << i + 1 << "] = ";
            double val = ConsolIO::GetDouble(cin);
            vec.setElement(i, val);
        }
        return vec;
    }

    static void OutputVector(const Vector& vec, const char* title)
    {
        cout << "\n" << title << " (розмір " << vec.getSize() << "):\n";
        vec.show();
    }
};

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int choice;
    while (true)
    {
        cout << "\n==========================================";
        cout << "\n  ОПЕРАЦІЇ З МАТРИЦЯМИ ТА ВЕКТОРАМИ (В-11)";
        cout << "\n==========================================";
        cout << "\n1. Додавання матриць (A + B)";
        cout << "\n2. Віднімання матриць (A - B)";
        cout << "\n3. Множення матриці на вектор (A * V)";
        cout << "\n4. Множення матриці на матрицю (A * B)";
        cout << "\n0. Вихід";
        cout << "\n------------------------------------------";
        cout << "\nОберіть дію: ";

        choice = static_cast<int>(ConsolIO::GetDouble(cin));

        if (choice == 0)
        {
            cout << "Роботу завершено.\n";
            break;
        }

        try
        {
            switch (choice)
            {
            case 1:
            {
                Matrix A = MatrixIO::InputMatrix("A");
                Matrix B = MatrixIO::InputMatrix("B");
                Matrix C = A.add(B);

                MatrixIO::OutputMatrix(A, "Матриця A");
                MatrixIO::OutputMatrix(B, "Матриця B");
                MatrixIO::OutputMatrix(C, "Результат (A + B)");
                break;
            }
            case 2:
            {
                Matrix A = MatrixIO::InputMatrix("A");
                Matrix B = MatrixIO::InputMatrix("B");
                Matrix C = A.subtract(B);

                MatrixIO::OutputMatrix(A, "Матриця A");
                MatrixIO::OutputMatrix(B, "Матриця B");
                MatrixIO::OutputMatrix(C, "Результат (A - B)");
                break;
            }
            case 3:
            {
                Matrix A = MatrixIO::InputMatrix("A");
                Vector V = MatrixIO::InputVector("V");
                Vector Res = A.multiplyByVector(V);

                MatrixIO::OutputMatrix(A, "Матриця A");
                MatrixIO::OutputVector(V, "Вектор V");
                MatrixIO::OutputVector(Res, "Результат (A * V)");
                break;
            }
            case 4:
            {
                Matrix A = MatrixIO::InputMatrix("A");
                Matrix B = MatrixIO::InputMatrix("B");
                Matrix C = A.multiplyByMatrix(B);

                MatrixIO::OutputMatrix(A, "Матриця A");
                MatrixIO::OutputMatrix(B, "Матриця B");
                MatrixIO::OutputMatrix(C, "Результат (A * B)");
                break;
            }
            default:
                cout << "\nНекоректний пункт меню! Спробуйте ще раз.\n";
                break;
            }
        }
        catch (const exception& ex)
        {
            cout << "\n[ПОМИЛКА ОБЧИСЛЕННЯ]: " << ex.what() << endl;
        }
    }

    return 0;
}
