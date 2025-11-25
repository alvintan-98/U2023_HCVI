////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (jpanopul)
// Module:      aio_breakpoint.cxx
// Created:     Tuesday June 30, 2009
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/30/09       Initial implementation, jpanopul_UTL_125949
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// #include <sstream>
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "aio_breakpoint.hxx"
// #include "CodedString.hxx"
#include <UTL_Breakpoint.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Breakpoint.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetBreakpoint function (which takes a Breakpoint BaseSymbol object as input and
// outputs a ProgramData::Breakpoint object) with the central dispatcher.
std::shared_ptr<ProgramData::Breakpoint> GetBreakpoint(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerBreakpoint(EV_BREAKPOINT, GetBreakpoint);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Breakpoint& programDataObject)
{
    if (object->GetType() != EV_BREAKPOINT)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UTL_Breakpoint* breakpoint = static_cast<UTL_Breakpoint*>(object);

    if (breakpoint == nullptr)
        return;

    breakpoint->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, object);

    for (const ProgramData::Field<std::string>& breakpointField : programDataObject.breakpoints)
    {
        if (breakpoint)
            breakpoint->AddBreakpoint(breakpointField->c_str());
    }
}

std::shared_ptr<ProgramData::Breakpoint> GetBreakpoint(const BaseSymbol* object)
{
    tr_check_shm_sem_c                       CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Breakpoint> rval = std::shared_ptr<ProgramData::Breakpoint>(new ProgramData::Breakpoint());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_BREAKPOINT)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object
    const UTL_Breakpoint* breakpoint = static_cast<const UTL_Breakpoint*>(object);

    int numBreakpoints = breakpoint->NumBPNames();
    for (int ii = 0; ii < numBreakpoints; ii++)
        rval->breakpoints.push_back(breakpoint->GetBPName(ii));

    return rval;
}
#ifdef LEGACY_ASCII

//------------------------------------------------------------------------------
boolean UNA_Breakpoint::Load(void)
{

    if (GetShmAddr())
        return TRUE; // Already loaded

   UTL_Breakpoint* breakpoint_ptr = NULL;
    if (GetName())
   {
        UTL_Breakpoint* an_obj = (UTL_Breakpoint*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

      boolean request = FALSE;
      boolean overlay = FALSE;
      InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
      {
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) UTL_Breakpoint(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
      } // if request overlay and do overlay

        if (iov)
            delete iov;
      an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
      an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
      breakpoint_ptr = an_obj;
   } // if the object has name
   else
        breakpoint_ptr = new (BASE_SHMINFO) UTL_Breakpoint();

    EV_ASSERT2(breakpoint_ptr, "Unable to create %s, %s",
               EV_NS(ev_GetAsciiTypeStr(GetObjType())),
               EV_NS(GetName()));
    SetShmAddr(breakpoint_ptr);

   // Implement on the loading of the rest of member data.
   // Please revise the above on the creation
    breakpoint_ptr->SetUserPrivacy(GetPrivacy());

    for (int ii = 0; ii < NumNames(); ii++)
   {
      // expected syntax:
      //  breakpoint
      //  testgrp.breakpoint or ctestgrp.breakpoint
      //  testgrp.block.breakpoint

      // split the string into dotted parts
      char name[strlen(bpNames[ii]) + 1];
      strcpy(name, bpNames[ii]);
        std::vector<const char*> tokens;
      char* l;
        char*                    pos = strtok_r(name, ".", &l);
        while (pos)
        {
          tokens.push_back(pos);
          pos = strtok_r(0, ".", &l);
      }

      // if testgrp not found, try for the old syntax
      // which has a flow node name instead of the testgrp
        const char* first = tokens[0];
      int         size  = tokens.size();
        if ((size == 2 || size == 3) && !TR_FindTestGroupUTest(first) && !TR_FindTestGroupCTest(first) && ObjectProcess::hasNewFlowNodeNames())
        {
            const std::string& newName = ObjectProcess::getNewFlowNodeName(first);
         first = newName.c_str();
            if (!newName.empty() && (TR_FindTestGroupUTest(first) || size == 2 && TR_FindTestGroupCTest(first)))
            {
            std::ostringstream strm;
            strm << first << "." << tokens[1];
                if (size == 3)
                    strm << "." << tokens[2];
            breakpoint_ptr->AddBreakpoint(strm.str().c_str());
            continue;
         }
      }

      breakpoint_ptr->AddBreakpoint(bpNames[ii]);
   }	


   return TRUE;
} // UNA_Breakpoint::Load */


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTL_Breakpoint::Save__vtl(FILE* the_file, int the_indent)
{

    if ((the_file == NULL) && (Status_NeedSave() == FALSE))
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(the_file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS(GetName()));

   const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
   {
      CodedString buf;
        fprintf(the_file, "%s%s = \"%s\";\n",
                EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
   } // if

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (the_file, "%s%s = %s;\n", EV_NS(Indent (the_indent + 1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

   // Implement what to be saved with this object
    for (int ii = 0; ii < NumBPNames(); ii++)
   {
        fprintf(the_file, "%s%s = \"%s\";\n",
                EV_NS(Indent(the_indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_NAME)),
                EV_NS(GetBPName(ii)));
    }

    fprintf(the_file, "}\n");
} // UTL_Breakpoint::Save__vtl */
#endif