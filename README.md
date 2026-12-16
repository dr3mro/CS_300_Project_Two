# CS 300: Data Structures and Algorithms Portfolio

This repository holds two pieces of my work from CS 300 at SNHU:

- **Project One:** the run-time and memory analysis of a vector, a hash table and a binary search tree for the ABCU advising program.
- **Project Two:** a working C++ program that loads the ABCU course file and prints the Computer Science courses in alphanumeric order, or the details and prerequisites of one course.

## Reflection

**What was the problem you were solving in the projects for this course?**

ABCU advisors needed a program that reads a CSV file of courses, checks that the file is valid and then does two things: prints every course in alphanumeric order and shows the title and prerequisites of one course on request. Project One asked me to design this in pseudocode for three data structures and compare their costs. Project Two asked me to build the program in C++.

**How did you approach the problem? Consider why data structures are important to understand.**

I wrote the loading, validation and printing pseudocode for a vector, a hash table and a binary search tree, then counted the cost of each line to get the Big O for loading, searching and sorted printing. The comparison showed that the same two advisor tasks can cost O(n), O(1) or O(log n) depending only on the structure underneath. In Project Two I stored the courses in a hash table with chaining for fast look-ups and used a quicksort on a list of course pointers to print them in order. Choosing the structure first made the rest of the code much simpler to write.

**How did you overcome any roadblocks you encountered while going through the activities or project?**

My first milestone lost points because my line splitter dropped empty CSV fields instead of reporting them, so I changed it to keep empty fields and flag them as format errors. Later I found that my hash function used 31 as both the multiplier and the bucket count, which made the result depend only on the last character of the course number. Every course ending in the same digit landed in the same bucket, so I kept 31 as the multiplier and changed the bucket count to 97. In Project Two I wrote more than twenty test files (Windows line endings, a UTF-8 BOM, blank lines, missing prerequisites, 5,000 already sorted rows) and ran them with AddressSanitizer, UndefinedBehaviorSanitizer and a leak checker. These tests showed that mixed-case course codes sorted in the wrong order, which led me to add a small string class that trims input and compares codes without case.

**How has your work on this project expanded your approach to designing software and developing programs?**

I now think about run time before I write code, not after. Writing pseudocode and a cost table first showed me weak spots, such as the O(n²) load of a binary search tree when the file is already sorted, before any of them became bugs. I also learned to treat the input file as untrusted and to plan the error cases as carefully as the normal path.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**

Project Two is split into classes with one job each: reading the file, parsing the CSV, storing the data, running the menu and printing the output. Because of this, I could change how courses are stored or compared without touching the menu code. I also made small, focused Git commits and kept a test script, so each change could be checked against the same inputs. Clear names and short comments on each function make the code easier to return to later.
