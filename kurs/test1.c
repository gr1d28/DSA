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
    int server_count = 128, k = 0;
    char *key = malloc(sizeof(char) * 20);
    char *rand_key = malloc(sizeof(char) * 20);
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
        if(i == server_count / 2)
            rand_key = strcpy(rand_key, key);
    }
    time = wtime() - time;
    printf("Время выполнения NODE_ADD для %d узлов: %lf\n", server_count, time);
    time = wtime();
    y = node_lookup(x, rand_key);
    time = wtime() - time;
    if(y != NULL)
        printf("Найден узел %s за время: %lf\n", y->key, time);
    k = TraverseInoder_show(x->id_list, x->id_list->root, 0, 0);
    printf("Количество узлов в списке маршрутизации: %d\n", k);
    printf("Вызов функции NODE_UPDATE\n");
    update_node_list(x);
    k = TraverseInoder_show(x->id_list, x->id_list->root, 0, 0);
    printf("Количество узлов в списке маршрутизации: %d\n", k);
    time = wtime();
    y = node_lookup(x, rand_key);
    time = wtime() - time;
    if(y != NULL)
        printf("Найден узел %s за время: %lf\n", y->key, time);

    // printf("\n\n\n\n");
    // TraverseInoder_show(x->id_list, x->id_list->root, 0);
    // printf("Оптимизация списков у %d узлов: %lf\n", server_count, time); //Дописать удаление, {добавление, поиск, удаление для хешиков}
    
    fclose(fp);
    free_overlay(x);
    free(key);
    free(rand_key);
    return 0;
}