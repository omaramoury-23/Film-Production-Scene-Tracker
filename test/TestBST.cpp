// BST_Test.cpp - tests for SceneBST
// Compile (from the Tests folder): g++ -std=c++17 -I../Source_Code ../Source_Code/BST.cpp BST_Test.cpp -o bst_test
#include "BST.h"
#include <iostream>
#include <string>
using namespace std;

int passed = 0;
int failed = 0;

// prints PASS or FAIL for one check
void check(bool ok, string message) {
    if (ok) {
        passed++;
        cout << "PASS: " << message << "\n";
    } else {
        failed++;
        cout << "FAIL: " << message << "\n";
    }
}

int main() {
    SceneBST tree;

    // 7 scenes with the IDs from the project guide
    int ids[7] = {104, 102, 106, 101, 103, 105, 107};
    Scene s[7];
    for (int i = 0; i < 7; i++) {
        s[i].id = ids[i];
        s[i].title = "Scene";
        s[i].duration = 10;
    }

    // Test 1: insert, inorder must be ascending
    cout << "--- Test 1: insert ---\n";
    for (int i = 0; i < 7; i++) {
        tree.insert(&s[i]);
    }
    check(tree.size() == 7, "size is 7");
    cout << "inorder (expect 101 102 103 104 105 106 107):\n";
    tree.inorder();

    // Test 2: search
    cout << "--- Test 2: search ---\n";
    check(tree.search(105) == &s[5], "105 is found");
    check(tree.search(999) == nullptr, "999 is not found");

    // Test 3: duplicate and nullptr
    cout << "--- Test 3: duplicate and nullptr ---\n";
    Scene dup;
    dup.id = 104;
    check(tree.insert(&dup) == false, "duplicate 104 is rejected");
    check(tree.insert(nullptr) == false, "nullptr is rejected");
    check(tree.size() == 7, "size is still 7");

    // Test 4: remove leaf, one child, two children
    cout << "--- Test 4: remove ---\n";
    check(tree.remove(101) == true, "remove leaf 101");
    check(tree.remove(102) == true, "remove 102 (one child)");
    check(tree.remove(104) == true, "remove root 104 (two children)");
    check(tree.search(104) == nullptr, "104 is gone");
    check(tree.search(105) == &s[5], "105 is still found");
    check(tree.size() == 4, "size is 4");
    check(tree.remove(104) == false, "removing 104 again gives false");

    // Test 5: remove everything
    cout << "--- Test 5: remove until empty ---\n";
    tree.remove(103);
    tree.remove(105);
    tree.remove(106);
    tree.remove(107);
    check(tree.size() == 0, "size is 0");
    check(tree.isEmpty(), "tree is empty");

    // Test 6: empty tree and all traversals
    cout << "--- Test 6: traversals ---\n";
    cout << "inorder on empty tree (expect: BST is empty):\n";
    tree.inorder();
    for (int i = 0; i < 7; i++) {
        tree.insert(&s[i]);
    }
    cout << "preorder (expect 104 102 101 103 106 105 107):\n";
    tree.preorder();
    cout << "postorder (expect 101 103 102 105 107 106 104):\n";
    tree.postorder();

    // Test 7: sorted inserts (worst case, tree is like a list)
    cout << "--- Test 7: sorted inserts ---\n";
    SceneBST bigTree;
    Scene many[30];
    for (int i = 0; i < 30; i++) {
        many[i].id = i + 1;
        many[i].title = "Scene";
        many[i].duration = 5;
        bigTree.insert(&many[i]);
    }
    check(bigTree.size() == 30, "size is 30");
    check(bigTree.search(30) == &many[29], "last ID is found");

    cout << "\nPassed: " << passed << "  Failed: " << failed << "\n";
    return 0;
}
