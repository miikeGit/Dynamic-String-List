#pragma once
#include <cstring>
#include <cstdlib>
#include <iostream>

/* Initializes list */
void StringListInit(char*** list);

/* Destroy list and set pointer to NULL. */
void StringListDestroy(char*** list);

/* Inserts value at the end of the list. */
void StringListAdd(char*** list, const char* str);

/* Removes all occurrences of str in the list. */
void StringListRemove(char*** list, const char* str);

/* Returns the number of items in the list. */
int StringListSize(char** list);

/* Returns the index position of the first occurrence of str in the list. */
int StringListIndexOf(char** list, const char* str);

/* Removes duplicate entries from the list. */
void StringListRemoveDuplicates(char*** list);

/* Replaces every occurrence of the before, in each of the string lists's strings, with after. */
void StringListReplaceInStrings(char** list, const char* before, const char* after);

/* Sorts the list of strings in ascending order */
void StringListSort(char** list);

/* Prints out the list*/
void StringListPrint(char** list);

inline void StringListInit(char*** list) {
    *list = static_cast<char**>(malloc(sizeof(char*)));

    if (!*list) {
        perror("List initialization failed in StringListInit");
        exit(EXIT_FAILURE);
    }

    (*list)[0] = nullptr;
}

inline void StringListDestroy(char*** list) {
    if (!list || !*list) return;

    for (int i = 0; (*list)[i] != nullptr; i++) {
        free((*list)[i]);
    }
    free(*list);

    *list = nullptr;
}

inline void StringListAdd(char*** list, const char* str) {
    const size_t size = StringListSize(*list);
    const auto newList = static_cast<char **>(realloc(*list, sizeof(char*) * (size + 2)));

    if (!newList) {
        perror("List reallocation failed in StringListAdd");
        exit(EXIT_FAILURE);
    }

    newList[size] = static_cast<char *>(malloc(strlen(str) + 1));

    if (!newList[size]) {
        perror("String copying failed in StringListAdd");
        exit(EXIT_FAILURE);
    }

    strcpy(newList[size], str);
    newList[size+1] = nullptr;
    *list = newList;
}

inline void StringListRemove(char ***list, const char* str) {
    if (!list || !*list) return;

    int k = 0;
    for (int i = 0; (*list)[i] != nullptr; i++) {
        if (strcmp((*list)[i], str) == 0) {
            free((*list)[i]);
        } else {
            if (i != k)
                (*list)[k] = (*list)[i];
            k++;
        }
    }

    const auto newList = static_cast<char**>(realloc(*list, sizeof(char*) * (k + 1)));
    if (!newList) {
        perror("List shrinking failed in StringListRemove");
        exit(EXIT_FAILURE);
    }

    *list = newList;
    (*list)[k] = nullptr;
}

inline int StringListSize(char **list) {
    if (!list) return 0;

    int i = 0;
    while (list[i]) i++;
    return i;
}

inline int StringListIndexOf(char **list, const char *str) {
    if (!list) return -1;

    for (int i = 0; list[i] != nullptr; i++) {
        if (strcmp(list[i], str) == 0) {
            return i;
        }
    }
    return -1;
}

inline void StringListRemoveDuplicates(char ***list) {
    if (!list || !*list || !(*list)[0]) return;

    for (int i = 0; (*list)[i+1] != nullptr; i++) {
        if (!(*list)[i]) continue;
        for (int j = i + 1; (*list)[j] != nullptr; j++) {
            if (strcmp((*list)[i], (*list)[j]) == 0) {
                free((*list)[j]);
                (*list)[j] = nullptr;
            }
        }
    }

    int k = 0;
    for (int i = 0; (*list)[i] != nullptr; i++) {
        if ((*list)[i] != nullptr) {
            if (i != k)
                (*list)[k] = (*list)[i];
            k++;
        }
    }

    const auto newList = static_cast<char**>(realloc(*list, sizeof(char*) * (k + 1)));
    if (!newList) {
        perror("List shrinking failed in StringListRemoveDuplicates");
        exit(EXIT_FAILURE);
    }
    newList[k] = nullptr;

    *list = newList;
}

inline void StringListReplaceInStrings(char **list, const char *before, const char *after) {
    for (int i = 0; list[i] != nullptr; i++) {
        if (strcmp(list[i], before) == 0) {
            free(list[i]);
            list[i] = static_cast<char*>(malloc(strlen(after) + 1));
            if (!list[i]) {
                perror("String allocation failed in StringListReplaceInStrings");
                exit(EXIT_FAILURE);
            }
            strcpy(list[i], after);
        }
    }
}

static int StringCompare(const void* a, const void* b) {
    const char* s1 = *(char**)a;
    const char* s2 = *(char**)b;

    if (!s1 && !s2) return 0;
    if (!s1) return 1;
    if (!s2) return -1;

    return strcmp(s1, s2);
}

inline void StringListSort(char **list) {
    if (!list || !*list) return;
    qsort(list, StringListSize(list), sizeof(char*), StringCompare);
}

inline void StringListPrint(char** list) {
    for (int i = 0; list[i] != nullptr; i++) {
        std::cout << list[i];
        if (list[i+1] != nullptr) std::cout << " --> ";
    }
}