#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
    struct Node {
        T value;
        Node *left;
        Node *right;
        int dist;

        Node(const T &v) : value(v), left(nullptr), right(nullptr), dist(0) {}
    };

    Node *root;
    size_t sz;
    Compare cmp;

    /**
     * @brief merge two leftist heaps rooted at a and b.
     * The merge is exception-safe: if cmp throws, the tree structures are unchanged
     * because assignments only happen after recursive calls complete successfully.
     * @return the root of the merged heap
     */
    Node *merge(Node *a, Node *b) {
        if (!a) return b;
        if (!b) return a;
        // Ensure a is the larger element (max-heap)
        if (cmp(a->value, b->value)) {
            Node *tmp = a;
            a = b;
            b = tmp;
        }
        // Merge a's right child with b
        a->right = merge(a->right, b);
        // Maintain leftist property: left child should have larger dist
        if (!a->left || a->left->dist < a->right->dist) {
            Node *tmp = a->left;
            a->left = a->right;
            a->right = tmp;
        }
        a->dist = (a->right ? a->right->dist + 1 : 0);
        return a;
    }

    /**
     * @brief deep copy a subtree rooted at node
     */
    Node *copy(Node *node) {
        if (!node) return nullptr;
        Node *newNode = new Node(node->value);
        newNode->left = copy(node->left);
        newNode->right = copy(node->right);
        newNode->dist = node->dist;
        return newNode;
    }

    /**
     * @brief recursively delete all nodes in a subtree
     */
    void clear(Node *node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    /**
     * @brief default constructor
     */
    priority_queue() : root(nullptr), sz(0) {}

    /**
     * @brief copy constructor
     * @param other the priority_queue to be copied
     */
    priority_queue(const priority_queue &other) : root(nullptr), sz(0) {
        root = copy(other.root);
        sz = other.sz;
    }

    /**
     * @brief deconstructor
     */
    ~priority_queue() {
        clear(root);
    }

    /**
     * @brief Assignment operator
     * @param other the priority_queue to be assigned from
     * @return a reference to this priority_queue after assignment
     */
    priority_queue &operator=(const priority_queue &other) {
        if (this != &other) {
            Node *newRoot = copy(other.root);
            clear(root);
            root = newRoot;
            sz = other.sz;
        }
        return *this;
    }

    /**
     * @brief get the top element of the priority queue.
     * @return a reference of the top element.
     * @throws container_is_empty if empty() returns true
     */
    const T & top() const {
        if (empty()) throw container_is_empty();
        return root->value;
    }

    /**
     * @brief push new element to the priority queue.
     * Exception-safe: if cmp throws, the new node is deleted and the heap is unchanged.
     * @param e the element to be pushed
     */
    void push(const T &e) {
        Node *newNode = new Node(e);
        try {
            root = merge(root, newNode);
        } catch (...) {
            delete newNode;
            throw;
        }
        ++sz;
    }

    /**
     * @brief delete the top element from the priority queue.
     * Exception-safe: if cmp throws during merge of children, the heap is unchanged.
     * @throws container_is_empty if empty() returns true
     */
    void pop() {
        if (empty()) throw container_is_empty();
        Node *oldRoot = root;
        try {
            root = merge(root->left, root->right);
        } catch (...) {
            throw;
        }
        delete oldRoot;
        --sz;
    }

    /**
     * @brief return the number of elements in the priority queue.
     * @return the number of elements.
     */
    size_t size() const {
        return sz;
    }

    /**
     * @brief check if the container is empty.
     * @return true if it is empty, false otherwise.
     */
    bool empty() const {
        return sz == 0;
    }

    /**
     * @brief merge another priority_queue into this one.
     * The other priority_queue will be cleared after merging.
     * The complexity is at most O(logn).
     * Exception-safe: if cmp throws, both queues are restored to their original state.
     * @param other the priority_queue to be merged.
     */
    void merge(priority_queue &other) {
        if (this == &other) return;
        try {
            root = merge(root, other.root);
        } catch (...) {
            throw;
        }
        sz += other.sz;
        other.root = nullptr;
        other.sz = 0;
    }
};

}

#endif