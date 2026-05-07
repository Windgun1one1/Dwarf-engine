#ifndef ANONYMOUS_MAP_H
#define ANONYMOUS_MAP_H

// anonymous map is a flat_map implementation that has no value type, but instead uses dynamically allocated continuous
// memory block to store values.
// Insertion in O(n + log n)
// Lookup in O(log n)
// Removal in O(n + log n)
// cache friendly, lookup returns void* that points to valid memory and is castable to desired type
// ** keys are unique **
template <typename TKey>
class anonymous_map{
public:
    anonymous_map();
    explicit anonymous_map(size_t data_size);

    void declare_size(size_t size);

    ~anonymous_map();

    anonymous_map(const anonymous_map& other);
    anonymous_map(anonymous_map&& other);
    anonymous_map& operator=(const anonymous_map& other);
    anonymous_map& operator=(anonymous_map&& other);

    class iterator {
        TKey * key;
        void * value;
        unsigned data_size;

    public:
        iterator(const anonymous_map& map, int index) : key(map.keys + index), value(map.data + index * map.data_size), data_size(map.data_size) {}
        iterator& operator++() {key+=1; value += data_size; return *this;}
        bool operator==(iterator other) { return key == other.key; }
        bool operator!=(iterator other) { return key != other.key; }
        std::pair<TKey, void*> operator*() {return std::pair<TKey, void*>(*key, value);}

    };

    // iterator facade for anonymous map
    class iterable {
        anonymous_map& map;
    public:
        iterable(anonymous_map& _map) : map(_map) {}
        iterator begin() {
            return iterator(map, 0);
        }
        iterator end() {
            return iterator(map, map.count);
        }

    };

public:

    //iterators
    iterable get_iterator(){
        return iterable(*this);
    }

    // standard map api
    bool empty();
    size_t size();
    size_t max_size();
    size_t container_size();
    void clear();
    // creates key if it doesn't exist or replaces existing data
    void insert(TKey key, void* value);
    void remove(TKey key);
    void* find(const TKey& key) noexcept;
    // returns index of key or -1 if it doesn't exist
    int index(TKey key);
    //returns nth element in sorted map
    std::pair<TKey, void*> operator[](size_t index);
    bool contains(TKey key);

    //allocator
    void shrink();

private:
    void expand();

    TKey* keys;
    void* data;
    size_t data_size;
    size_t _size;
    size_t count;
    bool size_declared;
};
#include "anonymous_map.tpp"

#endif //ANONYMOUS_MAP_H
