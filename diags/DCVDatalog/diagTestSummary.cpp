/*************************************************************************\
* (c) Copyright 2001-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Diagnostic Test Summary
// rrvt 6/19/01

// This module defines a linked list of Test summary nodes, each node describes the summary
// of one test.

#include "diagTestSummary.hxx"

#include <stddef.h>

using namespace DCV;

dcvList::dcvList()
{
   head = next = prev = tail = 0; 
}


dcvList::~dcvList()
{
   DiagTestSummary* p = head;
   DiagTestSummary* q;

   while (p) 
   {
      q = p->link;
      delete p; // Calls Destructor DiagTestSummary::~DiagTestSummary
      p = q;
   }
   head = next = prev = tail = 0; 
}

void DiagTestSummary::setSlotState(int slot, DiagState State)
{
   // Accumulate DiagState both per-slot and per-pin
   if (slot > -1 && slot < MAX_SLOT) {
		// Per-slot
      slotState[slot] = combineDiagState(slotState[slot], State); 
   }
}

DiagTestSummary* dcvList::find(const char* Name) {
   DiagTestSummary*  q = head;  //phantomNode(DiagTestSummary, link, &head);
   DiagTestSummary*  p;

   for (p = q; p != NULL; p = p->link)
      if (p->testName == Name)
	 return p;
   return 0;
}


DiagTestSummary* dcvList::append(const char* Name)
{
   DiagTestSummary*  p = new DiagTestSummary(Name);

   p->link = 0; 
   if (tail)
      tail->link = p; 
   tail = p; 

   if (head == 0)
      head = tail;
   return p;
}


DiagTestSummary* dcvList::startLoop()
{
  next = head;
  prev = head;
  return next;
}


DiagTestSummary::DiagTestSummary(const char* Name) : testName(Name) {initialize();}


void DiagTestSummary::initialize()
{
  state = DiagNotRun;
  testIdOutOfRange = false;

  for (int slot = 0; slot < MAX_SLOT; slot++) 
  {
		slotState[slot] = DiagNotRun;
  }
}
