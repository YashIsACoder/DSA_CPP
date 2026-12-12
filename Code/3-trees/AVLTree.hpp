#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

class AVLTree {
 public:
  struct Node {
    int key;
    int height;  // leaf = 1, null = 0
    Node* left;
    Node* right;
  };

 private:
  Node* root_ = nullptr;
  size_t size_ = 0;

  int heightOf(const Node* n) const {
    return n ? n->height : 0;
  }

  void updateHeight(Node* n) {
    if (!n) return;

    n->height =
        std::max(heightOf(n->left), heightOf(n->right)) + 1;
  }

  int balanceFactor(const Node* n) const {
    if (!n) return 0;

    return heightOf(n->left) - heightOf(n->right);
  }

  Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* xRight = x->right;

    x->right = y;
    y->left = xRight;

    updateHeight(y);
    updateHeight(x);

    return x;
  }

  Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* yLeft = y->left;

    y->left = x;
    x->right = yLeft;

    updateHeight(x);
    updateHeight(y);

    return y;
  }

  Node* rebalance(Node* n) {
    if (!n) return nullptr;

    updateHeight(n);

    int balance = balanceFactor(n);

    // Left heavy
    if (balance > 1) {
      // LR case
      if (balanceFactor(n->left) < 0) {
        n->left = rotateLeft(n->left);
      }

      // LL case
      return rotateRight(n);
    }

    // Right heavy
    if (balance < -1) {
      // RL case
      if (balanceFactor(n->right) > 0) {
        n->right = rotateRight(n->right);
      }

      // RR case
      return rotateLeft(n);
    }

    return n;
  }

  Node* insertKey(Node* n, int key, bool& added) {
    if (!n) {
      added = true;
      return new Node{key, 1, nullptr, nullptr};
    }

    if (key < n->key) {
      n->left = insertKey(n->left, key, added);
    } else if (key > n->key) {
      n->right = insertKey(n->right, key, added);
    } else {
      return n;
    }

    return rebalance(n);
  }

  Node* eraseKey(Node* n, int key, bool& erased) {
    if (!n) return nullptr;

    if (key < n->key) {
      n->left = eraseKey(n->left, key, erased);
    }

    else if (key > n->key) {
      n->right = eraseKey(n->right, key, erased);
    }

    else {
      // Found it.
      erased = true;

      // No left child
      if (!n->left) {
        Node* right = n->right;
        delete n;
        return right;
      }

      // No right child
      if (!n->right) {
        Node* left = n->left;
        delete n;
        return left;
      }

      // Two children:
      // find inorder successor = minimum of right subtree.
      Node* successor = n->right;

      while (successor->left) {
        successor = successor->left;
      }

      n->key = successor->key;

      // We already know an erase happened, so use a throwaway flag.
      bool ignored = false;
      n->right = eraseKey(n->right, successor->key, ignored);
    }

    return rebalance(n);
  }

  void destroy(Node* n) {
    if (!n) return;

    destroy(n->left);
    destroy(n->right);

    delete n;
  }

  void collectInorder(
      const Node* n,
      std::vector<int>& out) const {

    if (!n) return;

    collectInorder(n->left, out);
    out.push_back(n->key);
    collectInorder(n->right, out);
  }

 public:
  AVLTree() = default;

  AVLTree(const AVLTree&) = delete;
  AVLTree& operator=(const AVLTree&) = delete;

  ~AVLTree() {
    destroy(root_);
  }

  bool insert(int key) {
    bool added = false;

    root_ = insertKey(root_, key, added);

    if (added) {
      ++size_;
    }

    return added;
  }

  bool erase(int key) {
    bool erased = false;

    root_ = eraseKey(root_, key, erased);

    if (erased) {
      --size_;
    }

    return erased;
  }

  bool contains(int key) const {
    const Node* curr = root_;

    while (curr) {
      if (key < curr->key) {
        curr = curr->left;
      } else if (key > curr->key) {
        curr = curr->right;
      } else {
        return true;
      }
    }

    return false;
  }

  size_t size() const {
    return size_;
  }

  std::vector<int> inorder() const {
    std::vector<int> result;
    result.reserve(size_);

    collectInorder(root_, result);

    return result;
  }

  const Node* root() const {
    return root_;
  }
};
