#include <stdio.h>
#include <stdlib.h>
#include <stdalign.h>
#include "pico/stdlib.h"

#include "external/o1heap/o1heap/o1heap.h"

static alignas(O1HEAP_ALIGNMENT) uint8_t heap_arena[32 * 1024];

int main()
{
    stdio_init_all();

    O1HeapInstance* heap = o1heapInit(heap_arena, sizeof(heap_arena));
    if (heap == NULL) {
        printf("Failed to initialize heap\n");
        return 1;
    }
    while (true) {
        void* ptr = o1heapAllocate(heap, 20);
        if (ptr != NULL) {
            printf("Allocated 20 bytes at %p\n", ptr);
            snprintf(ptr, 20, "Hello, heap!");
            printf("Stored string: %s\n", (char*)ptr);
            o1heapFree(heap, ptr);
        } else {
            printf("Failed to allocate memory\n");
        }
    }
}
