#include "../include/list.hpp"

int count(Node<int> *pFirst) {
  int i = 0;
  Node *p = pFirst;
  while (p != nullptr) {
    i++;
    p = p->pNext;
  }
  return i;
}
