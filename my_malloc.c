/*
 * Implementation of malloc function
 *
 * Algorithm of malloc function to allocate n bytes:
 * Look for n bytes in free lists (previously deallocated chunk of memory)
 * if there is none left --> allocate a new chunk 
 * if deallocated --> add the chunk to the list
 * 
*/

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define OK 0
#define NOT_OK -1

// structure for allocated memory
struct allocMem{
	long size;
	void * memoryChunk;
};

// free double linked list structure
struct freeList{
	struct freeList * prev;
	struct freeList * next;
	struct allocMem allocMem;
	bool free;
};

struct freeList * freeListHead=NULL; 
struct freeList * freeListTail=NULL; 

void * alloc_memory(size_t size){
		void * newMemoryChunk = sbrk(size);
		printf("More data has been allocated, previously: %10p, now: %10p\n", newMemoryChunk, sbrk(0));
		return newMemoryChunk;
}

// function to search for available chunk of memory in memList
struct freeList * search_free_element(size_t size){
	
	struct freeList * freeList = freeListHead;

	if(freeList == NULL){
		return NULL;
	}

	while(freeList != NULL){
		if(freeList->allocMem.size >= size && freeList->free==true){
			printf("The free chunk memory is found in freeList, adress: %10p\n", freeList);
			return freeList;
		}
		freeList = freeList->next;
	}
	
	return NULL;
}

// function to search for allocated chunk of memory to free in memList
struct freeList * search_allocated_element(struct freeList * ptr){
	
	struct freeList * freeList = freeListHead;

	if(freeList == NULL){
		perror("There is no allocated chunk of memory in free list\n");
		return NULL;
	}

	while(freeList != NULL){
		if(freeList->allocMem.memoryChunk == ptr){
			printf("The allocated chunk memory is found in freeList, adress: %10p\n", freeList);
			return freeList;
		}
		freeList = freeList->next;
	}
	
	return NULL;
}

//[size][prev_ptr][next_ptr][void*] -> [size][void*] | [size][prev_ptr][next_ptr][void*]
int add_free_element(size_t size, void * freeMemoryChunk){
	
	struct freeList * newElement = alloc_memory(sizeof(struct freeList));
	
	if(newElement!=NULL){
		//freeListHead initialization
		if(freeListTail==NULL){
			printf("FreeList Initialization\n");
			freeListTail=newElement;
			newElement->next = NULL;
			newElement->prev = NULL;
			newElement->allocMem.size = size;
			newElement->allocMem.memoryChunk = freeMemoryChunk;
			/* set this flag to false only in initialization*/
			newElement->free = false;
			freeListHead=freeListTail;
			return OK;
		}
		else{	
			printf("Add another node FreeList\n");
			newElement->next = NULL;
			newElement->prev = freeListHead;
			newElement->allocMem.size = size;
			newElement->allocMem.memoryChunk = freeMemoryChunk;
			/* to be able to set free the rest of the chunk after
				split we need to set it true here */
			newElement->free = true;
			struct freeList * tmp = newElement;
			freeListHead->next = tmp;
			freeListHead = newElement;
			return OK;
		}
	}
	else{
		perror("Malloc failed to allocate memory\n");
	}
	return NOT_OK;
}

int remove_free_element(struct freeList * freeElementToDel){
	
	freeElementToDel->free=true;
	memset(freeElementToDel->allocMem.memoryChunk,0,freeElementToDel->allocMem.size);
	return OK;
}

void * my_malloc(size_t size){
	
	// check if requested chunk of memory is on free list
	struct freeList * freeElement = search_free_element(size);
	// if there is no chunk with requested size
	if(freeElement == NULL){
		void * memory_chunk = alloc_memory(size);
		if(add_free_element(size, memory_chunk)){
			perror("Failed to add freeElement to freeList\n");
		}
		return memory_chunk;
	}
	// if there is the chunk verify if it's size matches the requested size
	// if this size matches - return
	else if(freeElement->allocMem.size == size){
		freeElement->free=false;
		return freeElement->allocMem.memoryChunk;
	}
	else{
		printf("The chunk memory size is bigger than needed, need to cut it \n");
		size_t restSize = freeElement->allocMem.size - size;
		// if not - split the chunk, return the chunk requested size and save the rest in free list
		add_free_element(restSize, (void*)(freeElement->allocMem.memoryChunk + freeElement->allocMem.size));
		freeElement->allocMem.size = size;
		freeElement->free=false;
		return freeElement->allocMem.memoryChunk;
	}
	return NULL;
}

void my_free(void * ptr){
	// check if requested chunk of memory is on free list
	struct freeList * freeElement = search_allocated_element(ptr);

	if(freeElement==NULL){
		perror("There is no allocated memory pointed by this pointer\n");
		return;
	}

	if(remove_free_element(freeElement)==OK){
		printf("The memory block starting in %10p is freed\n", freeElement->allocMem.memoryChunk);
	}
	else{
		perror("There is an issue with freeing memory block\n");
	}
}

int main(){

	char * someString1 = my_malloc(sizeof(char)*100);
	snprintf(someString1,sizeof(char)*20,"Important data\n");
	my_free((void*) someString1);

	return 0;
}