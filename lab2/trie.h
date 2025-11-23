#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct tree
{
    struct tree * parent;
    struct tree * left;
    struct tree * right;
    void *t;
    char color;
    int key;
} rbtree;

typedef struct ROOT
{
    rbtree *root;
    rbtree *leaf;
}RBT_root;

typedef struct Trie
{
    char *value;
    char ch;
    bool check;
    RBT_root *child;
}trie;

rbtree *RBTree_Create(trie *t, char color);

rbtree *RBTree_Max(RBT_root *T,rbtree *node);

rbtree *RBTree_Min(RBT_root *T, rbtree *node);

rbtree *RBTree_lookup(RBT_root *T, int key);

void RBTree_Add(RBT_root *root, trie *t);

void RBTree_Delete(RBT_root *T, int key);

void TraverseInoder_show(RBT_root *T, rbtree *tree, int level);

void RBTree_level_left(rbtree *tree, int level);

void RBTree_level_right(rbtree *tree, int level);

int RBTree_level_black(rbtree *tree, int black);

void TraverseInorder_delete(RBT_root *T, rbtree *tree);

char *trie_lookup(trie *root, char *key);

trie *trie_add(trie *root, char *key, char *value);

void trie_print(trie *root, int level);

char *trie_min(trie *root);

char *trie_max(trie *root);

trie *trie_delete(trie *root, char *key);

void trie_free(trie *root);