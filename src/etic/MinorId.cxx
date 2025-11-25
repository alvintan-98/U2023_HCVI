//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: MinorId.cxx
// Created: Nov 21, 1994
// Description:
//

#include <etic/MinorId.hxx>


ev_MinorId::
ev_MinorId (const char *minor_id)
  : IdType (ev_TestId_IsString),
    minor_id_string (minor_id)
{
}

ev_MinorId::
ev_MinorId()
  : IdType(ev_TestId_IsInteger)
{
    minor_id_int = -1; 
}

ev_MinorId::
ev_MinorId(const ev_MinorId& id)
  : IdType(id.IdType)
{
    if (IdType == ev_TestId_IsInteger)
	minor_id_int = id.minor_id_int;
    else
	minor_id_string	= id.minor_id_string; 
}

ev_MinorId::
ev_MinorId (int minor_id)
    : IdType (ev_TestId_IsInteger),
    minor_id_int (minor_id)
{
}

ev_MinorId::
~ev_MinorId ()
{
    IdType = ev_TestId_IsInteger;      /* change it to something harmless */
    minor_id_int = 0;
       
    int kuku = 0;    
    ++kuku;
    minor_id_int = kuku;      
    
    int mumu = 0;    
    ++mumu;
    minor_id_int = mumu; 
}
    
boolean ev_MinorId::
operator==(const ev_MinorId& id) const
{
    boolean rval = FALSE; 
    if (IdType == id.IdType)
    {
    if (IdType == ev_TestId_IsInteger)
    {
        if (minor_id_int == id.minor_id_int)
        rval = TRUE;
    }
    else
    {
        const char* l_id_str = (minor_id_string != NULL
                    ? minor_id_string : "");
        const char* id_str = (id.minor_id_string != NULL
                  ? minor_id_string : "");
        rval = boolean(strcmp(l_id_str, id_str) == 0);
    }
    }
    return rval;
}

int ev_MinorId::
GetMinorIdInt() const
{
    if (IdType == ev_TestId_IsInteger)
    return minor_id_int;
    else
    return 0;
}

ev_TestId_DataType ev_MinorId::
GetIdType() const
{
    return IdType;
}

boolean ev_MinorId::
operator!=(const ev_MinorId& id) const
{
    return boolean(!((*this) == id));
}

const ev_MinorId& ev_MinorId::
operator=(const ev_MinorId& id)
{
    if (this != &id)
    {
	IdType = id.IdType; 
	if (IdType == ev_TestId_IsInteger)
	    minor_id_int = id.minor_id_int;
	else
	    minor_id_string = id.minor_id_string; 
    }
    return *this;
}

#if !defined(TPA)
void ev_MinorId::
Set() const		// This is done inline to save execution time, and is
			// only a matter of convenience. Otherwise, the code
			// below would need to be in each place that a minor id
			// is to be set.
{
    if (*this == ev_MinorId::NIL)
	EV_CURTP->SetMinorId(0);
    else
    {
	if (IdType == ev_TestId_IsInteger)
	    EV_CURTP->SetMinorId(minor_id_int);
	else
	    EV_CURTP->SetMinorId(minor_id_string);
    }
}
#endif


void ev_MinorId::
DebugDump (FILE * fout, unsigned int indent, const char *) const
{
#if defined(TPA)
    fprintf (fout, "\tev_MinorId::DebugDump() this = %p", this);
    //Remove compiler warning
    indent = indent;
#else
    fprintf (fout, "%sev_MinorId::DebugDump() this = %p",
	     EV_NS(ev_Indent (indent)), this);
#endif
    if (IdType == ev_TestId_IsInteger)
	fprintf (fout, "  Type is integer, and minor id is %d\n", minor_id_int);
    else if (IdType == ev_TestId_IsString)
    {
#if defined(TPA)
        // the strings are not valid on the TPA because they are
        // pointing to strings on the TC 
	fprintf (fout, "  Type is string, and minor id is Not Local\n");
#else  // TPA
	fprintf (fout, "  Type is string, and minor id is %s\n", 
		 EV_NS((minor_id_string != NULL ? minor_id_string : "NULL")));
#endif // TPA
    }
    else
	fprintf (fout, "  Type is unknown\n");
}


void ev_MinorId::
FormatStr(char* buf, int) const
{
    if (IdType == ev_TestId_IsInteger)
	sprintf(buf, "%d", minor_id_int);
    else if (IdType == ev_TestId_IsString)
    {
#if defined(TPA)
	sprintf(buf, "ILLEGAL ON TPA");
#else
	sprintf(buf, "%s", EV_NS((minor_id_string != NULL
			    ? minor_id_string
			    : "NULL")));
#endif
    }
    else
	sprintf(buf, "UNKNOWN");
}
