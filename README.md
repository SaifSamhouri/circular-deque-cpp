# Circular Deque (C++)

Built a circular deque from scratch using a raw array — supports adding and removing from both ends in O(1), and automatically grows and shrinks based on how full it is.

## What it does

- Enqueue and dequeue from both front and back in O(1)
- Automatically doubles capacity when load hits 75%
- Automatically halves capacity when load drops below 25%
- Includes a sliding window maximum demo using the deque as a monotonic queue

## How the main pieces work

**Circular indexing** — instead of shifting elements around when the front moves, it wraps indices using modulo:
```cpp
front_ = (front_ - 1 + capacity_) % capacity_;  // move front left
back_  = (back_  + 1) % capacity_;               // move back right
```
This keeps every operation O(1) regardless of where the front and back are.

**Auto-resize** — when the deque gets too full or too empty, it reallocates and reorders elements into a fresh array starting at index 0.

**Sliding window maximum** — uses the deque as a monotonic queue to find the max in every window of size k in O(n) instead of O(n*k).

## Sample output

```
After enqueuing [10, 20, 30] to back and [5, 1] to front:
Front: 1
Back:  30
Size:  5
Capacity: 8

Testing auto-grow (adding 20 elements):
Starting capacity: 8
Capacity after adding 20 elements: 32

=== Sliding Window Maximum (window size 3) ===
Array: 4 2 7 1 9 3 6 5
Maximums: 7 7 9 9 9 6
```

## Build & run

```bash
g++ -Wall -Wextra -std=c++17 -o circular_deque main.cpp
./circular_deque
```

## Files

- `circular_deque.hpp` — full implementation
- `main.cpp` — demo covering basic operations, auto-resize, and sliding window maximum
