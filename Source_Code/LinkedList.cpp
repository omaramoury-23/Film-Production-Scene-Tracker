#include "LinkedList.h"
#include <iostream>
#include <string>

using namespace std;
static string statusToText(SceneStatus status)
{
    if (status == SceneStatus::Pending)
    {
        return "Pending";
    }
    else if (status == SceneStatus::Scheduled)
    {
        return "Scheduled";
    }
    else
    {
        return "Filmed";
    }
}
static bool isSceneValid(const Scene& scene)
{
    if (scene.id <= 0)
    {
        return false;
    }
    if (scene.duration <= 0)
    {
        return false;
    }
    return true;
}
SceneList::SceneList()
{
    head = NULL;
    count = 0;
}
SceneList::~SceneList()
{
    Node* current = head;
    while (current != NULL)
    {
        Node* nextNode = current->next; 
        delete current;
        current = nextNode;
    }
    head = NULL;
    count = 0;
}
Scene* SceneList::searchScene(int sceneId)
{
    Node* current = head;
    while (current != NULL)
    {
        if (current->data.id == sceneId)
        {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}
const Scene* SceneList::searchScene(int sceneId) const
{
    const Node* current = head;
    while (current != NULL)
    {
        if (current->data.id == sceneId)
        {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}
bool SceneList::insertScene(const Scene& scene)
{
    if (!isSceneValid(scene))
    {
        return false;
    }

    if (searchScene(scene.id) != NULL)
    {
        return false;
    }
    Node* newNode = new Node;
    newNode->data = scene;
    newNode->next = NULL;
    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* last = head;
        while (last->next != NULL)
        {
            last = last->next;
        }
        last->next = newNode;
    }
    count = count + 1;
    return true;
}
bool SceneList::deleteScene(int sceneId)
{
    if (head == NULL)
    {
        return false;
    }
    if (head->data.id == sceneId)
    {
        Node* temp = head;
        head = head->next; 
        delete temp;
        count = count - 1;
        return true;
    }
    Node* previous = head;
    Node* current = head->next;
    while (current != NULL)
    {
        if (current->data.id == sceneId)
        {
            previous->next = current->next; 
            delete current;
            count = count - 1;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}
void SceneList::displayAllScenes() const
{
    if (head == NULL)
    {
        cout << "No scenes found." << endl;
        return;
    }
    const Node* current = head;
    while (current != NULL)
    {
        cout << "-----------------------------" << endl;
        cout << "ID          : " << current->data.id << endl;
        cout << "Title       : " << current->data.title << endl;
        cout << "Location    : " << current->data.location << endl;
        cout << "Cast        : " << current->data.cast << endl;
        cout << "Description : " << current->data.description << endl;
        cout << "Duration    : " << current->data.duration << " minutes" << endl;
        cout << "Status      : " << statusToText(current->data.status) << endl;
        current = current->next;
    }
    cout << "-----------------------------" << endl;
}
bool SceneList::isEmpty() const
{
    return (head == NULL);
}

void SceneList::collectPointers(Scene* output[]) const {
    Node* current = head;
    std::size_t i = 0;

    while (current != nullptr) {
        output[i] = &current->data;
        ++i;
        current = current->next;
    }
}

std::size_t SceneList::size() const
{
    return count;
}
