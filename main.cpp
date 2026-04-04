#include <iostream>
#include <string>
#include <vector>
#include "circular_deque.hpp"

int main() {
    std::cout << "=== Circular Deque Demo ===\n\n";

    CircularDeque<int> deque;

    // Add elements to both ends
    deque.enqueue_back(10);
    deque.enqueue_back(20);
    deque.enqueue_back(30);
    deque.enqueue_front(5);
    deque.enqueue_front(1);

    std::cout << "After enqueuing [10, 20, 30] to back and [5, 1] to front:\n";
    std::cout << "Front: " << deque.front() << "\n";
    std::cout << "Back:  " << deque.back() << "\n";
    std::cout << "Size:  " << deque.size() << "\n";
    std::cout << "Capacity: " << deque.capacity() << "\n\n";

    // Dequeue from both ends
    std::cout << "Dequeue from front: " << deque.dequeue_front() << "\n";
    std::cout << "Dequeue from back:  " << deque.dequeue_back() << "\n";
    std::cout << "Size after dequeues: " << deque.size() << "\n\n";

    // Test auto-grow
    std::cout << "Testing auto-grow (adding 20 elements):\n";
    CircularDeque<int> growing_deque(8);
    std::cout << "Starting capacity: " << growing_deque.capacity() << "\n";
    for (int i = 0; i < 20; ++i) {
        growing_deque.enqueue_back(i);
    }
    std::cout << "Capacity after adding 20 elements: " << growing_deque.capacity() << "\n\n";

    // Test auto-shrink
    std::cout << "Testing auto-shrink (removing most elements):\n";
    while (growing_deque.size() > 3) {
        growing_deque.dequeue_front();
    }
    std::cout << "Capacity after shrinking: " << growing_deque.capacity() << "\n";
    std::cout << "Remaining size: " << growing_deque.size() << "\n\n";

    // Sliding window maximum demo
    std::cout << "=== Sliding Window Maximum (window size 3) ===\n";
    std::vector<int> nums = {4, 2, 7, 1, 9, 3, 6, 5};
    int window = 3;

    std::cout << "Array: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\nMaximums: ";

    CircularDeque<int> window_deque; // stores indices
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        // remove indices out of window
        while (!window_deque.empty() && window_deque.front() < i - window + 1) {
            window_deque.dequeue_front();
        }
        // remove smaller elements from back
        while (!window_deque.empty() && nums[window_deque.back()] <= nums[i]) {
            window_deque.dequeue_back();
        }
        window_deque.enqueue_back(i);
        if (i >= window - 1) {
            std::cout << nums[window_deque.front()] << " ";
        }
    }
    std::cout << "\n";

    return 0;
}
