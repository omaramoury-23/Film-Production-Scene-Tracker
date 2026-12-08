#include <iostream>
#include <limits>
#include "FilmManager.h"

using namespace std;

int main(){
    FilmManager manager;
int choice = -1;
do {
cout << "-----------------------------" << endl ;
cout << " Film Production Scene Tracker " << endl ;
cout << "-----------------------------" << endl ;
cout << " 1- Add scene " << endl ;
cout << " 2- Edit scene " << endl ;
cout << " 3- Delete scene " << endl ;
cout << " 4- Search scene " << endl ;
cout << " 5- Display all scenes " << endl ;
cout << " 6- Schedule scene " << endl ;
cout << " 7- View filming queue " << endl ;
cout << " 8- Film next scene " << endl ;
cout << " 9- View revision history " << endl ;
cout << " 10- Undo last revision " << endl ;
cout << " 11- Sort scenes by duration " << endl ;
cout << " 12- Disply scenes by ID " << endl ;
cout << " 13- Disply BST Traversals " << endl ;
cout << " 14- Disply statistics " << endl ;
cout << " 0. Exit " << endl ;
cout << " ----------------------------- " << endl ;
cout << " Enter your choice: " << endl ;

if (!(cin>>choice)){
cout<< " Invalid input. Enter a number. " << endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),);
continue;
}

switch (choice){
case 1: manager.addScene();break;
case 2: manager.editScene();break;
case 3: manager.deleteScene();break;
case 4: manager.searchScene();break;
case 5: manager.displayAllScenes();break;
case 6: manager.scheduleScene();break;
case 7: manager.viewFilmingQueue();break;
case 8: manager.filmNextQueue();break;
case 9: manager.viewRevisionHistory();break;
case 10: manager.undoLastRevision();break;
case 11: manager.sortScenesByDuration();break;
case 12: manager.displayScenesById();break;
case 13: manager.displayBSTTraversals();break;
case 14: manager.displayStatistics();break;
case 0: cout<<"Exiting application.";break;
default: cout<<"Inavalid menu choice.";break;
}

} while (choice != 0);

return 0;
