////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  SyncTable.cpp
// Created: Thursday December 10, 2009
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2009/12/10       Initial implementation, shunter_UTL_127475
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTLErrorHandler.hxx>
#include <EVO_SyncReference.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    // GLOBAL VARIABLE DECLARATION *********************************************

    // CLASS IMPLEMENTATION ****************************************************

    SyncTable::SyncTable()
    : Object( OBJ_SYNCTABLE, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );
    }

    //--------------------------------------------------------------------------
    SyncTable::SyncTable( const Object& the_ot )
    : Object( OBJ_SYNCTABLE, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( SyncTable * ) &the_ot ) ).HD );

        if ( ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "SyncTable::SyncTable( const Object& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is local.",
                             NULL, __FILE__, __LINE__ );
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_SYNCTABLE
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_SYNCTABLE;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SYNCTABLE,
                                                                the_ot );
    }

    //--------------------------------------------------------------------------
    SyncTable::SyncTable( const SyncTable& the_ot )
    : Object( OBJ_SYNCTABLE, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

        if ( ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "SyncTable::SyncTable( const SyncTable& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is local.",
                             NULL, __FILE__, __LINE__ );
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_SYNCTABLE
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_SYNCTABLE;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_SYNCTABLE,
                                                                the_ot );
    }

    //--------------------------------------------------------------------------
    SyncTable::SyncTable(const MagicVar & ot)
    : Object(OBJ_SYNCTABLE,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const SyncTable *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

    //--------------------------------------------------------------------------
    SyncTable::SyncTable( const StringS& the_name )
    : Object( OBJ_SYNCTABLE, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );
        utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
    }

    //--------------------------------------------------------------------------
    SyncTable::SyncTable( const char* the_name )
    : Object( OBJ_SYNCTABLE, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_SYNCTABLE );
        utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
    }

    //--------------------------------------------------------------------------
    SyncTable::~SyncTable()
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    //--------------------------------------------------------------------------
    SyncTable& SyncTable::operator=( const Object& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( SyncTable * ) &the_ot ) ).HD );

        if ( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "SyncTable::operator=( const Object& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The object is local.",
                             NULL, __FILE__, __LINE__ );
            return *this;
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SYNCTABLE,
                                                               the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_SYNCTABLE;
        return *this;

    }

    //--------------------------------------------------------------------------
    SyncTable& SyncTable::operator=( const SyncTable& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

        if ( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "SyncTable::operator=( const SyncTable& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The object is local.",
                             NULL, __FILE__, __LINE__ );
            return *this;
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_SYNCTABLE,
                                                               the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_SYNCTABLE;
        return *this;
    }

    //--------------------------------------------------------------------------
    SyncTable SyncTable::Find( const StringS& the_name )
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( SyncTable )Object::Find(( const char* )the_name, OBJ_SYNCTABLE ));
    }

    //--------------------------------------------------------------------------
    SyncTable SyncTable::Find( const char* the_name )
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( SyncTable )Object::Find( the_name, OBJ_SYNCTABLE ));
    }

    //--------------------------------------------------------------------------
    int SyncTable::GetIdentifier() const
    { UTL_TRACE_OBJECTS_CONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

        if ( ptr )
        {
            const EVO_SyncReference* evobj = ( const EVO_SyncReference* )ptr;
            return evobj->GetSyncReferenceID();
        }

        // Needs to return exception ERR0010 Invalid object
        UTL_ErrorTrace trace( "SyncTable::GetIdentifier()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, 
                         __FILE__, __LINE__ );
        return 0;
    }

    //--------------------------------------------------------------------------
    int SyncTable::GetNumberOfRows() const
    { UTL_TRACE_OBJECTS_CONST();
        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

        if ( ptr )
        {
            const EVO_SyncReference* evobj = ( const EVO_SyncReference* )ptr;
            return evobj->NumSyncRefRows();
        }

        // Needs to return exception ERR0010 Invalid object
        UTL_ErrorTrace trace( "SyncTable::GetNumberOfRows()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, 
                         __FILE__, __LINE__ );
        return 0;
    }

    //--------------------------------------------------------------------------
    SyncTableRowInfo SyncTable::GetRowInfo(int rowIndex) const
    { UTL_TRACE_OBJECTS_CONST();
        SyncTableRowInfo rowInfo = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,false,0};

        const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        BaseSymbol*       ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

        if ( ptr )
        {
            const EVO_SyncReference* evobj = ( const EVO_SyncReference* )ptr;
            if (rowIndex < 0 || rowIndex >= evobj->NumSyncRefRows())
            {
                UTL_ErrorTrace trace( "SyncTable::GetRowInfo()" );
                UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "RowIndex out of range.",
                        NULL, __FILE__, __LINE__ );
                return rowInfo;
            }
            const EV_SyncRefRow * row = evobj->GetSyncRefRow(rowIndex);
            if (row)
            {
                rowInfo.SyncRefName = row->GetName();
                switch(row->GetType())
                {
                case EVSR_NoConnect: // No connection
                    rowInfo.Type = SYNC_REF_NO_CONNECT;
                    break;
                case EVSR_Pin:       // Pin controlled connection
                    rowInfo.Type = SYNC_REF_PIN;
                    break;
                case EVSR_Pattern:   // Pattern controlled connection
                    rowInfo.Type = SYNC_REF_PATTERN;
                    break;
                default:
                    rowInfo.Type = UTL_VOID;
                }
                rowInfo.SourcePin = UTL_GetPinMLFromPgid(row->GetSourcePgid());
                rowInfo.DestinationPins = UTL_GetPinMLFromPgid(row->GetDestinationPgid());
                rowInfo.GlobalFlag = row->GetGlobalFlag();
                const char * groupId = row->GetGroupId();
                rowInfo.GroupId = groupId ? groupId[0] : '\0';


            }
            return rowInfo;
        }

        // Needs to return exception ERR0010 Invalid object
        UTL_ErrorTrace trace( "SyncTable::GetRowInfo()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, 
                         __FILE__, __LINE__ );
        return rowInfo;
    }

} // namespace UTL
//==============================================================================
