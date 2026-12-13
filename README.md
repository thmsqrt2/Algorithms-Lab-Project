# University Exam Timetable and Resource Scheduler

A console-based examination scheduling application developed in **C (C99)** as an Algorithms Lab project.

The system automatically generates conflict-free examination timetables using graph theory and scheduling algorithms. It also allocates examination rooms based on student enrollment and room capacity.

## Features

- **Student Management:** Add and display student records.
- **Enrollment Management:** Enroll students in predefined courses.
- **Time Slot Management:** Add and display examination slots.
- **Conflict Detection:** Identify course conflicts using graph theory.
- **Timetable Generation:** Generate conflict-free examination schedules.
- **Room Allocation:** Assign rooms based on enrollment and capacity.
- **File Handling:** Automatically save and load application data.

## Data Structures and Algorithms

**Data Structures:**
- Structures (`struct`) and Arrays
- Adjacency Matrix
- Recursion and Call Stack

**Algorithms:**

| Algorithm | Purpose |
|---|---|
| Graph Construction | Detect course conflicts |
| Quick Sort | Prioritize courses |
| Greedy Graph Coloring | Generate initial timetable |
| Recursive Backtracking | Find an alternative valid timetable |
| Greedy Allocation | Assign examination rooms |

## Technologies Used

- Language: C (C99)
- Compiler: GCC
- Interface: Console-Based
- Storage: Text Files

## Project Structure

```text
University-Exam-Timetable-and-Resource-Scheduler/
│
├── main.c
├── README.md
│
└── data/
    ├── students.txt
    ├── enrollments.txt
    ├── timeslots.txt
    ├── timetable.txt
    └── allocations.txt
```

## Getting Started

**Prerequisite:** GCC compiler (MinGW on Windows).

**Compile:**

Windows:
```bash
gcc main.c -o scheduler.exe -std=c99 -Wall -Wextra
```

Linux / macOS:
```bash
gcc main.c -o scheduler -std=c99 -Wall -Wextra
```

**Run:**

Windows:
```bash
scheduler.exe
```

Linux / macOS:
```bash
./scheduler
```

Run the application from the project directory to ensure access to the `data` folder.

## How to Use

1. Add student records.
2. Enroll students in predefined courses.
3. Add examination time slots.
4. Generate and display the timetable.
5. Allocate and display examination rooms.

Application data is saved automatically and loaded when the program restarts.

## Limitations

- Courses and rooms are predefined.
- Uses fixed-size arrays.
- Console-based interface.
- Does not independently validate overlapping time ranges between different time-slot IDs.

## Future Improvements

- Graphical User Interface (GUI)
- Dynamic course and room management
- Time-slot overlap validation
- Advanced room allocation
- Printable examination reports

## Academic Information

- **Project:** University Exam Timetable and Resource Scheduler
- **Course:** Algorithms Lab
- **Department:** Computer Science and Engineering
- **Language:** C

---

*Developed as an academic project demonstrating the practical application of data structures and algorithms in examination scheduling.*
