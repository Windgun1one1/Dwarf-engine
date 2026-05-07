#pragma once


template<typename TKey>
anonymous_map<TKey>::anonymous_map() {
    keys = null;
    data = null;
    data_size = 0;
    _size = 0;
    count = 0;
    size_declared = false;
}


template<typename TKey>
anonymous_map<TKey>::anonymous_map(size_t data_size) {
    this->data_size = data_size;
    keys = malloc(sizeof(TKey));
    data = malloc(data_size);
    _size = 1;
    count = 0;
    size_declared = true;
}

template<typename TKey>
void anonymous_map<TKey>::declare_size(size_t size) {
    if (size_declared) return;
    data_size = size;
    size_declared = true;
}



template <typename TKey>
anonymous_map<TKey>::~anonymous_map() {
    if (data) free(data);
    if (keys) free(keys);
}

template <typename TKey>
anonymous_map<TKey>::anonymous_map(const anonymous_map<TKey>& other) {
    data_size = other.data_size;
    _size = other.size;
    count = other.count;
    data = malloc(other._size * other.data_size);
    if (data) memcpy(data, other.data, count * data_size);
    keys = malloc(other._size * sizeof(TKey));
    if (data) memcpy(data, other.data, count * sizeof(TKey));
    size_declared = other.size_declared;
}


template <typename TKey>
anonymous_map<TKey>::anonymous_map(anonymous_map<TKey>&& other) {
    if (other.data) {
        data = other.data;
        other.data = null;
    }
    if (other.keys) {
        keys = other.keys;
        other.keys = null;
    }
    _size = other.size;
    count = other.size;
    data_size = other.data_size;
    size_declared = other.size_declared;
}

template <typename TKey>
anonymous_map<TKey>& anonymous_map<TKey>::operator=(const anonymous_map<TKey>& other) {
    data_size = other.data_size;
    size_declared = other.size_declared;
    _size = other.size;
    count = other.count;
    data = malloc(other._size * other.data_size);
    if (data) memcpy(data, other.data, count * data_size);
    keys = malloc(other._size * sizeof(TKey));
    if (data) memcpy(data, other.data, count * sizeof(TKey));

    return *this;
}

template <typename TKey>
anonymous_map<TKey>& anonymous_map<TKey>::operator=(anonymous_map<TKey>&& other) {
    if (other.data) {
        data = other.data;
        other.data = null;
    }
    if (other.keys) {
        keys = other.keys;
        other.keys = null;
    }
    _size = other.size;
    count = other.size;
    data_size = other.data_size;
    size_declared = other.size_declared;

    return *this;
}

template <typename TKey>
bool anonymous_map<TKey>::empty() {
    return count == 0;
}

template <typename TKey>
size_t anonymous_map<TKey>::size() {
    return count;
}

template <typename TKey>
size_t anonymous_map<TKey>::max_size() {
    return _size;
}

template <typename TKey>
size_t anonymous_map<TKey>::container_size() {
    return data_size;
}

template <typename TKey>
void anonymous_map<TKey>::clear() {
    count = 0;
}

template <typename TKey>
void anonymous_map<TKey>::insert(TKey key, void* value) {
    if (data_size == 0) return;
    // 0 edgecase
    if (_size == 0) {
        expand();
        count++;
        if (value != null) memcpy(data, value, data_size);
        else memset((uint8_t*)data, 0, data_size);
        keys[0] = key;
        return;
    }

    size_t l = 0, r = count - 1;
    size_t p = (l+r)%2 ? ((l+r)/2)+1 : (l+r)/2;
    while (true) {
        if (keys[p] == key) {
            memcpy(((char*)data) + data_size * p, value, data_size);
            return;
        }
        if (p == 0 || p == count - 1) {
            if (key < keys[p]) {
                goto insert;
            }
            else {
                p+=1;
                goto insert;
            }
        }
        if ((keys[p] > key && (keys[p-1] < key))) {
            // expand if needed
            insert:
            if (count == _size) expand();
            // move everything to the right by 1
            memmove((uint8_t*)data + data_size * (p + 1), (uint8_t*)data + data_size * p, data_size * (count - p));
            memmove(keys + (p + 1), keys + p, sizeof(TKey) * (count - p));
            // place new block, if value == null, nothing happens
            if (value != null) memcpy((uint8_t*)data + data_size * p, value, data_size);
            else memset((uint8_t*)data + data_size * p, 0, data_size);
            keys[p] = key;
            count++;
            return;
        }
        else if ( (*((TKey*)keys + p) > key && (*((TKey*)keys + p - 1) > key))) {
            r = p;
            p = (l + r)/2;
        }
        else {
            l = p;
            p = (l+r)%2 ? ((l+r)/2)+1 : (l+r)/2;
        }
    }
}

template <typename TKey>
void anonymous_map<TKey>::remove(TKey key) {
    if (data_size == 0) return;
    int i = index(key);
    if (i == -1) return;
    memmove(data + i * data_size, data + (i + 1) * data_size, data_size * (count - i - 1));
    memmove(keys + i, keys + i + 1, sizeof(TKey) * (count - i - 1));
    count --;
}

template <typename TKey>
void anonymous_map<TKey>::expand() {
    if (data_size == 0) return;
    _size += std::max<float>(10.0, _size * 1.5);
    data = realloc(data, _size * data_size);
    keys = (TKey*)realloc(keys, _size * sizeof(TKey));
}

template <typename TKey>
void* anonymous_map<TKey>::find(const TKey& key) noexcept{
    if (count == 0)
        return nullptr;

    TKey* key_array = static_cast<TKey*>(keys);
    size_t l = 0;
    size_t r = count;

    while (l < r) {
        size_t mid = l + ((r - l) >> 1);

        if (key_array[mid] < key) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }

    if (l < count && !(key < key_array[l])) {
        return static_cast<uint8_t*>(data) + data_size * l;
    }

    return nullptr;
}

template <typename TKey>
int anonymous_map<TKey>::index(TKey key) {
    if (data_size == 0) return -2;
    // binary search implementation
    size_t l = 0, r = count - 1;
    size_t p = (l + r) / 2;
    while (true) {
        if (*((TKey*)keys + p) == key) {
            return p;
        }
        if (*((TKey*)keys + p) < key) l = p;
        else r = p;
        if (l == r) return -1;
        p = (l + r) / 2;
    }
}

template <typename TKey>
std::pair<TKey, void*> anonymous_map<TKey>::operator[](size_t index) {
    if (index >= count || data_size == 0) return std::pair<TKey, void*>(TKey(), NULL);
    return std::pair<TKey, void*>(keys[index], data + index * data_size);

}

template <typename TKey>
bool anonymous_map<TKey>::contains(TKey key) {
    return find(key) != null;
}

template <typename TKey>
void anonymous_map<TKey>::shrink() {
    if (data == null || _size == count || data_size == 0) return;
    data = realloc(data, count * data_size);
    keys = realloc(keys, sizeof(TKey) * count);
    _size = count;
}