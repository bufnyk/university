#include <iostream>
#include <iomanip>

void task1() {
    std::cout << "Podaj liczbę ";
    int num;

    if (!(std::cin >> num)) {
        std::cout << "Blad: podaj liczbe calkowita!\n";
        return;
    }

    if (num < 0) {
        std::cout << "Liczba nie może być ujemna";
        return;
    }

    int result = 1;
    for (int i = 2; i <= num; i++) {
        result *= i;
    }
    std::cout << result << "\n";
}   

int silnia(int n) {
    if (n < 0) {
        std::cout << "Liczba musi być większa od 0";
        return -1;
    }
    if (n < 2) {
        return 1;
    }

    return n * silnia(n - 1);
}

void tablica() {
    int table[10][10];
    int num = 2;
    int result = 0;

    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 10; col ++) {
            table[row][col] = num;
            if (col == row) {
                result += num;
            }

            num += 2;
        }
    }

    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 10; col++) {
            std::cout << std::setw(5) << table[row][col];
        }

        std::cout << "\n"; 
    }

    std::cout << "Suma przekatnej: " << result << "\n";

}

int main() {
    task1();
    std::cout << silnia(10) << "\n";
    tablica();
}