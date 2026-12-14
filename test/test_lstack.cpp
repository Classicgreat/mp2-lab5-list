#include "../include/list.hpp"
#include <gtest/gtest.h>
#include <string>

TEST(LStackTest, CanCreateEmptyStack) {
  EXPECT_NO_THROW(LStack<int> st);
  LStack<int> st;
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, PushingObj) {
  LStack<int> st;
  st.push(1);
  EXPECT_FALSE(st.isEmpty());
}

TEST(LStackTest, PopingObj) {
  LStack<int> st;
  st.push(1);
  EXPECT_FALSE(st.isEmpty());

  st.pop();
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, TopReturnsLastPushed) {
  LStack<int> st;
  st.push(1);
  st.push(2);
  st.push(3);
  EXPECT_EQ(st.top(), 3);
}

TEST(LStackTest, PopReturnsLastPushed) {
  LStack<int> st;
  st.push(1);
  st.push(2);
  st.push(3);
  EXPECT_EQ(st.pop(), 3);
  EXPECT_EQ(st.pop(), 2);
  EXPECT_EQ(st.pop(), 1);
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, TopDoesntModifyStack) {
  LStack<int> st;
  st.push(42);
  EXPECT_EQ(st.top(), 42);
  EXPECT_EQ(st.top(), 42);
  EXPECT_FALSE(st.isEmpty());
}

TEST(LStackTest, LIFOOrder) {
  LStack<int> st;
  for (int i = 0; i < 5; ++i)
    st.push(i);
  for (int i = 4; i >= 0; --i)
    EXPECT_EQ(st.pop(), i);
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, CantPopEmptyStack) { ASSERT_ANY_THROW(LStack<int>().pop()); }

TEST(LStackTest, CantTopEmptyStack) { ASSERT_ANY_THROW(LStack<int>().top()); }

TEST(LStackTest, CopyConstructor) {
  LStack<int> st1;
  st1.push(1);
  st1.push(2);
  st1.push(3);

  LStack<int> st2(st1);
  EXPECT_FALSE(st2.isEmpty());
  EXPECT_EQ(st1, st2);

  for (int i = 0; i < 3; ++i) {
    EXPECT_EQ(st1.pop(), st2.pop());
  }
  EXPECT_TRUE(st2.isEmpty());
}

TEST(LStackTest, CopyConstructorEmpty) {
  LStack<int> st1;
  LStack<int> st2(st1);
  EXPECT_TRUE(st2.isEmpty());
  EXPECT_EQ(st1, st2);
}

TEST(LStackTest, CopyConstructorIsDeep) {
  LStack<int> st1;
  st1.push(1);
  st1.push(2);

  LStack<int> st2(st1);

  st1.pop();
  EXPECT_EQ(st1.pop(), 1);

  EXPECT_EQ(st2.pop(), 2);
  EXPECT_EQ(st2.pop(), 1);
  EXPECT_TRUE(st2.isEmpty());
}

TEST(LStackTest, EqOperator) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);
  st1.push(3);

  st2 = st1;
  EXPECT_FALSE(st2.isEmpty());
  EXPECT_EQ(st1, st2);

  for (int i = 0; i < 3; ++i) {
    EXPECT_EQ(st1.pop(), st2.pop());
  }
  EXPECT_TRUE(st2.isEmpty());
}

TEST(LStackTest, AssignToEmptyFromNonEmpty) {
  LStack<int> st1, st2;
  st1.push(10);

  st2 = st1;
  EXPECT_FALSE(st2.isEmpty());
  EXPECT_EQ(st2.top(), 10);
}

TEST(LStackTest, AssignToNonEmptyFromEmpty) {
  LStack<int> st1;
  st1.push(1);
  st1.push(2);

  LStack<int> st2;
  st2 = st1;

  LStack<int> empty;
  st2 = empty;
  EXPECT_TRUE(st2.isEmpty());
  EXPECT_EQ(st2, empty);
}

TEST(LStackTest, SelfAssignment) {
  LStack<int> st;
  st.push(1);
  st.push(2);

  LStack<int> &ref = st;
  st = ref;

  EXPECT_EQ(st.pop(), 2);
  EXPECT_EQ(st.pop(), 1);
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, AssignIsDeep) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);

  st2 = st1;
  st1.pop();

  EXPECT_EQ(st2.pop(), 2);
  EXPECT_EQ(st2.pop(), 1);
  EXPECT_TRUE(st2.isEmpty());
}

TEST(LStackTest, EqualitySame) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);
  st2.push(1);
  st2.push(2);
  EXPECT_TRUE(st1 == st2);
}

TEST(LStackTest, EqualityBothEmpty) {
  LStack<int> st1, st2;
  EXPECT_TRUE(st1 == st2);
}

TEST(LStackTest, EqualityDifferentValues) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);
  st2.push(1);
  st2.push(3);
  EXPECT_FALSE(st1 == st2);
}

TEST(LStackTest, EqualityDifferentSizes) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);
  st2.push(1);
  EXPECT_FALSE(st1 == st2);
  EXPECT_FALSE(st2 == st1);
}

TEST(LStackTest, EqualityOrderMatters) {
  LStack<int> st1, st2;
  st1.push(1);
  st1.push(2);
  st2.push(2);
  st2.push(1);
  EXPECT_FALSE(st1 == st2);
}

TEST(LStackTest, EqualityWorksOnConstObjects) {
  LStack<int> a, b;
  a.push(7);
  b.push(7);
  const LStack<int> &ca = a;
  const LStack<int> &cb = b;
  EXPECT_TRUE(ca == cb);
}

TEST(LStackTest, WorksWithStrings) {
  LStack<std::string> st;
  st.push("first");
  st.push("second");
  st.push("third");

  EXPECT_EQ(st.top(), "third");
  EXPECT_EQ(st.pop(), "third");
  EXPECT_EQ(st.pop(), "second");
  EXPECT_EQ(st.pop(), "first");
  EXPECT_TRUE(st.isEmpty());
}

TEST(LStackTest, CopyWithStrings) {
  LStack<std::string> st1;
  st1.push("a");
  st1.push("b");

  LStack<std::string> st2(st1);
  EXPECT_EQ(st1, st2);

  st2.push("c");
  EXPECT_FALSE(st1 == st2);
  EXPECT_EQ(st1.pop(), "b");
}
