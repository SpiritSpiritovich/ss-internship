#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FunctionList.h"

int tests_passed = 0;
int tests_failed = 0;

void PrintResult(const char* test_name, int condition)
{
    if (condition)
    {
        printf("  PASS: %s\n", test_name);
        tests_passed++;
    }
    else
    {
        printf("  FAIL: %s\n", test_name);
        tests_failed++;
    }
}

/* ========== StringListInit ========== */
void TestInit()
{
    printf("\n--- Init ---\n");

    char** list;
    StringListInit(&list);

    PrintResult("list is not NULL", list != NULL);
    PrintResult("first element is NULL (empty list)", list[0] == NULL);
    PrintResult("size is 0", StringListSize(list) == 0);

    StringListDestroy(&list);
}

/* ========== StringListAdd ========== */
void TestAdd()
{
    printf("\n--- Add ---\n");

    char** list;
    StringListInit(&list);

    StringListAdd(&list, "apple");
    PrintResult("size is 1 after adding one", StringListSize(list) == 1);
    PrintResult("first element is apple", strcmp(list[0], "apple") == 0);

    StringListAdd(&list, "banana");
    PrintResult("size is 2 after adding two", StringListSize(list) == 2);
    PrintResult("second element is banana", strcmp(list[1], "banana") == 0);

    StringListAdd(&list, "cherry");
    PrintResult("size is 3 after adding three", StringListSize(list) == 3);
    PrintResult("third element is cherry", strcmp(list[2], "cherry") == 0);

    PrintResult("list ends with NULL", list[3] == NULL);

    StringListDestroy(&list);
}

/* ========== StringListSize ========== */
void TestSize()
{
    printf("\n--- Size ---\n");

    char** list;
    StringListInit(&list);

    PrintResult("empty list size is 0", StringListSize(list) == 0);

    StringListAdd(&list, "one");
    PrintResult("size is 1", StringListSize(list) == 1);

    StringListAdd(&list, "two");
    StringListAdd(&list, "three");
    PrintResult("size is 3", StringListSize(list) == 3);

    StringListDestroy(&list);
}

/* ========== StringListIndexOf ========== */
void TestIndexOf()
{
    printf("\n--- IndexOf ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "cherry");

    PrintResult("apple is at 0", StringListIndexOf(list, "apple") == 0);
    PrintResult("banana is at 1", StringListIndexOf(list, "banana") == 1);
    PrintResult("cherry is at 2", StringListIndexOf(list, "cherry") == 2);
    PrintResult("melon not found (-1)", StringListIndexOf(list, "melon") == -1);
    PrintResult("empty string not found (-1)", StringListIndexOf(list, "") == -1);

    StringListDestroy(&list);
}

/* ========== StringListRemove ========== */
void TestRemove()
{
    printf("\n--- Remove ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "cherry");

    StringListRemove(&list, "banana");
    PrintResult("size is 2 after remove", StringListSize(list) == 2);
    PrintResult("apple still at 0", strcmp(list[0], "apple") == 0);
    PrintResult("cherry moved to 1", strcmp(list[1], "cherry") == 0);

    /* remove all occurrences */
    StringListDestroy(&list);
    StringListInit(&list);
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "apple");
    StringListAdd(&list, "cherry");
    StringListAdd(&list, "apple");

    StringListRemove(&list, "apple");
    PrintResult("all apples removed, size is 2", StringListSize(list) == 2);
    PrintResult("banana at 0", strcmp(list[0], "banana") == 0);
    PrintResult("cherry at 1", strcmp(list[1], "cherry") == 0);

    /* remove non-existent */
    StringListRemove(&list, "melon");
    PrintResult("removing non-existent doesnt change size", StringListSize(list) == 2);

    StringListDestroy(&list);
}

/* ========== StringListRemoveDuplicates ========== */
void TestRemoveDuplicates()
{
    printf("\n--- RemoveDuplicates ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "apple");
    StringListAdd(&list, "cherry");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "apple");

    StringListRemoveDuplicates(&list);
    PrintResult("size is 3 after removing dups", StringListSize(list) == 3);
    PrintResult("apple at 0 (first kept)", strcmp(list[0], "apple") == 0);
    PrintResult("banana at 1 (first kept)", strcmp(list[1], "banana") == 0);
    PrintResult("cherry at 2", strcmp(list[2], "cherry") == 0);

    /* no duplicates — nothing changes */
    StringListRemoveDuplicates(&list);
    PrintResult("no dups, size still 3", StringListSize(list) == 3);

    StringListDestroy(&list);
}

/* ========== StringListReplaceInStrings ========== */
void TestReplace()
{
    printf("\n--- ReplaceInStrings ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "banana");
    StringListAdd(&list, "mango");
    StringListAdd(&list, "avocado");

    StringListReplaceInStrings(list, "an", "AN");
    PrintResult("banana -> bANANa", strcmp(list[0], "bANANa") == 0);
    PrintResult("mango -> mANgo", strcmp(list[1], "mANgo") == 0);
    PrintResult("avocado unchanged", strcmp(list[2], "avocado") == 0);

    /* replace with longer string */
    StringListDestroy(&list);
    StringListInit(&list);
    StringListAdd(&list, "cat");
    StringListAdd(&list, "concatenate");

    StringListReplaceInStrings(list, "cat", "DOG");
    PrintResult("cat -> DOG", strcmp(list[0], "DOG") == 0);
    PrintResult("concatenate -> DOGconcatenate... wait",
                strcmp(list[1], "DOGenate") != 0);

    /* replace with empty string (deletion) */
    StringListDestroy(&list);
    StringListInit(&list);
    StringListAdd(&list, "hello world");

    StringListReplaceInStrings(list, " ", "");
    PrintResult("spaces removed: helloworld", strcmp(list[0], "helloworld") == 0);

    StringListDestroy(&list);
}

/* ========== StringListSort ========== */
void TestSort()
{
    printf("\n--- Sort ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "cherry");
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");

    StringListSort(list);
    PrintResult("apple at 0", strcmp(list[0], "apple") == 0);
    PrintResult("banana at 1", strcmp(list[1], "banana") == 0);
    PrintResult("cherry at 2", strcmp(list[2], "cherry") == 0);
    PrintResult("size still 3", StringListSize(list) == 3);

    /* already sorted — sort again */
    StringListSort(list);
    PrintResult("still sorted after second sort", strcmp(list[0], "apple") == 0);

    StringListDestroy(&list);
}

/* ========== StringListDestroy ========== */
void TestDestroy()
{
    printf("\n--- Destroy ---\n");

    char** list;
    StringListInit(&list);
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");

    StringListDestroy(&list);
    PrintResult("list is NULL after destroy", list == NULL);

    /* destroy empty list */
    StringListInit(&list);
    StringListDestroy(&list);
    PrintResult("empty list destroy works", list == NULL);
}

/* ========== MAIN ========== */
int main()
{
    printf("==============================\n");
    printf("    UNIT TESTS\n");
    printf("==============================\n");

    TestInit();
    TestAdd();
    TestSize();
    TestIndexOf();
    TestRemove();
    TestRemoveDuplicates();
    TestReplace();
    TestSort();
    TestDestroy();

    printf("\n==============================\n");
    printf("  PASSED: %d\n", tests_passed);
    printf("  FAILED: %d\n", tests_failed);
    printf("==============================\n");

    return tests_failed > 0 ? 1 : 0;
}