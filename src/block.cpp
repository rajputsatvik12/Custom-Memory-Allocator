#include "block.h"

Block::Block(size_t payload_size = 16, size_t prev_size = 0, bool allocated = false){
    this -> size = payload_size;
    this -> prev_block_size = prev_size;
    this -> allocated = allocated;
    this -> next_free = NULL;
}

void Block::set(size_t payload_size, size_t prev_size, bool allocated){
    this -> size = payload_size;
    this -> prev_block_size = prev_size;
    this -> allocated = allocated;
}

void Block::set_prev_size(size_t size){
    this -> prev_block_size = size;
}

void* Block::user_ptr() const{
    /*Returns the user facing pointer, address to the starting of the payload, thus restrciting access to metadata*/
    return (void*)((char*)this + sizeof(Block));
}

Block* Block::from_user_ptr(void* ptr){
    /*Returns the internal pointer, pointing to the beginning of the block (header)*/
    return (Block*)((char*)ptr - sizeof(Block));
}

Block* Block::end_address() const{
    /*Returns a user facing pointer to the end of the block*/
    return (Block*)((char*)this + sizeof(Block) + this -> size);
}

size_t Block::payload_size() const{
    /*Returns the size of the payload partition of the block*/
    return this -> size;
}

bool Block::is_free() const{
    /*Return true if a block is free, false otherwise*/
    return !(this -> allocated);
}

Block* Block::next_physical_block() const{
    /*Returns an internal pointer to the next physical block in memory*/
    return end_address();
}

Block* Block::prev_physical_block() const{
    /*Returns an internal pointer to previous physical block in  memory*/
    return (Block*)((char*)this - this -> prev_block_size);
}

void Block::mark_allocated(){
    /*Sets the block as allocated*/
    this -> allocated = true;
}

void Block::mark_free(){
    /*Marks the block as free (available to be allocated)*/
    this -> allocated = false;
}

bool Block::can_split(size_t requested_size){
    /*Return true if it is feasible to split this block into two parts (one with payload_size = requested_size), false otherwise.
    Reduces Internal Fragmentation by enforcing minimum block size*/
    size_t minimum_block_size = sizeof(Block) + 16; // minimum header size + minimum payload size
    return this -> size - requested_size - sizeof(Block) >= minimum_block_size;
}

bool Block::can_coalesce_with(Block* to_coalesce) const{
    /*Return true if it is possible to coalesce this block with the passed block, false otherwise*/
    return (this -> allocated == false && to_coalesce -> allocated == false && (next_physical_block() == to_coalesce || prev_physical_block() == to_coalesce));
}

std::pair<Block*,Block*> Block::split(size_t requested_size){
    /*Splits the block and returns an internal pointer to the new resized block*/
    Block* new_block = (Block*)((char*)this + sizeof(Block) + requested_size);
    new_block -> set(this -> size - requested_size - sizeof(Block),requested_size + sizeof(Block), false);
    this -> size = requested_size;
    Block* new_next = new_block -> next_physical_block();
    new_next -> set_prev_size(new_block -> payload_size() + sizeof(Block));
    return {this,new_block};
}

Block* Block::coalesce_with(Block* to_coalesce){
    /*Coalesces contiguous free blocks into a bigger block to reduce external fragmentation.
    Returns an internal pointer to the resultant block*/
    if(can_coalesce_with(to_coalesce)){
        if(this -> next_physical_block() == to_coalesce){
            Block* next = next_physical_block();
            this -> size += sizeof(Block) + next -> size;
            Block* new_next = this -> next_physical_block();
            new_next -> prev_block_size = sizeof(Block) + this -> size;
            this -> next_free = next -> next_free;
            return this;
        }
        else{
            Block* prev = this -> prev_physical_block();
            prev -> size += sizeof(Block) + this -> size;
            Block* next = this -> next_physical_block();
            next -> prev_block_size = sizeof(Block) + prev -> size;
            prev -> next_free = this -> next_free;
            return prev;
        }
    }
    return this;
}
