#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <limits>

void silnia1() {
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

int silnia2(int n) {
    if (n < 0) {
        std::cout << "Liczba musi być większa od 0 \n";
        return -1;
    }
    if (n < 2) {
        return 1;
    }

    return n * silnia2(n - 1);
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

void bankomat() {
    std::cout << "Podaj liczbę ";
    int num;

    if (!(std::cin >> num)) {
        std::cout << "Blad: podaj liczbe calkowita!\n";
        return;
    }

    if (num <= 0 || num % 10 != 0) {
        std::cout << "Liczba musi być podzielna przez 10 \n";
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

void automat() {
    int suma = 0; 

    while (true) {
        int wybor;
        int cena = 0;
        std::string nazwa;

        std::cout << "\n1 - kawa (1.50 zl)\n";
        std::cout << "2 - herbata (1.00 zl)\n";
        std::cout << "3 - czekolada (2.00 zl)\n";
        std::cout << "0 - zakoncz zamowienie\n";
        std::cout << "Wybierz napoj: ";

        if (!(std::cin >> wybor)) {
            std::cout << "Blad: podaj numer!\n";

            if (std::cin.eof()) {
                break;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (wybor == 0) {
            break;
        }

        switch (wybor) {
            case 1:
                nazwa = "Kawa";
                cena = 150;
                break;

            case 2:
                nazwa = "Herbata";
                cena = 100;
                break;

            case 3:
                nazwa = "Czekolada";
                cena = 200;
                break;

            default:
                std::cout << "Nieprawidlowy numer napoju!\n";
                continue;
        }

        std::string cukier;

        while (true) {
            std::cout << "Czy dodac cukier? (T/N): ";

            if (!(std::cin >> cukier)) {
                return;
            }

            if (cukier == "T" || cukier == "t") {
                cena += 50;
                break;
            } else if (cukier == "N" || cukier == "n") {
                break;
            } else {
                std::cout << "Nieprawidlowa odpowiedz! Wpisz T lub N.\n";
            }
        }

        suma += cena;

        std::cout << std::fixed << std::setprecision(2);
        std::cout << nazwa << ": " << cena / 100.0 << " zl\n";
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Razem do zaplaty: " << suma / 100.0 << " zl\n";
}

int main() {
    automat();
    bankomat();
    silnia1();
    std::cout << silnia2(10) << "\n";
    tablica();
}