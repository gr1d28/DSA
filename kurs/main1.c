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
    Node *x = NULL;
    int server_count = 64;
    char *key = malloc(sizeof(char) * 20);
    double time;
    fp = fopen("unsorted_words", "r");
    if(fp == NULL)
        printf("NULL\n");
    fscanf(fp, "%s", key);
    x = node_create(key);
    time = wtime();
    for(int i = 1; i < server_count; i++)
    {
        fscanf(fp, "%s", key);
        node_add(x, key);
    }
    time = wtime() - time;
    printf("Время выполнения NODE_ADD для %d узлов: %lf\n", server_count, time);
    // TraverseInoder_show(x->id_list, x->id_list->root, 0);
    time = wtime();
    update_node_list(x);
    time = wtime() - time;
    printf("\n\n\n\n");
    // TraverseInoder_show(x->id_list, x->id_list->root, 0);
    printf("Оптимизация списков у %d узлов: %lf\n", server_count, time); //Дописать удаление, {добавление, поиск, удаление для хешиков}
    
    fclose(fp);
    free_overlay(x);
    return 0;
}