
#include <iostream>
#include "LinkedList.h"

using namespace std;

int passedCount = 0;
int failedCount = 0;
void check(string testName, bool condition)
{
    if (condition == true)
    {
        cout << "  [PASS] " << testName << endl;
        passedCount = passedCount + 1;
    }
    else
    {
        cout << "  [FAIL] " << testName << endl;
        failedCount = failedCount + 1;
    }
}
Scene makeScene(int id, int duration)
{
    Scene s;
    s.id = id;
    s.title = "Scene " + to_string(id);
    s.location = "Cairo Studio";
    s.cast = "Actor A, Actor B";
    s.description = "Test scene";
    s.duration = duration;
    s.status = SceneStatus::Pending;
    return s;
}
void test1()
{
    cout << "Test 1: insert 101 and 102, search both and one absent ID" << endl;
    SceneList list;
    check("insert 101 returns true", list.insertScene(makeScene(101, 10)) == true);
    check("insert 102 returns true", list.insertScene(makeScene(102, 20)) == true);
    check("size is 2", list.size() == 2);
    check("search 101 found", list.searchScene(101) != NULL);
    check("search 102 found", list.searchScene(102) != NULL);
    check("search 999 not found", list.searchScene(999) == NULL);
    check("found scene has correct data", list.searchScene(102)->duration == 20);
}
void test2()
{
    cout << "Test 2: reject zero/negative and duplicate IDs and invalid duration" << endl;
    SceneList list;
    list.insertScene(makeScene(101, 10));
    check("reject id = 0", list.insertScene(makeScene(0, 10)) == false);
    check("reject id = -5", list.insertScene(makeScene(-5, 10)) == false);
    check("reject duplicate id 101", list.insertScene(makeScene(101, 30)) == false);
    check("reject duration = 0", list.insertScene(makeScene(103, 0)) == false);
    check("reject duration = -1", list.insertScene(makeScene(104, -1)) == false);
    check("size still 1", list.size() == 1);
    check("old scene 101 not changed", list.searchScene(101)->duration == 10);
}
void test3()
{
    cout << "Test 3: delete head, middle, tail and only scene" << endl;
    SceneList list;
    list.insertScene(makeScene(1, 10));
    list.insertScene(makeScene(2, 10));
    list.insertScene(makeScene(3, 10));
    list.insertScene(makeScene(4, 10));
    list.insertScene(makeScene(5, 10));

    check("delete head (1)", list.deleteScene(1) == true);
    check("1 is gone", list.searchScene(1) == NULL);
    check("delete middle (3)", list.deleteScene(3) == true);
    check("3 is gone", list.searchScene(3) == NULL);
    check("delete tail (5)", list.deleteScene(5) == true);
    check("5 is gone", list.searchScene(5) == NULL);
    check("2 and 4 still exist", list.searchScene(2) != NULL && list.searchScene(4) != NULL);
    check("size is 2", list.size() == 2);

    list.deleteScene(2);
    check("delete the only scene (4)", list.deleteScene(4) == true);
    check("list is empty", list.isEmpty() == true);
    check("size is 0", list.size() == 0);
    check("insert again after empty", list.insertScene(makeScene(9, 10)) == true);
}

void test4()
{
    cout << "Test 4: delete absent ID returns false and count unchanged" << endl;
    SceneList list;
    check("delete from empty list returns false", list.deleteScene(50) == false);
    list.insertScene(makeScene(101, 10));
    list.insertScene(makeScene(102, 10));
    check("delete absent id returns false", list.deleteScene(555) == false);
    check("size still 2", list.size() == 2);
}

void test5()
{
    cout << "Test 5: const and non-const search work, empty traversal safe" << endl;
    SceneList list;
    cout << "  (display of empty list, expected: No scenes found.)" << endl;
    cout << "  ";
    list.displayAllScenes();
    check("empty list isEmpty", list.isEmpty() == true);
    check("search in empty list returns NULL", list.searchScene(1) == NULL);

    list.insertScene(makeScene(101, 10));
    Scene* normalPtr = list.searchScene(101);
    check("non-const search works", normalPtr != NULL);

    const SceneList& constList = list;
    const Scene* constPtr = constList.searchScene(101);
    check("const search works", constPtr != NULL);
    check("const search absent returns NULL", constList.searchScene(7) == NULL);

    normalPtr->status = SceneStatus::Filmed;
    check("changing through pointer changes the stored scene",
          list.searchScene(101)->status == SceneStatus::Filmed);

    cout << "  (display of the list, cast and status should appear)" << endl;
    list.displayAllScenes();
}

void test6()
{
    cout << "Test 6: stable Scene* pointers while adding other nodes" << endl;
    SceneList list;
    list.insertScene(makeScene(101, 10));
    Scene* before = list.searchScene(101);

    int i = 200;
    while (i < 250)
    {
        list.insertScene(makeScene(i, 5));
        i = i + 1;
    }
    Scene* after = list.searchScene(101);
    check("pointer to 101 is the same after adding 50 scenes", before == after);

    list.deleteScene(220);
    check("pointer to 101 is the same after deleting another scene", before == list.searchScene(101));
    check("data of 101 is still correct", before->id == 101 && before->duration == 10);
}

int main()
{
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();

    cout << endl << "=============================" << endl;
    cout << "Passed: " << passedCount << endl;
    cout << "Failed: " << failedCount << endl;
    if (failedCount == 0)
    {
        cout << "ALL TESTS PASSED" << endl;
    }
    else
    {
        cout << "SOME TESTS FAILED" << endl;
    }
    return 0;
}
