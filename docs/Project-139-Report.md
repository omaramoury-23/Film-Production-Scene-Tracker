# Film Production Scene Tracker
## CS212 Data Structures · Project 139

### 1. Cover Page

**University:** Misr University for Science and Technology

**College:** College of Information Technology

**Registered practical section:** Tuesday, 9:00–11:00 a.m.

**Team ID / number:** 139

| Team member | University ID |
| --- | --- |
| Alaa Mohamed Al-Hag Mahmoud Mohamed Mahmoud | 200082149 |
| Basmala Abdelrahman Sobhi Soliman Gaafar | 200071313 |
| Malak Mohamed Adly Fayyad | 200079079 |
| Mostafa Ayman Ibrahim Ali Khairallah | 200066074 |
| Omar Amer Azab Hassan Amer | 200049765 |
| Youssef Osama Ahmed Ahmad Hussein | 200080946 |

**Project URL:** [Film Production Scene Tracker](https://github.com/omaramoury-23/Film-Production-Scene-Tracker)

**C++ source tested:** `eb6c9687f77fd402926983943cf6e6934f24b3cb`

### 2. Problem Definition

A film crew needs to know which scenes are ready to shoot, what is next in the filming queue, and how much work is complete. We built a console tracker that keeps the scene details and production status together. It covers a single session. The current version stores its records in memory and has no persistent storage.

### 3. Project Objectives

We wanted to give the crew a way to create, search, edit, and remove scenes, schedule them in order, undo edits, and see filming progress. We also wanted those actions to work together, so an edited or deleted scene is handled consistently by every structure.

### 4. Data Structures Used

Each scene stores an ID, title, location, cast, description, duration in minutes, and production status.

| Structure | How and why we use it |
| --- | --- |
| Linked list | Owns the scene records. We can add and remove nodes while pointers to the other scene records stay valid. |
| BST | Holds pointers to the records, indexed by ID. It supports direct ID lookup and gives ascending ID order through inorder traversal. |
| Stack | Holds copies of scene details before edits. The newest edit is the first one to undo, so LIFO fits the revision workflow. |
| Queue | Stores scheduled scene IDs. FIFO processes scenes in the same order in which they were scheduled. |

### 5. System Features

Options 1–5 add, edit, delete, search for, and list scenes. Options 6–8 schedule scenes, show the queue, and film the next scene. Options 9–10 show revision history and undo the latest edit. Options 11–13 show duration order, ID order, and BST traversals. Option 14 shows counts and completion. Option 0 exits.

A new scene starts Pending. Scheduling makes it Scheduled and filming makes it Filmed. A typical run is to add two scenes, schedule them, film the first, and check the remaining queue and completion percentage. Another workflow is to edit a scene, film it, then undo the edit. The earlier scene details come back while the Filmed status stays in place.

### 6. Implementation Explanation

`FilmManager` keeps the structures in sync. Adding stores the scene in the list and indexes it in the BST. Editing saves a copy on the stack. Deleting removes the BST pointer before freeing the list record, then clears queue entries and revisions that use the same ID.

#### Code excerpt A. Queue and BST work together

![FilmManager film-next code excerpt](evidence/code/film-next.png)

After dequeuing the next ID, the manager looks it up through the BST and marks the existing scene record Filmed.

#### Code excerpt B. Bubble sort by duration

![Bubble-sort code excerpt](evidence/code/bubble-sort.png)

We chose bubble sort because the adjacent comparisons make the duration ordering easy to explain in the demo. It swaps pointers in a temporary array, so the stored list stays in its original order. The console showed durations of 4, 8, and 12 minutes in that order.

### 7. Testing

The C++17 MSVC command-line build and C++20 Visual Studio Debug x64 build gave the same output with the scripted input. All five module test programs passed their reported checks: 38 for the list, 18 for the stack, 42 for the queue, 17 for the BST, and 7 for statistics. The console run covered all 14 menu options and exited normally. [Testing Evidence](Testing-Evidence.md) includes the test input, transcripts, and detailed results.

| Case and input | Expected result | Actual result | Outcome |
| --- | --- | --- | --- |
| Empty state. List scenes, film next, and undo at startup. | Empty-state messages and safe return to the menu. | All three displayed empty-state messages and the program continued. | Pass |
| Invalid data. Enter `bad` and `99`, retry ID 20, then add with zero duration. | Reject invalid menu entries, duplicate ID, and zero duration. | Each invalid input was rejected. | Pass |
| Single item. In the module tests, delete the only linked-list record and remove the only queue node. | Both structures become empty and support another insertion. | The list size reached zero. Both structures were successfully reused. | Pass |
| Integration. Edit scene 20, schedule 20 then 10, film the next scene, and undo the edit. | Scene 20 films first. Undo restores the original details and preserves Filmed status. | Scene 20 was filmed first. Its original title and 12-minute duration returned with status Filmed. | Pass |
| Sorting and lookup. Show durations, ID order, and tree traversals. | Durations 4, 8, 12 and inorder IDs 10, 20, 30. | Both matched. Preorder was 20, 10, 30 and postorder 10, 30, 20. | Pass |
| Deletion and statistics. Delete queued scene 10 after editing it. | Clear its queue entry and revision. Completion rises from 33.33% to 50.00%. | Queue and revisions were empty. Search missed ID 10 and completion was 50.00%. | Pass |

#### Figure 1.Input validation

![Input validation console output](evidence/screenshots/input-validation.jpg)

The program rejects invalid menu choices, a repeated scene ID, and a duration of zero. (CLI-01–02)

#### Figure 2. Queue and filming

![Queue and filming console output](evidence/screenshots/queue-and-filming.jpg)

We scheduled scene 20 before scene 10. The queue kept that order and filmed scene 20 first. (CLI-04)

#### Figure 3. Edit and undo

![Edit and undo console output](evidence/screenshots/edit-and-undo.jpg)

Undo restores the original title and 12-minute duration while preserving the Filmed status. (CLI-03, CLI-05)

#### Figure 4. Sorting and traversals

![Sorting and traversals console output](evidence/screenshots/sorting-and-traversals.jpg)

The duration list comes out as 4, 8, and 12 minutes. The next three lists show inorder, preorder, and postorder traversal. (CLI-06)

#### Figure 5. Deletion and statistics

![Deletion and statistics console output](evidence/screenshots/deletion-and-statistics.jpg)

Deleting scene 10 clears its queue entry and revision. Completion changes from 33.33% to 50.00%. (CLI-07–08)

### 8. Complexity Analysis

Let *n* be the number of scenes, *q* the queued IDs, *r* the saved revisions, and *h* the current height of the BST. The table counts record and node operations. Copying or printing the text fields adds its own cost.

| Operation | Time | Notes |
| --- | --- | --- |
| Linked-list insert, search, delete, or full display | O(n) | Insert checks for duplicates and walks to the tail. Size is O(1). |
| BST search, insert, or remove | O(h) | O(log n) for a tree of logarithmic height and O(n) when skewed. |
| BST traversals or display by ID | O(n) | Recursive traversal uses O(h) stack space. |
| Revision push, pop, or peek | O(1) | History display and removal by ID are O(r). |
| Queue enqueue | O(q) | Enqueue checks for duplicates. |
| Queue front or dequeue | O(1) | Membership, display, and removal by ID are O(q). |
| Add / delete through the manager | O(n + h) / O(n + h + q + r) | Includes coordination across structures. |
| Schedule / film next | O(h + q) / O(h) | Scheduling checks membership. Filming dequeues and looks up the ID. |
| Duration sort | O(n²) | Bubble sort uses fixed passes and a temporary O(n) pointer array. |
| Statistics | O(n) | The manager builds an O(n) pointer array. Completion is filmed ÷ total × 100, or 0% when empty. |

### 9. Team Contributions

| Team member and university ID | Practical section | Contribution |
| --- | --- | --- |
| Alaa Mohamed Al-Hag Mahmoud Mohamed Mahmoud (200082149) | Tuesday, 9:00–11:00 a.m. | Linked list that stores and manages the original scene records. |
| Basmala Abdelrahman Sobhi Soliman Gaafar (200071313) | Tuesday, 9:00–11:00 a.m. | Filming queue, including FIFO processing and removal by scene ID. |
| Malak Mohamed Adly Fayyad (200079079) | Tuesday, 9:00–11:00 a.m. | BST lookup, insertion, removal, and traversals. |
| Mostafa Ayman Ibrahim Ali Khairallah (200066074) | Tuesday, 9:00–11:00 a.m. | Bubble sort by duration and production statistics. |
| Omar Amer Azab Hassan Amer (200049765) | Tuesday, 9:00–11:00 a.m. | Shared scene record, menu, and FilmManager integration. |
| Youssef Osama Ahmed Ahmad Hussein (200080946) | Tuesday, 9:00–11:00 a.m. | Revision stack, history display, and snapshots used by undo. |

The module assignments are recorded in our [shared interface agreement](https://github.com/omaramoury-23/Film-Production-Scene-Tracker/blob/main/INTERFACES.md).

### 10. Conclusion

The tracker supports the workflow we set out to build, from adding scenes through scheduling, filming, undoing edits, and checking progress. The tests showed that the list, BST, queue, and stack work together on the recorded cases. The current version loses its records when the program exits, and the unbalanced BST can slow down when IDs arrive in order. Saving records to a file and using a balanced index would be possible improvements.

We used AI assistance to organize and edit the submission documents and assemble the evidence. The report describes the team's existing C++ implementation and recorded test runs.
