/*************************************************************************

        Copyright:      (C) Trillium, A Division of LTX 1992. All rights Reserved

        Filename:       TestIdTable.cxx
	Created:	Don Organ June 25, 1992

***************************************************************************/

#include <TestIdTable.hxx>

/*-------------------------------------------
	Indent
  -------------------------------------------*/
inline
    const char *Indent (int indent)
{
    return BaseSharedObject::Indent (indent);
};				       /* Indent */


/***************************************************************************
				class ev_TestIdData
 ***************************************************************************/


/*-------------------------------------------
	ev_TestIdData Constructor
  -------------------------------------------*/
ev_TestIdData::
ev_TestIdData ():
BaseSharedObject (),
TestIdString (),
Count (0)
{
    TR_DEBUG1 (TEST_ID, BIT_12, 0, "ev_TestIdData::ev_TestIdData(), this=%08x", this);
    before_trigger.SetType (EV_TRIG_BEFORE);
    before_trigger.reset_trigger ();
    after_trigger.SetType (EV_TRIG_AFTER);
    after_trigger.reset_trigger ();
};

/*-------------------------------------------
	ev_TestIdData Constructor
  -------------------------------------------*/
ev_TestIdData::
ev_TestIdData (const char *test_id_string):
BaseSharedObject (),
TestIdString (test_id_string, BASE_SHMINFO),
Count (0)
{
    TR_DEBUG2 (TEST_ID, BIT_12, 0, "ev_TestIdData::ev_TestIdData(%s), this=%08x", test_id_string, this);
    before_trigger.SetType (EV_TRIG_BEFORE);
    before_trigger.reset_trigger ();
    after_trigger.SetType (EV_TRIG_AFTER);
    after_trigger.reset_trigger ();
};

/*-------------------------------------------
	ev_TestIdData Destructor
  -------------------------------------------*/
ev_TestIdData::
~ev_TestIdData ()
{
    TR_DEBUG1 (TEST_ID, BIT_12, 0, "ev_TestIdData::~ev_TestIdData(), this=%08x", this);
    TestIdString.free ();
};

/*-------------------------------------------
	GetTestIdString()
  -------------------------------------------*/
const char *ev_TestIdData::
GetTestIdString ()
const
{
    const char *return_value = TestIdString.dref ();
    TR_DEBUG2 (TEST_ID, BIT_13, 0, "ev_TestIdData::GetTestIdString()=%s, this=%08x", return_value, this);
    return return_value;
};


/*-------------------------------------------
	GetTrigger()
  -------------------------------------------*/
ev_trigger & ev_TestIdData::
GetTrigger (EV_TRIG_TYPE type)
{
    if (type == EV_TRIG_BEFORE)
	return before_trigger;
    else
	return after_trigger;
};


/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void ev_TestIdData::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sStart of ev_TestIdData::DebugDump(): this=%p\n", EV_NS(Indent (indent)), this);
	fprintf (fout, "%sTestIdString=%s (%s)\n", EV_NS(Indent (indent + 1)), EV_NS(TestIdString.dref ()), EV_NS(TestIdString.to_cmd_line ()));
	fprintf (fout, "%sCount=%d\n", EV_NS(Indent (indent + 1)), Count);
    fprintf (fout, "%sEnd of ev_TestIdData::DebugDump()\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */


/***************************************************************************
				class ev_TestIdTable
 ***************************************************************************/



/*-------------------------------------------
	ev_TestIdTable Constructor
  -------------------------------------------*/
ev_TestIdTable::
ev_TestIdTable ():
BaseSharedObject (),
TestIdTable (BASE_SHARED_SHMINFO),
StateTable (7 /* HELP - needs tuning (DVO 7/7/92) */ , 500						/* HELP - also needs
	        tuning */ ),
NumTestIds (0)
{
    TR_DEBUG1 (TEST_ID, BIT_20, 0, "ev_TestIdTable::ev_TestIdTable(), this=%08x", this);
};

/*-------------------------------------------
	ev_TestIdTable Destructor
  -------------------------------------------*/
ev_TestIdTable::
~ev_TestIdTable ()
{
    TR_DEBUG1 (TEST_ID, BIT_20, 0, "ev_TestIdTable::~ev_TestIdTable(), this=%08x", this);
};				       /* ~ev_TestIdTable() */


/*-------------------------------------------
	FindTestId()
  -------------------------------------------*/
ev_TestIdData *ev_TestIdTable::
FindTestId (const char *test_id_string)
const
{
    int data_id = FindDataId (test_id_string);
    ev_TestIdData *ptr = FindData (test_id_string, data_id);
    TR_DEBUG3 (TEST_ID, BIT_21, 0, "ev_TestIdTable::FindTestId(%s)=%08x, this=%08x", test_id_string, ptr, this);
    return ptr;
};				       /* FindTestId() */

/*-------------------------------------------
	ObtainTestId()
  -------------------------------------------*/
ev_TestIdData *ev_TestIdTable::
ObtainTestId (const char *test_id_string)
{
    int data_id = ObtainDataId (test_id_string);
    ev_TestIdData *ptr = FindData (test_id_string, data_id);
    if (ptr) {
	TR_DEBUG4 (TEST_ID, BIT_22, 0, "ev_TestIdTable::ObtainTestId(%s)=%08x, data_id=%d, this=%08x", test_id_string, ptr, data_id, this);
	return ptr;
    }
    EV_ASSERT2 (data_id >= 0, "ev_TestIdData::ObtainTestId(%s): Illegal data_id (%d)", test_id_string, data_id);
    int index = TestIdTable[data_id].FindEmpty ();
    ptr = new(BASE_SHARED_SHMINFO) ev_TestIdData (test_id_string);
    NumTestIds++;
    TestIdTable[data_id][index] = *ptr;
    TR_DEBUG5 (TEST_ID, BIT_22, 0, "ev_TestIdTable::ObtainTestId(%s)=%08x, data_id=%d, index=%d, this=%08x", test_id_string, ptr, data_id, index, this);
    return ptr;
};				       /* ObtainTestId() */

/*-------------------------------------------
	FindDataId()
  -------------------------------------------*/
int ev_TestIdTable::
FindDataId (const char *test_id_string)
const
{
    ev_TestIdTable *nc = (ev_TestIdTable *)this;   //Added to get by in C++3.0 Neela 8/12/93
    int return_value = int (nc->StateTable.Find (test_id_string));
    TR_DEBUG3 (TEST_ID, BIT_25, 0, "ev_TestIdTable::FindDataId(%s)=%d, this=%08x", test_id_string, return_value, this);
    return return_value;
};				       /* FindDataId() */

/*-------------------------------------------
	ObtainDataId()
  -------------------------------------------*/
int ev_TestIdTable::
ObtainDataId (const char *test_id_string)
const
{
    ev_TestIdTable *nc = (ev_TestIdTable *)this;    //Added to get by in C++3.0 Neela 8/12/93
    EVD_StateDataId data_id = nc->StateTable.Find (test_id_string);
    if (!data_id.Valid ())
	data_id = nc->StateTable.Insert (test_id_string);
    int return_value = int (data_id);
    EV_ASSERT2 (return_value >= 0, "ev_TestIdTable::ObtainDataId(%s) Illegal data_id returned from Insert (%d)", test_id_string, return_value);
    TR_DEBUG4 (TEST_ID, BIT_26, 0, "ev_TestIdTable::ObtainDataId(%s)=%d, data_id=%d, this=%08x", test_id_string, return_value, int(data_id), this);
    return return_value;
};				       /* ObtainDataId() */

/*-------------------------------------------
	FindData()
  -------------------------------------------*/
ev_TestIdData *ev_TestIdTable::
FindData (const char *test_id_string, int data_id)
const
{
    if (data_id >= 0) {
	int max_index = TestIdTable[data_id].LargestDefined ();
	for (int index = 0; index <= max_index; index++) {
	    ev_TestIdData *ptr = TestIdTable[data_id][index].dref ();
	    if (ptr) {
		if (strcmp (test_id_string, ptr -> GetTestIdString ()) == 0) {
		    TR_DEBUG4 (TEST_ID, BIT_27, 0, "ev_TestIdTable::FindData(%s,%d)=%08x, this=%08x", test_id_string, data_id, ptr, this);
		    return ptr;
		}
	    }			       /* if ptr */
	}			       /* for */
    }
    TR_DEBUG3 (TEST_ID, BIT_27, 0, "ev_TestIdTable::FindData(%s,%d)=NULL, this=%08x", test_id_string, data_id, this);
    return NULL;
};				       /* FindData() */

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void ev_TestIdTable::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sStart of ev_TestIdTable::DebugDump(): this=%p\n", EV_NS(Indent (indent)), this);

	int max_data_id = TestIdTable.LargestDefined ();
	fprintf (fout, "%sTable contains %d TestId%s: Dump of DataIdTable: Max DataId=%d\n",  EV_NS(Indent (indent + 1)), NumTestIds, EV_NS(NumTestIds == 1 ? "" : "s"), max_data_id);
	for (int data_id = 0; data_id <= max_data_id; data_id++) {
	    int max_index = TestIdTable[data_id].LargestDefined ();
	    fprintf (fout, "%sDataId %3d has %d %s:\n",  EV_NS(Indent (indent + 2)), data_id, max_index + 1, EV_NS((max_index + 1) == 1 ? "entry" : "entries"));
	    for (int index = 0; index <= max_index; index++) {
		fprintf (fout, "%sIndex %3d: %s (%p)\n", EV_NS(Indent (indent + 3)), index, EV_NS(TestIdTable[data_id][index].to_cmd_line ()), TestIdTable[data_id][index].dref ());
		ev_TestIdData *ptr = TestIdTable[data_id][index].dref ();
		if (ptr)
		    ptr -> DebugDump (fout, indent + 4);
	    }			       /* for index */
	}			       /* for data_id */

    fprintf (fout, "%sDump of the State Table\n", EV_NS(Indent (indent + 1)));
    StateTable.DebugDump (fout, indent + 2);
    fprintf (fout, "%sEnd of ev_TestIdTable::DebugDump()\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */
