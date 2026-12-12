#include "sorting/bozo_sort.hpp"

#include <catch2/catch_test_macros.hpp>

#include <random>
#include <string>
#include <vector>

namespace {

struct Student {
    std::string name;
    int grade;
};

}  // namespace

// Fixed seeds make randomized sorting tests reproducible.
// NOLINTBEGIN(bugprone-random-generator-seed)
TEST_CASE("Bozo sort orders integers in a vector") {
    std::vector<int> values{3, 1, 2};
    std::mt19937 generator(42);

    const std::size_t attempts = ppois::sorting::bozo_sort(
        values,
        generator,
        100000
    );

    REQUIRE(std::is_sorted(values.begin(), values.end()));
    REQUIRE(attempts > 0);
}

TEST_CASE("Bozo sort supports a C-style array") {
    int values[]{3, 1, 2};
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        values,
        std::less<>{},
        generator,
        100000
    );

    REQUIRE(values[0] == 1);
    REQUIRE(values[1] == 2);
    REQUIRE(values[2] == 3);
}

TEST_CASE("Bozo sort supports descending comparison") {
    std::vector<int> values{1, 3, 2};
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        values,
        [](int left, int right) {
            return left > right;
        },
        generator,
        100000
    );

    REQUIRE(values == std::vector<int>{3, 2, 1});
}

TEST_CASE("Bozo sort supports a user-defined class") {
    std::vector<Student> students{
        {"Alex", 75},
        {"Morgan", 92},
        {"Taylor", 81}
    };
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        students,
        [](const Student& left, const Student& right) {
            return left.grade < right.grade;
        },
        generator,
        100000
    );

    REQUIRE(students[0].name == "Alex");
    REQUIRE(students[1].name == "Taylor");
    REQUIRE(students[2].name == "Morgan");
}

TEST_CASE("Bozo sort does not modify an already sorted collection") {
    std::vector<int> values{1, 2, 3};
    std::mt19937 generator(42);

    const std::size_t attempts = ppois::sorting::bozo_sort(
        values,
        generator,
        0
    );

    REQUIRE(attempts == 0);
    REQUIRE(values == std::vector<int>{1, 2, 3});
}

TEST_CASE("Bozo sort throws when the attempt limit is exhausted") {
    std::vector<int> values{2, 1};
    std::mt19937 generator(42);

    REQUIRE_THROWS_AS(
        ppois::sorting::bozo_sort(values, generator, 0),
        std::runtime_error
    );

    REQUIRE(values == std::vector<int>{2, 1});
}

TEST_CASE("Bozo sort supports explicit iterator arguments") {
    std::vector<int> values{3, 2, 1};
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        values.begin(),
        values.end(),
        generator,
        100000
    );

    REQUIRE(values == std::vector<int>{1, 2, 3});
}

TEST_CASE("Bozo sort returns zero for an empty collection") {
    std::vector<int> values;
    std::mt19937 generator(42);

    const std::size_t attempts = ppois::sorting::bozo_sort(
        values,
        generator,
        0
    );

    REQUIRE(attempts == 0);
    REQUIRE(values.empty());
}

TEST_CASE("Bozo sort supports an explicit iterator range with a comparator") {
    std::vector<int> values{1, 3, 2};
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        values.begin(),
        values.end(),
        std::greater<>{},
        generator,
        100000
    );

    REQUIRE(values == std::vector<int>{3, 2, 1});
}

TEST_CASE("Bozo sort supports a container with an explicit comparator") {
    std::vector<int> values{1, 3, 2};
    std::mt19937 generator(42);

    ppois::sorting::bozo_sort(
        values,
        std::greater<>{},
        generator,
        100000
    );

    REQUIRE(values == std::vector<int>{3, 2, 1});
}

TEST_CASE("Bozo sort supports the default random generator overload") {
    std::vector<int> values{2, 1};

    const std::size_t attempts = ppois::sorting::bozo_sort(values, 1000000);

    REQUIRE(values == std::vector<int>{1, 2});
    REQUIRE(attempts > 0);
}

TEST_CASE("Bozo sort returns zero for a single-element iterator range") {
    std::vector<int> values{42};
    std::mt19937 generator(42);

    const std::size_t attempts = ppois::sorting::bozo_sort(
        values.begin(),
        values.end(),
        generator,
        0
    );

    REQUIRE(attempts == 0);
    REQUIRE(values == std::vector<int>{42});
}

// NOLINTEND(bugprone-random-generator-seed)
