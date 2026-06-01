#include <stdio.h>
#include <stdlib.h>
#include <stdalign.h>
#include "pico/stdlib.h"

#include "external/o1heap/o1heap/o1heap.h"

static alignas(O1HEAP_ALIGNMENT) uint8_t heap_arena[247 * 1024];

int main()
{
    stdio_init_all();

    O1HeapInstance* heap = o1heapInit(heap_arena, sizeof(heap_arena));
    if (heap == NULL) {
        printf("Failed to initialize heap\n");
        return 1;
    }
    size_t allocated = 0;
    while (true) {
        void* ptr = o1heapAllocate(heap, 100);
        allocated += 100;
        if (ptr != NULL) {
            printf("Allocated 100 bytes at %p\n", ptr);
            snprintf(ptr, 100, "Hello, heap!");
            printf("Stored string: %s\n", (char*)ptr);
        } else {
            printf("Failed to allocate memory after %zu bytes\n", allocated);
            exit(1);
        }
    }
}
