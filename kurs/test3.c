#include "DHT.h"

double wtime()
{
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

int main()
{
    FILE *fp = NULL;
    Node *x = NULL, *y = NULL;
    int server_count = 32;
    char *key = malloc(sizeof(char) * 20);
    char *rand_key = malloc(sizeof(char) * 20);
    double time;
    fp = fopen("unsorted_words", "r");
    if(fp == NULL)
        printf("NULL\n");
    fscanf(fp, "%s", key);
    x = node_create(key);
    for(int i = 1; i < server_count; i++)
    {
        fscanf(fp, "%s", key);
        node_add(x, key);
        if(i == server_count / 2)
            rand_key = strcpy(rand_key, key);
    }
    time = wtime();
    node_delete(x, rand_key);
    time = wtime() - time;
    printf("Время удаления из списка без оптимизаций: %lf\n", time);
    fclose(fp);

    fp = fopen("unsorted_words", "r");
    if(fp == NULL)
        printf("NULL\n");
    fscanf(fp, "%s", key);
    y = node_create(key);
    for(int i = 1; i < server_count; i++)
    {
        fscanf(fp, "%s", key);
        node_add(y, key);
        if(i == server_count / 2)
            rand_key = strcpy(rand_key, key);
    }
    update_node_list(y);

    time = wtime();
    node_delete(y, rand_key);
    time = wtime() - time;
    printf("Время удаления из списка с оптимизациями: %lf\n", time);
    fclose(fp);
    free_overlay(x);
    free_overlay(y);
    free(key);
    free(rand_key);
}