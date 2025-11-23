#include "RBTree.h"
#include <sys/time.h>
#include <assert.h>

int getrand(int min, int max)
{
    return (double)rand() / (RAND_MAX + 1.0) * (max - min) + min;
}

double wtime()
{
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

void insert_arr(int *arr, int size)
{
    int n = 1;
    for(int i = 0; i < size; i++)
    {
        arr[i] = n;
        n++;
    }
}

int main()
{
    RBT_root *Tree = NULL;
    int *arr = NULL;
    int index = 0, x;
    double time;
    int size = 100000;
    for(; size <= 1000000; size += 100000)
    {
        index = 0;
        printf("SIZE: %d\n", size);
        Tree = malloc(sizeof(RBT_root *));
        assert(Tree && "Can't allocate memory for RBT_root\n");
        Tree->root = NULL;

        arr = malloc(sizeof(int) * size);
        assert(arr && "Can't allocate memory for array\n");

        insert_arr(arr, size);

        time = wtime();

        for(; index < size; index++)
            RBTree_Add(Tree, arr[index], 'R'); 
        time = wtime() - time;
        printf("Add(): %lf\n", time);

        index = getrand(1, size);
        time = wtime();
        for(int i = 0; i < 1000; i++)
        {
            RBTree_lookup(Tree, index);
            index = getrand(1, size);
        }
        time = wtime() - time;
        printf("Lookup(): %lf\n", time);

        time = wtime();
        for(int i = 0; i < 1000; i++)
        {
            x = getrand(1, size);
            RBTree_Delete(Tree, x);
        }
        time = wtime() - time;
        printf("Delete(): %lf\n", time);

        x = RBTree_level_black(Tree->root, 0);
        if(x == 0)
        {
            printf("Нарушение 5-ого свойства кч дерева\n");
            return 0;
        }
        else
            printf("Black height: %d\n", x);
        RBTree_level_left(Tree->root, 0);
        RBTree_level_right(Tree->root, 0);

        TraverseInorder_delete(Tree, Tree->root);
        free(Tree->leaf);
        free(Tree);
        printf("\n\n\n");
    }



    size = 50;
    index = 0;

    Tree = malloc(sizeof(RBT_root *));
    assert(Tree && "Can't allocate memory for RBT_root\n");

    arr = malloc(sizeof(int) * size);
    assert(arr && "Can't allocate memory for array\n");

    insert_arr(arr, size);


    for(; index < size; index++)
        RBTree_Add(Tree, arr[index], 'R');

    TraverseInoder_show(Tree, Tree->root, 0);
    printf("Удаление ключей: ");
    for(int i = 0; i < 14; i++)
    {
        x = getrand(1, size);
        printf("%d ", x);
        RBTree_Delete(Tree, x);
    }
    printf("\n");

    TraverseInoder_show(Tree, Tree->root, 0);
    if(Tree->root == NULL)
        printf("null\n");

    x = RBTree_level_black(Tree->root, 0);
    if(x == 0)
    {
        printf("Нарушение 5-ого свойства кч дерева\n");
        return 0;
    }
    else
        printf("Black height: %d\n", x);
    RBTree_level_left(Tree->root, 0);
    RBTree_level_right(Tree->root, 0);

    TraverseInorder_delete(Tree, Tree->root);
    free(Tree->leaf);
    free(Tree);

    return 0;
}