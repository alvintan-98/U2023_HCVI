// *****************************************************************************
// gx1_digital_levels.cpp
// This is the physical driver for the levels syntax of the DPIN92(Stinger) digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "gx1_digital.h"
#include "gx1_digital_levels.h"
#include "cal_support/GXModesCache.h"
#include "registers/PHX_GX1.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <Profiler/Region_Timer.hxx>
#include "UTLDriverSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "gx1_digital_hwaccess.h"
#include "UTL_ModelInterface.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

namespace
{
    const double V_RES_HALF_LSB(DRH_REF_VAL_LSB / 2);
    const double LEVEL_MIN_HS_LIMIT(LEVEL_MIN_HS - V_RES_HALF_LSB);
    const double LEVEL_MAX_HS_LIMIT(LEVEL_MAX_HS + V_RES_HALF_LSB);
    const double LEVEL_MIN_FE_LIMIT(LEVEL_MIN_FE - V_RES_HALF_LSB); // FastEdge, or SuperSpeed
    const double LEVEL_MAX_FE_LIMIT(LEVEL_MAX_FE + V_RES_HALF_LSB);
}

static UTL_PROPERTY_MANAGER* propMgr = NULL;
static GXModesCache *modeCache = NULL;

// *****************************************************************************
// GX1_LEVEL Base class for DPIN92(Stinger) level properties
// *****************************************************************************
class GX1_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    enum GX1_LevelCriteriaId {
        CRITERIA_ID_LEVEL_VALUE
    };

    GX1_LEVEL(int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, DIGITAL_PR propId, double min, double max, double init = 0.0) :
        UTL_PROPERTY_FLOAT_PM1D(propId, UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | prop_desc), maxChannels, init),
        GX1_LevelCriteria(), minLimit(min), maxLimit(max)
    {
        GX1_LevelCriteria.AddDouble(CRITERIA_ID_LEVEL_VALUE, UTL_CRITERION_SCALAR);
    }

    GX1_LEVEL(int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, DIGITAL_PR propId, double init = 0.0) :
        UTL_PROPERTY_FLOAT_PM1D(propId, UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | prop_desc), maxChannels, init),
        GX1_LevelCriteria(), minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT)
    {
        GX1_LevelCriteria.AddDouble(CRITERIA_ID_LEVEL_VALUE, UTL_CRITERION_SCALAR);
    }

    void Read(const utl_IPinML& pins, FloatM1D& value);
    void Write(const utl_IPinML& pins, const FloatM1D& value);
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;

    void GetConstraints(double &min, double &max) const;
    bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
protected:
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&) = 0;
    virtual void HardwareWrite(Core::Register& , double) = 0;
    virtual void ModeCacheValue(const Core::Resource&, double) { /* Intentionally left blank */ };
    const double minLimit;
    const double maxLimit;
    UTL_SERIALIZE_CRITERIA GX1_LevelCriteria;
};


bool GX1_LEVEL::Validate(const utl_IPinML& pins,const FloatM1D& value) const
{
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value)) {
        return false;
    }

    if (modeCache == NULL) {
        modeCache = GXModesCache::instance();
    }
    DIGITAL_PR propId = (DIGITAL_PR)GetID();
    if (propId == DIGITAL_PR_VIH || propId == DIGITAL_PR_VIL || propId == DIGITAL_PR_VREF){
        Core::Resource HVlevel;
        Core::Resource HSlevel;
        Core::Resource FElevel;
        if (value.GetDataConfig() == SV_SCALAR_S) {
            double val = value.GetScalarValue();
            if ( val < LEVEL_MIN_HS_LIMIT || val > LEVEL_MAX_HS_LIMIT )
                HVlevel += pins.GetFilteredTesterBusResource();
            else if ( val > LEVEL_MAX_FE_LIMIT )
                HSlevel += pins.GetFilteredTesterBusResource();
            else
                FElevel += pins.GetFilteredTesterBusResource();
        }
        else {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter valueiter (value, piter);
            for (piter = pins.Begin(); !piter.End(); piter++){
                const Core::ResourceItem & resNum = (*piter).GetTesterBusResourceItem(); 
                if ( *valueiter < LEVEL_MIN_HS_LIMIT || *valueiter > LEVEL_MAX_HS_LIMIT )
                    HVlevel += resNum;
                else if ( *valueiter > LEVEL_MAX_FE_LIMIT )
                    HSlevel += resNum;
                else
                    FElevel += resNum;
            }
        }        
        Cosmos::BitMask PowerModeMaskMSB, PowerModeMaskLSB, LevelsMaskMSB, LevelsMaskLSB;
        GXModesCache::BitMaskPair PowerModeMask (PowerModeMaskMSB, PowerModeMaskLSB);
        GXModesCache::BitMaskPair LevelsMask (LevelsMaskMSB, LevelsMaskLSB);
        modeCache->getSetMasks(PowerModeMask, LevelsMask);
        modeCache->setLevelsModeChange(HVlevel, GX::HighVoltage); //HV mode
        modeCache->setLevelsModeChange(HSlevel, GX::HighSpeed); //HS mode
        modeCache->setLevelsModeChange(FElevel, GX::FastEdge); //Fast Edge or SuperSpeed mode
        const LTXC::Core::Resource& pinsFilteredRsrc = pins.GetFilteredTesterBusResource();
        GXModesCache::ConstResourceItemList faultList;
        if (!modeCache->checkLevelsModeOK(pinsFilteredRsrc, faultList)) {
            // restore previous state 
            modeCache->getSetMasks(PowerModeMask, LevelsMask, true);
            int resource_count = 0;
            string pinsNames;
            for (GXModesCache::ConstResourceItemList::iterator iter = faultList.begin(); ((iter != faultList.end()) && (resource_count < 5)); ++iter, ++resource_count) {
                if (resource_count > 0)
                    pinsNames += ", ";
                pinsNames += (*iter)->getName();
            }
            if (faultList.size() > 5) {
                pinsNames += ", ...";
            }
            char buff[4096];
            sprintf(buff, "Unacceptable voltage value in HighSpeed(HS) or FastEdge(FE) mode.\nThe acceptable range in HS mode is %.1lf - %.1lfV.\nThe acceptable range in FE mode is %.1lf - %.1lfV.\nDetected one or more GX pins \"%s\" violating these acceptable ranges.", LEVEL_MIN_HS, LEVEL_MAX_HS, LEVEL_MIN_FE, LEVEL_MAX_FE, pinsNames.c_str());
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                            buff,
                            GX1_DRIVER::GetHWTypeGX1(),
                            "Voltages", value,
                            __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}


void GX1_LEVEL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    double levelValue;
    if (value.GetDataConfig() == SV_SCALAR_S) {
        levelValue = value.GetScalarValue();
        Core::Resource res = pins.GetFilteredTesterBusResource();
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          HardwareWrite(reg, levelValue);
        }
        ModeCacheValue(res, levelValue);
        return;
    } 
    
    UTL_SERIALIZER serializer (pins, GX1_LevelCriteria);
    serializer.SetDouble(CRITERIA_ID_LEVEL_VALUE, value);
    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        levelValue = iter.GetNewDoubleValue(CRITERIA_ID_LEVEL_VALUE);
        Core::Register& reg = iter.GetRegister();
        HardwareWrite(reg, levelValue);
        const Core::Resource &rsrc(iter.GetResource());
        ModeCacheValue(rsrc, levelValue);
    }
}

void GX1_LEVEL::Read(const utl_IPinML& pins, FloatM1D& value)
{
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    std::map <int, unsigned> resultmap;
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
        
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            dmabuff.setResource(*rsrciter);
            HardwareRead(dmabuff, resultmap[rsrciter.getIterId()]);
        }

        dmabuff.doDma();
        dmabuff.clear();
    }

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);
    unsigned rawresult;

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        rawresult = resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
        if (rawresult == UTL_VOID_VALUE)
            *valueIter = UTL_VOID_VALUE;
        else
            *valueIter = GX_DigitalHwAccess().convertHexToVolt(rawresult & 0xFFFF);
    }
}

void GX1_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
    GetConstraints(min[site][0], max[site][0]);
}

void GX1_LEVEL::GetConstraints(double &min, double &max) const
{
    max = maxLimit;
    min = minLimit;
}

// *****************************************************************************
//      GX1_VIH Property
//      Description:
//              Set/Get the driver high levels.
// *****************************************************************************
class GX1_VIH : public GX1_LEVEL
{
public:
    GX1_VIH (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VIH, VIH_MIN , VIH_MAX, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
    virtual void ModeCacheValue(const Core::Resource&, double);
};

void GX1_VIH::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(DRH_REF, GX_DigitalHwAccess().convertVoltToHex(value));
}

void GX1_VIH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    dmabuff.postRead(DRH_REF, result);
}

void GX1_VIH::ModeCacheValue(const Core::Resource &rsrc, double value)
{
    if (modeCache == NULL)
        modeCache = GXModesCache::instance();
    modeCache -> setLevelValue(rsrc, PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIH, value);
}


// *****************************************************************************
//      GX1_VIL Property
//      Description:
//              Set/Get the driver low levels.
// *****************************************************************************
class GX1_VIL : public GX1_LEVEL
{
public:
    GX1_VIL (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VIL, VIL_MIN , VIL_MAX, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
    virtual void ModeCacheValue(const Core::Resource&, double);
};

void GX1_VIL::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(DRL_REF, GX_DigitalHwAccess().convertVoltToHex(value));
}

void GX1_VIL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    dmabuff.postRead(DRL_REF, result);
}

void GX1_VIL::ModeCacheValue(const Core::Resource &rsrc, double value)
{
    if (modeCache == NULL)
        modeCache = GXModesCache::instance();
    modeCache -> setLevelValue(rsrc, PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIL, value);
}

// *****************************************************************************
//      GX1_VOH Property
//      Description:
//              Set/Get the comparator high levels.
// *****************************************************************************
class GX1_VOH : public GX1_LEVEL
{
public:
    GX1_VOH (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VOH, VOH_MIN , VOH_MAX, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_VOH::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(CMPH_TH_REF, GX_DigitalHwAccess().convertVoltToHex(value));
}

void GX1_VOH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    dmabuff.postRead(CMPH_TH_REF, result);
}

// *****************************************************************************
//      GX1_VOL Property
//      Description:
//              Set/Get the comparator low levels.
// *****************************************************************************
class GX1_VOL : public GX1_LEVEL
{
public:
    GX1_VOL (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VOL, VOL_MIN, VOL_MAX, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_VOL::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(CMPL_TH_REF, GX_DigitalHwAccess().convertVoltToHex(value));
}

void GX1_VOL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    dmabuff.postRead(CMPL_TH_REF, result);
}


// *****************************************************************************
//      GX1_IOH Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
class GX1_IOH : public GX1_LEVEL
{
public:
    GX1_IOH (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_IOH, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_IOH::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_IOH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}

// *****************************************************************************
//      GX1_IOL Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************
class GX1_IOL : public GX1_LEVEL
{
public:
    GX1_IOL (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_IOL, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_IOL::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_IOL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}

// *****************************************************************************
//      GX1_VCH Property
//      Description:
//              Set/Get the transmission line clamp high levels.
// *****************************************************************************
class GX1_VCH : public GX1_LEVEL
{
public:
    GX1_VCH (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VCH, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_VCH::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_VCH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}

// *****************************************************************************
//      GX1_VCL Property
//      Description:
//              Set/Get the transmission line clamp low levels.
// *****************************************************************************
class GX1_VCL : public GX1_LEVEL
{
public:
    GX1_VCL (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VCL, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_VCL::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_VCL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}


// *****************************************************************************
//      GX1_VREF Property
//      Description:
//              Set/Get reference voltage for the load.
// *****************************************************************************
class GX1_VREF : public GX1_LEVEL
{
public:
    GX1_VREF (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_VREF, VREF_MIN , VREF_MAX, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
    virtual void ModeCacheValue(const Core::Resource&, double);
};

void GX1_VREF::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(VTERM_REF, GX_DigitalHwAccess().convertVoltToHex(value));
}

void GX1_VREF::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    dmabuff.postRead(VTERM_REF, result);        
}

void GX1_VREF::ModeCacheValue(const Core::Resource &rsrc, double value)
{
    if (modeCache == NULL)
        modeCache = GXModesCache::instance();
    modeCache -> setLevelValue(rsrc, PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VTT, value);
}

// *****************************************************************************
// GX1_RLV Property
// *****************************************************************************


class GX1_RLV : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    enum LevelCriteriaId {
        CRITERIA_ID_RLV,
        CRITERIA_ID_LOAD_MODE
    };

    GX1_RLV(int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc) :
        UTL_PROPERTY_FLOAT_PM1D(DIGITAL_PR_RLV, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | prop_desc), maxChannels, 0.0),
        levelCriteria()
    {
        levelCriteria.AddDouble(CRITERIA_ID_RLV, UTL_CRITERION_SCALAR, this);
    }

    //  void GetConstraints(double &min, double &max) const;
    void Write(const utl_IPinML& pins, const FloatM1D& value);

private:
    UTL_SERIALIZE_CRITERIA levelCriteria;
};

/*
void GX1_RLV::GetConstraints (double& min, double& max) const
{
        max = rlv_res[RESISTOR_LOAD_COUNT-1].rlv; // select last index of array
        min = 0;
}
*/

void GX1_RLV::Write (const utl_IPinML &pins, const FloatM1D &value)
{
    FloatM1D hwValue(pins.GetNumPins());

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter  valueIter(value, piter);
    utl_IRWFloatM1DIter hwValueIter(hwValue, piter);
    bool isFirstHwValueSet = false;
    bool isHwValueScalar = true;
    double firstHwValue;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();

        // Save the first range value or check for scalar;
        *hwValueIter = GX_DigitalHwAccess().getRlvRange(*valueIter);

        if (!isFirstHwValueSet)
        {
            firstHwValue = *hwValueIter;
            isFirstHwValueSet = true;
        }
        else if (firstHwValue != *hwValueIter)
            isHwValueScalar = false;
    }

    if (isHwValueScalar)
        hwValue = firstHwValue; // Set it to a scalar value if hwValue is the same for all pins.

    UTL_SERIALIZER serializer (pins, levelCriteria);
    serializer.SetDouble (CRITERIA_ID_RLV, hwValue);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    unsigned int data;
    for (iter.Begin(); !iter.End(); ++iter)
    {
        double rlv = iter.GetNewDoubleValue(CRITERIA_ID_RLV);
        Core::Register& reg = iter.GetRegister();
        reg.write(RLOAD_VAL, GX_DigitalHwAccess().convertRlvToBit(rlv));
    }
}


// *****************************************************************************
//      GX1_IOHR Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
class GX1_IOHR : public GX1_LEVEL
{
public:
    GX1_IOHR (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_IOHR, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_IOHR::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_IOHR::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}

// *****************************************************************************
//      GX1_IOLR Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************
class GX1_IOLR : public GX1_LEVEL
{
public:
    GX1_IOLR (int maxChannels, UTL_PROPERTY_DESCRIPTION prop_desc, double init = 0.0) :
        GX1_LEVEL(maxChannels, prop_desc, DIGITAL_PR_IOLR, init )
    {
        // Intentionally left blank
    }
private:
    virtual void HardwareWrite(Core::Register&, double);
    virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void GX1_IOLR::HardwareWrite(Core::Register& reg, double value)
{
    // Intentionally left blank
}

void GX1_IOLR::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
    result = UTL_VOID_VALUE;
}


// *****************************************************************************
// GX1_EXEC_LEVELS Property
// *****************************************************************************
class GX1_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    GX1_EXEC_LEVELS (int maxChannels) :
        UTL_PROPERTY_INT_PM1D(DIGITAL_PR_EXEC_LEVELS, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, -1)
    {
        // Intentionally left blank
    }
};

// Levels interpreter.
class GX1_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
    //friend class GX1_MCL_EXEC;
public:
    GX1_LVL_INTR() :
        UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_LVL_INTR, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank
    }
    virtual ~GX1_LVL_INTR()
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
private:
    void AddDigitalHWCell(UTLDigitalColumn &colObj);
};

void GX1_LVL_INTR::AddDigitalHWCell(UTLDigitalColumn &colObj)
{
    UTL::Expression pinExpr = colObj.GetPins();
    int hwType = GX1_DRIVER::GetHWTypeGX1() + UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT /* + UTL_MCL_THREAD_SAFE_BIT */;
    intptr_t driver_id = GX1_DRIVER::GetInstance()->GetDriverID();

    UTL::Expression valueExpr;

    valueExpr = colObj.GetVil();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VIL, driver_id, UTL::DIG_VIL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVih();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VIH, driver_id, UTL::DIG_VIH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVol();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VOL, driver_id, UTL::DIG_VOL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVoh();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VOH, driver_id, UTL::DIG_VOH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVref();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VREF, driver_id, UTL::DIG_VREF, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetRlv();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_RLV, driver_id, UTL::DIG_RLV, pinExpr, valueExpr, 0);
    }
    
    // Delay cell  of Level object is handled in UTLModelInterface.cpp 
    // UTL_ExecHwCell(): case EVp_DELAY;
        
    // Unsupported resources (Do not add.)
    // - DIG_IOH
    // - DIG_IOL
    // - DIG_VCH
    // - DIG_VCL
}

void GX1_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&) value;
    unsigned int id = levelsStruct.LevelsObjID;
    int col = levelsStruct.ColumnIndex;
    UTL::LEVELS_COL_TYPE type = levelsStruct.Type;

    if (type != UTL::DIGITAL_COLUMN) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Digital Column interpreter is invoked for non Digital Column");
        return;
    }
    UTLLevels utlLevels(id);
    UTLDigitalColumn colObj = utlLevels.GetDigitalColumn(col);
    AddDigitalHWCell(colObj);
}

class GX1_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_MCL_EXEC() :
        UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_MCL_EXEC, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank
    }

    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


void GX1_MCL_EXEC::Write(const utl_IPinML &ipins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &) value;

    switch (PARAMS_ENUM(mclStruct.Id)) {
    default:
        break;
    }
}

void GX1_DRIVER::InitializeLevels()
{
    propMgr = GetPropertyManager();
    modeCache = GXModesCache::instance();

    RegisterProperty (new GX1_VIH  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_VIL  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_VOH  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_VOL  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_IOH  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault
    RegisterProperty (new GX1_IOL  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault
    RegisterProperty (new GX1_VCH  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault
    RegisterProperty (new GX1_VCL  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault
    RegisterProperty (new GX1_VREF (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_RLV  (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */)));
    RegisterProperty (new GX1_IOHR (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault
    RegisterProperty (new GX1_IOLR (maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS /* | UTL_PROPERTY_THREAD_SAFE */))); //not supported, no fault

    RegisterProperty (new GX1_EXEC_LEVELS (maxChannels));
    RegisterProperty (new GX1_LVL_INTR());
    RegisterProperty (new GX1_MCL_EXEC());
}
