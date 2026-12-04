# 🧠 Bare-Metal Heap Memory Allocator (`my_malloc` / `my_free`)

A deterministic, zero-OS-dependency heap memory allocator written in pure C (`C11`) for bare-metal microcontrollers and embedded systems. Manages a static memory pool without `sbrk()` or `mmap()`, featuring 8-byte CPU alignment, dynamic block splitting, and external fragmentation coalescing.

![Demo Output](assets/demo.png)

## ⚡ Key Features
* **Zero Kernel Syscalls:** Operates entirely inside a static `4096 B` pool (`uint8_t memory_pool[MEMORY_POOL_SIZE]`), making it directly portable to ARM Cortex-M, STM32, and bare-metal firmware environments.
* **8-Byte CPU Alignment:** Rounds arbitrary allocation sizes (`ALIGN(size)`) to prevent hardware unaligned-access faults on 64-bit and RISC architectures.
* **Dynamic Block Splitting:** Carves out exact aligned payloads while splitting leftover space into new free `BlockHeader` nodes.
* **Adjacency Coalescing:** Automatically merges neighboring free blocks during `my_free()` to eliminate external heap fragmentation and guarantee zero memory leaks.
* **Visual Heap Inspector:** Includes `print_heap_map()` to trace live `[USED]` and `[FREE]` block addresses and byte sizes in real time.

## 🚀 Build & Run
```bash
make
./allocator
```

