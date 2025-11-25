///////////////////////////////////////////////////////
// CBIT driver for RFDI pamola instrument
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "rfdi_cbit.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "instrument_generic/generic/Instrument.h"
#include "UTL_CosmosExceptions.h"
#include "target_name.h"

//#define DEBUG_CBIT_RFDI

using namespace LTXC;
namespace {
    // hardware type of our instrument
    int hwType = 0;

//     UTL_DRIVER *driverInstance(NULL);
    UTL_PROPERTY_MANAGER *propMgr(NULL);
    UTL_RESOURCE_DESCRIPTOR *rsrcDesc(NULL);
    char const *const BOARD_NAME_HPRF_DI = "HPRF_DI";
    char const *const UTL_HWTYPE_HPRF_DI_CBIT = "HPRFDICBIT";
    char const *const UTL_DRIVER_NAME_RFDI_CBIT = "rfdi_cbit";
    const int MAX_CHANNELS_PER_BOARD_RFDI_CBIT(128);

    CommonSys::LoadBoard::HwInterface *LbrdHwIf(0);
    // "cbit_hprfdi" is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class RFDI_CBIT_Factory : public UTL_DRIVER_MANAGER::PluginFactory<RFDI_CBIT_DRIVER> {
    public:
        RFDI_CBIT_Factory() :
            UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<RFDI_CBIT_DRIVER>(UTL_DRIVER_NAME_RFDI_CBIT)
        {
            propMgr = getPropertyManager();
        }
        ~RFDI_CBIT_Factory() { /* Intentionally left blank */ }
    };
    RFDI_CBIT_Factory myFac;  // Out load-time instantiator. Replaces the extern C get_driver interface.

    // cbit property : CBIT_PR_OPEN_CLOSE
    class RFDI_CBIT_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        RFDI_CBIT_PR_OPEN_CLOSE(int maxResourcesPerBucket);
        void Write(utl_IPinML const &pins, BoolM1D const &value);
    };

    // cbit property : CBIT_PR_READ_STATUS
    class RFDI_CBIT_PR_READ_STATUS : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        RFDI_CBIT_PR_READ_STATUS(int maxResourcesPerBucket);
        void Read(utl_IPinML const &pins, BoolM1D &value);
    };

    // Classes used to create the CBIT GDT panels and enumerations.
    class RFDI_CBIT_GDT_Instrument : public CBIT_GDT_Instrument
    {
    public:
        RFDI_CBIT_GDT_Instrument(int hwtype) :
            CBIT_GDT_Instrument(hwtype) { /* Intentionally left blank */ }
        ~RFDI_CBIT_GDT_Instrument() { /* Intentionally left blank */ }

        void InitializeSpecific();
    };

    void openAllCbitHwRlys()
    {
        if (LbrdHwIf == 0) return;
        Core::HWContext &hwc = (Core::HWContext::getCurrentThreadHWContext());
        LbrdHwIf->cBitControl(hwc, Cosmos::BitMask("0-127"), Cosmos::BitMask(""));
    }
}

// RFDI_CBIT_DRIVER class
// driver name is the unique driver directory name
RFDI_CBIT_DRIVER::
RFDI_CBIT_DRIVER() :
    UTL_DRIVER(UTL_DRIVER_NAME_RFDI_CBIT, "cbit", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    std::cout<<" RFDI Driver instantiated"<<std::endl;
    // Register all supported hardware types:
    hwType = RegisterHardwareType(UTL_HWTYPE_HPRF_DI_CBIT);
}

void RFDI_CBIT_DRIVER::
Initialize(UTL_DRIVER_MODE mode)
{
    if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // cache the LbrdHwIf
        Core::Resource lbrdRsrc("LoadBoardHandler");
        if(lbrdRsrc.any()){
            Core::Instrument &lbrdInst(lbrdRsrc.getFirstResourceItem().getInstrument());
            CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard*>(&lbrdInst));
            if (lbrd) {
                LbrdHwIf = &lbrd->getHwInterface();
            }
        }

        std::cout<<" RFDI Driver Initalized:"<<LbrdHwIf<<std::endl;
        if (LbrdHwIf != NULL) {
            // Register the resource descriptor:
            rsrcDesc = new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_HPRF_DI_CBIT, MAX_CHANNELS_PER_BOARD_RFDI_CBIT, 1, 1, EVc_CBitPin, UTL::PINTYPE_CBIT_PIN);
    
            UTL_RESOURCE_BOARD_INFO boardInfo;
            boardInfo.HardwareType = hwType;
            boardInfo.BoardName    = BOARD_NAME_HPRF_DI;
            boardInfo.PartNumber   = "979-1819"; // ThorRF HPRF DI (Top Level Assembly)
            boardInfo.Revision     = "";
            boardInfo.MinVariation = 0;
            boardInfo.MaxVariation = 255;
            rsrcDesc->AddHardwareType(hwType, boardInfo);
    
            boardInfo.PartNumber    = "974-1819"; // ThorRF HPRF DI Motherboard only
            rsrcDesc->AddHardwareType(hwType, boardInfo);
    
            std::vector< std::string > cbitPrefixes;
            cbitPrefixes.push_back("CBIT");
            rsrcDesc->SetPrefixes(cbitPrefixes);
    
            RegisterResource(rsrcDesc);
        }
    }

    int const maxResourcesPerBucket(MAX_CHANNELS_PER_BOARD_RFDI_CBIT);
    
    // Register properties here.
    RegisterProperty(new RFDI_CBIT_PR_OPEN_CLOSE(maxResourcesPerBucket));
    RegisterProperty(new RFDI_CBIT_PR_READ_STATUS(maxResourcesPerBucket));

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new RFDI_CBIT_GDT_Instrument(hwType));
} 

void RFDI_CBIT_DRIVER::
ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // turn off (open) all cbits
        openAllCbitHwRlys();

        // initialize all property cache to match the hardware
        for (int idx = GetPropertiesNum(); --idx >= 0;)
            if (GetProperty(idx))
                GetProperty(idx)->InitializeCache();
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        // turn off (open) all cbits
        openAllCbitHwRlys();
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // We do NOT want to open any CBIT as part of SOT/EOT
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        break;
    case UTL_DRIVER_EVENT_POWER_CYCLED:
        //reset ecbits module so that CPLD design rev can be read back
        //pogoboard
        {
            Core::Resource myRsrc("HPRFDICBIT");
            Core::Instrument &myInstr(myRsrc.getFirstResourceItem().getInstrInfo().getInstr());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(myInstr.getRegisterBusByName("CbitBus"));
            reg.write(3,0); //select ecbit module 0
            reg.write(1,1); //issue reset
            reg.waitForTag(reg.getTag(50)); //50 us
        }

        // turn off (open) all cbits
        openAllCbitHwRlys();

        // initialize all property cache to match the hardware power cycle state (initial state)
        for (int idx = GetPropertiesNum(); --idx >= 0;)
            if (GetProperty(idx))
                GetProperty(idx)->InitializeCache();
        break;
    default:
        break;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// cbit property : CBIT_PR_OPEN_CLOSE
RFDI_CBIT_PR_OPEN_CLOSE::
RFDI_CBIT_PR_OPEN_CLOSE(int maxResourcesPerBucket) :
    UTL_PROPERTY_BOOL_PM1D(CBIT_PR_OPEN_CLOSE,            // property id
                           UTL_PROPERTY_WITHOUT_VALIDATE, // property description
                           maxResourcesPerBucket,         // number of instances
                           false)                         // initial value: open
{
    // Intentionally left balnk
}

// pins is control group | value is the new value
void RFDI_CBIT_PR_OPEN_CLOSE::
Write(utl_IPinML const &ipins, BoolM1D const &value)
{
#ifdef DEBUG_CBIT_RFDI
    std::cout << "OPEN_CLOSE::Write value=" << value << std::endl;
#endif
    if (LbrdHwIf == 0) return;

    utl_IPinMLIter pinItr;
    utl_IRBoolM1DIter valueItr(value, pinItr);
    
    Cosmos::BitMask cBits_to_Control;//all pins
    Cosmos::BitMask cBits_to_Close;//values
    for (pinItr = ipins.Begin();  !pinItr.End(); ++pinItr){
        int instance = (*pinItr).GetInstance();//this is the cbit number
        cBits_to_Control += instance;//add all of the cBits to the control mask
        
        if(*valueItr)//add the cBit to the write mask to close it
            cBits_to_Close += instance;
            
        SetCache((*pinItr).GetInstance(), *valueItr); // cache results in software
    }
    
    //write Cbits
    Core::HWContext &hwc = (Core::HWContext::getCurrentThreadHWContext());
    LbrdHwIf->cBitControl(hwc, cBits_to_Control, cBits_to_Close);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// cbit property : CBIT_PR_READ_STATUS
RFDI_CBIT_PR_READ_STATUS::RFDI_CBIT_PR_READ_STATUS(int maxResourcesPerBucket) :
    UTL_PROPERTY_BOOL_PM1D(CBIT_PR_READ_STATUS,    // property id
                           UTL_PROPERTY_READ_ONLY, // property description
                           maxResourcesPerBucket,  // number of instances
                           false)                  // initial value
{
    // Intentionally left balnk
}

void RFDI_CBIT_PR_READ_STATUS::Read(utl_IPinML const &pins, BoolM1D &value)
{
#ifdef DEBUG_CBIT_RFDI
    std::cout << "READ_STATUS::Read value=" << value << std::endl;
#endif
    if (LbrdHwIf == 0) return;

    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter valueItr(value, pinItr);
    
    Cosmos::BitMask cBits_to_Control;
    for (pinItr = pins.Begin();  !pinItr.End(); ++pinItr){
        int instance = (*pinItr).GetInstance();//cBits 
        
        cBits_to_Control += instance; //add all of the cBits to the control mask 
    }
    
    Cosmos::BitMask readbackState;
    Core::HWContext &hwc = (Core::HWContext::getCurrentThreadHWContext());
    LbrdHwIf->cBitStatus(hwc, cBits_to_Control, readbackState);
    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr){
        int instance = (*pinItr).GetInstance();
        
        *valueItr = readbackState[instance];//1s based cBit to 0 based readback
        SetCache(instance, *valueItr); // cache results in software
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void RFDI_CBIT_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    RegisterPanel(UTL_DRIVER_NAME_RFDI_CBIT, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_CBIT_RFDI_Link", "cbit.xml", UTL_HWTYPE_HPRF_DI_CBIT, GetHardwareType()));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
