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
    int server_count = 32, count_value = 600;
    char *key = malloc(sizeof(char) * 20);
    char *rand_key = malloc(sizeof(char) * 20);
    char *ans = NULL;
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
    for(int i = 0; i < count_value; i++)
    {
        fscanf(fp, "%s", key);
        add_key_in_overlay(x, key, key);
    }
    time = wtime() - time;
    printf("Время добавления %d ключей: %lf\n", count_value, time);
    time = wtime();
    ans = lookup_key_in_overlay(x, "failure\0");
    time = wtime() - time;
    printf("Поиск значения по ключу \"failure\" \t результат:%s\t время: %lf\n", ans, time);
    time = wtime();
    delete_key_in_overlay(x, "failure\0");
    time = wtime() - time;
    printf("Удаление значения по ключу \"failure\" \tвремя: %lf\n", time);
    fclose(fp);
    free_overlay(x);
}