#pragma once

template <typename T> struct Node {
  T val;
  Node *pNext;
};

template <typename T> class LStack {
  Node<T> *pFirst;

public:
  LStack() { pFirst = nullptr; }
  LStack(const LStack<T> &st) {
    if (st.pFirst == nullptr) {
      pFirst = nullptr;
    } else {
      pFirst = new Node<T>;
      pFirst->val = st.pFirst->val;
      pFirst->pNext = nullptr;
      Node<T> *Prev = pFirst;
      Node<T> *cur = st.pFirst->pNext;
      while (cur != nullptr) {
        Node<T> *pNew = new Node<T>;
        pNew->val = cur->val;
        pNew->pNext = nullptr;
        Prev->pNext = pNew;
        cur = cur->pNext;
        Prev = Prev->pNext;
      }
    }
  }

  ~LStack() { clear(); }

  LStack &operator=(const LStack<T> &st) {
    if (this != &st) {
      clear();
      if (st.pFirst != nullptr) {
        pFirst = new Node<T>;
        pFirst->val = st.pFirst->val;
        pFirst->pNext = nullptr;
        Node<T> *Prev = pFirst;
        Node<T> *cur = st.pFirst->pNext;
        while (cur != nullptr) {
          Node<T> *pNew = new Node<T>;
          pNew->val = cur->val;
          pNew->pNext = nullptr;
          Prev->pNext = pNew;
          cur = cur->pNext;
          Prev = Prev->pNext;
        }
      }
    }
    return *this;
  }

  bool operator==(const LStack<T> &st) const {
    Node<T> *a = pFirst;
    Node<T> *b = st.pFirst;
    while (a != nullptr && b != nullptr) {
      if (a->val != b->val)
        return false;
      a = a->pNext;
      b = b->pNext;
    }
    return a == nullptr && b == nullptr;
  }

  bool isEmpty() const { return pFirst == nullptr; }
  void clear() {
    Node<T> *tmp = nullptr;
    while (pFirst != nullptr) {
      tmp = pFirst;
      pFirst = pFirst->pNext;
      delete tmp;
    }
  }

  T top() const {
    if (isEmpty())
      throw "Empty stack";
    return pFirst->val;
  }

  void push(T elem) {
    Node<T> *pNew = new Node<T>;
    pNew->val = elem;
    pNew->pNext = pFirst;
    pFirst = pNew;
  }

  T pop() {
    if (isEmpty())
      throw "Empty stack";
    Node<T> *tmp = pFirst;
    T res = pFirst->val;
    pFirst = pFirst->pNext;
    delete tmp;
    return res;
  }
};
