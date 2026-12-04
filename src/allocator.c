/* Custom Memory Allocator
 *
 * Copyright (C) 2026 boyhowfar <boyhowfar89@gmail.com>
 */


/* Here we bring the necessary 'Header files' for the project */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>    // Boolean values <TRUE OR FALSE> we all know this one lol 🤣🤣🤣🤣
#include <stdio.h>

#include "../include/allocator.h"

#define MEMORY_POOL_SIZE  4096  // piece of software or program that manages a pool of heap memory
static uint8_t memory_pool[MEMORY_POOL_SIZE];
static BlockHeader *free_list = NULL;

static void init_pool(void){
  if (free_list == NULL){
      free_list = (BlockHeader *)memory_pool;
      free_list->size = MEMORY_POOL_SIZE - sizeof(BlockHeader);
      free_list->is_free = true;
      free_list->next = NULL;
    }
}


void *my_malloc(size_t size){
 if (size == 0){
   return NULL;
}
init_pool(); // Call this guy to ensure the heap is initalized

size_t aligned_size = ALIGN(size); // Round up the requested size
BlockHeader *curr = free_list;

 while (curr != NULL) {
   if (curr->is_free && curr->size >= aligned_size) {
     if (curr->size >= aligned_size + sizeof(BlockHeader) + ALIGNMENT) {
       BlockHeader *new_block = (BlockHeader *)((uint8_t *)(curr + 1) + aligned_size);
       new_block->size = curr->size - aligned_size - sizeof(BlockHeader);
       new_block->is_free = true;
       new_block->next = curr->next;
       curr->size = aligned_size;
       curr->next = new_block;
     }
     curr->is_free = false;
     return (void *)(curr + 1);
   }
   curr = curr->next;
 }
return NULL;
}



void my_free(void* ptr)
{
 if (ptr == NULL){
 return;
}

BlockHeader *block = (BlockHeader *)ptr - 1;
block->is_free = true;

// Coalesce adjacent free blocks
BlockHeader *curr = free_list;
  while (curr != NULL && curr->next != NULL){
    if (curr->is_free && curr->next->is_free){
    curr->size += sizeof(BlockHeader) + curr->next->size;
    curr->next = curr->next->next;
    }
    else {
      curr = curr->next;
    }
}

}


void print_heap_map(void){
  init_pool();
 BlockHeader  *curr = free_list;
  printf("\n==== HEAP MEMORY MAP ====\n");
   while (curr != NULL){
     printf("[%s] Addr: %p | Size: %zu B\n",
         curr->is_free ? "FREE" : "USED",
          (void *)curr,
           curr->size);
     curr = curr->next;
   }
}

