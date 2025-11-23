#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>
#include <sys/time.h>
#define OVERLAY_SIZE 1000000
#define HASHTAB_SIZE 200003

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

typedef struct ListNode
{
    char *key;
    char *value;
    struct ListNode *next;
}listnode;

typedef struct NODE
{
    listnode **hashtable_data;
    RBT_root *id_list;
    struct NODE *right;
    struct NODE *left;
    char *key;
    int size;
}Node;

rbtree *RBTree_Create(Node *x, char color);

rbtree *RBTree_Max(RBT_root *T,rbtree *node);

rbtree *RBTree_Min(RBT_root *T, rbtree *node);

rbtree *RBTree_lookup(RBT_root *T, int key);

void RBTree_Add(RBT_root *T, Node *x);

void RBTree_Delete(RBT_root *T, int key);

int TraverseInoder_show(RBT_root *T, rbtree *tree, int level, int k);

void RBTree_level_left(rbtree *tree, int level);

void RBTree_level_right(rbtree *tree, int level);

int RBTree_level_black(rbtree *tree, int black);

void TraverseInorder_delete(RBT_root *T, rbtree *tree);

listnode **hashtab_create(int size);

unsigned int hashf(char *s, int hashtab_size);

listnode *hashtab_lookup(listnode **hashtab, char *key, int hashtab_size);

void hashtab_add(listnode **hashtab, char *key, char *value, int hashtab_size);

void hashtab_delete(listnode **hashtab, char *key, int hashtab_size);

Node *node_create(char *id);

Node *node_lookup(Node *n, char *key);

void update_node_list(Node *start);

void node_add(Node *start, char *key);

Node *node_delete(Node *start, char *key);

char *lookup_key_in_overlay(Node *start, char *key);

void add_key_in_overlay(Node *start, char *key, char *value);

void delete_key_in_overlay(Node *start, char *key);

void free_overlay(Node *start);