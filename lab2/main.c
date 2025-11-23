#include "trie.h"

int main()
{
    trie *x = NULL;
    x = trie_add(x, "wolf\0", "Волк\0");
    x = trie_add(x, "wall\0", "Стена\0");
    x = trie_add(x, "wallk\0", "Не Стена\0");
    x = trie_add(x, "won\0", "Выиграл\0");
    x = trie_add(x, "walk\0", "Гулять\0");
    x = trie_add(x, "my\0", "Мой\0");

    printf("%s\n", trie_lookup(x, "wall\0"));
    x = trie_delete(x, "wall\0");
    if(trie_lookup(x, "wall\0") == NULL)
        printf("Ключ 'wall' не найден\n");
    trie_print(x, 0);

    printf("\n");
    x = trie_delete(x, "wallk\0");
    trie_print(x, 0);
    // printf("Min:%s\n", trie_min(x));
    // printf("Max:%s\n", trie_max(x));
    trie_free(x);

    return  0;
}