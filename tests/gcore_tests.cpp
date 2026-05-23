#include "gcore/gcore.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

void require(bool condition, const char* message) {
    if (condition) {
        return;
    }
    std::cerr << "test failed: " << message << '\n';
    std::exit(1);
}

void test_hash() {
    require(gcore::hash_text("abc") == 16654208175385433931ull, "fnv hash");
    require(gcore::hash_text("abc") != gcore::hash_text("abd"), "hash differs");
}

void test_diagnostics() {
    std::vector<gcore::Diagnostic> diagnostics;
    gcore::Diagnostic warning;
    warning.severity = gcore::Severity::Warning;
    warning.code = "warn";
    warning.message = "message";
    diagnostics.push_back(warning);
    require(!gcore::has_errors(diagnostics), "warning is not error");
    gcore::Diagnostic error;
    error.severity = gcore::Severity::Error;
    error.code = "err";
    error.message = "message";
    diagnostics.push_back(error);
    require(gcore::has_errors(diagnostics), "error detected");
    require(std::string(gcore::severity_name(gcore::Severity::Warning)) == "warning",
            "severity name");
}

void test_math() {
    require(gcore::length({3.0f, 4.0f}) == 5.0f, "length");
    require(gcore::contains({0.0f, 0.0f, 10.0f, 10.0f}, {5.0f, 5.0f}), "contains");
    gcore::Rect rect = gcore::inset({0.0f, 0.0f, 10.0f, 10.0f}, 1.0f);
    require(rect.x == 1.0f && rect.w == 8.0f, "inset");
}

void test_handle_pool() {
    gcore::HandlePool<int> pool(2);
    std::optional<gcore::Handle> first = pool.create(10);
    require(first.has_value(), "handle create");
    require(pool.active_count() == 1, "active count");
    int* value = pool.get(*first);
    require(value != nullptr && *value == 10, "handle get");
    require(pool.destroy(*first), "handle destroy");
    require(pool.get(*first) == nullptr, "stale handle invalid");
}

} // namespace

int main() {
    test_hash();
    test_diagnostics();
    test_math();
    test_handle_pool();
    std::cout << "gcore tests passed\n";
    return 0;
}
