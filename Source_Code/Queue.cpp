#include "Queue.h"
#include <iostream>

FilmingQueue::FilmingQueue()
    : frontNode(nullptr), rearNode(nullptr), count(0) {}

FilmingQueue::~FilmingQueue() {
    while (frontNode != nullptr) {
        Node* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }
    rearNode = nullptr;
    count = 0;
}

bool FilmingQueue::isEmpty() const {
    return frontNode == nullptr;
}

std::size_t FilmingQueue::size() const {
    return count;
}

bool FilmingQueue::front(int& sceneId) const {
    if (isEmpty()) {
        return false;
    }
    sceneId = frontNode->sceneId;
    return true;
}

bool FilmingQueue::dequeue(int& sceneId) {
    if (isEmpty()) {
        return false;
    }

    sceneId = frontNode->sceneId;
    Node* temp = frontNode;
    frontNode = frontNode->next;
    if (frontNode == nullptr) {
        rearNode = nullptr;
    }
    delete temp;
    --count;
    return true;
}

bool FilmingQueue::enqueue(int sceneId) {
    if (sceneId <= 0 || contains(sceneId)) {
        return false;
    }

    Node* newNode = new Node{sceneId, nullptr};
    if (isEmpty()) {
        frontNode = rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    ++count;
    return true;
}

bool FilmingQueue::contains(int sceneId) const {
    const Node* current = frontNode;
    while (current != nullptr) {
        if (current->sceneId == sceneId) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void FilmingQueue::displayQueue() const {
    if (isEmpty()) {
        std::cout << "Filming queue is empty.\n";
        return;
    }

    std::cout << "Filming queue contains: " << count << " scene(s)\n";
    const Node* current = frontNode;
    while (current != nullptr) {
        std::cout << "Scene ID: " << current->sceneId << '\n';
        current = current->next;
    }
}

bool FilmingQueue::removeById(int sceneId) {
    if (isEmpty()) {
        return false;
    }

    if (frontNode->sceneId == sceneId) {
        Node* temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        --count;
        return true;
    }

    Node* previous = frontNode;
    Node* current = frontNode->next;
    while (current != nullptr && current->sceneId != sceneId) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }

    previous->next = current->next;
    if (current == rearNode) {
        rearNode = previous;
    }
    delete current;
    --count;
    return true;
}
