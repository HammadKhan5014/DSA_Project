#include "TestRunner.hpp"
#include "../include/ds/DynamicArray.hpp"
#include "../include/ds/DoublyLinkedList.hpp"
#include "../include/ds/Stack.hpp"
#include "../include/ds/CircularQueue.hpp"
#include "../include/ds/BST.hpp"
#include "../include/ds/AVLTree.hpp"
#include "../include/ds/MaxHeap.hpp"
#include "../include/ds/MinHeap.hpp"
#include "../include/ds/Graph.hpp"
#include "../include/ds/UnionFind.hpp"
#include "../include/algo/GraphAlgo.hpp"
#include "../include/algo/Sorting.hpp"
#include "../include/core/RiskEngine.hpp"

static void test_dynamic_array() {
    DynamicArray<int> a;
    ASSERT_TRUE(a.empty());
    for (int i = 0; i < 100; ++i) a.push_back(i);
    ASSERT_EQ(a.size(), 100);
    ASSERT_EQ(a[99], 99);
    a.pop_back();
    ASSERT_EQ(a.size(), 99);
    // copy
    DynamicArray<int> b = a;
    b[0] = 999;
    ASSERT_EQ(a[0], 0); // original unchanged
    // resize
    a.resize(5);
    ASSERT_EQ(a.size(), 5);
}

static void test_doubly_linked_list() {
    DoublyLinkedList<int> lst;
    ASSERT_TRUE(lst.empty());
    lst.push_back(1); lst.push_back(2); lst.push_back(3);
    ASSERT_EQ(lst.size(), 3);
    ASSERT_EQ(lst.head()->data, 1);
    ASSERT_EQ(lst.tail()->data, 3);
    lst.pop_front();
    ASSERT_EQ(lst.head()->data, 2);
    lst.pop_back();
    ASSERT_EQ(lst.tail()->data, 2);
    ASSERT_EQ(lst.size(), 1);
}

static void test_stack() {
    Stack<int> s;
    ASSERT_TRUE(s.empty());
    s.push(10); s.push(20); s.push(30);
    ASSERT_EQ(s.size(), 3);
    ASSERT_EQ(s.top(), 30);
    s.pop();
    ASSERT_EQ(s.top(), 20);
    s.clear();
    ASSERT_TRUE(s.empty());
}

static void test_circular_queue() {
    CircularQueue<double> q(5);
    ASSERT_TRUE(q.is_empty());
    q.enqueue(1.0); q.enqueue(2.0); q.enqueue(3.0);
    ASSERT_EQ(q.size(), 3);
    double v = q.dequeue();
    ASSERT_NEAR(v, 1.0, 1e-9);
    ASSERT_EQ(q.size(), 2);

    // Sliding window SMA
    CircularQueue<double> win(3);
    win.enqueue_sliding(10.0);
    win.enqueue_sliding(11.0);
    win.enqueue_sliding(12.0);
    ASSERT_NEAR(compute_sma(win), 11.0, 1e-9);
    win.enqueue_sliding(13.0); // evicts 10
    ASSERT_NEAR(compute_sma(win), 12.0, 1e-9);

    // Overflow check
    CircularQueue<int> full(2);
    full.enqueue(1); full.enqueue(2);
    ASSERT_TRUE(full.is_full());
    bool threw = false;
    try { full.enqueue(3); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
}

static void test_bst() {
    BST<int,int> t;
    ASSERT_TRUE(t.empty());
    t.insert(5,5); t.insert(3,3); t.insert(7,7); t.insert(1,1); t.insert(9,9);
    ASSERT_EQ(t.size(), 5);
    ASSERT_TRUE(t.contains(7));
    ASSERT_FALSE(t.contains(99));
    t.remove(5);
    ASSERT_FALSE(t.contains(5));
    ASSERT_EQ(t.size(), 4);

    // Sorted-input degeneration: BST becomes a linked list
    BST<int,int> deg;
    for (int i = 1; i <= 10; ++i) deg.insert(i, i);
    ASSERT_EQ(deg.height(), 10); // degenerate
}

static void test_avl() {
    AVLTree<int,int> t;
    for (int i = 1; i <= 20; ++i) t.insert(i, i);
    ASSERT_EQ(t.size(), 20);
    // Height must be ≤ log2(20)*1.5 ≈ 6.5, i.e. ≤ 7
    ASSERT_TRUE(t.height() <= 7);
    ASSERT_TRUE(t.contains(15));
    t.remove(15);
    ASSERT_FALSE(t.contains(15));
    ASSERT_EQ(t.size(), 19);
    ASSERT_TRUE(t.height() <= 7);
}

static void test_max_heap() {
    MaxHeap<int> h;
    for (int v : {3,1,4,1,5,9,2,6}) h.insert(v);
    ASSERT_EQ(h.extract_max(), 9);
    ASSERT_EQ(h.extract_max(), 6);
    ASSERT_EQ(h.extract_max(), 5);
    ASSERT_EQ(h.size(), 5);
}

static void test_min_heap() {
    MinHeap<int> h;
    for (int v : {3,1,4,1,5,9,2,6}) h.insert(v);
    ASSERT_EQ(h.extract_min(), 1);
    ASSERT_EQ(h.extract_min(), 1);
    ASSERT_EQ(h.extract_min(), 2);
    ASSERT_EQ(h.size(), 5);
}

static void test_graph_bfs_dfs() {
    Graph g;
    for (int i = 0; i < 5; ++i) g.add_node("N" + std::to_string(i));
    g.add_edge(0,1,1); g.add_edge(1,2,1); g.add_edge(2,3,1); g.add_edge(3,4,1);
    auto bfs_v = bfs(g, 0);
    ASSERT_EQ(bfs_v.size(), 5); // all reachable
    auto dfs_v = dfs(g, 0);
    ASSERT_EQ(dfs_v.size(), 5);

    // Disconnected: node 5 isolated
    Graph g2;
    for (int i = 0; i < 4; ++i) g2.add_node("");
    g2.add_edge(0,1,1); g2.add_edge(1,2,1); // node 3 isolated
    auto comps = find_components(g2);
    ASSERT_EQ(comps.size(), 2);
}

static void test_dijkstra() {
    Graph g;
    for (int i = 0; i < 4; ++i) g.add_node("");
    // 0-1:1, 1-2:2, 0-2:10, 2-3:1
    g.add_edge(0,1,1); g.add_edge(1,2,2); g.add_edge(0,2,10); g.add_edge(2,3,1);
    auto res = dijkstra(g, 0);
    ASSERT_NEAR(res.dist[1], 1.0, 1e-9);
    ASSERT_NEAR(res.dist[2], 3.0, 1e-9); // 0→1→2 = 3, not 10
    ASSERT_NEAR(res.dist[3], 4.0, 1e-9);
}

static void test_union_find() {
    UnionFind uf(5);
    ASSERT_EQ(uf.components(), 5);
    uf.unite(0,1); uf.unite(2,3);
    ASSERT_EQ(uf.components(), 3);
    ASSERT_TRUE(uf.connected(0,1));
    ASSERT_FALSE(uf.connected(0,2));
    uf.unite(1,2);
    ASSERT_TRUE(uf.connected(0,3));
}

static void test_sorting() {
    DynamicArray<double> a;
    for (double v : {5.0,3.0,8.0,1.0,9.0,2.0}) a.push_back(v);

    DynamicArray<double> b = a, c = a, d = a;
    insertion_sort(a); merge_sort(b); quick_sort(c); heap_sort(d);

    for (int i = 1; i < a.size(); ++i) ASSERT_TRUE(a[i-1] <= a[i]);
    for (int i = 1; i < b.size(); ++i) ASSERT_TRUE(b[i-1] <= b[i]);
    for (int i = 1; i < c.size(); ++i) ASSERT_TRUE(c[i-1] <= c[i]);
    for (int i = 1; i < d.size(); ++i) ASSERT_TRUE(d[i-1] <= d[i]);

    // Single element
    DynamicArray<int> single; single.push_back(42);
    insertion_sort(single);
    ASSERT_EQ(single[0], 42);
}

static void test_risk_engine() {
    // Constant-price stock → returns all zero
    DynamicArray<double> zeros(10, 0.0);
    ASSERT_NEAR(RiskEngine::mean(zeros), 0.0, 1e-9);
    ASSERT_NEAR(RiskEngine::volatility_annual(zeros), 0.0, 1e-9);

    // VaR: sorted returns [−0.05, −0.03, 0.0, 0.01, 0.02]
    DynamicArray<double> r;
    for (double v : {0.01, -0.03, 0.02, -0.05, 0.0}) r.push_back(v);
    double var95 = RiskEngine::historical_var(r, 0.95);
    ASSERT_TRUE(var95 > 0); // should be a positive loss

    // Beta: identical series → beta = 1
    DynamicArray<double> s1, s2;
    for (double v : {0.01, -0.02, 0.03, -0.01, 0.02}) { s1.push_back(v); s2.push_back(v); }
    ASSERT_NEAR(RiskEngine::beta(s1, s2), 1.0, 1e-6);
    ASSERT_NEAR(RiskEngine::correlation(s1, s2), 1.0, 1e-6);
}

int main() {
    std::cout << "=== Running Tests ===\n";
    test_dynamic_array();
    test_doubly_linked_list();
    test_stack();
    test_circular_queue();
    test_bst();
    test_avl();
    test_max_heap();
    test_min_heap();
    test_graph_bfs_dfs();
    test_dijkstra();
    test_union_find();
    test_sorting();
    test_risk_engine();
    print_test_results();
    return (_fail > 0) ? 1 : 0;
}
