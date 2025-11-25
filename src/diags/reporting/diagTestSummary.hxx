#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Diagnostic Test Summary
// rrvt 6/19/01

// This module defines a linked list of Test summary nodes, each node describes the summary
// of one test.

// The test state (represented by state) is initialized to Untested.  When the first test is
// performed it is changed to the result of that acceptance test.  After that the test state 
// can only change to fail.

// All of the pin states are set to Untested.  When the first test is performed on a pin
// the pin's state is changed to the result of the test.  After that the pin's state can 
// only change to fail.

#include "DcvTypedefs.h"            // for DiagState
#include <string>
#include "tester_config.h"
#include <stdio.h>

const int MAX_SLOT = 256;

namespace DCV {

class DiagTestSummary {

std::string        testName;                      // Test's name

DiagTestSummary* link;                            // Link list ptr (see DiagTestList)

DiagState state;                                  // Current state of test

bool      testIdOutOfRange;				          // set after printing testId out-of-range message
DiagState slotState[MAX_SLOT];

public:

  DiagTestSummary(const char* Name);
 ~DiagTestSummary() {}

  void initialize();

  // Set the test state.
  void setTestState(DiagState State) {
    state    = combineDiagState(state,    State);
  }

  void setSlotState(int slot, DiagState State);
  
  DiagState getSlotStatus(int slot) { return slotState[slot]; }


  const char*     name()       {return testName.c_str();}
  DiagState currentState()     {return state;}                      // get state of test

  friend class dcvList;
};

// The following class implements a linked list of DiagTestSummary Nodes.

class dcvList {
  
DiagTestSummary* head;
DiagTestSummary* tail;

DiagTestSummary* next;
DiagTestSummary* prev;

public:

  dcvList();
 ~dcvList();

  DiagTestSummary* startLoop();
  DiagTestSummary* nextNode() {prev = next; next = next->link; return next;}

  DiagTestSummary* find(const char* Name);

  DiagTestSummary* append(const char* Name);
};
      
}; // end namespace DCV
