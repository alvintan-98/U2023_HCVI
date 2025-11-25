#include "UTLDMDHelpers.h" // including UnisonDriver.h #include "dpin96_digital.h"
#include <DPIN96.h>
#include "dpin96_digital.h"
#include <Profiler/Region_Timer.hxx>

using namespace std;

//#define DP96_PM_DEBUG

typedef unsigned int DMDsignalID;
static UTL_PROPERTY_MANAGER* propMgr;
UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> * PRLoadMode;


#ifdef DP96_PM_DEBUG
// *****************************************************************************
//
// Get Pin Names given and Serialization Iterator.
//
// *****************************************************************************
static const string DMD_GetPinNames(UTL_SERIALIZER_DMD_ITER& iter)
{
    ostringstream pinNames;
    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
    {
        pinNames << "{ ";
        int idx = 0;

        utl_IPinML ipins(iter.GetIPinML());
        for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++, idx++)
        {
            if (idx > 0)
                pinNames << ", ";

                pinNames << (*piter).GetPinName();
        }
        pinNames << " }";
    }
    else
        pinNames << "{ " << iter.GetPinSRec().GetPinName() << " }";

    return pinNames.str();
}
#endif

// *****************************************************************************
// DPIN96_DRVMOVE Property
// *****************************************************************************
class DPIN96_DRVMODE : public DPIN96_DRVMODE_PROPERTY_ENUM_PM1D
{
    public:
        enum ModeCriteriaId {
            CRITERIA_ID_DRV_MODE,
            CRITERIA_ID_DCL_PATH
        };

        DPIN96_DRVMODE (int maxChannels, DIGITAL_DRV_MODE drvMode = DIGITAL_DRV_MODE_OFF)
        : DPIN96_DRVMODE_PROPERTY_ENUM_PM1D(UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), maxChannels, drvMode),
          modeCriteria()
        {
            AddConstraint(DIGITAL_DRV_MODE_PATTERN);
            AddConstraint(DIGITAL_DRV_MODE_LOW);
            AddConstraint(DIGITAL_DRV_MODE_HIGH);
            AddConstraint(DIGITAL_DRV_MODE_OFF);
            AddConstraint(DIGITAL_DRV_MODE_ON);

            //UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
            UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, DPIN96_DRIVER::Get_DD1096_32_HWType() );
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *prDclPath =
                            static_cast<UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *>(digDriver->GetProperty(DIGITAL_PR_DCL_PATH));

            modeCriteria.AddInt(CRITERIA_ID_DRV_MODE, UTL_CRITERION_SCALAR, this);
            modeCriteria.AddInt(CRITERIA_ID_DCL_PATH, UTL_CRITERION_SCALAR, prDclPath);
        }

        void HardwareWrite(csc::SignalID sigId, DIGITAL_DRV_MODE drvMode);
        void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
        void Read(const utl_IPinML& pins, DigitalDrvModeM1D& value);

    private:
        UTL_SERIALIZE_CRITERIA modeCriteria;
};

void DPIN96_DRVMODE::HardwareWrite(csc::SignalID sigId, DIGITAL_DRV_MODE drvMode)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_DRVMODE::HardwareWrite" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }

    switch(drvMode)
    {
    case DIGITAL_DRV_MODE_PATTERN:
        instrument->setForcePattern(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_PATTERN" << std::endl;
#endif
        break;
    case DIGITAL_DRV_MODE_LOW:
        instrument->setForceLo(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_LOW" << std::endl;
#endif
        break;
    case DIGITAL_DRV_MODE_HIGH:
        instrument->setForceHi(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_HIGH" << std::endl;
#endif
        break;
    case DIGITAL_DRV_MODE_ON:
        instrument->setForcePattern(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_PATTERN" << std::endl;
#endif
        instrument->driverEnable(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_ON" << std::endl;
#endif
        break;
    case DIGITAL_DRV_MODE_OFF:
        instrument->driverDisable(sigId);
#ifdef DP96_PM_DEBUG
        std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_DRV_MODE_OFF" << std::endl;
#endif
        break;
    default:
        break;
    }
}

void DPIN96_DRVMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_DRVMODE::Write" << std::endl;
#endif
    Region_Timer rt ("DPIN96_DRVMODE::Write site loop", __FILE__, __LINE__, 0);

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    UTL_SERIALIZER serializer (pins, modeCriteria);
    serializer.SetInt(CRITERIA_ID_DRV_MODE, value);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        DIGITAL_DRV_MODE drvMode = static_cast<DIGITAL_DRV_MODE>(iter.GetNewIntValue(CRITERIA_ID_DRV_MODE));
        CONNECT_STATE connectState = static_cast<CONNECT_STATE>(iter.GetOldIntValue(CRITERIA_ID_DCL_PATH));

        if (connectState == CONNECT_ON)
        {
            // No redundancy check is made for this driver. This is because the way this driver is
            // called by the CONNECT driver (DPIN96_DCL).

            try
            {
#ifdef DP96_PM_DEBUG
                std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
#endif
                HardwareWrite(sigId, drvMode);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
        }
    } // for (iter.Begin(); !iter.End(); ++iter)
}

void DPIN96_DRVMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_DRVMODE::Read" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        value = GetInitValue();
        return; // resources not used (not created): nothing to do
    }

    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    {
        for (pinIter = pins.Begin(site); !pinIter.End(); ++pinIter)
        {
            csc::SignalID sigId(UTL_DMDGetSignalID(*pinIter));
            try {
                CSC::DMD::CSCVForceMode state;
                instrument->getForce(sigId, state);

                switch(state)
                {

                    case CSC::DMD::FORCE_HI:
                        *valueIter = DIGITAL_DRV_MODE_HIGH;

                        break;
                    case CSC::DMD::FORCE_LO:
                        *valueIter = DIGITAL_DRV_MODE_LOW;
                        break;
                    case CSC::DMD::FORCE_PATTERN:
                        *valueIter = DIGITAL_DRV_MODE_PATTERN;
                        break;
                    case CSC::DMD::FORCE_OFF:  // VIHH
                        *valueIter = DIGITAL_DRV_MODE_OFF;
                        break;
                        // this mode are present in Diamond but are not being maped to UTL drive modes
                        // temporarily map to load off
                    case CSC::DMD::FORCE_MIXED:
                    case CSC::DMD::FORCE_HOLD:
                    case CSC::DMD::UNKNOWN_VFORCEMODE:
                    default:
                        *valueIter = DIGITAL_DRV_MODE_OFF;
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinIter, DigitalDrvModeS(*valueIter))
        }
    }
}



// *****************************************************************************
// DPIN96_CMPMOVE Property
// *****************************************************************************
class DPIN96_CMPMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:

    enum ModeCriteriaId {
        CRITERIA_ID_CMP_MODE
    };

    DPIN96_CMPMODE (int maxChannels, DIGITAL_CMP_MODE cmpMode = DIGITAL_CMP_MODE_MASK)
    : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>(
                    DIGITAL_PR_CMPMODE,
                    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                    maxChannels,
                    cmpMode),
                    modeCriteria()
    {
        AddConstraint(DIGITAL_CMP_MODE_PATTERN);
        AddConstraint(DIGITAL_CMP_MODE_MASK);
        modeCriteria.AddInt(CRITERIA_ID_CMP_MODE, UTL_CRITERION_SCALAR, NULL);
    }

    void Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalCmpModeM1D& value);

private:
    UTL_SERIALIZE_CRITERIA modeCriteria;
};


void DPIN96_CMPMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_CMPMODE::Write" << std::endl;
#endif
    Region_Timer rt ("DPIN96_CMPMODE::Write site loop", __FILE__, __LINE__, 0);

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    UTL_SERIALIZER serializer (pins, modeCriteria);
    serializer.SetInt(CRITERIA_ID_CMP_MODE, value);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        DIGITAL_CMP_MODE cmpMode = static_cast<DIGITAL_CMP_MODE>(iter.GetNewIntValue(CRITERIA_ID_CMP_MODE));

        // No redundancy check is made for this driver. This is because the way this driver is
        // called by the CONNECT driver (DPIN96_DCL).

        try
        {
            switch(cmpMode)
            {
                case DIGITAL_CMP_MODE_PATTERN:
                    instrument->enableComparator(sigId);
#ifdef DP96_PM_DEBUG
                    std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_CMP_MODE_PATTERN" << std::endl;
#endif
                    break;
                case DIGITAL_CMP_MODE_MASK:
                    instrument->disableComparator(sigId);
#ifdef DP96_PM_DEBUG
                    std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_CMP_MODE_MASK" << std::endl;
#endif
                    break;
                    //ignore modes that are not supported by Diamond
                case DIGITAL_CMP_MODE_ACTIVE:
                case DIGITAL_CMP_MODE_FLOAT:
                default:
                    break;
            }

        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
    } // for (iter.Begin(); !iter.End(); ++iter)
}

void DPIN96_CMPMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_CMPMODE::Read" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        value = GetInitValue();
        return; // resources not used (not created): nothing to do
    }

    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    {
        for (pinIter = pins.Begin(site); !pinIter.End(); ++pinIter)
        {
            csc::SignalID sigId(UTL_DMDGetSignalID(*pinIter));
            try {

                CSC::DMD::CSCCmpStatus status =	instrument->getComparatorStatus(sigId);

                if(status ==  CSC::DMD::CMP_ENABLE)
                    *valueIter = DIGITAL_CMP_MODE_PATTERN;
                else//(status ==  CSC::DMD::CMP_ENABLE)
                    *valueIter = DIGITAL_CMP_MODE_MASK;
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinIter, DigitalCmpModeS(*valueIter))
        }
    }
}


// *****************************************************************************
// DPIN96_LOADMOVE Property
// *****************************************************************************
class DPIN96_LOADMODE : public DPIN96_LOADMODE_PROPERTY_ENUM_PM1D
{
public:

    enum ModeCriteriaId {
        CRITERIA_ID_LOAD_MODE,
        CRITERIA_ID_DCL_PATH
    };

    DPIN96_LOADMODE (int maxChannels, DIGITAL_LOAD_MODE loadMode = DIGITAL_LD_MODE_OFF) :
        DPIN96_LOADMODE_PROPERTY_ENUM_PM1D(UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        loadMode),
                        modeCriteria(),
                        prViLoadMode()
    {
        AddConstraint(DIGITAL_LD_MODE_OFF);
        AddConstraint(DIGITAL_LD_MODE_VTT);
        AddConstraint(DIGITAL_LD_MODE_RLOAD);
    }

    void HardwareWrite(csc::SignalID sigId, DIGITAL_LOAD_MODE loadMode);
    void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);

private:
    void InitSerializer()
    {
        if (prViLoadMode == NULL)
        {
            UTL_PROPERTY_MANAGER *VIPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
            UTL_DRIVER *viLoadDriver = VIPropMgr->GetDriver(VI_PR_DIGITAL_LOAD_MODE, DPIN96_DRIVER::Get_DD1096_32_HWType() );
            prViLoadMode = static_cast<UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *>(viLoadDriver->GetProperty(VI_PR_DIGITAL_LOAD_MODE));

            UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DCL_PATH, DPIN96_DRIVER::Get_DD1096_32_HWType() );
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *prDclPath =
                            static_cast<UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *>(digDriver->GetProperty(DIGITAL_PR_DCL_PATH));

            modeCriteria.AddInt(CRITERIA_ID_LOAD_MODE, UTL_CRITERION_SCALAR, this);
            modeCriteria.AddInt(CRITERIA_ID_DCL_PATH, UTL_CRITERION_SCALAR, prDclPath);
        }
    }

private:
    UTL_SERIALIZE_CRITERIA modeCriteria;
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prViLoadMode;
};

void DPIN96_LOADMODE::HardwareWrite(csc::SignalID sigId, DIGITAL_LOAD_MODE loadMode)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_LOADMODE::HardwareWrite" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }

    switch(loadMode)
    {
        case DIGITAL_LD_MODE_VTT:
            instrument->setDriveModeVIHH(sigId);
#ifdef DP96_PM_DEBUG
            std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_LD_MODE_VTT" << std::endl;
#endif
            break;
        case DIGITAL_LD_MODE_OFF:
            instrument->setDriveModeHiZ(sigId);
#ifdef DP96_PM_DEBUG
            std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_LD_MODE_OFF" << std::endl;
#endif
            break;
        case DIGITAL_LD_MODE_RLOAD:
#ifdef DP96_PM_DEBUG
            std::cout << "__Mode: " << GetName() << " = " << "DIGITAL_LD_MODE_RLOAD" << std::endl;
#endif
            break; // this case is handled by the VI property VI_PR_DIGITAL_LOAD_MODE
        default:
            break;
    }
}

void DPIN96_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
#ifdef DP96_PM_DEBUG
    std::cout << "DPIN96_:LOADMODE::Write" << std::endl;
#endif
    bool loadModeChanged = false;

    {
        Region_Timer rt ("DPIN96_LOADMODE::Write site loop", __FILE__, __LINE__, 0);
        CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();

        InitSerializer();

        UTL_SERIALIZER serializer (pins, modeCriteria);
        serializer.SetInt(CRITERIA_ID_LOAD_MODE, value);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, true); !iter.End(); ++iter)
        {
            CONNECT_STATE connectState = static_cast<CONNECT_STATE>(iter.GetOldIntValue(CRITERIA_ID_DCL_PATH));

            if (connectState == CONNECT_ON)
            {
                loadModeChanged = true;
                csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
                DIGITAL_LOAD_MODE loadMode = static_cast<DIGITAL_LOAD_MODE>(iter.GetNewIntValue(CRITERIA_ID_LOAD_MODE));

                try
                {
#ifdef DP96_PM_DEBUG
                    std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
#endif
                    HardwareWrite(sigId, loadMode);
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
            }
        } // for (iter.Begin(); !iter.End(); ++iter)
    }

    // Call the VI driver to deal with setting-up and removing RLOAD functionality
    if (loadModeChanged)
    {
#ifdef DP96_PM_DEBUG
        std::cout << "{" << std::endl;
#endif
        prViLoadMode->Write(pins, value);
#ifdef DP96_PM_DEBUG
        cout << "}" << std::endl;
#endif
    }
}


void DPIN96_DRIVER::InitializePinModes()
{
    propMgr = GetPropertyManager();

    RegisterProperty (PRLoadMode = new DPIN96_LOADMODE (maxChannels));
    RegisterProperty (new DPIN96_DRVMODE (maxChannels));
    RegisterProperty (new DPIN96_CMPMODE (maxChannels));

}
