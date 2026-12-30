#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace dsa {
using Array = std::vector<int>;
inline std::optional<std::size_t> linear_search(const Array& a, int key) {
    for (std::size_t i = 0; i < a.size(); ++i) if (a[i] == key) return i;
    return std::nullopt;
}
// Precondition: a is sorted in ascending order. Returns the first match.
inline std::optional<std::size_t> binary_search(const Array& a, int key) {
    std::size_t lo = 0, hi = a.size();
    while (lo < hi) {
        const auto mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    if (lo < a.size() && a[lo] == key) return lo;
    return std::nullopt;
}
inline void bubble_sort(Array& a) {
    for (std::size_t end = a.size(); end > 1; --end) {
        bool changed = false;
        for (std::size_t j = 1; j < end; ++j)
            if (a[j - 1] > a[j]) { std::swap(a[j - 1], a[j]); changed = true; }
        if (!changed) break;
    }
}
inline void insertion_sort(Array& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        const int key = a[i]; auto j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}
inline void selection_sort(Array& a) {
    for (std::size_t i = 0; i < a.size(); ++i) {
        auto best = i;
        for (auto j = i + 1; j < a.size(); ++j) if (a[j] < a[best]) best = j;
        std::swap(a[i], a[best]);
    }
}
namespace detail {
inline void merge_range(Array& a, Array& temp, std::size_t lo, std::size_t hi) {
    if (hi - lo < 2) return;
    const auto mid = lo + (hi - lo) / 2;
    merge_range(a, temp, lo, mid); merge_range(a, temp, mid, hi);
    auto i = lo, j = mid, k = lo;
    while (i < mid && j < hi) temp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) temp[k++] = a[i++];
    while (j < hi) temp[k++] = a[j++];
    for (auto n = lo; n < hi; ++n) a[n] = temp[n];
}
// Three-way partition; recurse into the smaller side to bound stack depth.
inline void quick_range(Array& a, std::size_t lo, std::size_t hi) {
    while (hi - lo > 1) {
        const int pivot = a[lo + (hi - lo) / 2];
        auto left = lo, i = lo, right = hi;
        while (i < right) {
            if (a[i] < pivot) std::swap(a[left++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[--right]);
            else ++i;
        }
        if (left - lo < hi - right) { quick_range(a, lo, left); lo = right; }
        else { quick_range(a, right, hi); hi = left; }
    }
}
}
inline void merge_sort(Array& a) { Array temp(a.size()); detail::merge_range(a, temp, 0, a.size()); }
inline void quick_sort(Array& a) { detail::quick_range(a, 0, a.size()); }
// Bound auxiliary memory explicitly; negative keys supported.
inline void counting_sort(Array& a, std::size_t max_range = 1'000'000) {
    if (a.empty()) return;
    const auto bounds = std::minmax_element(a.begin(), a.end());
    const auto low = static_cast<std::int64_t>(*bounds.first);
    const auto range = static_cast<std::uint64_t>(static_cast<std::int64_t>(*bounds.second) - low) + 1;
    if (range > max_range) throw std::length_error("counting sort key range too large");
    std::vector<std::size_t> counts(static_cast<std::size_t>(range));
    for (auto x : a) ++counts[static_cast<std::size_t>(static_cast<std::int64_t>(x) - low)];
    std::size_t pos = 0;
    for (std::size_t i = 0; i < counts.size(); ++i)
        for (auto c = counts[i]; c > 0; --c) a[pos++] = static_cast<int>(low + static_cast<std::int64_t>(i));
}
}
