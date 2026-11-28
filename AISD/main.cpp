#include <iostream>


void search(int input) {

    int result = -1;
    int tablica[6] = {12, 5, 8, 5, 3, 9};

    for (int i = 0; i < 6; i ++) {
        if (input == tablica[i]) {
            result = i;
            break;
        }
    }
    std::cout << result << '\n';

}


int main() {

    int sum = 0;
    int len = 5;
    int lista[5] = {10, 20, 50, 100, 100};
    for (int i = 0; i < len; i++) {
        sum += lista[i];
    }

    std::cout << sum << '\n';
    int input;
    std::cin >> input;
    search(input);

    return 0;
}
