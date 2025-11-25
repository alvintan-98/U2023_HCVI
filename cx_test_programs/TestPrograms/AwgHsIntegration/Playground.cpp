// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void AddToList();
extern "C" TESTAPP_API void Trigger();

extern "C" TESTAPP_API void Playground() 
{   //Test Program Start 
    // Start writing your test program here.

	AddToList();
	Trigger();

}

