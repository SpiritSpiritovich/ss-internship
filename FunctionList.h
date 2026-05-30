#pragma once

#include <stdlib.h>
#include <string.h>

void StringListInit(char*** list)
{
    *list = (char**)malloc(1 * sizeof(char*));
    (*list)[0] = NULL;
}

void StringListDestroy(char*** list)
{
    int i = 0;
    while ((*list)[i] != NULL)
    {
        free((*list)[i]);
        i++;
    }
    free(*list);
    *list = NULL;
}

void StringListAdd(char*** list, const char* str)
{
    int count = 0;
    while ((*list)[count] != NULL)
        count++;

    *list = (char**)realloc(*list, (count + 2) * sizeof(char*));
    (*list)[count] = (char*)malloc(strlen(str) + 1);
    strcpy((*list)[count], str);
    (*list)[count + 1] = NULL;
}

int StringListSize(char** list)
{
    int size = 0;
    while (list[size] != NULL)
        size++;
    return size;
}

int StringListIndexOf(char** list, const char* str)
{
    int i = 0;
    while (list[i] != NULL)
    {
        if (strcmp(list[i], str) == 0)
            return i;
        i++;
    }
    return -1;
}

void StringListRemove(char*** list, const char* str)
{
    int i = 0;

    while ((*list)[i] != NULL)
    {
        if (strcmp((*list)[i], str) == 0)
        {
            free((*list)[i]);
            int j = i;
            while ((*list)[j] != NULL)
            {
                (*list)[j] = (*list)[j + 1];
                j++;
            }
            int count = StringListSize(*list);
            *list = (char**)realloc(*list, (count + 1) * sizeof(char*));
        }
        else
        {
            i++;
        }
    }
}

void StringListRemoveDuplicates(char*** list)
{
    int i = 0;

    while ((*list)[i] != NULL)
    {
        int j = i + 1;
        while ((*list)[j] != NULL)
        {
            if (strcmp((*list)[i], (*list)[j]) == 0)
            {
                free((*list)[j]);
                int k = j;
                while ((*list)[k] != NULL)
                {
                    (*list)[k] = (*list)[k + 1];
                    k++;
                }
                int count = StringListSize(*list);
                *list = (char**)realloc(*list, (count + 1) * sizeof(char*));
            }
            else
            {
                j++;
            }
        }
        i++;
    }
}

void StringListReplaceInStrings(char** list, const char* before, const char* after)
{
    int i = 0;
    size_t before_len = strlen(before);
    size_t after_len = strlen(after);

    if (before_len == 0)
        return;

    while (list[i] != NULL)
    {
        size_t count = 0;
        char* p = list[i];
        while ((p = strstr(p, before)) != NULL)
        {
            count++;
            p += before_len;
        }

        if (count == 0)
        {
            i++;
            continue;
        }

        size_t old_len = strlen(list[i]);
        size_t new_len = old_len + count * (after_len - before_len);
        char* new_str = (char*)malloc(new_len + 1);

        char* src = list[i];
        char* dst = new_str;

        while ((p = strstr(src, before)) != NULL)
        {
            size_t chunk = p - src;
            memcpy(dst, src, chunk);
            dst += chunk;
            memcpy(dst, after, after_len);
            dst += after_len;
            src = p + before_len;
        }
        strcpy(dst, src);

        free(list[i]);
        list[i] = new_str;

        i++;
    }
}

static int CompareStrings(const void* a, const void* b)
{
    return strcmp(*(const char**)a, *(const char**)b);
}

void StringListSort(char** list)
{
    int count = StringListSize(list);
    qsort(list, count, sizeof(char*), CompareStrings);
}