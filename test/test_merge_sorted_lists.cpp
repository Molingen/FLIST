#include <gtest/gtest.h>
#include <forward_list.hpp>
#include <merge_sorted_lists.hpp>

TEST(MergeSortedListsTest, BothListsEmpty) {
    ForwardList<int> list1;
    ForwardList<int> list2;
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_TRUE(result.empty());
}

TEST(MergeSortedListsTest, FirstListEmpty) {
    ForwardList<int> list1;
    ForwardList<int> list2;
    list2.push_front(3);
    list2.push_front(2);
    list2.push_front(1);
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(MergeSortedListsTest, SecondListEmpty) {
    ForwardList<int> list1;
    list1.push_front(3);
    list1.push_front(2);
    list1.push_front(1);
    ForwardList<int> list2;
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(MergeSortedListsTest, EqualSizedLists) {
    ForwardList<int> list1;
    list1.push_front(5);
    list1.push_front(3);
    list1.push_front(1);
    ForwardList<int> list2;
    list2.push_front(6);
    list2.push_front(4);
    list2.push_front(2);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 6);
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], i+1);
    }
}

TEST(MergeSortedListsTest, FirstListLonger) {
    ForwardList<int> list1;
    list1.push_front(9);
    list1.push_front(7);
    list1.push_front(5);
    list1.push_front(3);
    list1.push_front(1);
    ForwardList<int> list2;
    list2.push_front(6);
    list2.push_front(4);
    list2.push_front(2);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 8);
    int expected[] = {1, 2, 3, 4, 5, 6, 7, 9};
    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
}

TEST(MergeSortedListsTest, SecondListLonger) {
    ForwardList<int> list1;
    list1.push_front(6);
    list1.push_front(4);
    list1.push_front(2);
    ForwardList<int> list2;
    list2.push_front(9);
    list2.push_front(7);
    list2.push_front(5);
    list2.push_front(3);
    list2.push_front(1);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 8);
    
    int expected[] = {1, 2, 3, 4, 5, 6, 7, 9};
    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
}

TEST(MergeSortedListsTest, AllElementsFromFirstListFirst) {
    ForwardList<int> list1;
    list1.push_front(4);
    list1.push_front(3);
    list1.push_front(2);
    list1.push_front(1);
    ForwardList<int> list2;
    list2.push_front(8);
    list2.push_front(7);
    list2.push_front(6);
    list2.push_front(5);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 8);
    
    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(result[i], i+1);
    }
}

TEST(MergeSortedListsTest, AllElementsFromSecondListFirst) {
    ForwardList<int> list1;
    list1.push_front(8);
    list1.push_front(7);
    list1.push_front(6);
    list1.push_front(5);
    ForwardList<int> list2;
    list2.push_front(4);
    list2.push_front(3);
    list2.push_front(2);
    list2.push_front(1);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 8);
    
    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(result[i], i+1);
    }
}

TEST(MergeSortedListsTest, DuplicateElements) {
    ForwardList<int> list1;
    list1.push_front(5);
    list1.push_front(3);
    list1.push_front(1);
    ForwardList<int> list2;
    list2.push_front(5);
    list2.push_front(3);
    list2.push_front(1);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 6);
    
    int expected[] = {1, 1, 3, 3, 5, 5};
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
}

TEST(MergeSortedListsTest, SingleElementLists) {
    ForwardList<int> list1;
    list1.push_front(2);
    ForwardList<int> list2;
    list2.push_front(1);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 2);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
}

TEST(MergeSortedListsTest, NegativeNumbers) {
    ForwardList<int> list1;
    list1.push_front(3);
    list1.push_front(0);
    list1.push_front(-2);
    ForwardList<int> list2;
    list2.push_front(5);
    list2.push_front(1);
    list2.push_front(-1);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 6);

    int expected[] = {-2, -1, 0, 1, 3, 5};
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
}

TEST(MergeSortedListsTest, LargeLists) {
    ForwardList<int> list1;
    for (int i = 99; i >= 1; i -= 2) {
        list1.push_front(i);
    }
    ForwardList<int> list2;
    for (int i = 98; i >= 0; i -= 2) {
        list2.push_front(i);
    }
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 100);
    
    for (int i = 0; i < 100; i++) {
        EXPECT_EQ(result[i], i);
    }
}

TEST(MergeSortedListsTest, WithDoubles) {
    ForwardList<double> list1;
    list1.push_front(5.5);
    list1.push_front(2.2);
    list1.push_front(1.1);
    ForwardList<double> list2;
    list2.push_front(4.4);
    list2.push_front(3.3);
    
    auto result = merge_sorted_lists(list1, list2);
    EXPECT_EQ(result.size(), 5);
    
    EXPECT_DOUBLE_EQ(result[0], 1.1);
    EXPECT_DOUBLE_EQ(result[1], 2.2);
    EXPECT_DOUBLE_EQ(result[2], 3.3);
    EXPECT_DOUBLE_EQ(result[3], 4.4);
    EXPECT_DOUBLE_EQ(result[4], 5.5);
}
