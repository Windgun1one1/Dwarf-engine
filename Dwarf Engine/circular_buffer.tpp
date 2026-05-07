#ifndef CIRCULAR_BUFFER_TPP
#define CIRCULAR_BUFFER_TPP

#include <stdlib.h>

#include "defs.h"


template <typename T>
circular_buffer<T>::circular_buffer() {
    ptr = null;
    begin = 0;
    end = 0;
    capacity = 0;
    _full = false;
}

template <typename T>
void circular_buffer<T>::set_capacity(unsigned N) {
    ptr = (T*)realloc(ptr, sizeof(T) * N);
    capacity = N;
    begin = 0;
    end = 0;
    _full = false;
}

template <typename T>
circular_buffer<T>::circular_buffer(unsigned N) {
    ptr = (T*)calloc(N, sizeof(T));
    begin = 0;
    end = 0;
    capacity = N;
    _full = false;
}

template <typename T>
circular_buffer<T>::~circular_buffer() {
    if (ptr) free(ptr);
}

template <typename T>
void circular_buffer<T>::push_back(T value) {
    if (ptr == null) return;
    if (capacity == 0) return;
    if (_full) {
        *(ptr + end) = value;
        end = (end + 1) % capacity;
        begin = end;
        return;
    }
    *(ptr + end) = value;
    end = (end + 1) % capacity;
    if (end == begin) _full = 1;
}

template <typename T>
T circular_buffer<T>::pop_front() {
    if (ptr == null) return T();
    T out;
    if (empty()) {
        return *(ptr + begin);
    }
    out = *(ptr + begin);
    begin = (begin + 1) % capacity;
    _full = 0;
    return out;
}

template <typename T>
T circular_buffer<T>::pop_back() {
    if (ptr == null) return T();
    T out;
    if (empty()) {
        return *(ptr + begin);
    }
    int index = end - 1 >= 0 ? end - 1 : capacity - 1;
    out = *(ptr + index);
    end = end - 1;
    if (end == -1) end = capacity - 1;
    _full = 0;
    return out;
}

template <typename T>
bool circular_buffer<T>::empty() {
    if (ptr == null) return false;
    return end == begin && !_full;
}

template <typename T>
bool circular_buffer<T>::full() {
    if (ptr == null) return false;
    return end == begin && _full;
}

template <typename T>
T circular_buffer<T>::sum() {
    if (capacity == 0 || empty())
        return T();
    T sum = T();
    int count = _full ? capacity : (end >= begin ? end - begin : capacity - begin + end);
    int i = begin;
    for (int n = 0; n < count; ++n) {
        sum += ptr[i];
        i = (i + 1) % capacity;
    }
    return sum;
}


#endif // CIRCULAR_BUFFER_TPP
