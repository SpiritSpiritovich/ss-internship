#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FunctionList.h"

int main()
{
    char** list;
    StringListInit(&list);

    StringListAdd(&list, "Yo");
    StringListAdd(&list, "Hello");
    StringListAdd(&list, "World");
    StringListAdd(&list, "Hola");
    StringListAdd(&list, "Hola");
    StringListAdd(&list, "Waya");

    printf("%s\n", list[0]);
    printf("%s\n", list[1]);
    printf("%s\n", list[2]);

    printf("Array size is: %d\n", StringListSize(list));

    printf("Index of Hello: %d\n", StringListIndexOf(list, "Hello"));

    StringListRemove(&list, "Yo");
    printf("\nArray size is: %d\n", StringListSize(list));

    StringListRemoveDuplicates(&list);
    printf("\nArray size is: %d\n", StringListSize(list));

    printf("\n--- After RemoveDuplicates ---\n");
    int i = 0;
    while (list[i] != NULL)
    {
        printf("  %d: %s\n", i, list[i]);
        i++;
    }

    StringListSort(list);
    printf("\n--- After Sort ---\n");
    i = 0;
    while (list[i] != NULL)
    {
        printf("  %d: %s\n", i, list[i]);
        i++;
    }

    StringListReplaceInStrings(list, "ol", "OL");
    printf("\n--- After Replace 'ol' -> 'OL' ---\n");
    i = 0;
    while (list[i] != NULL)
    {
        printf("  %d: %s\n", i, list[i]);
        i++;
    }

    StringListDestroy(&list);
    if (list == NULL)
        printf("Destroyed: yes\n");
    else
        printf("Destroyed: no\n");

    return 0;
}