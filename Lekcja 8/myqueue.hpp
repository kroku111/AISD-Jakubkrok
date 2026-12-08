#ifndef MYQUEUE_HPP
#define MYQUEUE_HPP

#include <iostream>
#include <cassert>
#include <utility>

template <typename T>
class MyQueue {
    T* tab;
    std::size_t msize; // najwieksza mozliwa liczba elementow plus jeden
    std::size_t head;  // pierwszy do pobrania
    std::size_t tail;  // pierwsza wolna pozycja

public:
    MyQueue(std::size_t s = 10) : msize(s + 1), head(0), tail(0) {
        tab = new T[msize];
        assert(tab != nullptr);
    }

    ~MyQueue() {
        delete[] tab;
    }

    MyQueue(const MyQueue& other)
        : msize(other.msize), head(other.head), tail(other.tail) {
        tab = new T[msize];
        assert(tab != nullptr);
        for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
            tab[i] = other.tab[i];
        }
    }

    MyQueue(MyQueue&& other) noexcept
        : tab(other.tab), msize(other.msize), head(other.head), tail(other.tail) {
        other.tab = nullptr;
        other.msize = 1;
        other.head = 0;
        other.tail = 0;
    }

    MyQueue& operator=(const MyQueue& other) {
        if (this != &other) {
            delete[] tab;
            msize = other.msize;
            head = other.head;
            tail = other.tail;
            tab = new T[msize];
            assert(tab != nullptr);
            for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
                tab[i] = other.tab[i];
            }
        }
        return *this;
    }

    MyQueue& operator=(MyQueue&& other) noexcept {
        if (this != &other) {
            delete[] tab;
            tab = other.tab;
            msize = other.msize;
            head = other.head;
            tail = other.tail;
            other.tab = nullptr;
            other.msize = 1;
            other.head = 0;
            other.tail = 0;
        }
        return *this;
    }

    bool empty() const { return head == tail; }
    bool full() const { return (head + msize - 1) % msize == tail; }
    std::size_t size() const { return (tail - head + msize) % msize; }
    std::size_t max_size() const { return msize - 1; }

    void push(const T& item);
    void push(T&& item);

    T& front() {
        assert(!empty());
        return tab[head];
    }

    T& back() {
        assert(!empty());
        return tab[(tail + msize - 1) % msize];
    }

    void pop();
    void clear();
    void display() const;
};

template <typename T>
void MyQueue<T>::push(const T& item) {
    assert(!full());
    tab[tail] = item;
    tail = (tail + 1) % msize;
}

template <typename T>
void MyQueue<T>::push(T&& item) {
    assert(!full());
    tab[tail] = std::move(item);
    tail = (tail + 1) % msize;
}

template <typename T>
void MyQueue<T>::pop() {
    assert(!empty());
    tab[head] = T();
    head = (head + 1) % msize;
}

template <typename T>
void MyQueue<T>::clear() {
    while (!empty()) {
        pop();
    }
    head = 0;
    tail = 0;
}

template <typename T>
void MyQueue<T>::display() const {
    for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
        std::cout << tab[i] << " ";
    }
    std::cout << std::endl;
}

#endif // MYQUEUE_HPP