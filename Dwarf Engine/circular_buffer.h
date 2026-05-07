#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H



// IMPORTANT NOTE
// this shit is entirely malloc based
// trying to instantiate with T being a class can and will fuck up everything
// only structs and primitives allowed
template <typename T>
class circular_buffer {
public:

    circular_buffer();
    explicit circular_buffer(unsigned size);
    ~circular_buffer();

    // used if forced to use no argument constructor
    // I'm lazy so it invalidates all previous content
    void set_capacity(unsigned N);

    void push_back(T value);
    // popping from empty buffer is UB
    T pop_front();
    T pop_back();

    T sum();

    bool empty();
    bool full();


private:
    T *ptr;
    int begin;
    int end;
    int capacity;
    bool _full;
};

#include "circular_buffer.tpp"
#endif //CIRCULAR_BUFFER_H
