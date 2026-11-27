#pragma once
// DynamicArray<T> — resizable array with doubling strategy
// push_back: O(1) amortised | access: O(1) | resize: O(n)
template<typename T>
class DynamicArray {
    T*  data_     = nullptr;
    int size_     = 0;
    int capacity_ = 0;

    void grow() {
        int nc = (capacity_ == 0) ? 4 : capacity_ * 2;
        T* nd = new T[nc];
        for (int i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd; capacity_ = nc;
    }
public:
    DynamicArray() = default;
    explicit DynamicArray(int n, T val = T{}) : size_(n), capacity_(n > 0 ? n : 0) {
        if (n > 0) { data_ = new T[n]; for (int i = 0; i < n; ++i) data_[i] = val; }
    }
    ~DynamicArray() { delete[] data_; }

    DynamicArray(const DynamicArray& o) : size_(o.size_), capacity_(o.capacity_) {
        data_ = capacity_ > 0 ? new T[capacity_] : nullptr;
        for (int i = 0; i < size_; ++i) data_[i] = o.data_[i];
    }
    DynamicArray& operator=(const DynamicArray& o) {
        if (this == &o) return *this;
        delete[] data_;
        size_ = o.size_; capacity_ = o.capacity_;
        data_ = capacity_ > 0 ? new T[capacity_] : nullptr;
        for (int i = 0; i < size_; ++i) data_[i] = o.data_[i];
        return *this;
    }

    void push_back(const T& v) { if (size_ == capacity_) grow(); data_[size_++] = v; }
    void pop_back()            { if (size_ > 0) --size_; }
    T&       operator[](int i)       { return data_[i]; }
    const T& operator[](int i) const { return data_[i]; }
    T&       back()       { return data_[size_-1]; }
    const T& back() const { return data_[size_-1]; }
    int  size()     const { return size_; }
    int  capacity() const { return capacity_; }
    bool empty()    const { return size_ == 0; }
    void clear()          { size_ = 0; }
    T*       begin()       { return data_; }
    T*       end()         { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end()   const { return data_ + size_; }

    void resize(int n, T val = T{}) {
        if (n > capacity_) {
            T* nd = new T[n];
            for (int i = 0; i < size_; ++i) nd[i] = data_[i];
            for (int i = size_; i < n; ++i) nd[i] = val;
            delete[] data_; data_ = nd; capacity_ = n;
        } else {
            for (int i = size_; i < n; ++i) data_[i] = val;
        }
        size_ = n;
    }
};
