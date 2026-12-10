#include "FilmManager.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;


void FilmManager::addScene() {
    cout << "\n===== Add New Scene =====\n";

    Scene scene;

    cout << "Enter Scene ID: ";
    if (!(cin >> scene.id)) {
        cout << "Invalid Scene ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (scene.id <= 0 || scenes.searchScene(scene.id) != nullptr) {
        cout << "Invalid or duplicate Scene ID.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Title: ";
    getline(cin, scene.title);

    cout << "Enter Location: ";
    getline(cin, scene.location);

    cout << "Enter Cast: ";
    getline(cin, scene.cast);

    cout << "Enter Description: ";
    getline(cin, scene.description);

    cout << "Enter Duration (minutes): ";
    if (!(cin >> scene.duration)) {
        cout << "Invalid duration.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (scene.duration <= 0) {
        cout << "Duration must be positive.\n";
        return;
    }

    scene.status = SceneStatus::Pending;

    if (!scenes.insertScene(scene)) {
        cout << "Failed to add scene.\n";
        return;
    }

    Scene* storedScene = scenes.searchScene(scene.id);

    if (storedScene == nullptr || !sceneIndex.insert(storedScene)) {
        scenes.deleteScene(scene.id);
        cout << "Failed to index scene.\n";
        return;
    }

    cout << "\nScene added successfully!\n";
}



void FilmManager::editScene() {
    cout << "\n===== Edit Scene =====\n";

    int id;
    cout << "Enter Scene ID: ";

    if (!(cin >> id)) {
        cout << "Invalid Scene ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Scene* scene = sceneIndex.search(id);

    if (scene == nullptr) {
        cout << "Scene not found.\n";
        return;
    }

    Scene updated = *scene;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Title: ";
    getline(cin, updated.title);

    cout << "Enter New Location: ";
    getline(cin, updated.location);

    cout << "Enter New Cast: ";
    getline(cin, updated.cast);

    cout << "Enter New Description: ";
    getline(cin, updated.description);

    cout << "Enter New Duration (minutes): ";

    if (!(cin >> updated.duration)) {
        cout << "Invalid duration.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (updated.duration <= 0) {
        cout << "Duration must be positive.\n";
        return;
    }

    revisionHistory.push(*scene);

    *scene = updated;

    cout << "\nScene updated successfully!\n";
}



void FilmManager::deleteScene() {
    cout << "\n===== Delete Scene =====\n";

    int id;
    cout << "Enter Scene ID: ";

    if (!(cin >> id)) {
        cout << "Invalid Scene ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (id <= 0) {
        cout << "Scene ID must be positive.\n";
        return;
    }

    if (sceneIndex.search(id) == nullptr) {
        cout << "Scene not found.\n";
        return;
    }

    
    if (!sceneIndex.remove(id)) {
        cout << "Failed to remove scene from BST.\n";
        return;
    }

   
    scenes.deleteScene(id);

    
    filmingQueue.removeById(id);
    revisionHistory.removeById(id);

    cout << "\nScene deleted successfully!\n";
}



void FilmManager::searchScene() {
    cout << "\n===== Search Scene =====\n";

    int id;
    cout << "Enter Scene ID: ";

    if (!(cin >> id)) {
        cout << "Invalid Scene ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Scene* scene = sceneIndex.search(id);

    if (scene == nullptr) {
        cout << "Scene not found.\n";
        return;
    }

    cout << "\nScene ID: " << scene->id << '\n';
    cout << "Title: " << scene->title << '\n';
    cout << "Location: " << scene->location << '\n';
    cout << "Cast: " << scene->cast << '\n';
    cout << "Description: " << scene->description << '\n';
    cout << "Duration: " << scene->duration << " minutes\n";

    cout << "Status: ";
    switch (scene->status) {
    case SceneStatus::Pending:
        cout << "Pending\n";
        break;
    case SceneStatus::Scheduled:
        cout << "Scheduled\n";
        break;
    case SceneStatus::Filmed:
        cout << "Filmed\n";
        break;
    }
}



void FilmManager::displayAllScenes() {
    cout << "\n===== All Scenes =====\n";
    scenes.displayAllScenes();
}


void FilmManager::scheduleScene() {
    cout << "\n===== Schedule Scene =====\n";

    int id;
    cout << "Enter Scene ID: ";

    if (!(cin >> id)) {
        cout << "Invalid Scene ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Scene* scene = sceneIndex.search(id);

    if (scene == nullptr) {
        cout << "Scene not found.\n";
        return;
    }

    if (scene->status == SceneStatus::Filmed) {
        cout << "Scene has already been filmed.\n";
        return;
    }

    if (scene->status == SceneStatus::Scheduled ||
        filmingQueue.contains(id)) {
        cout << "Scene is already scheduled.\n";
        return;
    }

    if (!filmingQueue.enqueue(id)) {
        cout << "Failed to schedule scene.\n";
        return;
    }

    scene->status = SceneStatus::Scheduled;

    cout << "\nScene scheduled successfully!\n";
}


void FilmManager::viewFilmingQueue() {
    cout << "\n===== Filming Queue =====\n";

    if (filmingQueue.isEmpty()) {
        cout << "No scenes are scheduled.\n";
        return;
    }

    filmingQueue.displayQueue();
}


void FilmManager::filmNextScene() {
    cout << "\n===== Film Next Scene =====\n";

    int id;

    if (filmingQueue.isEmpty()) {
        cout << "No scenes are scheduled.\n";
        return;
    }

    if (!filmingQueue.dequeue(id)) {
        cout << "Failed to get next scene.\n";
        return;
    }

    Scene* scene = sceneIndex.search(id);

    if (scene == nullptr) {
        cout << "Scene not found. Removed invalid queue entry.\n";
        return;
    }

    scene->status = SceneStatus::Filmed;

    cout << "Scene " << id << " filmed successfully!\n";
    cout << "Title: " << scene->title << '\n';
}
void FilmManager::viewRevisionHistory() {
    cout << "\n===== Revision History =====\n";

    if (revisionHistory.isEmpty()) {
        cout << "No revisions available.\n";
        return;
    }

    revisionHistory.displayHistory();
}

void FilmManager::undoLastRevision() {
    cout << "\n===== Undo Last Revision =====\n";

    Scene previousScene;

    if (revisionHistory.isEmpty()) {
        cout << "No revisions to undo.\n";
        return;
    }

    if (!revisionHistory.pop(previousScene)) {
        cout << "Failed to undo revision.\n";
        return;
    }

    Scene* scene = sceneIndex.search(previousScene.id);

    if (scene == nullptr) {
        cout << "Scene no longer exists.\n";
        return;
    }
scene->title = previousScene.title;
    scene->location = previousScene.location;
    scene->cast = previousScene.cast;
    scene->description = previousScene.description;
    scene->duration = previousScene.duration;

    cout << "Last revision undone successfully!\n";
    cout << "Restored Scene ID: " << scene->id << '\n';
}

void FilmManager::sortScenesByDuration() {
    cout << "\n===== Scenes Sorted by Duration =====\n";

    if (scenes.isEmpty()) {
        cout << "No scenes found.\n";
        return;
    }

    size_t count = scenes.size();
    Scene** sceneArray = new Scene*[count];

    scenes.collectPointers(sceneArray);
    Sorting::bubbleSortByDuration(sceneArray, count);

    for (size_t i = 0; i < count; ++i) {
        cout << "Scene ID: " << sceneArray[i]->id
             << " | Title: " << sceneArray[i]->title
             << " | Duration: " << sceneArray[i]->duration
             << " minutes\n";
    }

    delete[] sceneArray;
}


void FilmManager::displayScenesById() {
    cout << "\n===== Scenes Sorted by ID =====\n";

    if (sceneIndex.isEmpty()) {
        cout << "No scenes found.\n";
        return;
    }

    sceneIndex.inorder();
}

void FilmManager::displayBSTTraversals() {
    cout << "\n===== BST Traversals =====\n";

    if (sceneIndex.isEmpty()) {
        cout << "No scenes found.\n";
        return;
    }

    cout << "\nInorder Traversal:\n";
    sceneIndex.inorder();

    cout << "\nPreorder Traversal:\n";
    sceneIndex.preorder();

    cout << "\nPostorder Traversal:\n";
    sceneIndex.postorder();
}

void FilmManager::displayStatistics() {
    cout << "\n===== Production Statistics =====\n";

    size_t count = scenes.size();

    if (count == 0) {
        ProductionStats stats =
            Statistics::calculate(nullptr, 0);

        Statistics::displayStatistics(stats);
        return;
    }

    Scene** sceneArray = new Scene*[count];

    scenes.collectPointers(sceneArray);

    ProductionStats stats =
        Statistics::calculate(sceneArray, count);

    Statistics::displayStatistics(stats);

    delete[] sceneArray;
}
