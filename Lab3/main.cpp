#include <iostream>
#include <format>

using namespace std;

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int phi(int n) {
    int result = n;
    int p = 2;
    while (p * p <= n) {
        if (n % p == 0) {
            while (n % p == 0) {
                n /= p;
            }
            result -= result / p;
        }
        p++;
    }
    if (n > 1) {
        result -= result / n;
    }
    return result;
}

int euler_theorem(int a, int b, int m) {
    int phi_m = phi(m) - 1;
    int a_inv = 1;
    for (int i = 0; i < phi_m; i++) {
        a_inv = (a_inv * a) % m;
    }
    int result = (a_inv * b) % m;
    return result;
}

int main() {
    setlocale(LC_ALL, "RUS");

    int a = 20, b = 35, m = 45;

    cout << format("{} * x = {} (mod {})", a, b, m) << endl;

    int rez_nod = gcd(a, m);
    cout << format("НОД(a, m) = НОД({}, {}) = {}", a, m, rez_nod) << endl;
    if (rez_nod == 1) {
        if (b % rez_nod == 0) {
            cout << "Сравнение разрешимо и имеет 1 решение" << endl;
            int x_0 = euler_theorem(a, b, m);
            cout << "Результат сравнения: " << x_0 << endl;
        }
   
    }
    if (rez_nod > 1) {
        if (b % rez_nod == 0) {
            cout << format("Сравнение разрешимо и имеет {} решений", rez_nod) << endl;
            int mstar = m;
            a = a / rez_nod;
            b = b / rez_nod;
            m = m / rez_nod;
            int new_rez_nod = gcd(a, m);
            if (b % new_rez_nod == 0) {
                int x_0 = euler_theorem(a, b, m);
                int m_1 = mstar / rez_nod;
                for (int i = 0; i < rez_nod; i++) {
                    int x_i = x_0 + i * m_1;
                    cout << format("x{} = {}", i, x_i) << endl;
                }
            }
        }
        else {
            cout << format("Сравнение не имеет решения, так как {} не делится на НОД(a, m)", b)  << endl;
        }
    }

    return 0;
}
