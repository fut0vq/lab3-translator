#include <gtest/gtest.h>
#include "tstack.h"

TEST(StackBasic, DefaultIsEmpty) {
    TStack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackBasic, PushIncreasesSize) {
    TStack<int> s;
    s.push(1);
    EXPECT_FALSE(s.empty());
    EXPECT_EQ(s.size(), 1u);
    s.push(2);
    EXPECT_EQ(s.size(), 2u);
}

TEST(StackBasic, TopReturnsLastPushed) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.top(), 2);
    EXPECT_EQ(s.size(), 2u);
}

TEST(StackBasic, PopRemovesTop) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
    EXPECT_EQ(s.size(), 1u);
}

TEST(StackBasic, LastInFirstOut) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.top(), 3);
    s.pop();
    EXPECT_EQ(s.top(), 2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackBasic, TopCanChangeValue) {
    TStack<int> s;
    s.push(1);
    s.top() = 100;
    EXPECT_EQ(s.top(), 100);
}

TEST(StackBasic, Clear) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackBasic, UsableAfterClear) {
    TStack<int> s;
    s.push(1);
    s.clear();
    s.push(5);
    EXPECT_EQ(s.size(), 1u);
    EXPECT_EQ(s.top(), 5);
}

TEST(StackBasic, ManyElements) {
    TStack<int> s;
    for (int i = 0; i < 100; i++) {
        s.push(i);
    }
    EXPECT_EQ(s.size(), 100u);
    for (int i = 99; i >= 0; i--) {
        EXPECT_EQ(s.top(), i);
        s.pop();
    }
    EXPECT_TRUE(s.empty());
}

TEST(StackErrors, PopEmptyThrows) {
    TStack<int> s;
    EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(StackErrors, TopEmptyThrows) {
    TStack<int> s;
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackCopy, CopyConstructor) {
    TStack<int> a;
    a.push(1);
    a.push(2);
    TStack<int> b(a);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.top(), 2);
}

TEST(StackCopy, CopyIsIndependent) {
    TStack<int> a;
    a.push(1);
    TStack<int> b(a);
    b.push(2);
    b.pop();
    b.pop();
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a.top(), 1);
    EXPECT_TRUE(b.empty());
}

TEST(StackCopy, Assignment) {
    TStack<int> a;
    a.push(1);
    a.push(2);
    TStack<int> b;
    b.push(7);
    b = a;
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.top(), 2);
    b.pop();
    EXPECT_EQ(a.size(), 2u);
}

TEST(StackCopy, SelfAssignment) {
    TStack<int> a;
    a.push(1);
    a.push(2);
    TStack<int>& ref = a;
    a = ref;
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(a.top(), 2);
}

TEST(StackExtra, SortStack) {
    TStack<int> s;
    s.push(3);
    s.push(1);
    s.push(2);
    s.SortStack();
    EXPECT_EQ(s.top(), 1);
    s.pop();
    EXPECT_EQ(s.top(), 2);
    s.pop();
    EXPECT_EQ(s.top(), 3);
}

TEST(StackExtra, SortEmptyStack) {
    TStack<int> s;
    s.SortStack();
    EXPECT_TRUE(s.empty());
}

TEST(StackExtra, Equality) {
    TStack<int> a;
    TStack<int> b;
    a.push(1);
    b.push(1);
    EXPECT_TRUE(a == b);
    b.push(2);
    EXPECT_TRUE(a != b);
}

TEST(StackExtra, Swap) {
    TStack<int> a;
    TStack<int> b;
    a.push(1);
    b.push(2);
    b.push(3);
    a.swap(b);
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(a.top(), 3);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(b.top(), 1);
}

TEST(StackExtra, ConstructFromContainer) {
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    TStack<int> s(v);
    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(s.top(), 2);
}