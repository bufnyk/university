#include <iostream>

int main() {

    int sum = 0;
    int len = 5;
    int lista[5] = {10, 20, 50, 100, 100};
    for (int i = 0; i < len; i++) {
        sum += lista[i];
    }

    std::cout << sum << '\n';
    
    return 0;
}
