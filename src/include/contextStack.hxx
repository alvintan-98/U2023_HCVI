// Context Stack -- Used to store BaseSymbol pointers during running and loading
// rrvt 10/28/03

// During loading and running, a BaseSymbol and all significant nodes are placed on a 
// Context Stack.  Should an error occur, the stack elements are used to put the context of 
// the error in the error tool (or other display location).  It does this by iterating over
// the stack calling the BaseSymbol for type, name and other relevant information for each
// element in the stack.
//
// The rational for this approach is that the stack operations on the pointer are very cheap
// in real time (under a 100 nanoseconds).  Any significant expense due to an error occurs 
// only when an error occurs.


#ifndef contextStack_hxx
#define contextStack_hxx


#include "symtab.hxx"


// This implements a stack of indefinite size (grows as required).  The elements in the 
// stack are BaseSymbol pointers.  Only one of these is ever created (see MakeContextStack 
// in module body file).  The lifetime of the stack is the lifetime of the program.

class ContextStack {

static ContextStack* singleton;

int                  top;                                 // index of top element on stack
int                  last;                                // index of last element in array
BaseSymbol**         stk;                                 // a dynamic array of pointers

  ContextStack() {top = -1; stk = 0; last = 0; expand();} // private to control use

  static ContextStack* create() 
                           {if (!singleton) singleton = new ContextStack; return singleton;}
public:
 
 ~ContextStack() {}

private:

  void push(BaseSymbol* This) {if (top >= last) expand(); stk[++top] = This;}

  void pop()                  {if (top >= 0) top--;}

  void expand();

  friend class ContextStackIterator;
  friend class StackContext;
  friend class MakeContextStack;
  };


// The ContextStackIterator class allows one to write a loop to look at each element of the
// stack without knowing any details.  Here is an example of the loop construction:
//
//    ContextStackIterator iter;
//    BaseSymbol*          node;
//
//    for (node = iter.startLoop(); node; node = iter.nextEntry()) {
//      <node is guaranteed to be non-zero inside the loop>
//      }

class ContextStackIterator {
int i;

public:

  ContextStackIterator() {i = -1;}
 ~ContextStackIterator() {}


  BaseSymbol* startLoop() {i = -1; if(NULL==ContextStack::singleton) return NULL; return nextEntry();}

  BaseSymbol* nextEntry() {
  BaseSymbol* sym = 0;

    while (i < ContextStack::singleton->top) 
                                 {sym = ContextStack::singleton->stk[++i];  if (sym) break;}
    return sym;
    }
  };



// The purpose of the StackContext class is to reliably push and pop a BaseSymbol pointer 
// onto a stack during loading of a program or running of a flow.  To do this, the following
// declaration must be placed first in the Execute_vtl functions:
//
//    StackContext stkCtx(this);                          // Push BaseSymbol ptr onto Stack
//
// When the function exits, the destructor shall pop the BaseSymbol ptr off the stack.

class StackContext {

  StackContext() {}                                            // private to avoid use
  StackContext(StackContext&) {}

public:

  StackContext(BaseSymbol* This) {if (This) ContextStack::singleton->push(This);}   
                                                              // Pass this pointer to stack
 ~StackContext()                 {ContextStack::singleton->pop();}
                                                              // Destructor pops the stack
  };

                                                              
#endif

