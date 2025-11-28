#include <gtest/gtest.h>
#include <forward_list.hpp>

TEST(ForwardListTest, DefaultConstructor) {
    ForwardList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ForwardListTest, ConstructorWithSize) {
    ForwardList<int> list(5, 42);
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 5);
    
    for (size_t i = 0; i < 5; i++) {
        EXPECT_EQ(list[i], 42);
    }
}

TEST(ForwardListTest, ConstructorWithZeroSize) {
    ForwardList<int> list(0, 10);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ForwardListTest, CopyConstructor) {
    ForwardList<int> list1(3, 10);
    list1.push_front(5);
    ForwardList<int> list2(list1);
    EXPECT_EQ(list2.size(), 4);
    EXPECT_EQ(list2[0], 5);
    EXPECT_EQ(list2[1], 10);
}

TEST(ForwardListTest, CopyAssignment) {
    ForwardList<int> list1(3, 10);
    list1.push_front(5);
    ForwardList<int> list2;
    list2 = list1;
    
    EXPECT_EQ(list2.size(), 4);
    EXPECT_EQ(list2[0], 5);
    EXPECT_EQ(list2[1], 10);
}

TEST(ForwardListTest, MoveConstructor) {
    ForwardList<int> list1(3, 10);
    list1.push_front(5);
    ForwardList<int> list2(std::move(list1));
    EXPECT_EQ(list2.size(), 4);
    EXPECT_EQ(list2[0], 5);
    EXPECT_TRUE(list1.empty());
}

TEST(ForwardListTest, MoveAssignment) {
    ForwardList<int> list1(3, 10);
    list1.push_front(5);
    ForwardList<int> list2;
    list2 = std::move(list1);
    
    EXPECT_EQ(list2.size(), 4);
    EXPECT_EQ(list2[0], 5);
    EXPECT_TRUE(list1.empty());
}

TEST(ForwardListTest, PushFront) {
    ForwardList<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list[0], 3);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 1);
}

TEST(ForwardListTest, InsertAfter) {
    ForwardList<int> list;
    list.push_front(1);
    list.push_front(3);
    auto it = list.begin();
    list.insert_after(it, 2);
    
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list[0], 3);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 1);
}

TEST(ForwardListTest, EraseFront) {
    ForwardList<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    list.erase_front();
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list[0], 2);
}

TEST(ForwardListTest, PopFront) {
    ForwardList<int> list;
    list.push_front(1);
    list.push_front(2);
    list.pop_front();
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front(), 1);
}

TEST(ForwardListTest, EraseAfter) {
    ForwardList<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    auto it = list.begin();
    list.erase_after(it);
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list[0], 3);
    EXPECT_EQ(list[1], 1);
}

TEST(ForwardListTest, Clear) {
    ForwardList<int> list(5, 10);
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ForwardListTest, IndexOperator) {
    ForwardList<int> list;
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 3);
}

TEST(ForwardListTest, Front) {
    ForwardList<int> list;
    list.push_front(42);
    EXPECT_EQ(list.front(), 42);
}

TEST(ForwardListTest, FrontEmptyList) {
    ForwardList<int> list;
    EXPECT_THROW(list.front(), std::out_of_range);
}

TEST(ForwardListTest, IteratorBeginEnd) {
    ForwardList<int> list;
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    
    auto it = list.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list.end());
}

TEST(ForwardListTest, IteratorLoop) {
    ForwardList<int> list;
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    int expected = 1;
    for (auto it = list.begin(); it != list.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected++;
    }
}

TEST(ForwardListTest, IteratorPostIncrement) {
    ForwardList<int> list;
    list.push_front(2);
    list.push_front(1);
    
    auto it = list.begin();
    auto old_it = it++;
    EXPECT_EQ(*old_it, 1);
    EXPECT_EQ(*it, 2);
}

TEST(ForwardListTest, IteratorBoolConversion) {
    ForwardList<int> list;
    list.push_front(1);
    auto it = list.begin();
    EXPECT_TRUE(it);
    auto end_it = list.end();
    EXPECT_FALSE((bool)end_it);
}

TEST(ForwardListTest, StringElements) {
    ForwardList<std::string> list;
    list.push_front("world");
    list.push_front("hello");
    
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list[0], "hello");
    EXPECT_EQ(list[1], "world");
}

struct TestStruct {
    int x;
    double y;
    bool operator==(const TestStruct& other) const {
        return x == other.x && y == other.y;
    }
};

TEST(ForwardListTest, CustomType) {
    ForwardList<TestStruct> list;
    list.push_front({1, 1.5});
    list.push_front({2, 2.5});
    
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list[0].x, 2);
    EXPECT_EQ(list[0].y, 2.5);
}
