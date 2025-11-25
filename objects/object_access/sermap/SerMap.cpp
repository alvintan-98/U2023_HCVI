// ****************************** Unison ***************************************
// SerMap.cpp
// ObjectAccess SerMap class implementation.
// ****************************** Unison ***************************************

#include <Device.hxx>
#include <UTLErrorHandler.hxx>
#include <BasicVarInterface.h>

#include <Unison.h>
#include <UTL_TracerExtensions.h>                                                                         
#include <UnisonGlobals.h>
#include <dev/PinSupport.h>
#include <PinVars.h>
#include <BaseObjSupport.h>
#include <UTL_SerMapIter.h>
#include "TestProg.hxx"

// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline utl_SerMap *getSerMapObj(const hdr_handle &HD)
  {
    utl_SerMap *ptr = static_cast<utl_SerMap *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return ptr;
  }

  //--------------------------------------------------------------------------
  inline utl_SerMap *getSerMap(const hdr_handle &HD)
  {
    return static_cast<utl_SerMap *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
  }

  //--------------------------------------------------------------------------
  inline utl_SerMap *getSerMap(hdr_handle &HD)
  {
    utl_SerMap *ptr = static_cast<utl_SerMap *>(utl_ObjHdr::GetHdr(HD).LO.Ptr);
    if (!ptr) {
      ptr = utl_SerMap::ObtainObj();
      HD  = ptr->GetHandle(OBJ_SERMAP);
    }
    return ptr;
  }
}

// UTL NAMESPACE
namespace UTL
{

// ***************************************************************************** 
// SerMap class
// *****************************************************************************

SerMap::SerMap() : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::SerMap()");
    utl_SerMap *ptr = utl_SerMap::ObtainObj();
    HD = ptr->GetHandle(OBJ_SERMAP);
}

SerMap::SerMap(const SerMap & ot) : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetLO( OBJ_SERMAP );
    UTL_ErrorTrace trace("SerMap::SerMap(const SerMap &)");
    utl_SerMap *optr = getSerMap(ot.HD);
    if (optr) {
        utl_SerMap *ptr = utl_SerMap::ObtainObj();
        HD = ptr->GetHandle(OBJ_SERMAP);
        *ptr = *optr;
    }
}

SerMap::SerMap(const MagicVar & ot) : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const SerMap *)&ot) -> HD);
    HD = utl_ObjHdr::DerivedGetLO( OBJ_SERMAP );
    hd.LO.MType = ohd.EO.MType;
}

SerMap::SerMap(const Object & ot) : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::SerMap(const Object &)");
    if (!ot.Valid() || ot.GetType() != OBJ_SERMAP) {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Object",
                      0, __FILE__, __LINE__);
       return;
    }
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr((*((SerMap *)&ot)).HD);
    if (ohd.LO.IsLocal) {
        utl_SerMap *optr = static_cast<utl_SerMap *>(ohd.LO.Ptr);
        utl_SerMap *ptr  = utl_SerMap::ObtainObj();
        HD = ptr->GetHandle(OBJ_SERMAP);
        *ptr = *optr;
    } else {
        utl_SerMap *ptr = utl_SerMap::ObtainObj(ot.GetName());
        HD = ptr->GetHandle(OBJ_SERMAP);
    }
}



SerMap::SerMap(const StringS & name) : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::SerMap(const StringS &)");
    HD = UTL_HDVOID;
    utl_SerMap *ptr = utl_SerMap::ObtainObj(name);
    HD = ptr->GetHandle(OBJ_SERMAP);
}

SerMap::SerMap(const char * name) : Object(OBJ_SERMAP,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::SerMap(const char *)");
    HD = UTL_HDVOID;
    utl_SerMap *ptr = utl_SerMap::ObtainObj(name);
    HD = ptr->GetHandle(OBJ_SERMAP);
}

SerMap::
~SerMap()
{ UTL_TRACE_OBJECTS_NONCONST();
}


//--------------------------------------------------------------------------


SerMap & SerMap::operator=(const SerMap & ot)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::operator=(const SerMap &)");
    if (ot.Valid())
    {
        utl_SerMap       *ptr  = getSerMap(HD);
        const utl_SerMap *optr = getSerMap(ot.HD);
        if (ptr && optr)
            *ptr = *optr;
    }
    else
        *this = reinterpret_cast<const MagicVar&>(ot);

    return *this;

}

//--------------------------------------------------------------------------

SerMap & SerMap::operator=(const Object & ot)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::operator=(const Object &)");
    if (!ot.Valid() || ot.GetType() != OBJ_SERMAP) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Object",
                      0, __FILE__, __LINE__);
        return *this;
    }

    utl_SerMap *ptr = getSerMap(HD);
    if (ptr) {
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const SerMap *)&ot)->HD);
        if (ohd.LO.IsLocal) {
            const utl_SerMap *optr = static_cast<utl_SerMap *>(ohd.LO.Ptr);
            if (optr)
                *ptr = *optr;
        }
        else
            *ptr = ot.GetName();
    }
    return *this;
}


//--------------------------------------------------------------------------
SerMap &SerMap::operator=(const StringS &name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::operator=(const StringS &)");
    utl_SerMap *ptr = getSerMap(HD);
    if (ptr)
      *ptr = name;
    return *this;
}

//--------------------------------------------------------------------------
SerMap &SerMap::operator=(const char *name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::operator=(const char *)");
    utl_SerMap *ptr = getSerMap(HD);
    if (ptr)
      *ptr = name;
    return *this;
}

//---------------------------------------------------------------------------

SerMap SerMap::
GetReference( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("SerMap::GetReference()");
    utl_SerMap *serMap = getSerMapObj(HD);
    if (serMap) {
        UTL_SerMap *serMapObj = serMap->GetSerMap();
        if (serMapObj) {
            const char *serMapRef = serMapObj->GetReferenceStr(ev_ShowValue);
            if (serMapRef && serMapRef[0] != '\0')
            {
                SerMap ret(UTL_VOID);
                ret.HD = utl_SerMap::GetHandle(serMapRef);
                utl_ObjHdr &hd = utl_ObjHdr::GetHdr(ret.HD);
                return ret;
            }
        }
    }
    return UTL_VOID;
}


SerMapTypeS SerMap::
GetType() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("SerMap::GetType()");
    utl_SerMap *serMap = getSerMapObj(HD);
    if (serMap)
      return serMap->GetType();

    return UTL::SER_MAP_UNDEFINED;


}


ArrayOfPinML SerMap::
GetPinGroups() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("SerMap::GetPinGroups()");
    utl_SerMap *serMap = getSerMapObj(HD);
    if (serMap)
      return serMap->GetPinGroups();

    return UTL_VOID;

}


StringSL SerMap::
GetExpressionNames() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("SerMap::GetExpressionNames()");
    utl_SerMap *serMap = getSerMapObj(HD);
    if (serMap)
      return serMap->GetExpressionNames();

    return UTL_VOID;

}

//--------------------------------------------------------------------------
SerMap
SerMap::Find(const char *name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::Find(const char *)");
    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    if (lb && name && name[0] != '\0') {
        UTL_SerMap *obj = lb->GetSerMap(name);
        if (obj) {
            SerMap ret(UTL_VOID);
            ret.HD = utl_SerMap::GetHandle(name);
            utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(ret.HD);
            return ret;
        }
    }
    return UTL_VOID;
}

//--------------------------------------------------------------------------
SerMap
SerMap::Find(const StringS &Name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("SerMap::Find(const StringS &)");
    return SerMap::Find((const char *)Name);
}

//==============================================================================
// ***************************************************************************** 
// SerMapIter class

union utl_SerMapHD
{
    struct {
        utl_SerMapIter *ptr;
    } RD;
    hdr_handle WD;

    static utl_SerMapIter *GetPtr(hdr_handle &hd) { return ((utl_SerMapHD *)&hd)->RD.ptr; }
    static const utl_SerMapIter *GetPtr(const hdr_handle &hd) { return ((const utl_SerMapHD *)&hd)->RD.ptr; }
    static void SetPtr(hdr_handle &hd, utl_SerMapIter *ptr) { ((utl_SerMapHD *)&hd)->RD.ptr = ptr; }
};

bool SerMapIter::iterStart = false;

SerMapIter::
SerMapIter(const char *mapName) : HD(UTL_HDVOID)
{
    utl_SerMapIter *ptr = new utl_SerMapIter(mapName);
    utl_SerMapHD::SetPtr(HD, ptr);
}

SerMapIter::
SerMapIter(const SerMap &ot) : HD(UTL_HDVOID)
{
    const utl_SerMap *optr = getSerMapObj(ot.HD);
    utl_SerMapIter *ptr = new utl_SerMapIter(*optr);                    
    utl_SerMapHD::SetPtr(HD, ptr);
}



SerMapIter::
~SerMapIter()
{
     utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
     if (ptr != NULL) {
        if (this == UTL_SerMap::GetSerMapIterPtr())
            RestoreContext();
        delete ptr;
        ptr = NULL;
     }
     HD = UTL_HDVOID;
}


SerMapIter &SerMapIter::
operator ++ ()
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL) {
        ++(*ptr);
    }
    return *this;
}


SerMapIter &SerMapIter::
operator ++ (int)
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL) {
        (*ptr)++;
    }
    return *this;
}


SerMapIter &SerMapIter::
operator -- ()
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL) {
        --(*ptr);
    }
    return *this;
}


SerMapIter &SerMapIter::
operator -- (int)
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL) {
        (*ptr)--;
    }
    return *this;
}

int SerMapIter::
operator * () const
{
    const utl_SerMapIter *ptr = (const utl_SerMapIter *)utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL) 
        return ptr -> operator *();
    return 0;
}

void SerMapIter::
Begin()
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr && (iterStart == false)) {
        ptr -> SetSerMapIter(this);
        ptr -> Begin();
        iterStart = true;
    } else {
        UTL_ErrorTrace trace("SerMapIter::Begin");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "SerMapIter::Begin() already happen, nested SerMapIter loop can not be done",
                        NULL, __FILE__, __LINE__);
    }
}

bool SerMapIter::
End() const
{
    bool status = true;
    const utl_SerMapIter *ptr = (const utl_SerMapIter *)utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL)
        status = ptr -> End();
    if (status) iterStart = false;
    return status;
}

void SerMapIter::
RBegin()
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr && (iterStart == false)) {
        ptr -> SetSerMapIter(this);
        ptr -> RBegin();
        iterStart = true;
    } else {
        UTL_ErrorTrace trace("SerMapIter::RBegin");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "SerMapIter::(R)Begin() already happen, nested SerMapIter loop can not be done",
                        NULL, __FILE__, __LINE__);
    }
}


FloatM SerMapIter::
GetExpressionFloatMValue(const char *exprName)
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr->GetExpressionFloatMValue(exprName);
    return UTL_VOID;
}

UnsignedM SerMapIter::
GetExpressionUnsignedMValue(const char *exprName)
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr->GetExpressionUnsignedMValue(exprName);
    return UTL_VOID;
}


IntM SerMapIter::
GetExpressionIntMValue(const char *exprName)
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL)
        return ptr->GetExpressionIntMValue(exprName);
    return UTL_VOID;
}

void SerMapIter::
RestoreContext()
{
    utl_SerMapIter *ptr = utl_SerMapHD::GetPtr(HD);
    if (ptr != NULL)
        ptr->RestoreContext();
    iterStart = false;
    return;
}

// =====================================================================================
}
