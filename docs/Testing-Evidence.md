# Testing evidence
## CS212 Project 139 · Film Production Scene Tracker

### Recorded run

- Source revision: `eb6c9687f77fd402926983943cf6e6934f24b3cb` on `main`.
- Run date: December 11, 2026, Cairo time.
- Environment: Windows x64, Visual Studio 2026 Insiders, MSVC 14.52 toolset, command-line `/std:c++17`.
- Visual Studio solution: Debug x64 built successfully using the checked-in C++20 configuration. The same console input produced identical output and exit code 0.
- Evidence: [module output](evidence/module-output.txt), [console input](evidence/smoke-input.txt), [console output](evidence/smoke-output.txt).
- Build from the repository root with `cl /nologo /EHsc /std:c++17 Source_Code\*.cpp /Fe:scene-tracker.exe`. In the Developer Command Prompt, run `scene-tracker.exe < "path-to-smoke-input.txt"` with the supplied input. Follow the README's module test pattern to rebuild each suite separately.

| Module | Passed | Failed | Process exit |
| --- | ---: | ---: | ---: |
| Linked list | 38 | 0 | 0 |
| Revision stack | 18 | 0 | 0 |
| Filming queue | 42 | 0 | 0 |
| BST | 17 | 0 | 0 |
| Statistics | 7 | 0 | 0 |
| **Total reported checks** | **122** | **0** | |

Some test programs also print displays for visual inspection outside their reported check counts.

| ID | Scenario / console input sequence | Expected result | Observed result |
| --- | --- | --- | --- |
| CLI-01 | Enter `bad` and `99`, then list, film, and undo on empty state | Reject both choices, show the appropriate empty-state messages, and continue | Matched |
| CLI-02 | Add IDs 20, 10, 30 with durations 12, 4, 8. Retry 20 and attempt ID 40 with zero duration | Three adds succeed. Reject duplicate 20 and zero duration | Matched |
| CLI-03 | Edit 20, open history, search 20 | History shows the earlier version. Search shows the new title and 6-minute duration | Matched |
| CLI-04 | Schedule 20, then 10. Retry 20, view queue, film next | Reject duplicate scheduling, show queue 20 then 10, film 20 | Matched |
| CLI-05 | Undo, search 20, later try to schedule 20 again | Restore original title and 12-minute duration, preserve Filmed status, reject rescheduling | Matched |
| CLI-06 | Show duration sort, ID order, and BST traversals | Duration IDs 10/30/20. Inorder 10/20/30, preorder 20/10/30, postorder 10/30/20 | Matched |
| CLI-07 | Show statistics before deletion | Total 3, pending 1, scheduled 1, filmed 1, 33.33% | Matched |
| CLI-08 | Edit queued scene 10, delete it, inspect queue and revisions, search 10, then show statistics and exit | Queue and revisions empty, search misses 10. Total 2, pending 1, scheduled 0, filmed 1, 50.00%. Exit code 0 | Matched |

### Screenshots from the application run

The screenshots were taken in Windows Console Host and show selected output from the Visual Studio Debug x64 build. The [full console transcript](evidence/smoke-output.txt) includes the repeated menus and prompts.

| Test cases | Screenshot |
| --- | --- |
| CLI-01–02 | [Input validation](evidence/screenshots/input-validation.jpg) |
| CLI-04 | [Queue and filming](evidence/screenshots/queue-and-filming.jpg) |
| CLI-03, CLI-05 | [Edit and undo](evidence/screenshots/edit-and-undo.jpg) |
| CLI-06 | [Sorting and traversals](evidence/screenshots/sorting-and-traversals.jpg) |
| CLI-07–08 | [Deletion and statistics](evidence/screenshots/deletion-and-statistics.jpg) |

### Template for additional evidence

Copy the rows for each additional scenario or screenshot. Record screenshots using their actual filenames and include an output excerpt when a result needs explanation.

| Run date / tester | Source revision | OS / compiler / build mode |
| --- | --- | --- |
| [Fill in] | [Fill in] | [Fill in] |

| Case ID | Setup and exact inputs | Expected result | Actual result | Status (Pass / Fail / Not run) | Screenshot or log |
| --- | --- | --- | --- | --- | --- |
| [Fill in] | [Fill in] | [Fill in] | [Fill in] | Not run | [Attach if captured] |
