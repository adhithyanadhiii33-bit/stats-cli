#include "stats.hpp"

#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace {

bool nearly_equal(double actual, double expected, double tol = 1e-9) {
    return std::fabs(actual - expected) < tol;
}

bool expect_empty(const std::optional<double>& actual, const std::string& name) {
    if (actual.has_value()) {
        std::cerr << "[FAIL] " << name << ": expected empty optional, got "
                  << *actual << '\n';
        return false;
    }
    return true;
}

bool expect_value(const std::optional<double>& actual, double expected,
                  const std::string& name) {
    if (!actual.has_value()) {
        std::cerr << "[FAIL] " << name << ": expected " << expected
                  << ", got empty optional\n";
        return false;
    }
    if (!nearly_equal(*actual, expected)) {
        std::cerr << "[FAIL] " << name << ": expected " << expected
                  << ", got " << *actual << '\n';
        return false;
    }
    return true;
}

bool test_empty() {
    const std::vector<double> data{};
    bool ok = true;
    if (!expect_empty(stats::mean(data), "empty mean")) ok = false;
    if (!expect_empty(stats::median(data), "empty median")) ok = false;
    if (!expect_empty(stats::min_val(data), "empty min")) ok = false;
    if (!expect_empty(stats::max_val(data), "empty max")) ok = false;
    if (!expect_empty(stats::range(data), "empty range")) ok = false;
    return ok;
}

bool test_normal() {
    const std::vector<double> data{1.0, 2.0, 3.0, 4.0};
    bool ok = true;
    if (!expect_value(stats::mean(data), 2.5, "normal mean")) ok = false;
    if (!expect_value(stats::median(data), 2.5, "normal median")) ok = false;
    if (!expect_value(stats::min_val(data), 1.0, "normal min")) ok = false;
    if (!expect_value(stats::max_val(data), 4.0, "normal max")) ok = false;
    if (!expect_value(stats::range(data), 3.0, "normal range")) ok = false;
    return ok;
}

bool test_single_element() {
    const std::vector<double> data{33.0};
    bool ok = true;
    if (!expect_value(stats::mean(data), 33.0, "single element mean")) ok = false;
    if (!expect_value(stats::median(data), 33.0, "single element median")) ok = false;
    if (!expect_value(stats::min_val(data), 33.0, "single element min")) ok = false;
    if (!expect_value(stats::max_val(data), 33.0, "single element max")) ok = false;
    if (!expect_value(stats::range(data), 0.0, "single element range")) ok = false;
    return ok;
}

bool test_negative_numbers() {
    const std::vector<double> data{-303.3,-10.33, -5.0, -4.01, -3.3, -2.5};
    bool ok=true;
    if (!expect_value(stats::mean(data), -54.74, "negative numbers mean")) ok = false;
    if (!expect_value(stats::median(data), -4.505, "negative numbers median")) ok = false;
    if (!expect_value(stats::min_val(data), -303.3, "negative numbers min")) ok = false;
    if (!expect_value(stats::max_val(data), -2.5, "negative numbers max")) ok = false;
    if (!expect_value(stats::range(data), 300.8, "negative numbers range")) ok = false;
    return ok;
}

bool test_mixed_numbers(){
    const std::vector<double> data{-5.0, 0.0, 3.0};
    bool ok=true;
    if (!expect_value(stats::mean(data), -2.0/3.0, "mixed numbers mean")) ok = false;
    if (!expect_value(stats::median(data), 0.0, "mixed numbers median")) ok = false;
    if (!expect_value(stats::min_val(data), -5.0, "mixed numbers min")) ok = false;
    if (!expect_value(stats::max_val(data), 3.0, "mixed numbers max")) ok = false;
    if (!expect_value(stats::range(data), 8.0, "mixed numbers range")) ok = false;
    return ok;
}

bool test_unsorted(){
    const std::vector<double> data{10.0, 1.0, 5.0};
    const std::vector<double> evenData{40.0, 10.0, 30.0, 20.0};
    bool ok=true;
    if (!expect_value(stats::mean(data), 16.0/3.0, "unsorted numbers mean")) ok = false;
    if (!expect_value(stats::median(data), 5.0, "unsorted numbers median")) ok = false;
    if (!expect_value(stats::min_val(data), 1.0, "unsorted numbers min")) ok = false;
    if (!expect_value(stats::max_val(data), 10.0, "unsorted numbers max")) ok = false;
    if (!expect_value(stats::range(data), 9.0, "unsorted numbers range")) ok = false;

    if (!expect_value(stats::mean(evenData), 25.0, "unsorted even numbers mean")) ok = false;
    if (!expect_value(stats::median(evenData), 25.0, "unsorted even numbers median")) ok = false;
    if (!expect_value(stats::min_val(evenData), 10.0, "unsorted even numbers min")) ok = false;
    if (!expect_value(stats::max_val(evenData), 40.0, "unsorted even numbers max")) ok = false;
    if (!expect_value(stats::range(evenData), 30.0, "unsorted even numbers range")) ok = false;
    return ok;
}

}  // namespace

int main() {
    int failures = 0;
    if (!test_empty()) ++failures;
    if (!test_normal()) ++failures;
    if (!test_single_element()) ++failures;
    if (!test_negative_numbers()) ++failures;
    if (!test_mixed_numbers()) ++failures;
    if (!test_unsorted()) ++failures;

    if (failures == 0) {
        std::cout << "All stats_tests passed.\n";
        return 0;
    }
    std::cerr << failures << " test group(s) failed.\n";
    return 1;
}



