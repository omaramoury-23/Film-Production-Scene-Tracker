# Film Production Scene Tracker 

CS212 Data Structures · Project 139

We built this C++ console app to keep track of film scenes from the first entry to the day they’re filmed. You can update a scene, put it on the filming schedule, undo an edit, and see how much of the shoot is complete. The scene list starts fresh each time you run the program.

## Build and run

### Visual Studio

Install Visual Studio 2026 with **Desktop development with C++**, the **v145** toolset, and a Windows SDK. Open `FilmProductionSceneTracker.slnx`, choose **Debug | x64**, build the solution, and use **Debug → Start Without Debugging**. The checked-in project selects C++20.

### MSVC command line

From an **x64 Native Tools Command Prompt for Visual Studio**, change to the repository root and run:

```bat
cl /nologo /EHsc /std:c++17 Source_Code\*.cpp /Fe:scene-tracker.exe
scene-tracker.exe
```

We tested this command with MSVC in C++17 mode. The wildcard picks up the application files in `Source_Code`.

## Console workflow

| Options | Action |
| --- | --- |
| 1–5 | Add, edit, delete, search by ID, or list scenes. Add requires a positive unique ID and positive duration in minutes. |
| 6–8 | Schedule a scene, view the FIFO queue, or film the next queued scene. |
| 9–10 | View saved revisions newest first and undo the latest edit. Undo restores descriptive fields and duration and preserves the current production status. |
| 11–13 | Display scenes by ascending duration, display by ascending ID, or show inorder, preorder, and postorder BST traversals. |
| 14 | Show total, pending, scheduled, and filmed counts, plus completion percentage. |
| 0 | Exit. |

To try the main workflow, add two scenes, schedule both, and film the first one in the queue. Option 14 should then show one scene as Filmed and the other as Scheduled.

## How we split the work

We agreed on a shared scene record first so each module could work with the same data. Our [interface agreement](INTERFACES.md) lists who took each part.

| Member | Part of the project |
| --- | --- |
| Omar | Shared scene model, console menu, and system integration through `FilmManager`. |
| Alaa | Singly linked list that stores the scene records. |
| Youssef | LIFO revision stack that stores scene snapshots for undo. |
| Basmala | FIFO filming queue that stores scheduled scene IDs. |
| Malak | Binary search tree that indexes the list's scenes by ID and supports three traversals. |
| Mostafa | Bubble sort by duration and production statistics. |

We sort a temporary array of pointers when showing scenes by duration, so the main list stays in its original order. The progress screen shows the percentage of scenes filmed, or 0% if the list is empty.

## Module tests

Each module test builds into its own executable. From the same developer command prompt, compile the test with the matching `.cpp` file and add `Source_Code` to the include path. Here’s the linked list example.

```bat
cl /nologo /EHsc /std:c++17 /I Source_Code test\TestLinkedList.cpp Source_Code\LinkedList.cpp /Fe:TestLinkedList.exe
TestLinkedList.exe
```

Other test/implementation pairs are `TestStack.cpp` / `Stack.cpp`, `TestQueue.cpp` / `Queue.cpp`, `TestBST.cpp` / `BST.cpp`, and `Teststatistics.cpp` / `Statistics.cpp`. Test sources are in `test`; implementations are in `Source_Code`. Menu option 11 exercises duration sorting through the application.
