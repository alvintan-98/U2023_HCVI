//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_TestBlock.cxx  --
//
//////////////////////////////////////////////////////////////////////

#include <dlog/EV_TestBlock.hxx>
#include <NewFlow.hxx>

static const char *DefaultTestObjectName = "Unknown Test Object";

// static member initializations...
const char* EV_TestBlock::ActiveTestObjectName = DefaultTestObjectName;
ev_type EV_TestBlock::ActiveTestObjectType = EV_NOTHING;
const char* EV_TestBlock::LastTestObjectName = DefaultTestObjectName;
ev_type EV_TestBlock::LastTestObjectType = EV_NOTHING;
const char* EV_TestBlock::ActiveCCTestObjectName = DefaultTestObjectName;
const char* EV_TestBlock::LastCCTestObjectName = DefaultTestObjectName;

EV_TestBlock::
EV_TestBlock(const EVO_FlowNode* active_node, boolean immediate)
  : EV_DlogBase(EV_DLNoType)
{
    EV_ASSERT0(active_node != NULL, "Illegal node pointer (null).");
    TestObjectName[0] = '\0';
    TestObjectType = EV_NOTHING;
    SubTest = FALSE;
    BaseSymbol *symbol = ((EVO_FlowNode*)active_node)->GetExecuteObj();
    if (symbol != NULL)
    {
        const char* objname = symbol->GetName();
        if (objname != NULL) {
	    int len = strlen(objname);
	    if (len < (MAX_OBJNAME_LEN-1))
		strcpy(TestObjectName, objname);
	    else {
                strncpy(TestObjectName, objname, MAX_OBJNAME_LEN-1);
		TestObjectName[MAX_OBJNAME_LEN-1] = '\0';
	    }
	}
        TestObjectType = symbol->GetType();
    }

    LastTestObjectType = TestObjectType;
    LastTestObjectName = TestObjectName;
    if (TestObjectType == EV_CTEST) {
	LastCCTestObjectName = TestObjectName;
    }
    else {
	LastCCTestObjectName = DefaultTestObjectName;
    }

    if(immediate)
      {
        LinkObject();
        Execute();
      }
    else
      DlogImmediateFormats();
}

EV_TestBlock::
EV_TestBlock(const EVO_Test* active_test, boolean immediate, boolean sub_test)
  : EV_DlogBase(EV_DLNoType)
{
    TestObjectName[0] = '\0';
    TestObjectType = EV_NOTHING;
    SubTest = sub_test;
    if (active_test != NULL)
    {
	const char* objname = active_test->GetName();
	if (objname != NULL) {
	    int len = strlen(objname);
	    if (len < (MAX_OBJNAME_LEN-1))
		strcpy(TestObjectName, objname);
	    else {
		strncpy(TestObjectName, objname, MAX_OBJNAME_LEN-1);
		TestObjectName[MAX_OBJNAME_LEN-1] = '\0';
	    }
	}
	TestObjectType = active_test->GetType();
    }
    
    LastTestObjectType = TestObjectType;
    LastTestObjectName = TestObjectName;

    if(immediate)
      {
	  LinkObject();
	  Execute();
      }
    else
	DlogImmediateFormats();
}

EV_TestBlock::
~EV_TestBlock()
{
    if (ActiveTestObjectName == TestObjectName)
    {
        ActiveTestObjectName = DefaultTestObjectName;
        ActiveTestObjectType = EV_NOTHING;
    }
    if (ActiveCCTestObjectName == TestObjectName)
    {
	ActiveCCTestObjectName = DefaultTestObjectName;
    }
}


boolean EV_TestBlock::
DoUserDlog(unsigned32, boolean)
{
    return TRUE;
}

void EV_TestBlock::
Execute()
{
    ActiveTestObjectName = TestObjectName;
    ActiveTestObjectType = TestObjectType;
    if (ActiveTestObjectType == EV_CTEST) {
	ActiveCCTestObjectName = TestObjectName;
    }
    else if (SubTest == FALSE) {
	ActiveCCTestObjectName = DefaultTestObjectName;
    }
    // makes sure that new titles are going out for this test block
}

// Deal with various ways to format the data
void EV_TestBlock::
Format(evm_BaseDlogMethod*, FILE*, boolean)
{
    Execute();
}

void EV_TestBlock::
DebugDump()
{
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

