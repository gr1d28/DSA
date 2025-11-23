#include "DHT.h"

rbtree *RBTree_Create(Node *x, char color)
{
    rbtree *v = NULL;
    v = (rbtree *)malloc(sizeof(rbtree));
    if(v)
    {
        v->parent = NULL;
        v->right = NULL;
        v->left = NULL;
        v->color = color;
        if(x)
        {
            v->t = x;
            v->key = hashf(x->key, OVERLAY_SIZE);
        }
        else
        {
            v->t = NULL;
            v->key = -1;
        }
    }
    return v;
}

void RBTree_Rotate_Left(RBT_root *root, rbtree *node)
{
    rbtree *y = node->right;
    node->right = y->left;

    if(y->left)
        y->left->parent = node;

    y->parent = node->parent;
    if(node->parent)
    {
        if(node == node->parent->left)
            node->parent->left = y;
        else
            node->parent->right = y;
    }
    else
    {
        root->root = y;
        y->parent = NULL;
    }

    node->parent = y;
    y->left = node;
}

void RBTree_Rotate_Right(RBT_root *root, rbtree *node)
{
    rbtree *y = node->left;
    node->left = y->right;

    if(y->right)
        y->right->parent = node;
    y->parent = node->parent;
    if(node->parent)
    {
        if(node == node->parent->left)
            node->parent->left = y;
        else
            node->parent->right = y;
    }
    else
    {
        root->root = y;
        y->parent = NULL;
    }

    node->parent = y;
    y->right = node;
}

rbtree *RBTree_Max(RBT_root *T, rbtree *node)
{
    while(node->right != T->leaf)
        node = node->right;

    return node;
}

rbtree *RBTree_Min(RBT_root *T, rbtree *node)
{
    while(node->left != T->leaf)
        node = node->left;

    return node;
}

void RBTree_Transplant(RBT_root *T, rbtree *u, rbtree *v)
{
    if(u->parent == NULL)
        T->root = v;
    else if(u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    if(v)
        v->parent = u->parent;
}

rbtree *RBTree_lookup(RBT_root *T, int key)
{
    rbtree *root = T->root;
    while(root != T->leaf)
    {
        if(root->key > key)
            root = root->left;
        else if(root->key < key)
            root = root->right;
        else
            return root;
    }
    return NULL;
}

void RBTree_Add_Fixup(RBT_root *T, rbtree *node)
{
    rbtree *parent, *grand, *uncle;

    while(node != T->root && node->parent->color == 'R')
    {
        parent = node->parent;
        grand = parent->parent;
        if(grand->key > parent->key)
            uncle = grand->right;
        else
            uncle = grand->left;

        if(parent == grand->left)
        {
            if(uncle && uncle->color == 'R')        //Первый случай
            {
                uncle->color = 'B';
                parent->color = 'B';
                grand->color = 'R';
                node = grand;
            }
            else
            {
                if(node == parent->right)           //Второй случай
                {
                    node = parent;
                    RBTree_Rotate_Left(T, node);
                    parent = node->parent;
                    grand = parent->parent;
                }
                parent->color = 'B';                //Третий случай
                grand->color = 'R';
                RBTree_Rotate_Right(T, grand);
            }
        }
        else
        {
            if(uncle && uncle->color == 'R')
            {
                uncle->color = 'B';
                parent->color = 'B';
                grand->color = 'R';
                node = grand;
            }
            else
            {
                if(node == parent->left)
                {
                    node = parent;
                    RBTree_Rotate_Right(T, node);
                    parent = node->parent;
                    grand = parent->parent;
                }
                parent->color = 'B';
                grand->color = 'R';
                RBTree_Rotate_Left(T, grand);
            }
        }
    }
    if(T->root->parent)
        T->root = T->root->parent;
    T->root->color = 'B';
}

void RBTree_Add(RBT_root *T, Node *x)
{
    if(T->root == NULL)
    {
        T->root = RBTree_Create(x, 'B');
        T->leaf = RBTree_Create(NULL, 'B');
        T->root->right = T->leaf;
        T->root->left = T->leaf;
        return ;
    }
    
    rbtree *node = NULL, *tree = NULL, *next = NULL;
    int key = hashf(x->key, OVERLAY_SIZE);
    next = T->root;

    while(next->key != -1)
    {
        tree = next;

        if(tree->key > key)
            next = tree->left;
        else if(tree->key < key)
            next = tree->right;
        else
            return ;
    }
    node = RBTree_Create(x, 'R');

    if(tree->key > key)
    {
        tree->left = node;
        node->parent = tree;
    }
    else
    {
        tree->right = node;
        node->parent = tree;
    }
    node->right = T->leaf;
    node->left = T->leaf;
    RBTree_Add_Fixup(T, node);
}

void RBTree_Delete_Fixup(RBT_root *T, rbtree *node)
{
    rbtree *y;
    while(node != T->root && node->color == 'B')
    {
        if(node == node->parent->left)
        {
            y = node->parent->right;
            if(y->color == 'R')                                         //Случай 1
            {
                y->color = 'B';
                node->parent->color = 'R';
                RBTree_Rotate_Left(T, node->parent);
                y = node->parent->right;
            }
            if(y != T->leaf && y->left->color == 'B' && y->right->color == 'B')             //Случай 2
            {
                y->color = 'R';
                node = node->parent;
            }
            else                                                            
            {
                if(y != T->leaf)
                {
                    if(y->right->color == 'B')                          //Случай 3
                    {
                        y->left->color = 'B';
                        y->color = 'R';
                        RBTree_Rotate_Right(T, y);
                        y = node->parent->right;
                    }
                    y->color = node->parent->color;                             //Случай 4
                    node->parent->color = 'B';
                    if(y->right)
                        y->right->color = 'B';
                    RBTree_Rotate_Left(T, node->parent);
                    node = T->root;
                }
            }
        }
        else
        {
            y = node->parent->left;
            if(y->color == 'R')
            {
                y->color = 'B';
                node->parent->color = 'R';
                RBTree_Rotate_Right(T, node->parent);
                y = node->parent->right;
            }
            if(y != T->leaf && y->left->color == 'B' && y->right->color == 'B')
            {
                y->color = 'R';
                node = node->parent;
            }
            else
            {
                if(y != T->leaf)
                {
                    if(y->left->color == 'B')
                    {
                        y->right->color = 'B';
                        y->color = 'R';
                        RBTree_Rotate_Left(T, y);
                        y = node->parent->left;
                    }
                    y->color = node->parent->color;
                    node->parent->color = 'B';
                    if(y->left)
                        y->left->color = 'B';
                    RBTree_Rotate_Right(T, node->parent);
                    node = T->root;
                }
            }
        }
    }
    node->color = 'B';
}

void RBTree_Delete(RBT_root *T, int key)
{
    rbtree *node = NULL, *y = NULL, *x = NULL;
    char ycolor;
    node = RBTree_lookup(T, key);

    if(node == NULL)
        return ;

    y = node;
    ycolor = y->color;

    if(node->left == T->leaf)
    {
        x = node->right;
        RBTree_Transplant(T, node, node->right);
    }
    else if(node->right == T->leaf)
    {
        x = node->left;
        RBTree_Transplant(T, node, node->left);
    }
    else
    {
        y = RBTree_Min(T, node->right);
        ycolor = y->color;
        x = y->right;
        if(y->parent == node)
            x->parent = y;
        else
        {
            RBTree_Transplant(T, y, y->right);
            y->right = node->right;
            y->right->parent = y;
        }
        RBTree_Transplant(T, node, y);
        y->left = node->left;
        y->left->parent = y;
        y->color = node->color;
    }
    free(node);
    if(ycolor == 'B')
        RBTree_Delete_Fixup(T, x);
}

int TraverseInoder_show(RBT_root *T, rbtree *tree, int level, int k)
{
    if(tree != T->leaf)
    {
        k++;
        k = TraverseInoder_show(T, tree->right, level + 1, k);

        for(int i = 0; i < level; i++)
            printf("\t");
            
        if(level == 0)
            printf("0>%d%c\n", tree->key, tree->color);
        else
            printf(" %d>%d%c\n", level, tree->key, tree->color);
        
        k = TraverseInoder_show(T, tree->left, level + 1, k);
    }
    return k;
}

void RBTree_level_left(rbtree *tree, int level)
{
    level++;
    if(tree->left)
        RBTree_level_left(tree->left, level);
    else
        printf("Left: %d\n", level);
}

void RBTree_level_right(rbtree *tree, int level)
{
    level++;
    if(tree->right)
        RBTree_level_right(tree->right, level);
    else
        printf("Right: %d\n", level);
}

int RBTree_level_black(rbtree *tree, int black)
{
    int right, left;
    if(tree->color == 'B')
        black++;
    right = left = black;
    if(tree->right)
        right = RBTree_level_black(tree->right, black);
    if(tree->left)
        left = RBTree_level_black(tree->left, black);

    if(!right || !left)
        return 0;
    
    if(right != left)
        return 0;
    
    return right;
}

void TraverseInorder_delete(RBT_root *T, rbtree *tree)
{
    if(tree != T->leaf)
    {
        TraverseInorder_delete(T, tree->left);
        TraverseInorder_delete(T, tree->right);
        free(tree);
    }
}

/*
    2^bh(x) - 1 = 1

    (2^(bh(x) - 1) - 1) + (2^(bh(x) - 1) - 1) + 1 = 2^bh(x) - 1

    y >= 2^bh(x) - 1
    log2(y + 1) >= bh(x)    bh(x) >= h / 2
    h <= 2log2(y + 1)


*/





// int main()
// {
//     RBT_root *Tree = NULL;
//     int x;
//     Tree = malloc(sizeof(RBT_root *));
//     if(Tree == NULL)
//     {
//         printf("Error allocate for RBT_root *Tree\n");
//         return -1;
//     }

//     RBTree_Add(Tree, 24, 'R');
//     RBTree_Add(Tree, 13, 'R');
//     RBTree_Add(Tree, 14, 'R');
//     RBTree_Add(Tree, 11, 'R');
//     RBTree_Add(Tree, 25, 'R');
//     RBTree_Add(Tree, 20, 'R');
//     RBTree_Add(Tree, 26, 'R');
//     TraverseInoder_show(Tree, Tree->root, 0);

//     x = RBTree_level_black(Tree->root, 0);
//     if(x == 0)
//     {
//         printf("Нарушение 5-ого свойства кч дерева\n");
//         return 0;
//     }

//     printf("\n\n\n");
//     RBTree_Delete(Tree, 24);
//     TraverseInoder_show(Tree, Tree->root, 0);
//     printf("\n\n\n");
//     RBTree_Delete(Tree, 25);
//     TraverseInoder_show(Tree, Tree->root, 0);
//     printf("\n\n\n");
//     TraverseInoder_show(Tree, Tree->root, 0);
//     RBTree_Delete(Tree, 14);
//     printf("\n\n\n");
//     TraverseInoder_show(Tree, Tree->root, 0);
//     printf("\n\n\n");

//      x = RBTree_level_black(Tree->root, 0);
//     if(x == 0)
//     {
//         printf("Нарушение 5-ого свойства кч дерева\n");
//         return 0;
//     }
    
//     TraverseInorder_delete(Tree, Tree->root);
//     free(Tree);

//     return 0;
// }