/* Custom Memory Allocator 
 * Copyright (C) 2026 boyhowfar <boyhowfar89@gmail.com>
 */

#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h> 

#define MEMORY_POOL_SIZE 4096 
#define ALIGNMENT 8
#define ALIGN(size) (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

typedef struct BlockHeader {
    size_t size;               // How many bytes of space are inside this block
    bool is_free;               // 1 if free to use, 0 if used by someone or allocated
    struct BlockHeader *next;  // this Pointer is holding The memory address number which is Hex of the next memory block header
} BlockHeader;


// The functions we will create
void* my_malloc(size_t size);
void my_free(void* ptr);
void print_heap_map(void);

#endif

