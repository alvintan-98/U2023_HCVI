//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-02-11 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "target_name.h"

// config

// dighb
#include "dighb_driver.h"
#include "dighb_properties.h"
#include "dighb_gdt.h"

// testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "testerbus/manager/InstrumentTable.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace DIGHB
	{
		// pointer to dighb driver object
		DIGHB_DRIVER  *DIGHBDRV = NULL;

		// pointer to DSP property manager object
		UTL_PROPERTY_MANAGER* DSPPM = NULL;
		 
		// pointer to waveform manager
		UTL_WAVEFORM_MANAGER* UTLWM = NULL;

		// pointer to delay manager
		UTL_DELAY_MANAGER* UTLDM = NULL;

		// debug
		unsigned short DIGHBDBG = 0x0000;

		// property pointers
		UTL_PROPERTY_FLOAT_PM1D*										DIGHBCarrier									= NULL;
		UTL_PROPERTY_FLOAT_PM1D*										DIGHBCarrierRead							= NULL;
		UTL_DIGHB_PR_CONNECT_STATE_COAX*						DIGHBConnectStateCOAX1				= NULL;
		UTL_DIGHB_PR_CONNECT_STATE_COAX*						DIGHBConnectStateCOAX2				= NULL;
		UTL_DIGHB_PR_CONNECT_STATE_COAX*						DIGHBConnectStateCOAX3				= NULL;
		UTL_DIGHB_PR_CONNECT_STATE_COAX*						DIGHBConnectStateCOAX4				= NULL;
		UTL_DIGHB_PR_CONVERTER_RATE*								DIGHBConverterRate						= NULL;
		UTL_DIGHB_PR_CONVERTER_SELECTION*								DIGHBConverterSelection						= NULL;
		UTL_DIGHB_PR_DECIMATION_RATIO*									DIGHBDecimationRatio					= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBDecimationRatioRead			= NULL;
		UTL_PROPERTY_BOOL_PM1D*											DIGHBDownconversionStatus			= NULL;
		UTL_PROPERTY_BOOL_PM1D*											DIGHBEnableUTPSync						= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerHold				= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerRatio				= NULL;
		UTL_PROPERTY_BOOL_PM1D*											DIGHBEnvelopePowerSet					= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBEnvelopePowerWindow			= NULL;
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE*					DIGHBEnvelopeTriggerEdge  		= NULL;
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER*				DIGHBEnvelopeTriggerFilter		= NULL;
		UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD*		DIGHBEnvelopeTriggerThreshold = NULL;
		UTL_DIGHB_PR_FILTER*												DIGHBFilter										= NULL;
		UTL_DIGHB_PR_FILTER_FREQUENCY*							DIGHBFilterFrequency					= NULL;
		UTL_PROPERTY_UNSIGNED_PM2D*									DIGHBFIRFilterLoad						= NULL;
		UTL_PROPERTY_FLOAT_PM1D*										DIGHBIF												= NULL;
		UTL_PROPERTY_FLOAT_PM1D*										DIGHBIFRead										= NULL;
		UTL_DIGHB_PR_INITIALIZE*										DIGHBInitialize								= NULL;
		UTL_PROPERTY_FLOAT_PM1D*	 									DIGHBInvalidMeasureValue			= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBLoopCount								= NULL;
		UTL_PROPERTY_BOOL_PM1D*		 									DIGHBLowPrecisionMode					= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBPoints										= NULL;
		UTL_DIGHB_PR_READ_SETUP*										DIGHBReadSetup								= NULL;
		UTL_DIGHB_PR_SAMPLE_RATE*										DIGHBSampleRate 							= NULL;
		UTL_PROPERTY_STRING_PM1D*										DIGHBSelectedPatternName			= NULL;
		UTL_DIGHB_PR_TIMEOUT*												DIGHBTimeout									= NULL;
		UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>*	DIGHBTriggerStatusEnvelope		= NULL;
		UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>*	DIGHBTriggerStatusStart				= NULL;
		UTL_PROPERTY_INT_PM1D*											DIGHBTriggerSynclineStart			= NULL;
		UTL_PROPERTY_STRING_PM1D*										DIGHBTriggerSyncrefStart			= NULL;
		UTL_PROPERTY_UNSIGNED_PM1D*									DIGHBUTPAverages							= NULL;
		UTL_DIGHB_PR_WAVEFORM_DATA*									DIGHBWaveformData							= NULL;
		UTL_DIGHB_PR_WAVEFORM_READ*									DIGHBWaveformRead							= NULL;
		UTL_DIGHB_PR_CLOCK_PARAMS*									DIGHBClockParams							= NULL;


        // Switch Count Infrastructure
		using namespace HBDIG::SEG1::HBDIG;
		
		// SwitchInfo = information about a specific switch
        struct SwitchInfo
        {
            unsigned switchBit; // bit in register to control the switch
            unsigned eepromIdx; // index in EEPROM stored switch count data for this switch
            unsigned weBit; // write enable bit that controls this switch
            std::string description;
        };
        using ChannelAndRegister = std::pair<unsigned int, unsigned int>;
        
        // RegisterSwitchMap = Map containing all switches being counted
        // Key: ChannelAndRegister Value: List of switches being controlled by that Channel and Register
        using RegisterSwitchMap = std::map<ChannelAndRegister, std::vector<SwitchInfo>>;

        RegisterSwitchMap DigHBRegisterSwitchMap
        {
            // SEG1 CH1 REL_CHN Register
            {
                ChannelAndRegister{1, REL_CHN},
    
                std::vector<SwitchInfo> 
                {
                //                     Bit             EEPROM Index              weBIT               Switch Description
                    {        REL_CHN_NU_ADC_400_TP,          0,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K014"},
                    {        REL_CHN_NU_ADC_400_SE,          1,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K010"},
                    {        REL_CHN_NU_ADC_400_DC_CPL,      2,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K009"},
                    {        REL_CHN_FLTR_BP_300_OUT,        3,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K005"},
                    {        REL_CHN_FLTR_BP_300_IN,         4,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K004"},
                    {        REL_CHN_FLTR_BYP_OUT,           5,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH1:K042"},
                    
                    {        REL_CHN_NU_ADC_400_XFRM_OUTN,   6,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K012"},
                    {        REL_CHN_NU_ADC_400_XFRM_OUTP,   7,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K011"},
                    {        REL_CHN_ADC_400,                8,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K008"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTN,   9,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K007"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTP,  10,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K006"},
                    {        REL_CHN_ADC_250,               11,        REL_CHN_ADC_SEL_WE,            "SEG1:CH1:K003"},
                    
                    {        REL_CHN_FLTR_BP_120_OUT,       12,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH1:K041"},
                    {        REL_CHN_FLTR_BP_120_IN,        13,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH1:K039"},
                    {        REL_CHN_FLTR_BYP_IN,           14,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH1:K040"},
                    
                    {        REL_CHN_COAX_CD_COM,           15,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH1:K035"},
                    {        REL_CHN_COAX_IFD,              16,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH1:K024(J010)"},
                    {        REL_CHN_COAX_IFC,              17,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH1:K013(J011)"},
                  
                    {        REL_CHN_COAX_IFAB_COM,         18,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH1:K038"},
                    {        REL_CHN_COAX_IFB,              19,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH1:K002(J012)"},
                    {        REL_CHN_COAX_IFA,              20,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH1:K001(J013)"},
                }
            },
            
            // SEG1 CH2 REL_CHN Register
            {
                ChannelAndRegister{2, REL_CHN},
    
                std::vector<SwitchInfo> 
                {
                //                     Bit             EEPROM Index              weBIT               Switch Description
                    {        REL_CHN_NU_ADC_400_TP,         21,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K034"},
                    {        REL_CHN_NU_ADC_400_SE,         22,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K033"},
                    {        REL_CHN_NU_ADC_400_DC_CPL,     23,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K032"},
                    {        REL_CHN_FLTR_BP_300_OUT,       24,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K028"},
                    {        REL_CHN_FLTR_BP_300_IN,        25,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K027"},
                    {        REL_CHN_FLTR_BYP_OUT,          26,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG1:CH2:K026"},
                    
                    {        REL_CHN_NU_ADC_400_XFRM_OUTN,  27,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K037"},
                    {        REL_CHN_NU_ADC_400_XFRM_OUTP,  28,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K036"},
                    {        REL_CHN_ADC_400,               29,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K031"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTN,  30,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K030"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTP,  31,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K029"},
                    {        REL_CHN_ADC_250,               32,        REL_CHN_ADC_SEL_WE,            "SEG1:CH2:K025"},
                    
                    {        REL_CHN_FLTR_BP_120_OUT,       33,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH2:K023"},
                    {        REL_CHN_FLTR_BP_120_IN,        34,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH2:K021"},
                    {        REL_CHN_FLTR_BYP_IN,           35,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG1:CH2:K022"},
                    
                    {        REL_CHN_COAX_CD_COM,           36,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH2:K019"},
                    {        REL_CHN_COAX_IFD,              37,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH2:K018(J14)"},
                    {        REL_CHN_COAX_IFC,              38,        REL_CHN_COAX_IFCD_WE,          "SEG1:CH2:K017(J15)"},
                  
                    {        REL_CHN_COAX_IFAB_COM,         39,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH2:K020"},
                    {        REL_CHN_COAX_IFB,              40,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH2:K016(J16)"},
                    {        REL_CHN_COAX_IFA,              41,        REL_CHN_COAX_IFAB_WE,          "SEG1:CH2:K015(J17)"},
                }
            },

            // SEG2 CH3 REL_CHN Register
            {
                ChannelAndRegister{3, REL_CHN},
    
                std::vector<SwitchInfo> 
                {
                //                     Bit             EEPROM Index              weBIT               Switch Description
                    {        REL_CHN_NU_ADC_400_TP,         42,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K065"},
                    {        REL_CHN_NU_ADC_400_SE,         43,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K073"},
                    {        REL_CHN_NU_ADC_400_DC_CPL,     44,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K076"},
                    {        REL_CHN_FLTR_BP_300_OUT,       45,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K067"},
                    {        REL_CHN_FLTR_BP_300_IN,        46,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K066"},
                    {        REL_CHN_FLTR_BYP_OUT,          47,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH3:K069"},
                    
                    {        REL_CHN_NU_ADC_400_XFRM_OUTN,  48,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K070"},
                    {        REL_CHN_NU_ADC_400_XFRM_OUTP,  49,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K071"},
                    {        REL_CHN_ADC_400,               50,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K075"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTN,  51,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K064"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTP,  52,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K065"},
                    {        REL_CHN_ADC_250,               53,        REL_CHN_ADC_SEL_WE,            "SEG2:CH3:K068"},
                    
                    {        REL_CHN_FLTR_BP_120_OUT,       54,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH3:K072"},
                    {        REL_CHN_FLTR_BP_120_IN,        55,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH3:K078"},
                    {        REL_CHN_FLTR_BYP_IN,           56,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH3:K077"},
                    
                    {        REL_CHN_COAX_CD_COM,           57,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH3:K080"},
                    {        REL_CHN_COAX_IFD,              58,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH3:K084(J018)"},
                    {        REL_CHN_COAX_IFC,              59,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH3:K082(J019)"},
                  
                    {        REL_CHN_COAX_IFAB_COM,         60,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH3:K079"},
                    {        REL_CHN_COAX_IFB,              61,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH3:K083(J020)"},
                    {        REL_CHN_COAX_IFA,              62,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH3:K081(J021)"},
                }
            },
            
            // SEG2 CH4 REL_CHN Register
            {
                ChannelAndRegister{4, REL_CHN},
    
                std::vector<SwitchInfo> 
                {
                //                     Bit             EEPROM Index              weBIT               Switch Description
                    {        REL_CHN_NU_ADC_400_TP,         63,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K043"},
                    {        REL_CHN_NU_ADC_400_SE,         64,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K052"},
                    {        REL_CHN_NU_ADC_400_DC_CPL,     65,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K055"},
                    {        REL_CHN_FLTR_BP_300_OUT,       66,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K046"},
                    {        REL_CHN_FLTR_BP_300_IN,        67,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K045"},
                    {        REL_CHN_FLTR_BYP_OUT,          68,        REL_CHN_FLTR_BP_300_BYP_WE,    "SEG2:CH4:K048"},
                    
                    {        REL_CHN_NU_ADC_400_XFRM_OUTN,  69,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K049"},
                    {        REL_CHN_NU_ADC_400_XFRM_OUTP,  70,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K050"},
                    {        REL_CHN_ADC_400,               71,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K031"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTN,  72,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K044"},
                    {        REL_CHN_NU_ADC_250_XFRM_OUTP,  73,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K043"},
                    {        REL_CHN_ADC_250,               74,        REL_CHN_ADC_SEL_WE,            "SEG2:CH4:K025"},
                    
                    {        REL_CHN_FLTR_BP_120_OUT,       75,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH4:K051"},
                    {        REL_CHN_FLTR_BP_120_IN,        76,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH4:K057"},
                    {        REL_CHN_FLTR_BYP_IN,           77,        REL_CHN_FLTR_BP_120_BYP_WE,    "SEG2:CH4:K056"},
                    
                    {        REL_CHN_COAX_CD_COM,           78,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH4:K059"},
                    {        REL_CHN_COAX_IFD,              79,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH4:K063(J22)"},
                    {        REL_CHN_COAX_IFC,              80,        REL_CHN_COAX_IFCD_WE,          "SEG2:CH4:K061(J23)"},
                  
                    {        REL_CHN_COAX_IFAB_COM,         81,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH4:K058"},
                    {        REL_CHN_COAX_IFB,              82,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH4:K062(J24)"},
                    {        REL_CHN_COAX_IFA,              83,        REL_CHN_COAX_IFAB_WE,          "SEG2:CH4:K060(J25)"},
                }
            },
         };

        // helper functions for EEPROM access
        Core::Instrument* getInstrumentObj(unsigned slot)
        {
            return Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        }
        
        void logInstrumentNotFound(unsigned slot)
        {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "Core::Instrument object not found", detail.str());
        }
        
        void writeSwitchCountToEeprom(unsigned slot, Core::Instrument* myInstr, std::vector<unsigned>& valuesToWrite)
        {
             Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
             Cosmos::ArrayOfOctet buf(reinterpret_cast<unsigned char*>(valuesToWrite.data()), valuesToWrite.size() * sizeof(unsigned), false);
             Core::Eeprom& switchCountEep = myInstr->getEeprom("relayCount");
        
             try 
             {
                 switchCountEep.writeArr(hwc, 0, buf);
             }
             catch (Cosmos::BaseException& err)
             {
                 hwc.getCOut()
                     << "IdEeprom write error: " << err.getErrorData().getDetail()
                     << ", " << myInstr->getEeprom("relayCount") << std::endl;
             }
             Cosmos::BaseException::clearException();
        }
        
        bool readSwitchCountFromEeprom(Core::Instrument *myInstr, Cosmos::ArrayOfOctet &buf)
        {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            bool badAccess = false;
            try 
            {
                Core::Eeprom &switchCountEep(myInstr->getEeprom("relayCount"));
                switchCountEep.readArr(hwc, 0, buf);
            }
            catch (Cosmos::BaseException &err) 
            {
                hwc.getCOut()
                    << "**IdEeprom read error: " << err.getErrorData().getDetail()
                    << ", " << myInstr->getEeprom("relayCount") << std::endl;
                badAccess = true;
            }
            return !badAccess;
        }
	} // end namespace DIGHB
} // end namespace LTXC


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
//using namespace Phoenix;
using namespace DIGHB;
using namespace std;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER class members
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::DIGHB_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHB_DRIVER::DIGHB_DRIVER() : UTL_DRIVER(DRIVER_NAME_DIGHB, "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
	// process debug flags
	DIGHBDBG = 0x0000;
	DIGHBDBG |= (getenv("DIGHB_FILE") ? DEBUG_FILE : 0x0000);
	DIGHBDBG |= (getenv("DIGHB_POWER_UP") ? DEBUG_POWER_UP | DEBUG_FILE : 0x0000);
	DIGHBDBG |= (getenv("DIGHB_TRACE") ? DEBUG_TRACE : 0x0000);
	DIGHBDBG |= (getenv("DIGHB_REGISTERS") ? DEBUG_REGISTERS | DEBUG_TRACE: 0x0000);
	DIGHBDBG |= (getenv("DIGHB_MEMORY") ? DEBUG_MEMORY | DEBUG_REGISTERS | DEBUG_TRACE : 0x0000);

	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::DIGHB_DRIVER(debug=%04X)", DIGHBDBG);

	// register all supported hardware types
	_hw_type = RegisterHardwareType(UTL_HWTYPE_DIGHB);

    _curResourceName = "";
    _curResourceSlot = 0;
    _curResourceChannel = 0;
    
    if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  HARDWARE TYPE=%d", _hw_type);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::~DIGHB_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DIGHB_DRIVER::~DIGHB_DRIVER()
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::~DIGHB_DRIVER()");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::Initialize(mode=%d )", driver_mode );

	// determine tester type
	std::string const &tester(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  TESTER TYPE = %s", tester.c_str());

	char	msgBuff[ 256 ];
	int		buffSize = sizeof( msgBuff );
	//Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");
	bool rsrcValid;
	Core::Resource AllHBDigRsrc("DIGHB_CHANS", &rsrcValid);
	if ( rsrcValid )
	{
		for (Core::SlotRsrcIter rItr(AllHBDigRsrc); !rItr.atEnd(); ++rItr) 
		{
            int slot = rItr.getSlotId();
			snprintf( msgBuff, buffSize, "Slot%d", slot );
			Core::Resource rsrc( msgBuff, &rsrcValid);
			if ( rsrcValid )
			{
				Core::Instrument 				&inst(rItr.getInstrument());
				Core::InstrumentInfo const 		&instrInfo(inst.getInstrInfo());
				Core::InstrumentId const 		&instrumentId(instrInfo.getId());

#if 0
				snprintf( msgBuff,  buffSize, "\t         part = %s\n", instrumentId.partNum().c_str() );
				snprintf( msgBuff,  buffSize, "\t         var  = %s\n", instrumentId.variationId().c_str() );
				snprintf( msgBuff,  buffSize, "\t         rev  = %s\n", instrumentId.revisionId().c_str() );
#endif

				if ( instrumentId.partNum().compare( "974-1616" ) == 0 )
				{
					if ( instrumentId.variationId().compare( "03" ) == 0 )
					{
						snprintf( msgBuff,  buffSize, "%s", instrumentId.revisionId().c_str() );
						char  tensPlace = msgBuff[ 0 ];
						char  onesPlace = msgBuff[ 1 ];
						//int	stop = 1;
						if ( ! (((tensPlace == 'I') && (onesPlace >= 'A')) || (tensPlace > 'I')) )
						{
							StringS  badVal( instrumentId.revisionId().c_str() );
							IntS 	 slotVal( slot );
							snprintf( msgBuff, buffSize, "Invalid board revision found for DIGHB board variation 3" );
							UTL_ReportError( UTL_ERR_GENERIC_OK_DIALOG, msgBuff, _hw_type, "Revision", badVal, "Slot", slotVal, __FILE__, __LINE__ );
						}
					}
				}

                LoadEEpromSwitchCountData(slot);
                BuildShadowRegisters(slot);
                _firstResourcePerSlot[slot] = inst.getBaseRsrc();
			}

		}
	}

    _switchCountDebugEnabled = getenv("DIGHB_DEBUG_SWITCH_COUNT");

	// determine program type (apps or diag)
	_diag = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  PROGRAM TYPE = %s", IsDiag() ? "DIAG" : "APPS");

	// if runtime 
	if (UTL_DRIVER_MODE_RUNTIME ==  driver_mode)
	{
		// create new resource descriptor
		DIGHB_RESOURCE_DESCRIPTOR* resource = new DIGHB_RESOURCE_DESCRIPTOR(UTL_HWTYPE_DIGHB, LTXC::DIGHB::CHANNELS_PER_BOARD, 1, 1, EVc_AnalogPin);
		if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  RESOURCE DESCRIPTOR CREATED");

		// add hardware types
		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType = _hw_type;
		boardInfo.BoardName    = (tester == "PHX" ? "PHX_DIGHB" : "DIGHB");
		boardInfo.PartNumber   = (tester == "PHX" ? "974-1687" : "974-1616");
		boardInfo.Revision     = "";
		boardInfo.MinVariation = 0;
		boardInfo.MaxVariation = 255;
		resource->AddHardwareType(_hw_type, boardInfo);
		if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  HARDWARE TYPE ADDED = %d (%s)", _hw_type, IU_NAME_DIGHB);

		// register descriptor with resource manager
		std::vector< std::string > prefixes;
		prefixes.push_back("DIG");
	    	resource->SetPrefixes(prefixes);
		RegisterResource(resource);
		if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  RESOURCE DESCRIPTOR REGISTERED");
	}

		// property modes
		UTL_PROPERTY_DESCRIPTION CACHE       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ |                              UTL_PROPERTY_WITHOUT_VALIDATE);
		UTL_PROPERTY_DESCRIPTION CACHE_VALID = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ                                                             );  
		UTL_PROPERTY_DESCRIPTION NO_SUPPORT  = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION READ        = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION READ_VALID  = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE                                );  
		UTL_PROPERTY_DESCRIPTION WRITE       = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION WRITE_CACHE = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_READ |                              UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION WRITE_VALID = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE                                );  

		// cache size
        unsigned short size = LTXC::DIGHB::CHANNELS_PER_BOARD;
        LTXC::Core::Resource dighbRsrcs("DIGHB_ALL");
        size *= dighbRsrcs.getInstrTypeInfo().getInstrumentList().size(); // Make cache support all our boards

		// cache properties (have to be created first)
		RegisterProperty(DIGHBCarrier                  = new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_CARRIER,                     CACHE, size, 0.0)); 
		RegisterProperty(DIGHBCarrierRead              = new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_CARRIER_READ,                CACHE, size, 0.0)); 
		RegisterProperty(DIGHBConnectStateCOAX1        = new UTL_DIGHB_PR_CONNECT_STATE_COAX            (UTL_DSP_PR_CONNECT_STATE_COAX1,         CACHE, size));
		RegisterProperty(DIGHBConnectStateCOAX2        = new UTL_DIGHB_PR_CONNECT_STATE_COAX            (UTL_DSP_PR_CONNECT_STATE_COAX2,         CACHE, size));
		RegisterProperty(DIGHBConnectStateCOAX3        = new UTL_DIGHB_PR_CONNECT_STATE_COAX            (UTL_DSP_PR_CONNECT_STATE_COAX3,         CACHE, size));
		RegisterProperty(DIGHBConnectStateCOAX4        = new UTL_DIGHB_PR_CONNECT_STATE_COAX            (UTL_DSP_PR_CONNECT_STATE_COAX4,         CACHE, size));
		RegisterProperty(DIGHBConverterRate            = new UTL_DIGHB_PR_CONVERTER_RATE                (UTL_DSP_PR_CONVERTER_RATE,              CACHE_VALID, size)); 
		RegisterProperty(DIGHBConverterSelection       = new UTL_DIGHB_PR_CONVERTER_SELECTION           (UTL_DSP_PR_CONVERTER_SELECTION,         CACHE_VALID, size)); 
		RegisterProperty(DIGHBDecimationRatio          = new UTL_DIGHB_PR_DECIMATION_RATIO              (UTL_DSP_PR_DECIMATION_RATIO,            CACHE_VALID, size)); 
		RegisterProperty(DIGHBDecimationRatioRead      = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_DECIMATION_RATIO_READ,       CACHE, size, 1)); 
		RegisterProperty(DIGHBDownconversionStatus     = new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_DOWNCONVERSION_STATUS,       CACHE, size, false));
		RegisterProperty(DIGHBEnableUTPSync            = new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_ENABLE_UTP_SYNC,             CACHE, size, false));
		RegisterProperty(DIGHBEnvelopePowerHold        = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_ENVELOPE_POWER_HOLD,         CACHE, size, 0)); 
		RegisterProperty(DIGHBEnvelopePowerRatio       = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_ENVELOPE_POWER_RATIO,        CACHE, size, 1)); 
		RegisterProperty(DIGHBEnvelopePowerSet         = new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_ENVELOPE_POWER_SET,          CACHE, size, false)); 
		RegisterProperty(DIGHBEnvelopePowerWindow      = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_ENVELOPE_POWER_WINDOW,       CACHE, size, 1)); 
		RegisterProperty(DIGHBEnvelopeTriggerEdge      = new UTL_DIGHB_PR_ENVELOPE_TRIGGER_EDGE         (UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,       CACHE_VALID, size)); 
		RegisterProperty(DIGHBEnvelopeTriggerFilter    = new UTL_DIGHB_PR_ENVELOPE_TRIGGER_FILTER       (UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER,     CACHE, size)); 
		RegisterProperty(DIGHBEnvelopeTriggerThreshold = new UTL_DIGHB_PR_ENVELOPE_TRIGGER_THRESHOLD    (UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD,  CACHE, size)); 
		RegisterProperty(DIGHBFilter                   = new UTL_DIGHB_PR_FILTER                        (UTL_DSP_PR_FILTER,                      CACHE_VALID, size));
		RegisterProperty(DIGHBFilterFrequency          = new UTL_DIGHB_PR_FILTER_FREQUENCY              (UTL_DSP_PR_FILTER_FREQUENCY,            CACHE, size));
		RegisterProperty(DIGHBIF                       = new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_IF,                          CACHE, size, 0.0)); 
		RegisterProperty(DIGHBIFRead                   = new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_IF_READ,                     CACHE, size, 0.0)); 
		RegisterProperty(DIGHBInvalidMeasureValue      = new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_INVALID_MEASURE_VALUE,       CACHE, size, UTL_FAIL_VALUE)); 
		RegisterProperty(DIGHBLoopCount                = new UTL_DIGHB_PR_LOOP_COUNT                    (UTL_DSP_PR_LOOP_COUNT,                  CACHE_VALID, size)); 
		RegisterProperty(DIGHBLowPrecisionMode         = new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_LOW_PRECISION_MODE,          CACHE, size, false)); 
		RegisterProperty(DIGHBPoints                   = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_POINTS,                      CACHE_VALID, size, 1)); 
		RegisterProperty(DIGHBSampleRate               = new UTL_DIGHB_PR_SAMPLE_RATE                   (UTL_DSP_PR_SAMPLE_RATE,                 CACHE_VALID, size));
		RegisterProperty(DIGHBSelectedPatternName      = new UTL_PROPERTY_STRING_PM1D                   (UTL_DSP_PR_SELECTED_PATTERN_NAME,       CACHE, size, ""));
		RegisterProperty(                                new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_SYNCHRONIZE_DDC,             CACHE, size, false));
		RegisterProperty(DIGHBTimeout                  = new UTL_DIGHB_PR_TIMEOUT                       (UTL_DSP_PR_TIMEOUT,                     CACHE_VALID)); 
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (UTL_DSP_PR_TRIGGER_SOURCE_START,        CACHE_VALID, size, DSP_TRIGGER_SYNCBUS)); 
		RegisterProperty(DIGHBTriggerStatusEnvelope    = new UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE,     CACHE, size, CONNECT_OFF));
		RegisterProperty(DIGHBTriggerStatusStart       = new UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (UTL_DSP_PR_TRIGGER_STATUS_START,        CACHE, size, CONNECT_OFF));
		RegisterProperty(DIGHBTriggerSyncrefStart      = new UTL_PROPERTY_STRING_PM1D                   (UTL_DSP_PR_TRIGGER_SYNCREF_START,       CACHE, size, ""));
		RegisterProperty(DIGHBTriggerSynclineStart     = new UTL_PROPERTY_INT_PM1D                      (UTL_DSP_PR_TRIGGER_SYNCLINE_START,      CACHE, size, -1));
		RegisterProperty(DIGHBUTPAverages              = new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_UTP_AVERAGES,                CACHE, size, 1));

		// write properties
		RegisterProperty(                                new UTL_DIGHB_PR_CONNECT                       (UTL_DSP_PR_CONNECT,                     WRITE_VALID));
		RegisterProperty(                                new UTL_DIGHB_PR_DOWNCONVERSION                (UTL_DSP_PR_DOWNCONVERSION,              WRITE)); 
		RegisterProperty(                                new UTL_DIGHB_PR_FIR_FILTER                    (UTL_DSP_PR_FIR_FILTER,                  WRITE, size));
		RegisterProperty(                                new UTL_DIGHB_PR_FIR_FILTER_LOAD               (UTL_DSP_PR_FIR_FILTER_LOAD,             WRITE));
		RegisterProperty(                                new UTL_DIGHB_PR_GENERATE_TRIGGERS             (UTL_DSP_PR_GENERATE_TRIGGERS,           WRITE));
		RegisterProperty(DIGHBInitialize               = new UTL_DIGHB_PR_INITIALIZE                    (UTL_DSP_PR_INITIALIZE,                  WRITE));
		RegisterProperty(                                new UTL_DIGHB_PR_PREPARE                       (UTL_DSP_PR_PREPARE,                     WRITE_VALID));
		RegisterProperty(DIGHBReadSetup                = new UTL_DIGHB_PR_READ_SETUP                    (UTL_DSP_PR_READ_SETUP,                  WRITE)); 
		RegisterProperty(                                new UTL_DIGHB_PR_START                         (UTL_DSP_PR_START,                       WRITE));
		RegisterProperty(                                new UTL_DIGHB_PR_STOP                          (UTL_DSP_PR_STOP,                        WRITE));
		RegisterProperty(                                new UTL_DIGHB_PR_TRIGGER_CONNECT               (UTL_DSP_PR_TRIGGER_CONNECT,             WRITE_VALID));
		RegisterProperty(                                new UTL_DIGHB_PR_WAVEFORM                      (UTL_DSP_PR_WAVEFORM,                    WRITE)); 
		RegisterProperty(DIGHBWaveformRead             = new UTL_DIGHB_PR_WAVEFORM_READ                 (UTL_DSP_PR_WAVEFORM_READ,               WRITE_VALID)); 
		RegisterProperty(                                new UTL_DIGHB_PR_TUNING_WORD                   (UTL_DSP_PR_TUNING_WORD,                 WRITE_VALID));
		RegisterProperty(                                new UTL_DIGHB_PR_TRIGGER_DELAY                 (UTL_DSP_PR_TRIGGER_DELAY,               WRITE_CACHE, size)); 
		RegisterProperty(                                new UTL_DIGHB_PR_REGISTER                      (UTL_DSP_PR_REGISTER,                    WRITE));
		RegisterProperty(                                new UTL_DIGHB_PR_CAPTURE_STATUS                (UTL_DSP_PR_CAPTURE_STATUS,              WRITE));
		RegisterProperty(DIGHBClockParams              = new UTL_DIGHB_PR_CLOCK_PARAMS                  (UTL_DSP_PR_CLOCK_PARAMS,                WRITE_VALID));
		RegisterProperty(                                new UTL_DIGHB_PR_CALC_CAPTURE_TIME             (UTL_DSP_PR_CALC_CAPTURE_TIME,           WRITE));
		// read properties
		RegisterProperty(                                new UTL_DIGHB_PR_ENVELOPE_POWER                (UTL_DSP_PR_ENVELOPE_POWER,              READ, size)); 
		RegisterProperty(                                new UTL_DIGHB_PR_OVERRANGE                     (UTL_DSP_PR_OVERRANGE_FLAG,              READ, size)); 
		RegisterProperty(                                new UTL_DIGHB_PR_WAIT                          (UTL_DSP_PR_WAIT,                        READ, size)); 
		RegisterProperty(DIGHBWaveformData             = new UTL_DIGHB_PR_WAVEFORM_DATA                 (UTL_DSP_PR_WAVEFORM_DATA,               READ)); 
		RegisterProperty(                                new UTL_DIGHB_PR_WAVEFORM_SETUP_READ           (UTL_DSP_PR_WAVEFORM_SETUP_READ,         READ_VALID));
		// properties not supported
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_FILTER_TYPE>    (UTL_DSP_PR_BAND_REJECT_FILTER,          NO_SUPPORT, size, DSP_FILTER_BYPASS)); 
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>         (UTL_DSP_PR_CONFIGURATION,               NO_SUPPORT, size, DSP_CONFIG_DIRECT));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX1,          NO_SUPPORT, size, DSP_MODE_SE));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX2,          NO_SUPPORT, size, DSP_MODE_SE));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX3,          NO_SUPPORT, size, DSP_MODE_SE));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX4,          NO_SUPPORT, size, DSP_MODE_SE));
		RegisterProperty(                                new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_DUT_IMPEDANCE,               NO_SUPPORT, size, 0.0));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>       (UTL_DSP_PR_FUNCTION,                    NO_SUPPORT, size, DSP_FUNCTION_AC));
		RegisterProperty(                                new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_LOW_SAMPLING_MODE,           NO_SUPPORT, size, false)); 
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>     (UTL_DSP_PR_RESOLUTION,                  NO_SUPPORT, size, DSP_RESOLUTION_HS));
		RegisterProperty(                                new UTL_PROPERTY_STRUCT_PINML                  (UTL_DSP_PR_SAMPLE_CLOCK,                NO_SUPPORT));
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF>      (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,      NO_SUPPORT, size, DSP_CLOCK_REF_AUTO)); 
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>   (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,         NO_SUPPORT, size, DSP_CLOCK_INTERNAL)); 
		RegisterProperty(                                new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_SAMPLES_PER_POINT,           NO_SUPPORT, size, 1)); 
		RegisterProperty(                                new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>  (UTL_DSP_PR_TRIGGER_EVENT_START,         NO_SUPPORT, size, DSP_TRIGGER_RISING));
		RegisterProperty(                                new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_FIR_FILTER_SAMPLES,          NO_SUPPORT, size, LTXC::DIGHB::FIR_FILTER_SAMPLES));

	  if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  PROPERTIES REGISTERED");

		// diag properties
		if (IsDiag())
		{
			RegisterProperty(new UTL_DIGHB_PR_RELAY    			(UTL_DSP_PR_RELAY,    		WRITE));
			RegisterProperty(new UTL_DIGHB_PR_TEST_PATTERN	(UTL_DSP_PR_TEST_PATTERN,	WRITE));
			if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  DIAG PROPERTIES REGISTERED");
		}

		// get instance of property manager
		DSPPM = GetPropertyManager();
		if (!DSPPM)
			printf("***** DIGHB: FAILED TO ACCESS DSP PROPERTY MANAGER");

		// get instance of waveform manager
		UTLWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
		if (!UTLWM)
			printf("***** DIGHB: FAILED TO ACCESS WAVEFORM MANAGER");

		// get instance of delay manager
		UTLDM = UTL_DELAY_MANAGER::GetDelayManager();
		if (!UTLDM)
			printf("***** DIGHB: FAILED TO ACCESS DELAY MANAGER");

		//  register the GDT instrument for the hardware type
		RegisterGDTInstrument(new DIGHB_GDT(GetHardwareType()));
		if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  GDT REGISTERED");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::ProcessEvent(event=%d)", driver_event);

	// process events
	switch (driver_event)
	{
		case UTL_DRIVER_EVENT_POWER_CYCLED:
		case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
		case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
		    WriteEEpromSwitchCountData();
			InitializeEntirePropertyCache();
			InitializeAllBoards();
			break;

		default:                                                                        
			break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::InitializeAllBoards()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::InitializeAllBoards()
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::InitializeAllBoards()");

	// get hardware context, register and resource objects
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");
	Core::Resource dighb_resources(dmdx ? "PHX_DIGHB" : "DIGHB");

	// initialize all boards
	DIGHBInitialize->WriteInit(hwc, reg, dighb_resources);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::InitializeEntirePropertyCache ()
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::InitializeEntirePropertyCache()");

	// initialize cache
	for (short id = 0 ; id < GetPropertiesNum() ; id++)
		if (GetProperty (id))
			GetProperty(id)->InitializeCache();
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "  CACHE INITIALIZED");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool& ok_to_unload)
{
	// trace
	if (DIGHBDBG) Debug(DEBUG_POWER_UP, "DIGHB_DRIVER::SetBoardIDs()");

	// add board
	ok_to_unload = true;
	std::string tester(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (!tester.empty() && (!tester.compare("PHX") || !tester.compare("Xseries")))
	{
		std::string board;
		if (!tester.compare("PHX"))
			board = tester + '_';
		board += UTL_HWTYPE_DIGHB;
		UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, board.c_str());
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::SetResource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::SetResource(Core::Register& reg, const Core::Resource& res, unsigned boardChannel)
{
	reg.setResource(res);
	
	_curResourceName = res.getRegisterBus().getName(false);
    _curResourceSlot = res.getSlotId();
    _curResourceChannel = boardChannel;

	if (DIGHBDBG) 
		if (DIGHBDBG & DEBUG_REGISTERS) 
		{
			stringstream ss;
			ss << res;
			_res = ss.str();
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::Write(Core::Register& reg, const unsigned short address, const unsigned int value)
{
    // updates Shadow Register and Current Switch Count if writing to relay switches REL_CHN register
    UpdateSwitchCount (_curResourceSlot, _curResourceChannel, address, value);

	reg.write(address, value);
	if (DIGHBDBG) Debug(DEBUG_REGISTERS, "      W[%04X]=%08X (%s)", address, value, (const char*)_res.c_str());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int DIGHB_DRIVER::Read(Core::Register& reg, const unsigned short address)
{
	unsigned int value = reg.read(address);
	if (DIGHBDBG) Debug(DEBUG_REGISTERS, "      R[%04X]=%08X (%s)", address, value, (const char*)_res.c_str());
	return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::GetSwitchCountMap()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::map<unsigned, std::vector<unsigned>>& DIGHB_DRIVER::GetSwitchCountMap ()
{
    return _switchCountMap;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::GetSwitchCountMap()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::map<SlotChannelAndRegister, unsigned>& DIGHB_DRIVER::GetShadowRegisterMap ()
{
    return _shadowRegisters;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::GetFirstResourcePerSlotMap()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::map<unsigned, unsigned>& DIGHB_DRIVER::GetFirstResourcePerSlotMap()
{
    return _firstResourcePerSlot;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::updateSwitchCount()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::UpdateSwitchCount (unsigned slot, unsigned boardChannel, unsigned reg, unsigned valueToWrite)
{
    auto slotChAndReg = SlotChannelAndRegister{slot, boardChannel, reg};
    auto chAndReg = ChannelAndRegister {boardChannel, reg};
    
    auto itShadow = GetShadowRegisterMap().find(slotChAndReg);  

    // if this slot/board channel/register not on the shadow register map, it's not being counted, skip
    if (itShadow == GetShadowRegisterMap().end())
        return;

    unsigned curRegisterVal = itShadow->second;
    unsigned bitsThatChanged = curRegisterVal ^ valueToWrite;

    if (_switchCountMap.find(slot) == _switchCountMap.end()) 
    {
        // should never get here, as _switchCountMap is initialized during driver load for each slot
        _switchCountMap[slot] = std::vector<unsigned>(DIGHB_NUM_RELAYS, 0);
    }

    if (bitsThatChanged != 0)
    {
        auto itSwitchList = DigHBRegisterSwitchMap.find(chAndReg);
        if (itSwitchList == DigHBRegisterSwitchMap.end())
            return;

        unsigned bitsThatChangedWeBitOn= 0;
        bool movedAnySwitch = false;

        std::vector<SwitchInfo> & switchesInRegister = itSwitchList->second;
        for (const auto& sw : switchesInRegister)
        {
            // if write enable bit for this switch is 1 && if register bit for this switch changed, then count
            if (sw.weBit & valueToWrite && sw.switchBit & bitsThatChanged)
            {
                // only count one direction, when switch being connected - from 0 to 1
                if (sw.switchBit & valueToWrite)
                    _switchCountMap[slot][sw.eepromIdx]++;
                
                movedAnySwitch = true;
                
                // mark all bits that changed and had a write enable bit on
                bitsThatChangedWeBitOn |= sw.switchBit;
                
                if (_switchCountDebugEnabled)
                {
                    std::cout << std::endl << "[DigHB: Slot" << slot << ", Ch:" << boardChannel << "] [Switch Moved! register=0x" << std::hex <<  reg 
                        << ", bit=0x" << sw.switchBit << std::dec << ",eepromIdx=" << sw.eepromIdx << "]" << std::endl;
                    std::cout << "[Value Before=0x" << std::hex << (curRegisterVal & sw.switchBit) << ", After=0x" 
                        << (valueToWrite & sw.switchBit) << "]" << std::endl;
                    std::cout << "[Switch: " << sw.description << "]" << std::endl;
                    
                    if (sw.switchBit & valueToWrite)
                        std::cout << "[New Count = " << std::dec << _switchCountMap[slot][sw.eepromIdx] << "]" << std::endl;
                    else
                        std::cout << "[Count = " << std::dec << _switchCountMap[slot][sw.eepromIdx] << "] (1 to 0 move, not counted)" 
                        <<  std::endl;
                }
            }
        }
        // new bit values we will be updating shadow register with 
        // ((bits that changed AND have their write enable bit on) & value being written)
        unsigned changedValues = bitsThatChangedWeBitOn & valueToWrite;

        // take current shadow reg value, first, clear all bits that changed and have their WE bit on
        unsigned newShadowRegister = curRegisterVal & (~bitsThatChangedWeBitOn);

        // then replace the cleared bits with the new bit values that are about to be written
        newShadowRegister |= changedValues;

        if (_switchCountDebugEnabled && movedAnySwitch)
        {
            std::cout << std::endl << "[DigHB: Slot" << slot << ", Ch:" << boardChannel << ", Reg= 0x" << std::hex << reg << "]" << std::endl;
            std::cout << "[Previous Shadow Register Value: 0x" << itShadow->second << "]" << std::endl;
            std::cout << "[New Shadow Register Value: 0x" << std::hex << newShadowRegister<< "]" << std::dec << std::endl;
        } 
        itShadow->second = newShadowRegister;
    }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::LoadEEpromSwitchCountData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Loads the switch count from the instrument's EEPROM for a given slot
//
// This function reads the switch count data from the EEPROM of the specified DIGHB instrument
// and updates the internal switch count map with the retrieved values.
//
void DIGHB_DRIVER::LoadEEpromSwitchCountData (unsigned slot)
{

        Core::Instrument *myInstr = getInstrumentObj(slot);
        if (!myInstr) 
        {
            logInstrumentNotFound(slot);    
            return;
        }

        Cosmos::ArrayOfOctet buf(DIGHB_NUM_RELAYS* sizeof(unsigned));
        
        if (!readSwitchCountFromEeprom(myInstr, buf))
        {
            std::cout << "Bad Access = true" << std::endl;
            Cosmos::BaseException::clearException();
        }
        unsigned* resultBuffer = reinterpret_cast<unsigned*>(buf.getBuffer());

        if (resultBuffer != nullptr)
            _switchCountMap[slot] = std::vector<unsigned> (resultBuffer, resultBuffer + DIGHB_NUM_RELAYS);
        else
            std::cerr << "Error: resultBuffer is nullptr after reading EEPROM for slot " << slot << "." << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::WriteEEpromSwitchCountData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Writes the current driver cache _switchCountMap to the EEPROM, executed during driver unload
//
void DIGHB_DRIVER::WriteEEpromSwitchCountData ()
{
    for (auto slotItr = _switchCountMap.begin() ; slotItr != _switchCountMap.end(); slotItr++)
    {
        unsigned slot = slotItr->first;
        Core::Instrument *myInstr = getInstrumentObj(slot);
        if (!myInstr) 
        {
            logInstrumentNotFound(slot);  
            continue;
        }
        
        writeSwitchCountToEeprom(slot, myInstr, slotItr->second);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::BuildShadowRegisters()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::BuildShadowRegisters(unsigned slot)
{
    // currently only shadow register support for REL_CHN register
    
    _shadowRegisters[SlotChannelAndRegister{slot, 1, REL_CHN}] = 0x0;
    _shadowRegisters[SlotChannelAndRegister{slot, 2, REL_CHN}] = 0x0;
    _shadowRegisters[SlotChannelAndRegister{slot, 3, REL_CHN}] = 0x0;
    _shadowRegisters[SlotChannelAndRegister{slot, 4, REL_CHN}] = 0x0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHB_DRIVER::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DIGHB_DRIVER::Debug(const unsigned short debug, const char *format, ...)
{
	// check flag
	if (DIGHBDBG & debug)
	{
		// format message
		va_list args;
		va_start(args, format);
		char str[1000];
		vsprintf(str, format, args);
		va_end(args);

		// show message
		if (DIGHBDBG & DEBUG_FILE)
		{
			char name[100];
			snprintf(name, 100, "%s/%s.log", getenv("HOME"), IU_NAME_DIGHB);
			FILE* log = fopen(name, "a+"); 
			fprintf(log, "%s\n", str); 
			fclose(log);
		}
		else
			printf("%s\n", str);
	}
}

#ifdef DIGHB_PLUGIN
//**************************************************************************************************
namespace {
    // DIGHB has been convert to a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class DIGHBFactory : public UTL_DRIVER_MANAGER::PluginFactory<DIGHB_DRIVER> {
    public:
        DIGHBFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<DIGHB_DRIVER>(DRIVER_NAME_DIGHB) {
            DIGHBDRV = static_cast<DIGHB_DRIVER*>(getDriver());
        }
        ~DIGHBFactory() {}
    };
    DIGHBFactory dighbFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************
#else
extern "C" UTL_DRIVER* get_dighb_driver_instance()
{
  if (!DIGHBDRV)
    DIGHBDRV = new DIGHB_DRIVER();
  return DIGHBDRV;
}
#endif
