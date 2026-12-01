#include <cmath>
#include <iostream>
#include <stdexcept>

double fastPower(double base, int exponent) {
    long long power = exponent;
    if (power < 0 && base == 0.0) {
        throw std::domain_error("Zero cannot be raised to a negative exponent.");
    }

    if (power < 0) {
        base = 1.0 / base;
        power = -power;
    }

    double result = 1.0;
    while (power > 0) {
        if (power % 2 == 1) {
            result *= base;
        }
        base *= base;
        power /= 2;
    }
    return result;
}

int main() {
    double base;
    int exponent;
    std::cout << "Enter the base and integer exponent: ";
    if (!(std::cin >> base >> exponent) || !std::isfinite(base)) {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    try {
        std::cout << "Result: " << fastPower(base, exponent) << '\n';
    } catch (const std::domain_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}