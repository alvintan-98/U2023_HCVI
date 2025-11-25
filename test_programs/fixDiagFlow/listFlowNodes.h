// List of Flow Nodes



#ifndef listFlowNodes_h
#define listFlowNodes_h


#include "listStgs.h"
#include "std.h"


// Class to hold all text and a little information about one flow node

struct FlowNode {
FlowNode* link;                               // Link to next flow node object, 
                                              // MUST BE First component.
int       n;                                  // Number of the node
int       noPorts;                            // Number of entries in to array
int       to[4];                              // Connect "to" node

bool      output;                             // output already when true

ListStgs txt;                                 // All the text contained in this list
  
  FlowNode();
 ~FlowNode() {}
  };



// An object of ListFlowNodes contains a list of flow node objects.  All of the append and
// set functions act on the current last node at the time of the call.

class ListFlowNodes {
FlowNode* head;
FlowNode* tail;

FlowNode* cur;

public:

  ListFlowNodes() {head = 0; tail = (FlowNode*) &head;}
 ~ListFlowNodes();

  void      appendNode();                         // Tail will point to new node
  void      append(char* s);                      // Append text to tail node

  void      setNodeNumber(int no);                // Set Node number to tail node
  void      setToNumber(int portNo, int toNo);    // Set "to" number to tail node by port

  FlowNode* find(int no);                         // Find node with Node number "no"

  // Iterator calls, use as follows:  for (fn->startScan(); (p = fn->nextNode()) != 0; ) 

  void      startScan() {cur = head;}             // Start iterating through the list.
  FlowNode* nextNode();                           // Returns pointer to next node or zero.
  };

#endif
