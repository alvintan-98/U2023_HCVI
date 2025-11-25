//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_HeaderId.cxx
// Created: Jan 20, 2000
// Description:
//

#include <SAPatCompile/SAC_TestProg.hxx>


/* ***************************************************************************** */

SAC_HeaderId SAC_HeaderId::
Allocate (const SAC_SignalHeader &obj)
{
    VirtVPtrArray* SigHeaders = SAC_TestProg::GetHeaderIds();
    int id = SigHeaders->Find((void*)&obj);
    if (id < 0)
      {
	id = SigHeaders->FindEmpty();
	if (id >= 0)
	  (*SigHeaders)[id] = (void*)&obj;
      }
    
    return id;
}

/* ***************************************************************************** */

void SAC_HeaderId::
Deallocate (const SAC_HeaderId &id)
{
    VirtVPtrArray* SigHeaders = SAC_TestProg::GetHeaderIds();
    int idv = (int)id;
    if (idv >= 0 && idv < SigHeaders->GetSize())
      SigHeaders->Zap(idv);
}

/* ***************************************************************************** */

SAC_HeaderId::
SAC_HeaderId (const SAC_SignalHeader &obj)
{
    VirtVPtrArray* SigHeaders = SAC_TestProg::GetHeaderIds();
    header_id = SigHeaders->Find((const void*)&obj);
}

/* ***************************************************************************** */

SAC_HeaderId::
SAC_HeaderId (const SAC_HeaderId &obj)
{
    header_id = obj.header_id;		/* Only headers create themselves with static Allocate */
}

/* ***************************************************************************** */

SAC_SignalHeader *SAC_HeaderId::
GetHeader () const
{
    VirtVPtrArray* SigHeaders = SAC_TestProg::GetHeaderIds();
    return (SAC_SignalHeader*) (SAC_SignalHeader*)((*SigHeaders)[header_id].dref());
}

/* ***************************************************************************** */


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
