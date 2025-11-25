//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "hmm_gdt.h"
#include "config/xseries_hmm/HMM_HardwareDefines.h"
#include "hmm_module.h"
#include "hmm_hardware.h"
#include "hmm_driver.h"
using namespace mmWave_HMM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetGeneratorSettings() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void HMM_GDT_Instrument::GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level )
{ 
    frequency = HMM_HARDWARE::get().getLoGenerator()->getGen()->Frequency();
    level = HMM_HARDWARE::get().getLoGenerator()->getGen()->Level();
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetHmmIFFilter() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void  HMM_GDT_Instrument::GetHmmIFFilter( const RF_PORT chan, FloatS  &ifFilter, UnsignedS &filterType )
{ 
    // use the following types :
    //  0 : bypass
    //  2 : low pass

    ifFilter = 0.0;
    filterType = 0;
    const int instance = HMM_DRIVER::channelToInstance(chan);
    HMM_MODULE *pHmmMod = HMM_HARDWARE::get().getHmm()->getPortModule((RF_PORT)LTXC::Xseries::HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance));
    if ( pHmmMod != NULL )
    {
        RF_HMM_IF_FILTER filter = pHmmMod->GetIFFilter((RF_PORT)LTXC::Xseries::HMM_HARDWARE_DEFINES::instanceToHwModChan(instance)); 
        switch( filter )
        {
            case RF_HMM_IF_FILTER_GND :
                ifFilter = 0.0;
                filterType = 0;
                break;

            case RF_HMM_IF_FILTER_50MHz :
                ifFilter = 50.0e6;
                filterType = 1;
                break;

            case RF_HMM_IF_FILTER_200MHz :
                ifFilter = 200.0e6;
                filterType = 1;
                break;

            case RF_HMM_IF_FILTER_BYPASS :
                ifFilter = 800.0e6;
                filterType = 2;
                break;
            default:
                ifFilter = 0.0;
                filterType = 0;
                break;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetHmmIFDSA() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
double HMM_GDT_Instrument::GetHmmIFDSA(const RF_PORT chan)
{
    double dsa = 0.0;

    int instance = HMM_DRIVER::channelToInstance(chan);
    HMM_MODULE *pHmmMod = HMM_HARDWARE::get().getHmm()->getPortModule((RF_PORT)LTXC::Xseries::HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance));
    if ( pHmmMod != NULL )
    {
        dsa = pHmmMod->GetDSA(LTXC::Xseries::HMM_HARDWARE_DEFINES::instanceToHwModChan(instance));
    }
    else
    {
        printf("\tNo HMM Module found\n");
    }

    return dsa;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetHmmInUse() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
bool  HMM_GDT_Instrument::GetHmmInUse( const RF_PORT portNum )
{ 
    return (UTL_RF_SETUP_MANAGER::GetRFSetupManager()->IsMeasureExtended());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::InitializeSpecific() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
namespace {
    enum HMM_GDT_PANEL {HMM_GDT_PANEL_PRIMARY};
    enum HMM_FILTER_TYPES {HMM_FILTER_GND = 0, HMM_FILTER_LOW_PASS = 1, HMM_FILTER_BYPASS = 2};
}

void HMM_GDT_Instrument::InitializeSpecific( void )
{ 
    SetPropertyEditable(RF_GDT_PR_LO_LEVEL, false); //Level is determined by the frequency

    // register all the GDT panels for the hardware type
    RegisterPanel( "HMM", HMM_GDT_PANEL_PRIMARY,     new UTL_GDT_PANEL( "Hmm Module", "hmm_gdt_module.xml",    "RF Hmm Module",      GetHardwareType() ) ); 

    // register all possible enum values for this physical GDT instrument

    // HMM IF filter
    //
    StringS1D  hmmIfFilter( 3 ) ;
    hmmIfFilter[ HMM_FILTER_GND ] = "RF_FILTER_GND";
    hmmIfFilter[ HMM_FILTER_LOW_PASS ] = "RF_FILTER_LOW_PASS";
    hmmIfFilter[ HMM_FILTER_BYPASS ] = "RF_FILTER_BYPASS";
    LoadEnums( RF32_GDT_PR_HMM_IF_FILTER_TYPE, hmmIfFilter );
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::ApplyProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void HMM_GDT_Instrument::ApplyProperties(const PinM& Pin)
{
    FloatS hmmIfFrequency = GetPropertyValueFloatS(RF32_GDT_PR_HMM_IF_FILTER, Pin);
    if (PropertyHasNewValue(RF32_GDT_PR_HMM_IF_FILTER, Pin))
    {
        utl_IPinML iPins(UTL_GetInternalPinML(Pin));
        utl_IPinMLIter iPin(iPins.Begin());
        const int instance(iPin->GetInstance());

        RF_HMM_IF_FILTER IFfilt;
        if  (hmmIfFrequency == 0.0)
            IFfilt = RF_HMM_IF_FILTER_GND;
        else if  (hmmIfFrequency <= 50e6)
            IFfilt = RF_HMM_IF_FILTER_50MHz;
        else if (hmmIfFrequency <= 200e6)
            IFfilt = RF_HMM_IF_FILTER_200MHz;
        else
            IFfilt = RF_HMM_IF_FILTER_BYPASS; 

        HMM_MODULE *pHmmMod = HMM_HARDWARE::get().getHmm()->getPortModule((RF_PORT)LTXC::Xseries::HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance));
        pHmmMod->SetIFFilter(IFfilt, (instance & 1) ? RF_PORT_2 : RF_PORT_1);
    }

    if (PropertyHasNewValue(RF_GDT_PR_LO_FREQUENCY, Pin) || PropertyHasNewValue(RF_GDT_PR_LO_LEVEL, Pin) )
    {
        const FloatS hmmLoFrequency = GetPropertyValueFloatS(RF_GDT_PR_LO_FREQUENCY, Pin);
	HMM_HARDWARE::get().getLoGenerator()->SetupLOGenerator(0, hmmLoFrequency);
    }
}

