// ---------------------------------------------------------------------------
// File   : xs_system_models.cpp
// Purpose: X-Series System Model Properties
// ---------------------------------------------------------------------------


#ifndef UTL_DRIVER__H
#endif

#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"  // trying to include this in UnisonDriver.h broke

#ifndef _UTL_SYSTEM_INCLUDE_
#include <dev/UTLSystem.h>
#endif

#ifndef SYSTEM_X_DRVR_H
#include "system_x.h"
#endif

#ifndef XS_SYSTEM_SUPPORT_H
#include "xs/XS_SystemSupport.h"
#endif
#include "UTL_ModelInterface.h"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// This class is to load X-Series resources for legacy TPA driver/structure.
// The caller for this class is /vobs/objects/models/UTLCreateSignalResMap.cpp (UTL_CreateSignalResMap ())
// Property: XS_SYS_PR_ADAPTERBOARD (SYSTEM_PR_ADAPTERBOARD)
// ---------------------------------------------------------------------------
class XS_SYS_PR_ADAPTERBOARD : public UTL_PROPERTY_STRUCT
{
public:
    XS_SYS_PR_ADAPTERBOARD ();
    virtual ~XS_SYS_PR_ADAPTERBOARD ();
    void Write (const UTL_GENERIC_STRUCT &value);
}; // class XS_SYS_PR_ADAPTERBOARD

// ---------------------------------------------------------------------------

XS_SYS_PR_ADAPTERBOARD::XS_SYS_PR_ADAPTERBOARD () :
    UTL_PROPERTY_STRUCT (UTL::SYSTEM_PR_ADAPTERBOARD, // property id
                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
    // Intentionally kept blank
} // XS_SYS_PR_ADAPTERBOARD::XS_SYS_PR_ADAPTERBOARD ()

// ---------------------------------------------------------------------------

XS_SYS_PR_ADAPTERBOARD::~XS_SYS_PR_ADAPTERBOARD ()
{
    // Intentionally kept blank
} // XS_SYS_PR_ADAPTERBOARD::~XS_SYS_PR_ADAPTERBOARD ()

// ---------------------------------------------------------------------------

void
XS_SYS_PR_ADAPTERBOARD::Write (const UTL_GENERIC_STRUCT &value)
{
    UTLResMapStruct &resMapStruct = (UTLResMapStruct &)value;
    utl_IPinML pinML = resMapStruct.Pins;
    // const std::string &adaptName = value.AdapterName;
    // Adapterboard adapt (adaptName);
    XS_SystemSupport::UpdatePinMap (pinML);
} // XS_SYS_PR_ADAPTERBOARD::Write ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class XS_SYS_PR_PIN_FILTER: public UTL_PROPERTY_INT_S
{
public:
        XS_SYS_PR_PIN_FILTER();
        virtual ~XS_SYS_PR_PIN_FILTER();
        void Write(const IntS &value);
};  

XS_SYS_PR_PIN_FILTER::XS_SYS_PR_PIN_FILTER() : UTL_PROPERTY_INT_S(
        UTL::SYSTEM_PR_PIN_FILTER, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ),
         0)
{ 
}   
  
XS_SYS_PR_PIN_FILTER::~XS_SYS_PR_PIN_FILTER()
{ 
}   
void
XS_SYS_PR_PIN_FILTER::Write(const IntS &pgid)
{   
  if (pgid < -1)  // -1:invalid, >=0:valid, -2:unfilter
     XS_SystemSupport::UnsetPinFilter();
  else if (pgid >= 0)
     XS_SystemSupport::SetPinFilter((int)pgid);
}

// ---------------------------------------------------------------------------
// This class is to update the X-Series physical driver's Site cache legacy TPA driver/structure.
// The caller for this class is /vobs/objects/models/UTLModelInterface.cpp (UTL_ChangeSites ())
// Property: XS_SYSTEM_PR_SITE_CHANGE (SYSTEM_PR_SITE_CHANGE)
// ---------------------------------------------------------------------------
class XS_SYSTEM_PR_SITE_CHANGE : public UTL_PROPERTY_INT_S
{
public:
    XS_SYSTEM_PR_SITE_CHANGE ();
    virtual ~XS_SYSTEM_PR_SITE_CHANGE ();
    void Write (const IntS &value);
}; // class XS_SYSTEM_PR_SITE_CHANGE

// ---------------------------------------------------------------------------

XS_SYSTEM_PR_SITE_CHANGE::
XS_SYSTEM_PR_SITE_CHANGE () :
    UTL_PROPERTY_INT_S (UTL::SYSTEM_PR_SITE_CHANGE, // property id
                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), 0)
{
    // Intentionally kept blank
} // XS_SYSTEM_PR_SITE_CHANGE::XS_SYSTEM_PR_SITE_CHANGE ()

// ---------------------------------------------------------------------------

XS_SYSTEM_PR_SITE_CHANGE::~XS_SYSTEM_PR_SITE_CHANGE()
{
    // Intentionally kept blank
} // XS_SYSTEM_PR_SITE_CHANGE::~XS_SYSTEM_PR_SITE_CHANGE ()

// ---------------------------------------------------------------------------

void
XS_SYSTEM_PR_SITE_CHANGE:: Write (const IntS &value)
{
    switch (value) {
        case UTL_LOADED_SITE_CHANGE:
            XS_SystemSupport::UpdateLoadedSites ();
            break;
        case UTL_SELECTED_SITE_CHANGE:
            // Intentionally kept blank
            break;
        case UTL_ENABLED_SITE_CHANGE:
            // Intentionally kept blank
            break;
        case UTL_ACTIVE_SITE_CHANGE:
            XS_SystemSupport::UpdateActiveSites ();
            break;
        case UTL_SUSPEND_SITE_CHANGE:
            // Intentionally kept blank
            break;
        default:
            // Intentionally kept blank
            break;
    } // switch (value)
} // XS_SYSTEM_PR_SITE_CHANGE::Write ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void SYSTEM_X_DRIVER::
InitializeSystemModels ()
{
    RegisterProperty (new XS_SYS_PR_ADAPTERBOARD ());
    RegisterProperty (new XS_SYS_PR_PIN_FILTER ());
    RegisterProperty (new XS_SYSTEM_PR_SITE_CHANGE ());
    //UTLPattern::RegisterDigitalTypeName("FX");

} // SYSTEM_X_DRIVER::InitializeSystemModels ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
