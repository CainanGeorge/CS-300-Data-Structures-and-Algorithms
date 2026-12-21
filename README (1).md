# CS 300: Data Structures and Algorithms

**Cainan George** · Southern New Hampshire University

This repository holds two pieces of my work from CS 300:

| File | What it is |
| --- | --- |
| `CS 300 Project One Runtime Analysis.docx` | Project One: runtime and memory analysis of a vector, a hash table, and a binary search tree, with my recommendation |
| `ProjectTwo.cpp` | Project Two: a working C++ advising program that loads course data and prints the courses in alphanumeric order |

## Running Project Two

Compile `ProjectTwo.cpp` with any C++11 compiler and run it. Choose option 1 and enter the name of the course file (`CS 300 ABCU_Advising_Program_Input.csv`). Option 2 prints the sorted course list, option 3 looks up one course and its prerequisites, and option 9 exits.

## Reflection

**What was the problem you were solving in the projects for this course?**

The academic advisors at ABC University needed a tool to help them when they meet with students. They wanted two things: a list of every Computer Science course in alphanumeric order, and a way to look up one course and see its title and prerequisites. The course data comes from a CSV file where each line has a course number, a title, and zero or more prerequisites. Project One was planning. I wrote pseudocode for three possible data structures and analyzed which one fit best. In Project Two I built the actual program.

**How did you approach the problem? Consider why data structures are important to understand.**

I started by writing the same program three times in pseudocode, once each for a vector, a hash table, and a binary search tree. Then I worked out the cost of every line to compare their Big O runtimes. That comparison is where data structures really clicked for me. All three could technically do the job, but each one is good at different things. The vector is simple, but it has to search every course to find one. The hash table finds a course almost instantly, but it has no order, so printing a sorted list means sorting every time. The binary search tree keeps everything in order as it's inserted, so an in-order traversal prints the sorted list for free, and lookups are still fast. Since the advisors' two requirements were sorting and searching, I picked the tree. Without understanding how each structure works, I would have just grabbed a vector and sorted it, which works but doesn't scale as well.

**How did you overcome any roadblocks you encountered while going through the activities or project?**

The hardest parts were the edge cases. In the linked list and binary search tree labs, removing a node broke things whenever it was the head, the tail, or a node with two children. I got past that by drawing out the pointers before and after each change and by testing each case separately instead of just trying the happy path. In Project Two, the input file caused surprises. Some lines ended with empty fields like `,,`, and files saved on Windows leave a hidden `\r` at the end of each line. Trimming every field and skipping empty ones fixed both. I also noticed the sample output listed CSCI301 before CSCI300, which isn't actually alphanumeric, so I followed the written requirement instead of copying the sample.

**How has your work on this project expanded your approach to designing software and developing programs?**

Before this course I usually started coding right away and figured things out as I went. Writing pseudocode first and doing a runtime analysis before touching the IDE changed that. Planning showed me problems early, like the fact that a plain binary search tree turns into a chain if the data arrives in sorted order. Finding that on paper was a lot easier than finding it in a slow program. I now think about what operations a program will do most often and choose the structure around those, instead of choosing first and working around its weaknesses later.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**

I write smaller functions that each do one job. In `ProjectTwo.cpp`, parsing a line, loading the file, validating prerequisites, printing the list, and looking up a course are all separate, so changing one doesn't break the others. If ABCU ever wanted a hash table instead of a tree, only the data structure class would need to change, not the menu or the file loading. I also got more careful about input. The program reads whole lines, checks that menu choices are real numbers, and gives clear error messages for missing files, bad lines, and courses that don't exist. Clear names, short comments that explain why the code does something, and consistent formatting make the code easier for someone else, or for me months from now, to pick up and change.
