// *****************************************************************************
// dpin96_digital_levels.cpp
// This is the physical driver levels syntax of the DPIN96 digital.
// *****************************************************************************
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dpin96_digital.h"
#include "DPIN96.h"
#include "DMD_ModelSupport.h"
#include "UTL_ModelInterface.h"

//#define DP96_LEVELS_DEBUG

typedef unsigned int DMDsignalID;

static UTL_PROPERTY_MANAGER* propMgr;


namespace CSCDPIN96TypeUtil
{
    extern bool getIRangeFromRlv(const double rlv, double &irange);
}

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool NI, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    // FIX - no integrity check anymore
    //if (NI)
    //    ret |= UTL_PROPERTY_WITHOUT_INTEGRITY_CHECK;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}


// *****************************************************************************
// DPIN96_LEVEL Base class for DPIN96 level properties
// *****************************************************************************
class DPIN96_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
    public:
        enum LevelCriteriaId {
            CRITERIA_ID_LEVEL_VALUE
        };

        DPIN96_LEVEL(int maxChannels, DIGITAL_PR propId, double init = 0.0) :
            UTL_PROPERTY_FLOAT_PM1D(
                propId,
                UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), maxChannels, init),
                levelCriteria(),
                vrange(DPIN96_VRANGE_8V)
        {
            levelCriteria.AddDouble(CRITERIA_ID_LEVEL_VALUE, UTL_CRITERION_SCALAR);
        }

        void Read(const utl_IPinML& pins, FloatM1D& value);
        void Write(const utl_IPinML& pins, const FloatM1D& value);
        void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
        void GetConstraints(double &min, double &max) const;

    protected:
        virtual double HardwareRead(DMDsignalID) = 0;
        virtual void HardwareWrite(DMDsignalID, double) = 0;

    protected:
        UTL_SERIALIZE_CRITERIA levelCriteria;
        double vrange;
};

void DPIN96_LEVEL::Write(const utl_IPinML&pins, const FloatM1D& value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_LEVEL::Write" << endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();

    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        DIGITAL_PR propId = (DIGITAL_PR)GetID();

        // caching values to check vihvil minimum separation during pattern execution
        if (propId == DIGITAL_PR_VIL)
            DMD_Levels_Cache::Instance()->setVilCache(pins, value);
        
        if (propId == DIGITAL_PR_VIH)
            DMD_Levels_Cache::Instance()->setVihCache(pins, value);
    }

    UTL_SERIALIZER serializer (pins, levelCriteria);
    serializer.SetDouble (CRITERIA_ID_LEVEL_VALUE, value);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        double levelValue = iter.GetNewDoubleValue(CRITERIA_ID_LEVEL_VALUE);

        try
        {
            HardwareWrite(sigId, levelValue);
#ifdef DP96_LEVELS_DEBUG
            std::cout <<": Level " << GetName() << " = "  << value << std::endl;
#endif
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
    } // for (iter.Begin(); !iter.End(); ++iter)


}


void DPIN96_LEVEL::Read(const utl_IPinML& pins, FloatM1D& value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_LEVEL::Read" << endl;
#endif

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    // The HardwareRead will return the init value if the *instrument is NULL.

    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    {
        for (pinIter = pins.Begin(site); !pinIter.End(); ++pinIter)
        {
            DMDsignalID sigId(UTL_DMDGetSignalID(*pinIter));
            try
            {
                *valueIter = HardwareRead(sigId);
//#ifdef DP96_LEVELS_DEBUG
//				std::cout << "  site=SITE_" << site << " pinIndex=" << (*pinIter).GetPinIndex() << ": Property " << GetName() << " = "  << (*valueIter) << ": LoadMode " <<  (*loadModeIter) << "; Slot " << (*pinIter).GetBoardSlot() << "; Channel " << (*pinIter).GetBoardChannel()<< "; Pgid " << (*pinIter).GetPgid() << "; Resource " << (*pinIter).GetResource() << "; HW " << (*pinIter).GetHardwareType() << "; SigId " << sigId <<  std::endl;
//#endif
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinIter, FloatS(*valueIter))
        }
    }
}


void DPIN96_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_LEVEL::GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max)" << std::endl;
#endif
    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
    GetConstraints(min[site][0], max[site][0]);
}


void DPIN96_LEVEL::GetConstraints(double &min, double &max) const
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_LEVEL::GetConstraints(double &min, double &max)" << std::endl;
#endif
    if(vrange == DPIN96_VRANGE_4V)
    {
        max = DPIN96_VRANGE_4V_MAX;
        min = DPIN96_VRANGE_4V_MIN;
    }
    else if(vrange == DPIN96_VRANGE_8V)
    {
        //max = DPIN96_VRANGE_8V_PPMU_MAX;
        max = DPIN96_VRANGE_8V_DRCMP_MAX;
        min = DPIN96_VRANGE_8V_MIN;
    }
    else if(vrange == DPIN96_VRANGE_16V)
    {
        max = DPIN96_VRANGE_16V_MAX;
        min = DPIN96_VRANGE_16V_MIN;
    }
}


// *****************************************************************************
// Properties classes
// *****************************************************************************
// DPIN96_VIH Property

class DPIN96_VIH : public DPIN96_LEVEL
{
    public:
        DPIN96_VIH (int maxChannels, double init = 0.0) : DPIN96_LEVEL(maxChannels, DIGITAL_PR_VIH, init )
        {
        }
    private:
        virtual void HardwareWrite(DMDsignalID, double);
        virtual double HardwareRead(DMDsignalID );
};

void DPIN96_VIH::HardwareWrite(DMDsignalID sigId, double value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VIH::HardwareWrite" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    instrument->setVIH(sigId, vrange, value);
}

double DPIN96_VIH::HardwareRead(DMDsignalID sigId)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VIH::HardwareRead"<< std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return GetInitValue(); // resources not used (not created): nothing to do
    }
    double level; instrument->getVIH(sigId, level);

    return level;
}


// *****************************************************************************
// DPIN96_VIL Property
class DPIN96_VIL : public DPIN96_LEVEL
{
    public:
        DPIN96_VIL (int maxChannels, double init = 0.0) : DPIN96_LEVEL(maxChannels, DIGITAL_PR_VIL, init )
        {
        }
    private:
        virtual void HardwareWrite(DMDsignalID, double);
        virtual double HardwareRead(DMDsignalID );
};

void DPIN96_VIL::HardwareWrite(DMDsignalID sigId, double value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "SigId DPIN96_VIL::HardwareWrite= " << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    instrument->setVIL(sigId, vrange, value);
}

double DPIN96_VIL::HardwareRead(DMDsignalID sigId)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VIL::HardwareRead"<< std::endl;
#endif

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return GetInitValue(); // resources not used (not created): nothing to do
    }
    double level; instrument->getVIL(sigId, level);

    return level;
}



// *****************************************************************************
// DPIN96_VOH Property
class DPIN96_VOH : public DPIN96_LEVEL
{
    public:
        DPIN96_VOH (int maxChannels, double init = 0.5) : DPIN96_LEVEL(maxChannels, DIGITAL_PR_VOH, init )
        {
        }
    private:
        virtual void HardwareWrite(DMDsignalID, double);
        virtual double HardwareRead(DMDsignalID );
};

void DPIN96_VOH::HardwareWrite(DMDsignalID sigId, double value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VOH::HardwareWrite " << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    instrument->setVOH(sigId, vrange, value);
}

double DPIN96_VOH::HardwareRead(DMDsignalID sigId)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VOH::HardwareRead"<< std::endl;
#endif

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return GetInitValue(); // resources not used (not created): nothing to do
    }
    double level; instrument->getVOH(sigId, level);

    return level;
}


// *****************************************************************************
// DPIN96_VOL Property
// *****************************************************************************
class DPIN96_VOL : public DPIN96_LEVEL
{
    public:
        DPIN96_VOL (int maxChannels, double init = -0.5) : DPIN96_LEVEL(maxChannels, DIGITAL_PR_VOL, init )
        {
        }
    private:
        virtual void HardwareWrite(DMDsignalID, double);
        virtual double HardwareRead(DMDsignalID );
};

void DPIN96_VOL::HardwareWrite(DMDsignalID sigId, double value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VOL::HardwareWrite " << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    instrument->setVOL(sigId, vrange, value);
}



double DPIN96_VOL::HardwareRead(DMDsignalID sigId)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VOL::HardwareRead"<< std::endl;
#endif

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return GetInitValue(); // resources not used (not created): nothing to do
    }
    double level; instrument->getVOL(sigId, level);

    return level;
}

// *****************************************************************************
// DPIN96_VCH Property
//
// Shouldn't write in hardware or in Cache
// SetVch shouldn't generate any error ever
// GetVch should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_VCH : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_VCH(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_VCH,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }
    void GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_VCH::GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_VCH::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_VCH::Read (const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// *****************************************************************************
// DPIN96_VCL Property
//
// Shouldn't write in hardware or in Cache
// SetVcl shouldn't generate any error ever
// GetVcl should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_VCL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_VCL(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_VCL,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
						  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }
    void GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_VCL::GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_VCL::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_VCL::Read (const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// *****************************************************************************
// DPIN96_VREF Property
// *****************************************************************************
class DPIN96_VREF : public UTL_PROPERTY_FLOAT_PM1D
{
public:


    enum LevelCriteriaId {
        CRITERIA_ID_VREF,
        CRITERIA_ID_LOAD_MODE
    };

    DPIN96_VREF (int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D (DIGITAL_PR_VREF,
                        UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        0.0),
                        levelCriteria(),
                        prLoadMode(),
                        vrange(DPIN96_VRANGE_8V)
    {
    }
    void GetConstraints (int hwtype, double& min, double& max) const;
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);

private:
    void InitSerializer()
    {
        if (prLoadMode == NULL)
        {
            UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_LOADMODE, DPIN96_DRIVER::Get_DD1096_32_HWType());
            prLoadMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *)digDriver->GetProperty(DIGITAL_PR_LOADMODE);
            levelCriteria.AddDouble(CRITERIA_ID_VREF, UTL_CRITERION_SCALAR, this);
            levelCriteria.AddInt(CRITERIA_ID_LOAD_MODE, UTL_CRITERION_SCALAR, prLoadMode);
        }
    }

private:
    UTL_SERIALIZE_CRITERIA levelCriteria;
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prLoadMode;
    double vrange;
};


void DPIN96_VREF::GetConstraints (int hwtype, double& min, double& max) const
{
    min = DPIN96_VRANGE_16V_MIN; // VREF is used to control VTT and RLOAD; the greater constraint is used
    max = DPIN96_VRANGE_16V_MAX;
}


void DPIN96_VREF::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter minIter (min, pinIter);
    utl_IRWFloatM1DIter maxIter (max, pinIter);

    DigitalLoadModeM1D loadModes (pins.GetNumPins());
    propMgr->GetProperty (DIGITAL_PR_LOADMODE, pins, loadModes);

    utl_IREnumM1DIter loadModeIter (loadModes, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        if (*loadModeIter == DIGITAL_LD_MODE_RLOAD)
        {
            *minIter = DPIN96_VRANGE_16V_MIN;
            *maxIter = DPIN96_VRANGE_16V_MAX;
        }
        else
        {
            // DPIN96_VRANGE_8V only supported range by this driver
            *minIter = DPIN96_VRANGE_8V_MIN;
            *maxIter = DPIN96_VRANGE_8V_DRCMP_MAX;
        }
    }
}


void DPIN96_VREF::Write (const utl_IPinML& pins, const FloatM1D& value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_VREF::Write" << endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    InitSerializer();

    bool uses_rload = false;

    UTL_SERIALIZER serializer (pins, levelCriteria);
    serializer.SetDouble (CRITERIA_ID_VREF, value);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        double vref = iter.GetNewDoubleValue(CRITERIA_ID_VREF);
        DIGITAL_LOAD_MODE loadModeValue = static_cast<DIGITAL_LOAD_MODE>(iter.GetOldIntValue(CRITERIA_ID_LOAD_MODE));

        try
        {
            if ( loadModeValue == DIGITAL_LD_MODE_RLOAD)
                uses_rload = true;
            else
            {
                if (instrument != NULL)
                    instrument->setVIHH (sigId, vrange, vref);
#ifdef DP96_LEVELS_DEBUG
                std::cout << "__Value: " << GetName() << " = " << vref << std::endl;
#endif
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
    } // for (iter.Begin(); !iter.End(); ++iter)

    if (uses_rload == true)
    {
        // Call the VI driver to deal with setting VREF for pins in RLOAD mode
        UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
        UTL_PROPERTY_MANAGER::StuffContext stuffer
            (VIPropMan, VI_PR_DIGITAL_LOAD_VREF, DPIN96_DRIVER::Get_DD1096_32_HWType());
#ifdef DP96_LEVELS_DEBUG
        std::cout << "{" << std::endl;
#endif
        VIPropMan->WriteProperty(VI_PR_DIGITAL_LOAD_VREF, pins, value);
#ifdef DP96_LEVELS_DEBUG
        std::cout << "}" << std::endl;
#endif
    }
}


// *****************************************************************************
// DPIN96_RLV Property
// *****************************************************************************

class DPIN96_RLV : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    enum LevelCriteriaId {
        CRITERIA_ID_RLV,
        CRITERIA_ID_LOAD_MODE
    };

    DPIN96_RLV (int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D (DIGITAL_PR_RLV,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        0.0),
                        levelCriteria(),
                        prViForceIRange(NULL),
                        prViMeasureIRange(NULL)
    {
    }

    void GetConstraints (double &min, double &max) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);
private:
    void InitCriteria()
    {
        if (prViForceIRange == NULL)
        {
            UTL_PROPERTY_MANAGER *VIPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
            UTL_DRIVER *VIDriver = VIPropMgr->GetDriver(VI_PR_IFORCE_RANGE, DPIN96_DRIVER::Get_DD1096_32_HWType());

            UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prViLoadMode =
                            (UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *)VIDriver->GetProperty(VI_PR_DIGITAL_LOAD_MODE);

            prViForceIRange = (UTL_PROPERTY_FLOAT_PM1D *) VIDriver->GetProperty(VI_PR_IFORCE_RANGE);
            prViMeasureIRange = (UTL_PROPERTY_FLOAT_PM1D *) VIDriver->GetProperty(VI_PR_MEASURE_IRANGE);

            levelCriteria.AddDouble(CRITERIA_ID_RLV, UTL_CRITERION_SCALAR, this);
            levelCriteria.AddInt(CRITERIA_ID_LOAD_MODE, UTL_CRITERION_SCALAR, prViLoadMode);
        }
    }

        double GetRLVRange (const double rlv) const;

private:
        UTL_SERIALIZE_CRITERIA levelCriteria;
        UTL_PROPERTY_FLOAT_PM1D *prViForceIRange;
        UTL_PROPERTY_FLOAT_PM1D *prViMeasureIRange;
};



void DPIN96_RLV::GetConstraints (double& min, double& max) const
{
    max = 500050.0;
    min = 0;
}

// return internal resistance which is used in CSCInstrumentManager, which
// does not include SV Switch 50 ohm.
// The output userValue is the actual resistance.
double DPIN96_RLV::GetRLVRange(const double rvalue) const
{
    // SV Switch resistance 50 Ohm
    if (rvalue <=     81.25 + std::numeric_limits<double>::epsilon())  {
        return      81.25;
    }
    else if (rvalue <=    175.00 + std::numeric_limits<double>::epsilon())  {
        return     175.00;
    }
    else if (rvalue <=    550.00 + std::numeric_limits<double>::epsilon())  {
        return     550.00;
    }
    else if (rvalue <=   2000.00 + std::numeric_limits<double>::epsilon())  {
        return    2000.00;
    }
    else if (rvalue <=   7860.00 + std::numeric_limits<double>::epsilon())  {
        return    7860.00;
    }
    else if (rvalue <=  31300.00 + std::numeric_limits<double>::epsilon())  {
        return   31300.00;
    }
    else if (rvalue <= 125050.00 + std::numeric_limits<double>::epsilon())  {
        return  125050.00;
    }
    else if (rvalue <= 500050.00 + std::numeric_limits<double>::epsilon())  {
        return  500050.00;
    }
    return rvalue;
}


void DPIN96_RLV::Write (const utl_IPinML &pins, const FloatM1D &value)
{
#ifdef DP96_LEVELS_DEBUG
    std::cout << "DPIN96_RLV::Write" << endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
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
        *hwValueIter = GetRLVRange(*valueIter);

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

    InitCriteria();
    UTL_SERIALIZER serializer (pins, levelCriteria);
    serializer.SetDouble (CRITERIA_ID_RLV, hwValue);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        double rlv = iter.GetNewDoubleValue(CRITERIA_ID_RLV);
        DIGITAL_LOAD_MODE loadMode = static_cast<DIGITAL_LOAD_MODE>(iter.GetOldIntValue(CRITERIA_ID_LOAD_MODE));

        try
        {
            if (loadMode == DIGITAL_LD_MODE_RLOAD)
            {
                if (instrument != NULL)
                    instrument->setResistiveLoad (sigId, rlv);
                double irange;
                bool status = CSCDPIN96TypeUtil::getIRangeFromRlv(rlv, irange);
#ifdef DP96_LEVELS_DEBUG
                std::cout << ": Level " << GetName() << " = " << rlv << " Ohm" << std::endl;
                std::cout << "__PPMU:  Irange       = " << irange << "A" << endl;
#endif
                if (status)
                {
                    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                    {
                        utl_IPinML ipins(iter.GetIPinML());
                        for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
                        {
                            int instance = (*piter).GetInstance();
                            prViForceIRange->SetCache(instance, irange);
                            prViMeasureIRange->SetCache(instance, irange);
                        }
                    }
                    else
                    {
                        int instance = iter.GetPinSRec().GetInstance();
                        prViForceIRange->SetCache(instance, irange);
                        prViMeasureIRange->SetCache(instance, irange);
                    }
                }
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
    } // for (iter.Begin(); !iter.End(); ++iter)


}


// *****************************************************************************
// DPIN96_IOH Property
//
// Shouldn't write in hardware or in Cache
// SetIoh shouldn't generate any error ever
// GetIoh should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_IOH : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_IOH(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_IOH,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }
    void GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_IOH::GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOH::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOH::Read(const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}

// *****************************************************************************
// DPIN96_IOHR Property
//
// Shouldn't write in hardware or in Cache
// SetIohRange shouldn't generate any error ever
// GetIohRange should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_IOHR : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_IOHR(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_IOHR,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }
    void GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_IOHR::GetConstraints(const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOHR::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}
void DPIN96_IOHR::Read(const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// *****************************************************************************
// DPIN96_IOL Property
//
// Shouldn't write in hardware or in Cache
// SetIol shouldn't generate any error ever
// GetIol should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_IOL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_IOL(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_IOL,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
						  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }
    void GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_IOL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOL::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOL::Read(const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// *****************************************************************************
// DPIN96_IOLR Property
//
// Shouldn't write in hardware or in Cache
// SetIolRange shouldn't generate any error ever
// GetIolRange should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class DPIN96_IOLR : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DPIN96_IOLR(int maxChannels) : UTL_PROPERTY_FLOAT_PM1D(
                        DIGITAL_PR_IOLR,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE     |
                                                  UTL_PROPERTY_WITHOUT_WRITE     |
                                                  UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                        maxChannels,
                        UTL_VOID_VALUE)
    {
    }

    void GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML&, FloatM1D& value);
};

void DPIN96_IOLR::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOLR::GetConstraints(double &min, double &max) const
{
    min = -static_cast<double>(UTL_VOID_VALUE);
    max = UTL_VOID_VALUE;
}

void DPIN96_IOLR::Read (const utl_IPinML&, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// *****************************************************************************
// DPIN96_EXEC_LEVELS Property
//
// Place holder to keep DIGITAL_PR_EXEC_LEVEL property calls from generating exceptions.
// Write functions have been disabled and are not used for DPIN96. Unlike FX Series instruments,
// the writes are performed in the individual resource properties.
//
// *****************************************************************************
class DPIN96_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    enum LevelCriteriaId {
        CRITERIA_ID_LEVEL_VALUE,
        CRITERIA_ID_LOAD_MODE
    };

        DPIN96_EXEC_LEVELS (int maxChannels) : UTL_PROPERTY_INT_PM1D(
                        DIGITAL_PR_EXEC_LEVELS,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        -1) , vrange(DPIN96_VRANGE_8V)
    {
    }

private:
        double vrange;
};


// Levels interpreter.
class DPIN96_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    DPIN96_LVL_INTR ():UTL_PROPERTY_STRUCT_PINML(
                    UTL::DIGITAL_PR_LVL_INTR,
                    GetUsageFlags(false, true, false, false, false, false)
    ) { }
    virtual ~DPIN96_LVL_INTR() {}
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
private:
    void AddDigitalHWCell(UTLDigitalColumn &colObj);
};

void
DPIN96_LVL_INTR::AddDigitalHWCell(UTLDigitalColumn &colObj)
{
    UTL::Expression pinExpr = colObj.GetPins();
    int hwType = DPIN96_DRIVER::Get_DD1096_32_HWType() +
    			 UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT;
    DPIN96_DRIVER* driver = DPIN96_DRIVER::GetInstance();
    intptr_t driver_id = driver->GetDriverID();
    intptr_t type_driver_id = driver->GetTypeDriverInstance()->GetDriverID();

    UTL::Expression valueExpr;

    valueExpr = colObj.GetVil();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_DT_MCL_EXEC, type_driver_id, UTL::DIG_VIL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVih();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_DT_MCL_EXEC, type_driver_id, UTL::DIG_VIH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVol();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_DT_MCL_EXEC, type_driver_id, UTL::DIG_VOL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVoh();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_DT_MCL_EXEC, type_driver_id, UTL::DIG_VOH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVref();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_VREF, driver_id, UTL::DIG_VREF, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetRlv();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, UTL::DIGITAL_PR_RLV, driver_id, UTL::DIG_RLV, pinExpr, valueExpr, 0);
    }
    
    // Delay cell of Level object is handled in UTLModelInterface.cpp 
    // UTL_ExecHwCell(): case EVp_DELAY;

    // Unsupported resources (Do not add.)
    // - DIG_IOH
    // - DIG_IOL
    // - DIG_VCH
    // - DIG_VCL
}

void
DPIN96_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&)value;
    unsigned int id = levelsStruct.LevelsObjID;
    int col = levelsStruct.ColumnIndex;
    UTL::LEVELS_COL_TYPE type = levelsStruct.Type;

    if ( type != UTL::DIGITAL_COLUMN) {
        // report error.
        return;
    }
    UTLLevels utlLevels(id);
    UTLDigitalColumn colObj = utlLevels.GetDigitalColumn(col);
    AddDigitalHWCell(colObj);
}

void DPIN96_DRIVER::InitializeLevels()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new DPIN96_VIH (maxChannels));
    RegisterProperty (new DPIN96_VIL (maxChannels));
    RegisterProperty (new DPIN96_VOH (maxChannels));
    RegisterProperty (new DPIN96_VOL (maxChannels));
    RegisterProperty (new DPIN96_VCL (maxChannels));
    RegisterProperty (new DPIN96_VCH (maxChannels));
    RegisterProperty (new DPIN96_VREF (maxChannels));
    RegisterProperty (new DPIN96_RLV (maxChannels));
    RegisterProperty (new DPIN96_IOH (maxChannels));
    RegisterProperty (new DPIN96_IOHR (maxChannels));
    RegisterProperty (new DPIN96_IOL (maxChannels));
    RegisterProperty (new DPIN96_IOLR (maxChannels));

    RegisterProperty (new DPIN96_EXEC_LEVELS (maxChannels));
    RegisterProperty (new DPIN96_LVL_INTR());
}
