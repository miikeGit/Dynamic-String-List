#include "StringList.h"

// TODO: Ask about duplicates efficiency, pointer copying,

int main() {
    char** list;

    StringListInit(&list);
    StringListAdd(&list, "1");
    StringListAdd(&list, "7");
    StringListAdd(&list, "6");
    StringListAdd(&list, "0");
    StringListAdd(&list, "2");
    StringListPrint(list);
    std::cout << std::endl;
    StringListSort(list);
    // // StringListReplaceInStrings(list, "wbf", "qs");
    // // std::cout << StringListIndexOf(list, "qs");
    StringListPrint(list);
    return 0;
}