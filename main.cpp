#include "include/allocator.h"
#include <iostream>
#include <cstddef>

void print_line(){
    std::cout << "------------------------------------" << '\n';
}

int main(){
    
    /*Initialising the Allocator Object*/
    const size_t HEAP_SIZE = 100000;
    alignas(std::max_align_t) char memory[HEAP_SIZE];
    
    Allocator MyAllocator;
    MyAllocator.init(memory, HEAP_SIZE);

    std::cout << "Allocator Initialised!" << '\n';
    print_line();

    /*Allocating 3 blocks using malloc*/
    void* first = MyAllocator.malloc(100);
    if(first != NULL) std::cout << "First Block allocated successfully!" << '\n';
    void* second = MyAllocator.malloc(500);
    if(second != NULL) std::cout << "Second Block allocated successfully!" << '\n';
    void* third = MyAllocator.malloc(3000);
    if(third != NULL) std::cout << "Third Block allocated successfully!" << '\n';
    print_line();

    if(first != second && first != third && second != third){
        std::cout << "All the blocks are allocated at distinct locations." << '\n';
    }   
    else{
        std::cout << "Allocation failed, same address allocated to multiple blocks!" << '\n';
    }

    print_line();

    /*Allocating a block greater than HEAP_SIZE*/
    void* giant_block = MyAllocator.malloc(2*HEAP_SIZE);
    if(giant_block == NULL){
        std::cout << "Null pointer returned to invalid size!" << '\n';
    }
    else std::cout << "More space than HEAP_SIZE was allocated!" << '\n';

    print_line();
    
    /*Freeing the allocated blocks*/
    MyAllocator.free(second);
    MyAllocator.free(first);
    MyAllocator.free(third);

    std::cout << "All allocated space is freed!" << '\n';

}