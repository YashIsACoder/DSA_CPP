#pragma once

#include <string>
#include <vector>
#include <utility>

class Trie {
  struct Node {
    Node* child[26] = {};
    bool isWord = false;
    int pass = 0;  // distinct words passing through this node
  };
  Node* root_ = new Node();

  bool isEmpty(Node* curr) {
    for (int i{}; i <= 25; ++i)
      if (curr->child[i] != nullptr) return false;
    return true;
  }

  void destroy(Node* curr) {
    if (!curr) return;
    for (int i{}; i <= 25; ++i) {
      destroy(curr->child[i]);
    }
    delete curr;
  }

 public:
  Trie() = default;
  Trie(const Trie&) = delete;
  Trie& operator=(const Trie&) = delete;
  ~Trie() { destroy(root_); }

  bool insert(const std::string& word) {
    if (search(word)) return false;
    Node* curr = root_; ++curr->pass;
    for (char c : word) {
      int i = c - 'a';
      if (!curr->child[i]) { 
        curr->child[i] = new Node(); 
      }
      curr = curr->child[i];
      ++curr->pass;
    }
    curr->isWord = true;
    return true;
  }
  
  bool search(const std::string& word) const {
    if (word.empty()) return root_->isWord;
    Node* curr = root_;
    for (char c : word) {
      int i = c - 'a';
      if (!curr->child[i]) return false;
      curr = curr->child[i];
    }
    return curr->isWord;
  }
  
  bool startsWith(const std::string& prefix) const {
    Node* curr = root_;
    for (char c : prefix) {
      int i = c - 'a';
      if (!curr->child[i]) return false;
      curr = curr->child[i];
    }
    return true;
  }
  
  int countPrefix(const std::string& prefix) const {
    Node* curr = root_;
    for (char c : prefix) {
      int i = c - 'a';
      if (!curr->child[i]) return 0;
      curr = curr->child[i];
    }
    return curr->pass;
  }
  
  bool erase(const std::string& word) { 
    if (word.empty()) {
      root_->isWord = false;
      root_->pass--;
      return true;
    }

    std::vector<std::pair<Node*, int>> path{};
    Node* curr = root_;

    for (char c : word) {
      int i = c - 'a';
      if (!curr->child[i]) return false;
      path.push_back({curr, i});
      curr = curr->child[i];
    }

    if (!curr->isWord) return false;
    curr->isWord = false;
    --curr->pass;

    // backtracking time!
    while (!path.empty()) {
      auto [prev, p_idx] = path.back(); path.pop_back();
      if (curr->pass == 0) {
        delete curr;
        prev->child[p_idx] = nullptr;
      }
      --prev->pass;
      curr = prev;
    }

    return true;
  }
};
