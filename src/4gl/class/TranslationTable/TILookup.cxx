#include <WFDescription.hxx>

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	Module: TILookup.cxx - Implementation of tester-independent lookup.
	
	Description:
		
		The EVT_TILookup class provides a mechanism for looking up majors
		given a waveform transition list as a character string.  Once the
		major is found, it can be used to index into the TI_entries array.
		Lookups are performed using a binary search.  Because of this,
		the lookup array must always be sorted.
		
		NOTE: This lookup facility is intended to be constructed as a
		build-time activity and only searched at run-time.

	Created: Gerald Fordyce, January 10, 1998

 ***************************************************************************/

// --------------------------------------------------------------------------
// Implementation of the EVT_TILookupItem class
// --------------------------------------------------------------------------
	
EVT_TILookupItem::EVT_TILookupItem() : BaseSharedObject()
{
	ti_major = 0;
	Transitions.SetNull();
}

EVT_TILookupItem::EVT_TILookupItem(const char *trans, TransMajorId major)
{
	ti_major = major;
	Transitions.strcpy(trans, BASE_SHMINFO );
}

EVT_TILookupItem::~EVT_TILookupItem()
{
	Transitions.free();
}

int EVT_TILookupItem::operator==(EVT_TILookupItem& other)
{
	return (strcmp(GetTransitions(), other.GetTransitions()) == 0);
}

int EVT_TILookupItem::operator<(EVT_TILookupItem& other)
{
	return (strcmp(GetTransitions(), other.GetTransitions()) < 0);
}

int EVT_TILookupItem::operator>(EVT_TILookupItem& other)
{
	return (strcmp(GetTransitions(), other.GetTransitions()) > 0);
}

void EVT_TILookupItem::DebugDump(FILE *fout, int indent)const
{
    fprintf (fout, "%s%6d = ", EV_NS(BaseSharedObject::Indent(indent)), ti_major);
	char *trans = GetTransitions();
	for (int ii = 0; ii < strlen(trans); ii++)
		fprintf (fout, "%18s %3d, ", EV_NS(UTL_StateName(UTL_StateType(trans[ii]))), trans[ii]);
    fprintf (fout, "\n");
}


// --------------------------------------------------------------------------
// Implementation of the EVT_TILookup class
// --------------------------------------------------------------------------

EVT_TILookup::EVT_TILookup() : 
    BaseSharedObject(), 
    TILookup(BASE_SHARED_SHMINFO, 8192, 8192), 
    Buffer(BASE_SHARED_SHMINFO, 256, 256),
    ti_lookup_size(0),
    buffer_size(0),
    IsSorted(FALSE) {
}

EVT_TILookup::~EVT_TILookup()
{
}

void EVT_TILookup::TransferBufferToTILookup () {

    TILookup.PreSize (ti_lookup_size+buffer_size);
    for (int ii = 0; ii<buffer_size; ii++) {
	TILookup[ti_lookup_size++] = Buffer[ii];
    }
    buffer_size = 0;
    IsSorted = FALSE;
}


TransMajorId EVT_TILookup::Insert(const char *trans)
{
	EVT_TILookupItem *item = NULL;
	TransMajorId id = (TransMajorId)(ti_lookup_size+buffer_size);
	
	item = new(BASE_SHARED_SHMINFO) EVT_TILookupItem(trans, id);
	Buffer[buffer_size++] = *item;
	if (buffer_size >= 256) {
	    TransferBufferToTILookup ();
	    Sort();
	}
	return id;
}

boolean EVT_TILookup::Find (const char *trans, TransMajorId& major) 
{
    int l = 0;
    int r = ti_lookup_size - 1;
    int x = 0;
    int test = 0;

    if (IsSorted) {
	/* Search the "TILookup" array using a binary search.  */
	while (r >= l) {
	    x = (l + r) / 2;
	    char *ltrans = (/*(EVT_TILookupItem *)*/TILookup[x].dref())->GetTransitions();
	    //test = strncmp(trans, ltrans, EVT_MaxTransitions);  // intermittent crashes in strncmp on sunpro
	    test = strcmp(trans, ltrans );
	    if (test < 0)
		r = x - 1;
	    else
		l = x + 1;
	    if (test == 0) {
		major = (/*(EVT_TILookupItem *)*/TILookup[x].dref())->GetMajor();
		return TRUE;
	    }
	}
    }
    else {
	/* Search the "TILookup" array using a linear search.  */
	for (int ii=0; ii<ti_lookup_size; ii++) {
	    EVT_TILookupItem *item = /*(EVT_TILookupItem *)*/ TILookup[ii].dref();
	    char *ltrans = item->GetTransitions();
	    if (strcmp(trans, ltrans) == 0)  {
		major = item->GetMajor();
		return TRUE;
	    }
	}
    }

    /* Search the "Buffer" array in a linear fashion. The "Buffer" array is never
     * sorted, hence, the need for a linear search.
     */

    for (int ii=0; ii<buffer_size; ii++) {
	EVT_TILookupItem *item = /*(EVT_TILookupItem *)*/ Buffer[ii].dref();
	char *ltrans = item->GetTransitions();
	if (strcmp(trans, ltrans) == 0)  {
	    major = item->GetMajor();
	    return TRUE;
	}
    }
    return FALSE;	// search failed
}

//
// Compare two lookup items.  Return 0 if equal, 1 if item1 > item2, -1 if item1 < item2
//

#ifdef NEED_C_LINKAGE
extern "C" {
#endif
static int Compare(const void *item1, const void *item2) 
{
    EVT_TILookupItem *i1 =  ((EVT_TILookupItemPtr * ) item1)->dref();
    EVT_TILookupItem *i2 =  ((EVT_TILookupItemPtr * ) item2)->dref();
    return strcmp(i1 -> GetTransitions(), i2 -> GetTransitions());
}
#ifdef NEED_C_LINKAGE
}
#endif

void EVT_TILookup::Sort()
{
    if (buffer_size != 0) {
	TransferBufferToTILookup();
    }
    if (!IsSorted) {
	qsort((void *)TILookup.GetArray(), ti_lookup_size, sizeof(EVT_TILookupItemPtr), Compare);
	IsSorted = TRUE;
	TR_DEBUG0(XLATION_TABLE, BIT_18, 0, "TILookup sorted with qsort");
    }
}

void EVT_TILookup::DebugDump(FILE *fout, int indent)const
{
    fprintf (fout, "%sTILookup has %d entries (buffer contains: %d entries)\n", EV_NS(BaseSharedObject::Indent(indent)), ti_lookup_size, buffer_size);
    fprintf (fout, "%sTILookup IsSorted: %s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(IsSorted==TRUE ? "TRUE" : "FALSE"));
    int ii = 0;
    for (ii = 0; ii < ti_lookup_size; ii++)	{
	EVT_TILookupItem *item = /*(EVT_TILookupItem *)*/ TILookup[ii].dref();
	item->DebugDump(fout, indent + 1);
    }
    for (ii = 0; ii < buffer_size; ii++)	{
	EVT_TILookupItem *item = /*(EVT_TILookupItem *)*/ Buffer[ii].dref();
	item->DebugDump(fout, indent + 1);
    }
}

// END of this file ---------------------------------------------------------

