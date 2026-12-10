#include "Stack.h"
#include <iostream>

namespace {
    const char* statusToText(SceneStatus status) {
        switch (status) {
        case SceneStatus::Pending:   return "Pending";
        case SceneStatus::Scheduled: return "Scheduled";
        case SceneStatus::Filmed:    return "Filmed";
        }
        return "Unknown";
    }
}

RevisionStack::RevisionStack() : topNode(nullptr), count(0) {
}

RevisionStack::~RevisionStack() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
    count = 0;
}

void RevisionStack::push(const Scene& previousScene) {
    Node* newNode = new Node;
    newNode->previousScene = previousScene;
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

bool RevisionStack::pop(Scene& previousScene) {
    if (isEmpty()) {
        return false;
    }

    Node* temp = topNode;
    previousScene = temp->previousScene;
    topNode = temp->next;
    delete temp;
    count--;
    return true;
}

bool RevisionStack::peek(Scene& previousScene) const {
    if (isEmpty()) {
        return false;
    }

    previousScene = topNode->previousScene;
    return true;
}


bool RevisionStack::isEmpty() const {
    return topNode == nullptr;
}


std::size_t RevisionStack::size() const {
    return count;
}
void RevisionStack::displayHistory() const {
    if (isEmpty()) {
        std::cout << "No revisions stored.\n";
        return;
    }

    std::cout << "Revision history (newest first) - " << count << " revision(s):\n";

    std::size_t number = count;
    Node* current = topNode;
    while (current != nullptr) {
        const Scene& s = current->previousScene;
        std::cout << " Revision " << number;
        if (current == topNode) {
            std::cout << " (TOP)";
        }
        std::cout << "\n"
                  << "    Scene ID    : " << s.id << "\n"
                  << "    Title       : " << s.title << "\n"
                  << "    Location    : " << s.location << "\n"
                  << "    Cast        : " << s.cast << "\n"
                  << "    Description : " << s.description << "\n"
                  << "    Duration    : " << s.duration << " minutes\n"
                  << "    Status      : " << statusToText(s.status) << "\n";
        current = current->next;
        number--;
    }
}
void RevisionStack::removeById(int sceneId) {
    // 1) remove matching nodes at the top
    while (topNode != nullptr && topNode->previousScene.id == sceneId) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
        count--;
    }
    Node* current = topNode;
    while (current != nullptr && current->next != nullptr) {
        if (current->next->previousScene.id == sceneId) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
            count--;
        }
        else {
            current = current->next;
        }
    }
}
