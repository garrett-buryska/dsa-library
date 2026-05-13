#include <gtest/gtest.h>
#include "../headers/linked_list.h"
#include <string>

// ---------------------------------------------------------
// 1. INITIALIZATION & STATE TESTS
// ---------------------------------------------------------
TEST(LinkedListTest, InitialStateIsEmpty) {
    LinkedList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

// ---------------------------------------------------------
// 2. PUSH & POP (BOUNDARY CONDITIONS)
// ---------------------------------------------------------
TEST(LinkedListTest, PushFrontAndBack) {
    LinkedList<int> list;
    
    list.push_front(10);
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 10);

    list.push_back(20);
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 20);
    
    list.push_front(5);
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 5);
}

TEST(LinkedListTest, PopBackAndFrontSingleElement) {
    LinkedList<int> list;
    list.push_back(100);
    
    int val = list.pop_back();
    EXPECT_EQ(val, 100);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, PopMultipleElements) {
    LinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_EQ(list.pop_front(), 1);
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front(), 2);

    EXPECT_EQ(list.pop_back(), 3);
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.back(), 2);
}

// ---------------------------------------------------------
// 3. INSERTION & REMOVAL (EQUIVALENCE PARTITIONING)
// ---------------------------------------------------------
TEST(LinkedListTest, InsertAtVariousPositions) {
    LinkedList<int> list;
    
    list.insert(0, 10); // Insert into empty
    EXPECT_EQ(list[0], 10);
    
    list.insert(1, 30); // Insert at tail
    EXPECT_EQ(list[1], 30);
    
    list.insert(1, 20); // Insert in middle
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);
}

TEST(LinkedListTest, RemoveByIndex) {
    LinkedList<int> list;
    for (int i = 0; i < 5; ++i) list.push_back(i * 10); // 0, 10, 20, 30, 40

    list.remove(2); // Remove middle (20)
    EXPECT_EQ(list.size(), 4);
    EXPECT_EQ(list[2], 30);

    list.remove(0); // Remove front (0)
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 10);

    list.remove(list.size() - 1); // Remove back (40)
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.back(), 30);
}

TEST(LinkedListTest, RemoveByValue) {
    LinkedList<std::string> list;
    list.push_back("Alpha");
    list.push_back("Bravo");
    list.push_back("Charlie");
    list.push_back("Bravo"); // Duplicate value

    EXPECT_TRUE(list.remove_value("Bravo")); // Should remove first or all occurrences
    EXPECT_FALSE(list.contains("Bravo"));    // Assuming it removes all
    EXPECT_EQ(list.size(), 2);
    
    EXPECT_FALSE(list.remove_value("Zulu")); // Non-existent
}

// ---------------------------------------------------------
// 4. SEARCH & ACCESS
// ---------------------------------------------------------
TEST(LinkedListTest, FindAndContains) {
    LinkedList<int> list;
    list.push_back(5);
    list.push_back(15);
    list.push_back(25);

    EXPECT_TRUE(list.contains(15));
    EXPECT_FALSE(list.contains(99));

    EXPECT_EQ(list.find(5), 0);
    EXPECT_EQ(list.find(25), 2);
    EXPECT_EQ(list.find(99), -1);
}

TEST(LinkedListTest, OperatorBracketAccess) {
    LinkedList<int> list;
    list.push_back(100);
    list.push_back(200);
    
    EXPECT_EQ(list[0], 100);
    EXPECT_EQ(list[1], 200);
}

// ---------------------------------------------------------
// 5. UTILITY FUNCTIONS
// ---------------------------------------------------------
TEST(LinkedListTest, ClearList) {
    LinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, ReverseList) {
    LinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.reverse();
    
    EXPECT_EQ(list.front(), 3);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list.back(), 1);
}

// ---------------------------------------------------------
// 6. MEMORY & RULE OF THREE (COPY/ASSIGNMENT)
// ---------------------------------------------------------
TEST(LinkedListTest, CopyConstructor) {
    LinkedList<int> original;
    original.push_back(1);
    original.push_back(2);

    LinkedList<int> copy(original);
    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy[0], 1);
    
    // Ensure deep copy
    copy.push_back(3);
    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(copy.size(), 3);
}

TEST(LinkedListTest, AssignmentOperator) {
    LinkedList<int> list1;
    list1.push_back(10);
    
    LinkedList<int> list2;
    list2.push_back(99);
    list2.push_back(100);

    list1 = list2;
    EXPECT_EQ(list1.size(), 2);
    EXPECT_EQ(list1[0], 99);

    // Self-assignment check
    list1 = list1; 
    EXPECT_EQ(list1.size(), 2);
}

// ---------------------------------------------------------
// 7. ITERATOR SUPPORT
// ---------------------------------------------------------
TEST(LinkedListTest, IteratorLoop) {
    LinkedList<int> list;
    for(int i = 1; i <= 3; ++i) list.push_back(i * 10);

    int expected = 10;
    for (int val : list) {
        EXPECT_EQ(val, expected);
        expected += 10;
    }
}

// ---------------------------------------------------------
// 8. ROBUSTNESS & AIRLINE STANDARDS (EXPECTED FAILURES)
// * NOTE: Your current code will crash on these tests. *
// * You must update the code to throw std::out_of_range *
// ---------------------------------------------------------
TEST(LinkedListTest, OutOfBoundsAccessThrows) {
    LinkedList<int> list;
    list.push_back(1);
    
    // Airline standards dictate out-of-bounds must be caught, not crashed.
    EXPECT_THROW(list[1], std::out_of_range);
    EXPECT_THROW(list.remove(5), std::out_of_range);
    EXPECT_THROW(list.insert(5, 100), std::out_of_range);
}

TEST(LinkedListTest, PopEmptyListThrows) {
    LinkedList<int> list;
    EXPECT_THROW(list.pop_back(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

// ---------------------------------------------------------
// 9. MOVE SEMANTICS (C++11 Optimization)
// ---------------------------------------------------------
TEST(LinkedListTest, MoveConstructor) {
    LinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    // Trigger Move Constructor
    LinkedList<int> moved_to(std::move(list));

    EXPECT_EQ(moved_to.size(), 3);
    EXPECT_EQ(moved_to.front(), 1);
    
    // The source list should now be empty/reset
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(LinkedListTest, MoveAssignment) {
    LinkedList<int> list_a;
    list_a.push_back(100);
    
    LinkedList<int> list_b;
    list_b.push_back(1);
    list_b.push_back(2);

    // Trigger Move Assignment
    list_a = std::move(list_b);

    EXPECT_EQ(list_a.size(), 2);
    EXPECT_EQ(list_a.front(), 1);
    EXPECT_TRUE(list_b.empty());
}

// ---------------------------------------------------------
// 10. CONST CORRECTNESS
// ---------------------------------------------------------
void ConstTestHelper(const LinkedList<int>& const_list) {
    // This will fail to compile if you don't have:
    // 1. const T& operator[](size_t) const
    // 2. ConstIterator/cbegin/cend or const begin/end
    EXPECT_FALSE(const_list.empty());
    EXPECT_EQ(const_list[0], 10); 
    
    int count = 0;
    for (const auto& val : const_list) {
        (void)val;
        count++;
    }
    EXPECT_EQ(count, 1);
}

TEST(LinkedListTest, ConstAccessAndIteration) {
    LinkedList<int> list;
    list.push_back(10);
    ConstTestHelper(list);
}

// ---------------------------------------------------------
// 11. SEARCH EFFICIENCY (BIDIRECTIONAL)
// ---------------------------------------------------------
TEST(LinkedListTest, OptimizedSearchBackHalf) {
    LinkedList<int> list;
    for(int i = 0; i < 100; ++i) list.push_back(i);

    // Testing access at the very end
    // An efficient implementation should start from 'tail'
    EXPECT_EQ(list[99], 99);
    
    list.insert(99, 999); // Insert near the end
    EXPECT_EQ(list[99], 999);
    EXPECT_EQ(list[100], 99);
}

// ---------------------------------------------------------
// 12. INITIALIZER LIST SUPPORT
// ---------------------------------------------------------
TEST(LinkedListTest, InitializerListConstructor) {
    // This requires: LinkedList(std::initializer_list<T> list)
    LinkedList<int> list = {1, 2, 3, 4, 5};
    
    EXPECT_EQ(list.size(), 5);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 5);
}

// ---------------------------------------------------------
// 13. EXCEPTION SAFETY (COPY-AND-SWAP)
// ---------------------------------------------------------
TEST(LinkedListTest, AssignmentIsExceptionSafe) {
    LinkedList<int> list1 = {1, 2, 3};
    LinkedList<int> list2 = {10, 20};

    // If you implement Copy-and-Swap, list1 will only be 
    // modified if the copy of list2 succeeds.
    list1 = list2;
    EXPECT_EQ(list1.size(), 2);
    EXPECT_EQ(list1.front(), 10);
}