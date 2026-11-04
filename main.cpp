#include <iostream>

void task1_numbers() {
    for (int i = 1; i <= 100; i++) {
        if (i % 3 == 0 && i % 5 == 0) {
            std::cout << "FizzBuzz\n";
        } else if (i % 3 == 0) {
            std::cout << "Fizz\n";
        } else if (i % 5 == 0) {
            std::cout << "Buzz\n";
        } else {
            std::cout << i << "\n";
        }
    }
}

void task2_sqr(float a) {
    std::cout << a * a << "\n";
}

void task2_cir(float r) {
    const float pi = 3.14159;
    std::cout << pi * (r * r) << "\n";
}

void task3_math(float a, float b) {
    std::cout << a + b << "\n";
    std::cout << a - b << "\n";
    if (b != 0) {
        std::cout << a / b;
    }
}

int main() {
    task1_numbers();
    task2_cir(3.5);
    task2_sqr(4);
    task3_math(3, 9);

    return 0;
}