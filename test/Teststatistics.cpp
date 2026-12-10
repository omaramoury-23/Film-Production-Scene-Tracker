
#include <iostream>
#include <cmath>
#include "Statistics.h"

using namespace std;

int passedCount = 0;
int failedCount = 0;

void check(string name, bool condition) {
    if (condition) {
        cout << "[PASS] " << name << endl;
        passedCount++;
    } else {
        cout << "[FAIL] " << name << endl;
        failedCount++;
    }
}

int main() {

    Scene s1{}, s2{}, s3{}, s4{}, s5{};

    s1.status = SceneStatus::Pending;
    s2.status = SceneStatus::Pending;
    s3.status = SceneStatus::Scheduled;
    s4.status = SceneStatus::Filmed;
    s5.status = SceneStatus::Filmed;

    Scene* scenes[] = {&s1, &s2, &s3, &s4, &s5};

    ProductionStats stats =
        Statistics::calculate(scenes, 5);

    cout << "\nTest 1: Normal Statistics\n";

    check("Total scenes = 5", stats.total == 5);
    check("Pending scenes = 2", stats.pending == 2);
    check("Scheduled scenes = 1", stats.scheduled == 1);
    check("Filmed scenes = 2", stats.filmed == 2);

    check("Completion = 40%",
          fabs(stats.completionPercentage - 40.0) < 0.001);

    cout << "\nTest 2: Empty Statistics\n";

    ProductionStats emptyStats =
        Statistics::calculate(nullptr, 0);

    check("Total = 0", emptyStats.total == 0);
    check("Completion = 0%",
          emptyStats.completionPercentage == 0.0);

    cout << "\nTest 3: Display Statistics\n";

    Statistics::displayStatistics(stats);

    cout << "\n========================\n";
    cout << "Passed: " << passedCount << endl;
    cout << "Failed: " << failedCount << endl;

    if (failedCount == 0)
        cout << "ALL TESTS PASSED\n";
    else
        cout << "SOME TESTS FAILED\n";

    return failedCount;
}
