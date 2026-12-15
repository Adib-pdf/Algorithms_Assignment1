
#include <iostream>
#include "Algorithms.h"

// Calculate the total number of enrollments.
static long long totalEnrollments(
    const std::vector<Course>& courses) {

    long long total = 0;

    for (const Course& course : courses) {
        total += course.enrollments;
    }

    return total;
}

// Print a single course.
static void printCourse(const Course& course) {
    std::cout << course.id << " "
              << course.start << " "
              << course.finish << " "
              << course.enrollments << "\n";
}

int main() {
    std::size_t n;

    if (!(std::cin >> n))
        return 1;

    std::vector<Course> courses(n);

    // Read input.
    for (std::size_t i = 0; i < n; ++i) {
        if (!(std::cin >> courses[i].id
                       >> courses[i].start
                       >> courses[i].finish
                       >> courses[i].enrollments))
            return 1;
    }

    // Sort a copy by finish time.
    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    // Run the three algorithms.
    std::vector<Course> countResult =
        selectCourses(sortedCourses);

    std::vector<std::vector<Course>> roomsResult =
        allocateClassrooms(courses);

    std::vector<Course> enrollmentsResult =
        selectCoursesDP(sortedCourses);

    // Print COUNT.
    std::cout << "COUNT\n";
    std::cout << countResult.size() << " "
              << totalEnrollments(countResult) << "\n";

    for (const Course& course : countResult) {
        printCourse(course);
    }

    // Print ROOMS.
    std::cout << "ROOMS\n";
    std::cout << roomsResult.size() << "\n";

    for (std::size_t i = 0; i < roomsResult.size(); ++i) {
        for (const Course& course : roomsResult[i]) {
            std::cout << i + 1 << " ";
            printCourse(course);
        }
    }

    // Print ENROLLMENTS.
    std::cout << "ENROLLMENTS\n";
    std::cout << enrollmentsResult.size() << " "
              << totalEnrollments(enrollmentsResult) << "\n";

    for (const Course& course : enrollmentsResult) {
        printCourse(course);
    }

    return 0;
}
