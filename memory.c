#include<stdio.h>
#include<stdlib.h>
#define MAX_SIZE 100*1024
static size_t mem_size=0;// This variable is used to know the total size allocated
int* allocate(int size)// This function is used to allocate memory
{
	mem_size=mem_size+size;// Used to calculate the total size
	if(!(mem_size<=MAX_SIZE))// Limit checking
	{
		mem_size=mem_size-size;
		printf("Memory size exceeded\n");
	}
	int *ptr=(int *)malloc(size*sizeof(int));// Memory Allocation
	if(!ptr)// Error checking
	{
		mem_size=mem_size-size;
		printf("Memory allocation failed\n");
		return NULL;
	}
	return ptr;// return pointer to the allocated memory
}
void deallocate(int *ptr,int size)// This function is used to deallocate memory
{
	if(ptr)
	{
		free(ptr);// free() To deallocate memory
		ptr=NULL;// To prevent dangling pointer 
		mem_size=mem_size-size;
	}
}
int main()
{
    int *mem[100];// array of pointers 
    mem[0] = allocate(128);
    mem[1] = allocate(1024);
    mem[2] = allocate(4096);
    printf("Total memory in use: %zu bytes\n", mem_size);// To check if the memory is allocated
    deallocate(mem[1], 1024);// to deallocate
    mem[1] = allocate(512);
    printf("mem[0] = %p\n", mem[0]);// To verify the address of the allocated memory
    printf("mem[1] = %p\n", mem[1]);
    printf("mem[2] = %p\n", mem[2]);
    deallocate(mem[0], 128); // To deallocate the memory
    deallocate(mem[1], 512);
    deallocate(mem[2], 4096);
    printf("Total memory in use: %zu bytes\n", mem_size);// To  verify if the memory is deallocated
    return 0;
}

