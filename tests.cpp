
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <set>
#include <random>

// Calculate total enrollments.
static long long totalEnrollments(
    const std::vector<Course>& courses) {

    long long total = 0;

    for (const Course& course : courses) {
        total += course.enrollments;
    }

    return total;
}

// Check whether two courses overlap.
static bool overlaps(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Check whether a course exists in the original input.
static bool existsInInput(
    const Course& course,
    const std::vector<Course>& input) {

    for (const Course& original : input) {
        if (course.id == original.id &&
            course.start == original.start &&
            course.finish == original.finish &&
            course.enrollments == original.enrollments) {

            return true;
        }
    }

    return false;
}

// Validate a list of selected courses.
static void checkValidSelection(
    const std::vector<Course>& selected,
    const std::vector<Course>& input) {

    std::set<std::string> ids;

    for (std::size_t i = 0; i < selected.size(); ++i) {
        CHECK(existsInInput(selected[i], input));
        CHECK(ids.insert(selected[i].id).second);

        for (std::size_t j = i + 1; j < selected.size(); ++j) {
            CHECK_FALSE(overlaps(selected[i], selected[j]));
        }
    }
}

// Validate classroom allocation.
static void checkValidRooms(
    const std::vector<std::vector<Course>>& rooms,
    const std::vector<Course>& input) {

    std::set<std::string> ids;

    for (const auto& room : rooms) {
        CHECK_FALSE(room.empty());

        checkValidSelection(room, input);

        for (const Course& course : room) {
            CHECK(ids.insert(course.id).second);
        }
    }

    CHECK(ids.size() == input.size());
}

// Compare algorithms with exhaustive solutions.
static void checkAlgorithms(
    const std::vector<Course>& input) {

    std::vector<Course> sorted = input;
    mergeSort(sorted);

    auto count = selectCourses(sorted);
    auto rooms = allocateClassrooms(input);
    auto enrollments = selectCoursesDP(sorted);

    checkValidSelection(count, input);
    checkValidRooms(rooms, input);
    checkValidSelection(enrollments, input);

    if (input.size() <= 5) {
        CHECK(count.size() ==
              optimalCountExhaustive(input));

        CHECK(rooms.size() ==
              minClassroomsExhaustive(input));

        CHECK(totalEnrollments(enrollments) ==
              optimalEnrollmentsExhaustive(input));
    }
}


TEST_CASE("Empty input") {
    std::vector<Course> courses;

    checkAlgorithms(courses);
}

TEST_CASE("Single course") {
    std::vector<Course> courses = {
        {"A", 540, 600, 10}
    };

    checkAlgorithms(courses);
}


// Courses touching at their endpoints.
TEST_CASE("Touching courses") {
    std::vector<Course> courses = {
        {"A", 540, 600, 10},
        {"B", 600, 660, 20},
        {"C", 660, 720, 30}
    };

    checkAlgorithms(courses);
}

// All courses overlap.
TEST_CASE("All courses overlap") {
    std::vector<Course> courses = {
        {"A", 540, 660, 10},
        {"B", 550, 670, 30},
        {"C", 560, 680, 20}
    };

    checkAlgorithms(courses);
}

// Identical times and enrollments.
TEST_CASE("Identical times and enrollments") {
    std::vector<Course> courses = {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };

    checkAlgorithms(courses);
}

// Equal start times.
TEST_CASE("Equal start times") {
    std::vector<Course> courses = {
        {"A", 540, 660, 20},
        {"B", 540, 600, 10},
        {"C", 600, 720, 30}
    };

    checkAlgorithms(courses);
}

// Equal finish times.
TEST_CASE("Equal finish times") {
    std::vector<Course> courses = {
        {"A", 540, 660, 10},
        {"B", 600, 660, 20},
        {"C", 660, 720, 30}
    };

    checkAlgorithms(courses);
}

// Unsorted input.
TEST_CASE("Unsorted input") {
    std::vector<Course> courses = {
        {"C", 660, 720, 30},
        {"A", 540, 600, 10},
        {"D", 570, 690, 50},
        {"B", 600, 660, 20}
    };

    checkAlgorithms(courses);
}

// Reuse an existing classroom.
TEST_CASE("Classroom reuse") {
    std::vector<Course> courses = {
        {"A", 540, 600, 10},
        {"B", 550, 650, 20},
        {"C", 600, 660, 30},
        {"D", 650, 720, 40}
    };

    checkAlgorithms(courses);

    CHECK(allocateClassrooms(courses).size() == 2);
}


// Verify all merge sort comparison rules.
TEST_CASE("Merge sort ordering") {
    std::vector<Course> courses = {
        {"D", 600, 720, 10},
        {"C", 550, 660, 20},
        {"B", 540, 660, 30},
        {"A", 540, 660, 40},
        {"E", 500, 600, 50}
    };

    mergeSort(courses);

    REQUIRE(courses.size() == 5);

    CHECK(courses[0].id == "E");
    CHECK(courses[1].id == "A");
    CHECK(courses[2].id == "B");
    CHECK(courses[3].id == "C");
    CHECK(courses[4].id == "D");
}

// Verify deterministic tie-breaking.
TEST_CASE("Tie breaking") {
    std::vector<Course> courses = {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };

    auto rooms = allocateClassrooms(courses);

    mergeSort(courses);

    auto count = selectCourses(courses);
    auto dp = selectCoursesDP(courses);

    REQUIRE(count.size() == 2);
    CHECK(count[0].id == "Algorithms");
    CHECK(count[1].id == "Operating_Systems");

    REQUIRE(dp.size() == 2);
    CHECK(dp[0].id == "Algorithms");
    CHECK(dp[1].id == "Operating_Systems");

    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Operating_Systems");
    CHECK(rooms[1][0].id == "Databases");
}

// Detect an incorrect predecessor calculation.
TEST_CASE("DP predecessor counterexample") {
    std::vector<Course> courses = {
        {"A", 540, 600, 10},
        {"B", 570, 660, 5},
        {"C", 600, 720, 20}
    };

    checkAlgorithms(courses);

    mergeSort(courses);

    auto result = selectCoursesDP(courses);

    REQUIRE(result.size() == 2);

    CHECK(result[0].id == "A");
    CHECK(result[1].id == "C");
    CHECK(totalEnrollments(result) == 30);
}


// Compare random small inputs with exhaustive solutions.
TEST_CASE("Random small inputs") {
    std::mt19937 generator(42);

    std::uniform_int_distribution<int> countDist(0, 5);
    std::uniform_int_distribution<int> startDist(480, 1000);
    std::uniform_int_distribution<int> durationDist(30, 120);
    std::uniform_int_distribution<int> enrollmentDist(1, 100);

    for (int trial = 0; trial < 100; ++trial) {
        std::vector<Course> courses;

        int n = countDist(generator);

        CAPTURE(trial);
        CAPTURE(n);

        for (int i = 0; i < n; ++i) {
            int start = startDist(generator);
            int finish = start + durationDist(generator);
            int enrollments = enrollmentDist(generator);

            courses.push_back({
                "C" + std::to_string(i),
                start,
                finish,
                enrollments
            });
        }

        checkAlgorithms(courses);
    }
}


// Check large inputs without exhaustive search.
TEST_CASE("Random large inputs") {
    std::mt19937 generator(42);

    std::uniform_int_distribution<int> startDist(480, 1000);
    std::uniform_int_distribution<int> durationDist(30, 120);
    std::uniform_int_distribution<int> enrollmentDist(1, 100);

    for (int n : {10, 50, 100, 500}) {
        std::vector<Course> courses;

        CAPTURE(n);

        for (int i = 0; i < n; ++i) {
            int start = startDist(generator);
            int finish = start + durationDist(generator);
            int enrollments = enrollmentDist(generator);

            courses.push_back({
                "C" + std::to_string(i),
                start,
                finish,
                enrollments
            });
        }

        checkAlgorithms(courses);
    }
}
