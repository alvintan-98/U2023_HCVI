// List of strings


#ifndef listStgs_h
#define listStgs_h


#include "stdlib.h"


// An object of StgNode contains one string

struct StgNode {
StgNode* link;                        // Link to next node in list, MUST BE First component.
char*    stg;                         // ptr to string (always allocated in heap)
  
  StgNode(char* s);
 ~StgNode() {if (stg) free(stg);}
  };


// An object of ListStgs contains a list of strings
// Append always adds its string to the end of the list.
// The iterator startScan and nextStg functions iterate through the list from first to last.

class ListStgs {
StgNode* head;
StgNode* tail;

StgNode* cur;

public:

  ListStgs() {head = 0; tail = (StgNode*) &head;}
 ~ListStgs();

  void append(char* s);

  // Iterator functions, use: for (l.startScan(); (s = l.nextStg()) != 0; ) printf("%s", s);

  void startScan() {cur = head;}
  
  char* nextStg();
  };


#endif
