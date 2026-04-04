#pragma once
#include <stdexcept>

// Function that implements a circular deque using a fixed-size array that grows and shrinks dynamically
template <typename T>
class CircularDeque {
public:
    explicit CircularDeque(int capacity = 8);
    ~CircularDeque();

    void enqueue_front(const T& value);
    void enqueue_back(const T& value);
    T dequeue_front();
    T dequeue_back();
    T& front() const;
    T& back() const;
    bool empty() const;
    int size() const;
    int capacity() const;
    void clear();

private:
    T* data_;
    int front_;
    int back_;
    int size_;
    int capacity_;

    static constexpr double GROW_THRESHOLD  = 0.75;
    static constexpr double SHRINK_THRESHOLD = 0.25;
    static constexpr int    MIN_CAPACITY     = 8;

    void grow();
    void shrink();
    void resize(int new_capacity);
};

// Function that initializes the deque with a given capacity
template <typename T>
CircularDeque<T>::CircularDeque(int capacity)
    : front_(0), back_(0), size_(0), capacity_(capacity) {
    data_ = new T[capacity_];
}

template <typename T>
CircularDeque<T>::~CircularDeque() {
    delete[] data_;
}

// Function that adds an element to the front of the deque
template <typename T>
void CircularDeque<T>::enqueue_front(const T& value) {
    if (static_cast<double>(size_) / capacity_ >= GROW_THRESHOLD) grow();
    front_ = (front_ - 1 + capacity_) % capacity_;
    data_[front_] = value;
    ++size_;
}

// Function that adds an element to the back of the deque
template <typename T>
void CircularDeque<T>::enqueue_back(const T& value) {
    if (static_cast<double>(size_) / capacity_ >= GROW_THRESHOLD) grow();
    data_[back_] = value;
    back_ = (back_ + 1) % capacity_;
    ++size_;
}

// Function that removes and returns the front element
template <typename T>
T CircularDeque<T>::dequeue_front() {
    if (empty()) throw std::underflow_error("Deque is empty");
    T value = data_[front_];
    front_ = (front_ + 1) % capacity_;
    --size_;
    if (capacity_ > MIN_CAPACITY && static_cast<double>(size_) / capacity_ <= SHRINK_THRESHOLD) shrink();
    return value;
}

// Function that removes and returns the back element
template <typename T>
T CircularDeque<T>::dequeue_back() {
    if (empty()) throw std::underflow_error("Deque is empty");
    back_ = (back_ - 1 + capacity_) % capacity_;
    T value = data_[back_];
    --size_;
    if (capacity_ > MIN_CAPACITY && static_cast<double>(size_) / capacity_ <= SHRINK_THRESHOLD) shrink();
    return value;
}

// Function that returns a reference to the front element without removing it
template <typename T>
T& CircularDeque<T>::front() const {
    if (empty()) throw std::underflow_error("Deque is empty");
    return data_[front_];
}

// Function that returns a reference to the back element without removing it
template <typename T>
T& CircularDeque<T>::back() const {
    if (empty()) throw std::underflow_error("Deque is empty");
    return data_[(back_ - 1 + capacity_) % capacity_];
}

template <typename T>
bool CircularDeque<T>::empty() const { return size_ == 0; }

template <typename T>
int CircularDeque<T>::size() const { return size_; }

template <typename T>
int CircularDeque<T>::capacity() const { return capacity_; }

// Function that clears all elements from the deque
template <typename T>
void CircularDeque<T>::clear() {
    front_ = 0;
    back_ = 0;
    size_ = 0;
}

// Function that doubles the capacity when the deque gets too full
template <typename T>
void CircularDeque<T>::grow() {
    resize(capacity_ * 2);
}

// Function that halves the capacity when the deque is mostly empty
template <typename T>
void CircularDeque<T>::shrink() {
    resize(capacity_ / 2);
}

// Function that reallocates the internal array to a new capacity and reorders elements
template <typename T>
void CircularDeque<T>::resize(int new_capacity) {
    T* new_data = new T[new_capacity];
    for (int i = 0; i < size_; ++i) {
        new_data[i] = data_[(front_ + i) % capacity_];
    }
    delete[] data_;
    data_ = new_data;
    front_ = 0;
    back_ = size_;
    capacity_ = new_capacity;
}
