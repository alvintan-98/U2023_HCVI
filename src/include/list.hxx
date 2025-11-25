// Linked List
// rrvt 3/14/02

/*

The iterator may be customized for any list by making the appropriate changes to the 
following class:

  class MyListIterator : public ListIterator {
  public:
  
    MyListIterator(List& l) : ListIterator(l) {}
  
    MyNode* startLoop()     {return (MyNode*) ListIterator::startLoop();}
                            
    MyNode* nextNode()      {return (MyNode*) ListIterator::nextNode();}
  
    MyNode* removeCurNode() {return (MyNode*) ListIterator::removeCurNode();}
    };
*/


#ifndef list_hxx
#define list_hxx


#include <stddef.h>

/* NOTE:
 * Doing the GCC port uncoved a problem with this macro (or usage of this macro)
 * g++ does not like doing this.  It complains about invalid access to non-static member
 * data type::link of a NULL object.
 *
 * It seems to me that this macro is being used to get a pointer to the beginning of the class
 * independent of the virtual table size (if it is stored at the beginning of the class).  I'm not
 * sure why this is important and my tests indicate that the consumers of this class work fine without
 * doing this -so I'm commenting out the use of this macro.  
 * Brune 5/2004
 */

#define phantomNode(type, link, linkAddress) \
                  ((type*) (void*) ((char*) linkAddress - offsetof(type, link)))


// Base class for manipulating nodes as linked lists.

class Node {

Node* link;

public:
           Node() {link   = 0;}

  virtual ~Node()         = 0;
           Node(const Node&) {link = 0;}
  virtual  Node* clone()  = 0;

//private:

//           Node*& next() {return link;}

  friend class List;
  friend class ListIterator;
  };


inline       Node::~Node() {link = 0;}
inline Node* Node::clone() {return 0;}


class List {
Node* head;
Node* tail;

public:
           List() {head = NULL; tail = head; } //phantomNode(Node, link, &head);}

           List(const List& h);

  virtual ~List() {removeAll();}

  virtual void removeAll();

  virtual List& operator=(const List& p);
  
  // Append to list

  Node* append(Node* node)
  {
      if( tail == NULL ) tail = head = node;
      else
      {
          node->link = tail->link; 
          tail->link = node; 
          tail = node; 
      }
      return node;
  }

  // add at beginning of list

  Node* prefix(Node* node) 
  {  
      if (!head) 
          head = tail = node;   
      else
      {
	  node->link = head; 
	  head = node; 
      }
  return node;
  }
  friend class ListIterator;
  };


class ListIterator {
List& list;

Node* rover;
Node* prev;

public:

  ListIterator(List& l) : list(l) {}

  Node* startLoop() {
    
    prev = list.head; /*phantomNode(Node, link, &list.head);*/ rover = list.head; 
    
    return rover;
    }
  
  Node* nextNode() {prev = rover; if (rover) rover = rover->link; return rover;}
  Node* removeCurNode();
  };

#endif
