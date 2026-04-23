#include "multiply.h"


void Multiply::relocation(vector<complex<double>>& x, size_t n) {
    int log = log2(n);
    for (int i = 0; i < n; i++) {
        vector<int> bit(log, 0);
        int num = i, id = 0;
        for (int j = 0; num != 0; j++) {
            bit[j] = num % 2;
            num /= 2;
        }
        for (int j = 0; j < bit.size(); j++) id += (bit[j]) * pow(2, log - j - 1);
        if (i < id) swap(x[i], x[id]);
    }
}

void Multiply::fft(vector<complex<double>>& x, bool invert) {
    double pi = 3.14159265358979323846;
    size_t n = x.size();
    relocation(x, n);

    for (int len = 2; len <= n; len *= 2) {
        double ang = 2 * pi / len;
        if (invert) ang = -ang;
        complex<double> wlen(cos(ang), sin(ang));

        for (int i = 0; i < n; i += len) {
            complex<double> w(1);
            for (int j = 0; j < len / 2; j++) {
                complex<double> a0 = x[i + j];
                complex<double> a1 = x[i + j + len / 2];
                x[i + j] = a0 + w * a1;
                x[i + j + len / 2] = a0 - w * a1;
                w *= wlen;
            }
        }
    }

    if (invert) for (int i = 0; i < x.size(); i++) x[i] /= n;
}

void Multiply::columnMultiply() {
    vector<int> res(number1.size() + number2.size(), 0);

    for (int j = number2.size() - 1; j >= 0; j--) {
        for (int i = number1.size() - 1; i >= 0; i--) {
            res[i + j + 1] += number1[i] * number2[j];
            if (res[i + j + 1] > 9) {
                res[i + j] += res[i + j + 1] / 10;
                res[i + j + 1] %= 10;
            }
        }
    }

    res = reverseArray(res);
    while (res.size() > 1 && res.back() == 0) res.pop_back();
    res = reverseArray(res);

    result = res;
    if (sign == true) result[0] *= -1;
}

void Multiply::fftMultiply() {
    size_t size = number1.size() + number2.size() - 1;
    int n = 1;
    while (n < size) n *= 2;

    vector<complex<double>> A(number1.size()), B(number2.size()), C(n);

    for (size_t i = 0; i < number1.size(); ++i) A[i] = complex<double>(number1[i], 0);
    for (size_t i = 0; i < number2.size(); ++i) B[i] = complex<double>(number2[i], 0);

    A = reverseArray(A);
    A.resize(n);

    B = reverseArray(B);
    B.resize(n);

    fft(A, false);
    fft(B, false);

    for (int i = 0; i < n; i++)
        C[i] = A[i] * B[i];
    fft(C, true);

    vector<int> res(n);
    for (int i = 0; i < n; i++) res[i] = round(C[i].real());

    for (int i = 0; i < res.size(); i++) {
        if (res[i] > 9) {
            res[i + 1] += res[i] / 10;
            res[i] %= 10;
        }
    }

    while (res.size() > 1 && res.back() == 0) res.pop_back();
    res = reverseArray(res);

    result = res;
    if (sign == true) result[0] *= -1;
}

void Multiply::saveResult(ofstream& file, double time) {
    if ((point1 == true || point2 == true) && cntTen != 0) {
        int i = result.size() - 1;
        while (result[i] == 0) {
            cntTen -= 2;
            result.pop_back();
            i--;
        }
    }

    file << "Время работы алгоритма умножения: " << time << endl;
    for (int i = 0; i < result.size(); i++) {
        if ((point1 == true || point2 == true) && i == result.size() - cntTen + 1) file << ".";
        file << result[i];
    }
    file << "\n\n";
}