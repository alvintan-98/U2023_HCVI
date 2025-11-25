// *****************************************************************************
// pd3x_digital_levels.cpp
// This is the physical driver for the levels syntax of the PD3x digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/ThreadInfo.h" 
#include "testerbus/manager/TesterBusIf.h"
#include "UTL_ModelInterface.h"
#include "UTLDriverSupport.h"

#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "registers/PHX_PD3x.h"

#include "pd3x_digital.h"
#include "pd3x_digital_levels.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace LTXC::PD3x; // for RuntimeManager

static UTL_PROPERTY_MANAGER* propMgr(NULL);

namespace {

    template<class T>
    T makeValueWithUnit(const T& value, StringS unitS)
    {    
        T retValue(value);
        retValue.SetUnitsIfUndefined(unitS);
        return retValue;
    }
  
    FloatS makeValueWithUnit(double value, StringS unitS)
    {
        FloatS valueS(value);
        valueS.SetUnitsIfUndefined(unitS);
        return valueS;
    }

    // promote IOH or IOL to 10uA if the absolute value of IOH or IOL is less than 10uA
    // Mt. Event hardward issue: some channels may not turn on if the absolute value of ISINK or ISOURCE is less than 10uA
    inline double promoteIValue(double iValue)
    {
        double actualIValue(iValue);
        double const absIValue(fabs(iValue));
        if (absIValue < DEF_CURRENT) {
            if (iValue >= 0.0)
                actualIValue = DEF_CURRENT;
            else
                actualIValue = -DEF_CURRENT;
        }
        return actualIValue; 
    }
}

// *****************************************************************************
// PD3x_LEVEL Base class for PD3x level properties
// *****************************************************************************
class PD3x_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:


    PD3x_LEVEL( int maxChannels, UTL_PROPERTY_DESCRIPTION propDesc, DIGITAL_PR propId, double min, double max, double init, 
                unsigned int addr, unsigned int msk, double lsb ) :
                UTL_PROPERTY_FLOAT_PM1D( propId, 
                                         UTL_PROPERTY_DESCRIPTION( propDesc | 
                                                                   UTL_PROPERTY_WITHOUT_CACHE | 
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_THREAD_SAFE), 
                                         maxChannels, init ),
                PD3x_LevelCriteria(), minLimit(min), maxLimit(max),
                regAddr(addr), regMask(msk), regLsb(lsb), regLsbInv(1/lsb)
    {
    }

    PD3x_LEVEL( int maxChannels, UTL_PROPERTY_DESCRIPTION propDesc, DIGITAL_PR propId, double init,
                unsigned int addr, unsigned int msk, double lsb ) :
                UTL_PROPERTY_FLOAT_PM1D( propId, 
                                         UTL_PROPERTY_DESCRIPTION( propDesc | 
                                                                   UTL_PROPERTY_WITHOUT_CACHE | 
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_THREAD_SAFE), 
                                         maxChannels, init ),
                PD3x_LevelCriteria(), minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT),
                regAddr(addr), regMask(msk), regLsb(lsb), regLsbInv(1/lsb)
    {
    }

    virtual void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    virtual void GetConstraints(double &min, double &max) const;
    virtual void GetConstraints(int hw_type, double &min, double &max) const;

    virtual bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
    virtual void Write(const utl_IPinML& pins, const FloatM1D& value);
    virtual void Read(const utl_IPinML& pins, FloatM1D& value);

protected:
    const double minLimit;
    const double maxLimit;
    UTL_SERIALIZE_CRITERIA PD3x_LevelCriteria;

    // The common convert functions use the two's complement formulas
    virtual unsigned int ConvertDouble2Int(double val);
    virtual double ConvertHexToDouble(int ival);

    bool validateWithComplianceMode(
        const utl_IPinML& pins,
        const FloatM1D& value,
        DIGITAL_PR digitalProp,
        double vMax12p5V,
        double vMin12p5V,
        double vMax25V,
        double vMin25V,
        std::string errorMsg) const;

    unsigned int regAddr; 
    unsigned int regMask; 
    double regLsb;
    double regLsbInv; // for better performance during runtime as per suggestion from Henk
};

void PD3x_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    UTL::SITE site(UTL_SiteInfo::GetFirstActiveSite());
    GetConstraints(min[site][0], max[site][0]);
    min=min[site][0];
    max=max[site][0];    
}

void PD3x_LEVEL::GetConstraints(double &min, double &max) const
{
    min = minLimit;
    max = maxLimit;    
}

void PD3x_LEVEL::GetConstraints(int hw_type, double &min, double &max) const
{
    min = minLimit;
    max = maxLimit;    
}

bool PD3x_LEVEL::Validate(const utl_IPinML& pins,const FloatM1D& value) const
{
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value)) {
        return false;
    }
    return true;
}
unsigned int PD3x_LEVEL::ConvertDouble2Int(double val)
{
    unsigned int hwVal(round( fabs(val) * regLsbInv) );

    if (val < 0)
        hwVal = ~hwVal + 1;

    hwVal &= regMask;
    return hwVal;
}

double PD3x_LEVEL::ConvertHexToDouble(int ival)
{
    unsigned int const signedBit((~regMask >> 1) & regMask);
    bool neg(false);
    if (ival & signedBit) {
        ival = ~ival + 1;
        neg = true;
    }
    double fVal((ival & regMask) * regLsb);
    if (neg)
        fVal = -fVal;
    return fVal;
}

bool PD3x_LEVEL::validateWithComplianceMode(
        const utl_IPinML& pins,
        const FloatM1D& value,
        DIGITAL_PR digitalProp,
        double vMax12p5V,
        double vMin12p5V,
        double vMax25V,
        double vMin25V,
        std::string errorMsg) const
{
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    if (value.GetDataConfig() == SV_SCALAR_S && complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
        ComplianceMode const cpm(complianceModeM1D.GetScalarValue());
        double const val(value.GetScalarValue());
        double const max(cpm == COMPLIANCE_MODE_25V ? vMax25V : vMax12p5V);
        double const min(cpm == COMPLIANCE_MODE_25V ? vMin25V : vMin12p5V);
        if (val < min || val > max) {
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, errorMsg.c_str(),
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(digitalProp), makeValueWithUnit(val, "V"),
                "Min constraint", makeValueWithUnit(min, "V"),
                "Max constraint", makeValueWithUnit(max, "V"),
                __FILE__, __LINE__);
            return false;
        }
    } else {
        utl_IPinMLIter pinIter;
        utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinIter);
        utl_IRFloatM1DIter valItr(value, pinIter);
        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
            double const val(*valItr);
            double const max(*cpmItr == COMPLIANCE_MODE_25V ? vMax25V : vMax12p5V);
            double const min(*cpmItr == COMPLIANCE_MODE_25V ? vMin25V : vMin12p5V);
            if (val < min || val > max) {
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, errorMsg.c_str(),
                    *pinIter,
                    propMgr->GetPropertyName(digitalProp), makeValueWithUnit(val, "V"),
                    "Min constraint", makeValueWithUnit(min, "V"),
                    "Max constraint", makeValueWithUnit(max, "V"),
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}


void PD3x_LEVEL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    double levelValue;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    if (value.GetDataConfig() == SV_SCALAR_S) 
    {
        levelValue = value.GetScalarValue();        
        Core::Resource res = pins.GetFilteredTesterBusResource();        
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) 
        {
            reg.setResource(*segItr);
            reg.write(regAddr, ConvertDouble2Int(levelValue));
            
            Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
            if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
            hwc.usDelay() |= settlingTag.get();
        }
    } 
    else 
    {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter valueIter(value, pinIter);
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segIter);
            for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
            {
                reg.setResource(pinIter->GetTesterBusResourceItem());
                reg.write(regAddr, ConvertDouble2Int(*valueIter));
            }
            
            Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
            if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
            hwc.usDelay() |= settlingTag.get();
        }
    }
}

void PD3x_LEVEL::Read(const utl_IPinML& pins, FloatM1D& value)
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    std::map <int, unsigned> resultmap;
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
        
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            dmabuff.setResource(*rsrciter);
            dmabuff.postRead(regAddr, resultmap[rsrciter.getIterId()]);
        }

        Core::HWContext::ResourcePusher pushit(hwc, *segiter);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segiter);
        
        Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
        if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
        hwc.usDelay() |= settlingTag.get();
        hwc.usDelay().wait();
        
        dmabuff.doDma();
        dmabuff.clear();

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segiter);
        for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
        {
            const unsigned rawresult(resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()]);
            if (rawresult == UTL_VOID_VALUE)
                *valueIter = UTL_VOID_VALUE;
            else
                *valueIter = ConvertHexToDouble(rawresult);
        }
    }
}

// *****************************************************************************
//      Property: PD3x_IOH
//      Description: Set/Get the sink current levels for the load.
// *****************************************************************************
class PD3x_IOH : public PD3x_LEVEL
{
public:
    PD3x_IOH (int maxChannels, DIGITAL_PR propId, double init = -DEF_CURRENT) :
              PD3x_LEVEL( maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL), propId, 
                          IOH_MIN, IOH_MAX, init, 
                          PE_ISINK_REF, PE_ISINK_REF_VAL, PE_ISINK_REF_VAL_LSB )
    {
        // Intentionally left blank
    }

    // re-implement the convert functions to use the straight binary formulas
    unsigned int ConvertDouble2Int(double val);
    double ConvertHexToDouble(int ival);
};

unsigned int PD3x_IOH::ConvertDouble2Int(double val)
{
    return static_cast<unsigned int>(static_cast<int>(round( fabs(promoteIValue(val)) * regLsbInv)));
}

double PD3x_IOH::ConvertHexToDouble(int ival)
{
    return (-1 * ival * regLsb); // IOH uses ISINK and it is a negative polarity
}

// *****************************************************************************
//      Property: PD3x_IOL
//      Description: Set/Get the source current levels for the load.
// *****************************************************************************
class PD3x_IOL : public PD3x_LEVEL
{
public:
    PD3x_IOL (int maxChannels, DIGITAL_PR propId, double init = DEF_CURRENT) :
              PD3x_LEVEL( maxChannels, UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_NORMAL), propId, 
                          IOL_MIN, IOL_MAX, init, 
                          PE_ISOURCE_REF, PE_ISOURCE_REF_VAL, PE_ISOURCE_REF_VAL_LSB )
    {
        // Intentionally left blank
    }

     // re-implement the convert functions to use the straight binary formulas
    unsigned int ConvertDouble2Int(double val);
    double ConvertHexToDouble(int ival);
};

unsigned int PD3x_IOL::ConvertDouble2Int(double val)
{
    return static_cast<unsigned int>(static_cast<int>(round( fabs(promoteIValue(val)) * regLsbInv)));
}

double PD3x_IOL::ConvertHexToDouble(int ival)
{
    return (ival * regLsb);
}

// *****************************************************************************
//      Property: RLV
//      Description: Set/Get the resistive load.
// *****************************************************************************
class PD3x_RLV : public PD3x_LEVEL
{
public:
    PD3x_RLV (int maxChannels, DIGITAL_PR propId, double init = DEF_RLV) :
              PD3x_LEVEL( maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_NORMAL), propId, 
                          RLV_MIN, RLV_MAX, init, 
                          PE_RLOAD, PE_RLOAD_VAL, PE_RLOAD_VAL_WE )
    {
        // Intentionally left blank
    }

private:
    virtual unsigned int ConvertDouble2Int(double val);
    virtual double ConvertHexToDouble(int ival);

    static const int RESISTOR_LOAD_COUNT = 5;
    struct RlvRes
    {
        double rlv;
        unsigned int res_bits;
    };

    const RlvRes rlv_res[RESISTOR_LOAD_COUNT] = {
        {    50.0,   0x4},    
        {   350.0,   0x3},
        {  3000.0,   0x2},
        { 27000.0,   0x1},
        {252000.0,   0x0},
    };
};

unsigned int PD3x_RLV::ConvertDouble2Int(double val)
{
    for (int i(0); i < RESISTOR_LOAD_COUNT; ++i) {
        if (val <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
            return  (rlv_res[i].res_bits | PE_RLOAD_VAL_WE); // add VAL_WE bit
        }
    }
    return (rlv_res[RESISTOR_LOAD_COUNT-1].res_bits| PE_RLOAD_VAL_WE); // add VAL_WE bit
}

double PD3x_RLV::ConvertHexToDouble(int ival)
{
    for (int i(0); i < RESISTOR_LOAD_COUNT; ++i)  {
        if (ival == rlv_res[i].res_bits) {
            return  rlv_res[i].rlv;
        }
    }
    return rlv_res[RESISTOR_LOAD_COUNT-1].rlv;
}

// *****************************************************************************
//      Property: PD3x_VOH - Compliance Mode dependent
//      Description: Set/Get the comparator high levels.
// *****************************************************************************
class PD3x_VOH : public PD3x_LEVEL
{
public:
    PD3x_VOH (int maxChannels, DIGITAL_PR propId, double init = DEF_VOH) :
              PD3x_LEVEL( maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                          propId, 
                          VOH_MIN_MODE_12p5V, VOH_MAX_MODE_12p5V, init, 
                          PE_CMP_VOH_REF, PE_CMP_VOH_REF_VAL, PE_CMP_VOH_REF_VAL_LSB )
    {
        // Intentionally left blank
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;    
    bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
};

void PD3x_VOH::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{   
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    //std::cout << "PD3x_VOH::GetConstraints(), " << complianceModeM1D << std::endl;

    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinIter);
    utl_IRWFloatM1DIter minItr(min, pinIter);
    utl_IRWFloatM1DIter maxItr(max, pinIter);
    for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++) {
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            *minItr = VOH_MIN_MODE_25V;
            *maxItr = VOH_MAX_MODE_25V;
        } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
            *minItr = VOH_MIN_MODE_12p5V;
            *maxItr = VOH_MAX_MODE_12p5V;
        } else { // COMPLIANCE_MODE_INVALID
            *minItr = VOH_MIN_MODE_12p5V;
            *maxItr = VOH_MAX_MODE_12p5V;
        }
    }
}

bool PD3x_VOH::Validate(const utl_IPinML& pins,const FloatM1D& value) const
{
    return validateWithComplianceMode(
        pins,
        value,
        DIGITAL_PR_VOH,
        VOH_MAX_MODE_12p5V,
        VOH_MIN_MODE_12p5V,
        VOH_MAX_MODE_25V,
        VOH_MIN_MODE_25V,
        "VOH out of compliance limits");
}

// *****************************************************************************
//      Property: PD3x_VOL - Compliance Mode dependent
//      Description: Set/Get the comparator low levels.
// *****************************************************************************
class PD3x_VOL : public PD3x_LEVEL
{
public:
    PD3x_VOL (int maxChannels, DIGITAL_PR propId, double init = DEF_VOL) :
              PD3x_LEVEL( maxChannels, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                          propId, 
                          VOL_MIN_MODE_12p5V, VOL_MAX_MODE_12p5V, init, 
                          PE_CMP_VOL_REF, PE_CMP_VOL_REF_VAL, PE_CMP_VOL_REF_VAL_LSB )
    {
        // Intentionally left blank
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;    
    bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
};

void PD3x_VOL::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{   
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    //std::cout << "PD3x_VOL::GetConstraints(), " << complianceModeM1D << std::endl;

    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinIter);
    utl_IRWFloatM1DIter minItr(min, pinIter);
    utl_IRWFloatM1DIter maxItr(max, pinIter);
    for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++) {
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            *minItr = VOL_MIN_MODE_25V;
            *maxItr = VOL_MAX_MODE_25V;
        } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
            *minItr = VOL_MIN_MODE_12p5V;
            *maxItr = VOL_MAX_MODE_12p5V;
        } else { // COMPLIANCE_MODE_INVALID
            *minItr = VOL_MIN_MODE_12p5V;
            *maxItr = VOL_MAX_MODE_12p5V;
        }
    }
}

bool PD3x_VOL::Validate(const utl_IPinML& pins,const FloatM1D& value) const
{
    return validateWithComplianceMode(
        pins,
        value,
        DIGITAL_PR_VOL,
        VOL_MAX_MODE_12p5V,
        VOL_MIN_MODE_12p5V,
        VOL_MAX_MODE_25V,
        VOL_MIN_MODE_25V,
        "VOL out of compliance limits");
}

// *****************************************************************************
//      Property: VREF - Compliance Mode dependent
//      Description: Set/Get the reference voltage for the load.
// *****************************************************************************
class PD3x_VREF : public PD3x_LEVEL
{
public:
    PD3x_VREF (int maxChannels, DIGITAL_PR propId, double init = DEF_VREF) :
               PD3x_LEVEL( maxChannels, 
                           UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                           propId,
                           VREF_MIN_MODE_12p5V, VREF_MAX_MODE_12p5V, init, // default COMPLIANCE_MODE_12p5V
                           PE_VREF_REF, PE_VREF_REF_VAL, PE_VREF_REF_VAL_LSB )
    {
        // Intentionally left blank
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
};

void PD3x_VREF::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{   
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    //std::cout << "PD3x_VREF::GetConstraints(), " << complianceModeM1D << std::endl;

    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinIter);
    utl_IRWFloatM1DIter minItr(min, pinIter);
    utl_IRWFloatM1DIter maxItr(max, pinIter);
    for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++) {
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            *minItr = VREF_MIN_MODE_25V;
            *maxItr = VREF_MAX_MODE_25V;
        } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
            *minItr = VREF_MIN_MODE_12p5V;
            *maxItr = VREF_MAX_MODE_12p5V;
        } else { // COMPLIANCE_MODE_INVALID
            *minItr = VREF_MIN_MODE_12p5V;
            *maxItr = VREF_MAX_MODE_12p5V;
        }
    }
}

bool PD3x_VREF::Validate(const utl_IPinML& pins,const FloatM1D& value) const
{
    return validateWithComplianceMode(
        pins,
        value,
        DIGITAL_PR_VREF,
        VREF_MAX_MODE_12p5V,
        VREF_MIN_MODE_12p5V,
        VREF_MAX_MODE_25V,
        VREF_MIN_MODE_25V,
        "VREF out of compliance limits");
}

// *****************************************************************************
//      Property: IOHR/IOLR
//      Description: Get the source current range for the load.
// *****************************************************************************
class PD3x_IOH_IOL_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PD3x_IOH_IOL_RANGE ( int maxChannels, DIGITAL_PR propId, double init = IOH_IOL_RANGE ) :
                         UTL_PROPERTY_FLOAT_PM1D( propId, 
                                                  UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | 
                                                                            UTL_PROPERTY_WITHOUT_WRITE | 
                                                                            UTL_PROPERTY_WITHOUT_GLOBAL_SS ), 
                                                  maxChannels, init )

    {
        // Intentionally left blank
    }
};

// *****************************************************************************
//      Property: PD3x_LVL_INTR
//      Description: Levels interpreter.
// *****************************************************************************
class PD3x_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
    //friend class PD3x_MCL_EXEC;
public:
    PD3x_LVL_INTR (DIGITAL_PR propId) :
                   UTL_PROPERTY_STRUCT_PINML( propId, 
                                              UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | 
                                                                        UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                        UTL_PROPERTY_WITHOUT_CACHE | 
                                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS) )
    {
        // Intentionally left blank
    }
    virtual ~PD3x_LVL_INTR()
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);

private:
    void AddDigitalHWCell(UTLDigitalColumn &colObj);
};

void PD3x_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct((UTLLevelsStruct&) value);
    unsigned int id(levelsStruct.LevelsObjID);
    int col(levelsStruct.ColumnIndex);
    UTL::LEVELS_COL_TYPE type(levelsStruct.Type);

    if (type != UTL::DIGITAL_COLUMN) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Digital Column interpreter is invoked for non Digital Column");
        return;
    }
    UTLLevels utlLevels(id);
    UTLDigitalColumn colObj(utlLevels.GetDigitalColumn(col));
    AddDigitalHWCell(colObj);
}

void PD3x_LVL_INTR::AddDigitalHWCell(UTLDigitalColumn &colObj)
{
    UTL::Expression pinExpr(colObj.GetPins());
    int hwType(PD3x_DRIVER::GetHWTypePD3x() + UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT /* + UTL_MCL_THREAD_SAFE_BIT */);
    intptr_t driver_id(UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(PD3x_DRIVER::getDriverName())->GetDriverID());

    UTL::Expression valueExpr;

    valueExpr = colObj.GetIoh();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_IOH, driver_id, UTL::DIG_IOH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetIol();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_IOL, driver_id, UTL::DIG_IOL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetRlv();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_RLV, driver_id, UTL::DIG_RLV, pinExpr, valueExpr, 0);
    }

    // compliance mode dependent levels
    valueExpr = colObj.GetVoh();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VOH, driver_id, UTL::DIG_VOH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVol();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VOL, driver_id, UTL::DIG_VOL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVref();
    if (valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VREF, driver_id, UTL::DIG_VREF, pinExpr, valueExpr, 0);
    }
    
    // Delay cell  of Level object is handled in UTLModelInterface.cpp 
    // UTL_ExecHwCell(): case EVp_DELAY;
}

// *****************************************************************************
//      Property: PD3x_EXEC_LEVELS
//      Description: Dummy class, generic layer requires it
// *****************************************************************************
class PD3x_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    PD3x_EXEC_LEVELS (int maxChannels, DIGITAL_PR propId) :
        UTL_PROPERTY_INT_PM1D( propId, 
                               UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | 
                                                         UTL_PROPERTY_WITHOUT_WRITE | 
                                                         UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                         UTL_PROPERTY_WITHOUT_CACHE ), 
                               maxChannels, -1 )
    {
        // Intentionally left blank
    }
};

// *****************************************************************************
//      Property: PD3x_MCL_EXEC
// *****************************************************************************
class PD3x_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_MCL_EXEC(DIGITAL_PR propId) :
    UTL_PROPERTY_STRUCT_PINML(propId, 
                              UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | 
                                                       UTL_PROPERTY_WITHOUT_CACHE | 
                                                       UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank
    }

    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void PD3x_MCL_EXEC::Write(const utl_IPinML &ipins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct((UTLMCLCallbackDataStruct &) value);

    switch (PARAMS_ENUM(mclStruct.Id)) {
    default:
        break;
    }
}

// *****************************************************************************
// Class for level properties that are not supported by PD3x
// *****************************************************************************
class PD3x_LEVEL_NoSupport_NoFault : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    PD3x_LEVEL_NoSupport_NoFault( int maxChannels, DIGITAL_PR propId, double init = UTL_VOID_VALUE ) :
                                  UTL_PROPERTY_FLOAT_PM1D( propId, 
                                                           UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | 
                                                                                     UTL_PROPERTY_WITHOUT_WRITE | 
                                                                                     UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                                     UTL_PROPERTY_WITHOUT_CACHE ), 
                                                           maxChannels, init ),
                                  minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), 
                                  maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT)
    {
        // Intentionally left blank
    }

    void GetConstraints(double &min, double &max) const;

protected:
    const double minLimit;
    const double maxLimit;
};

void PD3x_LEVEL_NoSupport_NoFault::GetConstraints(double &min, double &max) const
{
    max = maxLimit;
    min = minLimit;
}

// *****************************************************************************
//      Property: PD3x_DRIVER
// *****************************************************************************
void PD3x_DRIVER::InitializeLevels()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new PD3x_LEVEL_NoSupport_NoFault  (_maxChannels, DIGITAL_PR_VIH));
    RegisterProperty (new PD3x_LEVEL_NoSupport_NoFault  (_maxChannels, DIGITAL_PR_VIL));
    RegisterProperty (new PD3x_LEVEL_NoSupport_NoFault  (_maxChannels, DIGITAL_PR_VCH));
    RegisterProperty (new PD3x_LEVEL_NoSupport_NoFault  (_maxChannels, DIGITAL_PR_VCL));
    RegisterProperty (new PD3x_LEVEL_NoSupport_NoFault  (_maxChannels, DIGITAL_PR_CLV));

    RegisterProperty (new PD3x_IOH_IOL_RANGE  (_maxChannels, DIGITAL_PR_IOHR));
    RegisterProperty (new PD3x_IOH_IOL_RANGE  (_maxChannels, DIGITAL_PR_IOLR));

    RegisterProperty (new PD3x_IOH   (_maxChannels, DIGITAL_PR_IOH));
    RegisterProperty (new PD3x_IOL   (_maxChannels, DIGITAL_PR_IOL));
    RegisterProperty (new PD3x_RLV   (_maxChannels, DIGITAL_PR_RLV));

    // compliance mode dependent levels
    RegisterProperty (new PD3x_VOH   (_maxChannels, DIGITAL_PR_VOH));
    RegisterProperty (new PD3x_VOL   (_maxChannels, DIGITAL_PR_VOL));
    RegisterProperty (new PD3x_VREF  (_maxChannels, DIGITAL_PR_VREF));

    RegisterProperty (new PD3x_LVL_INTR (DIGITAL_PR_LVL_INTR));
    RegisterProperty (new PD3x_EXEC_LEVELS (_maxChannels, DIGITAL_PR_EXEC_LEVELS));
    RegisterProperty (new PD3x_MCL_EXEC(DIGITAL_PR_MCL_EXEC));
}
