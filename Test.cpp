#define CATCH_CONFIG_MAIN

#if defined(__has_include)
#if __has_include("catch.hpp")
#include "catch.hpp"
#elif __has_include("catch_amalgamated.hpp")
#include "catch_amalgamated.hpp"
#elif __has_include(<catch2/catch.hpp>)
#include <catch2/catch.hpp>
#elif __has_include(<catch2/catch_test_macros.hpp>)
#include <catch2/catch_test_macros.hpp>
#else
#include <vector>
#include <functional>
#include <iostream>
#include <cstdlib>

namespace catch_stub {
    inline std::vector<std::function<void()>>& tests() {
        static std::vector<std::function<void()>> t;
        return t;
    }
    inline void register_test(std::function<void()> f) {
        tests().push_back(std::move(f));
    }
}

#define CTOKENPASTE(a,b) a##b
#define CTOKENPASTE2(a,b) CTOKENPASTE(a,b)
#define UNIQUE_NAME(base) CTOKENPASTE2(base, __LINE__)

#define TEST_CASE(name) \
    static void UNIQUE_NAME(_test_)(); \
    static int UNIQUE_NAME(_reg_) = (catch_stub::register_test([]()->void{ UNIQUE_NAME(_test_)(); }), 0); \
    static void UNIQUE_NAME(_test_)()

#define REQUIRE(expr) \
    do { \
        if (!(expr)) { \
            std::cerr << "REQUIRE failed: " << #expr << std::endl; \
            std::exit(EXIT_FAILURE); \
        } \
    } while (0)

#endif
#endif

#include "TodoList.h"

// Helper
bool contains(vector<string> v, string val) {
    for (auto& x : v) {
        if (x == val) return true;
    }
    return false;
}

TEST_CASE("Add and view all tasks") {
    TodoList list;
    list.add("A");
    list.add("B");

    auto all = list.all();
    REQUIRE(all.size() == 2);
    REQUIRE(contains(all, "A"));
    REQUIRE(contains(all, "B"));
}

TEST_CASE("Complete task") {
    TodoList list;
    list.add("Task1");
    list.complete("Task1");

    auto done = list.complete();
    REQUIRE(done.size() == 1);
    REQUIRE(done[0] == "Task1");
}

TEST_CASE("Incomplete tasks") {
    TodoList list;
    list.add("A");
    list.add("B");
    list.complete("A");

    auto inc = list.incomplete();
    REQUIRE(inc.size() == 1);
    REQUIRE(inc[0] == "B");
}

TEST_CASE("Clear list") {
    TodoList list;
    list.add("A");
    list.add("B");

    list.clear();

    REQUIRE(list.all().size() == 0);
}

TEST_CASE("Edge cases") {
    TodoList list;

    list.add(""); // invalid
    REQUIRE(list.all().size() == 0);

    list.complete("NotExist"); // should not crash
    REQUIRE(list.complete().size() == 0);
}