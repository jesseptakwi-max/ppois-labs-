#include "sorting/bozo_sort.hpp"
#include "sorting/merge_sort.hpp"

#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

struct Student {
    std::string name;
    int grade;
};

void demonstrate_merge_sort() {
    std::vector<int> numbers{8, 3, 6, 1, 9, 2, 5};

    std::cout << "\n========== MERGE SORT ==========\n";
    std::cout << "Before: ";

    for (int number : numbers) {
        std::cout << number << ' ';
    }

    ppois::sorting::merge_sort(numbers);

    std::cout << "\nAfter:  ";

    for (int number : numbers) {
        std::cout << number << ' ';
    }

    std::cout << '\n';

    std::vector<Student> students{
        {"Alex", 75},
        {"Morgan", 92},
        {"Taylor", 81}
    };

    ppois::sorting::merge_sort(
        students,
        [](const Student& left, const Student& right) {
            return left.grade < right.grade;
        }
    );

    std::cout << "\nStudents sorted by grade:\n";

    for (const Student& student : students) {
        std::cout << student.name << ": " << student.grade << '\n';
    }
}

void demonstrate_bozo_sort() {
    std::vector<int> numbers{3, 1, 2};
    std::mt19937 generator(42);

    std::cout << "\n========== BOZO SORT ==========\n";
    std::cout << "Before: ";

    for (int number : numbers) {
        std::cout << number << ' ';
    }

    const std::size_t attempts = ppois::sorting::bozo_sort(
        numbers,
        generator,
        100000
    );

    std::cout << "\nAfter:  ";

    for (int number : numbers) {
        std::cout << number << ' ';
    }

    std::cout << "\nSwaps performed: " << attempts << '\n';
}

}  // namespace

int main() {
    std::cout << "PPOIS LAB 4 - GENERIC SORTING DEMONSTRATION\n";

    demonstrate_merge_sort();
    demonstrate_bozo_sort();

    return 0;
}
