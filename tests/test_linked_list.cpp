// test_linked_list.cpp
//
// Comprehensive test suite for a Linked List implementation.
//
// Assumptions about your linked list class:
// ---------------------------------------------------------
// Template class:
//     template<typename T>
//     class LinkedList
//
// Expected methods (recommended):
// ---------------------------------------------------------
// void push_front(const T&)
// void push_back(const T&)
// void pop_front()
// void pop_back()
// void insert(size_t index, const T&)
// void remove(size_t index)
// bool remove_value(const T&)
// T& front()
// T& back()
// bool empty() const
// size_t size() const
// void clear()
// bool contains(const T&) const
// int find(const T&) const
//
// Optional iterator support:
// begin(), end()
//
// Optional:
// reverse()
// operator[]
//
// Adjust names if your implementation differs.
//

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Replace with your actual header
#include "../headers/linked_list.h"

using std::cout;
using std::endl;

template<typename T>
void print_test_result(const std::string& testName, bool passed)
{
    cout << "["
         << (passed ? "PASS" : "FAIL")
         << "] "
         << testName
         << endl;
}

void test_default_constructor()
{
    LinkedList<int> list;

    assert(list.empty());
    assert(list.size() == 0);

    print_test_result<int>("Default Constructor", true);
}

void test_push_front()
{
    LinkedList<int> list;

    list.push_front(10);
    list.push_front(20);
    list.push_front(30);

    assert(list.size() == 3);
    assert(list.front() == 30);

    print_test_result<int>("Push Front", true);
}

void test_push_back()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    assert(list.size() == 3);
    assert(list.front() == 1);
    assert(list.back() == 3);

    print_test_result<int>("Push Back", true);
}

void test_pop_front()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_front();

    assert(list.size() == 2);
    assert(list.front() == 2);

    list.pop_front();
    list.pop_front();

    assert(list.empty());

    print_test_result<int>("Pop Front", true);
}

void test_pop_back()
{
    LinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.pop_back();

    assert(list.size() == 2);
    assert(list.back() == 20);

    list.pop_back();
    list.pop_back();

    assert(list.empty());

    print_test_result<int>("Pop Back", true);
}

void test_insert()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(3);

    list.insert(1, 2);

    assert(list.size() == 3);

    // Assuming operator[] exists
    assert(list[0] == 1);
    assert(list[1] == 2);
    assert(list[2] == 3);

    print_test_result<int>("Insert", true);
}

void test_remove_by_index()
{
    LinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.remove(1);

    assert(list.size() == 2);
    assert(list[0] == 10);
    assert(list[1] == 30);

    print_test_result<int>("Remove By Index", true);
}

void test_remove_value()
{
    LinkedList<int> list;

    list.push_back(5);
    list.push_back(10);
    list.push_back(15);

    bool removed = list.remove_value(10);

    assert(removed);
    assert(list.size() == 2);
    assert(!list.contains(10));

    print_test_result<int>("Remove By Value", true);
}

void test_contains()
{
    LinkedList<int> list;

    list.push_back(7);
    list.push_back(14);

    assert(list.contains(7));
    assert(!list.contains(100));

    print_test_result<int>("Contains", true);
}

void test_find()
{
    LinkedList<int> list;

    list.push_back(100);
    list.push_back(200);
    list.push_back(300);

    assert(list.find(100) == 0);
    assert(list.find(300) == 2);
    assert(list.find(999) == -1);

    print_test_result<int>("Find", true);
}

void test_clear()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.clear();

    assert(list.empty());
    assert(list.size() == 0);

    print_test_result<int>("Clear", true);
}

void test_reverse()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.reverse();

    assert(list[0] == 3);
    assert(list[1] == 2);
    assert(list[2] == 1);

    print_test_result<int>("Reverse", true);
}

void test_copy_constructor()
{
    LinkedList<int> original;

    original.push_back(1);
    original.push_back(2);
    original.push_back(3);

    LinkedList<int> copy(original);

    assert(copy.size() == 3);

    copy.pop_back();

    // Ensure deep copy
    assert(original.size() == 3);
    assert(copy.size() == 2);

    print_test_result<int>("Copy Constructor", true);
}

void test_assignment_operator()
{
    LinkedList<int> a;
    a.push_back(1);
    a.push_back(2);

    LinkedList<int> b;
    b.push_back(99);

    b = a;

    assert(b.size() == 2);
    assert(b[0] == 1);
    assert(b[1] == 2);

    b.pop_back();

    // Ensure deep copy
    assert(a.size() == 2);
    assert(b.size() == 1);

    print_test_result<int>("Assignment Operator", true);
}

void test_single_element_operations()
{
    LinkedList<int> list;

    list.push_back(42);

    assert(list.front() == 42);
    assert(list.back() == 42);

    list.pop_front();

    assert(list.empty());

    print_test_result<int>("Single Element Operations", true);
}

void test_large_data()
{
    LinkedList<int> list;

    const int N = 10000;

    for (int i = 0; i < N; ++i)
    {
        list.push_back(i);
    }

    assert(list.size() == N);
    assert(list.front() == 0);
    assert(list.back() == N - 1);

    print_test_result<int>("Large Data", true);
}

void test_iterator_support()
{
    LinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    int expected = 1;

    for (int value : list)
    {
        assert(value == expected);
        expected++;
    }

    print_test_result<int>("Iterator Support", true);
}

int main()
{
    cout << "==============================" << endl;
    cout << "LINKED LIST TEST SUITE" << endl;
    cout << "==============================" << endl;

    test_default_constructor();
    test_push_front();
    test_push_back();
    test_pop_front();
    test_pop_back();
    test_insert();
    test_remove_by_index();
    test_remove_value();
    test_contains();
    test_find();
    test_clear();
    test_reverse();
    test_copy_constructor();
    test_assignment_operator();
    test_single_element_operations();
    test_large_data();

    // Uncomment if iterators implemented
    test_iterator_support();

    cout << endl;
    cout << "All tests completed successfully." << endl;

    return 0;
}