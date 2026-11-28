#include <iostream>
#include <list>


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

void list_creation() {

    std::list<int> list = {10, 20, 30};
    list.push_front(5);
    list.push_back(40);
    list.pop_back();
    list.pop_front();

    for (int element: list) {
        std::cout << element << '\n';
    }
}


int main() {

    /*
    std::list<int> list = {2, 3, 4, 5};

    list.pop_back();
    list.pop_front();
    */

    int sum = 0;
    int len = 5;
    int lista[5] = {10, 20, 50, 100, 100};
    for (int i = 0; i < len; i++) {
        sum += lista[i];
    }

    /*
    std::cout << sum << '\n';
    int input;
    std::cin >> input;
    search(input);
    */

    list_creation();

    return 0;
}
