#include <iostream>
#include <cassert>
#include <utility>
#include "mydeque.hpp"

void test_basic() {
    MyDeque<int> dq(4);
    assert(dq.empty());
    assert(!dq.full());
    assert(dq.size() == 0);
    assert(dq.max_size() == 4);

    dq.push_back(11);
    dq.push_back(22);
    dq.push_front(33);
    dq.push_front(44);

    // Zawartosc: 44 33 11 22
    assert(dq.full());
    assert(dq.size() == 4);
    assert(dq.front() == 44);
    assert(dq.back() == 22);

    dq.pop_front();
    assert(dq.front() == 33);
    assert(dq.size() == 3);

    dq.pop_back();
    assert(dq.back() == 11);
    assert(dq.size() == 2);

    dq.clear();
    assert(dq.empty());
    assert(dq.size() == 0);
}

void test_indexed_operations() {
    MyDeque<int> dq(5);
    dq.push_back(10);
    dq.push_back(30);
    dq.insert(1, 20); // 10 20 30
    dq.insert(0, 5);  // 5 10 20 30
    dq.insert(4, 40); // 5 10 20 30 40

    assert(dq.full());
    assert(dq[0] == 5);
    assert(dq[2] == 20);
    assert(dq[4] == 40);
    assert(dq.index(30) == 3);
    assert(dq.index(99) == -1);

    dq.erase(2); // 5 10 30 40
    assert(dq.size() == 4);
    assert(dq[2] == 30);
}

void test_copy_and_move() {
    MyDeque<int> dq1(4);
    dq1.push_back(1);
    dq1.push_back(2);

    MyDeque<int> dq2(dq1);
    assert(dq2.size() == 2);
    assert(dq2.front() == 1 && dq2.back() == 2);

    MyDeque<int> dq3;
    dq3 = dq1;
    assert(dq3.size() == 2);
    assert(dq3.front() == 1 && dq3.back() == 2);

    MyDeque<int> dq4(std::move(dq1));
    assert(dq4.size() == 2);
    assert(dq1.empty());
    assert(dq1.max_size() == 0);
}

int main() {
    test_basic();
    test_indexed_operations();
    test_copy_and_move();

    std::cout << "Wszystkie testy MyDeque zakonczone powodzeniem!\n";
    return 0;
}