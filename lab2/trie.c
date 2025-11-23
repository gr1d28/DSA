#include <string.h>
#include "trie.h"

trie *trie_create()
{
    trie *node = NULL;
    node = malloc(sizeof(trie));
    if(node == NULL)
        return NULL;
    node->ch = '\0';
    node->check = false;
    node->value = NULL;
    node->child = malloc(sizeof(RBT_root));
    if(node->child)
    {
        node->child->leaf = NULL;
        node->child->root = NULL;
    }
    else
        return NULL;

    return node;
}

char *str_dup(char *value)
{
    char *v = malloc(sizeof(char) * strlen(value));
    v = strcpy(v, value);
    return v;
}

void trie_free_node(trie *node)
{
    if(node->child)
    {
        if(node->child->leaf)
            free(node->child->leaf);
        free(node->child);
    }
    if(node->check)
        free(node->value);
    free(node);
}

char *trie_lookup(trie *root, char *key)
{
    trie *node = NULL;
    rbtree *rbt = NULL;

    for(node = root; *key != '\0'; key++)
    {
        rbt = RBTree_lookup(node->child, *key);
        if(rbt)
            node = rbt->t;
        else
            return NULL;
    }
    if(node->check)
        return node->value;
    return NULL;
}

trie *trie_add(trie *root, char *key, char *value)
{
    if(root == NULL)
        root = trie_create();


    trie *node = NULL, *parent = NULL;
    rbtree *rbt = NULL;

    for(parent = root; *key != '\0'; key++)
    {
        rbt = RBTree_lookup(parent->child, *key);
        if(rbt)
            parent = rbt->t;
        else
        {
            node = trie_create();
            node->ch = *key;
            RBTree_Add(parent->child, node);
            parent = node;
        }
    }
    if(parent->check)
        free(parent->value);
    parent->value = str_dup(value);
    parent->check = true;
    return root;
}

trie *trie_delete_dfs(trie *root, char *key, bool *found)
{
    rbtree *rbt = NULL;
    trie *node = NULL;

    if(*(key + 1) == '\0' && root->check)
        *found = true;

    if(!(*found))
    {
        rbt = RBTree_lookup(root->child, *(key + 1));
        if(rbt)
            node = trie_delete_dfs(rbt->t, key + 1, found);
        else
            return root;
    }

    if(*found)
    {
        if(root->child->root == root->child->leaf)
        {
            trie_free_node(root);
            return NULL;
        }
        if(node == NULL && *(key + 1) != '\0')
        {
            RBTree_Delete(root->child, rbt->key);
            if(root->child->root == root->child->leaf)
            {
                trie_free_node(root);
                return NULL;
            }
        }
        else
        {
            if(root->check && *(key + 1) == '\0')
            {
                root->check = false;
                free(root->value);
            }
        }
    }

    return root;
}

trie *trie_delete(trie *root, char *key)
{
    trie *x = NULL;
    rbtree *rbt = NULL;
    bool found = false;
    rbt = RBTree_lookup(root->child, *key);
    if(rbt)
        x = trie_delete_dfs(rbt->t, key, &found);
    else
        return root;
    if(x == NULL)
        RBTree_Delete(root->child, *key);
    return root;
}

rbtree *traverse(RBT_root *v, rbtree *node)
{
    if(node == NULL)
        return v->root;
    if(node->left != v->leaf)
        return node->left;
    if(node->right != v->leaf)
        return node->right;
    while(node->parent)
    {
        if(node == node->parent->left && node->parent->right != v->leaf)
        {
            node = node->parent;
            break;
        }
        else
            node = node->parent;
    }
    if(node->parent)
        return node->right;
    return NULL;
}

void trie_print(trie *root, int level)
{
    rbtree *node = NULL;
    if(root->check)
        printf("%d:%s\n", level, root->value);
    if(root->child->root == root->child->leaf)
        return ;
    level += 1;
    while(1)
    {
        node = traverse(root->child, node);
        if(node == NULL)
            break;
        if(node && node != root->child->leaf)
            trie_print(node->t, level);
        else
            break;
    }
}

char *trie_min(trie *root)
{
    trie *node = root;
    rbtree *rbt = NULL;
    while(node->child->root)
    {
        rbt = RBTree_Min(node->child, node->child->root);
        node = rbt->t;
    }
    return node->value;
}

char *trie_max(trie *root)
{
    trie *node = root;
    rbtree *rbt = NULL;
    while(node->child->root)
    {
        rbt = RBTree_Max(node->child, node->child->root);
        node = rbt->t;
    }
    return node->value;
}

void trie_free(trie *root)
{
    while(root->child->root != root->child->leaf)
    {
        trie_free(root->child->root->t);
        RBTree_Delete(root->child, root->child->root->key);
    }
    trie_free_node(root);
}