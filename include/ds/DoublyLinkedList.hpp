#pragma once
// DoublyLinkedList<T>
// insert_front/back: O(1) | remove (by pointer): O(1) | search: O(n)
template<typename T>
class DoublyLinkedList {
public:
    struct Node {
        T     data;
        Node* prev = nullptr;
        Node* next = nullptr;
        explicit Node(const T& d) : data(d) {}
    };
private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int   size_ = 0;
public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList(const DoublyLinkedList& o) {
        for (Node* n = o.head_; n; n = n->next) push_back(n->data);
    }
    DoublyLinkedList& operator=(const DoublyLinkedList& o) {
        if (this == &o) return *this;
        clear();
        for (Node* n = o.head_; n; n = n->next) push_back(n->data);
        return *this;
    }

    Node* push_front(const T& v) {
        Node* n = new Node(v);
        n->next = head_;
        if (head_) head_->prev = n;
        head_ = n;
        if (!tail_) tail_ = n;
        ++size_; return n;
    }
    Node* push_back(const T& v) {
        Node* n = new Node(v);
        n->prev = tail_;
        if (tail_) tail_->next = n;
        tail_ = n;
        if (!head_) head_ = n;
        ++size_; return n;
    }
    void pop_front() { if (head_) remove(head_); }
    void pop_back()  { if (tail_) remove(tail_); }

    void remove(Node* n) {
        if (!n) return;
        if (n->prev) n->prev->next = n->next; else head_ = n->next;
        if (n->next) n->next->prev = n->prev; else tail_ = n->prev;
        delete n; --size_;
    }
    void clear() {
        Node* cur = head_;
        while (cur) { Node* nxt = cur->next; delete cur; cur = nxt; }
        head_ = tail_ = nullptr; size_ = 0;
    }
    Node* head() const { return head_; }
    Node* tail() const { return tail_; }
    int   size() const { return size_; }
    bool  empty() const { return size_ == 0; }
};
