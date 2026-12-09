// Basmala's FilmingQueue independent tests.
// Compile separately from the application's main.cpp.
#include "Queue.h"
#include <iostream>
#include <sstream>
#include <string>

int passed = 0, failed = 0;
void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    if (ok) ++passed; else ++failed;
}

void testEmpty() {
    FilmingQueue q;
    int id = -1;
    check("new queue empty", q.isEmpty() && q.size() == 0);
    check("front empty returns false", !q.front(id) && id == -1);
    check("dequeue empty returns false", !q.dequeue(id) && id == -1);
    check("remove from empty returns false", !q.removeById(10));
    check("contains in empty returns false", !q.contains(10));
}
void testFIFO() {
    FilmingQueue q;
    check("enqueue 101", q.enqueue(101));
    check("enqueue 102", q.enqueue(102));
    check("enqueue 103", q.enqueue(103));
    int id = -1;
    check("front is 101", q.front(id) && id == 101);
    check("front does not remove", q.size() == 3);
    check("dequeue 101", q.dequeue(id) && id == 101);
    check("dequeue 102", q.dequeue(id) && id == 102);
    check("dequeue 103", q.dequeue(id) && id == 103);
    check("empty after draining", q.isEmpty() && q.size() == 0);
    check("enqueue after draining", q.enqueue(104));
    check("front after reuse", q.front(id) && id == 104);
}
void testValidation() {
    FilmingQueue q;
    check("reject ID 0", !q.enqueue(0));
    check("reject negative ID", !q.enqueue(-5));
    check("accept valid ID", q.enqueue(7));
    check("reject duplicate", !q.enqueue(7));
    check("count remains 1", q.size() == 1);
    check("contains existing ID", q.contains(7));
    check("does not contain absent ID", !q.contains(8));
}
void testRemove() {
    FilmingQueue q;
    for (int id = 1; id <= 5; ++id) q.enqueue(id);
    check("remove head", q.removeById(1));
    check("remove middle", q.removeById(3));
    check("remove tail", q.removeById(5));
    check("size after removal", q.size() == 2);
    check("removed IDs absent", !q.contains(1) && !q.contains(3) && !q.contains(5));
    int id = -1;
    check("remaining first is 2", q.dequeue(id) && id == 2);
    check("remaining second is 4", q.dequeue(id) && id == 4);
    check("remove absent ID", !q.removeById(99));
    check("remove only node", q.enqueue(9) && q.removeById(9));
    check("reuse after remove only", q.enqueue(10));
    check("correct front after reuse", q.front(id) && id == 10);
}
void testConstAndDisplay() {
    FilmingQueue q;
    const FilmingQueue& cq = q;
    check("const empty and size", cq.isEmpty() && cq.size() == 0);
    int id = -1;
    check("const front empty", !cq.front(id));
    std::ostringstream output;
    std::streambuf* old = std::cout.rdbuf(output.rdbuf());
    cq.displayQueue();
    q.enqueue(12); q.enqueue(13);
    cq.displayQueue();
    std::cout.rdbuf(old);
    check("empty display message", output.str().find("Filming queue is empty") != std::string::npos);
    check("display Scene ID 12", output.str().find("Scene ID: 12") != std::string::npos);
    check("display Scene ID 13", output.str().find("Scene ID: 13") != std::string::npos);
}
void testManyNodes() {
    FilmingQueue q;
    for (int id = 1; id <= 100; ++id) q.enqueue(id);
    check("enqueue 100 nodes", q.size() == 100);
    bool fifo = true;
    for (int id = 1; id <= 100; ++id) {
        int removed = -1;
        if (!q.dequeue(removed) || removed != id) fifo = false;
    }
    check("dequeue 100 in FIFO order", fifo);
    check("empty after 100 dequeues", q.isEmpty() && q.size() == 0);
}
int main() {
    testEmpty(); testFIFO(); testValidation(); testRemove();
    testConstAndDisplay(); testManyNodes();
    std::cout << "\nPassed: " << passed << " | Failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
