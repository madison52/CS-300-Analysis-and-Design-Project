# CS-300-Analysis-and-Design-Project
# CS 300: Data Structures and Algorithms

This repository holds my portfolio work from CS 300 at SNHU. It has two pieces, one from each project, followed by my reflection on the course.

## Repository contents

- **Project One:** my analysis of the run time and memory cost of the data structures I considered for the advising software.
- **Project Two:** `ProjectTwo.cpp`, the working C++ program that loads ABCU's course data, sorts it, and prints the course list in alphanumeric order. It also looks up a single course and prints its prerequisites.

## What was the problem you were solving in the projects for this course?

ABCU's computer science advisors needed a way to pull up course information quickly while talking with students. The data came in as a text file with one course per line, and each course could have zero, one, or several prerequisites. The software had to load that file, catch bad data, print every course in order, and show the title and prerequisites for any course an advisor asked about. In Project One I worked out which data structure fit that job best. In Project Two I built the program.

## How did you approach the problem? Consider why data structures are important to understand.

I started with the data and what advisors would do with it. They'd load it once and then look things up and print lists over and over, so lookups and sorted output mattered more than fast inserts. That's where understanding data structures pays off. A vector, a hash table, and a binary search tree can all hold the same courses, but they cost different amounts of time and memory for the same task. In Project One I compared them on exactly that. In Project Two I stored the courses in a vector, sorted it once right after loading, and used binary search for lookups. Sorting once meant the printed list was already in order and a search cost O(log n) instead of a walk through the whole list.

The earlier assignments in the course built the intuition behind that choice. When I timed selection sort against quick sort on 12,023 bids, quick sort finished about 85 times faster. Seeing O(n^2) against O(n log n) in actual clock ticks made the Big O notation feel real instead of abstract.

## How did you overcome any roadblocks you encountered while going through the activities or project?

Most of my roadblocks came from edge cases. In the linked list, removing the last node meant the tail pointer had to move back, or the next append would attach to memory I'd already deleted. Prepending to an empty list had a similar catch. Quick sort's partition was the same story, since an off by one in the recursion bounds either skips elements or never ends. What worked was writing the pseudocode first, then testing the odd cases on purpose: an empty list, a single item, the first item, the last item.

In Project Two, the roadblock was validating prerequisites. A course can list a prerequisite that appears later in the file, so I couldn't check it while reading. I split loading into passes, one to read and build the course objects and another to confirm every prerequisite exists, which solved it cleanly. I also tested the program with bad files (a missing title, a repeated course number, a prerequisite that doesn't exist, a file that isn't there) to make sure it reported the problem and didn't crash.

## How has your work on this project expanded your approach to designing software and developing programs?

I used to jump straight into code. Now I decide what the program needs to do with its data first, then pick the structure, then write pseudocode, and only then write C++. The projects also taught me to design for bad input from the start. A program that only works on perfect data isn't finished, so the validation and the error messages are part of the design now, not something I bolt on at the end.

## How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I break programs into small functions that each do one job. In `ProjectTwo.cpp`, loading, sorting, searching, and printing are all separate, so I can change one without touching the others. If ABCU later wanted a hash table instead of a vector, only the load and find functions would need to change. I also name things for what they hold (`courseNumber`, `prerequisites`, `isLoaded`), write comments that explain why a step exists instead of repeating the code, and keep formatting consistent. When I came back to older code from earlier modules, the code with clear names and short functions was easy to pick up again, and that convinced me those habits are worth the extra few minutes.
