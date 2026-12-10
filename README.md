# Film Production Scene Tracker

CS212 Data Structures · Project 139

A C++ console application for recording film scenes, managing the filming order, tracking revisions, and reporting production progress. Scene data lives in memory for the current run.

## Build and run

### Visual Studio

Install Visual Studio 2026 with **Desktop development with C++**, the **v145** toolset, and a Windows SDK. Open `FilmProductionSceneTracker.slnx`, choose **Debug | x64**, build the solution, and use **Debug → Start Without Debugging**. The checked-in project selects C++20.

### MSVC command line

From an **x64 Native Tools Command Prompt for Visual Studio**, change to the repository root and run:

```bat
cl /nologo /EHsc /std:c++17 Source_Code\*.cpp /Fe:scene-tracker.exe
scene-tracker.exe
```

The command-line build also works in C++17 mode with the MSVC toolset tested for this submission. Compile only the application files for this executable.

## Console workflow

| Options | Action |
| --- | --- |
| 1–5 | Add, edit, delete, search by ID, or list scenes. Add requires a positive unique ID and positive duration in minutes. |
| 6–8 | Schedule a scene, view the FIFO queue, or film the next queued scene. |
| 9–10 | View saved revisions newest first and undo the latest edit. Undo restores descriptive fields and duration and preserves the current production status. |
| 11–13 | Display scenes by ascending duration, display by ascending ID, or show inorder, preorder, and postorder BST traversals. |
| 14 | Show total, pending, scheduled, and filmed counts, plus completion percentage. |
| 0 | Exit. |

Try adding two scenes, scheduling them in either order, then filming one. Use option 14 to see the change in status counts.

## Implementation and team responsibilities

The [team interface agreement](INTERFACES.md) records the module assignments below.

| Member | Assigned contribution |
| --- | --- |
| Omar | Shared scene model, console menu, and system integration through `FilmManager`. |
| Alaa | Singly linked list that owns the canonical scene records. |
| Youssef | LIFO revision stack that stores scene snapshots for undo. |
| Basmala | FIFO filming queue that stores scheduled scene IDs. |
| Malak | Binary search tree that indexes the list's scenes by ID and supports three traversals. |
| Mostafa | Bubble sort by duration and production statistics. |

The duration sort rearranges a temporary array of scene pointers. The application calculates completion as filmed scenes divided by total scenes, with 0% for an empty tracker.

## Module tests

The test programs have separate entry points. Build each with its corresponding implementation and include `Source_Code` on the header search path. For example, from the same developer command prompt:

```bat
cl /nologo /EHsc /std:c++17 /I Source_Code test\TestLinkedList.cpp Source_Code\LinkedList.cpp /Fe:TestLinkedList.exe
TestLinkedList.exe
```

Other test/implementation pairs are `TestStack.cpp` / `Stack.cpp`, `TestQueue.cpp` / `Queue.cpp`, `TestBST.cpp` / `BST.cpp`, and `Teststatistics.cpp` / `Statistics.cpp`. Test sources are in `test`; implementations are in `Source_Code`. Menu option 11 exercises duration sorting through the application.
