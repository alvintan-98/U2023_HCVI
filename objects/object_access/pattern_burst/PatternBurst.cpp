////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  PatternBurst.cpp
// Created: Thursday August 02, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/02       Initial implementation, shunter_UTL_115391
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <TIPattern.hxx>
#include <UTLErrorHandler.hxx>
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <RunTimeData.hxx>
#include "UTL_PatBurst.h"

// UTL NAMESPACE
namespace UTL
{
// CONSTANT DECLARATION ********************************************************


// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

PatternBurst::PatternBurst()
   : Object( OBJ_PATTERN_BURST, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_PatBurst *ptr = new utl_PatBurst();
    HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
}

//------------------------------------------------------------------------------
PatternBurst::PatternBurst( const Object& the_ot )
   : Object( OBJ_PATTERN_BURST, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((PatternBurst &)the_ot).HD);
    utl_PatBurst *ptr = NULL;
    if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_PATTERN_BURST)) {
        const char *name = ohd.LO.Ptr -> GetVMName();
        utl_PatBurst *optr = (utl_PatBurst *)ohd.LO.Ptr;
        if ((name != NULL) && (strlen(name) > 0)) {
            ptr = optr;
            ptr -> IncRefs();
            HD = ((PatternBurst &)the_ot).HD;
        }
        else
        {
            ptr = new utl_PatBurst(*optr);
            HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
        }
    }
    else
    {
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        utl_BasicObj *ptr = NULL;
        hd = utl_StdHdr(OBJ_PATTERN_BURST, ptr);
        hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
        hd.EO.TypeUL = false;
    }
}

//------------------------------------------------------------------------------
PatternBurst::PatternBurst( const PatternBurst& the_ot )
   : Object( OBJ_PATTERN_BURST, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((PatternBurst &)the_ot).HD);
    utl_PatBurst *ptr = NULL;
    if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_PATTERN_BURST)) {
        const char *name = ohd.LO.Ptr -> GetVMName();
        utl_PatBurst *optr = (utl_PatBurst *)ohd.LO.Ptr;
        if ((name != NULL) && (strlen(name) > 0)) {
            ptr = optr;
            ptr -> IncRefs();
            HD = ((PatternBurst &)the_ot).HD;
        }
        else
        {
            ptr = new utl_PatBurst(*optr);
            HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
        }
    }
    else
    {
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        utl_BasicObj *ptr = NULL;
        hd = utl_StdHdr(OBJ_PATTERN_BURST, ptr);
        hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
        hd.EO.TypeUL = false;
    }
}

//--------------------------------------------------------------------------
PatternBurst::PatternBurst(const MagicVar & ot)
    : Object(OBJ_PATTERN_BURST,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((PatternBurst &)ot).HD);
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    utl_BasicObj *ptr = NULL;
    hd = utl_StdHdr(OBJ_PATTERN_BURST, ptr);
    hd.EO.MType  = UTL_MAGIC_VOID; // ohd.EO.MType;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
PatternBurst::PatternBurst( const StringS& the_name )
   : Object( OBJ_PATTERN_BURST, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();

    utl_PatBurst *ptr = new utl_PatBurst((const char *)the_name);
    HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
}

//------------------------------------------------------------------------------
PatternBurst::PatternBurst( const char* the_name )
   : Object( OBJ_PATTERN_BURST, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();

    utl_PatBurst *ptr = new utl_PatBurst(the_name);
    HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
}

//------------------------------------------------------------------------------
PatternBurst::~PatternBurst()
{ UTL_TRACE_OBJECTS_NONCONST();
}

//------------------------------------------------------------------------------
PatternBurst& PatternBurst::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((PatternBurst &)the_ot).HD);
    utl_PatBurst *ptr = (utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_PATTERN_BURST)) {
        utl_PatBurst *optr = (utl_PatBurst *)ohd.LO.Ptr;
        const char *name = optr -> GetVMName();
        if ((name != NULL) && (strlen(name) > 0)) {		// named objects work like object references
            if (ptr != NULL) {
                ptr -> DecRefs();
                if (ptr -> GetNumRefs() < 1)
                    delete ptr;
            }
            utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
            hd = utl_StdHdr(OBJ_PATTERN_BURST, optr);
            optr -> IncRefs();
        }
        else {
            if (ptr == NULL) {
                ptr = new utl_PatBurst();
                HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
            }
            (*ptr) = (*optr);
        }
    }

    return( *this );
}

//------------------------------------------------------------------------------
PatternBurst& PatternBurst::operator=( const PatternBurst& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((PatternBurst &)the_ot).HD);
    utl_PatBurst *ptr = (utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (ohd.LO.IsLocal && (ohd.LO.Ptr != NULL) && (ohd.LO.Ptr -> GetType() == UTL::OBJ_PATTERN_BURST)) {
        utl_PatBurst *optr = (utl_PatBurst *)ohd.LO.Ptr;
        const char *name = optr -> GetVMName();
        if ((name != NULL) && (strlen(name) > 0)) {		// smart copy named objects
            if (ptr != NULL) {
                ptr -> DecRefs();
                if (ptr -> GetNumRefs() < 1)
                    delete ptr;
            }
            utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
            hd = utl_StdHdr(OBJ_PATTERN_BURST, optr);
            optr -> IncRefs();
        }
        else {
            if (ptr == NULL) {
                ptr = new utl_PatBurst();
                HD = ptr -> GetHandle(OBJ_PATTERN_BURST);
            }
            (*ptr) = (*optr);
        }
    }
    else if (ptr != NULL) {					// make it effectively be UTL_VOID
	ptr -> DecRefs();
	if (ptr -> GetNumRefs() < 1)
	    delete ptr;
	utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
	hd.LO.Ptr = NULL;
    }

    return( *this );
}

//------------------------------------------------------------------------------
PatternBurst PatternBurst::Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();

    return( PatternBurst::Find( (const char*)the_name ));
}

//------------------------------------------------------------------------------
PatternBurst PatternBurst::Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();

    bool burstExist = utl_PatBurst::BurstNameExists(the_name);
    if (burstExist)
        return PatternBurst(the_name);

    return UTL_VOID;
}

//------------------------------------------------------------------------------
int PatternBurst::GetIdentifier () const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetIdentifier()" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return -1;
   }

   return ptr->GetIdentifier();
}

//------------------------------------------------------------------------------
int PatternBurst::GetNumberOfPatterns () const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetNumberOfPatterns()" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return 0;
   }

   return ptr->GetNumLoadedPatterns();
}

//------------------------------------------------------------------------------
Pattern PatternBurst::GetPattern ( const int PatIndex ) const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetPattern( const int )" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return UTL_VOID;
   }
  
   if ((PatIndex < 0) || (PatIndex >= ptr->GetNumLoadedPatterns())) {
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Pattern Index", NULL, __FILE__, __LINE__ ); 
      return UTL_VOID;
   }

   const EVO_TIPattern* pat = ptr->GetLoadedPattern( PatIndex );

   if(pat)
   {
       return Pattern(pat->GetName());
   }

   return UTL_VOID;
}

//------------------------------------------------------------------------------
int PatternBurst::GetStopCount () const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetStopCount()" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                       __FILE__, __LINE__ );
      return 0;
   }

   return ptr->GetStopCount();
}

//------------------------------------------------------------------------------
void PatternBurst::SetStopCount ( const int Count )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "PatternBurst::SetStopCount()" );
   utl_PatBurst *ptr = (utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return;
   }

   ptr->SetStopCount(Count);
}

//------------------------------------------------------------------------------
int PatternBurst::GetIgnoreCount () const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetIgnoreCount()" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return 0;
   }

   return ptr->GetIgnoreCount();
}

//------------------------------------------------------------------------------
void PatternBurst::SetIgnoreCount ( const int Count )
{ UTL_TRACE_OBJECTS_NONCONST();
   UTL_ErrorTrace trace( "PatternBurst::SetIgnoreCount( const int )" );
   utl_PatBurst *ptr = (utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return;
   }

   ptr->SetIgnoreCount(Count);
}

//------------------------------------------------------------------------------
int PatternBurst::GetNumberOfRows () const
{ UTL_TRACE_OBJECTS_CONST();
   UTL_ErrorTrace trace( "PatternBurst::GetNumberOfRows()" );
   const utl_PatBurst *ptr = (const utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);
   if( ptr == NULL )
   {
      UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                       __LINE__ ); 
      return 0;
   }

   return ptr->GetNumberOfRows();
}

//------------------------------------------------------------------------------
PatternBurstRowInfo PatternBurst::GetRowInfo ( const int RowIndex ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "PatternBurst::GetRowInfo( const int )" );
    utl_PatBurst *ptr = (utl_PatBurst *)(utl_ObjHdr::GetHdr(HD).LO.Ptr);

    PatternBurstRowInfo info = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};

    if( ptr == NULL )
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__,
                __LINE__ ); 
        return info;
    }

    if ((RowIndex < 0) || (RowIndex >= ptr->GetNumberOfRows())) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Row Index", NULL, __FILE__, __LINE__ ); 
        return info;
    }

    const char* pchar = 0;
    const Expr *ee;

    pchar = ptr->GetTag(RowIndex);
    if(pchar)
    {
        info.Tag = pchar;
    }

    ee = ptr->GetStartLabelExpr(RowIndex);
    if (ee != NULL)
    {
        info.StartLabel = Expression::Find(ee->GetName()); 
        if(info.StartLabel.GetInputString() == "")
        {
            info.StartLabel = UTL_VOID;
        }
    }

    ee = ptr->GetEndLabelExpr(RowIndex);
    if (ee != NULL)
    {
        info.EndLabel = Expression::Find(ee->GetName()); 
        if(info.EndLabel.GetInputString() == "")
        {
            info.EndLabel = UTL_VOID;
        }
    }

    ee = ptr->GetActionExpr(RowIndex);
    if (ee != NULL)
    {
        info.ActionExpr = Expression::Find(ee->GetName()); 
        if(info.ActionExpr.GetInputString() == "")
        {
            info.ActionExpr = UTL_VOID;
        }
    }

    info.Action = ptr->GetAction(RowIndex);

    const EVO_TIPattern* pat = ptr->GetPattern(RowIndex);
    if(pat)
    {
        info.Pat = pat->GetName();
    }

    return info;
}

//==============================================================================
}

