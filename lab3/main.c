#include "Fibonacci.h"

int main()
{
    fib_root *fib1 = NULL, *fib2 = NULL, *fib_un;
    fibheap *ptr = NULL;
    fib1 = fib_insert(fib1, 32, "Hello\0");
    fib1 = fib_insert(fib1, 14, "Hello\0");
    fib1 = fib_insert(fib1, 38, "Hello\0");
    fib1 = fib_insert(fib1, 26, "Hello\0");
    fib1 = fib_insert(fib1, 87, "Hello\0");
    fib1 = fib_insert(fib1, 77, "Hello\0");
    fib1 = fib_insert(fib1, 23, "Hello\0");
    fib1 = fib_insert(fib1, 100, "Hello\0");

    fib2 = fib_insert(fib2, 78, "Hello\0");
    fib2 = fib_insert(fib2, 56, "Hello\0");
    fib2 = fib_insert(fib2, 90, "Hello\0");
    fib2 = fib_insert(fib2, 2, "Hello\0");
    fib2 = fib_insert(fib2, 11, "Hello\0");
    fib2 = fib_insert(fib2, 48, "Hello\0");
    fib2 = fib_insert(fib2, 50, "Hello\0");

    printf("%d\n", fib1->nnodes);
    printf("%d\n", fib2->nnodes);
    Traverse(fib1->min, 0);

    ptr = fib_delete_min(fib1);
    if(ptr)
        printf("%d: %s\n", ptr->key,ptr->value);
    fib_node_free(ptr);
    printf("\n\n");

    Traverse(fib1->min, 0);

    ptr = fib_delete_min(fib2);
    if(ptr)
        printf("%d: %s\n", ptr->key,ptr->value);
    fib_node_free(ptr);
    printf("\n\n");

    Traverse(fib2->min, 0);

    fib_un = fib_union(fib1, fib2);
    // free(fib1);
    // free(fib2);
    printf("%d\n\n", fib_un->nnodes);
    Traverse(fib_un->min, 0);

    ptr = fib_heap_delete(fib_un, fib_un->min->child);
    fib_node_free(ptr);
    printf("\n%d\n\n", fib_un->nnodes);
    Traverse(fib_un->min, 0);

    Traverse_del(fib_un->min);
    free(fib_un);
    
    return 0;
}