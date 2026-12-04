

#include <stdio.h>
#include <string.h>

#include "../include/allocator.h"

int main(void){
  print_heap_map();

void *ptr1 = my_malloc(64);
void *ptr2 = my_malloc(13);
void *ptr3 = my_malloc(128);

strcpy((char *)ptr1, "Bare-metal heap works!!");
      printf("Data in ptr1: %s\n", (char *)ptr1);

print_heap_map();

my_free(ptr1);
my_free(ptr2);

print_heap_map();

my_free(ptr3);
print_heap_map();

}
