# Max Heap Operations

## Task

Complete the 5 TODO functions:
    
    - isEmpty: return 1 if the heap is empty.
    - isFull: return 1 if the heap has MAX elements.
    - insert: add the value at the end, then swap it with its parent while it is bigger.
        If the heap is full, print Heap is full: <x> not inserted.
    - maxHeapify: swap the element with its larger child until it is bigger than both children.
    - deleteMax: move the last element to the root, shrink the heap, call maxHeapify(H, 0), then print Deleted: <value>.
        If the heap is empty, print Heap is empty.