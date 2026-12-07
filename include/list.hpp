#pragma once

template <typename T> struct Node {
  T val;
  Node *pNext;
};

template <typename T> class List {
  Node<T> *head;
  Node<T> *tail;
  int size;

public:
};
