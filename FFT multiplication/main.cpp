#include "multiply.h"


int main() {
    setlocale(LC_ALL, "rus");
    string filenameIn, filenameOut, num1, num2;

    cout << "Введите название файла для чтения: ";
    cin >> filenameIn;
    cout << "Введите название файла для записи: ";
    cin >> filenameOut;

    ifstream input(filenameIn);
    if (!input.is_open()) {
        cerr << "\nНе удалось открыть файл: " << filenameIn << endl;
        return 1;
    }
    input >> num1 >> num2;
    input.close();

    ofstream output(filenameOut);

    Multiply res1(num1, num2), res2(num1, num2);
    auto start = chrono::high_resolution_clock::now();
    res1.columnMultiply();
    auto end = chrono::high_resolution_clock::now();
    auto time = chrono::duration_cast<chrono::nanoseconds>(end - start).count() * pow(10, -8);
    output << "Результат работы алгоритма умножения в столбик:" << endl;
    res1.saveResult(output, time);

    start = chrono::high_resolution_clock::now();
    res2.fftMultiply();
    end = chrono::high_resolution_clock::now();
    time = chrono::duration_cast<chrono::nanoseconds>(end - start).count() * pow(10, -8);
    output << "Результат работы алгоритма умножения с помощью fft:" << endl;
    res2.saveResult(output, time);

    output.close();
    cout << "\nРезультат работы программы сохранен в файл: " << filenameOut << endl;

    return 0;
}