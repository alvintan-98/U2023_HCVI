// *****************************************************************************
// dpin96_digital_connect.cpp
// This is the physical driver connect syntax of the DPIN96 digital.
// *****************************************************************************
#ifndef DIGITAL_DMD_DPIN96_DRIVER_CONNECT_H
#define DIGITAL_DMD_DPIN96_DRIVER_CONNECT_H

#include "UTLDMDHelpers.h" // including UnisonDriver.h #include "dpin96_digital.h"
#include <DPIN96.h>
#include "dpin96_digital.h"
#include <Profiler/Region_Timer.hxx>

using namespace std;

//#define DP96_CONN_DEBUG

static UTL_PROPERTY_MANAGER* propMgr;
UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> * PRConnectState;

#ifdef DP96_CONN_DEBUG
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
// Properties classes

class DPIN96_DCL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

    enum connectCriteriaId {
      CRITERIA_ID_DCL_PATH,
      CRITERIA_ID_DRV_MODE,
      CRITERIA_ID_LOAD_MODE,
   };

    DPIN96_DCL(int maxChannels) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_DCL_PATH,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        CONNECT_OFF),
                        connectCriteria(),
                        prDrvMode(NULL),
                        prLoadMode(NULL),
                        prViLoadMode(NULL)
    {
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value);

private:
    void InitSerializer()
    {
        if (prDrvMode == NULL)
        {
                UTL_PROPERTY_MANAGER *VIPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
                UTL_DRIVER *viLoadDriver = VIPropMgr->GetDriver(VI_PR_DIGITAL_LOAD_MODE, DPIN96_DRIVER::Get_DD1096_32_HWType() );
                prViLoadMode = static_cast<UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *>(viLoadDriver->GetProperty(VI_PR_DIGITAL_LOAD_MODE));

                UTL_DRIVER *drvDriver = propMgr->GetDriver(UTL::DIGITAL_PR_DRVMODE, DPIN96_DRIVER::Get_DD1096_32_HWType() );
                prDrvMode = static_cast<DPIN96_DRVMODE_PROPERTY_ENUM_PM1D *>(drvDriver->GetProperty(DIGITAL_PR_DRVMODE));

                UTL_DRIVER *loadDriver = propMgr->GetDriver(UTL::DIGITAL_PR_LOADMODE, DPIN96_DRIVER::Get_DD1096_32_HWType() );
                prLoadMode = static_cast<DPIN96_LOADMODE_PROPERTY_ENUM_PM1D *>(loadDriver->GetProperty(DIGITAL_PR_LOADMODE));

                connectCriteria.AddInt(CRITERIA_ID_DCL_PATH, UTL_CRITERION_SCALAR, this);
                connectCriteria.AddInt(CRITERIA_ID_DRV_MODE, UTL_CRITERION_SCALAR, prDrvMode);
                connectCriteria.AddInt(CRITERIA_ID_LOAD_MODE, UTL_CRITERION_SCALAR, prLoadMode);
        }
    }

private:
    UTL_SERIALIZE_CRITERIA connectCriteria;
    DPIN96_DRVMODE_PROPERTY_ENUM_PM1D *prDrvMode;
    DPIN96_LOADMODE_PROPERTY_ENUM_PM1D *prLoadMode;
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prViLoadMode;
};


void DPIN96_DCL::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
{
#ifdef DP96_CONN_DEBUG
    std::cout << "DPIN96_DCL::Write" << std::endl;
#endif
    bool connectChanged = false;

    {
        Region_Timer rt ("DPIN96_DCL::Write site loop", __FILE__, __LINE__, 0);
        CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();

        InitSerializer();

        UTL_SERIALIZER serializer(pins, connectCriteria);
        serializer.SetInt(CRITERIA_ID_DCL_PATH, value);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

        for (iter.Begin(); !iter.End(); ++iter)
        {
            csc::SignalID sigId = iter.GetSignalID(DPIN96_DRIVER::Get_DD1096_32_HWType());
            CONNECT_STATE connectState = static_cast<CONNECT_STATE>(iter.GetNewIntValue(CRITERIA_ID_DCL_PATH));
            connectChanged = true;

            try
            {
                if (connectState == CONNECT_ON)
                {
                    DIGITAL_DRV_MODE drvMode = static_cast<DIGITAL_DRV_MODE>(iter.GetOldIntValue(CRITERIA_ID_DRV_MODE));
                    DIGITAL_LOAD_MODE loadMode = static_cast<DIGITAL_LOAD_MODE>(iter.GetOldIntValue(CRITERIA_ID_LOAD_MODE));

#ifdef DP96_CONN_DEBUG
                    std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
#endif
                    prDrvMode->HardwareWrite(sigId, drvMode);
                    prLoadMode->HardwareWrite(sigId, loadMode);
#ifdef DP96_CONN_DEBUG
                    std::cout << "__Connect: " << GetName() << " = " << "CONNECT_ON" << std::endl;
#endif
                }
                else
                {
#ifdef DP96_CONN_DEBUG
                    std::cout << "__Pins: " << DMD_GetPinNames(iter) << std::endl;
#endif
                    prDrvMode->HardwareWrite(sigId, DIGITAL_DRV_MODE_OFF);
                    prLoadMode->HardwareWrite(sigId, DIGITAL_LD_MODE_OFF);
#ifdef DP96_CONN_DEBUG
                    std::cout << "__Connect: " << GetName() << " = " << "CONNECT_OFF" << std::endl;
#endif
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, GetName(), value)
        } // for (iter.Begin(); !iter.End(); ++iter)
    }

    if (connectChanged)
    {
        DigitalLoadModeM1D voidLoadMode(UTL_VOID);
#ifdef DP96_CONN_DEBUG
        std::cout << "{" << std::endl;
#endif
        prViLoadMode->Write(pins, voidLoadMode);
#ifdef DP96_CONN_DEBUG
        std::cout << "}" << std::endl;
#endif
    }
}


class DPIN96_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    DPIN96_ALL (int maxChannels, CONNECT_STATE state = CONNECT_OFF) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ALL_PATH,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        state)
    {
        AddConstraint(CONNECT_OFF);
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
#ifdef DP96_CONN_DEBUG
        std::cout << "DPIN96_ALL::Write" << std::endl;
#endif
        propMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, value);
    }

};

class DPIN96_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    DPIN96_CONNECT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) 
    {
        // Intentionally left blank
    }
    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        return true;
    }    
};
void DPIN96_DRIVER::InitializeConnect()
{
    propMgr = GetPropertyManager();

    RegisterProperty(PRConnectState = new DPIN96_DCL(maxChannels));
    RegisterProperty(new DPIN96_ALL(maxChannels));
    RegisterProperty(new DPIN96_CONNECT_SETUP());
}


#endif
