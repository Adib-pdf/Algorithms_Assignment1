
#include "Algorithms.h"
#include <algorithm>

// Compare courses according to the required sorting order.
static bool comesBefore(const Course& a, const Course& b,
                        bool byStart) {
    if (byStart) {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;
    } else {
        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;
    }

    return a.id < b.id;
}

// Merge two sorted vectors.
static void merge(std::vector<Course>& courses,
                  const std::vector<Course>& left,
                  const std::vector<Course>& right,
                  bool byStart) {
    std::size_t i = 0, j = 0, k = 0;

    while (i < left.size() && j < right.size()) {
        if (comesBefore(right[j], left[i], byStart)) {
            courses[k++] = right[j++];
        } else {
            courses[k++] = left[i++];
        }
    }

    while (i < left.size()) {
        courses[k++] = left[i++];
    }

    while (j < right.size()) {
        courses[k++] = right[j++];
    }
}

// Recursive merge sort.
static void mergeSortHelper(std::vector<Course>& courses,
                            bool byStart) {
    if (courses.size() <= 1)
        return;

    std::size_t mid = courses.size() / 2;

    std::vector<Course> left(
        courses.begin(), courses.begin() + mid);

    std::vector<Course> right(
        courses.begin() + mid, courses.end());

    mergeSortHelper(left, byStart);
    mergeSortHelper(right, byStart);

    merge(courses, left, right, byStart);
}

// Sort courses by finish time.
void mergeSort(std::vector<Course>& courses) {
    mergeSortHelper(courses, false);
}


// COUNT: Select the maximum number of non-overlapping courses.
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {

    std::vector<Course> selected;

    for (const Course& course : sortedCourses) {
        if (selected.empty() ||
            course.start >= selected.back().finish) {

            selected.push_back(course);
        }
    }

    return selected;
}


// ROOMS: Allocate all courses using the minimum number of classrooms.
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {

    std::vector<Course> sortedCourses = courses;
    mergeSortHelper(sortedCourses, true);

    std::vector<std::vector<Course>> classrooms;

    for (const Course& course : sortedCourses) {
        std::size_t bestRoom = classrooms.size();

        for (std::size_t i = 0; i < classrooms.size(); ++i) {
            int lastFinish = classrooms[i].back().finish;

            if (lastFinish <= course.start) {
                if (bestRoom == classrooms.size() ||
                    lastFinish < classrooms[bestRoom].back().finish) {

                    bestRoom = i;
                }
            }
        }

        if (bestRoom == classrooms.size()) {
            classrooms.push_back({course});
        } else {
            classrooms[bestRoom].push_back(course);
        }
    }

    return classrooms;
}


// ENROLLMENTS: Maximize the total number of enrollments.
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses) {

    std::size_t n = sortedCourses.size();

    std::vector<std::size_t> p(n + 1, 0);
    std::vector<long long> dp(n + 1, 0);

    // Find the last compatible course.
    for (std::size_t j = 1; j <= n; ++j) {
        for (std::size_t i = j - 1; i > 0; --i) {
            if (sortedCourses[i - 1].finish <=
                sortedCourses[j - 1].start) {

                p[j] = i;
                break;
            }
        }
    }

    // Fill the dynamic programming table.
    for (std::size_t j = 1; j <= n; ++j) {
        long long include =
            sortedCourses[j - 1].enrollments + dp[p[j]];

        long long exclude = dp[j - 1];

        dp[j] = std::max(include, exclude);
    }

    // Reconstruct the selected courses.
    std::vector<Course> selected;
    std::size_t j = n;

    while (j > 0) {
        long long include =
            sortedCourses[j - 1].enrollments + dp[p[j]];

        if (include > dp[j - 1]) {
            selected.push_back(sortedCourses[j - 1]);
            j = p[j];
        } else {
            --j;
        }
    }

    std::reverse(selected.begin(), selected.end());

    return selected;
}


// Check whether two courses overlap.
static bool overlaps(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Check whether a subset contains overlapping courses.
static bool isValidSubset(
    const std::vector<Course>& courses,
    std::size_t mask) {

    for (std::size_t i = 0; i < courses.size(); ++i) {
        if (!(mask & (1ULL << i)))
            continue;

        for (std::size_t j = i + 1; j < courses.size(); ++j) {
            if ((mask & (1ULL << j)) &&
                overlaps(courses[i], courses[j])) {
                return false;
            }
        }
    }

    return true;
}

// Exhaustive search for COUNT.
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {

    std::size_t best = 0;
    std::size_t total = 1ULL << courses.size();

    for (std::size_t mask = 0; mask < total; ++mask) {
        if (!isValidSubset(courses, mask))
            continue;

        std::size_t count = 0;

        for (std::size_t i = 0; i < courses.size(); ++i) {
            if (mask & (1ULL << i))
                ++count;
        }

        best = std::max(best, count);
    }

    return best;
}

// Exhaustive search for ENROLLMENTS.
long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {

    long long best = 0;
    std::size_t total = 1ULL << courses.size();

    for (std::size_t mask = 0; mask < total; ++mask) {
        if (!isValidSubset(courses, mask))
            continue;

        long long sum = 0;

        for (std::size_t i = 0; i < courses.size(); ++i) {
            if (mask & (1ULL << i))
                sum += courses[i].enrollments;
        }

        best = std::max(best, sum);
    }

    return best;
}


// Explore all valid classroom assignments.
static void exhaustiveRoomsHelper(
    const std::vector<Course>& courses,
    std::size_t index,
    std::vector<std::vector<Course>>& classrooms,
    std::size_t& best) {

    // Base case: all courses have been assigned.
    if (index == courses.size()) {
        best = std::min(best, classrooms.size());
        return;
    }

    const Course& course = courses[index];

    // Try assigning the course to each existing classroom.
    for (std::size_t i = 0; i < classrooms.size(); ++i) {
        bool valid = true;

        for (const Course& assigned : classrooms[i]) {
            if (overlaps(course, assigned)) {
                valid = false;
                break;
            }
        }

        if (valid) {
            classrooms[i].push_back(course);

            exhaustiveRoomsHelper(
                courses, index + 1, classrooms, best);

            classrooms[i].pop_back();
        }
    }

    // Try opening a new classroom.
    classrooms.push_back({course});

    exhaustiveRoomsHelper(
        courses, index + 1, classrooms, best);

    classrooms.pop_back();
}

// Exhaustive search for ROOMS.
std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {

    std::size_t best = courses.size();
    std::vector<std::vector<Course>> classrooms;

    exhaustiveRoomsHelper(courses, 0, classrooms, best);

    return best;
}
