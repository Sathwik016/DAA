#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;

Matrix multiply(const Matrix& left, const Matrix& right) {
    const std::size_t rows = left.size();
    const std::size_t shared = right.size();
    const std::size_t columns = right.front().size();
    Matrix product(rows, std::vector<long long>(columns, 0));

    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t index = 0; index < shared; ++index) {
            for (std::size_t column = 0; column < columns; ++column) {
                product[row][column] += left[row][index] * right[index][column];
            }
        }
    }

    return product;
}

int main() {
    int rowsLeft, columnsLeft, rowsRight, columnsRight;
    std::cout << "Enter rows and columns for the first matrix: ";
    if (!(std::cin >> rowsLeft >> columnsLeft) || rowsLeft <= 0 || columnsLeft <= 0) {
        std::cerr << "Invalid matrix dimensions.\n";
        return 1;
    }

    std::cout << "Enter rows and columns for the second matrix: ";
    if (!(std::cin >> rowsRight >> columnsRight) || rowsRight <= 0 || columnsRight <= 0) {
        std::cerr << "Invalid matrix dimensions.\n";
        return 1;
    }
    if (columnsLeft != rowsRight) {
        std::cerr << "Matrix dimensions are incompatible for multiplication.\n";
        return 1;
    }

    Matrix left(rowsLeft, std::vector<long long>(columnsLeft));
    Matrix right(rowsRight, std::vector<long long>(columnsRight));

    std::cout << "Enter the first matrix:\n";
    for (auto& row : left) {
        for (long long& value : row) {
            if (!(std::cin >> value)) {
                std::cerr << "Invalid matrix value.\n";
                return 1;
            }
        }
    }

    std::cout << "Enter the second matrix:\n";
    for (auto& row : right) {
        for (long long& value : row) {
            if (!(std::cin >> value)) {
                std::cerr << "Invalid matrix value.\n";
                return 1;
            }
        }
    }

    const Matrix product = multiply(left, right);
    std::cout << "Product matrix:\n";
    for (const auto& row : product) {
        for (std::size_t column = 0; column < row.size(); ++column) {
            if (column != 0) {
                std::cout << ' ';
            }
            std::cout << row[column];
        }
        std::cout << '\n';
    }

    return 0;
}