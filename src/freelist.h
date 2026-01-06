#ifndef FREELIST_H
#define FREELIST_H

#include <cstddef>
#include "block.h"

class FreeList{
    private:
        Block* head;
    
    public:
        void insert(Block* b);
        void remove(Block* b);
        Block* find(size_t requested_size);
};


#endif