#include <gtest/gtest.h>
#include <string>
#include <utility>

#include "../Array.h"
#include "TestClasses.h"

TEST(ArrayTest, Constructors) {
	Array<int> a;
	Array<int> b(4);
	EXPECT_EQ(0, a.size());
	EXPECT_EQ(0, b.size());
}

TEST(ArrayTest, Insert) {
	Array<int> a;
	for (int i = 0; i < 10; i++) {
		EXPECT_EQ(i, a.insert(i));
	}
	ASSERT_EQ(10, a.size());
	for (int i = 0; i < 10; i++) {
		EXPECT_EQ(i, a[i]);
	}
}

TEST(ArrayTest, IndexedInsert) {
	Array<int> a(2);
	a.insert(2);
	a.insert(4);
	EXPECT_EQ(1, a.insert(1, 3));
	EXPECT_EQ(0, a.insert(0, 1));
	EXPECT_EQ(4, a.insert(4, 5));
	ASSERT_EQ(5, a.size());
	for (int i = 0; i < 5; i++) {
		EXPECT_EQ(i + 1, a[i]);
	}
}

TEST(ArrayTest, Grow) {
	Array<int> a(2);
	for (int i = 0; i < 100; i++) {
		a.insert(i);
	}
	ASSERT_EQ(100, a.size());
	for (int i = 0; i < 100; i++) {
		EXPECT_EQ(i, a[i]);
	}
}

TEST(ArrayTest, Remove) {
	Array<int> a;
	for (int i = 1; i <= 5; i++) {
		a.insert(i);
	}
	a.remove(0);
	a.remove(1);
	a.remove(2);
	ASSERT_EQ(2, a.size());
	EXPECT_EQ(2, a[0]);
	EXPECT_EQ(4, a[1]);
	a.remove(0);
	a.remove(0);
	EXPECT_EQ(0, a.size());
	a.insert(10);
	ASSERT_EQ(1, a.size());
	EXPECT_EQ(10, a[0]);
}

TEST(ArrayTest, IndexOperator) {
	Array<int> a;
	a.insert(10);
	a.insert(20);
	a[0] = 30;
	EXPECT_EQ(30, a[0]);
	EXPECT_EQ(20, a[1]);
	const Array<int>& b = a;
	EXPECT_EQ(30, b[0]);
	EXPECT_EQ(20, b[1]);
}

TEST(ArrayTest, Strings) {
	Array<std::string> a(2);
	const std::string first(100, 'a');
	const std::string second(100, 'b');
	const std::string third(100, 'c');
	a.insert(first);
	a.insert(third);
	a.insert(1, second);
	ASSERT_EQ(3, a.size());
	EXPECT_EQ(first, a[0]);
	EXPECT_EQ(second, a[1]);
	EXPECT_EQ(third, a[2]);
	a.remove(1);
	ASSERT_EQ(2, a.size());
	EXPECT_EQ(first, a[0]);
	EXPECT_EQ(third, a[1]);
}

TEST(ArrayTest, InsertSelfReference) {
	Array<std::string> a(2);
	a.insert("first");
	a.insert("second");
	a.insert(0, a[1]);
	ASSERT_EQ(3, a.size());
	EXPECT_EQ("second", a[0]);
	EXPECT_EQ("first", a[1]);
	EXPECT_EQ("second", a[2]);
	a.insert(0, a[2]);
	ASSERT_EQ(4, a.size());
	EXPECT_EQ("second", a[0]);
	EXPECT_EQ("second", a[1]);
	EXPECT_EQ("first", a[2]);
	EXPECT_EQ("second", a[3]);
}

TEST(ArrayTest, CopyConstructor) {
	Array<std::string> a(2);
	a.insert("first");
	a.insert("second");
	Array<std::string> b(a);
	ASSERT_EQ(a.size(), b.size());
	EXPECT_EQ(a[0], b[0]);
	EXPECT_EQ(a[1], b[1]);
	EXPECT_NE(&a[0], &b[0]);
	EXPECT_NE(&a[1], &b[1]);
	b[0] = "third";
	EXPECT_EQ("first", a[0]);
	EXPECT_EQ("third", b[0]);
}

TEST(ArrayTest, CopyAssignment) {
	Array<std::string> a(2);
	a.insert("first");
	a.insert("second");
	Array<std::string> b;
	b.insert("old value");
	b = a;
	ASSERT_EQ(a.size(), b.size());
	EXPECT_EQ(a[0], b[0]);
	EXPECT_EQ(a[1], b[1]);
	EXPECT_NE(&a[0], &b[0]);
	b[1] = "third";
	EXPECT_EQ("second", a[1]);
	EXPECT_EQ("third", b[1]);
}

TEST(ArrayTest, MoveConstructor) {
	Array<std::string> a(2);
	a.insert("first");
	a.insert("second");
	std::string* data = &a[0];
	Array<std::string> b(std::move(a));
	ASSERT_EQ(2, b.size());
	EXPECT_EQ("first", b[0]);
	EXPECT_EQ("second", b[1]);
	EXPECT_EQ(data, &b[0]);
	EXPECT_EQ(0, a.size());
	a.insert("new value");
	ASSERT_EQ(1, a.size());
	EXPECT_EQ("new value", a[0]);
}

TEST(ArrayTest, MoveAssignment) {
	Array<std::string> a(2);
	a.insert("first");
	a.insert("second");
	std::string* data = &a[0];
	Array<std::string> b;
	b.insert("old value");
	b = std::move(a);
	ASSERT_EQ(2, b.size());
	EXPECT_EQ("first", b[0]);
	EXPECT_EQ("second", b[1]);
	EXPECT_EQ(data, &b[0]);
	EXPECT_EQ(0, a.size());
	a.insert("new value");
	ASSERT_EQ(1, a.size());
	EXPECT_EQ("new value", a[0]);
}

TEST(ArrayTest, SelfAssignment) {
	Array<int> a;
	a.insert(1);
	a.insert(2);
	Array<int>& b = a;
	a = b;
	ASSERT_EQ(2, a.size());
	EXPECT_EQ(1, a[0]);
	EXPECT_EQ(2, a[1]);
	a = std::move(b);
	ASSERT_EQ(2, a.size());
	EXPECT_EQ(1, a[0]);
	EXPECT_EQ(2, a[1]);
}

TEST(ArrayTest, ObjectLifetime) {
	EXPECT_EQ(0, Movable::alive_count);
	{
		Array<Movable> a(2);
		a.insert(Movable(1));
		a.insert(Movable(2));
		EXPECT_EQ(2, Movable::alive_count);
		a.insert(1, Movable(3));
		EXPECT_EQ(3, Movable::alive_count);
		a.remove(0);
		EXPECT_EQ(2, Movable::alive_count);
		Array<Movable> b(a);
		EXPECT_EQ(4, Movable::alive_count);
		b = a;
		EXPECT_EQ(4, Movable::alive_count);
		b = std::move(a);
		EXPECT_EQ(2, Movable::alive_count);
		EXPECT_EQ(0, a.size());
	}
	EXPECT_EQ(0, Movable::alive_count);
}

TEST(ArrayTest, MovableElements) {
	Array<Movable> a(2);
	a.insert(Movable(1));
	a.insert(Movable(2));
	Movable::move_count = 0;
	a.insert(Movable(3));
	EXPECT_GE(Movable::move_count, 2);
	ASSERT_EQ(3, a.size());
	EXPECT_EQ(1, a[0].value);
	EXPECT_EQ(2, a[1].value);
	EXPECT_EQ(3, a[2].value);
}

TEST(ArrayTest, UnmovableElements) {
	Array<Unmovable> a(2);
	a.insert(Unmovable(1));
	a.insert(Unmovable(3));
	a.insert(1, Unmovable(2));
	ASSERT_EQ(3, a.size());
	EXPECT_EQ(1, a[0].value);
	EXPECT_EQ(2, a[1].value);
	EXPECT_EQ(3, a[2].value);
	a.remove(1);
	ASSERT_EQ(2, a.size());
	EXPECT_EQ(1, a[0].value);
	EXPECT_EQ(3, a[1].value);
}

TEST(ArrayTest, Iterator) {
	Array<int> a;
	a.insert(1);
	a.insert(2);
	a.insert(3);

	auto it = a.iterator();
	EXPECT_EQ(1, it.get());

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(2, it.get());
	it.set(20);
	EXPECT_EQ(20, a[1]);

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(3, it.get());
	EXPECT_FALSE(it.hasNext());
}

TEST(ArrayTest, ReverseIterator) {
	Array<int> a;
	a.insert(1);
	a.insert(2);
	a.insert(3);

	auto it = a.reverseIterator();
	EXPECT_EQ(3, it.get());

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(2, it.get());
	it.set(20);
	EXPECT_EQ(20, a[1]);

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(1, it.get());
	EXPECT_FALSE(it.hasNext());
}

TEST(ArrayTest, ConstIterator) {
	Array<int> a;
	a.insert(1);
	a.insert(2);
	const Array<int>& b = a;

	auto it = b.iterator();
	EXPECT_EQ(1, it.get());

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(2, it.get());
	EXPECT_FALSE(it.hasNext());
}

TEST(ArrayTest, ReverseConstIterator) {
	Array<int> a;
	a.insert(1);
	a.insert(2);
	const Array<int>& b = a;

	auto it = b.reverseIterator();
	EXPECT_EQ(2, it.get());

	ASSERT_TRUE(it.hasNext());
	it.next();
	EXPECT_EQ(1, it.get());
	EXPECT_FALSE(it.hasNext());
}

TEST(ArrayTest, EmptyIterators) {
	Array<int> a;
	EXPECT_FALSE(a.iterator().hasNext());
	EXPECT_FALSE(a.reverseIterator().hasNext());
	const Array<int>& b = a;
	EXPECT_FALSE(b.iterator().hasNext());
	EXPECT_FALSE(b.reverseIterator().hasNext());
}

TEST(ArrayTest, SingleElementIterators) {
	Array<int> a;
	a.insert(1);
	auto it = a.iterator();
	auto reverse_it = a.reverseIterator();
	EXPECT_EQ(1, it.get());
	EXPECT_EQ(1, reverse_it.get());
	EXPECT_FALSE(it.hasNext());
	EXPECT_FALSE(reverse_it.hasNext());
}
