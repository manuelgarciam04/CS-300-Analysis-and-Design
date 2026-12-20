# CS 300: Data Structures and Algorithms — Portfolio Reflection

This repository contains two key artifacts from CS 300 at Southern New Hampshire University:
* **Project One:** Runtime and memory analysis comparing a vector, hash table, and binary search tree.
* **Project Two:** `ProjectTwo.cpp`, a C++ command-line course planner for ABC University (ABCU) that loads CSV course data, sorts courses alphanumerically, and displays course prerequisites.
* 
### What was the problem you were solving in the projects for this course?
The projects focused on building an advising assistance tool for ABC University's Computer Science department. Academic advisors needed a reliable program that could read course and prerequisite data from a CSV file (`courses.csv`), display the full list of courses in alphanumeric order, and allow quick lookups of individual course titles and their prerequisites.

### How did you approach the problem? Consider why data structures are important to understand.
Before writing any code, I approached the problem in Project One by drafting pseudocode and analyzing the time and memory trade-offs between three candidate data structures: a **vector**, a **hash table**, and a **binary search tree (BST)**. Understanding data structures is critical because the choice directly affects how fast a program loads, sorts, and searches data as the input scales. For this project, I selected a `std::vector` because it offered straightforward $O(n)$ loading, low memory overhead, and easy alphanumeric sorting for the relatively small course catalog, even though linear search is $O(n)$ compared to faster lookup structures.

### How did you overcome any roadblocks you encountered while going through the activities or project?
Early in Project Two, validating the CSV formatting and handling user input cleanly took extra attention. I overcame these roadblocks by inspecting `courses.csv` directly in a text editor and Excel to verify the row structure before parsing it in C++. I also built and tested `ProjectTwo.cpp` incrementally in Visual Studio—verifying menu navigation, case-insensitive course lookups (such as `csci400` and `math201`), sorting output, and invalid menu entries like option `8`—to catch edge cases early.

### How has your work on this project expanded your approach to designing software and developing programs?
This coursework reinforced the habit of designing before coding. Instead of jumping straight into an IDE, evaluating Big-O runtime and memory complexity on paper first made the implementation phase much smoother and gave me a clear rationale for choosing one structure over another. It also strengthened my testing workflow by systematically checking both expected inputs and error states against the project requirements.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
Breaking the ABCU course planner into focused functions—such as loading the CSV data, sorting and printing the course list, searching for a single course, and driving the menu loop—made the code easier to read, debug, and extend. Using clear variable names, structured data types, and consistent validation checks means the program can easily be adapted later if the department adds more courses, extra metadata, or decides to swap the underlying `vector` for a hash table or BST as the catalog grows.
