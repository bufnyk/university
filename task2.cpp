#include <iostream>
#include <iomanip>
#include <unordered_map>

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

void bankomat(int num) {
    if (num <= 0 || num % 10 != 0) {
        return;
    } 

    std::unordered_map<int, int> used_bills;

    int bills_count = 0;
    int bills[6] = {500, 200, 100, 50, 20, 10};


    for (int bill : bills) {
        while (num >= bill) {
            num -= bill;
            used_bills[bill] += 1;
            bills_count += 1;
        }
    }

    std::cout << "count: " << bills_count << "\n";
    for (int bill : bills) {
        if (used_bills[bill] > 0) {
            std::cout << bill << " zl: " << used_bills[bill] << " szt.\n";
        }
    }

}

int main() {
    bankomat(720);
    task1();
    std::cout << silnia(10) << "\n";
    tablica();
}