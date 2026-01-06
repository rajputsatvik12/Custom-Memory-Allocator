#include "../include/allocator.h"
#include "freelist.h"

void Allocator::init(char* memory, size_t size){
    this -> HEAP_SIZE = size;
    this -> heap_begin = memory;
    this -> heap_end = this -> heap_begin + HEAP_SIZE;

    this -> BEGIN_BLOCK = (Block*)memory;
    BEGIN_BLOCK -> set(0,0,true);
    Block* first_block = (Block*)((char*)BEGIN_BLOCK + sizeof(BEGIN_BLOCK));
    first_block -> set(size - 3 * sizeof(Block), sizeof(Block), false);
    first_block -> next_free = NULL;
    this -> END_BLOCK = (Block*)((char*)BEGIN_BLOCK + this -> HEAP_SIZE - sizeof(Block));
    END_BLOCK -> set(0,first_block -> payload_size() + sizeof(Block), true);
    this -> Flist = new FreeList();
    this -> Flist -> insert(first_block);
}

void* Allocator::malloc(size_t size){
    /*Allocates a block of size equal to the passed parameter and returns a user pointer to the address*/
    if(size == 0) return NULL;

    Block* suitable_block = this -> Flist -> find(size);
    
    // Block of required_size not found
    if(suitable_block == NULL) return NULL;

    // Suitable block is found in  memory
    this -> Flist -> remove(suitable_block);

    // The block can be split into smaller blocks to avoid fragmentation
    if(suitable_block -> can_split(size)){
        std::pair<Block*,Block*> resized_blocks = suitable_block -> split(size);
        Block* to_allocate = resized_blocks.first;
        Block* free_block = resized_blocks.second;
        this -> Flist -> insert(free_block);
        to_allocate -> mark_allocated();
        return to_allocate -> user_ptr();
    }

    // Cannot split, must allocate the entire block
    suitable_block -> mark_allocated();
    return suitable_block -> user_ptr();

}

void Allocator::free(void* ptr){
    /*Frees the passed block and mark it as availalbe to be alloted*/
    if(ptr == NULL) return ;
    Block* blk = Block::from_user_ptr(ptr);
    Block* next = blk -> next_physical_block();
    Block* prev = blk -> prev_physical_block();
    blk -> mark_free();
    this -> Flist -> insert(blk);

    if(blk -> can_coalesce_with(next)){
        this -> Flist -> remove(next);
        blk -> coalesce_with(next);
        
    }

    if(blk -> can_coalesce_with(prev)){
        this -> Flist -> remove(blk);
        blk -> coalesce_with(prev);
    }
}