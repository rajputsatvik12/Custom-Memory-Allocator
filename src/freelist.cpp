#include "freelist.h"

void FreeList::insert(Block* b){
    /*Inserts a block b at the head of the FreeList*/
    b -> next_free = this -> head;
    this -> head = b;
}

void FreeList::remove(Block* b){
    /*Removes b from the FreeList*/
    if(this -> head == NULL) return ;
    
    if(this -> head == b){
        this -> head = this -> head -> next_free;
        return ;
    }

    Block* iter = this -> head;
    
    while(iter -> next_free != NULL && iter -> next_free != b){
        iter = iter -> next_free;
    }

    if(iter == NULL || iter -> next_free == NULL) return ;

    iter -> next_free = iter -> next_free -> next_free;
}

Block* FreeList::find(size_t requested_size){
    /*Finds the first free block in the list whose payload_size >= requested_size*/
    Block* iter = this -> head;

    while(iter != NULL && iter -> payload_size() < requested_size){
        iter = iter -> next_free;
    }

    return iter;
}