#pragma once

struct Link {
  int value;
  Link* next;
};

void swapRef(int& a, int& b) {
  int tmp = a;
  a = b;
  b = tmp;
}

int* findFirst(int* begin, int* end, int x) {
  if (begin == end) return end;
  for (int* p = begin; p != end; ++p) if (*p == x) return p;
  return end;
}

void reverseRange(int* begin, int* end) {
  if (begin == end) return;

  int* l = begin;
  int* r = end - 1;

  while (l < r) {
    swapRef(*l, *r);
    l++;
    r--;
  }
}

int countEqual(const int* begin, const int* end, int x) {
  if (begin == end) return 0;
  int total{};

  for (auto* p = begin; p != end; ++p) {
    if (*p == x) total++;
  }
  
  return total;
}

int chainSum(const Link* head) {
  if (!head) return 0;
  int total{};
  while (head) { total += head->value; head = head->next; }
  return total;
}

const Link* chainAt(const Link* head, int index) {
  if (index < 0) return nullptr;
  while (head && index) { index--; head = head->next; }
  return head;
}

Link* chainFindPrev(Link* head, int x) {
  if (!head) return nullptr;
  
  Link* prev = nullptr;
  Link* curr = head;

  while (curr && curr->value != x) {
    prev = curr;
    curr = curr->next;
  }

  if (!curr) return nullptr;
  
  return prev;
}
