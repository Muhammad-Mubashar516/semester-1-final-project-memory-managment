#include <stdio.h>
#include <stddef.h> 


struct Block {
    size_t size;         
    int is_free;          
    struct Block *next;   
};


char my_heap[20000];


struct Block *freeList = (void*)my_heap;
void initialize(){
    freeList->size=20000-sizeof(struct Block);
    freeList->is_free=1;
    freeList->next=NULL;


}
void* my_malloc(size_t size) {
    
    if (freeList->size == 0) {
        initialize();
    }

    struct Block *temp = freeList;

    
    while (temp != NULL) {
        
        if (temp->is_free && temp->size >= size) {
            
            temp->is_free = 0; 
            
            printf("block Size: %zu\n", size);
            
            
            return (void*)(temp + 1); 
        }
        
        
        temp = temp->next;
    }

    
    return NULL; 
}
int main() {
    
    int *p1 = (int*) my_malloc(100);
    
    if (p1 != NULL) {
        *p1 = 786;
        printf("P1  value: %d\n", *p1);
    }

    return 0;
}