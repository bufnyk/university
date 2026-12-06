#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

struct Produkt {
    std::string nazwa;
    int ilosc;
    double cena;
};

void wyswietlProdukty(const Produkt produkty[], int liczbaProduktow) {
    if (liczbaProduktow == 0) {
        std::cout << "Magazyn jest pusty.\n";
        return;
    }

    for (int i = 0; i < liczbaProduktow; ++i) {
        const Produkt& produkt = produkty[i];
        std::cout << i + 1 << ". " << produkt.nazwa
                  << " | ilość: " << produkt.ilosc
                  << " | cena: " << produkt.cena << " zł"
                  << " | wartość: " << produkt.ilosc * produkt.cena << " zł\n";
    }
}

int main() {
    const int maksProduktow = 100;
    Produkt produkty[maksProduktow];
    int liczbaProduktow = 0;

    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        std::cout << "\n1. Wyświetl produkty\n"
                  << "2. Dodaj produkt\n"
                  << "3. Zaktualizuj produkt\n"
                  << "4. Usuń produkt\n"
                  << "5. Pokaż raport magazynu\n"
                  << "6. Zakończ\n"
                  << "Wybierz opcję: ";

        int opcja;
        if (!(std::cin >> opcja)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Podaj numer od 1 do 6.\n";
            continue;
        }

        if (opcja == 1) {
            wyswietlProdukty(produkty, liczbaProduktow);
        } else if (opcja == 2) {
            if (liczbaProduktow == maksProduktow) {
                std::cout << "Magazyn jest pełny.\n";
                continue;
            }

            Produkt produkt;
            std::cout << "Nazwa: ";
            std::getline(std::cin >> std::ws, produkt.nazwa);
            std::cout << "Ilość: ";
            std::cin >> produkt.ilosc;
            std::cout << "Cena jednostkowa (użyj kropki, np. 4.50): ";
            std::cin >> produkt.cena;

            if (std::cin && produkt.ilosc >= 0 && produkt.cena >= 0) {
                produkty[liczbaProduktow] = produkt;
                ++liczbaProduktow;
                std::cout << "Dodano produkt.\n";
            } else {
                std::cout << "Podaj poprawną ilość i cenę.\n";
            }
        } else if (opcja == 3 || opcja == 4) {
            wyswietlProdukty(produkty, liczbaProduktow);
            if (liczbaProduktow == 0) {
                continue;
            }

            int numer;
            std::cout << "Podaj numer produktu: ";
            if (!(std::cin >> numer) || numer < 1 || numer > liczbaProduktow) {
                std::cout << "Nieprawidłowy numer produktu.\n";
            } else if (opcja == 4) {
                for (int i = numer - 1; i < liczbaProduktow - 1; ++i) {
                    produkty[i] = produkty[i + 1];
                }
                --liczbaProduktow;
                std::cout << "Usunięto produkt.\n";
            } else {
                Produkt& produkt = produkty[numer - 1];
                int pole;
                std::cout << "Co zmienić? 1. Ilość  2. Cena\n";
                if (std::cin >> pole && pole == 1) {
                    int nowaIlosc;
                    std::cout << "Nowa ilość: ";
                    if (std::cin >> nowaIlosc && nowaIlosc >= 0) {
                        produkt.ilosc = nowaIlosc;
                        std::cout << "Zmieniono ilość.\n";
                    } else {
                        std::cout << "Nieprawidłowa ilość.\n";
                    }
                } else if (std::cin && pole == 2) {
                    double nowaCena;
                    std::cout << "Nowa cena (użyj kropki): ";
                    if (std::cin >> nowaCena && nowaCena >= 0) {
                        produkt.cena = nowaCena;
                        std::cout << "Zmieniono cenę.\n";
                    } else {
                        std::cout << "Nieprawidłowa cena.\n";
                    }
                } else {
                    std::cout << "Podaj 1 albo 2.\n";
                }
            }
        } else if (opcja == 5) {
            double lacznaWartosc = 0;
            double najwiekszaWartosc = 0;
            int indeksNajdrozszego = 0;

            for (int i = 0; i < liczbaProduktow; ++i) {
                double wartosc = produkty[i].ilosc * produkty[i].cena;
                lacznaWartosc += wartosc;
                if (wartosc > najwiekszaWartosc) {
                    najwiekszaWartosc = wartosc;
                    indeksNajdrozszego = i;
                }
            }

            std::cout << "Liczba różnych produktów: " << liczbaProduktow << '\n';
            std::cout << "Łączna wartość magazynu: " << lacznaWartosc << " zł\n";
            if (liczbaProduktow > 0) {
                std::cout << "Produkt o największej wartości: "
                          << produkty[indeksNajdrozszego].nazwa
                          << " (" << najwiekszaWartosc << " zł)\n";
            } else {
                std::cout << "Magazyn jest pusty.\n";
            }
        } else if (opcja == 6) {
            break;
        } else {
            std::cout << "Podaj numer od 1 do 6.\n";
        }

        if (std::cin.eof()) {
            break;
        }
        if (std::cin.fail()) {
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Zamykanie programu.\n";
    return 0;
}
