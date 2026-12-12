#pragma once

#include <cstddef>
#include <vector>

struct RBNode {
  int key;
  bool red;
  RBNode* left;
  RBNode* right;
  RBNode* parent;
};

class RBTree {
  RBNode* root_ = nullptr;
  std::size_t size_ = 0;

  void replaceInParent(RBNode* x, RBNode* y) {
    y->parent = x->parent;
    if (!x->parent) root_ = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
  }

  void rotateLeft(RBNode* x) {
    RBNode* y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    replaceInParent(x, y);
    y->left = x;
    x->parent = y;
  }

  void rotateRight(RBNode* x) {
    RBNode* y = x->left;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    replaceInParent(x, y);
    y->right = x;
    x->parent = y;
  }

  void fixup(RBNode* z) {
    while (z->parent && z->parent->red) {
      RBNode* p = z->parent;
      RBNode* g = p->parent;
      if (p == g->left) {
        RBNode* u = g->right;
        if (u && u->red) {            // red uncle: recolour and move up
          p->red = false;
          u->red = false;
          g->red = true;
          z = g;
        } else {
          if (z == p->right) {        // triangle -> line
            rotateLeft(p);
            z = p;
            p = z->parent;
          }
          p->red = false;             // line
          g->red = true;
          rotateRight(g);
        }
      } else {
        RBNode* u = g->left;
        if (u && u->red) {
          p->red = false;
          u->red = false;
          g->red = true;
          z = g;
        } else {
          if (z == p->left) {
            rotateRight(p);
            z = p;
            p = z->parent;
          }
          p->red = false;
          g->red = true;
          rotateLeft(g);
        }
      }
    }
    root_->red = false;
  }

  static void destroy(RBNode* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
  }

  static void inorderHelper(const RBNode* n, std::vector<int>& out) {
    if (!n) return;
    inorderHelper(n->left, out);
    out.push_back(n->key);
    inorderHelper(n->right, out);
  }

 public:
  RBTree() = default;
  ~RBTree() { destroy(root_); }
  RBTree(const RBTree&) = delete;
  RBTree& operator=(const RBTree&) = delete;

  bool insert(int key) {
    RBNode* parent = nullptr;
    RBNode* curr = root_;
    while (curr) {
      parent = curr;
      if (key < curr->key) curr = curr->left;
      else if (key > curr->key) curr = curr->right;
      else return false;
    }
    RBNode* z = new RBNode{key, true, nullptr, nullptr, parent};
    if (!parent) root_ = z;
    else if (key < parent->key) parent->left = z;
    else parent->right = z;
    ++size_;
    fixup(z);
    return true;
  }

  bool contains(int key) const {
    const RBNode* n = root_;
    while (n) {
      if (key < n->key) n = n->left;
      else if (key > n->key) n = n->right;
      else return true;
    }
    return false;
  }

  std::size_t size() const { return size_; }

  std::vector<int> inorder() const {
    std::vector<int> res;
    res.reserve(size_);
    inorderHelper(root_, res);
    return res;
  }

  const RBNode* root() const { return root_; }
};
