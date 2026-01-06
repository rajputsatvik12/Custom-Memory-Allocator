#ifndef BLOCK_H
#define BLOCK_H

#include <cstddef>
#include <iostream>

class Block{
    private:
        size_t size;
        size_t prev_block_size;
        bool allocated;

    public:
        Block* next_free;
        void set_prev_size(size_t size);
        void set(size_t payload_size, size_t prev_size, bool allocated);
        Block(size_t payload_size, size_t prev_size, bool allocated);
        void* user_ptr() const;
        static Block* from_user_ptr(void* ptr);
        size_t payload_size() const;
        Block* end_address() const;
        Block* next_physical_block() const; 
        Block* prev_physical_block() const;
        std::pair<Block*,Block*> split(size_t requested_size);
        Block* coalesce_with(Block* to_coalesce);
        bool is_free() const;
        void mark_allocated();
        void mark_free();
        bool can_split(size_t requested_size);
        bool can_coalesce_with(Block* to_coalesce) const;
};

#endif
