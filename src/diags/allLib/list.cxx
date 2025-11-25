// Linked List Base class
// rrvt 2/20/02

// This base class must be first base class in derived class
// Uses only one line in each node and allows appending on end of list and prefixing to
// beginning of list cheaply.

// Computes a pointer to a phantom node of class/struct "type" that contains a link at 
// linkaddress


#include "list.hxx"


List::List(const List& h) {
Node* node;

  for (node = h.head; node; node = node->link) append(node->clone());
  }



void List::removeAll() {
Node* node;

  while (head) {node = head; head = head->link; delete node;}
  }


List& List::operator=(const List& h) {
Node* node;

  if (&h != this)
             for (node = h.head; node; node = node->link) append(node->clone());
  return *this;
  }


Node* ListIterator::removeCurNode() {
Node* node = rover;

  if (prev) {
    if (node) {prev->link = node->link; node->link = 0;  if (!prev->link) list.tail = prev;}
    
    rover = prev->link;
    }

  return node;
  }
