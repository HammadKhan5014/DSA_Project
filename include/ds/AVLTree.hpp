#pragma once
#include <algorithm>
#include <functional>
// AVLTree<K,V> — self-balancing BST; guaranteed O(log n) insert/search
template<typename K, typename V>
class AVLTree {
public:
    struct Node {
        K key; V val;
        Node* left  = nullptr;
        Node* right = nullptr;
        int   ht    = 1;
        Node(const K& k, const V& v) : key(k), val(v) {}
    };
private:
    Node* root_ = nullptr;
    int   size_ = 0;

    int  h(Node* n)  const { return n ? n->ht : 0; }
    int  bf(Node* n) const { return n ? h(n->left) - h(n->right) : 0; }
    void upd(Node* n) { if (n) n->ht = 1 + std::max(h(n->left), h(n->right)); }

    Node* rotL(Node* x) {
        Node* y = x->right; x->right = y->left; y->left = x;
        upd(x); upd(y); return y;
    }
    Node* rotR(Node* y) {
        Node* x = y->left; y->left = x->right; x->right = y;
        upd(y); upd(x); return x;
    }
    Node* balance(Node* n) {
        upd(n);
        int b = bf(n);
        if (b > 1)  { if (bf(n->left)  < 0) n->left  = rotL(n->left);  return rotR(n); }
        if (b < -1) { if (bf(n->right) > 0) n->right = rotR(n->right); return rotL(n); }
        return n;
    }
    Node* insert_(Node* n, const K& k, const V& v) {
        if (!n) { ++size_; return new Node(k, v); }
        if      (k < n->key) n->left  = insert_(n->left,  k, v);
        else if (k > n->key) n->right = insert_(n->right, k, v);
        else { n->val = v; return n; }
        return balance(n);
    }
    Node* min_node(Node* n) { while (n->left) n = n->left; return n; }
    Node* remove_(Node* n, const K& k) {
        if (!n) return nullptr;
        if (k < n->key) { n->left  = remove_(n->left,  k); }
        else if (k > n->key) { n->right = remove_(n->right, k); }
        else {
            --size_;
            if (!n->left)  { Node* r = n->right; delete n; return r; }
            if (!n->right) { Node* l = n->left;  delete n; return l; }
            Node* s = min_node(n->right);
            n->key = s->key; n->val = s->val;
            ++size_; n->right = remove_(n->right, s->key);
        }
        return balance(n);
    }
    Node* search_(Node* n, const K& k) const {
        if (!n || n->key == k) return n;
        return k < n->key ? search_(n->left, k) : search_(n->right, k);
    }
    void inorder_(Node* n, const std::function<void(const K&, const V&)>& cb) const {
        if (!n) return;
        inorder_(n->left, cb); cb(n->key, n->val); inorder_(n->right, cb);
    }
    void destroy_(Node* n) {
        if (!n) return; destroy_(n->left); destroy_(n->right); delete n;
    }
public:
    AVLTree() = default;
    ~AVLTree() { destroy_(root_); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void  insert(const K& k, const V& v) { root_ = insert_(root_, k, v); }
    Node* search(const K& k)   const     { return search_(root_, k); }
    bool  contains(const K& k) const     { return search_(root_, k) != nullptr; }
    void  remove(const K& k)             { root_ = remove_(root_, k); }
    int   height() const                 { return h(root_); }
    int   size()   const                 { return size_; }
    bool  empty()  const                 { return size_ == 0; }
    Node* root()   const                 { return root_; }
    void  inorder(const std::function<void(const K&, const V&)>& cb) const { inorder_(root_, cb); }
};
