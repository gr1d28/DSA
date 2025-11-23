#include "DHT.h"

void hashtab_init(listnode **hashtab, int hashtab_size)
{
    for(int i = 0; i < hashtab_size; i++)
        hashtab[i] = NULL;
}

listnode **hashtab_create(int size)
{
    listnode **hashtab = NULL;
    if((hashtab = (listnode **)malloc(sizeof(listnode *) * size)) == NULL)
        return NULL;
    hashtab_init(hashtab, size);
    return hashtab;
}

unsigned int hashf(char *s, int hashtab_size)
{
    unsigned int h = 0, hash_mul = 31;
    while (*s)
        h = h * hash_mul + (unsigned int)*s++;
    return h % hashtab_size;
}

listnode *hashtab_lookup(listnode **hashtab, char *key, int hashtab_size)
{
    listnode *node = NULL;

    int index = hashf(key, hashtab_size);
    for(node = hashtab[index]; node != NULL; node = node->next)
    {
        if(strcmp(key, node->key) == 0)
            return node;
    }
    return NULL;
}

void hashtab_add(listnode **hashtab, char *key, char *value, int hashtab_size)
{
    listnode *node = NULL;
    int index = hashf(key, hashtab_size);
    if((node = malloc(sizeof(listnode))) == NULL)
        return ;
    node->key = malloc(sizeof(char) * strlen(key));
    node->value = malloc(sizeof(char) * strlen(value));
    node->key = strcpy(node->key, key);
    node->value = strcpy(node->value, value);
    node->next = hashtab[index];
    hashtab[index] = node;
}

void hashtab_delete(listnode **hashtab, char *key, int hashtab_size)
{
    listnode *node = NULL, *prev = NULL;
    int index = hashf(key, hashtab_size);
    for(node = hashtab[index]; node != NULL; node = node->next)
    {
        if(strcmp(key, node->key) == 0)
        {
            if(prev == NULL)
                hashtab[index] = node->next;
            else
                prev->next = node->next;
            free(node->key);
            free(node->value);
            free(node);
            return ;
        }
        prev = node;
    }
}

void hashtab_free(listnode **hashtab, int hashtab_size)
{
    listnode *x = NULL, *next = NULL;
    for(int i = 0; i < hashtab_size; i++)
    {
        if(hashtab[i] == NULL)
            continue;
        x = hashtab[i];
        while(x)
        {
            next = x->next;
            free(x->key);
            free(x->value);
            free(x);
            x = next;
        }
    }
}

Node *node_create(char *id)
{
    Node *x = NULL;
    if((x = (Node *)malloc(sizeof(Node))) == NULL)
        return NULL;
    x->hashtable_data = NULL;
    x->id_list = NULL;
    x->key = NULL;
    
    if((x->hashtable_data = hashtab_create(HASHTAB_SIZE)) == NULL)
    {
        free(x);
        return NULL;
    }

    if((x->id_list = (RBT_root *)malloc(sizeof(RBT_root))) == NULL)
    {
        free(x->hashtable_data);
        free(x);
        return NULL;
    }
    x->id_list->root = NULL;
    x->id_list->leaf = NULL;
    if((x->key = malloc(sizeof(char) * strlen(id))) == NULL)
    {
        free(x->hashtable_data);
        free(x->id_list);
        free(x);
        return NULL;
    }
    x->left = x;
    x->right = x;
    x->key = strcpy(x->key, id);
    x->size = HASHTAB_SIZE;
    
    return x;
}

int dist_for_circle(int server, int key)
{
    int clockwise, counterclockwise;

    clockwise = server - key;
    if(clockwise < 0)
        clockwise = OVERLAY_SIZE + clockwise + 1;

    counterclockwise = key - server;
    if(counterclockwise < 0)
        counterclockwise = OVERLAY_SIZE + counterclockwise + 1;
    
    return clockwise < counterclockwise ? clockwise : counterclockwise;
}

rbtree *distance(RBT_root *root, rbtree *tree, int id)
{
    if(root->root == NULL)
        return NULL;
    int dis, left_dis, right_dis;
    left_dis = right_dis = OVERLAY_SIZE;
    rbtree *left = NULL, *right = NULL, *ans = tree;
    dis = dist_for_circle(tree->key, id);
    if(tree != root->leaf)
    {
        right = distance(root, tree->right, id);
        left = distance(root, tree->left, id);
        if(right != root->leaf)
        {
            right_dis = dist_for_circle(right->key, id);
            if(right_dis < dis)
            {
                dis = right_dis;
                ans = right;
            }
        }
        if(left != root->leaf)
        {
            left_dis = dist_for_circle(left->key, id);
            if(left_dis < dis)
            {
                dis = left_dis;
                ans = left;
            }
        }
    }
    return ans;
}

Node *node_lookup(Node *n, char *key)
{
    if(n == NULL)
        return NULL;
    rbtree *tree_next = NULL;
    Node *this = n;
    int id = hashf(n->key, OVERLAY_SIZE);
    int key_hash = hashf(key, OVERLAY_SIZE);
    int dist = dist_for_circle(id, key_hash);

    while(1)
    {
        tree_next = distance(this->id_list, this->id_list->root, key_hash);
        if(tree_next == NULL)
            break;
        int diff = dist_for_circle(tree_next->key, key_hash);

        if(diff >= dist)
            break;
        this = tree_next->t;
        dist = diff;
    }
    return this;
}

void updating_routing_paths_clockwise(Node *new_node, Node *start)
{
    Node *next = start;
    int id = hashf(new_node->key, OVERLAY_SIZE);
    int end = id + (OVERLAY_SIZE / 2);
    int m = 1, this_hash, k = 1;
    bool flag = false;
    this_hash = hashf(next->key, OVERLAY_SIZE);
    if(end > OVERLAY_SIZE)
    {
        end = end - OVERLAY_SIZE + 1;
        flag = true;
    }
    while(1)
    {
        if(flag == true)
        {
            if(this_hash < id && this_hash > end)
                break;
        }
        else
        {
            if(this_hash < id || this_hash > end)
                break;
        }

        if(m == k)
        {
            RBTree_Add(new_node->id_list, next);
            RBTree_Add(next->id_list, new_node);
            k *= 2;
        }
        m++;
        next = next->right;
        this_hash = hashf(next->key, OVERLAY_SIZE);
        if(this_hash == id)
            break;
    }
}

void updating_routing_paths_counterclockwise(Node *new_node, Node *start)
{
    Node *next = start;
    int id = hashf(new_node->key, OVERLAY_SIZE);
    int end = id - (OVERLAY_SIZE / 2);
    int m = 1, this_hash, k = 1;
    bool flag = false;
    this_hash = hashf(next->key, OVERLAY_SIZE);
    if(end < 0)
    {
        end = OVERLAY_SIZE + end + 1;
        flag = true;
    }
    while(1)
    {
        if(flag == true)
        {
            if(this_hash > id && this_hash < end)
                break;
        }
        else
        {
            if(this_hash > id || this_hash < end)
                break;
        }


        if(m == k)
        {
            RBTree_Add(new_node->id_list, next);
            RBTree_Add(next->id_list, new_node);
            k *= 2;
        }
        m++;
        next = next->left;
        this_hash = hashf(next->key, OVERLAY_SIZE);
        if(this_hash == id)
            break;
    }
}

void update_node(Node *start)
{
    Node *n = NULL;
    TraverseInorder_delete(start->id_list, start->id_list->root);
    free(start->id_list->leaf);
    start->id_list->root = NULL;
    start->id_list->leaf = NULL;
    int id = hashf(start->key, OVERLAY_SIZE);
    int end = id - (OVERLAY_SIZE / 2);
    int m = 1, this_hash, k = 1;
    bool flag = false;
    n = start->left;
    this_hash = hashf(n->key, OVERLAY_SIZE);
    if(end < 0)
    {
        end = end + OVERLAY_SIZE + 1;
        flag = true;
    }
    while(1)
    {
        if(flag == true)
        {
            if(this_hash > id && this_hash < end)
                break;
        }
        else
        {
            if(this_hash > id || this_hash < end)
                break;
        }

        if(m == k)
        {
            RBTree_Add(start->id_list, n);
            k *= 2;
        }
        m++;
        n = n->left;
        this_hash = hashf(n->key, OVERLAY_SIZE);
        if(this_hash == id)
            break;
    }
    if((id + (OVERLAY_SIZE / 2)) > OVERLAY_SIZE)
        flag = true;
    n = start->right;
    this_hash = hashf(n->key, OVERLAY_SIZE);
    m = 1;
    k = 1;
    while(1)
    {
        if(flag == true)
        {
            if(this_hash < id && this_hash > end)
                break;
        }
        else
        {
            if(this_hash < id || this_hash > end)
                break;
        }

        if(m == k)
        {
            RBTree_Add(start->id_list, n);
            k *= 2;
        }
        m++;
        n = n->right;
        this_hash = hashf(n->key, OVERLAY_SIZE);
        if(this_hash == id)
            break;
    }
}

void update_node_list(Node *start)
{
    Node *this = start;
    if(this->right != this)
    {
        update_node(this);
        this = this->right;
    }
    while(this != start)
    {
        update_node(this);
        this = this->right;
    }
}

void node_add(Node *start, char *key)
{
    Node *x = NULL, *y = NULL, *new_node = NULL;
    int id_new = hashf(key, OVERLAY_SIZE);
    x = node_lookup(start, key);
    int id_x = hashf(x->key, OVERLAY_SIZE);
    int id_y;
    if(id_new == id_x)
        return ;

    int clockwise, counterclockwise;
    clockwise = id_x - id_new;
    if(clockwise < 0)
        clockwise = OVERLAY_SIZE + clockwise + 1;

    counterclockwise = id_new - id_x;
    if(counterclockwise < 0)
        counterclockwise = OVERLAY_SIZE + counterclockwise + 1;
    
    if(clockwise < counterclockwise) //Искать сервер против часовой
        y = x->left;
    else                               //Искать по часовой
        y = x->right;
    if(y == x)
    {
        new_node = node_create(key);
        int border_clockwise = id_new + (clockwise / 2);
        int border_counterclockwise = id_new - (counterclockwise / 2);
        if(border_clockwise > OVERLAY_SIZE)
            border_clockwise -= OVERLAY_SIZE + 1;
        if(border_counterclockwise < 0)
            border_counterclockwise = OVERLAY_SIZE + border_counterclockwise + 1;
        new_node->hashtable_data = hashtab_create(HASHTAB_SIZE);
        for(int i = 0; i < x->size; i++)
        {
            listnode *z = NULL;
            if((z = x->hashtable_data[i]) == NULL)
                continue;
            while(z != NULL)
            {
                int hash = hashf(z->key, OVERLAY_SIZE);
                if(hash <= border_clockwise && hash > border_counterclockwise)     //Ищем ключ в области new_node overlay
                {
                    listnode *del = z;
                    z = z->next;
                    hashtab_add(new_node->hashtable_data, del->key, del->value, HASHTAB_SIZE);
                    hashtab_delete(x->hashtable_data, del->key, HASHTAB_SIZE);
                }
                else
                    z = z->next;
            }
        }
        RBTree_Add(x->id_list, new_node);
        RBTree_Add(new_node->id_list, x);
        x->left = new_node;
        x->right = new_node;
        new_node->left = x;
        new_node->right = x;
    }
    else
    {
        int border_clockwise, border_counterclockwise;
        if(clockwise < counterclockwise)
        {
            id_y = hashf(y->key, OVERLAY_SIZE);
            int c = id_new - id_y;
            if(c < 0)
                c = OVERLAY_SIZE + c + 1;

            border_clockwise = id_x - (clockwise / 2);
            border_counterclockwise = id_y + (c / 2);
        }
        else
        {
            id_y = hashf(y->key, OVERLAY_SIZE);
            int c = id_y - id_new;
            if(c < 0)
                c = OVERLAY_SIZE + c + 1;

            border_clockwise = id_y - (c / 2);
            border_counterclockwise = id_x + (counterclockwise / 2);
        }
        if(id_new == id_y)
            return ;
        if(border_clockwise < 0)
                border_clockwise = OVERLAY_SIZE + border_clockwise + 1;
        if(border_counterclockwise < 0)
            border_counterclockwise = OVERLAY_SIZE + border_counterclockwise + 1;
        if(border_clockwise > OVERLAY_SIZE)
            border_clockwise -= OVERLAY_SIZE + 1;
        if(border_counterclockwise > OVERLAY_SIZE)
            border_counterclockwise -= OVERLAY_SIZE + 1;

        new_node = node_create(key);
        for(int i = 0; i < x->size; i++)
        {
            listnode *z = NULL;
            if((z = x->hashtable_data[i]) == NULL)
                continue;
            while(z != NULL)
            {
                int hash = hashf(z->key, OVERLAY_SIZE);
                if(hash <= border_clockwise && hash >= border_counterclockwise)
                {
                    listnode *del = z;
                    z = z->next;
                    hashtab_add(new_node->hashtable_data, del->key, del->value, HASHTAB_SIZE);
                    hashtab_delete(x->hashtable_data, del->key, HASHTAB_SIZE);
                }
                else
                {
                    z = z->next;
                }
            }
        }
        for(int i = 0; i < y->size; i++)
        {
            listnode *z = NULL;
            if((z = y->hashtable_data[i]) == NULL)
                continue;
            while(z != NULL)
            {
                int hash = hashf(z->key, OVERLAY_SIZE);
                if(hash <= border_clockwise && hash >= border_counterclockwise)
                {
                    listnode *del = z;
                    z = z->next;
                    hashtab_add(new_node->hashtable_data, del->key, del->value, HASHTAB_SIZE);
                    hashtab_delete(y->hashtable_data, del->key, HASHTAB_SIZE);
                }
                else
                    z = z->next;
            }
        }
        if(clockwise < counterclockwise)
        {
            new_node->right = x;
            new_node->left = y;
            x->left = new_node;
            y->right = new_node;
            updating_routing_paths_clockwise(new_node, x);
            updating_routing_paths_counterclockwise(new_node, y);
        }
        else
        {
            new_node->right = y;
            new_node->left = x;
            x->right = new_node;
            y->left = new_node;
            updating_routing_paths_clockwise(new_node, y);
            updating_routing_paths_counterclockwise(new_node, x);
        }
    }
}

void TraverseInorder_free(RBT_root *T, rbtree *tree, int id)
{
    Node *t = NULL;
    if(tree != T->leaf)
    {
        TraverseInorder_free(T, tree->left, id);
        TraverseInorder_free(T, tree->right, id);
        t = tree->t;
        RBTree_Delete(t->id_list, id);
        free(tree);
    }
}

Node *node_delete(Node *start, char *key)
{
    if(start == NULL)
        return NULL;
    Node *node = NULL, *x = NULL, *y = NULL, *ret = start;
    node = node_lookup(start, key);
    if(node == start)
        ret = start->id_list->root->t;

    x = node->right;
    y = node->left;
    if(x == node && y == node)
    {
        hashtab_free(node->hashtable_data, node->size);
        free(node->id_list);
        free(node->key);
        free(node);
        ret = NULL;
    }
    else if(x == y)
    {
        listnode *this = NULL, *next = NULL;
        for(int i = 0; i < node->size; i++)
        {
            if((this = node->hashtable_data[i]) == NULL)
                continue;
            while(x)
            {
                next = this->next;
                hashtab_add(x->hashtable_data, this->key, this->value, HASHTAB_SIZE);
                hashtab_delete(node->hashtable_data, this->key, HASHTAB_SIZE);
                this = next;
            }
        }
        hashtab_free(node->hashtable_data, node->size);
        TraverseInorder_free(node->id_list, node->id_list->root, hashf(node->key, OVERLAY_SIZE));
        free(node->id_list);
        free(node->key);
        free(node);
        x->right = x;
        x->left = x;
    }
    else
    {
        listnode *this = NULL, *next = NULL;
        int id_x, id_y, this_node_id, key_hash;
        id_x = hashf(x->key, OVERLAY_SIZE);
        id_y = hashf(y->key, OVERLAY_SIZE);
        this_node_id = hashf(node->key, OVERLAY_SIZE);
        for(int i = 0; i < node->size; i++)
        {
            if((this = node->hashtable_data[i]) == NULL)
                continue;
            while(x)
            {
                next = this->next;
                key_hash = hashf(this->key, OVERLAY_SIZE);
                if(key_hash >= this_node_id || key_hash <= id_x)
                    hashtab_add(x->hashtable_data, this->key, this->value, HASHTAB_SIZE);
                if(key_hash < this_node_id || key_hash >= id_y)
                    hashtab_add(y->hashtable_data, this->key, this->value, HASHTAB_SIZE);
                hashtab_delete(node->hashtable_data, this->key, HASHTAB_SIZE);
                this = next;
            }
        }
        hashtab_free(node->hashtable_data, node->size);
        TraverseInorder_free(node->id_list, node->id_list->root, hashf(node->key, OVERLAY_SIZE));
        free(node->id_list);
        free(node->key);
        free(node);
        y->right = x;
        x->left = y;
        if(RBTree_lookup(y->id_list, hashf(x->key, OVERLAY_SIZE)) == NULL)
            RBTree_Add(y->id_list, x);
        if(RBTree_lookup(x->id_list, hashf(y->key, OVERLAY_SIZE)) == NULL)
            RBTree_Add(x->id_list, y);
    }
    return ret;
}

char *lookup_key_in_overlay(Node *start, char *key)
{
    Node *x = node_lookup(start, key);
    if(x == NULL)
        return NULL;
    listnode *n = hashtab_lookup(x->hashtable_data, key, HASHTAB_SIZE);
    if(n == NULL)
        return NULL;
    return n->value;
}

void add_key_in_overlay(Node *start, char *key, char *value)
{
    Node *x = node_lookup(start, key);
    if(x != NULL)
        hashtab_add(x->hashtable_data, key, value, HASHTAB_SIZE);
}

void delete_key_in_overlay(Node *start, char *key)
{
    Node *x = node_lookup(start, key);
    if(x != NULL)
        hashtab_delete(x->hashtable_data, key, HASHTAB_SIZE);
}

void free_overlay(Node *start)
{
    Node *n = start;
    start->left->right = NULL;
    while(n != NULL)
    {
        for(int i = 0; i < HASHTAB_SIZE; i++)
        {
            while(n->hashtable_data[i] != NULL)
            {
                if(n->hashtable_data[i]->key)
                    hashtab_delete(n->hashtable_data, n->hashtable_data[i]->key, HASHTAB_SIZE);
            }
        }
        free(n->hashtable_data);
        TraverseInorder_delete(n->id_list, n->id_list->root);
        free(n->id_list->leaf);
        free(n->id_list);
        free(n->key);
        free(n);
        n = n->right;
    }
}