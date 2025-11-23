#include "Fibonacci.h"

int main()
{
    fib_root *fib = NULL;
    fibheap *ptr = NULL;
    bool flag = true;
    fib = fib_insert(fib, 32, "Hello\0");
    fib = fib_insert(fib, 14, "Hello\0");
    fib = fib_insert(fib, 38, "Hello\0");
    fib = fib_insert(fib, 26, "Hello\0");
    fib = fib_insert(fib, 87, "Hello\0");
    fib = fib_insert(fib, 77, "Hello\0");
    fib = fib_insert(fib, 23, "Hello\0");
    printf("%d\n", fib->nnodes);
    for(fibheap *w = fib->min; w != fib->min || flag; w = w->right)
    {
        flag = false;
        printf("%d: %s\n", w->key,w->value);
    }
    ptr = fib_delete_min(fib);
    if(ptr)
        printf("%d: %s\n", ptr->key,ptr->value);
    flag = true;
    printf("\n\n");
    for(fibheap *w = fib->min; w != fib->min || flag; w = w->right)
    {
        flag = false;
        printf("%d: %s\n", w->key,w->value);
    }
    fib_decrease_key(fib, fib->min->child, 1);
    flag = true;
    printf("\n\n");
    for(fibheap *w = fib->min; w != fib->min || flag; w = w->right)
    {
        flag = false;
        printf("%d: %s\n", w->key,w->value);
    }
    printf("%d\n", fib->nnodes);
    return 0;
}