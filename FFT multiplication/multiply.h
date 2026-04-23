#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <complex>
using namespace std;


class Multiply {
private:
    vector<int> number1, number2;
    vector<int> result;
    bool sign = false;
    bool point1 = false;
    bool point2 = false;
    int cntTen = 0;

    template<typename T>
    T reverseArray(T& arr) {
        T reverseArr(arr.size());

        int idx = 0;
        for (int i = arr.size() - 1; i >= 0; i--) {
            reverseArr[i] = arr[idx];
            idx++;
        }

        return reverseArr;
    }

    void relocation(vector<complex<double>>& x, size_t n);
    void fft(vector<complex<double>>& x, bool invert);

public:
    Multiply(string num1, string num2) {
        if (num1.size() == 0) number1.push_back(0);
        if (num2.size() == 0) number2.push_back(0);

        for (int i = 0; i < num1.size(); i++) {
            if (point1 == true && num1[i] >= '0' && num1[i] <= '9') cntTen++;
            if (num1[i] == '.') point1 = true;
            if (num1[i] >= '0' && num1[i] <= '9') number1.push_back(num1[i] - 48);
            else if (num1[0] == '-') sign = true;
        }

        for (int i = 0; i < num2.size(); i++) {
            if (point2 == true && num2[i] >= '0' && num2[i] <= '9') cntTen++;
            if (num2[i] == '.') point2 = true;
            if (num2[i] >= '0' && num2[i] <= '9') number2.push_back(num2[i] - 48);
            else if (num2[0] == '-' && sign == true) sign = false;
            else if (num2[0] == '-') sign = true;
        }
    }

    void columnMultiply();
    void fftMultiply();
    void saveResult(ofstream& file, double time);
};