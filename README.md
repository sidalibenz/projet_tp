# 🎬 Cinema Management System

A console application written in **C** to manage movies and their screenings, built with **singly linked lists**.

Mini-project for the **ASD3** course (2nd year, Computer Science Engineering) at **USTHB**.

## Features

- Add, display, search and delete movies
- Each movie has its own list of screenings (date, time, room)
- Add and remove screenings for a given movie
- Search by title 
- Simple menu-driven console interface

## Data Structure

The program uses a **list of lists**:

```
Movies (singly linked list)
  ├── Movie A ──► Screening 1 ──► Screening 2 ──► NULL
  ├── Movie B ──► Screening 1 ──► NULL
  └── Movie C ──► NULL
```

- Each **movie node** stores its information and a pointer to the head of its own screening list.
- Each **screening node** stores its information and a pointer to the next screening.

## Getting Started

### Requirements

- **Windows** (the code uses `conio.h` and `windows.h`)
- A C compiler such as GCC (MinGW)

### Build and run

```bash
gcc main_s.c -o cinema
./cinema
```

## Usage

Run the program and choose an option from the main menu:

## Project Structure

```
projet_tp/
├── main_s.c      # Source code
└── README.md
```

## What I Learned

- Designing and manipulating singly linked lists (insertion, deletion, traversal, search)
- Managing nested dynamic structures and memory in C

## Author

**Sidali**: [GitHub](https://github.com/sidalibenz)

## Context

Developed as part of the ASD3 course at USTHB under the supervision of Dr. Laachemi.
