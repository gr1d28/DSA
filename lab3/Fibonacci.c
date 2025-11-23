#include "Fibonacci.h"
#include <string.h>
#include <limits.h>

fibheap *fib_create(int key, char *value)
{
    fibheap *node = NULL;
    node = malloc(sizeof(fibheap));
    if(node == NULL)
        return NULL;
    
    node->parent = NULL;
    node->child = NULL;
    node->left = node;
    node->right = node;
    node->value = malloc(sizeof(char) * strlen(value));
    node->value = strcpy(node->value, value);
    node->key = key;
    node->degree = 0;
    node->mark = false;
    return node;
}

void fib_swap(fibheap *x, fibheap *y)
{
    fibheap *ch_tmp = NULL, *par_tmp = NULL;
    char *val_tmp = NULL;
    int key_tmp, deg_tmp;
    bool mark_tmp;

    ch_tmp = x->child;
    par_tmp = x->parent;
    val_tmp = x->value;
    key_tmp = x->key;
    deg_tmp = x->degree;
    mark_tmp = x->mark;
    
    x->child = y->child;
    x->parent = y->parent;
    x->value = y->value;
    x->key = y->key;
    x->degree = y->degree;
    x->mark = y->mark;

    y->child = ch_tmp;
    y->parent = par_tmp;
    y->value = val_tmp;
    y->key = key_tmp;
    y->degree = deg_tmp;
    y->mark = mark_tmp;
}

void fib_node_free(fibheap *node)
{
    free(node->value);
    free(node);
}

fibheap *fib_min(fib_root *heap)
{
    if(heap)
        return heap->min;
    return NULL;
}

void fib_remove_node(fibheap *x, fibheap *y)
{
    if(!x)
        return ;
    
    if(y)
    {
        if(x->right != x)
        {
            y->child = x->right;
            y->child->parent = y;
        }
        else
            y->child = NULL;
    }

    fibheap *lnode, *rnode;
    lnode = x->left;
    rnode = x->right;
    lnode->right = x->right;
    rnode->left = x->left;
}

void fib_add(fibheap *node, fibheap *heap)
{
    fibheap *lnode = NULL;
    if(node == NULL)
        return ;
    
    if(heap == NULL)
    {
        node->left = node;
        node->right = node;
    }
    else if(heap->left == heap)
    {
        heap->left = node;
        heap->right = node;
        node->right = heap;
        node->left = heap;
    }
    else
    {
        lnode = heap->left;
        heap->left = node;
        node->right = heap;
        node->left = lnode;
        lnode->right = node;
    }
}

fib_root *fib_insert(fib_root *heap, int key, char *value)
{
    fibheap *node = NULL;
    node = fib_create(key, value);
    if(heap == NULL)
    {
        heap = malloc(sizeof(fib_root));
        heap->min = NULL;
        heap->nnodes = 0;
    }
    if(!heap)
        return NULL;

    fib_add(node, heap->min);
    
    if(heap->min == NULL || node->key < heap->min->key)
        heap->min = node;
    heap->nnodes += 1;
    return heap;
}

fibheap *fib_link_lists(fibheap *heap1, fibheap *heap2)
{
    if(heap1 == NULL || heap2 == NULL)
        return NULL;
    
    fibheap *left1 = heap1->left;
    fibheap *left2 = heap2->left;
    left1->right = heap2;
    heap2->left = left1;
    heap1->left = left2;
    left2->right = heap1;
    return heap1;
}

fib_root *fib_union(fib_root *heap1, fib_root *heap2)
{
    fib_root *heap = NULL;
    heap = malloc(sizeof(fib_root));

    if(heap)
    {
        heap->min = NULL;
        heap->nnodes = 0;
    }
    else
        return NULL;

    heap->min = fib_link_lists(heap1->min, heap2->min);

    if(heap1->min == NULL || (heap2->min != NULL && heap2->min->key < heap->min->key))
        heap->min = heap2->min;
    heap->nnodes = heap1->nnodes + heap2->nnodes;
    free(heap1);
    free(heap2);
    return heap;
}

void fib_link(fib_root *heap, fibheap *y, fibheap *x)
{
    x->degree += 1;
    fib_remove_node(y, NULL);
    y->parent = x;
    fib_add(y, x->child);
    if(x->child == NULL)
        x->child = y;
    y->mark = false;
}

void fib_consolidate(fib_root *heap)
{
    fibheap **A = NULL;
    int k = 0;
    bool flag = true;
    if(heap->nnodes == 0)
        return ;
    for(int step = 2; step <= heap->nnodes; k++)
        step *= 2;
    
    A = malloc(sizeof(fibheap *) * (k + 1));
    for(int i = 0; i <= k; i++)
        A[i] = NULL;
    
    for(fibheap *w = heap->min; w != heap->min || flag; w = w->right)
    {
        flag = false;
        fibheap *x = w;
        int d = x->degree;
        if(A[d] == x)
            break;
        while(A[d])
        {
            fibheap *y = A[d];
            if(x->key > y->key)
                fib_swap(x, y);
            if(y == heap->min)
                heap->min = x;
            fib_link(heap, y, x);
            A[d] = NULL;
            d++;
        }
        A[d] = x;
    }

    heap->min = NULL;
    for(int i = 0; i <= k; i++)
    {
        if(A[i])
        {
            fib_add(A[i], heap->min);
            if(heap->min == NULL || A[i]->key < heap->min->key)
                heap->min = A[i];
        }
    }
    free(A);
}

fibheap *fib_delete_min(fib_root *heap)
{
    fibheap *z = heap->min;
    if(z == NULL)
        return NULL;
    bool flag = true;

    for(fibheap *x = z->child; x && (x != z->child || flag); x = x->right)
    {
        fib_add(x, z);
        flag = false;
    }
    fib_remove_node(z, NULL);
    if(z == z->right)
        heap->min = NULL;
    else
    {
        heap->min = z->right;
        fib_consolidate(heap);
    }
    heap->nnodes -= 1;

    return z;
}

void fib_cut(fib_root *heap, fibheap *x, fibheap *y)
{
    fib_remove_node(x, y);
    y->degree -= 1;
    fib_add(x, heap->min);
    x->parent = NULL;
    x->mark = false;
}

void fib_cascading_cut(fib_root *heap, fibheap *y)
{
    fibheap *z = y->parent;
    if(z == NULL)
        return ;
    if(y->mark == false)
        y->mark = true;
    else
    {
        fib_cut(heap, y, z);
        fib_cascading_cut(heap, z);
    }
}

void fib_decrease_key(fib_root *heap, fibheap *x, int newkey)
{
    if(newkey > x->key)
        return ;
    x->key = newkey;
    fibheap *y = x->parent;
    if(y != NULL && x->key < y->key)
    {
        fib_cut(heap, x, y);
        fib_cascading_cut(heap, y);
    }
    if(x->key < heap->min->key)
        heap->min = x;
}

fibheap *fib_heap_delete(fib_root *heap, fibheap *x)
{
    fibheap *ptr = NULL;
    fib_decrease_key(heap, x, INT_MIN);
    ptr = fib_delete_min(heap);
    return ptr;
}

void Traverse(fibheap *lnode, int k)
{
    if(lnode == NULL)
        return ;
    bool flag = true;
    for(fibheap *w = lnode; w != lnode || flag; w = w->right)
    {
        printf("level %d: %d |", k, w->key);
        Traverse(w->child, k + 1);
        if(k == 0)
            printf("\n");
        flag = false;
    }
}

void Traverse_del(fibheap *lnode)
{
    if(lnode == NULL)
        return ;
    fibheap *j = NULL;
    lnode->left->right = NULL;
    do
    {
        Traverse_del(lnode->child);
        j = lnode->right;
        fib_node_free(lnode);
        lnode = j;
    } while (j);
    
}


// F(h) = t(h) + 2m(h) 
/*
    insert: O(1)
    union: O(1)
    min: O(1)
    decrese_key: 
*/