// Context Stack -- Used to store BaseSymbol pointers during running and loading
// rrvt 10/28/03


#include "contextStack.hxx"
#include <stdlib.h>
#include <memory.h>


// Make the Context Stack -- done by the constructor of the MakeContextStack constructor.

struct MakeContextStack {MakeContextStack() {ContextStack::create();}};

static MakeContextStack     makeContextStack;


ContextStack* ContextStack::singleton    = 0;



// Expand the stack as needed.
// The algorithm doubles the size of the stack for each expansion.  This favors fewer 
// expansions at the expense of a bit more wasted space.

void ContextStack::expand() {
int          size    = last + 1;
int          newSize = size * 2;
BaseSymbol** t       = new BaseSymbol*[newSize];

  if (!t) {printf("Fatal error when allocating BaseSymbol stack.\n"); exit(1);}

  if (stk) {memcpy(t, stk, size * sizeof(BaseSymbol*)); delete [] stk;}

  stk = t; last = newSize - 1;
  }

