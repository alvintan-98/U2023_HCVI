////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2022
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Tex Villarreal (tvillarr)
// Module:  DeviceSetup.cpp
// Created: Monday June 6, 2022
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2022/06/06       Initial implementation, tvillarr_TESTIP_187785
//          2022/06/06       Added Execute API, tvillarr_TESTIP_187785
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UNO_DeviceSetup.h>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <utl_PinML.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>

// Local functions
namespace {
    //--------------------------------------------------------------------------
    inline UNO_DeviceSetup *getDeviceSetupObj(const hdr_handle &HD)
    {
        BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
        if (!ptr)
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
        return static_cast<UNO_DeviceSetup *>(ptr);
    }

    inline DeviceSetupRow convert(UNO_DeviceSetupRow const* row)
    {
        DeviceSetupRow ret { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID };
        const Expr *ee;
        ret.tag = row->getTag();
        ee = row->getPins();
        if (ee)
        {
            EV_Pgid pinID = (EV_Pgid)ee->GetPgid();
            ret.pins = UTL_GetPinMLFromPgid((int) pinID);
            if(!ret.pins.ValidGroup())
                 ret.pins = UTL_VOID;
        }
        ee = row->getValue();
        if (ee)
        {
            ret.value = Expression::Find(ee->GetName());
            if(ret.value.GetInputString() == "")
                 ret.value = UTL_VOID;
        }
        ret.task = row->getTask();
        ret.comment = row->getComment();
        return ret;
    }
}

// UTL namespace
namespace UTL
{
    DeviceSetup::DeviceSetup()
    : Object( OBJ_DEVICE_SETUP, 0 )
    {
        UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_DEVICE_SETUP );
    }

    //--------------------------------------------------------------------------
    DeviceSetup::DeviceSetup(const Object &ot) : Object(OBJ_DEVICE_SETUP, 0)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO(OBJ_DEVICE_SETUP);

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr((*((DeviceSetup *) &ot)).HD);

        if (ohd.EO.IsLocal) {
            UTL_ErrorTrace trace("DeviceSetup::DeviceSetup(const Object &)");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: The pass in object is local.",
                            0, __FILE__, __LINE__);
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_DEVICE_SETUP
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_DEVICE_SETUP;

        utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_DEVICE_SETUP, ot);
    }

    //--------------------------------------------------------------------------
    DeviceSetup::DeviceSetup(const DeviceSetup &ot) : Object(OBJ_DEVICE_SETUP, 0)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO(OBJ_DEVICE_SETUP);

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(ot.HD);

        if (ohd.EO.IsLocal)
        {
            UTL_ErrorTrace trace("DeviceSetup::DeviceSetup(const DeviceSetup &)");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: The pass in object is local.",
                            0, __FILE__, __LINE__);
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_DEVICE_SETUP
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_DEVICE_SETUP;

        utl_ObjectAccessor::instance().CheckHandle_Constructor(*this, OBJ_DEVICE_SETUP, ot);
    }

    //--------------------------------------------------------------------------
    DeviceSetup::DeviceSetup(const MagicVar &ot) : Object(OBJ_DEVICE_SETUP, 0)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const DeviceSetup *)&ot)->HD);
        HD = utl_ObjHdr::DerivedGetEO(OBJ_DEVICE_SETUP);
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

    //--------------------------------------------------------------------------
    DeviceSetup::DeviceSetup(const StringS &name) : Object(OBJ_DEVICE_SETUP, 0)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO(OBJ_DEVICE_SETUP);
        utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
    }

    //--------------------------------------------------------------------------
    DeviceSetup::DeviceSetup(const char *name) : Object(OBJ_DEVICE_SETUP, 0)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO(OBJ_DEVICE_SETUP);
        utl_ObjectAccessor::instance().SetupGetHandle(HD, name);
    }

    //--------------------------------------------------------------------------
    DeviceSetup::~DeviceSetup()
    {
        UTL_TRACE_OBJECTS_NONCONST();
    }

    //------------------------------------------------------------------------------
    DeviceSetup& DeviceSetup::operator=( const Object& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( DeviceSetup * ) &the_ot ) ).HD );

        if( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "DeviceSetup::operator=( const Object& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                "Invalid Parameter: One of the object is local.",
                                NULL, __FILE__, __LINE__ );
            return( *this );
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_DEVICE_SETUP, the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_DEVICE_SETUP;
        return( *this );
    }

//------------------------------------------------------------------------------
    DeviceSetup& DeviceSetup::operator=( const DeviceSetup& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
            utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

        if( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
            UTL_ErrorTrace trace( "DeviceSetup::operator=( const DeviceSetup& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                "Invalid Parameter: One of the object is local.",
                                NULL, __FILE__, __LINE__ );
            return( *this );
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_DEVICE_SETUP, the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_DEVICE_SETUP;
        return( *this );
    }

    //--------------------------------------------------------------------------
    bool DeviceSetup::Execute() const
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("DeviceSetup::Execute()");
        UNO_DeviceSetup *obj = getDeviceSetupObj(HD);
        return (obj ? obj->Execute() : false);
    }

    //--------------------------------------------------------------------------
    int DeviceSetup::GetNumRows() const
    {
        UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("DeviceSetup::GetNumRows() const");

        UNO_DeviceSetup *obj = getDeviceSetupObj(HD);
        if (!obj)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid DeviceSetup Object", NULL, __FILE__, __LINE__);
            return 0;
        }
        return obj->getNumRows();
    }

    //--------------------------------------------------------------------------
    DeviceSetupRow DeviceSetup::GetRow(int row_index) const
    {
        UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("DeviceSetup::GetRow(int row_index) const");
        DeviceSetupRow ret = { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID };
        UNO_DeviceSetup *obj = getDeviceSetupObj(HD);
        if (!obj)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid DeviceSetup Object", NULL, __FILE__, __LINE__);
            return ret;
        }
        int num_rows = obj->getNumRows();
        if (row_index < 0 || row_index >= num_rows)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Index access out of scope of DeviceSetup's row size", NULL, __FILE__, __LINE__);
            return ret;
        }
        auto row = obj->getRowConst(row_index);
        if (!row)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid DeviceSetupRow Object", NULL, __FILE__, __LINE__);
            return ret;
        }
        ret = convert(row);

        return ret;
    }

    //------------------------------------------------------------------------------
    DeviceSetup DeviceSetup::Find(const StringS& the_name)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        return ((DeviceSetup) Object::Find((const char*) the_name, OBJ_DEVICE_SETUP));
    }

    //------------------------------------------------------------------------------
    DeviceSetup DeviceSetup::Find(const char* the_name)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        return ((DeviceSetup) Object::Find(the_name, OBJ_DEVICE_SETUP));
    }
}
