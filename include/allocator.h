#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <cstddef>

class FreeList;
class Block;

class Allocator{
    private:
        char* heap_begin;
        char* heap_end;
        size_t HEAP_SIZE;

        Block* BEGIN_BLOCK;
        Block* END_BLOCK;

        FreeList* Flist;
    
    public:
        void init(char* memory, size_t size);
        void* malloc(size_t size);
        void free(void* ptr);
};

#endif