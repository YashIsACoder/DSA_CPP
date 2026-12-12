#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>
#include <queue>
#include <vector>

struct TreeNode {
  int val;
  TreeNode* left;
  TreeNode* right;
};

class BST {
  TreeNode* root_ = nullptr;
  size_t size_ = 0;

  int heightHelper(TreeNode* root) const {
    if (!root) return 0;
    int left = heightHelper(root->left);
    int right = heightHelper(root->right);
    return std::max(left, right) + 1;
  }

  static void clear(TreeNode* root) {
    if (!root) return;
    clear(root->left);
    clear(root->right);
    delete root;
  }
  
  void postorderHelper(TreeNode* root, std::vector<int>& res) const {
      if (root == nullptr) return;
      postorderHelper(root->left, res);
      postorderHelper(root->right, res);
      res.push_back(root->val);
  }

  void preorderHelper(TreeNode* root, std::vector<int>& res) const {
    if (!root) return;
    res.push_back(root->val);
    preorderHelper(root->left, res);
    preorderHelper(root->right, res);
  }

  void inorderHelper(TreeNode* root, std::vector<int>& res) const {
    if (!root) return;
    inorderHelper(root->left, res);
    res.push_back(root->val);
    inorderHelper(root->right, res);
  }
  
 public:
  BST() = default;
  
  BST(const BST&) = delete;
  
  BST& operator=(const BST&) = delete;
  
  ~BST() { clear(root_); }

  bool insert(int key) {
    if (!root_) {
      root_ = new TreeNode{key, nullptr, nullptr};
      size_++;
      return true;
    }
    
    TreeNode* curr = root_;

    while (true) {
      if (key > curr->val) {
        if (curr->right) curr = curr->right;
        else {
          curr->right = new TreeNode{key, nullptr, nullptr};
          size_++;
          return true;
        }
      } else if (key < curr->val) {
        if (curr->left) curr = curr->left;
        else {
          curr->left = new TreeNode{key, nullptr, nullptr};
          size_++;
          return true;
        }
      } else {
        return false;
      }
    }

    return false;
  }

  
  bool contains(int key) const {
    if (!root_) return false;
    
    TreeNode* curr = root_;

    while (curr) {
      if (key > curr->val) {
        curr = curr->right;
      } else if (key < curr->val) {
        curr = curr->left;
      } else {
        return true;
      }
    }

    return false;
  }

  
  bool erase(int key) {
    TreeNode* curr = root_;
    TreeNode* parent = nullptr;

    while (curr && curr->val != key) {
      parent = curr;
      if (key > curr->val) {
        curr = curr->right;
      }
      else {
        curr = curr->left; 
      }
    }

    if (!curr) return false;

    if (!curr->right || !curr->left) {
      TreeNode* child = curr->left ? curr->left : curr->right;

      if (!parent) {
        root_ = child;
      } else if (parent->right == curr ) {
        parent->right = child;
      } else if (parent->left == curr) {
        parent->left = child;
      }

      delete curr;
      size_--;
      return true;
    }

    TreeNode* succParent = curr;
    TreeNode* succ = curr->right;

    while (succ->left) {
      succParent = succ;
      succ = succ->left;
    }

    curr->val = succ->val; 

    TreeNode* succChild = succ->right;

    if (succParent->right == succ) {
      succParent->right = succChild;
    } else {
      succParent->left = succChild;
    }

    delete succ;
    size_--;
    return true;
  }

  int min() const { 
    if (!root_) throw std::out_of_range("empty tree"); 
    TreeNode* curr = root_;
    while (curr->left) curr = curr->left;
    return curr->val;
  }

  int max() const { 
    if (!root_) throw std::out_of_range("empty tree"); 
    TreeNode* curr = root_;
    while (curr->right) curr = curr->right;
    return curr->val;
  }

  
  size_t size() const { return size_; }
  
  int height() const { return heightHelper(root_); }
  
  std::vector<int> preorder() const { 
    std::vector<int> res{};
    preorderHelper(root_, res);
    return res;
  }
  
  std::vector<int> inorder() const {
    std::vector<int> res{};
    inorderHelper(root_, res);
    return res;
  }
  
  std::vector<int> postorder() const {
    std::vector<int> res{};
    postorderHelper(root_, res);
    return res;
  }
  
  std::vector<std::vector<int>> levelOrder() const {
    if (!root_) return {};
    std::vector<std::vector<int>> res{};
  
    std::queue<TreeNode*> q{};
    q.push(root_);

    while (!q.empty()) {
      int k = q.size();
      std::vector<int> level{};
      for (int i{}; i < k; ++i) {
        auto node = q.front(); q.pop();
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
        level.push_back(node->val);
      }
      res.push_back(level);
    }

    return res;
  }
  
  const TreeNode* root() const { return root_; }
};
