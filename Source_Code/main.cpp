
#include <iostream>
#include <limits>
#include "FilmManager.h"

using namespace std;

int main() {
    FilmManager manager;
    int choice = -1;

    do {
        cout << "\n-----------------------------\n";
        cout << " Film Production Scene Tracker\n";
        cout << "-----------------------------\n";
        cout << " 1- Add scene\n";
        cout << " 2- Edit scene\n";
        cout << " 3- Delete scene\n";
        cout << " 4- Search scene\n";
        cout << " 5- Display all scenes\n";
        cout << " 6- Schedule scene\n";
        cout << " 7- View filming queue\n";
        cout << " 8- Film next scene\n";
        cout << " 9- View revision history\n";
        cout << " 10- Undo last revision\n";
        cout << " 11- Sort scenes by duration\n";
        cout << " 12- Display scenes by ID\n";
        cout << " 13- Display BST traversals\n";
        cout << " 14- Display statistics\n";
        cout << " 0- Exit\n";
        cout << "-----------------------------\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1: manager.addScene(); break;
        case 2: manager.editScene(); break;
        case 3: manager.deleteScene(); break;
        case 4: manager.searchScene(); break;
        case 5: manager.displayAllScenes(); break;
        case 6: manager.scheduleScene(); break;
        case 7: manager.viewFilmingQueue(); break;
        case 8: manager.filmNextScene(); break;
        case 9: manager.viewRevisionHistory(); break;
        case 10: manager.undoLastRevision(); break;
        case 11: manager.sortScenesByDuration(); break;
        case 12: manager.displayScenesById(); break;
        case 13: manager.displayBSTTraversals(); break;
        case 14: manager.displayStatistics(); break;
        case 0: cout << "Exiting application.\n"; break;
        default: cout << "Invalid menu choice.\n"; break;
        }

    } while (choice != 0);

    return 0;
}
