// *****************************************************************************
// type_gx_digital_misc.cpp
// This is the physical driver for the misc functionality of the GX1 digital.
// *****************************************************************************


#include "gx_digital.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GX_Pattern.h"
#include "support_lib/gx_digital/cal_support/GXModesCache.h"

// *****************************************************************************
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}


// *****************************************************************************
// GX1_MC_DATA Property
// *****************************************************************************


class GX1_MC_DATA : public  UTL_PROPERTY_STRUCT
{
public:
    GX1_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void GX1_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);
    // GX only supports Task1 and Task2  versions of this property.
    switch (pValue->Task)
    {
        case 1:
            GX_PatternManager::Instance()->ModifyLoopCounter(*pValue);
            break;
        case 2:
            GX_PatternManager::Instance()->ModifyRepeatCounter(*pValue);
            break;
        default:
        {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                       "Error with ModifyCounter(): Task is not supported by GX type.");

        }
    }

    return;
}

bool GX1_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}

using namespace LTXC;

// *****************************************************************************

class GX1_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_CAL_TIMING () : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
    { /* Intentionally left blank */ }

    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void GX1_CAL_TIMING::Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
    UTL_CalibrateTimingStruct &CalStruct = (UTL_CalibrateTimingStruct &)value;
    UTLCalibration CalObj(CalStruct.CalObjID);
    CalObj.SetToFocusCal();
    GXModesCache *mode_cache = GXModesCache::instance();
    if (mode_cache != NULL) {
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs);
        mode_cache->GenCalibrateTiming(hwc, CalObj.GetLocalCalID());
    }
}

// *****************************************************************************

class GX_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_CALFILE_STATUS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(/*RD=*/true, /*WR=*/false, /*VL=*/false, /*DC=*/true, /*CO=*/false, /*WCC=*/true, /*RND=*/false))
    { /* Intentionally left blank */ }
    virtual ~GX_CALFILE_STATUS() { /* Intentionally left blank */ }
    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

void GX_CALFILE_STATUS::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

    //Check related file time stamps here
    if (CS.FixtureCal) {
        //Check files related to fixture cal
        struct stat stbuf;
        if (stat(CS.FileName, &stbuf) == -1) { // file not found
            CS.Result = false;
            return;
        }
    }
    else {
        // No check for files related to timing cal for GX1 (as it does not support that option / parameter)
        // Stinger TimingCal always generates the timing vernier values based on given context using GX1CalApplicator
    }

    CS.Result = true;
}

// *****************************************************************************

// NOTE: GX_CAL_FIXTURE_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_FIXTURE.
// The real implementation of Fixture Cal property is being done in digital/gx1_digital/gx1_digital_fixtureCal.cpp.
class GX_CAL_FIXTURE_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_CAL_FIXTURE_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CAL_FIXTURE, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~GX_CAL_FIXTURE_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// NOTE: GX_PHASED_FIXTURE_CAL_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_FIXTURE.
// The real implementation of Fixture Cal property is being done in digital/gx1_digital/gx1_digital_fixtureCal.cpp.
class GX_PHASED_FIXTURE_CAL_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_PHASED_FIXTURE_CAL_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_PHASED_FIXTURE_CAL, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~GX_PHASED_FIXTURE_CAL_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};


// ***************************************************************************** 

class GX_DIGITAL_PINTYPE_INTERPRETER : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_DIGITAL_PINTYPE_INTERPRETER ();
    virtual ~GX_DIGITAL_PINTYPE_INTERPRETER ();
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
}; // class GX_DIGITAL_PINTYPE_INTERPRETER

// ---------------------------------------------------------------------------

GX_DIGITAL_PINTYPE_INTERPRETER::GX_DIGITAL_PINTYPE_INTERPRETER () :
    UTL_PROPERTY_STRUCT_PINML (UTL::DIGITAL_PR_PT_INTR, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
    // Intentionally left blank
} // GX_DIGITAL_PINTYPE_INTERPRETER::GX_DIGITAL_PINTYPE_INTERPRETER ()

// ---------------------------------------------------------------------------

GX_DIGITAL_PINTYPE_INTERPRETER::
~GX_DIGITAL_PINTYPE_INTERPRETER ()
{
    // Intentionally left blank
} // GX_DIGITAL_PINTYPE_INTERPRETER::~GX_DIGITAL_PINTYPE_INTERPRETER ()

// ---------------------------------------------------------------------------

void
GX_DIGITAL_PINTYPE_INTERPRETER::Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid () && (PT.GetBasicType () == UTL::PINTYPE_DIGITAL_PIN)) {
        static int NumDigitalPinTypes = 0;
        static int CurrrentDigitalPinTypeCounter = 0;
        static bool DigitalPinTypeInitDone = false;
        static LTXC::Core::Resource AllGXAdabpterBoardRes;

        // Step 1 : Number of Property comes down for clearing all defined digital pin_types
        //          Count the number of digital properties, since we want to setup vernier only once
        if (pt_struct.DoReset) {
            // std::cout << "----1---- pt_struct.DoReset == true" << std::endl;
            if (DigitalPinTypeInitDone == false) {
                // std::cout << "----2---- DigitalPinTypeInitDone == false" << std::endl;
                NumDigitalPinTypes = 0;
                CurrrentDigitalPinTypeCounter = 0;
                AllGXAdabpterBoardRes = Core::ResourceManager::Reference().getNullResource();
                DigitalPinTypeInitDone = true;
            } // if (DigitalPinTypeInitDone == false)
            NumDigitalPinTypes++;
            // std::cout << "----3---- NumDigitalPinTypes: " << NumDigitalPinTypes << std::endl;
            return;
        } // if (pt_struct.DoReset)

        // std::cout << "----4---- pt_struct.DoReset == false" << std::endl;
        // Step 2 : Update the AllGXAdabpterBoardRes for all digital pin_type properties and
        //          use it to update vernier masking on the last digital pin_type.
        if (DigitalPinTypeInitDone == true) {
            // std::cout << "----5---- DigitalPinTypeInitDone == true" << std::endl;
            AllGXAdabpterBoardRes += pins.GetFilteredTesterBusResource();
            CurrrentDigitalPinTypeCounter++;
            // std::cout << "----6---- AllGXAdabpterBoardRes: " << AllGXAdabpterBoardRes << std::endl;
            // std::cout << "----6---- CurrrentDigitalPinTypeCounter: " << CurrrentDigitalPinTypeCounter << std::endl;
            // If we are on the last digital pin_type property, update the vernier masking for unused GX1 resources
            if (CurrrentDigitalPinTypeCounter >= NumDigitalPinTypes) {
                // std::cout << "----7---- CurrrentDigitalPinTypeCounter >= NumDigitalPinTypes" << std::endl;
                Core::Resource all_gx1_res = GX_DIGITAL_DRIVER::GetGXHWAttrFilter().getTesterBusResource();

                // Update the hardware to enable the verniers on all GX1 resources
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                for (Core::SegmentRsrcIter segItr(all_gx1_res); !segItr.atEnd(); ++segItr) {
                    using namespace LTXC::PHX_GX1::SEG1::PE;
                    reg.setResource(*segItr);
                    // std::cout << "----8---- *segItr: " << *segItr << std::endl;
                    reg.write(PWRCTL, PWRCTL_VERN_BYP_WE);
                }
                // Reduce the all_gx1_res by resources used by active AdapterBoard
                all_gx1_res -= AllGXAdabpterBoardRes;
                // std::cout << "----7.3---- all_gx1_res (Removed AB resoruces)   : " << all_gx1_res << std::endl;
                // Update the hardware to bypass the verniers on GX1 resources not used in AdapterBaord
                for (Core::SegmentRsrcIter segItr(all_gx1_res); !segItr.atEnd(); ++segItr) {
                    using namespace LTXC::PHX_GX1::SEG1::PE;
                    reg.setResource(*segItr);
                    // std::cout << "----9---- *segItr: " << *segItr << std::endl;
                    reg.write(PWRCTL, PWRCTL_VERN_BYP_WE | PWRCTL_VERN_DRV_BYP | PWRCTL_VERN_STB_BYP);
                }
                DigitalPinTypeInitDone = false;
            } // if (CurrrentDigitalPinTypeCounter >= NumDigitalPinTypes)
        } // if (DigitalPinTypeInitDone == true)
    } // if (PT.Valid () && ...)
} // GX_DIGITAL_PINTYPE_INTERPRETER::Write ()

// *****************************************************************************

void GX_DIGITAL_DRIVER::InitializeMisc()
{
    // RegisterProperty calls should start here.

    RegisterProperty (new GX1_MC_DATA());
    RegisterProperty (new GX1_CAL_TIMING());
    RegisterProperty (new GX_CALFILE_STATUS());
    RegisterProperty (new GX_CAL_FIXTURE_NO_OP());
    RegisterProperty (new GX_PHASED_FIXTURE_CAL_NO_OP());
    RegisterProperty (new GX_DIGITAL_PINTYPE_INTERPRETER());
}

// *****************************************************************************
