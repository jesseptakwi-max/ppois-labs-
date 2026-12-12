#include "sorting/merge_sort.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

namespace {

struct Student {
    std::string name;
    int grade;
};

struct Record {
    int key;
    int original_position;
};

}  // namespace

TEST_CASE("Merge sort orders integers in a vector") {
    std::vector<int> values{8, 3, 6, 1, 9, 2, 5};

    ppois::sorting::merge_sort(values);

    REQUIRE(values == std::vector<int>{1, 2, 3, 5, 6, 8, 9});
}

TEST_CASE("Merge sort supports a C-style array") {
    int values[]{9, 4, 7, 1, 3};

    ppois::sorting::merge_sort(values);

    REQUIRE(values[0] == 1);
    REQUIRE(values[1] == 3);
    REQUIRE(values[2] == 4);
    REQUIRE(values[3] == 7);
    REQUIRE(values[4] == 9);
}

TEST_CASE("Merge sort supports an empty collection") {
    std::vector<int> values;

    ppois::sorting::merge_sort(values);

    REQUIRE(values.empty());
}

TEST_CASE("Merge sort supports a single-element collection") {
    std::vector<int> values{42};

    ppois::sorting::merge_sort(values);

    REQUIRE(values == std::vector<int>{42});
}

TEST_CASE("Merge sort supports descending comparison") {
    std::vector<int> values{2, 8, 1, 6, 4};

    ppois::sorting::merge_sort(
        values,
        [](int left, int right) {
            return left > right;
        }
    );

    REQUIRE(values == std::vector<int>{8, 6, 4, 2, 1});
}

TEST_CASE("Merge sort supports a user-defined class") {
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

    REQUIRE(students[0].name == "Alex");
    REQUIRE(students[1].name == "Taylor");
    REQUIRE(students[2].name == "Morgan");
}

TEST_CASE("Merge sort preserves the order of equivalent elements") {
    std::vector<Record> records{
        {2, 0},
        {1, 1},
        {2, 2},
        {1, 3},
        {2, 4}
    };

    ppois::sorting::merge_sort(
        records,
        [](const Record& left, const Record& right) {
            return left.key < right.key;
        }
    );

    REQUIRE(records[0].original_position == 1);
    REQUIRE(records[1].original_position == 3);
    REQUIRE(records[2].original_position == 0);
    REQUIRE(records[3].original_position == 2);
    REQUIRE(records[4].original_position == 4);
}

TEST_CASE("Merge sort supports explicit iterator arguments") {
    std::vector<int> values{5, 2, 4, 1, 3};

    ppois::sorting::merge_sort(values.begin(), values.end());

    REQUIRE(values == std::vector<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Merge sort supports an explicit iterator range with a comparator") {
    std::vector<int> values{2, 5, 1, 4, 3};

    ppois::sorting::merge_sort(
        values.begin(),
        values.end(),
        std::greater<>{}
    );

    REQUIRE(values == std::vector<int>{5, 4, 3, 2, 1});
}

TEST_CASE("Merge sort handles duplicate values across multiple merge passes") {
    std::vector<int> values{4, 2, 4, 1, 2, 4, 1, 3};

    ppois::sorting::merge_sort(values);

    REQUIRE(values == std::vector<int>{1, 1, 2, 2, 3, 4, 4, 4});
}
