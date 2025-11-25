#include "UTLDMDHelpers.h" // including UnisonDriver.h #include "dpin96_digital.h"
#include <DPIN96.h>
#include "dpin96_digital.h"
#include <Profiler/Region_Timer.hxx>

//#define DP96_PS_DEBUG

static UTL_PROPERTY_MANAGER* propMgr;
typedef unsigned int DMDsignalID;

class DPIN96_DRVSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
    public:
        enum LevelCriteriaId {
            CRITERIA_ID_DRV_STATE,
            CRITERIA_ID_DRV_MODE
        };

        DPIN96_DRVSTATE (int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>(DIGITAL_PR_DRVSTATE, UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, DIGITAL_DRV_STATE_OFF),
          stateCriteria()

        {
               UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
               UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DRVMODE, DPIN96_DRIVER::Get_DD1096_32_HWType() );
               UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *prDrvMode =
                               (UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *)digDriver->GetProperty(DIGITAL_PR_DRVMODE);

               stateCriteria.AddInt(CRITERIA_ID_DRV_STATE, UTL_CRITERION_SCALAR);
               stateCriteria.AddInt(CRITERIA_ID_DRV_MODE, UTL_CRITERION_SCALAR, prDrvMode);
        }

        void Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value);
        void Read(const utl_IPinML& pins, DigitalDrvStateM1D& value);

    private:
        void HardwareWrite(DMDsignalID sigId, DIGITAL_DRV_STATE state);

    private:
        UTL_SERIALIZE_CRITERIA stateCriteria;

};

void DPIN96_DRVSTATE::HardwareWrite(DMDsignalID sigId, DIGITAL_DRV_STATE state)
{
#ifdef DP96_PS_DEBUG
    std::cout << "DPIN96_DRVSTATE::HardwareWrite" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }
    switch(state)
    {
        case DIGITAL_DRV_STATE_OFF:
            instrument->setDriveState(sigId, CSC::DMD::DRIVE_STATE_OFF);
#ifdef DP96_PS_DEBUG
            std::cout << "__State: " << GetName() << " = " << "DIGITAL_DRV_STATE_OFF" << std::endl;
#endif
            break;
        case DIGITAL_DRV_STATE_LOW:
            instrument->setDriveState(sigId, CSC::DMD::DRIVE_STATE_LO);
#ifdef DP96_PS_DEBUG
            std::cout << "__State: " << GetName() << " = " << "DIGITAL_DRV_STATE_LOW" << std::endl;
#endif
            break;
        case DIGITAL_DRV_STATE_HIGH:
            instrument->setDriveState(sigId, CSC::DMD::DRIVE_STATE_HI);
#ifdef DP96_PS_DEBUG
            std::cout << "__State: " << GetName() << " = " << "DIGITAL_DRV_STATE_HIGH" << std::endl;
#endif
            break;
        default:
            break;
    }
}


void DPIN96_DRVSTATE::Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value)
{
#ifdef DP96_PS_DEBUG
    std::cout << "DPIN96_DRVSTATE::Write" << std::endl;
#endif
    Region_Timer rt ("DPIN96_DRVSTATE::Write site loop", __FILE__, __LINE__, 0);

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    UTL_SERIALIZER serializer (pins, stateCriteria);
    serializer.SetInt(CRITERIA_ID_DRV_STATE, value);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
        DIGITAL_DRV_STATE drvState = static_cast<DIGITAL_DRV_STATE>(iter.GetNewIntValue(CRITERIA_ID_DRV_STATE));
        DIGITAL_DRV_MODE drvMode = static_cast<DIGITAL_DRV_MODE>(iter.GetOldIntValue(CRITERIA_ID_DRV_MODE));

        try
        {
            if ((drvMode == DIGITAL_DRV_MODE_PATTERN) || ((drvMode == DIGITAL_DRV_MODE_ON) && (drvState != DIGITAL_DRV_STATE_OFF)))
            {
                HardwareWrite(sigId, drvState);
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
    } // for (iter.Begin(); !iter.End(); ++iter)
}


void DPIN96_DRVSTATE::Read(const utl_IPinML& pins, DigitalDrvStateM1D& value)
{
#ifdef DP96_PS_DEBUG
    std::cout << "DPIN96_DRVSTATE::Read" << std::endl;
#endif
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);
    UTL_DMDSites sites(instrument);
    DigitalDrvModeM1D drvMode(pins.GetNumPins());
    propMgr->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);
    utl_IREnumM1DIter drvModeIter(drvMode, pinIter);

    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    {
        for (pinIter = pins.Begin(site); !pinIter.End(); ++pinIter)
        {
            switch(*drvModeIter)
            {
                case DIGITAL_DRV_MODE_OFF:
                    *valueIter = DIGITAL_DRV_STATE_OFF;
                    break;

                case DIGITAL_DRV_MODE_LOW:
                    *valueIter = DIGITAL_DRV_STATE_LOW;
                    break;

                case DIGITAL_DRV_MODE_HIGH:
                    *valueIter = DIGITAL_DRV_STATE_HIGH;
                    break;

                case DIGITAL_DRV_MODE_ON:
                case DIGITAL_DRV_MODE_PATTERN:
                    csc::SignalID sigId(UTL_DMDGetSignalID(*pinIter));
                    try
                    {
                        CSC::DMD::CSCPinDriveState state;
                        bool isDrvModeOn = (*drvModeIter == DIGITAL_DRV_MODE_ON);
                        if (instrument != NULL)
                            instrument->getDriveState(sigId, state, isDrvModeOn);

                        switch(state)
                        {
                            case CSC::DMD::DRIVE_STATE_LO:
                                *valueIter = DIGITAL_DRV_STATE_LOW;
                                break;
                            case CSC::DMD::DRIVE_STATE_HI:
                                *valueIter = DIGITAL_DRV_STATE_HIGH;
                                break;
                            case CSC::DMD::DRIVE_STATE_OFF:
                                *valueIter = DIGITAL_DRV_STATE_OFF;   // Returned for DIGITAL_DRV_MODE_PATTERN only. Should never be returned for DIGITAL_DRV_MODE_ON
                                break;
                        }
//#ifdef DP96_PS_DEBUG
//		    				std::cout << "  site=SITE_" << site << " pinIndex=" << (*pinIter).GetPinIndex() << ": Driver State = "  << (*valueIter) << std::endl;
//#endif
                    } // try
                    UTL_DMD_HANDLE_EXCEPTIONS(*pinIter, DigitalDrvStateS(*valueIter))
                    break;
            }
        }
    }
}

class DPIN96_CMPSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
    DPIN96_CMPSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
                        DIGITAL_PR_CMPSTATE,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        DIGITAL_CMP_STATE_UNKNOWN)
    {
    }

    void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value);
};


void DPIN96_CMPSTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& value)
{
#ifdef DP96_PS_DEBUG
    std::cout << "DPIN96_CMPSTATE::Read" << std::endl;
#endif
    if(propMgr->GetSimulation())
    {
        value = GetInitValue();
        return;
    }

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
                CSC::DMD::CSCPinCompareState state;
                instrument->getCompareState(sigId, state);
                switch(state)
                {
                    case CSC::DMD::COMPARE_STATE_LO:
                        *valueIter = DIGITAL_CMP_STATE_LOW;
                        break;
                    case CSC::DMD::COMPARE_STATE_HI:
                        *valueIter = DIGITAL_CMP_STATE_HIGH;
                        break;
                    case CSC::DMD::COMPARE_STATE_FLOAT:
                        *valueIter = DIGITAL_CMP_STATE_FLOAT;
                        break;
                    case CSC::DMD::COMPARE_STATE_REVERSE:
                        *valueIter = DIGITAL_CMP_STATE_REVERSE;
                        break;
                    case CSC::DMD::COMPARE_STATE_UNKNOWN:
                        *valueIter = DIGITAL_CMP_STATE_UNKNOWN;
                        break;
                }

//#ifdef DP96_PS_DEBUG
//				std::cout << "  site=SITE_" << site << " pinIndex=" << (*pinIter).GetPinIndex() << ": Property " << GetName() << " = "  << (*valueIter) << "; Slot " << (*pinIter).GetBoardSlot() << "; Channel " << (*pinIter).GetBoardChannel()<< "; Pgid " << (*pinIter).GetPgid() << "; Resource " << (*pinIter).GetResource() << "; HW " << (*pinIter).GetHardwareType() << "; SigId " << sigId << "Compare State " << state << endl;
//#endif
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinIter, DigitalCmpStateS(*valueIter))
        }
    }

}


class DPIN96_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
    DPIN96_TESTSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
                    DIGITAL_PR_TESTSTATE,
                    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                    maxChannels,
                    DIGITAL_CMP_STATE_UNKNOWN)
    {
    }

};

class DPIN96_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    DPIN96_TESTPIN (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(
                    DIGITAL_PR_TESTPIN,
                    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                    maxChannels,
                    TM_PASS)
    {
    }

    void Read(const utl_IPinML &pins, TMResultM1D& value);
};

void DPIN96_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
#ifdef DP96_PS_DEBUG
    std::cout << "DPIN96_TESTPIN::Read" << std::endl;
#endif
    DigitalCmpStateM1D controleStates(pins.GetNumPins());
    propMgr->GetProperty(DIGITAL_PR_TESTSTATE, pins, controleStates);

    DigitalCmpStateM1D hardwareStates(pins.GetNumPins());
    propMgr->GetProperty(DIGITAL_PR_CMPSTATE, pins, hardwareStates);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter hardwareStateItr(hardwareStates, pinItr);
    utl_IREnumM1DIter controlStateItr(controleStates, pinItr);
    utl_IRWEnumM1DIter resultItr(value, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        *resultItr = (*controlStateItr == *hardwareStateItr) ? TM_PASS : TM_FAIL;
    }
}



void DPIN96_DRIVER::InitializePinStates()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new DPIN96_DRVSTATE (maxChannels));
    RegisterProperty (new DPIN96_CMPSTATE (maxChannels));
    RegisterProperty (new DPIN96_TESTSTATE (maxChannels));
    RegisterProperty (new DPIN96_TESTPIN (maxChannels));
}
