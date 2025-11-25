// ****************************** Unison ***************************************
// Adapterboard.cpp
// ObjectAccess Adapterboard class implementation.
// ****************************** Unison ***************************************

#include <Device.hxx>
#include <UTL_SerMap.h>
#include <UTLErrorHandler.hxx>

#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>
#include <utl_SerMap.h>
#include <UTL_ModelInterface.h>

// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline Loadboard *getLoadboardObj(const hdr_handle &HD)
  {
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
    return static_cast<Loadboard *>(ptr);
  }

  //--------------------------------------------------------------------------
  inline utl_SerMap *getSerMap(const SerMap &sermap)
  {
    return static_cast<utl_SerMap *>(utl_ObjectAccessor::instance().GetHdr(sermap).LO.Ptr);
  }
}

// UTL NAMESPACE
namespace UTL
{

static AdapterPinInfo EMPTY = {0};
// ***************************************************************************** 
// Helper functions
// ***************************************************************************** 

// Precondition: ln != NULL and pin != NULL
void utl_GetPinInfo(PackagePin * pin, AdapterPinInfo & ret)
{
    ret.PinName = pin->GetPinName();
    ret.Pin = PinML(ret.PinName);
    ret.PPId = pin->GetPPID();
    ret.Type = PinType(pin->GetPinType());

    IntM channels;
    IntM slots;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        int slot, channel;
        pin->GetSlotAndChannel(slot, channel, *si1);
        slots[*si1]    = slot;
        channels[*si1] = channel;
    }

    ret.Slots    = slots;
    ret.Channels = channels;
}

// ***************************************************************************** 
// Adapterboard class
// *****************************************************************************

Adapterboard::
Adapterboard() : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_ADAPTERBOARD);
}

Adapterboard::
Adapterboard(const Object & ot) : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_ADAPTERBOARD);

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr((*((Adapterboard *)&ot)).HD);

    if (ohd.EO.IsLocal)
    {
       UTL_ErrorTrace trace( "Adapterboard::Adapterboard( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type = OBJ_ADAPTERBOARD;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this,OBJ_ADAPTERBOARD,ot);
}

Adapterboard::
Adapterboard(const Adapterboard & ot) : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_ADAPTERBOARD);

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(ot.HD);

    if (ohd.EO.IsLocal)
    {
       UTL_ErrorTrace trace( "Adapterboard::Adapterboard( const Adapterboard& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type = OBJ_ADAPTERBOARD;

    utl_ObjectAccessor::instance().CheckHandle_Constructor(*this,OBJ_ADAPTERBOARD,ot);
}

Adapterboard::
Adapterboard(const MagicVar & ot)
    : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_ADAPTERBOARD );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Adapterboard *)&ot) -> HD);
    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;
    hd.EO.TypeUL = false;
}

Adapterboard::
Adapterboard(const StringS & name) : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_ADAPTERBOARD);
    utl_ObjectAccessor::instance().SetupGetHandle(HD,name);
}

Adapterboard::
Adapterboard(const char * name) : Object(OBJ_ADAPTERBOARD,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO(OBJ_ADAPTERBOARD);
    utl_ObjectAccessor::instance().SetupGetHandle(HD,name);
}

Adapterboard::
~Adapterboard()
{ UTL_TRACE_OBJECTS_NONCONST();
}

Adapterboard & Adapterboard::
operator = (const Object & the_ot)
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr((*((Adapterboard *)&the_ot)).HD);

    // Reference objects can not be local
    if (hd.EO.IsLocal == true || ohd.EO.IsLocal == true)
    {
       UTL_ErrorTrace trace( "Adapterboard::operator=( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    // Store the typelock/isbasic info
    const bool IsBasic = hd.EO.IsBasic;
    const bool TypeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this,OBJ_ADAPTERBOARD,the_ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = IsBasic;
    hd.EO.TypeUL = TypeUL;
    hd.EO.Type = OBJ_ADAPTERBOARD;
    return( *this );
}

Adapterboard & Adapterboard::
operator = (const Adapterboard & the_ot)
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr((*((Adapterboard *)&the_ot)).HD);

    // Reference objects can not be local
    if (hd.EO.IsLocal == true || ohd.EO.IsLocal == true)
    {
       UTL_ErrorTrace trace( "Adapterboard::operator=( const Adapterboard& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool IsBasic = hd.EO.IsBasic;
    const bool typeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment(*this,OBJ_ADAPTERBOARD,the_ot);

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = IsBasic;
    hd.EO.TypeUL = typeUL;
    hd.EO.Type = OBJ_ADAPTERBOARD;
    return( *this );
}


int Adapterboard::
GetNumberOfSerMaps( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Adapterboard::GetNumberOfSerMaps ( ) const" );
    Loadboard *lb = getLoadboardObj( HD );
    if (!lb)
    {
     	UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                        __LINE__ );
     	return 0;
    }
    return lb->NumOfSerMaps();
}



//--------------------------------------------------------------------------
SerMap Adapterboard::GetSerMap( const StringS &sermapName ) const
{ UTL_TRACE_OBJECTS_CONST();     
    UTL_ErrorTrace trace( "Adapterboard::GetSerMap ( const StringS &)" );
    Loadboard *lb = getLoadboardObj( HD );
    if (!lb)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                          __LINE__ ); 
        return UTL_VOID;
    }
    SerMap ret;
    utl_SerMap *ptr = getSerMap(ret);
    if (ptr)
        ptr->Setup(sermapName, HD, *lb);

     return ret;
}



SerMap Adapterboard::GetSerMap( const int index ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Adapterboard::GetSerMap ( const int )" );
    const Loadboard *lb = getLoadboardObj( HD );
    if (lb == NULL)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                          __LINE__ );
        return UTL_VOID;
    }
    SerMap ret;
    utl_SerMap *ptr = getSerMap(ret);
    if (ptr)
       ptr->SetupByIndex(index, HD, *lb);

     return ret;
}


SerMap Adapterboard::GetSerMap( const char *sermapName ) const
{ UTL_TRACE_OBJECTS_CONST();     
    UTL_ErrorTrace trace( "Adapterboard::GetSerMap ( const char * )" );
    const Loadboard *lb = getLoadboardObj( HD );
    if (lb == NULL)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                          __LINE__ ); 
        return UTL_VOID;
    }
    SerMap ret;
    utl_SerMap *ptr = getSerMap(ret);
    if (ptr)
       ptr->Setup(sermapName, HD, *lb);

     return ret;
}


int Adapterboard::
GetNumberOfPins() const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;
        return lb->NumOfPins();
    }
    // Need invalid object exception
    UTL_ErrorTrace trace( "Adapterboard::GetNumberOfPins()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ ); 
    return 0;
}


AdapterPinInfo Adapterboard::
GetPinInfo(const int index) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;
        PackagePin *pin = lb->GetPin(index,false);
        if (pin != NULL)
        {
            AdapterPinInfo ret = {0};
            utl_GetPinInfo(pin, ret);
            return ret; 
        }
    }
    UTL_ErrorTrace trace( "Adapterboard::GetPinInfo()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ ); 
    return EMPTY;
}

AdapterPinInfo Adapterboard::
GetPinInfo(const PinML& pinL) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;

        const PinM pin = pinL[0];
        if (pin.ValidPin())
        {
            int pgid = UTL_GetPgidFromPinM(pin);
            PackagePin *pin = lb->GetPin(pgid,true);
            if (pin != NULL)
            {
                AdapterPinInfo ret = {0};
                utl_GetPinInfo(pin, ret);
                return ret; 
            }
        }
    }
    UTL_ErrorTrace trace( "Adapterboard::GetPinInfo()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ );
    return EMPTY;
}

int Adapterboard::
GetNumberOfSites() const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;
        return lb->GetMaxSite();
    }
    // Need invalid object exception
    UTL_ErrorTrace trace( "Adapterboard::GetNumberOfSites()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ );
    return 0;
}

PinML Adapterboard::
GetPinList() const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;
        int pgid = lb -> GetGroupID();
        return UTL_GetPinMLFromPgid(pgid);
    }
    // Need invalid object exception
    UTL_ErrorTrace trace( "Adapterboard::GetPinList()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ );
    return UTL_VOID;
}

FloatML Adapterboard::
GetCalibrationRTD (const PinML& pin) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;

        FloatML ret(pin.GetNumPins(), -100.0);
        
        utl_IPinML pins = UTL_GetInternalPinML(pin);
        int count = 0;
        UTL::SITE site = utl_Sites::GetFirstActiveSite();
        int maxChan = ret[site].GetSize();
        for(utl_IPinMLIter pIt = pins.Begin(); !pIt.End(); pIt++, count++)
        {
            int res = (*pIt).GetResource();
            SITE site = (*pIt).GetSite();
            int index = (*pIt).GetPinIndex();
	    double offs = 0.0;
            if ((res >= 0) && (site >= SITE_1) && (index >= 0))
		if (lb->GetValidCalFactor(res, offs))
                    ret[site][index] = offs;
        }
        return ret;
    }
    // Need invalid object exception
    UTL_ErrorTrace trace( "Adapterboard::GetCalibrationRTD()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ );
    return UTL_VOID;
}

void Adapterboard::
SetCalibrationRTD (const PinML& pin, const FloatML& value)
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;

        utl_IPinML pins = UTL_GetInternalPinML(pin);
        UTL::SITE site = utl_Sites::GetFirstActiveSite();
        int maxChan = value[site].GetSize();
        for(utl_IPinMLIter pIt = pins.Begin(); !pIt.End(); pIt++)
        {
            int res = (*pIt).GetResource();
            SITE site = (*pIt).GetSite();
            int index = (*pIt).GetPinIndex();
            if ((res >= 0) && (site >= SITE_1) && (index >= 0))
                lb->SetCalFactors(res,value[site][index]);
        }
        // HELP! Need an error if used out of context
        return;
    }
    // Need invalid object exception
    UTL_ErrorTrace trace( "Adapterboard::SetCalibrationRTD()" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object.", NULL, __FILE__,
                     __LINE__ );
}

void Adapterboard::
UpdateResourceCache()
{
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        Loadboard *lb = (Loadboard*)ptr;
        UTL_FinishPinMap(lb, false);
    }
}


Adapterboard 
Adapterboard::Find(const StringS & name)
{ UTL_TRACE_OBJECTS_NONCONST();
    return Object::Find((const char*)name,OBJ_ADAPTERBOARD);
}


Adapterboard 
Adapterboard::Find(const char * name)
{ UTL_TRACE_OBJECTS_NONCONST();
    Adapterboard ret = Object::Find(name,OBJ_ADAPTERBOARD);
    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(ret.HD);
    return ret;
}


//==============================================================================
}
