#pragma once
#include "DynamicArray.hpp"
// Stack<T> backed by DynamicArray — O(1) push/pop/peek
template<typename T>
class Stack {
    DynamicArray<T> arr_;
public:
    void     push(const T& v) { arr_.push_back(v); }
    void     pop()            { arr_.pop_back(); }
    T&       top()            { return arr_.back(); }
    const T& top() const      { return arr_.back(); }
    bool     empty() const    { return arr_.empty(); }
    int      size()  const    { return arr_.size(); }
    void     clear()          { arr_.clear(); }
};
