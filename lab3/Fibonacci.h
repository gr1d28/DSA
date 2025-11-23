#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct Fibonacci
{
    struct Fibonacci *parent;
    struct Fibonacci *child;
    struct Fibonacci *left;
    struct Fibonacci *right;
    int key;
    char *value;
    int degree;
    bool mark;
}fibheap;

typedef struct Fib_root
{
    fibheap *min;
    int nnodes;
}fib_root;

fib_root *fib_insert(fib_root *heap, int key, char *value);

fibheap *fib_min(fib_root *heap);

fib_root *fib_union(fib_root *heap1, fib_root *heap2);

fibheap *fib_delete_min(fib_root *heap);

void fib_decrease_key(fib_root *heap, fibheap *x, int newkey);

fibheap *fib_heap_delete(fib_root *heap, fibheap *x);

void Traverse(fibheap *lnode, int k);

void Traverse_del(fibheap *lnode);

void fib_node_free(fibheap *node);