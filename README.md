\# Telecom Network Binary Archive \& Migration System



A C-based telecom log processing system developed as university coursework for CIS\*2500 at the University of Guelph.



The project processes Call Detail Records (CDRs), migrating CSV data into dynamically allocated memory, archiving records in binary format, restoring archived data, performing recursive analytics, and managing records through a singly linked list.



\## Features



\- CSV data migration using dynamic memory allocation

\- Binary file archiving and restoration

\- Binary archive validation using file size

\- Recursive data aggregation and maximum-usage analysis

\- Singly linked list construction and manipulation

\- Memory-safe allocation and deallocation

\- Modular C program design

\- Makefile-based compilation



\## Concepts Demonstrated



\- C

\- Dynamic memory management

\- `malloc`, `calloc`, and `free`

\- Binary file I/O

\- `fread`, `fwrite`, `fseek`, and `ftell`

\- Recursion

\- Singly linked lists

\- Pointers and pointer manipulation

\- Memory safety

\- Make

\- Git



\## Project Structure



| File | Purpose |

|---|---|

| `migration.c` | Loads CSV records into dynamic memory and archives them in binary format |

| `archive.c` | Validates and restores binary archives |

| `analytics.c` | Performs recursive usage analysis |

| `linked\_list.c` | Builds and manages the linked-list representation of records |

| `main.c` | Program testing and execution |

| `telecom\_a2.h` | Shared data structures and function declarations |

| `makefile` | Automates compilation |



\## Build



Compile the project using:



```bash

make

