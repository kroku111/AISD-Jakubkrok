#include <iostream>
#include <cassert>
#include <utility>
#include <string>
#include "myqueue.hpp"

void test_basic_fifo() {
    MyQueue<int> q(5);
    assert(q.empty());
    assert(!q.full());
    assert(q.size() == 0);
    assert(q.max_size() == 5);

    for (int item : {1, 2, 3, 5, 7}) {
        q.push(item);
    }

    assert(q.full());
    assert(q.size() == 5);
    assert(q.front() == 1);
    assert(q.back() == 7);

    q.front() = 11;
    q.back() = 77;
    assert(q.front() == 11);
    assert(q.back() == 77);

    q.pop();
    assert(q.front() == 2);
    assert(q.size() == 4);
    assert(!q.full());

    q.clear();
    assert(q.empty());
    assert(q.size() == 0);
}

void test_circular_wraparound() {
    MyQueue<int> q(3);
    q.push(10);
    q.push(20);
    q.push(30);
    assert(q.full());

    // Usuniecie dwoch elementow przesuwa head do przodu
    q.pop();
    q.pop();
    assert(q.size() == 1);
    assert(q.front() == 30);

    // Dodanie kolejnych elementow zawija tail na poczatek tablicy
    q.push(40);
    q.push(50);
    assert(q.full());
    assert(q.size() == 3);
    assert(q.front() == 30);
    assert(q.back() == 50);

    q.pop();
    assert(q.front() == 40);
    q.pop();
    assert(q.front() == 50);
    q.pop();
    assert(q.empty());
}

void test_copy_and_move() {
    MyQueue<std::string> q1(4);
    q1.push("pierwszy");
    q1.push("drugi");

    MyQueue<std::string> q2(q1);
    assert(q2.size() == 2);
    assert(q2.front() == "pierwszy");
    assert(q2.back() == "drugi");

    MyQueue<std::string> q3;
    q3 = q1;
    assert(q3.size() == 2);
    assert(q3.front() == "pierwszy");
    assert(q3.back() == "drugi");

    MyQueue<std::string> q4(std::move(q1));
    assert(q4.size() == 2);
    assert(q4.front() == "pierwszy");
    assert(q1.empty());
    assert(q1.max_size() == 0);

    MyQueue<std::string> q5;
    q5 = std::move(q4);
    assert(q5.size() == 2);
    assert(q5.back() == "drugi");
    assert(q4.empty());
    assert(q4.max_size() == 0);
}

int main() {
    test_basic_fifo();
    test_circular_wraparound();
    test_copy_and_move();

    std::cout << "Wszystkie testy MyQueue zakonczone powodzeniem!\n";
    return 0;
}