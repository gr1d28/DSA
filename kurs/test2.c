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
    int server_count = 16, k = 7;
    char *key = malloc(sizeof(char) * 20);
    // char *rand_key = malloc(sizeof(char) * 20);
    double time;
    for(int i = 0; i < k; i++)
    {
        fp = fopen("unsorted_words", "r");
        if(fp == NULL)
            printf("NULL\n");
        fscanf(fp, "%s", key);
        time = wtime();
        x = node_create(key);
        for(int j = 0; j < server_count; j++)
        {
            fscanf(fp, "%s", key);
            node_add(x, key);
        }
        time = wtime() - time;
        printf("NODE_ADD для %d узлов: %lf\n", server_count, time);
        server_count *= 2;
        free_overlay(x);
        fclose(fp);
    }
    free(key);
    return 0;
}