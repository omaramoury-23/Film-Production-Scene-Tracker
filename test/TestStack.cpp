
#include "Stack.h"
#include <iostream>
#include <string>

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        cout << "[PASS] " << name << endl;
        passed++;
    } else {
        cout << "[FAIL] " << name << endl;
        failed++;
    }
}

Scene makeScene(int id, int duration = 10) {
    Scene scene;
    scene.id = id;
    scene.title = "Scene " + to_string(id);
    scene.location = "Cairo";
    scene.cast = "Actor A";
    scene.description = "Test scene";
    scene.duration = duration;
    scene.status = SceneStatus::Pending;
    return scene;
}

int main() {
    RevisionStack stack;
    Scene result;


    check(stack.isEmpty(), "New stack is empty");
    check(stack.size() == 0, "Initial size is zero");
    check(!stack.pop(result), "Pop from empty stack fails");
    check(!stack.peek(result), "Peek from empty stack fails");

    stack.push(makeScene(101));
    stack.push(makeScene(102));
    stack.push(makeScene(103));

    check(stack.size() == 3, "Size after three pushes");
    check(stack.peek(result) && result.id == 103,
          "Peek returns latest scene");
    check(stack.size() == 3, "Peek does not remove");

    check(stack.pop(result) && result.id == 103,
          "First pop returns 103");
    check(stack.pop(result) && result.id == 102,
          "Second pop returns 102");
    check(stack.pop(result) && result.id == 101,
          "Third pop returns 101");
    check(stack.isEmpty(), "Stack empty after all pops");

    Scene original = makeScene(201, 20);
    stack.push(original);
    original.duration = 50;

    check(stack.peek(result) && result.duration == 20,
          "Stored snapshot is independent");

    stack.pop(result);

    stack.push(makeScene(301));
    stack.push(makeScene(302));
    stack.push(makeScene(301));
    stack.push(makeScene(303));
    stack.push(makeScene(301));

    stack.removeById(301);

    check(stack.size() == 2,
          "removeById removes all matching revisions");
    check(stack.pop(result) && result.id == 303,
          "Remaining top is 303");
    check(stack.pop(result) && result.id == 302,
          "Remaining next is 302");
    check(stack.isEmpty(), "Stack empty after removal");

    bool repeatedPass = true;

    for (int cycle = 0; cycle < 1000; cycle++) {
        for (int i = 1; i <= 5; i++) {
            stack.push(makeScene(i));
        }

        while (stack.pop(result)) {}

        if (!stack.isEmpty() || stack.size() != 0) {
            repeatedPass = false;
        }
    }

    check(repeatedPass, "1000 push/pop cycles");

    stack.push(makeScene(401));
    stack.push(makeScene(402));

    cout << "\nRevision History:\n";
    stack.displayHistory();

    check(stack.size() == 2,
          "Displaying history preserves stack");

    cout << "\n========================\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
