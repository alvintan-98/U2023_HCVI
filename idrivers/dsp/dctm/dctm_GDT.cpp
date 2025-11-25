//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_GDT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// C++
#include <math.h>

// unison
#include <UnisonDriver.h>

// dctm
#include "dctm_properties.h"
#include "dctm_pincheck.h"

// IDrivers
#include "Dctm/Dctm.h"

// lc-comp/core/testerbus

#include "config/phx_dctm/DCTM_MatrixDefines.h"

extern Dctm* DCTMIDRV;
extern UTL_PROPERTY_MANAGER* DCTMPM;

#define NO_SELECTED_WAVEFORM            "------------------------"
#define NO_SELECTED_WAVELET             NO_SELECTED_WAVEFORM
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

#define OTHER_PIN(A) ((A) ^ 1)

// #define DCTM_MSR(A) (((((A) - 1) / 2) % 2) == 1)

namespace {
	// Pin/Cache indexer for the OSPREY/DiamondX DCTMx instrument.
	//  This has multiple dut connections for every instrument channel.
   	class DCTMxGDTPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
		const LTXC::Core::InstrumentTypeInfo &_typeInfo;
	public:
		DCTMxGDTPinIndexer(const LTXC::Core::InstrumentTypeInfo &tInfo): _typeInfo(tInfo) {}
		~DCTMxGDTPinIndexer() {}

		static int ItemsPerInstr() {
			return LTXC::Phoenix::DCTM_MatrixDefines::ChanSize;
		}

		int GetPinInstance(const utl_PinSRec &ps) const {
			const LTXC::Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
			int instance(LTXC::Phoenix::DCTM_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
			instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr()) + 1;
			return instance;
		}

		int GetNumInstances(int numInstances) const {
			int num(_typeInfo.getInstrumentList().size() * ItemsPerInstr());
			return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
		}

	private: // Disallow copies of any kind;
		DCTMxGDTPinIndexer(const DCTMxGDTPinIndexer&);
		DCTMxGDTPinIndexer &operator=(const DCTMxGDTPinIndexer&);
	};
	const UTL_PROPERTY_PINBASE_INDEXER *dctmGDTIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
}

bool DCTM_MSR(int instance)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return false; // no tester type found (when no user_config)

    if (!testerType.compare("Xseries")) // legacy tester
    {
    	return ((instance / 2) % 2) == 1;
    }
    else if (!testerType.compare("PHX")) // PHX tester
    {
    	return (((instance / 8) % 2) == 0);
    }

    return false;
}

int BASE_INSTANCE(int instance/*, int index*/)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return instance; // no tester type found (when no user_config)

	int num = 4;

	/*
    if (!testerType.compare("PHX"))
    {
		num = 20;
		if (((index / 16) % 2) == 1)
			num = 22;
    }
    */

    return ((instance / num) * num) + 1;
}

//#define TRACE_DSP_GDT		1               // Define to enable GDT tracing, don't define to disable GDT tracing

bool DEBUG_FLAG =  false;
//bool DEBUG_FLAG =  true;

#define dcout if (DEBUG_FLAG) std::cout
#define dprintf if (DEBUG_FLAG) printf

PinM dctm_dyn__hf, dctm_dyn__lf, dctm_dyn__mh, dctm_dyn__ml;

    int DC_Relay_Props[DCTM_DC_RELAY_NUM] = {
        DSP_DCTM_GDT_PR_RELAY_BMH_DMHD,
        DSP_DCTM_GDT_PR_RELAY_BML_DMLD,
        DSP_DCTM_GDT_PR_RELAY_DSHS_BHS,
        DSP_DCTM_GDT_PR_RELAY_DSHF_BHF,
        DSP_DCTM_GDT_PR_RELAY_DSLF_BLF,
        DSP_DCTM_GDT_PR_RELAY_DSLS_BLS,
        DSP_DCTM_GDT_PR_RELAY_DSDZ_BDZ,
        DSP_DCTM_GDT_PR_RELAY_AB_BML,
        DSP_DCTM_GDT_PR_RELAY_AB_BHF,
        DSP_DCTM_GDT_PR_RELAY_AB_BMH,
        DSP_DCTM_GDT_PR_RELAY_AB_BLF,
        DSP_DCTM_GDT_PR_RELAY_DMHD_DMHP,
        DSP_DCTM_GDT_PR_RELAY_DMHP_DMLP,
        DSP_DCTM_GDT_PR_RELAY_DMLD_DMLP ,
        -1,
        DSP_DCTM_GDT_PR_RELAY_DMLP_DSDZ,
        DSP_DCTM_GDT_PR_RELAY_DSLS_DMLP,
        DSP_DCTM_GDT_PR_RELAY_DSHS_DMHP,
        -1,
        -1,
        -1,
        -1,
        DSP_DCTM_GDT_PR_RELAY_DSHF_DSHS,
        DSP_DCTM_GDT_PR_RELAY_DSLF_DSLS,
        DSP_DCTM_GDT_PR_RELAY_DSDZ_GND,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        DSP_DCTM_GDT_PR_RELAY_AB1_AB12,
        DSP_DCTM_GDT_PR_RELAY_AB2_AB12,
        DSP_DCTM_GDT_PR_RELAY_AB3_AB34,
        DSP_DCTM_GDT_PR_RELAY_AB4_AB34,
        DSP_DCTM_GDT_PR_RELAY_AB1_AB2,
        DSP_DCTM_GDT_PR_RELAY_AB3_AB4,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1,
        -1
    };

    int AC_Relay_Props[DCTM_AC_RELAY_NUM] = {
        DSP_DCTM_GDT_PR_RELAY_AMH_MH,
        DSP_DCTM_GDT_PR_RELAY_AML_ML,
        DSP_DCTM_GDT_PR_RELAY_AHF_HF,
        DSP_DCTM_GDT_PR_RELAY_ALF_LF,
        DSP_DCTM_GDT_PR_RELAY_ADZ_DZ,
        DSP_DCTM_GDT_PR_RELAY_AMH_DUT,
        DSP_DCTM_GDT_PR_RELAY_AML_DUT,
        DSP_DCTM_GDT_PR_RELAY_AHF_DUT,
        DSP_DCTM_GDT_PR_RELAY_ALF_DUT,
        DSP_DCTM_GDT_PR_RELAY_ACM_LF,
        DSP_DCTM_GDT_PR_RELAY_ANH_HF,
        DSP_DCTM_GDT_PR_RELAY_ANL_LF,
        DSP_DCTM_GDT_PR_RELAY_AMH_MX,
        DSP_DCTM_GDT_PR_RELAY_AML_MX,
        DSP_DCTM_GDT_PR_RELAY_AMH_AB,
        DSP_DCTM_GDT_PR_RELAY_AML_AB,
        DSP_DCTM_GDT_PR_RELAY_AHF_AB,
        DSP_DCTM_GDT_PR_RELAY_ALF_AB,
        DSP_DCTM_GDT_PR_RELAY_AMX_GND,
        DSP_DCTM_GDT_PR_RELAY_AMX_DZ,
        DSP_DCTM_GDT_PR_RELAY_AMX_CM,
        DSP_DCTM_GDT_PR_RELAY_ADZ_GND,
        -1,
        -1,
        -1,
        -1,
        DSP_DCTM_GDT_PR_RELAY_AAB1_DAB1,
        DSP_DCTM_GDT_PR_RELAY_AAB2_DAB2,
        DSP_DCTM_GDT_PR_RELAY_AAB3_DAB3,
        DSP_DCTM_GDT_PR_RELAY_AAB4_DAB4,
        DSP_DCTM_GDT_PR_RELAY_AAB1_AAB2,
        DSP_DCTM_GDT_PR_RELAY_AAB3_AAB4,
        DSP_DCTM_GDT_PR_RELAY_DAB1_AB1,
        DSP_DCTM_GDT_PR_RELAY_DAB2_AB2,
        DSP_DCTM_GDT_PR_RELAY_DAB3_AB3,
        DSP_DCTM_GDT_PR_RELAY_DAB4_AB4
    };



std::list< std::string > DCTMWaveforms[2];

StringS1D GetDCTMWaveforms(bool source)
{
	// build S1D list from std list
	unsigned short num_waves = DCTMWaveforms[source].size();
	StringS1D waveforms(num_waves);
	short i;
	std::list < std::string >::iterator iter;
	for (iter = DCTMWaveforms[source].begin(), i = 0 ; i < num_waves ; iter++, i++)
			waveforms[i] = iter->c_str();
	return(waveforms);
}

// This routine sets the global pins to be the set of 4 pins associated with the
// instance passed in.
bool SetDctmPins(int instance, int site, int resource/*, int index*/)
    {
    int base_instance = BASE_INSTANCE(instance/*, index*/);
    int base_resource = resource - (instance - base_instance);
    int nsites = LoadedSites.GetLargestSite();
    std::vector<int> cpmuIPinsV(nsites + 1, -1);
    std::string pinName;

    bool success = true;

    pinName.assign("__dctm_dyn__hf");
    cpmuIPinsV[site] = base_resource++;
    dctm_dyn__hf = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
//     dcout << "Setting __dctm_dyn__hf to resource " << cpmuIPinsV[site] << std::endl;
    if (!dctm_dyn__hf.Valid())
        {
        success = false;
        }

    pinName.assign("__dctm_dyn__lf");
    cpmuIPinsV[site] = base_resource++;
    dctm_dyn__lf = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
//     dcout << "Setting __dctm_dyn__lf to resource " << cpmuIPinsV[site] << std::endl;

    if (!dctm_dyn__lf.Valid())
        {
        success = false;
        }

    pinName.assign("__dctm_dyn__mh");
    cpmuIPinsV[site] = base_resource++;
    dctm_dyn__mh = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
//     dcout << "Setting __dctm_dyn__mh to resource " << cpmuIPinsV[site] << std::endl;

    if (!dctm_dyn__mh.Valid())
        {
        success = false;
        }

    pinName.assign("__dctm_dyn__ml");
    cpmuIPinsV[site] = base_resource++;
    dctm_dyn__ml = UTL_AllocateDynamicPin(pinName, cpmuIPinsV);
//     dcout << "Setting __dctm_dyn__ml to resource " << cpmuIPinsV[site] << std::endl;

    if (!dctm_dyn__ml.Valid())
        {
        success = false;
        }
    return(success);
    }


bool ReleaseDctmPins()
    {
    bool release_ok = true;

    if (!UTL_DeallocDynamicPin(dctm_dyn__hf))
        release_ok = false;

    if (!UTL_DeallocDynamicPin(dctm_dyn__lf))
        release_ok = false;

    if (!UTL_DeallocDynamicPin(dctm_dyn__mh))
        release_ok = false;

    if (!UTL_DeallocDynamicPin(dctm_dyn__ml))
        release_ok = false;

    return (release_ok);
    }

DSPFunctionM1D TmpSetFunction (const PinML& Pins, DSPFunctionS fct)
    {
   
    DSPFunctionM1D orig_fct = UTL::DSP.GetFunction(Pins);

    UTL::DSP.SetFunction(Pins, fct);
    return (orig_fct);
    }

void TmpRestoreFunction(const PinML& Pins, const DSPFunctionM1D fct)
    {
    // Return the functions
    int pindex = 0;
    for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); ++pinIter, ++pindex)
        {
        DSPFunctionS one_fct = fct[UTL_SiteInfo::GetFirstActiveSite()][pindex];
        UTL::DSP.SetFunction((*pinIter), one_fct);
        }
    }





//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
//   
//  GDT Class
//
//  Define the GDT class here to be used up by this physical driver
//
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

void DCTM_GDT_Instrument::InitializeSpecific(void)
    {
    const char *xmlFileAC = "DCTM_AC.xml";
    const char *xmlFileDC = "DCTM_DC.xml";

    dprintf( "\n *****     Initialize Specific DCTM_GDT_Instrument\n" );

    //
    //register the GDT panel for the hardware type
    //
    /*
    RegisterPanel("dctm", DSP_GDT_PANEL_DCTM_DC, new UTL_GDT_PANEL("GDT_DCTM_DC_Link", xmlFileDC, "DCTM_DC", GetHardwareType()));
    RegisterPanel("dctm", DSP_GDT_PANEL_DCTM_AC, new UTL_GDT_PANEL("GDT_DCTM_AC_Link", xmlFileAC, "DCTM_AC", GetHardwareType()));
    */
    switch( _instr_type )
    {
    case INSTR_TYPE_PHX_DC:
        RegisterPanel("dctm", 0, new UTL_GDT_PANEL("GDT_DCTM_DC_Link", xmlFileDC, "DCTM_DC", GetHardwareType()));
    	break;

    case INSTR_TYPE_PHX_AC:
        RegisterPanel("dctm", 0, new UTL_GDT_PANEL("GDT_DCTM_AC_Link", xmlFileAC, "DCTM_AC", GetHardwareType()));
    	break;

    default:
        RegisterPanel("dctm", DSP_GDT_PANEL_DCTM_DC, new UTL_GDT_PANEL("GDT_DCTM_DC_Link", xmlFileDC, "DCTM_DC", GetHardwareType()));
        RegisterPanel("dctm", DSP_GDT_PANEL_DCTM_AC, new UTL_GDT_PANEL("GDT_DCTM_AC_Link", xmlFileAC, "DCTM_AC", GetHardwareType()));
    	break;
    }

    //
    //register the all possible enum values for this physical GDT instrument
    //

    //DC Measure - Trigger
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_TRIGGER, 	0,   	"None",  DCTM_DC_MS_TRIGGER_NONE );	
    LoadEnum( DSP_DCTM_GDT_DMSR_TRIGGER, 	1,   	"SyncRef",  DCTM_DC_MS_TRIGGER_SYNC );	
    LoadEnum( DSP_DCTM_GDT_DMSR_TRIGGER, 	2,   	"Cpu",  DCTM_DC_MS_TRIGGER_SELF );	

    //DC Meter - Mode
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_CAPTURE_MODE, 	0,	"Average",  DCTM_DMSR_CAPTURE_MODE_AVERAGE );
    LoadEnum( DSP_DCTM_GDT_DMSR_CAPTURE_MODE, 	1,	"Sample",  DCTM_DMSR_CAPTURE_MODE_ACQUIRE );	

    //DC Meter - Connection
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	0,	"DISCONNECTED",          DCTM_DC_CONN_NONE );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	1,	"DUT DIFF REMOTE",       DCTM_DC_CONN_DUT_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	2,	"DUT PSEUDO DIFF",       DCTM_DC_CONN_DUT_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	3,	"DUT SE REMOTE Pos",     DCTM_DC_CONN_DUT_SE_POS );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	4,	"DUT SE REMOTE Neg",     DCTM_DC_CONN_DUT_SE_NEG );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	5,	"ABUS DIFF",             DCTM_DC_CONN_AB_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	6,	"ABUS PSEUDO DIFF",      DCTM_DC_CONN_AB_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	7,	"ABUS SE+",               DCTM_DC_CONN_AB_SE );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN, 	8,	"ABUS SE_SHORTED",       DCTM_DC_CONN_AB_SE_SHORT );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN,   9,	"LOOPBACK DIFF",         DCTM_DC_CONN_LOOP_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN,  10, 	"LOOPBACK PSEUDO DIFF",  DCTM_DC_CONN_LOOP_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN,  11,	"LOOPBACK SE Neg",       DCTM_DC_CONN_LOOP_SE_NEG );	
    LoadEnum( DSP_DCTM_GDT_DMSR_CONN,  12,	"LOOPBACK SE Pos",       DCTM_DC_CONN_LOOP_SE_POS );	

    //DC Meter - Filter
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_FILTER, 	0,	"BYPASS",  DCTM_DMSR_FILTER_BYPASS );	
    LoadEnum( DSP_DCTM_GDT_DMSR_FILTER, 	1,	"LOW PASS",  DCTM_DMSR_FILTER_LOWPASS_200KHZ );	

    //DC Meter - Range
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_RANGE, 	0,	"+/- 11V",  DCTM_DMSR_RANGE_11V );	
    LoadEnum( DSP_DCTM_GDT_DMSR_RANGE, 	1,	"+/- 200mV",  DCTM_DMSR_RANGE_200mV );	
    LoadEnum( DSP_DCTM_GDT_DMSR_RANGE, 	2,	"+/- 100mV",  DCTM_DMSR_RANGE_100mV );	
    LoadEnum( DSP_DCTM_GDT_DMSR_RANGE, 	3,	"+/- 20mV",  DCTM_DMSR_RANGE_20mV );	

    //DC Meter - Config
    //
    LoadEnum( DSP_DCTM_GDT_DMSR_MODE, 	0,	"DIRECT",  DCTM_DMSR_MODE_DIRECT );	
    LoadEnum( DSP_DCTM_GDT_DMSR_MODE, 	1,	"NULL",  DCTM_DMSR_MODE_NULL );	

    //DC Source - Range
    //
    LoadEnum( DSP_DCTM_GDT_DSRC_RANGE, 	0,	"+/- 11V",  DCTM_DSRC_RANGE_11V );	
    LoadEnum( DSP_DCTM_GDT_DSRC_RANGE, 	1,	"+/- 5.5V",  DCTM_DSRC_RANGE_5_5V );	
    LoadEnum( DSP_DCTM_GDT_DSRC_RANGE, 	2,	"+/- 2.75V",  DCTM_DSRC_RANGE_2_75V );	
    LoadEnum( DSP_DCTM_GDT_DSRC_RANGE, 	3,	"+/- 1.375V",  DCTM_DSRC_RANGE_1_375V );	

    //DC Source - Offset Mode
    //
    LoadEnum( DSP_DCTM_GDT_DSRC_OFFSET_MODE, 	0,   	"GROUND",  DCTM_DSRC_OFFSET_MODE_GND );	
    LoadEnum( DSP_DCTM_GDT_DSRC_OFFSET_MODE, 	1,   	"INTERNAL",  DCTM_DSRC_OFFSET_MODE_DAC );	

    //DC Source - Waveform
    //

    //DC Source - Trigger
    //
    LoadEnum( DSP_DCTM_GDT_DSRC_TRIGGER, 	0,   	"None",  DCTM_DC_SRC_TRIGGER_NONE );	
    LoadEnum( DSP_DCTM_GDT_DSRC_TRIGGER, 	1,   	"SyncRef",  DCTM_DC_SRC_TRIGGER_SYNC );	
    LoadEnum( DSP_DCTM_GDT_DSRC_TRIGGER, 	2,   	"Cpu",  DCTM_DC_SRC_TRIGGER_SELF );	

    //DC Source - Diff Mode
    //
    LoadEnum( DSP_DCTM_GDT_DSRC_DIFF_MODE, 	0,   	"PSEUDO DIFF",  DCTM_DSRC_DIFF_MODE_PSEUDO );	
    LoadEnum( DSP_DCTM_GDT_DSRC_DIFF_MODE, 	1,   	"FULL DIFF",  DCTM_DSRC_DIFF_MODE_FULL );	

    //DC Source - Connection
    //
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	0,	"DUT DIFF REMOTE",       DCTM_DC_CONN_DUT_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	1,	"DUT PSEUDO DIFF",       DCTM_DC_CONN_DUT_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	2,	"DUT SE REMOTE Neg",     DCTM_DC_CONN_DUT_SE_NEG );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	3,	"DUT SE REMOTE Pos",     DCTM_DC_CONN_DUT_SE_POS );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	4,	"ABUS DIFF",             DCTM_DC_CONN_AB_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	5,	"ABUS PSEUDO_DIFF",      DCTM_DC_CONN_AB_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	6,	"ABUS SE",               DCTM_DC_CONN_AB_SE );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN, 	7,	"ABUS SE_SHORTED",       DCTM_DC_CONN_AB_SE_SHORT );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN,   8,	"LOOPBACK DIFF",         DCTM_DC_CONN_LOOP_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN,   9, 	"LOOPBACK PSEUDO DIFF",  DCTM_DC_CONN_LOOP_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN,  10,	"LOOPBACK SE Neg",       DCTM_DC_CONN_LOOP_SE_NEG );	
    LoadEnum( DSP_DCTM_GDT_DSRC_CONN,  11,	"LOOPBACK SE Pos",       DCTM_DC_CONN_LOOP_SE_POS );	


    ////////////////////////////////////////////////////////////////////////////////
    //  AC
    ////////////////////////////////////////////////////////////////////////////////

    //AC Meter - Trigger
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_TRIGGER, 0, "None",    DCTM_AC_MS_TRIGGER_NONE );	
    LoadEnum( DSP_DCTM_GDT_AMSR_TRIGGER, 1, "Cpu",     DCTM_AC_MS_TRIGGER_CPU);
    LoadEnum( DSP_DCTM_GDT_AMSR_TRIGGER, 2, "SyncRef", DCTM_AC_MS_TRIGGER_SYNC);

    //AC Meter - Connection
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	0,   	"Disconnected",                 DCTM_AC_CONN_NONE );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	1,	"DUT DIFF",              DCTM_AC_CONN_DUT_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	2,	"DUT PSEUDO_DIFF",       DCTM_AC_CONN_DUT_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	3,	"DUT SE REMOTE",         DCTM_AC_CONN_DUT_SE );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	4,	"ABUS DIFF",             DCTM_AC_CONN_AB_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	5,	"ABUS PSEUDO_DIFF",      DCTM_AC_CONN_AB_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	6,	"ABUS SE REMOTE",        DCTM_AC_CONN_AB_SE );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN, 	7,	"ABUS SE REMOTE Short",  DCTM_AC_CONN_AB_SE_SHORT );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN,   8,	"LOOPBACK DIFF",            DCTM_AC_CONN_LOOP_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN,   9,	"LOOPBACK PSEUDO DIFF",     DCTM_AC_CONN_LOOP_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONN,  10,	"LOOPBACK SE REMOTE",       DCTM_AC_CONN_LOOP_SE );	

    //AC Meter - Filter
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_FILTER, 	0,	"BYPASS",    DCTM_AMSR_FILTER_BYPASS );	
    LoadEnum( DSP_DCTM_GDT_AMSR_FILTER, 	1,	"LOW PASS",  DCTM_AMSR_FILTER_LOWPASS_200KHZ );	

    //AC Meter - Clock
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_CLOCK, 	0,	"MSR",    DCTM_AC_MS_CLOCK_MEASURE );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CLOCK, 	1,	"SRC",    DCTM_AC_MS_CLOCK_SOURCE );	

    //AC Meter - Range
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_RANGE, 	0,	"+/- 16V",    DCTM_AMSR_RANGE_16V );	
    LoadEnum( DSP_DCTM_GDT_AMSR_RANGE, 	1,	"+/- 1.6V",   DCTM_AMSR_RANGE_1_6V );	
    LoadEnum( DSP_DCTM_GDT_AMSR_RANGE, 	2,	"+/- 160mV",  DCTM_AMSR_RANGE_0_16V );	

    //AC Meter - Config
    //
    LoadEnum( DSP_DCTM_GDT_AMSR_CONFIG,	0,	"DIRECT",  DCTM_AMSR_MODE_DIRECT );	
    LoadEnum( DSP_DCTM_GDT_AMSR_CONFIG,	1,	"NULL",    DCTM_AMSR_MODE_NULL );	

    //AC Source - Range
    //
    LoadEnum( DSP_DCTM_GDT_ASRC_RANGE, 	0,	"+/- 11V",     DCTM_ASRC_RANGE_11V );	
    LoadEnum( DSP_DCTM_GDT_ASRC_RANGE, 	1,	"+/- 5.5V",    DCTM_ASRC_RANGE_5_5V );	
    LoadEnum( DSP_DCTM_GDT_ASRC_RANGE, 	2,	"+/- 2.75V",   DCTM_ASRC_RANGE_2_75V );	
    LoadEnum( DSP_DCTM_GDT_ASRC_RANGE, 	3,	"+/- 1.375V",  DCTM_ASRC_RANGE_1_375V );	

    //AC Source - Waveform
    //

    //AC Meter - Trigger
    //
    LoadEnum( DSP_DCTM_GDT_ASRC_TRIGGER, 0, "None",    DCTM_AC_SRC_TRIGGER_NONE );	
    LoadEnum( DSP_DCTM_GDT_ASRC_TRIGGER, 1, "Cpu",     DCTM_AC_SRC_TRIGGER_CPU);
    LoadEnum( DSP_DCTM_GDT_ASRC_TRIGGER, 2, "SyncRef", DCTM_AC_SRC_TRIGGER_SYNC);

    //AC Source - Connection
    //
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	0,   	"Disconnected",                 DCTM_AC_CONN_NONE );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	1,	"DUT DIFF",              DCTM_AC_CONN_DUT_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	2,	"DUT PSEUDO DIFF",       DCTM_AC_CONN_DUT_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	3,	"DUT S _REMOTE",         DCTM_AC_CONN_DUT_SE );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	4,	"ABUS DIFF",             DCTM_AC_CONN_AB_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	5,	"ABUS PSEUDO DIFF",      DCTM_AC_CONN_AB_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	6,	"ABUS SE REMOTE",        DCTM_AC_CONN_AB_SE );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN, 	7,	"ABUS SE REMOTE Short",  DCTM_AC_CONN_AB_SE_SHORT );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN,   8,	"LOOPBACK DIFF",            DCTM_AC_CONN_LOOP_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN,   9,	"LOOPBACK PSEUDO DIFF",     DCTM_AC_CONN_LOOP_PSEUDO_DIFF );	
    LoadEnum( DSP_DCTM_GDT_ASRC_CONN,  10,	"LOOPBACK SE REMOTE",       DCTM_AC_CONN_LOOP_SE );	
    }

//-----------------------------------------------------------------------------
// Helper function that sets editability of control.  Currently it's set to do a non-pin based
// call to UTL_GDT_Instrument::SetEditable, but it should be changed to pin based when
// that core function is working in UTL_GDT_Instrument.
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}

//-----------------------------------------------------------------------------
// Creates the GDT properties. The enumerated lists are supposed to be loaded by the GDT infrastructure 
// from the physical drivers that will be responsible for the XML files when such a file is selected. 
// Registration of GDT properties requires an ID, name, type, units, editable flag and optional tool 
// tip and property check flags.
//-----------------------------------------------------------------------------
int DSP_DCTM_GDT_Instrument::Initialize()	
    {
#ifdef TRACE_DSP_GDT
    dprintf("TRACE[DSP_DCTM_GDT]=> Entering DSP_DCTM_GDT_Instrument::Initialize()...\n");
#endif
    
    //============================================================
    // DCTM DC Properties
    //============================================================
    RegisterProperty(DSP_DCTM_GDT_DMSR_WAVE_NAME,                  new EVD_GDTProperty("DMSR_WAVE_NAME",    GDT_PROPERTY_TYPE_ENUM,   NULL,  READ_ONLY,  "Lists all valid waveforms defined for instrument", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_HI,                  new EVD_GDTProperty("DMSR_CAPTURE_HI",    GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture High", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_HI_LO,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_HI_LO", GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture Differential", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_LO,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_LO",    GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture Low", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_FILTER,      new UTL_GDT_PROPERTY("DMSR_FILTER",        GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Filter", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_RANGE,      new UTL_GDT_PROPERTY("DMSR_RANGE",         GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Range", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_POINTS,      new UTL_GDT_PROPERTY("DMSR_POINTS",        GDT_PROPERTY_TYPE_INT,   NULL, READ_ONLY,  "Points", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_MODE,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_MODE",  GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Capture Mode", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_SAMPLES,      new UTL_GDT_PROPERTY("DMSR_SAMPLES",       GDT_PROPERTY_TYPE_INT,   NULL, READ_ONLY,  "Samples to Average/Acquire", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_DELAY,      new UTL_GDT_PROPERTY("DMSR_DELAY",         GDT_PROPERTY_TYPE_STRING,   "s",  READ_ONLY,  "Delay", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_TRIGGER,      new UTL_GDT_PROPERTY("DMSR_TRIGGER",       GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Trigger", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_TRIGGER_SYNC,      new UTL_GDT_PROPERTY("DMSR_TRIGGER_SYNC",       GDT_PROPERTY_TYPE_STRING,     NULL, READ_ONLY,  "Trigger Sync", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_MODE,      new UTL_GDT_PROPERTY("DMSR_MODE",          GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Configuration", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CONN,      new UTL_GDT_PROPERTY("DMSR_CONN",          GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Connection", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_MH,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_MH",    GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture DUT High", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_MH_ML,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_MH_ML", GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture DUT Differential", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DMSR_CAPTURE_ML,      new UTL_GDT_PROPERTY("DMSR_CAPTURE_ML",    GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Capture DUT Low", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_WAVE_NAME,                  new EVD_GDTProperty("DSRC_WAVE_NAME",    GDT_PROPERTY_TYPE_ENUM,   NULL,  READ_ONLY,  "Lists all valid waveforms defined for instrument", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_DSRC_OUTPUT,      new UTL_GDT_PROPERTY("DSRC_OUTPUT",        GDT_PROPERTY_TYPE_FLOAT,   "V",  WRITEABLE,  "Output", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_RANGE,      new UTL_GDT_PROPERTY("DSRC_RANGE",         GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Range", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_OFFSET_MODE,      new UTL_GDT_PROPERTY("DSRC_OFFSET_MODE",   GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "CM Offset Mode", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_OFFSET,      new UTL_GDT_PROPERTY("DSRC_OFFSET",        GDT_PROPERTY_TYPE_FLOAT,   "V",  WRITEABLE,  "Common Mode Offset", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_START,      new UTL_GDT_PROPERTY("DSRC_START",         GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Start Level", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_STOP,      new UTL_GDT_PROPERTY("DSRC_STOP",          GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Stop Level", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_STEPS,      new UTL_GDT_PROPERTY("DSRC_STEPS",         GDT_PROPERTY_TYPE_INT,   NULL, READ_ONLY,  "Steps", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_STEP,      new UTL_GDT_PROPERTY("DSRC_STEP",          GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Step Size", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_TRIGGER,      new UTL_GDT_PROPERTY("DSRC_TRIGGER",       GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Trigger", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_TRIGGER_SYNC,      new UTL_GDT_PROPERTY("DSRC_TRIGGER_SYNC",       GDT_PROPERTY_TYPE_STRING,     NULL, READ_ONLY,  "Trigger Sync", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_DIFF_MODE,      new UTL_GDT_PROPERTY("DSRC_DIFF_MODE",     GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Differential Mode", PROP_CHECK_OFF));
    RegisterProperty(DSP_DCTM_GDT_DSRC_CONN,      new UTL_GDT_PROPERTY("DSRC_CONN",          GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Connection", PROP_CHECK_OFF));
    
    // Relays
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_BMH_DMHD,  new UTL_GDT_PROPERTY("BMH_DMHD",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to BMH_DMHD, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_BML_DMLD,  new UTL_GDT_PROPERTY("BML_DMLD",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to BML_DMLD, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSHS_BHS,  new UTL_GDT_PROPERTY("DSHS_BHS",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSHS_BHS, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSHF_BHF,  new UTL_GDT_PROPERTY("DSHF_BHF",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSHF_BHF, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSLF_BLF,  new UTL_GDT_PROPERTY("DSLF_BLF",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSLF_BLF, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSLS_BLS,  new UTL_GDT_PROPERTY("DSLS_BLS",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSLS_BLS, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSDZ_BDZ,  new UTL_GDT_PROPERTY("DSDZ_BDZ",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSDZ_BDZ, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB_BML,    new UTL_GDT_PROPERTY("AB_BML",    GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB_BML, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB_BHF,    new UTL_GDT_PROPERTY("AB_BHF",    GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB_BHF, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB_BMH,    new UTL_GDT_PROPERTY("AB_BMH",    GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB_BMH, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB_BLF,    new UTL_GDT_PROPERTY("AB_BLF",    GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB_BLF, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DMHD_DMHP, new UTL_GDT_PROPERTY("DMHD_DMHP", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DMHD_DMHP, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DMHP_DMLP, new UTL_GDT_PROPERTY("DMHP_DMLP", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DMHP_DMLP, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DMLD_DMLP, new UTL_GDT_PROPERTY("DMLD_DMLP", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DMLD_DMLP , open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DMLP_DSDZ, new UTL_GDT_PROPERTY("DMLP_DSDZ", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DMLP_DSDZ, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSLS_DMLP, new UTL_GDT_PROPERTY("DSLS_DMLP", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSLS_DMLP, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSHS_DMHP, new UTL_GDT_PROPERTY("DSHS_DMHP", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSHS_DMHP, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSHF_DSHS, new UTL_GDT_PROPERTY("DSHF_DSHS", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSHF_DSHS, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSLF_DSLS, new UTL_GDT_PROPERTY("DSLF_DSLS", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to DSLF_DSLS, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DSDZ_GND,  new UTL_GDT_PROPERTY("DSDZ_GND",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Close to connect DSP to DSDZ_GND, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB1_AB12,  new UTL_GDT_PROPERTY("AB2_AB12",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB2_AB12, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB2_AB12,  new UTL_GDT_PROPERTY("AB2_AB12",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB2_AB12, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB3_AB34,  new UTL_GDT_PROPERTY("AB3_AB34",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB3_AB34, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB4_AB34,  new UTL_GDT_PROPERTY("AB4_AB34",  GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB4_AB34, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB1_AB2,   new UTL_GDT_PROPERTY("AB1_AB2",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB1_AB2, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AB3_AB4,   new UTL_GDT_PROPERTY("AB3_AB4",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect DSP to AB3_AB4, open to disconnect this path", PROP_CHECK_ON));


    // AC

    RegisterProperty(DSP_DCTM_GDT_AMSR_WAVE_NAME,  new EVD_GDTProperty("AMSR_WAVE_NAME",    GDT_PROPERTY_TYPE_ENUM,   NULL,  READ_ONLY,  "Lists all valid waveforms defined for instrument", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_AMSR_FILTER, new UTL_GDT_PROPERTY("AMSR_FILTER",    GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Filter"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_RANGE, new UTL_GDT_PROPERTY("AMSR_RANGE",     GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Range"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_CLOCK, new UTL_GDT_PROPERTY("AMSR_CLOCK",     GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Clock"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_RATE, new UTL_GDT_PROPERTY("AMSR_RATE",      GDT_PROPERTY_TYPE_FLOAT,   "Hz", READ_ONLY,  "Sample Rate"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_POINTS, new UTL_GDT_PROPERTY("AMSR_POINTS",    GDT_PROPERTY_TYPE_INT,   NULL, READ_ONLY,  "Points"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_DELAY, new UTL_GDT_PROPERTY("AMSR_DELAY",     GDT_PROPERTY_TYPE_FLOAT,   "s",  READ_ONLY,  "Delay"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_TRIGGER, new UTL_GDT_PROPERTY("AMSR_TRIGGER",   GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Trigger Line"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_TRIGGER_SYNC, new UTL_GDT_PROPERTY("AMSR_TRIGGER_SYNC",   GDT_PROPERTY_TYPE_STRING,     NULL, READ_ONLY,  "Trigger Sync"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_CONFIG, new UTL_GDT_PROPERTY("AMSR_CONFIG",    GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Configuration"));
    RegisterProperty(DSP_DCTM_GDT_AMSR_CONN, new UTL_GDT_PROPERTY("AMSR_CONN",      GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Connection"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_WAVE_NAME,  new EVD_GDTProperty("ASRC_WAVE_NAME",    GDT_PROPERTY_TYPE_ENUM,   NULL,  READ_ONLY,  "Lists all valid waveforms defined for instrument", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_ASRC_RANGE, new UTL_GDT_PROPERTY("ASRC_RANGE",     GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Range"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_OFFSET, new UTL_GDT_PROPERTY("ASRC_OFFSET",    GDT_PROPERTY_TYPE_FLOAT,   "V",  WRITEABLE,  "Common Mode Offset"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_FREQUENCY, new UTL_GDT_PROPERTY("ASRC_FREQUENCY", GDT_PROPERTY_TYPE_FLOAT,   "Hz", READ_ONLY,  "Frequency"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_AMPLITUDE, new UTL_GDT_PROPERTY("ASRC_AMPLITUDE", GDT_PROPERTY_TYPE_FLOAT,   "V",  READ_ONLY,  "Amplitude"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_PHASE, new UTL_GDT_PROPERTY("ASRC_PHASE",     GDT_PROPERTY_TYPE_FLOAT,   NULL, READ_ONLY,  "Phase"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_TRIGGER, new UTL_GDT_PROPERTY("ASRC_TRIGGER",   GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Trigger Line"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_TRIGGER_SYNC, new UTL_GDT_PROPERTY("ASRC_TRIGGER_SYNC",   GDT_PROPERTY_TYPE_ENUM,     NULL, READ_ONLY,  "Trigger Sync"));
    RegisterProperty(DSP_DCTM_GDT_ASRC_CONN, new UTL_GDT_PROPERTY("ASRC_CONN",      GDT_PROPERTY_TYPE_ENUM,     NULL, WRITEABLE,  "Connection"));
    
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMH_MH, new UTL_GDT_PROPERTY("AMH_MH",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMH_MH", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AML_ML, new UTL_GDT_PROPERTY("AML_ML",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AML_ML", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AHF_HF, new UTL_GDT_PROPERTY("AHF_HF",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AHF_HF", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ALF_LF, new UTL_GDT_PROPERTY("ALF_LF",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ALF_LF", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ADZ_DZ, new UTL_GDT_PROPERTY("ADZ_DZ",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ADZ_DZ", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMH_DUT, new UTL_GDT_PROPERTY("AMH_DUT",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMH_DUT", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AML_DUT, new UTL_GDT_PROPERTY("AML_DUT",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AML_DUT", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AHF_DUT, new UTL_GDT_PROPERTY("AHF_DUT",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AHF_DUT", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ALF_DUT, new UTL_GDT_PROPERTY("ALF_DUT",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ALF_DUT", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ACM_LF, new UTL_GDT_PROPERTY("ACM_LF",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ACM_LF", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ANH_HF, new UTL_GDT_PROPERTY("ANH_HF",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ANH_HF", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ANL_LF, new UTL_GDT_PROPERTY("ANL_LF",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ANL_LF", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMH_MX, new UTL_GDT_PROPERTY("AMH_MX",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMH_MX", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AML_MX, new UTL_GDT_PROPERTY("AML_MX",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AML_MX", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMH_AB, new UTL_GDT_PROPERTY("AMH_AB",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMH_AB", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AML_AB, new UTL_GDT_PROPERTY("AML_AB",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AML_AB", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AHF_AB, new UTL_GDT_PROPERTY("AHF_AB",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AHF_AB", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ALF_AB, new UTL_GDT_PROPERTY("ALF_AB",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ALF_AB", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMX_GND, new UTL_GDT_PROPERTY("AMX_GND",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMX_GND", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMX_DZ, new UTL_GDT_PROPERTY("AMX_DZ",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMX_DZ", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AMX_CM, new UTL_GDT_PROPERTY("AMX_CM",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AMX_CM", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_ADZ_GND, new UTL_GDT_PROPERTY("ADZ_GND",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to ADZ_GND", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB1_DAB1, new UTL_GDT_PROPERTY("AAB1_DAB1",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB1_DAB1", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB2_DAB2, new UTL_GDT_PROPERTY("AAB2_DAB2",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB2_DAB2", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB3_DAB3, new UTL_GDT_PROPERTY("AAB3_DAB3",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB3_DAB3", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB4_DAB4, new UTL_GDT_PROPERTY("AAB4_DAB4",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB4_DAB4", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB1_AAB2, new UTL_GDT_PROPERTY("AAB1_AAB2",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB1_AAB2", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_AAB3_AAB4, new UTL_GDT_PROPERTY("AAB3_AAB4",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to AAB3_AAB4", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DAB1_AB1, new UTL_GDT_PROPERTY("DAB1_AB1",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to DAB1_AB1", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DAB2_AB2, new UTL_GDT_PROPERTY("DAB2_AB2",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to DAB2_AB2", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DAB3_AB3, new UTL_GDT_PROPERTY("DAB3_AB3",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to DAB3_AB3", PROP_CHECK_ON));
    RegisterProperty(DSP_DCTM_GDT_PR_RELAY_DAB4_AB4, new UTL_GDT_PROPERTY("DAB4_AB4",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Close to connect AC to DAB4_AB4", PROP_CHECK_ON));
    
    
    //============================================================
    // Create and register GDT operations.
    //============================================================
    RegisterOperation(DSP_GDT_OP_INITIALIZE,                    new UTL_GDT_OPERATION("Initialize"));
    RegisterOperation(DSP_GDT_OP_START,		                    new UTL_GDT_OPERATION("Start"));
    RegisterOperation(DSP_GDT_OP_PREPARE,                new UTL_GDT_OPERATION("Prepare")); 
    RegisterOperation(DSP_GDT_OP_STOP,		                    new UTL_GDT_OPERATION("Stop"));
    RegisterOperation(DSP_GDT_OP_APPLY_SEQUENCER_FLAGS,  new UTL_GDT_OPERATION("Apply Flags")); 
    RegisterOperation(DSP_GDT_OP_GEN_INTERNAL_TRIGGERS,		    new UTL_GDT_OPERATION("Generate Internal Triggers"));
    RegisterOperation(DSP_GDT_OP_APPLY_STATIC_DC_OUTPUT,		new UTL_GDT_OPERATION("Apply DC"));
    
    // Call the InitializeSpecific method (will be overridden by derived classes).  This method is 
    // responsible for loading panels and enumerations that are a "superset" of instruments.
    InitializeSpecific();
    
    
    
#ifdef TRACE_DSP_GDT
    dprintf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::Initialize()...\n");
#endif
    
    return 0;
    }


//-----------------------------------------------------------------------------
// Creates the "superset" GDT panels and enumerations.  Will be overridden by physical drivers that
// derive from DSP_DCTM_GDT_Instrument class and implement their own InitializeSpecific to load the
// appropriate GDT panels and enumerations for each physical instrument.
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::InitializeSpecific()	
{
}

//-----------------------------------------------------------------------------
// Passes the instrument state to the GDT properties. The PinML that the GDT
// passes is created at run time out of the channels it is interested in.
// They are typically stored in the first active site, but we do not want to
// impose such a limitation. There is a service that can create such a PinML
// out of an array of tester resources. The Pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs. All Pin-based
// instrument Get APIs return M1D types and the GDT property Set APIs should
// accept PinML and M1D types or single-site types along with a Pin index and
// a site. The latter can be used also for non-Pin-based instruments.
// Note that such a call will be made for each hardware type of the Pins of
// interest. This is because each hardware type may imply a different set of
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::GetProperties(const PinML& Pins)
    {
    DSPFunctionM1D    top_fct;

#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::GetProperties() with %u pins {", Pins.GetNumPins());
    for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++)
        {
        printf("%s, ", (const char*)((*pinIter).GetName()));
        }
    printf("}\n");
#endif

	utl_IPinML ipins(UTL_GetInternalPinML(Pins));
	if (DCTMFunction->IsAC(ipins))
		top_fct = TmpSetFunction(Pins, DSP_FUNCTION_AC);
	else
		top_fct = TmpSetFunction(Pins, DSP_FUNCTION_DC);

	// collect all defined waveforms
	for (utl_IPinMLIter ipin = ipins.Begin(); !ipin.End(); ipin++)
	{
		// calculate base instance
		int instance = dctmGDTIndexer->GetPinInstance( *ipin );
		/*
		int instanceCheck = mapToDctmInstance(ipin);
		UTL::StringS resName = (*ipin).GetResourceName();
		instanceCheck = CONVERT_INSTANCE(instanceCheck, resName);
		*/
		int base_instance = BASE_INSTANCE(instance/*, instanceCheck*/);

		// define index for source or measure
		for (short msr_or_src = 0 ; msr_or_src < 2 ; msr_or_src++)
		{
			// loop through waveforms (defined or selected)
			UTL_CONST_WAVEFORM_MAP_ITERATOR wave_iter;
			UTL_WAVEFORM *waveform = UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetFirstWaveform(wave_iter);
			while (waveform)
			{
				// get waveform name
				StringS  myWave = waveform->GetName();

				// check for msr null waveform and move it to src instead
				UTL_WAVEFORM_TYPE type = waveform->GetType();
				short gdt_msr_or_src = msr_or_src;
				if (msr_or_src == 0 && type == UTL_WAVEFORM_TYPE_SINE)
					gdt_msr_or_src = 1;

				// loop waveform pins
				utl_IPinML ipins(UTL_GetInternalPinML(waveform->GetPins()));
				for (utl_IPinMLIter iter = ipins.Begin(); !iter.End(); iter++)
				{
					// get instance
					int instance = dctmGDTIndexer->GetPinInstance( *ipin );

					// add as source or measure depending on instance
					if (instance == (base_instance + (msr_or_src == 1 ? 0 : 2)) || instance == (base_instance + (msr_or_src == 1 ? 1 : 3)))
						DCTMWaveforms[gdt_msr_or_src].push_back((const char *)waveform->GetName());
				}          
				waveform = UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetNextWaveform(wave_iter);
			}
		}
	}

	// sort and unique lists
	for (short msr_or_src = 0 ; msr_or_src < 2 ; msr_or_src++)
	{
		DCTMWaveforms[msr_or_src].sort();
		DCTMWaveforms[msr_or_src].unique();
	}

	// load waveform lists
	StringS1D msr_wavenames = GetDCTMWaveforms(false);
	LoadEnums(DSP_DCTM_GDT_DMSR_WAVE_NAME, msr_wavenames);
	LoadEnums(DSP_DCTM_GDT_AMSR_WAVE_NAME, msr_wavenames);
	StringS1D src_wavenames = GetDCTMWaveforms(true);
	LoadEnums(DSP_DCTM_GDT_DSRC_WAVE_NAME, src_wavenames);
	LoadEnums(DSP_DCTM_GDT_ASRC_WAVE_NAME, src_wavenames);

	if (DCTMFunction->IsAC(ipins))
		GetACProperties(Pins);
	else
		GetDCProperties(Pins);

	TmpRestoreFunction(Pins, top_fct);

#ifdef TRACE_DSP_GDT
    
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::GetProperties()...\n");
#endif
    }

//================================================================================
//================================================================================
//   DC
//================================================================================
//================================================================================

void DSP_DCTM_GDT_Instrument::GetDCProperties(const PinML& Pins)
    {
      PinMLIter pinIter;
    char strbuf[100];

#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::GetDCProperties() with %u pins {", Pins.GetNumPins());
    for (pinIter = Pins.Begin(); !pinIter.End(); pinIter++)
        {
        printf("%s, ", (const char*)((*pinIter).GetName()));
        }
    printf("}\n");
#endif
    
    SiteIter       siteIter;
    int            pinIndex;
    utl_IPinML 	   internalPins = UTL_GetInternalPinML(Pins);
    utl_IPinMLIter iter, iter2;
    bool	   atLeastOneConnection = false;
    bool           savedebug = DEBUG_FLAG;
    DSPConfigM1D   dctm_config = UTL::DSP.GetConfiguration(Pins);

    // For each potential connection path, close relays that have connections (AWG may have more than one relay closed)
    internalPins.DisableInvalidPins();
        
     // Get the state and mode for this path
    ConnectStateM1D   DUTcState    = UTL::DSP.GetConnectState(Pins, DSP_TO_DUT);
    DSPConnectModeM1D DUTcMode     = UTL::DSP.GetConnectMode(Pins, DSP_TO_DUT);
    ConnectStateM1D   LOOPcState   = UTL::DSP.GetConnectState(Pins, DSP_LOOPBACK);
    DSPConnectModeM1D LOOPcMode    = UTL::DSP.GetConnectMode(Pins, DSP_LOOPBACK);
    DSPConfigM1D      config       = UTL::DSP.GetConfiguration(Pins);
    DSPOffsetModeM1D  offsetMode   = UTL::DSP.GetOffsetMode(Pins);  
    FloatM1D          offsetValue  = UTL::DSP.GetCommonModeOffset(Pins);

//     dcout << "DUT Conn State " << DUTcState << std::endl;
//     dcout << "DUT Conn Mode " << DUTcMode << std::endl;
//     dcout << "LOOP Conn State " << LOOPcState << std::endl;
//     dcout << "LOOP Conn Mode " << LOOPcMode << std::endl;
//     dcout << "Config " << config << std::endl;
//     dcout << "Offset " << offsetMode << std::endl;
//     dcout << "Value " << offsetValue << std::endl;

    for (iter = internalPins.Begin(); !iter.End(); iter++) 
        {
        int 	pinIndex = (*iter).GetPinIndex();
        int     instance = dctmGDTIndexer->GetPinInstance( *iter );
        int		instanceCheck = mapToDctmInstance(iter);
		UTL::StringS resName = (*iter).GetResourceName();
		instanceCheck = CONVERT_INSTANCE(instanceCheck, resName);
        int     base_instance = BASE_INSTANCE (instance/*, instanceCheck*/);
        int     resource = (*iter).GetResource();
        SITE	site     = (*iter).GetSite();
        int     slot     = (*iter).GetBoardSlot();
        int     chan     = mapToDctmBoardChannel(iter);
        bool    null_config = config[site][pinIndex] == DSP_CONFIG_NULL;
        bool    DUTconnected =  (DUTcState [site][pinIndex] == CONNECT_ON);
        bool    LOOPconnected = (LOOPcState[site][pinIndex] == CONNECT_ON);
        bool    meas_pin = DCTM_MSR(instanceCheck);
        
        if (!SetDctmPins(instance, site, resource/*, instanceCheck*/))
            {
            std::cout << "Error allocating dynamic pins" << std::endl;
            }

        DSPFunctionM1D    save_fct = TmpSetFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, DSP_FUNCTION_DC);
        
        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        dcout << "Chan " << chan << "  Slot: " << slot << "  Site " << site << "  Resource " << resource << std::endl;
        
        // Configuration related properties
        if (PropertyExists(DSP_DCTM_GDT_DMSR_MODE))
            {
            DSPConfigM1D      lcl_config       = UTL::DSP.GetConfiguration(dctm_dyn__mh);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_MODE, pinIndex, site, lcl_config[site][0]);
            }
        DctmHardwareStatus *dctm_stat;
        dctm_stat = DCTMIDRV->GetBoard(slot)->GetHs();    // GetHS is method of shadow not driver
        
        //==============================================================================
        // Relays
        //==============================================================================
        long long relays = dctm_stat->channel[chan-1].dc_relays;
        
        //dprintf ("DC Relay state = %0x \n", relays);
        for (int rnum = 0; rnum < DCTM_DC_RELAY_NUM; rnum++)
            {
            int property = DC_Relay_Props[rnum];
            if ((property != -1) && (PropertyExists(property)))
                {
                bool rstate = ((relays & (1 << rnum)) != 0);
                //dprintf ("                 %0x \n", relays & (1 << rnum));
                SetPropertyValueBoolS(property, pinIndex, site, rstate);
                }
            }

        //==============================================================================
        //  Capture values
        //==============================================================================
        double hi = 0.0, lo = 0.0, mh = 0.0, ml = 0.0;
        DCTMIDRV->GetDCMsrValues(slot, chan, &hi, &lo, &mh, &ml);
        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_HI))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_HI,pinIndex, site, hi); 
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_HI " << "[ " << pinIndex << " ] " << hi << std::endl;
            }
        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_LO))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_LO,pinIndex, site, lo);            
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_LO " << "[ " << pinIndex << " ] " << lo << std::endl;
            }
        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_HI_LO))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_HI_LO,pinIndex, site, hi - lo);            
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_HI_LO " << "[ " << pinIndex << " ] " << hi-lo << std::endl;
            }
        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_MH))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_MH,pinIndex, site, mh);
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_MH " << "[ " << pinIndex << " ] " << mh << std::endl;
            }
        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_ML))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_ML,pinIndex, site, ml);
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_ML " << "[ " << pinIndex << " ] " << ml << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_MH_ML))
            {
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_MH_ML,pinIndex, site, mh - ml);
            //dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_CAPTURE_MH_ML " << "[ " << pinIndex << " ] " << mh-ml << std::endl;
            }

        //==============================================================================
        //  DC Measure values
        //==============================================================================
        if (PropertyExists(DSP_DCTM_GDT_DMSR_FILTER))
            {
            DCTM_DMSR_FILTER dc_filt = DCTMIDRV->GetBoard(slot)->GetDCMsrFilter(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_FILTER,  pinIndex, site, dc_filt); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_FILTER " << "[ " << pinIndex << " ] " << dc_filt << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_RANGE))
            {
            DCTM_DMSR_RANGE dc_range = DCTMIDRV->GetBoard(slot)->GetDCMsrRange(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_RANGE,  pinIndex, site, dc_range); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_RANGE " << "[ " << pinIndex << " ] " << dc_range << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_POINTS))
            {
            int dc_points = DCTMIDRV->GetBoard(slot)->GetDCMsrPoints(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_POINTS,  pinIndex, site, dc_points); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_POINTS " << "[ " << pinIndex << " ] " << dc_points << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_CAPTURE_MODE))
            {
            int dc_capture_mode = DCTMIDRV->GetBoard(slot)->GetDCMsrCaptureMode(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CAPTURE_MODE,  pinIndex, site, dc_capture_mode); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CAPTURE_MODE " << "[ " << pinIndex << " ] " << dc_capture_mode << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_SAMPLES))
            {
            int dc_samples = DCTMIDRV->GetBoard(slot)->GetDCMsrSamples(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_SAMPLES,  pinIndex, site, dc_samples); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_SAMPLES " << "[ " << pinIndex << " ] " << dc_samples << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_DELAY))
            {
            double dc_delay = DCTMIDRV->GetBoard(slot)->GetDCMsrDelay(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_DELAY,  pinIndex, site, dc_delay); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DMSR_DELAY " << "[ " << pinIndex << " ] " << dc_delay << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_TRIGGER))
            {
            DSPTriggerSourceM trigger_src = UTL::DSP.GetTriggerSource(dctm_dyn__mh, DSP_TRIGGER_STEP);
            ConnectStateM tconn = UTL::DSP.GetTriggerConnectState(dctm_dyn__mh, DSP_TRIGGER_STEP);
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_TRIGGER, " << "[ " << pinIndex << " ] " << trigger_src << "  " << tconn << std::endl;
            if (tconn[site] == CONNECT_ON)
                {
                if (trigger_src[site] == DSP_TRIGGER_SYNCBUS)
                    {
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_TRIGGER,  pinIndex, site, DCTM_DC_MS_TRIGGER_SYNC); 
                    if (PropertyExists(DSP_DCTM_GDT_DMSR_TRIGGER_SYNC))
                        {
                        StringM tsync = UTL::DSP.GetTriggerSyncRef(dctm_dyn__mh, DSP_TRIGGER_STEP);
                        SetPropertyValueStringS (DSP_DCTM_GDT_DMSR_TRIGGER_SYNC, pinIndex, site, tsync[site]);
                        }
                    }
                else if (trigger_src[site] == DSP_TRIGGER_INTERNAL)
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_TRIGGER,  pinIndex, site, DCTM_DC_MS_TRIGGER_SELF); 
                SetEditable(DSP_DCTM_GDT_DMSR_TRIGGER_SYNC, pinIndex, site, (trigger_src[site] == DSP_TRIGGER_SYNCBUS));
                }
            else 
                SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_TRIGGER,  pinIndex, site, DCTM_DC_MS_TRIGGER_NONE); 
            }

        if (PropertyExists(DSP_DCTM_GDT_DMSR_CONN))
            {
            int conn = DCTMIDRV->GetBoard(slot)->GetDCMsrConnection(chan);
            switch (conn)
                {
                case DCTM_DMSR_CONN_NONE:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_NONE); 
                    break;

                case DCTM_DMSR_CONN_DUT_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_DIFF); 
                    break;

                case DCTM_DMSR_CONN_DUT_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_PSEUDO_DIFF); 
                    break;

                case DCTM_DMSR_CONN_DUT_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_SE_POS); 
                    break;

                case DCTM_DMSR_CONN_DUT_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_SE_NEG); 
                    break;

                case DCTM_DMSR_CONN_AB_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_AB_DIFF); 
                    break;

                case DCTM_DMSR_CONN_AB_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_AB_PSEUDO_DIFF); 
                    break;

                case DCTM_DMSR_CONN_AB_SE_POS:
                case DCTM_DMSR_CONN_AB_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_AB_SE); 
                    break;

                case DCTM_DMSR_CONN_AB_SE_POS_SHORT:
                case DCTM_DMSR_CONN_AB_SE_NEG_SHORT:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_AB_SE_SHORT); 
                    break;

                case DCTM_DMSR_CONN_LOOP_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_DIFF); 
                    break;

                case DCTM_DMSR_CONN_LOOP_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_PSEUDO_DIFF); 
                    break;

                case DCTM_DMSR_CONN_LOOP_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_SE_POS); 
                    break;

                case DCTM_DMSR_CONN_LOOP_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_SE_NEG); 
                    break;

                }
            }



        //==============================================================================
        //  DC Source values
        //==============================================================================
        if (PropertyExists(DSP_DCTM_GDT_DSRC_OUTPUT))
            {
            double dc_output;
            DCTMIDRV->GetDCSrcOutput(slot, chan, &dc_output);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OUTPUT,  pinIndex, site, dc_output); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OUTPUT " << "[ " << pinIndex << " ] " << dc_output << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_RANGE))
            {
            DCTM_DSRC_RANGE dc_range = DCTMIDRV->GetBoard(slot)->GetDCSrcRange(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_RANGE,  pinIndex, site, dc_range); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_RANGE " << "[ " << pinIndex << " ] " << dc_range << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_OFFSET_MODE))
            {
            DCTM_DSRC_OFFSET_MODE dc_offset_mode = DCTMIDRV->GetBoard(slot)->GetDCSrcOffsetMode(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_OFFSET_MODE,  pinIndex, site, dc_offset_mode); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_OFFSET_MODE " << "[ " << pinIndex << " ] " << dc_offset_mode << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_OFFSET))
            {
            double dc_offset = DCTMIDRV->GetBoard(slot)->GetDCSrcOffset(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OFFSET,  pinIndex, site, dc_offset); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OFFSET " << "[ " << pinIndex << " ] " << dc_offset << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_START))
            {
            double dc_start = DCTMIDRV->GetBoard(slot)->GetDCSrcStart(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_START,  pinIndex, site, dc_start); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_START " << "[ " << pinIndex << " ] " << dc_start << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_STOP))
            {
            double dc_stop = DCTMIDRV->GetBoard(slot)->GetDCSrcStop(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_STOP,  pinIndex, site, dc_stop); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_STOP " << "[ " << pinIndex << " ] " << dc_stop << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_STEPS))
            {
            int dc_steps = DCTMIDRV->GetBoard(slot)->GetDCSrcSteps(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_STEPS,  pinIndex, site, dc_steps); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_STEPS " << "[ " << pinIndex << " ] " << dc_steps << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_STEP))
            {
            double dc_step = DCTMIDRV->GetBoard(slot)->GetDCSrcStep(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_STEP,  pinIndex, site,dc_step); 
            //             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_STEP " << "[ " << pinIndex << " ] " << dc_step << std::endl;
            }
        
        if (PropertyExists(DSP_DCTM_GDT_DSRC_DIFF_MODE))
            {
            DCTM_DSRC_DIFF_MODE dc_diff_mode = DCTMIDRV->GetBoard(slot)->GetDCSrcDiffMode(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_DIFF_MODE,  pinIndex, site, dc_diff_mode); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_DIFF_MODE " << "[ " << pinIndex << " ] " << dc_diff_mode << std::endl;
            }


        if (PropertyExists(DSP_DCTM_GDT_DSRC_TRIGGER))
            {
            DSPTriggerSourceM trigger_src = UTL::DSP.GetTriggerSource(dctm_dyn__hf, DSP_TRIGGER_STEP);
            ConnectStateM tconn = UTL::DSP.GetTriggerConnectState(dctm_dyn__hf, DSP_TRIGGER_STEP);
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_TRIGGER, " << "[ " << pinIndex << " ] " << trigger_src << "  " << tconn << std::endl;
            if (tconn[site] == CONNECT_ON)
                {
                if (trigger_src[site] == DSP_TRIGGER_SYNCBUS)
                    {
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_TRIGGER,  pinIndex, site, DCTM_DC_SRC_TRIGGER_SYNC); 
                    if (PropertyExists(DSP_DCTM_GDT_DSRC_TRIGGER_SYNC))
                        {
                        StringM tsync = UTL::DSP.GetTriggerSyncRef(dctm_dyn__hf, DSP_TRIGGER_STEP);
                        SetPropertyValueStringS (DSP_DCTM_GDT_DSRC_TRIGGER_SYNC, pinIndex, site, tsync[site]);
                        }
                    }
                else if (trigger_src[site] == DSP_TRIGGER_INTERNAL)
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_TRIGGER,  pinIndex, site, DCTM_DC_SRC_TRIGGER_SELF); 
                else 
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_TRIGGER,  pinIndex, site, DCTM_DC_SRC_TRIGGER_NONE); 
                SetEditable(DSP_DCTM_GDT_DSRC_TRIGGER_SYNC, pinIndex, site, (trigger_src[site] == DSP_TRIGGER_SYNCBUS));
                }
            else 
                SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_TRIGGER,  pinIndex, site, DCTM_DC_SRC_TRIGGER_NONE); 
            }

        if (PropertyExists(DSP_DCTM_GDT_DSRC_CONN))
            {
            int conn = DCTMIDRV->GetBoard(slot)->GetDCSrcConnection(chan);
            switch (conn)
                {
                case DCTM_DSRC_CONN_NONE:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_NONE); 
                    break;

                case DCTM_DSRC_CONN_DUT_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_DIFF); 
                    break;

                case DCTM_DSRC_CONN_DUT_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_PSEUDO_DIFF); 
                    break;

                case DCTM_DSRC_CONN_DUT_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_SE_POS); 
                    break;

                case DCTM_DSRC_CONN_DUT_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_DUT_SE_NEG); 
                    break;

                case DCTM_DSRC_CONN_AB_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_AB_DIFF); 
                    break;

                case DCTM_DSRC_CONN_AB_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_AB_PSEUDO_DIFF); 
                    break;

                case DCTM_DSRC_CONN_AB_SE_POS:
                case DCTM_DSRC_CONN_AB_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_AB_SE); 
                    break;

                case DCTM_DSRC_CONN_AB_SE_POS_SHORT:
                case DCTM_DSRC_CONN_AB_SE_NEG_SHORT:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_AB_SE_SHORT); 
                    break;

                case DCTM_DSRC_CONN_LOOP_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_DIFF); 
                    break;

                case DCTM_DSRC_CONN_LOOP_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_PSEUDO_DIFF); 
                    break;

                case DCTM_DSRC_CONN_LOOP_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_SE_POS); 
                    break;

                case DCTM_DSRC_CONN_LOOP_SE_NEG:
                    SetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN,  pinIndex, site, DCTM_DC_CONN_LOOP_SE_NEG); 
                    break;

                }
            }

        
        ////////////////////////////////////////////////////////////////////////////////
        //  WAVEFORMS        
        ////////////////////////////////////////////////////////////////////////////////

				// find all selected waveforms
				StringM1D sel_msr_wave = UTL::DSP.GetSelectedPatternNames(dctm_dyn__mh);
				SetPropertyValueStringS(DSP_DCTM_GDT_DMSR_WAVE_NAME, pinIndex, site, "No selected waveforms");     
				if (sel_msr_wave != UTL_VOID)
					SetPropertyValueStringS(DSP_DCTM_GDT_DMSR_WAVE_NAME, pinIndex, site, sel_msr_wave[site][0]);     
				StringM1D sel_src_wave = UTL::DSP.GetSelectedPatternNames(dctm_dyn__hf);
				SetPropertyValueStringS(DSP_DCTM_GDT_DSRC_WAVE_NAME, pinIndex, site, "No selected waveforms");     
				if (sel_src_wave != UTL_VOID)
					SetPropertyValueStringS(DSP_DCTM_GDT_DSRC_WAVE_NAME, pinIndex, site, sel_src_wave[site][0]);     

        //Return the pin functions to original then release them
        TmpRestoreFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, save_fct);
        ReleaseDctmPins();
        }
   
    
#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::GetDCProperties()...\n");
#endif
    }


//================================================================================
//================================================================================
//   AC
//================================================================================
//================================================================================


void DSP_DCTM_GDT_Instrument::GetACProperties(const PinML& Pins)
    {
    PinMLIter pinIter;
    char strbuf[100];

#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::GetACProperties() with %u pins {", Pins.GetNumPins());
    for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++)
        {
        printf("%s, ", (const char*)((*pinIter).GetName()));
        }
    printf("}\n");
#endif
    
    SiteIter       siteIter;
    int            pinIndex;
    utl_IPinML 	   internalPins = UTL_GetInternalPinML(Pins);
    utl_IPinMLIter iter, iter2;
    bool	   atLeastOneConnection = false;
    bool           savedebug = DEBUG_FLAG;
    DSPConfigM1D   dctm_config = UTL::DSP.GetConfiguration(Pins);

    int prop = 0;  // Used to hold current prop for some settings
    
    // For each potential connection path, close relays that have connections (AWG may have more than one relay closed)
    internalPins.DisableInvalidPins();
        
     // Get the state and mode for this path
    ConnectStateM1D   DUTcState    = UTL::DSP.GetConnectState(Pins, DSP_TO_DUT);
    DSPConnectModeM1D DUTcMode     = UTL::DSP.GetConnectMode(Pins, DSP_TO_DUT);
    ConnectStateM1D   LOOPcState   = UTL::DSP.GetConnectState(Pins, DSP_LOOPBACK);
    DSPConnectModeM1D LOOPcMode    = UTL::DSP.GetConnectMode(Pins, DSP_LOOPBACK);
    DSPConfigM1D      config       = UTL::DSP.GetConfiguration(Pins);
    DSPOffsetModeM1D  offsetMode   = UTL::DSP.GetOffsetMode(Pins);  
    FloatM1D          offsetValue  = UTL::DSP.GetCommonModeOffset(Pins);

//     dcout << "DUT Conn State " << DUTcState << std::endl;
//     dcout << "DUT Conn Mode " << DUTcMode << std::endl;
//     dcout << "LOOP Conn State " << LOOPcState << std::endl;
//     dcout << "LOOP Conn Mode " << LOOPcMode << std::endl;
//     dcout << "Config " << config << std::endl;
//     dcout << "Offset " << offsetMode << std::endl;
//     dcout << "Value " << offsetValue << std::endl;

    // Configuration related properties
    if (PropertyExists(DSP_DCTM_GDT_AMSR_CONFIG))
        SetPropertyValueIntM1D(DSP_DCTM_GDT_AMSR_CONFIG, Pins, UTL::DSP.GetConfiguration(Pins));
    
    for (iter = internalPins.Begin(); !iter.End(); iter++) 
        {
        int 	pinIndex = (*iter).GetPinIndex();
        int     OpinIndex = OTHER_PIN(pinIndex);
        int     instance = dctmGDTIndexer->GetPinInstance( *iter );
        int		instanceCheck = mapToDctmInstance(iter);
		UTL::StringS resName = (*iter).GetResourceName();
		instanceCheck = CONVERT_INSTANCE(instanceCheck, resName);
        int     base_instance = BASE_INSTANCE (instance/*, instanceCheck*/);
        int     resource = (*iter).GetResource();
        int     chan     = mapToDctmBoardChannel(iter);
        int     slot     = (*iter).GetBoardSlot();
        SITE	site     = (*iter).GetSite();
        bool    null_config = config[site][pinIndex] == DSP_CONFIG_NULL;
        bool    DUTconnected =  (DUTcState [site][pinIndex] == CONNECT_ON);
        bool    LOOPconnected = (LOOPcState[site][pinIndex] == CONNECT_ON);
        bool    meas_pin = DCTM_MSR(instanceCheck);
        
        
        if (!SetDctmPins(instance, site, resource/*, instanceCheck*/))
            {
            std::cout << "Error allocating dynamic pins" << std::endl;
            }
        DSPFunctionM1D    save_fct = TmpSetFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, DSP_FUNCTION_AC);

        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        dcout << "Chan " << chan << "  Slot: " << slot << "  Site " << site << "  Resource " << resource << std::endl;
        

        DctmHardwareStatus *dctm_stat;
        dctm_stat = DCTMIDRV->GetBoard(slot)->GetHs();    // GetHS is method of shadow not driver
        
        //==============================================================================
        // Relays
        //==============================================================================
        long long relays = dctm_stat->channel[chan-1].ac_relays;
        
        //dprintf ("AC Relay state = %0x \n", relays);
        for (int rnum = 0; rnum < DCTM_AC_RELAY_NUM; rnum++)
            {
            int property = AC_Relay_Props[rnum];
            if ((property != -1) && (PropertyExists(property)))
                {
                bool rstate = ((relays & (1 << rnum)) != 0);
                //dprintf ("                 %0x \n", relays & (1 << rnum));
                SetPropertyValueBoolS(property, pinIndex, site, rstate);
                }
            }
        if (PropertyExists(DSP_DCTM_GDT_AMSR_FILTER))
            {
            DCTM_AMSR_FILTER ac_filt = DCTMIDRV->GetBoard(slot)->GetACMsrFilter(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_FILTER,  pinIndex, site, ac_filt); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_FILTER " << "[ " << pinIndex << " ] " << ac_filt << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_RANGE))
            {
            DCTM_AMSR_RANGE ac_range = DCTMIDRV->GetBoard(slot)->GetACMsrRange(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_RANGE,  pinIndex, site, ac_range); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_RANGE " << "[ " << pinIndex << " ] " << ac_range << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_CLOCK))
            {
            DCTM_AMSR_CLOCK ac_clock = DCTMIDRV->GetBoard(slot)->GetACMsrClock(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CLOCK,  pinIndex, site, ac_clock); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CLOCK " << "[ " << pinIndex << " ] " << ac_clock << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_RATE))
            {
            double ac_rate = DCTMIDRV->GetBoard(slot)->GetACMsrClock(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_AMSR_RATE,  pinIndex, site, ac_rate); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_AMSR_RATE " << "[ " << pinIndex << " ] " << ac_rate << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_POINTS))
            {
            int ac_points = DCTMIDRV->GetBoard(slot)->GetACMsrPoints(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_POINTS,  pinIndex, site, ac_points); 
//             dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_POINTS " << "[ " << pinIndex << " ] " << ac_points << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_DELAY))
            {
            double ac_delay = DCTMIDRV->GetBoard(slot)->GetACMsrDelay(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_AMSR_DELAY,  pinIndex, site, ac_delay); 
//             dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_AMSR_DELAY " << "[ " << pinIndex << " ] " << ac_delay << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_AMSR_TRIGGER))
            {
            DSPTriggerSourceM trigger_src = UTL::DSP.GetTriggerSource(dctm_dyn__mh, DSP_TRIGGER_START);
            ConnectStateM tconn = UTL::DSP.GetTriggerConnectState(dctm_dyn__mh, DSP_TRIGGER_STEP);
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_TRIGGER, " << "[ " << pinIndex << " ] " << trigger_src <<  "  " << tconn <<std::endl;
            if (tconn[site] == CONNECT_ON)
                {
                if (trigger_src[site] == DSP_TRIGGER_SYNCBUS)
                    {
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_TRIGGER,  pinIndex, site, DCTM_AC_MS_TRIGGER_SYNC); 
                    if (PropertyExists(DSP_DCTM_GDT_AMSR_TRIGGER_SYNC))
                        {
                        StringM tsync = UTL::DSP.GetTriggerSyncRef(dctm_dyn__mh, DSP_TRIGGER_START);
                        SetPropertyValueStringS (DSP_DCTM_GDT_AMSR_TRIGGER_SYNC, pinIndex, site, tsync[site]);
                        }
                    }
                else if (trigger_src[site] == DSP_TRIGGER_INTERNAL)
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_TRIGGER,  pinIndex, site, DCTM_AC_MS_TRIGGER_CPU); 
                else 
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_TRIGGER,  pinIndex, site, DCTM_AC_MS_TRIGGER_NONE); 
                SetEditable(DSP_DCTM_GDT_AMSR_TRIGGER_SYNC, pinIndex, site, (trigger_src[site] == DSP_TRIGGER_SYNCBUS));
                }
            else 
                SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_TRIGGER,  pinIndex, site, DCTM_AC_MS_TRIGGER_NONE); 
            }
        
        if (PropertyExists(DSP_DCTM_GDT_AMSR_CONN))
            {
            int conn = DCTMIDRV->GetBoard(slot)->GetACMsrConnection(chan);
            switch (conn)
                {
                case DCTM_AMSR_CONN_NONE:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_NONE); 
                    break;
                    
                case DCTM_AMSR_CONN_DUT_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_DIFF); 
                    break;
                    
                case DCTM_AMSR_CONN_DUT_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_PSEUDO_DIFF); 
                    break;
                    
                case DCTM_AMSR_CONN_DUT_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_SE); 
                    break;
                    
                case DCTM_AMSR_CONN_ABUS_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_AB_DIFF); 
                    break;
                    
                case DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_AB_PSEUDO_DIFF); 
                    break;

                case DCTM_AMSR_CONN_ABUS_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_AB_SE); 
                    break;

                case DCTM_AMSR_CONN_ABUS_SE_POS_SHORT:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_AB_SE_SHORT); 
                    break;

                case DCTM_AMSR_CONN_ABUS_DIFF_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_DIFF); 
                    break;

                case DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_PSEUDO_DIFF); 
                    break;

                case DCTM_AMSR_CONN_ABUS_SE_POS_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_SE); 
                    break;

                }
            }


        if (PropertyExists(DSP_DCTM_GDT_ASRC_OFFSET))
            {
            double ac_offset = DCTMIDRV->GetBoard(slot)->GetACSrcOffset(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_OFFSET,  pinIndex, site, ac_offset); 
            dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_OFFSET " << "[ " << pinIndex << " ] " << ac_offset << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_ASRC_RANGE))
            {
            DCTM_ASRC_RANGE acs_range = DCTMIDRV->GetBoard(slot)->GetACSrcRange(chan);
            SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_RANGE,  pinIndex, site, acs_range); 
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_RANGE " << "[ " << pinIndex << " ] " << acs_range << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_ASRC_FREQUENCY))
            {
            double ac_frequency = DCTMIDRV->GetBoard(slot)->GetACSrcFrequency(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_FREQUENCY,  pinIndex, site, ac_frequency); 
            dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_FREQUENCY " << "[ " << pinIndex << " ] " << ac_frequency << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_ASRC_AMPLITUDE))
            {
            double ac_amplitude = DCTMIDRV->GetBoard(slot)->GetACSrcAmplitude(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_AMPLITUDE,  pinIndex, site, ac_amplitude); 
            dcout << "SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_AMPLITUDE " << "[ " << pinIndex << " ] " << ac_amplitude << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_ASRC_PHASE))
            {
            double ac_phase = DCTMIDRV->GetBoard(slot)->GetACSrcPhase(chan);
            SetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_PHASE,  pinIndex, site, ac_phase); 
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_PHASE " << "[ " << pinIndex << " ] " << ac_phase << std::endl;
            }

        if (PropertyExists(DSP_DCTM_GDT_ASRC_TRIGGER))
            {
            DSPTriggerSourceM trigger_src = UTL::DSP.GetTriggerSource(dctm_dyn__hf, DSP_TRIGGER_START);
            ConnectStateM tconn = UTL::DSP.GetTriggerConnectState(dctm_dyn__hf, DSP_TRIGGER_STEP);
            dcout << "SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_TRIGGER, " << "[ " << pinIndex << " ] " << trigger_src <<  "  " << tconn <<std::endl;
            if (tconn[site] == CONNECT_ON)
                {
                if (trigger_src[site] == DSP_TRIGGER_SYNCBUS)
                    {
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_TRIGGER,  pinIndex, site, DCTM_AC_SRC_TRIGGER_SYNC); 
                    if (PropertyExists(DSP_DCTM_GDT_ASRC_TRIGGER_SYNC))
                        {
                        StringM tsync = UTL::DSP.GetTriggerSyncRef(dctm_dyn__hf, DSP_TRIGGER_START);
                        SetPropertyValueStringS (DSP_DCTM_GDT_ASRC_TRIGGER_SYNC, pinIndex, site, tsync[site]);
                        }
                    }
                else if (trigger_src[site] == DSP_TRIGGER_INTERNAL)
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_TRIGGER,  pinIndex, site, DCTM_AC_SRC_TRIGGER_CPU); 
                else 
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_TRIGGER,  pinIndex, site, DCTM_AC_SRC_TRIGGER_NONE); 
                
                SetEditable(DSP_DCTM_GDT_ASRC_TRIGGER_SYNC, pinIndex, site, (trigger_src[site] == DSP_TRIGGER_SYNCBUS));
                }
            else 
                SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_TRIGGER,  pinIndex, site, DCTM_AC_SRC_TRIGGER_NONE); 
            }
        
        
        if (PropertyExists(DSP_DCTM_GDT_ASRC_CONN))
            {
            int conn = DCTMIDRV->GetBoard(slot)->GetACSrcConnection(chan);
            switch (conn)
                {
                case DCTM_ASRC_CONN_NONE:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_NONE); 
                    break;

                case DCTM_ASRC_CONN_DUT_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_DIFF); 
                    break;

                case DCTM_ASRC_CONN_DUT_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_PSEUDO_DIFF); 
                    break;

                case DCTM_ASRC_CONN_DUT_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_DUT_SE); 
                    break;

                case DCTM_ASRC_CONN_ABUS_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_AB_DIFF); 
                    break;

                case DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_AB_PSEUDO_DIFF); 
                    break;

                case DCTM_ASRC_CONN_ABUS_SE_POS:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_AB_SE); 
                    break;

                case DCTM_ASRC_CONN_ABUS_SE_POS_SHORT:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_AB_SE_SHORT); 
                    break;

                case DCTM_ASRC_CONN_ABUS_DIFF_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_DIFF); 
                    break;

                case DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_PSEUDO_DIFF); 
                    break;

                case DCTM_ASRC_CONN_ABUS_SE_POS_LOOP:
                    SetPropertyValueIntS(DSP_DCTM_GDT_ASRC_CONN,  pinIndex, site, DCTM_AC_CONN_LOOP_SE); 
                    break;

                }
            }

				// find all selected waveforms
				StringM1D sel_msr_wave = UTL::DSP.GetSelectedPatternNames(dctm_dyn__mh);
				SetPropertyValueStringS(DSP_DCTM_GDT_AMSR_WAVE_NAME, pinIndex, site, "No selected waveforms");     
				if (sel_msr_wave != UTL_VOID)
					SetPropertyValueStringS(DSP_DCTM_GDT_AMSR_WAVE_NAME, pinIndex, site, sel_msr_wave[site][0]);     
				StringM1D sel_src_wave = UTL::DSP.GetSelectedPatternNames(dctm_dyn__hf);
				SetPropertyValueStringS(DSP_DCTM_GDT_ASRC_WAVE_NAME, pinIndex, site, "No selected waveforms");     
				if (sel_src_wave != UTL_VOID)
					SetPropertyValueStringS(DSP_DCTM_GDT_ASRC_WAVE_NAME, pinIndex, site, sel_src_wave[site][0]);     

				//Return the pin functions to original then release them
        TmpRestoreFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, save_fct);
        ReleaseDctmPins();
        }

            

    
    
#ifdef TRACE_DSP_GDT
    
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::GetProperties()...\n");
#endif
    
    }

//-----------------------------------------------------------------------------
// Checks each GDT property and if that property is supported by the instrument and the GDT property
// has a new value, then write the value of GDT property to instrument via the generic driver API.
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::ApplyProperties(const PinM& Pin)
    {
    DSPFunctionM1D    top_fct;

#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::ApplyProperties() with %u pins {", 1);
    printf("%s, ", (const char*)Pin.GetName());
    printf("}\n");
#endif
    

    top_fct = TmpSetFunction(Pin, DSP_FUNCTION_DC);

    ApplyDCProperties(Pin);

    UTL::DSP.SetFunction(Pin, DSP_FUNCTION_AC);

    ApplyACProperties(Pin);

    TmpRestoreFunction(Pin, top_fct);
    
#ifdef TRACE_DSP_GDT
    
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::ApplyProperties()...\n");
#endif
    }


void DSP_DCTM_GDT_Instrument::ApplyDCProperties(const PinM& Pin)
    {
#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::ApplyDCProperties() with %u pins {", 1);
    printf("%s, ", (const char*)(Pin.GetName()));
    printf("}\n");
#endif

    utl_IPinML 	   internalPins = UTL_GetInternalPinML(Pin);
    utl_IPinMLIter iter = internalPins.Begin();
    int      	   pinIndex      = (*iter).GetPinIndex();
    int            instance      = dctmGDTIndexer->GetPinInstance( *iter );
    int				instanceCheck = mapToDctmInstance(iter);
	UTL::StringS resName = (*iter).GetResourceName();
	instanceCheck = CONVERT_INSTANCE(instanceCheck, resName);
    int            resource      = (*iter).GetResource();
    int            base_instance = BASE_INSTANCE (instance/*, instanceCheck*/);
    SITE	   site          = (*iter).GetSite();
    int            slot          = (*iter).GetBoardSlot();
    int            chan          = mapToDctmBoardChannel(iter);
    bool           meas_pin      = DCTM_MSR(instanceCheck);
    bool           savedebug     = DEBUG_FLAG;
    bool           has_new_value = false;
    
    dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
    dcout << "Chan " << chan << "  Slot: " << slot << "  Site " << site << "  Resource " << resource << std::endl;
    
    if (!SetDctmPins(instance, site, resource/*, instanceCheck*/))
        {
        std::cout << "Error allocating dynamic pins" << std::endl;
        // dctm_dyn__hf, dctm_dyn__lf, dctm_dyn__mh, dctm_dyn__ml;
        }

    DSPFunctionM1D    save_fct = TmpSetFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, DSP_FUNCTION_AC);
    
    dcout << "APPLY DC PROPERTIES -----------------------------" << std::endl;

    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DMSR_CONN, Pin);
    dcout << "### DC Measure Connection new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DMSR_CONN) && PropertyHasNewValue(DSP_DCTM_GDT_DMSR_CONN, Pin)) 
        {
        int conn = GetPropertyValueIntS(DSP_DCTM_GDT_DMSR_CONN, Pin);
        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        
        switch (conn)
            {
            case DCTM_DC_CONN_NONE:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_NONE]" << std::endl;
                break;
                }
                
            case DCTM_DC_CONN_DUT_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }
                
            case DCTM_DC_CONN_DUT_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_DC_CONN_DUT_SE_NEG:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_SE_NEG]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_DUT_SE_POS:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_SE_POS]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__ml, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_AB_DIFF:
            case DCTM_DC_CONN_AB_PSEUDO_DIFF:
            case DCTM_DC_CONN_AB_SE:
            case DCTM_DC_CONN_AB_SE_SHORT:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_ABUS]" << std::endl;
                break;
                }	
            case DCTM_DC_CONN_LOOP_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }	
            case DCTM_DC_CONN_LOOP_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_DC_CONN_LOOP_SE_NEG:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_SE_NEG]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_LOOP_SE_POS:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_SE_POS]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__ml, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            }
        }
    
    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DMSR_TRIGGER, Pin);
    dcout << "### DC Measure Trigger new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DMSR_TRIGGER) && PropertyHasNewValue(DSP_DCTM_GDT_DMSR_TRIGGER, Pin)) 
        {
        int mtrig = GetPropertyValueIntS(DSP_DCTM_GDT_DMSR_TRIGGER, Pin);
        dcout << "\n\nSetting trigger to:" << mtrig << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetConfiguration, dctm_dyn__mh, DSPConfigS(mtrig));
        }

    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DMSR_MODE, Pin);
    dcout << "### DC Measure Mode new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DMSR_MODE) && PropertyHasNewValue(DSP_DCTM_GDT_DMSR_MODE, Pin)) 
        {
        int mode = GetPropertyValueIntS(DSP_DCTM_GDT_DMSR_MODE, Pin);
        dcout << "\n\nSetting mode to:" << DSPConfigS(mode) << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetConfiguration, Pin, DSPConfigS(mode));
        }

    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_PR_RELAY_DSDZ_GND, Pin);
    dcout << "### DC DZ Relay new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_PR_RELAY_DSDZ_GND) && PropertyHasNewValue(DSP_DCTM_GDT_PR_RELAY_DSDZ_GND, Pin)) 
        {
        bool dzl = GetPropertyValueBoolS(DSP_DCTM_GDT_PR_RELAY_DSDZ_GND, Pin);
        if (dzl)
            {
            dcout << "\n\nSetting DZ LOCAL to:DSP_DZ_LOCAL" << std::endl;
            UTL_GDT_SYNTAX2(UTL::DSP.ConnectDZ, dctm_dyn__mh, DSPConnectModeS(DSP_DZ_LOCAL));
            }
        else
            {
            dcout << "\n\nSetting DZ LOCAL to:DSP_DZ_REMOTE" << std::endl;
            UTL_GDT_SYNTAX2(UTL::DSP.ConnectDZ, dctm_dyn__mh, DSPConnectModeS(DSP_DZ_REMOTE));
            }
        }

    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DSRC_CONN, Pin);
    dcout << "### DC Source Connection new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DSRC_CONN) && PropertyHasNewValue(DSP_DCTM_GDT_DSRC_CONN, Pin)) 
        {
        int conn = GetPropertyValueIntS(DSP_DCTM_GDT_DSRC_CONN, Pin);
        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        
        switch (conn)
            {
            case DCTM_DC_CONN_NONE:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_NONE]" << std::endl;
                break;
                }
                
            case DCTM_DC_CONN_DUT_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }
                
            case DCTM_DC_CONN_DUT_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_DC_CONN_DUT_SE_NEG:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_SE_NEG]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_DUT_SE_POS:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_DUT_SE_POS]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__lf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_AB_DIFF:
            case DCTM_DC_CONN_AB_PSEUDO_DIFF:
            case DCTM_DC_CONN_AB_SE:
            case DCTM_DC_CONN_AB_SE_SHORT:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_ABUS]" << std::endl;
                break;
                }	
            case DCTM_DC_CONN_LOOP_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }	
            case DCTM_DC_CONN_LOOP_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_DC_CONN_LOOP_SE_NEG:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_SE_NEG]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_DC_CONN_LOOP_SE_POS:
                {
                dcout << "\nSetting connection to [DCTM_DC_CONN_LOOP_SE_POS]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__lf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            }
        }

    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OFFSET_MODE, Pin);
    dcout << "### DC Source Offset Mode new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DSRC_OFFSET_MODE) && PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OFFSET_MODE, Pin)) 
        {
        unsigned omode = GetPropertyValueUnsignedS(DSP_DCTM_GDT_DSRC_OFFSET_MODE, Pin);
        dcout << "\nSetting source offset mode:" << omode << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetOffsetMode, dctm_dyn__hf, DSPOffsetModeS(omode));
        }
    
    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OFFSET, Pin);
    dcout << "### DC Source Offset new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DSRC_OFFSET) && PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OFFSET, Pin)) 
        {
        double offset = GetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OFFSET, Pin);
        dcout << "\nSetting source offset :" << offset << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetCommonModeOffset, dctm_dyn__hf, offset);
        }
    
    has_new_value = PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OUTPUT, Pin);
    dcout << "### DC Source Output new value flag = " << has_new_value << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_DSRC_OUTPUT) && PropertyHasNewValue(DSP_DCTM_GDT_DSRC_OUTPUT, Pin)) 
        {
        double output = GetPropertyValueFloatS(DSP_DCTM_GDT_DSRC_OUTPUT, Pin);
        dcout << "\nSetting Static DC output :" << output << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetStaticDCOutput, dctm_dyn__hf, output);
        }
    

    TmpRestoreFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, save_fct);
    ReleaseDctmPins();
    
#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::ApplyDCProperties()...\n");
#endif
    }


void DSP_DCTM_GDT_Instrument::ApplyACProperties(const PinM& Pin)
    {
#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::ApplyACProperties() with %u pins {", 1);
    printf("%s, ", (const char*)(Pin.GetName()));
    printf("}\n");
#endif

    utl_IPinML 	   internalPins = UTL_GetInternalPinML(Pin);
    utl_IPinMLIter iter = internalPins.Begin();
    int      	   pinIndex      = (*iter).GetPinIndex();
    int            instance      = dctmGDTIndexer->GetPinInstance( *iter );
    int				instanceCheck = mapToDctmInstance(iter);
	UTL::StringS resName = (*iter).GetResourceName();
	instanceCheck = CONVERT_INSTANCE(instanceCheck, resName);
    int            resource      = (*iter).GetResource();
    int            base_instance = BASE_INSTANCE (instance/*, instanceCheck*/);
    SITE	   site          = (*iter).GetSite();
    int            slot          = (*iter).GetBoardSlot();
    int            chan          = mapToDctmBoardChannel(iter);
    bool           meas_pin      = DCTM_MSR(instanceCheck);
    bool           savedebug = DEBUG_FLAG;
    
    dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
    dcout << "Chan " << chan << "  Slot: " << slot << "  Site " << site << "  Resource " << resource << std::endl;
    
    if (!SetDctmPins(instance, site, resource/*, instanceCheck*/))
        {
        std::cout << "Error allocating dynamic pins" << std::endl;
        // dctm_dyn__hf, dctm_dyn__lf, dctm_dyn__mh, dctm_dyn__ml;
        }
    
    DSPFunctionM1D    save_fct = TmpSetFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, DSP_FUNCTION_AC);
    
    dcout << "APPLY AC PROPERTIES -----------------------------" << std::endl;

    if (PropertyExists(DSP_DCTM_GDT_AMSR_CONN) && PropertyHasNewValue(DSP_DCTM_GDT_AMSR_CONN, Pin)) 
        {
        int conn = GetPropertyValueIntS(DSP_DCTM_GDT_AMSR_CONN, Pin);
        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        
        switch (conn)
            {
            case DCTM_AC_CONN_NONE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_NONE]" << std::endl;
                break;
                }
                
            case DCTM_AC_CONN_DUT_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }
                
            case DCTM_AC_CONN_DUT_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_AC_CONN_DUT_SE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_SE]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_AC_CONN_AB_DIFF:
            case DCTM_AC_CONN_AB_PSEUDO_DIFF:
            case DCTM_AC_CONN_AB_SE:
            case DCTM_AC_CONN_AB_SE_SHORT:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_ABUS]" << std::endl;
                break;
                }	
            case DCTM_AC_CONN_LOOP_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }	
            case DCTM_AC_CONN_LOOP_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_AC_CONN_LOOP_SE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_SE]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__mh, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            }
        }
    

    if (PropertyExists(DSP_DCTM_GDT_PR_RELAY_ADZ_GND) && PropertyHasNewValue(DSP_DCTM_GDT_PR_RELAY_ADZ_GND, Pin)) 
        {
        bool dzl = GetPropertyValueBoolS(DSP_DCTM_GDT_PR_RELAY_ADZ_GND, Pin);
        dcout << "\n\nSetting DZ LOCAL to:" << dzl << std::endl;
        if (dzl)
            UTL_GDT_SYNTAX2(UTL::DSP.ConnectDZ, dctm_dyn__mh, DSPConnectModeS(DSP_DZ_LOCAL));
        else
            UTL_GDT_SYNTAX2(UTL::DSP.ConnectDZ, dctm_dyn__mh, DSPConnectModeS(DSP_DZ_REMOTE));
        }

    if (PropertyExists(DSP_DCTM_GDT_ASRC_CONN) && PropertyHasNewValue(DSP_DCTM_GDT_ASRC_CONN, Pin)) 
        {
        unsigned conn = GetPropertyValueUnsignedS(DSP_DCTM_GDT_ASRC_CONN, Pin);
        dcout << "Pin loop  [index] " << pinIndex << "[instance] " << instance << " base instance " << base_instance << " chan " << chan << "[meas_pin] " << meas_pin << std::endl;
        
        switch (conn)
            {
            case DCTM_AC_CONN_NONE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_NONE]" << std::endl;
                break;
                }
                
            case DCTM_AC_CONN_DUT_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }
                
            case DCTM_AC_CONN_DUT_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_AC_CONN_DUT_SE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_DUT_SE]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            case DCTM_AC_CONN_AB_DIFF:
            case DCTM_AC_CONN_AB_PSEUDO_DIFF:
            case DCTM_AC_CONN_AB_SE:
            case DCTM_AC_CONN_AB_SE_SHORT:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_ABUS]" << std::endl;
                break;
                }	
            case DCTM_AC_CONN_LOOP_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_DIFF));
                break;
                }	
            case DCTM_AC_CONN_LOOP_PSEUDO_DIFF:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_PSEUDO_DIFF]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_PSEUDO_DIFF));
                break;
                }	
            case DCTM_AC_CONN_LOOP_SE:
                {
                dcout << "\nSetting connection to [DCTM_AC_CONN_LOOP_SE]" << std::endl;
                UTL_GDT_SYNTAX3(UTL::DSP.Connect, dctm_dyn__hf, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
                break;
                }	
            }
        }

    if (PropertyExists(DSP_DCTM_GDT_ASRC_OFFSET) && PropertyHasNewValue(DSP_DCTM_GDT_ASRC_OFFSET, Pin)) 
        {
        double offset = GetPropertyValueFloatS(DSP_DCTM_GDT_ASRC_OFFSET, Pin);
        dcout << "\nSetting source offset :" << offset << std::endl;
        UTL_GDT_SYNTAX2(UTL::DSP.SetCommonModeOffset, dctm_dyn__hf, offset);
        }
    
    TmpRestoreFunction(dctm_dyn__hf + dctm_dyn__lf + dctm_dyn__mh + dctm_dyn__ml, save_fct);
    ReleaseDctmPins();
    
#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::ApplyACProperties()...\n");
#endif
    }




//-----------------------------------------------------------------------------
// This method is used to handle situations where user changes to one control affect the values or
// visibility state of other controls.  For example, a mutually exclusive set of relays...closing
// one should force the others open.  Another example could be a drop down list control that's only
// enabled or visible when a relay is closed that corresponds to it's usage.
//
// NOTE: If a property does not exist for the given Pin PropertyHasNewValue returns false.
//
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::CheckProperties(const PinM& Pin)
{
    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::CheckProperties()...\n");
   	#endif
	

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::CheckProperties()...\n");
   	#endif
}

//-----------------------------------------------------------------------------
// The purpose of this method is to perform an operation on the given Pins. Its naturally called
// for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//-----------------------------------------------------------------------------
void DSP_DCTM_GDT_Instrument::DoOperation(const PinML& Pins, int Operation)
{
    #ifdef TRACE_DSP_GDT
	    printf("TRACE[DSP_GDT]=> Entering DSP_DCTM_GDT_Instrument::DoOperation() with %u pins { ", Pins.GetNumPins());
		for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++)
    printf("%s ", (const char*)((*pinIter).GetName()));
  printf("}\n");
#endif

  switch (Operation) {
    case DSP_GDT_OP_INITIALIZE:
        UTL::DSP.Initialize(Pins);
        break;

        case DSP_GDT_OP_PREPARE: 
            {
                StringS patternName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pins[0]); 

                #ifdef TRACE_DSP_GDT                                     
                printf("TRACE[DSP_GDT]=> Selecting ");patternName.Print();
                #endif 

                UTL::DSP.Select(patternName, Pins);
                UTL::DSP.Prepare(); 
            }
            break; 
    case DSP_GDT_OP_START:
        UTL::DSP.Start(Pins);
        break;
    case DSP_GDT_OP_STOP:
        UTL::DSP.Stop(Pins);
        break;
    case DSP_GDT_OP_GEN_INTERNAL_TRIGGERS:
        UTL::DSP.GenerateInternalTriggers(Pins);
        break;
  case DSP_GDT_OP_APPLY_STATIC_DC_OUTPUT: {
			int	numPins = Pins.GetNumPins();
			FloatM1D staticDC(numPins, 0.0);
			staticDC.SetUnits("V");

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      for (int pinIndex = 0; pinIndex < numPins; pinIndex++ ) {
					FloatS	value = GetPropertyValueFloatS(DSP_GDT_PR_STATIC_DC_VALUE, Pins[pinIndex]);
					staticDC[*siter][pinIndex] = value;

                        #ifdef TRACE_DSP_GDT 
                        printf("TRACE[DSP_GDT]=> Read back from the panel static value = ");value.Print();
                        printf("TRACE[DSP_GDT]=> Static DC Value %d %d = %lf\n", *siter, pinIndex, staticDC[*siter][pinIndex]);
                        #endif 
                    } 
                } 
                UTL::DSP.SetStaticDCOutput(Pins, staticDC ); 
		}
        break;
    case DSP_GDT_OP_APPLY_SEQUENCER_FLAGS:
        // TODO some time in the future?
        break;
    }

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_DCTM_GDT_Instrument::DoOperation()...\n");
    #endif
}
