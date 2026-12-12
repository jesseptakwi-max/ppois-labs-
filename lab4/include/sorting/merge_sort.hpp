#ifndef PPOIS_LAB4_MERGE_SORT_HPP
#define PPOIS_LAB4_MERGE_SORT_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

namespace ppois::sorting {

template <typename RandomIt, typename Compare>
void merge_sort(RandomIt first, RandomIt last, Compare compare) {
    using Value = typename std::iterator_traits<RandomIt>::value_type;
    using Difference = typename std::iterator_traits<RandomIt>::difference_type;

    const Difference length = last - first;

    if (length < 2) {
        return;
    }

    std::vector<Value> buffer(first, last);

    for (Difference width = 1; width < length;) {
        for (Difference left = 0; left < length; left += 2 * width) {
            const Difference middle = std::min(left + width, length);
            const Difference right = std::min(left + 2 * width, length);

            Difference i = left;
            Difference j = middle;
            Difference output = left;

            while (i < middle && j < right) {
                if (compare(*(first + j), *(first + i))) {
                    buffer[static_cast<std::size_t>(output++)] =
                        *(first + j++);
                } else {
                    buffer[static_cast<std::size_t>(output++)] =
                        *(first + i++);
                }
            }

            while (i < middle) {
                buffer[static_cast<std::size_t>(output++)] = *(first + i++);
            }

            while (j < right) {
                buffer[static_cast<std::size_t>(output++)] = *(first + j++);
            }
        }

        for (Difference i = 0; i < length; ++i) {
            *(first + i) = std::move(buffer[static_cast<std::size_t>(i)]);
        }

        if (width > length / 2) {
            break;
        }

        width *= 2;
    }
}

template <typename RandomIt>
void merge_sort(RandomIt first, RandomIt last) {
    merge_sort(first, last, std::less<>{});
}

template <typename Range, typename Compare>
void merge_sort(Range& range, Compare compare) {
    using std::begin;
    using std::end;

    merge_sort(begin(range), end(range), compare);
}

template <typename Range>
void merge_sort(Range& range) {
    merge_sort(range, std::less<>{});
}

}  // namespace ppois::sorting

#endif
