#pragma once
#include <stdexcept>
// CircularQueue<T> — fixed-capacity FIFO; O(1) enqueue/dequeue
// enqueue_sliding evicts the oldest element when full (used for SMA window)
template<typename T>
class CircularQueue {
    T*  buf_;
    int cap_, head_, tail_, count_;
public:
    explicit CircularQueue(int cap)
        : buf_(new T[cap]), cap_(cap), head_(0), tail_(0), count_(0) {}
    ~CircularQueue() { delete[] buf_; }
    CircularQueue(const CircularQueue& o)
        : buf_(new T[o.cap_]), cap_(o.cap_), head_(o.head_),
          tail_(o.tail_), count_(o.count_) {
        for (int i = 0; i < cap_; ++i) buf_[i] = o.buf_[i];
    }
    CircularQueue& operator=(const CircularQueue& o) {
        if (this == &o) return *this;
        delete[] buf_; cap_=o.cap_; head_=o.head_; tail_=o.tail_; count_=o.count_;
        buf_ = new T[cap_];
        for (int i = 0; i < cap_; ++i) buf_[i] = o.buf_[i];
        return *this;
    }

    bool is_full()  const { return count_ == cap_; }
    bool is_empty() const { return count_ == 0; }
    int  size()     const { return count_; }
    int  capacity() const { return cap_; }

    void enqueue(const T& v) {
        if (is_full()) throw std::runtime_error("CircularQueue overflow");
        buf_[tail_] = v; tail_ = (tail_+1)%cap_; ++count_;
    }
    // Sliding-window: evicts oldest when full
    void enqueue_sliding(const T& v) {
        if (is_full()) dequeue();
        buf_[tail_] = v; tail_ = (tail_+1)%cap_; ++count_;
    }
    T dequeue() {
        if (is_empty()) throw std::runtime_error("CircularQueue underflow");
        T v = buf_[head_]; head_ = (head_+1)%cap_; --count_; return v;
    }
    T& front() { return buf_[head_]; }
    // Index 0 = oldest element
    T& operator[](int i)             { return buf_[(head_+i)%cap_]; }
    const T& operator[](int i) const { return buf_[(head_+i)%cap_]; }
};

// Compute sliding-window mean for double queues
inline double compute_sma(CircularQueue<double>& q) {
    double s = 0.0;
    for (int i = 0; i < q.size(); ++i) s += q[i];
    return q.size() > 0 ? s / q.size() : 0.0;
}
