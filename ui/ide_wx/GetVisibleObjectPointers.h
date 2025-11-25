#pragma once
#include <vector>
#include "mtplib/ev_type.h"
#include "symtab.hxx"

// Requires user to already have semaphore

// Wrapper for EV_GetObjectPtrList, only returns displayable pointers
std::vector<BaseSymbol*> GetVisibleObjectPointers(ev_type type);

// Wrapper for TR_FindSymbol, returns displayable pointer or NULL
BaseSymbol* FindVisibleObjectPointer(const char * objName, ev_type objType = EV_NOTHING);
