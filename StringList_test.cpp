#include <gtest/gtest.h>
#include "StringList.h"

class StringListTest : public ::testing::Test {
protected:
    char **list;

    void SetUp() override {
        StringListInit(&list);
    }

    void TearDown() override {
        StringListDestroy(&list);
    }
};

TEST_F(StringListTest, SizeOfEmptyList) {
    EXPECT_EQ(StringListSize(list), 0);
}

TEST_F(StringListTest, SizeIncrementsOnAdd) {
    StringListAdd(&list, "one");
    EXPECT_EQ(StringListSize(list), 1);
    StringListAdd(&list, "two");
    EXPECT_EQ(StringListSize(list), 2);
}

TEST_F(StringListTest, IndexOfFindsFirstOccurrence) {
    StringListAdd(&list, "apple");
    StringListAdd(&list, "banana");
    StringListAdd(&list, "apple");
    StringListAdd(&list, "kiwi");
    EXPECT_EQ(StringListIndexOf(list, "apple"), 0);
    EXPECT_EQ(StringListIndexOf(list, "kiwi"), 3);
}

TEST_F(StringListTest, IndexOfNonexistentElement) {
    StringListAdd(&list, "apple");
    EXPECT_EQ(StringListIndexOf(list, "banana"), -1);
}

TEST_F(StringListTest, RemoveSingleOccurrence) {
    StringListAdd(&list, "a");
    StringListAdd(&list, "b");
    StringListAdd(&list, "c");
    StringListRemove(&list, "b");
    EXPECT_EQ(StringListSize(list), 2);
    EXPECT_STREQ(list[0], "a");
    EXPECT_STREQ(list[1], "c");
}

TEST_F(StringListTest, RemoveNonExistentElement) {
    StringListAdd(&list, "a");
    StringListAdd(&list, "b");
    StringListRemove(&list, "c");
    EXPECT_EQ(StringListSize(list), 2);
}

TEST_F(StringListTest, RemoveDuplicates) {
    StringListAdd(&list, "a");
    StringListAdd(&list, "b");
    StringListAdd(&list, "a");
    StringListAdd(&list, "c");
    StringListAdd(&list, "b");
    StringListRemoveDuplicates(&list);
    EXPECT_EQ(StringListSize(list), 3);
    EXPECT_STREQ(list[0], "a");
    EXPECT_STREQ(list[1], "b");
    EXPECT_STREQ(list[2], "c");
}

TEST_F(StringListTest, ReplaceInStringsChangesAllOccurrences) {
    StringListAdd(&list, "cat");
    StringListAdd(&list, "dog");
    StringListAdd(&list, "cat");
    StringListReplaceInStrings(list, "cat", "bird");
    EXPECT_STREQ(list[0], "bird");
    EXPECT_STREQ(list[1], "dog");
    EXPECT_STREQ(list[2], "bird");
}

TEST_F(StringListTest, SortUnsortedList) {
    StringListAdd(&list, "c");
    StringListAdd(&list, "a");
    StringListAdd(&list, "b");
    StringListSort(list);
    EXPECT_STREQ(list[0], "a");
    EXPECT_STREQ(list[1], "b");
    EXPECT_STREQ(list[2], "c");
}

TEST_F(StringListTest, SortSortedList) {
    StringListAdd(&list, "a");
    StringListAdd(&list, "b");
    StringListAdd(&list, "c");
    StringListSort(list);
    EXPECT_STREQ(list[0], "a");
    EXPECT_STREQ(list[1], "b");
    EXPECT_STREQ(list[2], "c");
}

TEST_F(StringListTest, DestroyNullifiesListPointer) {
    StringListAdd(&list, "test");
    StringListDestroy(&list);
    EXPECT_EQ(list, nullptr);
}