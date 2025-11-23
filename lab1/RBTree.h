#include <stdlib.h>
#include <stdio.h>

typedef struct tree
{
    struct tree * parent;
    struct tree * left;
    struct tree * right;
    char color;
    int key;
} rbtree;

typedef struct ROOT
{
    rbtree *root;
    rbtree *leaf;
}RBT_root;

rbtree *RBTree_Create(int key, char color);

rbtree *RBTree_Max(RBT_root *T,rbtree *node);

rbtree *RBTree_Min(RBT_root *T, rbtree *node);

rbtree *RBTree_lookup(RBT_root *T, int key);

void RBTree_Add(RBT_root *root, int key, char color);

void RBTree_Delete(RBT_root *T, int key);

void TraverseInoder_show(RBT_root *T, rbtree *tree, int level);

void RBTree_level_left(rbtree *tree, int level);

void RBTree_level_right(rbtree *tree, int level);

int RBTree_level_black(rbtree *tree, int black);

void TraverseInorder_delete(RBT_root *T, rbtree *tree);