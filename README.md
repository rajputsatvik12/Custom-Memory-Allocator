# Custom Memory Allocator in C++

## Overview
This project implements a **custom dynamic memory allocator** in C++, simulating how `malloc` and `free` work under the hood. The allocator manages a contiguous block of memory and reduces fragmentation through **block splitting** and **coalescing free blocks**. It uses a **free list** for efficient allocation and deallocation.

---

## Features
- **Dynamic Allocation:** Allocate and free memory blocks of arbitrary size.
- **Block Splitting:** Splits larger free blocks to minimize internal fragmentation.
- **Block Coalescing:** Merges adjacent free blocks to reduce external fragmentation.
- **Free List Management:** Maintains a singly-linked list of free blocks for efficient first-fit allocation.
- **Sentinel Blocks:** Handles heap boundaries safely using BEGIN and END sentinel blocks.
- **Alignment:** Ensures proper memory alignment using `alignas(std::max_align_t)`.

---

## Project Structure
```
MemoryAllocator/
├── include/
│ ├── allocator.h
│ ├── block.h
│ └── freelist.h
├── src/
│ ├── allocator.cpp
│ ├── block.cpp
│ └── freelist.cpp
├── main.cpp
├── CMakeLists.txt
└── README.md
```

## How It Works
1. **Initialization:** The allocator is initialized with a memory buffer.
2. **Allocation (`malloc`):** 
   - Finds the first suitable free block using the free list.
   - Splits the block if it's larger than required.
   - Marks the allocated block and returns a user-facing pointer.
3. **Deallocation (`free`):**
   - Marks the block as free.
   - Attempts to coalesce with adjacent free blocks.
   - Updates the free list accordingly.
4. **Metadata Management:** Each block stores:
   - Payload size
   - Previous block size
   - Allocation status

## Build and Run Instructions

### Prerequisites
- C++17 compatible compiler (GCC, Clang, MSVC)
- CMake version 3.10 or higher

### Build
```
mkdir build
cd build
cmake ..
cmake --build .
```

### Run
```
./memory_allocator
```