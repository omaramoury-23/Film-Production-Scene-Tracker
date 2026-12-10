# Film Production Scene Tracker
## CS212 Data Structures · Project 139

**Team:** Omar, Alaa, Youssef, Basmala, Malak, and Mostafa

**Repository:** [Film Production Scene Tracker](https://github.com/omaramoury-23/Film-Production-Scene-Tracker)

**Source reviewed:** `main` at `eb6c9687f77fd402926983943cf6e6934f24b3cb`

### 1. What we built

We built a console app that lets a film crew keep its scene details and filming schedule in one place. Each scene has an ID, title, location, cast, description, duration in minutes, and status. Scenes start as Pending. Adding one to the queue makes it Scheduled, and filming it changes the status to Filmed. The records are kept in memory for the current run.

### 2. How we organized the code

| Component | Responsibility | Team assignment |
| --- | --- | --- |
| `Scene`, `FilmManager`, and `main` | Shared record, coordination between modules, and console menu | Omar |
| `SceneList` | Owns scene records in a singly linked list | Alaa |
| `RevisionStack` | Copies earlier scene records and serves edits in last-in, first-out order | Youssef |
| `FilmingQueue` | Holds scene IDs in first-in, first-out order | Basmala |
| `SceneBST` | Holds non-owning pointers to list records and indexes them by ID | Malak |
| `Sorting` and `Statistics` | Orders a temporary array of pointers by duration and summarizes production progress | Mostafa |

We used a [shared interface agreement](https://github.com/omaramoury-23/Film-Production-Scene-Tracker/blob/eb6c9687f77fd402926983943cf6e6934f24b3cb/INTERFACES.md) to agree on the scene fields and divide the modules.

The linked list stores the scene itself. The BST points to that same record so we can find it by ID. When a scene is edited, we put a copy of its old details on the stack. Undo restores the title, location, cast, description, and duration from that copy. If the scene was filmed after the edit, it stays Filmed.

Deleting a scene removes its BST entry before freeing the list record, then clears any queue entries and revisions for that ID. To show scenes by duration, we sort a temporary array of pointers. To show them by ID, we use the BST’s inorder traversal.

### 3. Complexity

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

### 4. How we tested it

For the submission, we checked two builds on Windows x64. The MSVC command-line build used C++17 and Visual Studio Debug x64 used C++20. Both gave the same output when fed the same test input.

All five module test programs passed their reported checks: 38 for the linked list, 18 for the stack, 42 for the queue, 17 for the BST, and 7 for statistics. That’s 122 passing checks in total. The console test also went through all 14 menu operations and exited normally. One useful case was editing scene 20, filming it, and then undoing the edit. Its original details came back and its status stayed Filmed. We also checked the order of the queue, the sort and traversal results, and what happens to the queue and revision history after a scene is deleted.

The duration sort was tested through option 11 in the console. [Testing Evidence](Testing-Evidence.md) has the test input, expected results, and full logs.

### 5. Console screenshots

We used the Visual Studio Debug x64 build for these Windows console screenshots. Each image shows the part of the run relevant to the test. The full console log includes all the menus and prompts.

#### Figure 1. Input validation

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

### 6. Before submission

We still need to check the instructor’s instructions for the file names, report format, screenshots, presentation, and C++ standard. Our Visual Studio project uses C++20 and v145. Each team member also needs to fill in their full name and university ID in their own submission file. The deadline we’re working toward is Sunday, December 13, 2026, at 5:00 PM Cairo time.
