#pragma once
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <iostream>

/* Initializes list */
void StringListInit(char ***list);

/* Destroy list and set pointer to NULL. */
void StringListDestroy(char ***list);

/* Inserts value at the end of the list. */
void StringListAdd(char ***list, const char *str);

/* Removes all occurrences of str in the list. */
void StringListRemove(char ***list, const char *str);

/* Returns the number of items in the list. */
int StringListSize(char **list);

/* Returns the index position of the first occurrence of str in the list. */
int StringListIndexOf(char **list, const char *str);

/* Removes duplicate entries from the list. */
void StringListRemoveDuplicates(char ***list);

/* Replaces every occurrence of the before, in each of the string lists's strings, with after. */
void StringListReplaceInStrings(char **list, const char *before, const char *after);

/* Sorts the list of strings in ascending order */
void StringListSort(char **list);

/* Prints out the list*/
void StringListPrint(char **list);

inline void StringListInit(char ***list) {
  *list = static_cast<char **>(malloc(sizeof(char *)));

  if (!*list) {
    std::cerr << "List initialization failed in StringListInit";
    std::abort();
  }

  (*list)[0] = nullptr;
}

inline void StringListDestroy(char ***list) {
  if (!list || !*list) return;

  for (int i = 0; (*list)[i] != nullptr; i++) {
    free((*list)[i]);
  }
  free(*list);

  *list = nullptr;
}

inline void StringListAdd(char ***list, const char *str) {
  if (!list || !*list || !str) return;
  const size_t size = StringListSize(*list);
  const auto newList = static_cast<char **>(realloc(*list, sizeof(char *) * (size + 2)));

  if (!newList) {
    std::cerr << "List reallocation failed in StringListAdd";
    std::abort();
  }

  newList[size] = static_cast<char *>(malloc(strlen(str) + 1));

  if (!newList[size]) {
    std::cerr << "String copying failed in StringListAdd";
    std::abort();
  }

  strcpy_s(newList[size], strlen(str) + 1, str);
  newList[size + 1] = nullptr;
  *list = newList;
}

inline void StringListRemove(char ***list, const char *str) {
  if (!list || !*list || !str) return;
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

  const auto newList = static_cast<char **>(realloc(*list, sizeof(char *) * (k + 1)));
  if (!newList) {
    std::cerr << "List shrinking failed in StringListRemove";
    std::abort();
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
  if (!list || !str) return -1;

  for (int i = 0; list[i] != nullptr; i++) {
    if (strcmp(list[i], str) == 0) {
      return i;
    }
  }
  return -1;
}

inline void StringListRemoveDuplicates(char ***list) {
  if (!list || !*list || !(*list)[0]) return;

  const size_t size = StringListSize(*list);
  for (int i = 0; i < size; i++) {
    if (!(*list)[i]) continue;
    for (int j = i + 1; j < size; j++) {
      if ((*list)[j] && strcmp((*list)[i], (*list)[j]) == 0) {
        free((*list)[j]);
        (*list)[j] = nullptr;
      }
    }
  }

  int k = 0;
  for (int i = 0; i < size; i++) {
    if ((*list)[i] != nullptr) {
      if (i != k)
        (*list)[k] = (*list)[i];
      k++;
    }
  }

  const auto newList = static_cast<char **>(realloc(*list, sizeof(char *) * (k + 1)));
  if (!newList) {
    std::cerr << "List shrinking failed in StringListRemoveDuplicates";
    std::abort();
  }
  *list = newList;
  (*list)[k] = nullptr;
}

inline void StringListReplaceInStrings(char **list, const char *before, const char *after) {
  if (!list || !before || !after) return;

  for (int i = 0; list[i] != nullptr; i++) {
    if (strcmp(list[i], before) == 0) {
      free(list[i]);
      list[i] = static_cast<char *>(malloc(strlen(after) + 1));
      if (!list[i]) {
        std::cerr << "String allocation failed in StringListReplaceInStrings";
        std::abort();
      }
      strcpy_s(list[i], strlen(after) + 1, after);
    }
  }
}

static int StringCompare(const void *a, const void *b) {
  const char *s1 = *(char **) a;
  const char *s2 = *(char **) b;

  if (!s1 && !s2) return 0;
  if (!s1) return 1;
  if (!s2) return -1;

  return strcmp(s1, s2);
}

inline void StringListSort(char **list) {
  if (!list || !*list) return;
  qsort(list, StringListSize(list), sizeof(char *), StringCompare);
}

inline void StringListPrint(char **list) {
  if (!list) return;

  for (int i = 0; list[i] != nullptr; i++) {
    std::cout << list[i];
    if (list[i + 1] != nullptr) std::cout << " --> ";
  }
}