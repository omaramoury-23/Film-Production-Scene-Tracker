# Film Production Scene Tracker
## CS212 Data Structures · Project 139

**Team:** Omar, Alaa, Youssef, Basmala, Malak, and Mostafa

**Repository:** [Film Production Scene Tracker](https://github.com/omaramoury-23/Film-Production-Scene-Tracker)

**Source reviewed:** `main` at `eb6c9687f77fd402926983943cf6e6934f24b3cb`

### 1. Objective

The tracker gives a film crew a console workflow for maintaining scene records, scheduling shoots, and monitoring progress. Each scene has an ID, title, location, cast, description, duration in minutes, and production status. A new scene is Pending, scheduling makes it Scheduled, and filming the next queued scene makes it Filmed. Records are held in memory for the current session.

### 2. Design and ownership

| Component | Responsibility | Team assignment |
| --- | --- | --- |
| `Scene`, `FilmManager`, and `main` | Shared record, coordination between modules, and console menu | Omar |
| `SceneList` | Owns scene records in a singly linked list | Alaa |
| `RevisionStack` | Copies earlier scene records and serves edits in last-in, first-out order | Youssef |
| `FilmingQueue` | Holds scene IDs in first-in, first-out order | Basmala |
| `SceneBST` | Holds non-owning pointers to list records and indexes them by ID | Malak |
| `Sorting` and `Statistics` | Orders a temporary array of pointers by duration and summarizes production progress | Mostafa |

Assignments are recorded in the repository's [shared interface agreement](https://github.com/omaramoury-23/Film-Production-Scene-Tracker/blob/eb6c9687f77fd402926983943cf6e6934f24b3cb/INTERFACES.md).

A successful add creates a list entry and indexes it in the BST. A successful edit stores a snapshot before updating the original list record. Undo restores the snapshot's title, location, cast, description, and duration while preserving the active production status. Deletion removes the BST reference before freeing the list record and clears matching queue entries and revisions. Duration sorting leaves the owning list in its original order. The BST's inorder traversal displays IDs in ascending order.

### 3. Complexity

Let *n* be the number of scenes, *q* the queued IDs, *r* the saved revisions, and *h* the current height of the BST. Bounds count record and node operations and exclude the cost of copying/printing individual strings.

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

### 4. Verification

The application compiled under Windows x64 with MSVC in C++17 mode. The checked-in Visual Studio solution also built in Debug x64 in C++20 mode and produced identical console output on the same input. Five existing module executables reported 122 passing checks and zero failed checks (Linked List 38, Stack 18, Queue 42, BST 17, Statistics 7). A scripted console run exercised all 14 operations and normal exit. It confirmed FIFO order, edit/undo across a status change, deletion cleanup, sorting, traversals, and statistics on the sample data. In that run the tracker counted three scenes, one in each state, and displayed 33.33% completion. After deletion of the scheduled scene it reported two scenes and 50.00% completion.

See [Testing Evidence](Testing-Evidence.md) for test cases, observed results, and reproducible input. The integrated run covers duration sorting. The repository has no standalone sorting test.

### 5. Console screenshots

The screenshots show selected output from a fresh run of the unchanged C++20 Visual Studio executable with the supplied test input. A read-only viewer displayed the application output with repeated menus and prompts omitted. The testing evidence includes the complete console transcript.

#### Figure 1. Input validation

![Input validation console output](evidence/screenshots/input-validation.jpg)

Invalid menu choices, a duplicate scene ID, and zero duration are rejected. (CLI-01–02)

#### Figure 2. Queue and filming

![Queue and filming console output](evidence/screenshots/queue-and-filming.jpg)

The queue lists 20 before 10, and the next filming action selects 20. (CLI-04)

#### Figure 3. Edit and undo

![Edit and undo console output](evidence/screenshots/edit-and-undo.jpg)

Undo restores the original title and 12-minute duration while preserving the Filmed status. (CLI-03, CLI-05)

#### Figure 4. Sorting and traversals

![Sorting and traversals console output](evidence/screenshots/sorting-and-traversals.jpg)

Duration sorts to 4, 8, and 12 minutes, followed by the three BST traversal orders. (CLI-06)

#### Figure 5. Deletion and statistics

![Deletion and statistics console output](evidence/screenshots/deletion-and-statistics.jpg)

Deleting scene 10 clears its queue entry and revision. Completion changes from 33.33% to 50.00%. (CLI-07–08)

### 6. Submission review

The original instructor brief and portal instructions were unavailable during preparation. The repository's interface agreement documents the team's development rules. Confirm the required report format, file naming, screenshots, any presentation requirement, and the language standard against the official instructions. The checked-in Visual Studio project specifies C++20 and v145. Complete the full names and university IDs in each student's local draft before any upload. The deadline supplied for this preparation is Sunday, December 13, 2026, at 5:00 PM Cairo time.
