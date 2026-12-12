#ifndef PPOIS_LAB4_BOZO_SORT_HPP
#define PPOIS_LAB4_BOZO_SORT_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <random>
#include <stdexcept>

namespace ppois::sorting {

template <typename RandomIt, typename Compare, typename URBG>
std::size_t bozo_sort(
    RandomIt first,
    RandomIt last,
    Compare compare,
    URBG& generator,
    std::size_t max_attempts
) {
    using Difference = typename std::iterator_traits<RandomIt>::difference_type;

    const Difference length = last - first;

    if (length < 2 || std::is_sorted(first, last, compare)) {
        return 0;
    }

    std::uniform_int_distribution<Difference> distribution(0, length - 1);

    for (std::size_t attempts = 0; attempts < max_attempts; ++attempts) {
        const Difference left = distribution(generator);
        const Difference right = distribution(generator);

        std::iter_swap(first + left, first + right);

        if (std::is_sorted(first, last, compare)) {
            return attempts + 1;
        }
    }

    throw std::runtime_error("Bozo sort exceeded its maximum attempt limit");
}

template <typename RandomIt, typename URBG>
std::size_t bozo_sort(
    RandomIt first,
    RandomIt last,
    URBG& generator,
    std::size_t max_attempts
) {
    return bozo_sort(
        first,
        last,
        std::less<>{},
        generator,
        max_attempts
    );
}

template <typename RandomIt>
std::size_t bozo_sort(
    RandomIt first,
    RandomIt last,
    std::size_t max_attempts
) {
    static thread_local std::mt19937 generator(std::random_device{}());

    return bozo_sort(first, last, generator, max_attempts);
}

template <typename Range, typename Compare, typename URBG>
std::size_t bozo_sort(
    Range& range,
    Compare compare,
    URBG& generator,
    std::size_t max_attempts
) {
    using std::begin;
    using std::end;

    return bozo_sort(
        begin(range),
        end(range),
        compare,
        generator,
        max_attempts
    );
}

template <typename Range, typename URBG>
std::size_t bozo_sort(
    Range& range,
    URBG& generator,
    std::size_t max_attempts
) {
    using std::begin;
    using std::end;

    return bozo_sort(begin(range), end(range), generator, max_attempts);
}

template <typename Range>
std::size_t bozo_sort(Range& range, std::size_t max_attempts) {
    using std::begin;
    using std::end;

    return bozo_sort(begin(range), end(range), max_attempts);
}

}  // namespace ppois::sorting

#endif
