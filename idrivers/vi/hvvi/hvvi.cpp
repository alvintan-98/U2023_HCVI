////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Anthony Thongkham
// HVVI driver.
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "hvvi.h"
#include "Hvvi/Hvvi.h"
#include "InitTester.h"
#include "UTLLevelsDriverSupport.h"
#include "UTLVIParallelMeasureSupport.h"
#include "UTLConnectionManager.h"
#include <cmath>
#include <mutex>
#include "Sequencer.h"
#include "target_name.h"
#include "config/xseries_hvvi/HVVIGlobals.h"
//#include "config/infrastructures/PhxInfrastruc/globals/UTLPHXResource.h" // including globals/UTLPHXHelpers.h
// lc-comp/core/testerbus
#include "manager/TesterBusIf.h"

#include "XDB/Phoenix/derived/registers/HVVI.h" // Must be defined before legacy HVVI due to #define usage in registers definitions.
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "config/phx_hvvi/HVVI_MatrixDefines.h"
#include "PhxXAdapterUtils.h"
#include "matrix/hvvi_mtx/hvvi_mtx.h"

using namespace LTXC;

extern void EV_BreakPoint(const char* breakPointName);

#define UTL_DRV_TRACE debug_trace

#define DEBUG_FLAG true

////////////////////////////////////////////////////////////////////////////////
// Globals:
////////////////////////////////////////////////////////////////////////////////
namespace {

#define UTL_HVVI_MAX_CHANNELS (256)
#define MAX_RESOURCES_PER_CHANNEL_HVVI_PHX (6)
#define HVVI_MAX_BOARDS_PHX (40)

int const MAX_RESOURCES_XS(UTL_HVVI_MAX_CHANNELS);
int const MAX_RESOURCES_PHX(40/*LTXC::MAX_PHYSICAL_SLOTS_PER_BUCKET*/ * LTXC::MAX_CHANNELS_PER_BOARD_HVVI);
// int const MAX_RESOURCES_PHX(LTXC::MAX_PHYSICAL_SLOTS * LTXC::MAX_RESOURCES_PER_BOARD_HVVI);

bool is_HVVI_PHX = false;
int  resources_per_channel = 1;
int  resources_per_board = MAX_RESOURCES_PER_BOARD_HVVI;

// board list
UTL_DRIVER::UTL_BOARD_ENTRY_LIST HvviBoardList;

#define HVVI_MAX_MAX_RAIL		(  100.0 )
#define HVVI_MIN_MAX_RAIL		(   40.0 )
#define HVVI_MAX_MIN_RAIL		(  -40.0 )
#define HVVI_MIN_MIN_RAIL		( -100.0 )

#define HVVI_ICLAMP_MAX       ( 0.5 )
#define HVVI_ICLAMP_MIN       (-0.5 )

#define HVVI_VCLAMP_MAX       ( 102.0 )
#define HVVI_VCLAMP_MIN       (-40.0 )
#define HVVI_VCLAMP_MIN_PHX   (-102.0 )

#define HVVI_MIN_VOLTAGE      (-40.0 ) 
#define HVVI_MIN_VOLTAGE_PHX  (-100.0 )
#define HVVI_MIN_CURRENT   	  ( -0.5 )

#define HVVI_MAX_PULSED_CURRENT      ( 0.5 ) 
#define HVVI_MIN_PULSED_CURRENT      (-0.5 ) 
#define HVVI_MAX_CONTINUOUS_CURRENT  ( 0.05 ) 
#define HVVI_MIN_CONTINUOUS_CURRENT  (-0.05 ) 

#define HVVI_MAX_VRANGE       ( 100.0 )   
#define HVVI_MIN_VRANGE       ( 2.5 )   

#define HVVI_MAX_IRANGE       ( 0.5 )   
#define HVVI_MIN_IRANGE       ( 5e-6 )   

#define HVVI_DEFAULT_IRANGE   ( 0.05 )
#define HVVI_DEFAULT_VRANGE   ( 10.0 )
#define HVVI_DEFAULT_VOLTAGE  ( 0.0 )
#define HVVI_DEFAULT_CURRENT  ( 0.0 )
#define HVVI_DEFAULT_ICLAMP_MIN ( -0.05 )
#define HVVI_DEFAULT_ICLAMP_MAX (  0.05 )
#define HVVI_DEFAULT_VCLAMP_MIN ( -10.0 )
#define HVVI_DEFAULT_VCLAMP_MAX (  10.0 )

// These limits 0.833 - 50.0 are per Todor March 27, 2009
// Also, if gain is not 0.833, 8.333, 5, or 50, you should fault
#define HVVI_RIPPLE_GAIN_MIN    5.0
#define HVVI_RIPPLE_GAIN_MAX   50.0

//	Previously for Central ADC:
	//	SAMPLE_PERIOD_RESOLUTION = 120 ns
	//	SAMPLE_PERIOD_MINIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 42 	= 5.0400 us
	//	SAMPLE_PERIOD_MAXIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 65535 = 7.8642 ms
#define HVVI_MEASURE_DELAY_MIN_CENTRAL ( 5.04e-6 ) // min neasure delay for Central ADCs
//	Presently for Parallel ADCs:
	//	SAMPLE_PERIOD_RESOLUTION = 160 ns
	//	SAMPLE_PERIOD_MINIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 0x19 	=  4.0000 us
	//	SAMPLE_PERIOD_MAXIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 65535 = 10.4856 ms

    // For Parallel ADCs, SAMPLE_PERIOD_MAXIMUM is actually 4us * 65535 ~= 262ms.  
    // However as a practical limit for end users, we will set it to 5ms.
    // X-series maximum was previously set to 5ms and will remain there.
    // - Henry Benson & Chris Hannaford, Jul 27, 2015

#define HVVI_MEASURE_DELAY_MIN  ( 4.0e-6 )   // min neasure delay for Parallel ADCs (HPVIx)
#define HVVI_MEASURE_DELAY_MAX  ( 0.005 )    // max measure delay of 5 mS

#define HVVI_MAX_SAMPLES        ( 4096  )    // max samples
#define HVVI_MIN_SAMPLES        ( 1     )    // min samples

#define HVVI_DEFAULT_BANDWIDTH  ( 5300.0 )
#define HVVI_MAX_BANDWIDTH ( 678600.0 )
#define HVVI_MIN_BANDWIDTH ( 5300.0 )

const int MIN_STEP_DELAY(5);   // 5 micro sec
const int MAX_STEP_DELAY(50);  // 50 micro sec

int     HWTypeHVVI = UTL_INVALID_HARDWARE_TYPE;
int HWTypeHVVIMTX = UTL_INVALID_HARDWARE_TYPE;
double measure_delay_min = HVVI_MEASURE_DELAY_MIN_CENTRAL;
double hvvi_min_voltage = HVVI_MIN_VOLTAGE;
double hvvi_vclamp_min = HVVI_VCLAMP_MIN;

typedef UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> HVVI_MATRIX_PR_STATE;

HVVI_DRIVER          *HVVIDriver        = NULL;
UTL_PROPERTY_MANAGER  *hvviPropertyMgr  = NULL;
UTL_DELAY_MANAGER     *delayMgr         = NULL;
StiHvvi               *hvvi             = NULL;
HVVI_MATRIX_PR_STATE *HVVIprMtxPRState  = NULL;

// return the HVVI Matrix State property for cache update
HVVI_MATRIX_PR_STATE *getPrMtxState() {
    if (!HVVIprMtxPRState) {
        if (is_HVVI_PHX)
        {
            UTL_PROPERTY_MANAGER *matrixPropManager(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME));
            UTL_DRIVER *mtxStateDriver(matrixPropManager->GetDriver(MATRIX_PR_STATE, HVVI_MTX_DRIVER::GetHardwareType()));
            HVVIprMtxPRState = dynamic_cast<HVVI_MATRIX_PR_STATE *>(mtxStateDriver->GetProperty(MATRIX_PR_STATE));
        }
    }
    return HVVIprMtxPRState;
}

namespace {
    // StoredStatesManager->IsSequenceRecording()
    bool IsSeqRecord()
    {
       return UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording();
    }
}

namespace {
    // The following globals carry setup information (PerSlot) to the Read properties that
    // execute or finish the last mesurement.
    typedef std::map<int, bool> SlotToLastMeasureStarted_t;
    typedef std::map<int, HVVI_CHANNEL_MODE> SlotToLastMeasureType_t;

    SlotToLastMeasureStarted_t  SlotToLastMeasureStarted;
    SlotToLastMeasureType_t     SlotToLastMeasureType;

    bool isLastMeasureStarted(int slot) {
        SlotToLastMeasureStarted_t::const_iterator itr(SlotToLastMeasureStarted.find(slot));
        if (itr == SlotToLastMeasureStarted.end())
            return false;
        return (itr->second);
    }
    HVVI_CHANNEL_MODE getLastMeasureType(int slot) {
        SlotToLastMeasureType_t::const_iterator itr(SlotToLastMeasureType.find(slot));
        if (itr == SlotToLastMeasureType.end())
            return HVVI_MODE_VOLTAGE;
        return (itr->second);
    }
}

////////////////////////////////////////////////////
// GDT class
////////////////////////////////////////////////////
class HVVI_GDT_Instrument: public UTL_VI_GDT_Instrument
{
public:
    HVVI_GDT_Instrument(int hwType):UTL_VI_GDT_Instrument ( hwType )
    {
    }

    void InitializeSpecific(void);
};

unsigned int debug_trace = 0;
unsigned ConnID = 0;

int UsageMap[UTL_HVVI_MAX_CHANNELS+1];

namespace {
	// Pin/Cache indexer for the OSPREY/DiamondX HVVIx instrument.
	//  This has multiple dut connections for every instrument channel.
   	class HVVIxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
   		const Core::InstrumentTypeInfo *_typeInfo;
	public:
   		HVVIxPinIndexer(): _typeInfo(NULL) {}
		~HVVIxPinIndexer() {}

		static int ItemsPerInstr() {
			return Phoenix::HVVI_MatrixDefines::ChanSize;
		}

		int GetPinInstance(const utl_PinSRec &ps) const {
			// const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
			// int instance(Phoenix::HVVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
			// instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr()) + 1;
			// return instance;
			return ( ps.GetInstance() / MAX_RESOURCES_PER_CHANNEL_HVVI_PHX );
		}

		int GetNumInstances(int numInstances) const {
			if (_typeInfo)
			{
				int num(_typeInfo->getInstrumentList().size() * ItemsPerInstr());
				return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
			}
			else
				return numInstances;
		}

		void SetTypeInfo(const Core::InstrumentTypeInfo &tInfo)
		{
			_typeInfo = &tInfo;
		}

	private: // Disallow copies of any kind;
		HVVIxPinIndexer(const HVVIxPinIndexer&);
		HVVIxPinIndexer &operator=(const HVVIxPinIndexer&);
	};

	HVVIxPinIndexer hvvix_indexer;
   	const UTL_PROPERTY_PINBASE_INDEXER *hvviIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
}

// return true is on simulator
bool isSim() {
  static bool isSim = UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
  return isSim;
}

class Timer
{
  private:
    timeval m_startTime;

  public:

    void startTimer()
    { 
      gettimeofday(&m_startTime, NULL);       
    }

    // elapse time is in seconds
    double elapseTime() const
    { 
      timeval stopTime;
      gettimeofday(&stopTime, NULL);
      double elapsedTime;
      elapsedTime = (double)( stopTime.tv_sec - m_startTime.tv_sec ) +
        ( (double)( stopTime.tv_usec - m_startTime.tv_usec ) * 1e-6 ); // us to sec
      return elapsedTime;
    }
};

////////////////////////////////////////////////////////////////////////////////
// begin Settling time calculation
////////////////////////////////////////////////////////////////////////////////
// Ts = FA*dV + FB
struct HvviSettlingTimeFactors
{
    double FA;        // slew rate
    double FB;        // settle time
};

// These arrays are addressed with the legacy HVVI_RANGES enum.
HvviSettlingTimeFactors range2p5VBw5300HzFactors[] = // 2.5V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000025200, 0.000205},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000060480, 0.000260},                 // 5   uA
};

HvviSettlingTimeFactors range2p5VBw10400HzFactors[] = // 2.5V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000235},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000045360, 0.000195},                 // 5   uA
};

HvviSettlingTimeFactors range2p5VBw20900HzFactors[] = // 2.5V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000245},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range2p5VBw42000HzFactors[] = // 2.5V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000255},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range2p5VBw84200HzFactors[] = // 2.5V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000265},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range2p5VBw169300HzFactors[] = // 2.5V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000275},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw5300HzFactors[] = // 5V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000040320, 0.000165},                 // 500 mA 
    {0.000040320, 0.000124},                 // 50  mA 
    {0.000025200, 0.000180},                 // 5   mA 
    {0.000050400, 0.000084},                 // 500 uA 
    {0.000055440, 0.000074},                 // 50  uA
    {0.000075600, 0.000215},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw10400HzFactors[] = // 5V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000225},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000050400, 0.000180},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw20900HzFactors[] = // 5V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000235},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000010080, 0.000240},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw42000HzFactors[] = // 5V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000245},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000020160, 0.000170},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw84200HzFactors[] = // 5V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000255},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range5VBw169300HzFactors[] = // 5V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005040, 0.000265},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000000000, 0.000230},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw5300HzFactors[] = // 10V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000047040, 0.000114},                 // 500 mA 
    {0.000042000, 0.000099},                 // 50  mA 
    {0.000042000, 0.000099},                 // 5   mA 
    {0.000035280, 0.000119},                 // 500 uA 
    {0.000080640,-0.000203},                 // 50  uA
    {0.000109200,-0.000027},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw10400HzFactors[] = // 10V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000018480, 0.000149},                 // 500 mA 
    {0.000013440, 0.000149},                 // 50  mA 
    {0.000011760, 0.000159},                 // 5   mA 
    {0.000013440, 0.000149},                 // 500 uA 
    {0.000026880, 0.000069},                 // 50  uA
    {0.000080640, 0.000003},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw20900HzFactors[] = // 10V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000001680, 0.000240},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000070560,-0.000022},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw42000HzFactors[] = // 10V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000001680, 0.000250},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000067200,-0.000042},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw84200HzFactors[] = // 10V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000001680, 0.000260},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000053760,-0.000032},                 // 5   uA
};

HvviSettlingTimeFactors range10VBw169300HzFactors[] = // 10V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000001680, 0.000270},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000018480, 0.000119},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw5300HzFactors[] = // 25V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000045360, 0.000094},                 // 500 mA 
    {0.000045360, 0.000039},                 // 50  mA 
    {0.000044240, 0.000060},                 // 5   mA 
    {0.000044240, 0.000070},                 // 500 uA 
    {0.000050400, 0.000044},                 // 50  uA
    {0.000150080,-0.000615},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw10400HzFactors[] = // 25V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000021840, 0.000114},                 // 500 mA 
    {0.000020720, 0.000075},                 // 50  mA 
    {0.000021280, 0.000072},                 // 5   mA 
    {0.000023520, 0.000039},                 // 500 uA 
    {0.000026880, 0.000059},                 // 50  uA
    {0.000112560,-0.000430},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw20900HzFactors[] = // 25V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000011200, 0.000123},                 // 500 mA 
    {0.000010640, 0.000075},                 // 50  mA 
    {0.000011760, 0.000054},                 // 5   mA 
    {0.000003920, 0.000181},                 // 500 uA 
    {0.000016240, 0.000057},                 // 50  uA
    {0.000094640,-0.000348},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw42000HzFactors[] = // 25V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000003360, 0.000210},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000008960, 0.000096},                 // 50  uA
    {0.000082880,-0.000267},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw84200HzFactors[] = // 25V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000000560, 0.000262},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000001680, 0.000205},                 // 50  uA
    {0.000050400, 0.000255},                 // 5   uA
};

HvviSettlingTimeFactors range25VBw169300HzFactors[] = // 25V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000000560, 0.000272},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000000000, 0.000230},                 // 50  uA
    {0.000033040, 0.000435},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw5300HzFactors[] = // 50V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000046830, 0.000042},                 // 500 mA 
    {0.000045990, 0.000028},                 // 50  mA 
    {0.000046200, 0.000018},                 // 5   mA 
    {0.000047460, 0.000001},                 // 500 uA 
    {0.000055230,-0.000067},                 // 50  uA
    {0.000372750,-0.006176},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw10400HzFactors[] = // 50V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000022470, 0.000097},                 // 500 mA 
    {0.000022470, 0.000041},                 // 50  mA 
    {0.000022890, 0.000036},                 // 5   mA 
    {0.000023310, 0.000035},                 // 500 uA 
    {0.000029820,-0.000011},                 // 50  uA
    {0.000278460,-0.004569},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw20900HzFactors[] = // 50V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000011340, 0.000118},                 // 500 mA 
    {0.000011760, 0.000042},                 // 50  mA 
    {0.000011340, 0.000052},                 // 5   mA 
    {0.000011760, 0.000057},                 // 500 uA 
    {0.000017430, 0.000026},                 // 50  uA
    {0.000235200,-0.003871},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw42000HzFactors[] = // 50V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000006090, 0.000128},                 // 500 mA 
    {0.000004410, 0.000120},                 // 50  mA 
    {0.000004830, 0.000109},                 // 5   mA 
    {0.000005460, 0.000094},                 // 500 uA 
    {0.000011550, 0.000032},                 // 50  uA
    {0.000211260,-0.003454},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw84200HzFactors[] = // 50V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000001470, 0.000234},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000210, 0.000225},                 // 500 uA 
    {0.000007770, 0.000061},                 // 50  uA
    {0.000189210,-0.002887},                 // 5   uA
};

HvviSettlingTimeFactors range50VBw169300HzFactors[] = // 50V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000000210, 0.000275},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000000, 0.000230},                 // 5   mA 
    {0.000000000, 0.000230},                 // 500 uA 
    {0.000005250, 0.000099},                 // 50  uA
    {0.000175770,-0.002622},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw5300HzFactors[] = // 100V range, BW=5300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000046284, 0.000078},                 // 500 mA 
    {0.000048048,-0.000031},                 // 50  mA 
    {0.000048384,-0.000039},                 // 5   mA 
    {0.000049308,-0.000060},                 // 500 uA 
    {0.000061236,-0.000308},                 // 50  uA
    {0.000197904,-0.001249},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw10400HzFactors[] = // 100V range, BW=10400, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000023352, 0.000080},                 // 500 mA 
    {0.000023352, 0.000020},                 // 50  mA 
    {0.000023520, 0.000013},                 // 5   mA 
    {0.000024276, 0.000009},                 // 500 uA 
    {0.000032592,-0.000124},                 // 50  uA
    {0.000195804,-0.002896},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw20900HzFactors[] = // 100V range, BW=20900, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000011760, 0.000099},                 // 500 mA 
    {0.000011592, 0.000055},                 // 50  mA 
    {0.000011844, 0.000040},                 // 5   mA 
    {0.000012348, 0.000036},                 // 500 uA 
    {0.000019068,-0.000035},                 // 50  uA
    {0.000178500,-0.002861},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw42000HzFactors[] = // 100V range, BW=42000, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000005880, 0.000132},                 // 500 mA 
    {0.000005796, 0.000059},                 // 50  mA 
    {0.000005712, 0.000073},                 // 5   mA 
    {0.000006468, 0.000048},                 // 500 uA 
    {0.000012264,-0.000006},                 // 50  uA
    {0.000166236,-0.002771},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw84200HzFactors[] = // 100V range, BW=84200, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000002772, 0.000167},                 // 500 mA 
    {0.000002268, 0.000142},                 // 50  mA 
    {0.000002100, 0.000148},                 // 5   mA 
    {0.000002772, 0.000122},                 // 500 uA 
    {0.000008904, 0.000009},                 // 50  uA
    {0.000159432,-0.002787},                 // 5   uA
};

HvviSettlingTimeFactors range100VBw169300HzFactors[] = // 100V range, BW=169300, Gain=0
{
    {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}, // skip V ranges and MOD POS/NEG
    {0.000000672, 0.000254},                 // 500 mA 
    {0.000000000, 0.000230},                 // 50  mA 
    {0.000000084, 0.000227},                 // 5   mA 
    {0.000000420, 0.000214},                 // 500 uA 
    {0.000006972, 0.000014},                 // 50  uA
    {0.000155484,-0.002941},                 // 5   uA
};

void getFvSettlingTime (
    double vStart,
    double vStop,
    HVVI_RANGES vrangeEnum, 
    HVVI_RANGES irangeEnum, 
    double bandwidth,
    double & accumulatedTime) 
// This function calculates the settling time in seconds for FV mode and 
// adds it to the accumulatedTime argument.
{
    double settlingTime = 0.0;
    double const vStep(fabs(vStop - vStart));
    HvviSettlingTimeFactors *pFactors;
    
    switch (vrangeEnum)
    {
        case HVVI_RANGE_100V:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range100VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range100VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range100VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range100VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range100VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range100VBw5300HzFactors;
            break;
        case HVVI_RANGE_50V:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range50VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range50VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range50VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range50VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range50VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range50VBw5300HzFactors;
            break;
        case HVVI_RANGE_25V:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range25VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range25VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range25VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range25VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range25VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range25VBw5300HzFactors;
            break;
        case HVVI_RANGE_10V:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range10VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range10VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range10VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range10VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range10VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range10VBw5300HzFactors;
            break;
        case HVVI_RANGE_5V:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range5VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range5VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range5VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range5VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range5VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range5VBw5300HzFactors;
            break;
        case HVVI_RANGE_2P5V:
        default:
            if (fabs(bandwidth - 169300.0) <= 1e-3)
                pFactors = range2p5VBw169300HzFactors;
            else if (fabs(bandwidth - 84200.0) <= 1e-3)
                pFactors = range2p5VBw84200HzFactors;
            else if (fabs(bandwidth - 42000.0) <= 1e-3)
                pFactors = range2p5VBw42000HzFactors;
            else if (fabs(bandwidth - 20900.0) <= 1e-3)
                pFactors = range2p5VBw20900HzFactors;
            else if (fabs(bandwidth - 10400.0) <= 1e-3)
                pFactors = range2p5VBw10400HzFactors;
            else if (fabs(bandwidth - 5300.0) <= 1e-3)
                pFactors = range2p5VBw5300HzFactors;
            break;
    }

    HvviSettlingTimeFactors const & factor(pFactors[irangeEnum]);
    settlingTime = factor.FA * vStep + factor.FB;

#if 0
    std::cout << "getFvSettlingTime: vStep = " << vStep
        << ", vrange = " << vrangeEnum
        << ", irange = " << irangeEnum
        << ", bandwidth = " << bandwidth
        << ", FA = " << factor.FA
        << ", FB = " << factor.FB
        << ", accTime = " << accumulatedTime
        << ", setTime = " << settlingTime
        << std::endl;
#endif

    if (settlingTime > accumulatedTime)
        accumulatedTime = settlingTime;
}

enum HVVI_CONNECTION_TYPE
{
    HVVI_CONNECTION_FORCE_SENSE,
    HVVI_CONNECTION_ABUS
};       

// This function returns the connection settling time in us.
void getConnectSettlingTime (HVVI_CONNECTION_TYPE type, CONNECT_STATE state, double& accumulatedTime) 
{
    double settlingTime = 0.0;

    switch (type)
    {
        case HVVI_CONNECTION_FORCE_SENSE:
            settlingTime = (CONNECT_ON == state) ? 400.0 : 200.0;
            break;
        case HVVI_CONNECTION_ABUS:
            settlingTime = (CONNECT_ON == state) ? 300.0 : 50.0;
            break;
    }

    if (settlingTime > accumulatedTime)
      accumulatedTime = settlingTime;
}       
////////////////////////////////////////////////////////////////////////////////
// end Settling time calculation
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_ICLAMP_MIN (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_ICLAMP_MIN, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_DEFAULT_ICLAMP_MIN,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HVVI_ICLAMP_MIN;
        maxi = 0;               
    }

}; 
HVVI_PR_ICLAMP_MIN	*HVVIPRIClampMin = NULL;
       

class HVVI_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_ICLAMP_MAX (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_ICLAMP_MAX, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_DEFAULT_ICLAMP_MAX,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0;
        maxi = HVVI_ICLAMP_MAX;
    }

};
HVVI_PR_ICLAMP_MAX	*HVVIPRIClampMax = NULL;

       
class HVVI_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_MEASURE_IRANGE (int maxResources) :
       UTL_PROPERTY_FLOAT_PM1D (
           VI_PR_MEASURE_IRANGE,
           UTL_PROPERTY_CACHE_ONLY,
           maxResources,
           HVVI_DEFAULT_IRANGE,
           *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = -HVVI_MAX_IRANGE;
        maxi = HVVI_MAX_IRANGE;
    }

};
HVVI_PR_MEASURE_IRANGE	*HVVIPRMeasureIRange = NULL;


////////////////////////////////////////////////////////////////////////////////
// begin Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    HVVI_PR_TIMEOUT ():
        UTL_PROPERTY_FLOAT_S (
            VI_PR_TIMEOUT, 
            UTL_PROPERTY_CACHE_ONLY,  
            1.0) 
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = 0.0;
        maxi = 120.0;
    }
};
HVVI_PR_TIMEOUT		*HVVIPRTimeout = NULL;

class HVVI_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>
{
public:
    HVVI_PR_ACCURACY (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(
            VI_PR_ACCURACY,  
            UTL_PROPERTY_WITHOUT_VALIDATE,
            maxResources,
            VI_ACCURACY_HIGH,
            *hvviIndexer)
    {
    }
  
    void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating
        // the cache.
    }
};
HVVI_PR_ACCURACY	*HVVIPRAccuracy = NULL;


class HVVI_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
    HVVI_PR_ALARM_STATUS (int maxResources):
    	UTL_PROPERTY_STRUCT_PINML(
            VI_PR_ALARM_STATUS, 
            UTL_PROPERTY_WITHOUT_CACHE)
    {
    }
 
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
        bool slotRead [OEM_TOTAL_SLOTS];
        bzero (slotRead, sizeof(slotRead));
        
        UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    	int alarmToClear = st.AlarmsToClear;
    	HVVI_TRANSIENT_ALARM_STATE transient_state;
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT channel    = mapToHvviBoardChannel(piter);
            UINT slot       = (*piter).GetBoardSlot();
            int  alarms     = 0;

            HVVI_CLAMP_ALARM_STATE clampState = hvvi->ClampAlarms(slot, channel);
            HVVI_GATE_ALARM_STATE gateState = hvvi->GateAlarms(slot, channel);

            if (is_HVVI_PHX)
        	{
        		transient_state = hvvi->TransientDetectAlarms(slot, channel);
    			if (transient_state & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
                	alarms |= VI_ALARM_TRANSIENT_HIGHLIMIT;
    			if (transient_state & HVVI_ALARM_TRANSIENT_LOWLIMIT)
                	alarms |= VI_ALARM_TRANSIENT_LOWLIMIT;
						// clear Transient Detect alarms
        		if (alarmToClear & (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT))
        		{
        			if (alarmToClear & VI_ALARM_TRANSIENT_HIGHLIMIT)
        			{
        				transient_state = HVVI_ALARM_TRANSIENT_HIGHLIMIT;
        				if (alarmToClear & VI_ALARM_TRANSIENT_LOWLIMIT)
        					transient_state = HVVI_TRANSIENT_ALARM_BOTH;
        			}
        			else
        				transient_state = HVVI_ALARM_TRANSIENT_LOWLIMIT;
        			hvvi->ClearTransientDetectAlarms(slot, channel, transient_state);
        		}
        	}

            switch (clampState)
            {
                case HVVI_ALARM_POSITIVE:
                    alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP; 
                    break;

                case HVVI_ALARM_NEGATIVE:
                    alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP; 
                    break;

                case HVVI_ALARM_BOTH:
                    alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP; 
                    break;
                default:
                    break;
            }

            switch (gateState)
            {
                case HVVI_ALARM_GATE:
                    alarms |= VI_ALARM_GATE; 
                    break;

                case HVVI_ALARM_DUTY:
                    alarms |= VI_ALARM_DUTY_CYCLE; 
                    break;

                case HVVI_ALARM_GATE_BOTH:
                    alarms |= VI_ALARM_GATE | VI_ALARM_DUTY_CYCLE; 
                    break;
                default:
                    break;
            }

            *viter = alarms;
            slotRead[slot] = true;
        }
        
        // Clear the alarms. Note that this is on a per slot basis 
        // and may wipe out alarms that have not been read.
        for (int idx = 0; idx < OEM_TOTAL_SLOTS; idx++)
        {
            if (slotRead[idx]) 
            {
            	if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
                hvvi->ClearClampAlarms(idx);
                if (alarmToClear & (VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE))
                hvvi->ClearGateAlarms (idx);
            }
        }
    }
};


class HVVI_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_DUTY_CYCLE_CREDIT (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D(
            VI_PR_DUTY_CYCLE_CREDIT, 
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 
            maxResources,
            1,
            *hvviIndexer)
    {
    }
 
    void Read(const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter (value, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = 1;
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Miscellaneous properties:
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//  begin Config
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_CONFIG_I (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_CONFIG_I,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            HVVI_MAX_PULSED_CURRENT,
            *hvviIndexer) {}
    
    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HVVI_MIN_PULSED_CURRENT;
        maxi = HVVI_MAX_PULSED_CURRENT;
    }

};
HVVI_PR_CONFIG_I	*HVVIPRConfigI = NULL;

class HVVI_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_CONFIG_V (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_CONFIG_V, 
            UTL_PROPERTY_WITHOUT_CACHE,
            maxResources,
            HVVI_MAX_VOLTAGE,
            *hvviIndexer) {}
    
    void Read (const utl_IPinML& pins, FloatM1D& value) 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = HVVI_MAX_VOLTAGE;
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = hvvi_min_voltage;
        maxi = HVVI_MAX_VOLTAGE;
    }
};
HVVI_PR_CONFIG_V	*HVVIPRConfigV = NULL;

class HVVI_PR_CONFIG_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
public:
    HVVI_PR_CONFIG_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (
            VI_PR_CONFIG_MODE, 
            UTL_PROPERTY_WRITE_ONLY,
            maxResources,
            VI_CONFIG_CONTINUOUS,
            *hvviIndexer)
    {
        AddConstraint(VI_CONFIG_PULSED);
        AddConstraint(VI_CONFIG_CONTINUOUS);
    } 
};
HVVI_PR_CONFIG_MODE		*HVVIPRConfigMode = NULL;

class HVVI_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HVVI_PR_CONFIG_SETUP (UTL_PROPERTY_DESCRIPTION description) : 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_CONFIG_SETUP, description) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
};

} // end of namespace

bool HVVI_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            break;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        {
            VIConfigModeM1D config(pins.GetNumPins(), st.Config);
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_CONFIG_MODE, pins, config))
                return false;
            break;
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        {
            FloatM1D maxV (pins.GetNumPins(), st.MaxV);
            FloatM1D maxI (pins.GetNumPins(), st.MaxI);

            if (!hvviPropertyMgr->ValidateProperty (VI_PR_CONFIG_V, pins, maxV) ||
                !hvviPropertyMgr->ValidateProperty (VI_PR_CONFIG_I, pins, maxI))
                return false;
       	    break;
        }
        default:
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported Task (VI.SetConfig)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}

#if 0
bool HVVI_PR_CONFIG_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            break; 
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            if (!HVVIPRConfigMode->Validate (hwType, st.Config))
                return false;
            break;
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
            if (!HVVIPRConfigV->Validate (hwType, st.MaxV) ||
            	!HVVIPRConfigI->Validate (hwType, st.MaxI))
                return false;
            break;
        default:
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI.SetConfig)", 
                            hwType, UTL_VOID, __FILE__, __LINE__);
            return false;
    }
    return true;
}
#endif

////////////////////////////////////////////////////////////////////////////////
// end Config
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// bigin Connect
////////////////////////////////////////////////////////////////////////////////
class HVVI_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
    HVVI_PR_SWITCH_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (
            VI_PR_SWITCH_MODE, 
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            VI_SWITCH_AUTO,
            *hvviIndexer)
    {
        AddConstraint (VI_SWITCH_AUTO);
        AddConstraint (VI_SWITCH_HOT);
    }   
};
HVVI_PR_SWITCH_MODE		*HVVIPRSwitchMode = NULL;


class HVVI_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
    HVVI_PR_CONNECT_PATH (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (
            VI_PR_CONNECT_PATH, 
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            VI_DISCONNECTED,
            *hvviIndexer)
    {
        AddConstraint(VI_TO_DUT);
        AddConstraint(VI_DISCONNECTED);
    } 

    void Get(const utl_IPinML& pins, UTL::EnumM1D<UTL::VI_CONNECT_PATH>& value) override;
};
HVVI_PR_CONNECT_PATH	*HVVIPRConnectPath = NULL;


class HVVI_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    HVVI_PR_HS_CONNECT_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
            VI_PR_HS_CONNECT_MODE, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            VI_MODE_LOCAL,
            *hvviIndexer)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        AddConstraint(VI_MODE_VM);
    }   
};
HVVI_PR_HS_CONNECT_MODE		*HVVIPRHSConnectMode = NULL;

void HVVI_PR_CONNECT_PATH::Get(const utl_IPinML &pins, UTL::EnumM1D<UTL::VI_CONNECT_PATH> &value)
{
    if (is_HVVI_PHX)
    {
        static UTL_PROPERTY_PINBASE_INDEXER const &hvviIndexer(GetIndexer());
        static UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(getPrMtxState()->GetIndexer());
        static UTL_PROPERTY_PINBASE_INDEXER const &hsConnectModeIndexer(HVVIPRHSConnectMode->GetIndexer());

        utl_IPinMLIter pinIter(pins.Begin());
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue(value, pinIter);
        for (; !pinIter.End(); ++pinIter)
        {
            // Get connect path per channel from cache.
            *ivalue = GetCache(hvviIndexer.GetPinInstance(*pinIter));

            if ((*ivalue == VI_TO_DUT) && (HVVIPRHSConnectMode->GetCache(hsConnectModeIndexer.GetPinInstance(*pinIter)) != VI_MODE_VM))
            {
                // Check the matrix check whether the specific pin is connected to DUT.
                unsigned int pin_state = getPrMtxState()->GetCache(mtxIndexer.GetPinInstance(*pinIter));
                unsigned int channel_port = (*pinIter).GetInstance() % Phoenix::HVVI_MatrixDefines::PortSize;

                pin_state &= ((MATRIX_PATH_A_HF << channel_port) | (MATRIX_PATH_A_HS << channel_port));

                if (!pin_state)
                {
                    *ivalue = VI_DISCONNECTED;
                }
            }
        }
    }
    else
    {
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>::Get(pins, value);
    }
}

class HVVI_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    HVVI_PR_LS_CONNECT_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
            VI_PR_LS_CONNECT_MODE, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            VI_MODE_REMOTE,
            *hvviIndexer)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
    }   
};
HVVI_PR_LS_CONNECT_MODE		*HVVIPRLSConnectMode = NULL;

static void GateOn_getFvSettlingTime (UINT slot, UINT chan, int instance, double & accumulatedTime);

class HVVI_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HVVI_PR_CONNECT_SETUP (UTL_PROPERTY_DESCRIPTION description, int maxResources):
        UTL_PROPERTY_STRUCT_PINML (VI_PR_CONNECT_SETUP, description) 
        , m_maxResources(maxResources)
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

private:
    int m_maxResources;
};

bool HVVI_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
        case UTL_VI_DISCONNECT_TASK:
            break;
        case UTL_VI_CONNECT_TASK:
            if ( !hvviPropertyMgr->ValidateProperty (VI_PR_CONNECT_PATH, pins, (st.Path)) ||
                 !hvviPropertyMgr->ValidateProperty (VI_PR_HS_CONNECT_MODE, pins, st.HSMode) )
              return false;
            break;
        case UTL_VI_CONNECT_DZ_TASK:          
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
                return false;
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI.Connect/Disconnect)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
    }

    // everything OK
    return true;
}


void HVVI_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced 
// voltage has already been queued if the instrument is cated on or will be at
// the gate on time. The FV does not need the instrument to be connected in 
// order to settle since the scenario for which we have characterized the 
// settling assumes no load.
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    double settlingTime = 0;

    HVVI_MATRIX_PR_STATE *HVVIprMtxPRState(getPrMtxState());

    if (st.Task == UTL_VI_CONNECT_DZ_TASK) {
        utl_IPinMLIter      piter;
        utl_IREnumM1DIter lsmiter (st.LSMode, piter);
        for (piter = pins.Begin(); !piter.End(); ++piter) {
            int instance ( hvviIndexer->GetPinInstance( *piter ) );
            VI_CONNECT_MODE lsMode = (VI_CONNECT_MODE)*lsmiter;

			// Update the HW:
			hvvi->ConnectLocalGroundSense ((*piter).GetBoardSlot(), (lsMode == VI_MODE_LOCAL) ? HVVI_RELAY_CLOSE: HVVI_RELAY_OPEN); 

            if (!HVVIPRLSConnectMode->IsRedundant (instance, lsMode)) {
                // Set the cache for all channels in that slot, because the
                // feature is per slot:   
                int firstInstance = instance - (instance % LTXC::MAX_CHANNELS_PER_BOARD_HVVI);
                for (int idx = firstInstance; idx < (firstInstance + LTXC::MAX_CHANNELS_PER_BOARD_HVVI); idx++)
				{
                    HVVIPRLSConnectMode->SetCache (idx, lsMode); 
				}

                // Accumulate the settling time:
			getConnectSettlingTime ( HVVI_CONNECTION_FORCE_SENSE, (lsMode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF, settlingTime);
        }
            }
        if (settlingTime != 0.0)
            delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s

        return;
    }

    // VI Connect / Disconnect task. 
    bool disconnect(st.Task != UTL_VI_CONNECT_TASK);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
    Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

    // Handle Matrix control if HW is present.
    Core::SitelessHwResource frcRsrcs; // Accumulation of mtx force Rsrcs (siteless), PinSRec loop handles selected site(s).
    Core::SitelessHwResource snsRsrcs; //  and matrix SenseRsrcs
    Core::SitelessHwResource dconRsrcs; // Rsrcs to disconnect (force/sense)
    Core::SitelessHwResource tmpRsrc;
    Core::SitelessHwResource tmpLSRsrc;
    Core::SitelessHwResource lowSnsRsrcs;
	typedef Core::SitelessResourceMemory<int> MatrixRelayData;
    MatrixRelayData mtxRelayData; // Organize data by unique values.
    MatrixRelayData mtxLSRelayData; // for Low Sense resources
    if (!st.InstrToMatrixOnly && (Core::TesterBusIf().getSystemConfiguratorName() == "PHX")) {

        Cosmos::BitMask progDutPins; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
        // Calculate SmartMatrix program table.
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

		utl_IPinMLIter piter;
		utl_IREnumM1DIter hsmiter (st.HSMode, piter); // Local/Remote Sense mode is per-pin, 
		for(piter = pins.Begin(); !piter.End(); ++piter) { 
			const Core::ResourceItem &rItm((*piter).GetTesterBusResourceItem());
			int insRelId(rItm.getInstrRelativeId());
			int mtxHwId(Phoenix::HVVI_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());
		
			const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
			if (!disconnect && frcRsrcs.hasIntersect(mtxRItem) && !progDutPins[rItm.getRsrcNum()]) {
                int aRelId(Phoenix::HVVI_MatrixDefines::calcInstrRelId((mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc()),
                                                                       mtxRelayData.find(mtxRItem).data()));
                const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc()));;
                const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
                const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
                std::stringstream detail;
                detail<<"Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
                if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
                 UTL_ReportError (UTL_ERR_INVALID_SETUP, "Multiple pin assignment detected.",
								  (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                return;
            }
			progDutPins += rItm.getRsrcNum();

			// Accum force / sense Rsrcs.
            frcRsrcs |= mtxRItem; // Accumulate Force and sense.

            tmpRsrc   = rMgr.getResourceItem(mtxHwId + Phoenix::HVVI_MatrixDefines::HSRsrcOffs); // Get tracking HiSense resource
            tmpRsrc  |= rMgr.getResourceItem(mtxHwId + Phoenix::HVVI_MatrixDefines::LSRsrcOffs); // Get tracking LoSense resource
            snsRsrcs |= tmpRsrc; // sns is both Hi/Lo 

			if (!disconnect) { 
	            VI_CONNECT_MODE mode((VI_CONNECT_MODE)*hsmiter);
				if (mode == VI_MODE_LOCAL) dconRsrcs |= tmpRsrc;  // Local mode, sns rsrc is to Open.
				if (mode == VI_MODE_VM)    dconRsrcs |= mtxRItem; // VMeas mode, frc rsrc is to Open.

                tmpRsrc |= mtxRItem;
                int rlyData(Phoenix::HVVI_MatrixDefines::calcRlyData(insRelId));
                mtxRelayData.assign(tmpRsrc, rlyData);

                //Low Sense control bit support
                tmpLSRsrc = rMgr.getResourceItem(mtxHwId + Phoenix::HVVI_MatrixDefines::LSRsrcOffs); // Get tracking LoSense resource
                lowSnsRsrcs |= tmpLSRsrc;
                mtxLSRelayData.assign(tmpLSRsrc, 0x4040);
            }
        }
    }

    //Gate Off where need it to prevent the Hot Switching of SmartMatix relays
    utl_IPinMLIter pinIter;
    UINT max_gate_switch_delay = 0; // gate switch max delay in microseconds
	UINT delay_slot;
	VIGateStateM1D gateState(pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateState);
	utl_IRWEnumM1DIter gateStateIter(gateState, pinIter);
	if (!frcRsrcs.empty() || !snsRsrcs.empty()) // Has SmartMatrix setup
	{
		for(pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
		{
			UINT chan = mapToHvviBoardChannel(pinIter);
			UINT slot = (*pinIter).GetBoardSlot();
			if (*gateStateIter == VI_GATE_ON)
			{
			    int instance = hvviIndexer->GetPinInstance(*pinIter);
			    if (HVVIPRSwitchMode->GetCache(instance) != VI_SWITCH_HOT)
			    {
					hvvi->GateOff(slot, chan, HVVI_GATEOFF_DEFAULT);
			    	UINT gate_switch_delay = hvvi->GetSwitchDelay(slot, chan);
			    	if (gate_switch_delay > max_gate_switch_delay)
			    	{
			    		max_gate_switch_delay = gate_switch_delay;
			    		delay_slot = slot;
			    	}
			    }
			}
		}
		if (max_gate_switch_delay > 0)
			hvvi->WaitWithSlotWrite(max_gate_switch_delay, delay_slot);
	}

    // Store the channels&slots to act upon here:
    int                 aryIdx = 0;
    UINT                chanAry[m_maxResources];
    UINT                slotAry[m_maxResources];

    if (disconnect) {

		Core::SitelessHwResource nsRsrc;
        if (!snsRsrcs.empty()) {
            // Open "sense" Matrix paths prior to Disconnecting the instrument and force paths.
            Core::Register &reg(hwc.getRegister());   // Open sense first.
            for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                reg.setResource(nsRsrc); // Point to sense resources.
                reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Disconnect opens entire sense node.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
            // Wait for sense Relays to open before changing instrument setting. 
            hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
        }

        // Build the channel&slot arrays and update the cache:
        for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
            int instance(hvviIndexer->GetPinInstance( *piter ));
            if (!HVVIPRConnectPath->IsRedundant (instance, UTL::VI_DISCONNECTED)) {    
                    HVVIPRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
                    HVVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
#if 0
					//	NOTE : DISCONNECT DOES NOT TOUCH DZ AKA LS CONNECTION 	- SPR 157567
					//	
                    // TBD: need to check if DZ is connecting to remote here
                    HVVIPRLSConnectMode->SetCache (instance, VI_MODE_REMOTE);
#endif

                chanAry[aryIdx] = (UINT)mapToHvviBoardChannel(piter);
                    slotAry[aryIdx] = (UINT)(*piter).GetBoardSlot();
                    aryIdx++;
                    
                    // Accumulate the settling time:
                getConnectSettlingTime ( HVVI_CONNECTION_FORCE_SENSE, CONNECT_OFF, settlingTime);
            }
        }

        // Update the HW:
        if (aryIdx) {
                hvvi->Disconnect (slotAry, chanAry, aryIdx);
            }

        if (!frcRsrcs.empty()) {
            Core::Register &reg(hwc.getRegister());
            for(Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                reg.setResource(nsRsrc); // Point to force resources.
                if (settlingTime != 0)
                    reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, ((int)settlingTime)); // Post delay into SmartMatrix fifo.
                reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Open the Matrix Force path.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            } // the UTL_DelayManager is linked to the HWContext.usDelay();

            // update matrix relay state cache
            if (is_HVVI_PHX) {
                UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(HVVIprMtxPRState->GetIndexer());
                for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                    int inst(mtxIndexer.GetPinInstance(*piter)); // channel num
                    HVVIprMtxPRState->SetCache(inst, NO_MATRIX_PATH); // all force and sense ports are open
                }
            }

            settlingTime = 0; // Matrix/relay fifo handles the delay.
        }
    }
    else {  // Connection type.

        if (!mtxRelayData.empty()) {
            // Open "other" Matrix paths prior to connecting Instrument to Matrix.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister());
            for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) { 
					tmpRsrc  = valItr.getResource();
					tmpRsrc &= dconRsrcs;
					if (tmpRsrc.any()) { // Local mode pin Sense paths to open.
						reg.setResource(tmpRsrc); 
						int openRlys(valItr.data() & 0xff00); // OpenData = program control with data = 0.
						reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
					}
					tmpRsrc  = valItr.getResource();
					tmpRsrc -= dconRsrcs;
					if (tmpRsrc.any()) { // Active sense pins, needing other paths open.
						reg.setResource(tmpRsrc); 
						int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
						reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
					}
				}
                reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
				if (!nsRsrc.hasIntersect(frcRsrcs)) { // If no force pins, need to add the tag.
					Core::HwStatus::TagPtr tag(reg.getTag(0));
					tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
					hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
				}
            }
            for(Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) { // Loop back thru for Force
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) { 
					tmpRsrc  = valItr.getResource();
					tmpRsrc &= dconRsrcs;
					if (tmpRsrc.any()) { // VMeas pins to open Force paths.
						reg.setResource(tmpRsrc); 
						int openRlys(valItr.data() & 0xff00); // OpenData = program control with data = 0.
						reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
					}
					tmpRsrc  = valItr.getResource();
					tmpRsrc -= dconRsrcs;
					if (tmpRsrc.any()) { // Active force pins, needing other paths open.
						reg.setResource(valItr.getResource()); // Point to all force rsrcs.
						int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
						reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
					}
                }
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
            // Wait for SmartMatrix Relays to open before changing instrument setting. 
            hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
        }
//***********************************************************************************************************************************************
        // Connect()   - high sense
        HVVI_CONNECTION_MODE legacyHsModeArray[m_maxResources];
        HVVI_SWITCH_MODE     legacySwitchModeArray[m_maxResources];
        VI_CONNECT_MODE      hsMode, hsModeFirst;
        UTL::VI_SWITCH_MODE  switchMode, switchModeFirst;
        bool allScalar = true;
        bool first_time = true;
        int arrayIdx = 0;
        int instance = 0;
        
        utl_IPinMLIter piter;
        utl_IREnumM1DIter hsmiter (st.HSMode, piter);
              
        for(piter = pins.Begin(); !piter.End(); ++piter) 
        {
          instance = hvviIndexer->GetPinInstance( *piter );
          hsMode = (VI_CONNECT_MODE)*hsmiter;
          switchMode = HVVIPRSwitchMode->GetCache(instance);

          if (is_HVVI_PHX)
          {
            // update matrix relay state cache
            UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(HVVIprMtxPRState->GetIndexer());
            int inst(mtxIndexer.GetPinInstance(*piter)); // channel num
            int utlPortInstance = piter->GetInstance() % MAX_RESOURCES_PER_CHANNEL_HVVI_PHX; // port num

            if (hsMode == VI_MODE_LOCAL)
              HVVIprMtxPRState->SetCache(inst, (MATRIX_PATH_A_HF << utlPortInstance));
            else if (hsMode == VI_MODE_REMOTE)
              HVVIprMtxPRState->SetCache(inst, ((MATRIX_PATH_A_HF << utlPortInstance) | (MATRIX_PATH_A_HS << utlPortInstance)));
            else
              HVVIprMtxPRState->SetCache(inst, (MATRIX_PATH_A_HS << utlPortInstance));
          }

          
          if (first_time == true)
          {
            hsModeFirst = hsMode;
            switchModeFirst = switchMode;
            first_time = false;
          }
          
          if ((switchMode != switchModeFirst) || (hsMode != hsModeFirst))
          {
            allScalar = false;
          }
          
          if (!HVVIPRHSConnectMode->IsRedundant(instance, hsMode) || !HVVIPRConnectPath->IsRedundant(instance, VI_TO_DUT) || first_time) 
          {
            HVVIPRHSConnectMode->SetCache (instance, hsMode);
            HVVIPRConnectPath->SetCache (instance, VI_TO_DUT);
            
            // Convert the connect mode:
            if (hsMode == VI_MODE_REMOTE) legacyHsModeArray[arrayIdx] = HVVI_REMOTE;
            else if (hsMode == VI_MODE_VM) legacyHsModeArray[arrayIdx] = HVVI_VM;
            else legacyHsModeArray[arrayIdx] = HVVI_LOCAL;
            
            if (switchMode == VI_SWITCH_HOT) legacySwitchModeArray[arrayIdx] = HVVI_HOT_SWITCH;
            else legacySwitchModeArray[arrayIdx] = HVVI_GATE_SWITCH;
            
            chanAry[arrayIdx] = (UINT)mapToHvviBoardChannel(piter);
            slotAry[arrayIdx] = (UINT)(*piter).GetBoardSlot();
            
            ++arrayIdx;
        
            // Accumulate the settling time:
            getConnectSettlingTime (HVVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settlingTime);
          }
        }
        
        // Update the HW:    
        if (allScalar) 
        {
        // scalar
          if (arrayIdx > 0) {
            hvvi->Connect (slotAry, chanAry, arrayIdx, legacyHsModeArray[0], legacySwitchModeArray[0]);
          }
        }
        else 
        { 
          // non-scalar
          for (int i=0; i<arrayIdx; ++i) 
          {
            hvvi->Connect (slotAry[i], chanAry[i], legacyHsModeArray[i],  legacySwitchModeArray[i]);
          }
        }

//***********************************************************************************************************************************************

        if (!mtxRelayData.empty()) { // Has SmartMatrix setup.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister());
            if (settlingTime != 0)
                for(Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, ((int)settlingTime)); // Post delay into SmartMatrix fifo.
                }

            // Assure force path connection is complete prior to closing sense path.
			tmpRsrc  = frcRsrcs;
			tmpRsrc -= dconRsrcs;
            for(Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {   // Close force first.
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) { 
                    reg.setResource(valItr.getResource()); // Point to Force rsrcs.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
                }
                reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            }

            //set low sense control bit
            for(Core::SegmentRsrcIter segItr(lowSnsRsrcs); !segItr.atEnd(); ++segItr) {   // Loop back through all Low Sense.
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				for(MatrixRelayData::iterator valItr(mtxLSRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
					reg.setResource(valItr.getResource());
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data());
				}
				reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1);
            }

            for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {   // Loop back thru for all Sense.
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				tmpRsrc  = nsRsrc;
				tmpRsrc -= dconRsrcs; // Subtract disconnect sense resources.
				if (tmpRsrc.empty())
                    reg.setResource(nsRsrc); // Assure segment is referenced for tag.
				else // only program active sense resources.
					for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) { 
						reg.setResource(valItr.getResource()); // Point to all affected rsrcs.
						reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
					}
                // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
            settlingTime = 0; // Matrix/relay fifo handles the delay.
        }
    } // End of connect section.
    
    //back to Gate On state
    if (!frcRsrcs.empty() || !snsRsrcs.empty())
    {
		if (max_gate_switch_delay > 0)
			hvvi->WaitWithSlotWrite(0, delay_slot); // wait for the completion of the relay switching
    	for(pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    	{
    		UINT chan = mapToHvviBoardChannel(pinIter);
    		UINT slot = (*pinIter).GetBoardSlot();
    		if (*gateStateIter == VI_GATE_ON)
    		{
			    int instance = hvviIndexer->GetPinInstance(*pinIter);
			    if (HVVIPRSwitchMode->GetCache(instance) != VI_SWITCH_HOT)
			    {
	    			hvvi->GateOn(slot, chan);
			    	GateOn_getFvSettlingTime (slot, chan, instance, settlingTime);
			    }
    		}
    	}
    }
    
    // Queue a settling delay:
    if (settlingTime != 0.0)
        delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}//end connect setup Write

class HVVI_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    HVVI_PR_GATE_STATE (int maxResources) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (
            VI_PR_GATE_STATE, 
            UTL_PROPERTY_WRITE_ONLY, 
            maxResources,
            VI_GATE_OFF_LOZ,
            *hvviIndexer)
    {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
        AddConstraint(VI_GATE_OFF_HIZ);
    }   

    void Write (const utl_IPinML& pins, const VIGateStateM1D& value); 
};
HVVI_PR_GATE_STATE		*HVVIPRGateState = NULL;

////////////////////////////////////////////////////////////////////////////////
// end Connect
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Trigger
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_MEASURE_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HVVI_PR_MEASURE_TRIGGER_STATUS_START(int maxResources):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
            VI_PR_MEASURE_TRIGGER_STATUS_START,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            CONNECT_OFF,
            *hvviIndexer)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }   
};
HVVI_PR_MEASURE_TRIGGER_STATUS_START	*HVVIPRMeasureTrigStatusStart = NULL;


class HVVI_PR_MEASURE_TRIGGER_SYNCREF_START: public UTL_PROPERTY_STRING_PM1D
{
public:
    HVVI_PR_MEASURE_TRIGGER_SYNCREF_START(int maxResources):
        UTL_PROPERTY_STRING_PM1D (
            VI_PR_MEASURE_TRIGGER_SYNCREF_START,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            "",
            *hvviIndexer)
    {
    }

};
HVVI_PR_MEASURE_TRIGGER_SYNCREF_START	*HVVIPRMeasureTrigSyncRefStart = NULL;

class HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START: public UTL_PROPERTY_INT_PM1D
{
public:
    HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START(int maxResources):
        UTL_PROPERTY_INT_PM1D (
            VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            -1,
            *hvviIndexer)
    {
    }   

};
HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START	*HVVIPRMeasureTrigSyncRefLineStart = NULL;


class HVVI_PR_MEASURE_TRIGGER_STATUS_STEP: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HVVI_PR_MEASURE_TRIGGER_STATUS_STEP(int maxResources):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
            VI_PR_MEASURE_TRIGGER_STATUS_STEP,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            CONNECT_OFF,
            *hvviIndexer)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }   
};
HVVI_PR_MEASURE_TRIGGER_STATUS_STEP		*HVVIPRMeasureTrigStatusStep = NULL;


class HVVI_PR_MEASURE_TRIGGER_SYNCREF_STEP: public UTL_PROPERTY_STRING_PM1D
{
public:
    HVVI_PR_MEASURE_TRIGGER_SYNCREF_STEP(int maxResources):
        UTL_PROPERTY_STRING_PM1D (
            VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            "",
            *hvviIndexer)
    {
    }   

};
HVVI_PR_MEASURE_TRIGGER_SYNCREF_STEP	*HVVIPRMeasureTrigSyncRefStep = NULL;


class HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP: public UTL_PROPERTY_INT_PM1D
{
public:
    HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP(int maxResources):
        UTL_PROPERTY_INT_PM1D (
            VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            -1,
            *hvviIndexer)
    {
    }   

};
HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP	*HVVIPRMeasureTrigSyncRefLineStep = NULL;


class HVVI_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HVVI_PR_TRIGGER_CONNECT() : 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate       (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write          (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool HVVI_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;

    // validate Task
    if ( (st.Task != UTL_VI_MEASURE_TRIGGER_CONNECT_TASK) &&
         (st.Task != UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK) &&
         (st.Task != UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported trigger task", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    // validate Type
    if ( (st.Type != VI_TRIGGER_START) && (st.Type != VI_TRIGGER_STEP) &&
         (st.Task == UTL_VI_MEASURE_TRIGGER_CONNECT_TASK ||
          st.Task == UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported trigger type", 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    
    return true;
}


void HVVI_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    
    const VI_TRIGGER_TYPE       type = st.Type; 
    const StringS               emptyStr("");
    utl_IPinMLIter              piter;

    // Update the cache:
    switch (st.Task) 
    {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        {
            utl_IRIntM1DIter liter (st.SyncRefLine, piter);
            for (piter = pins.Begin(); !piter.End(); piter++) 
            {
                if (type == VI_TRIGGER_START)
                {
                    int instance = hvviIndexer->GetPinInstance( *piter );
                    // set to start trigger
                    HVVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_ON);
                    HVVIPRMeasureTrigSyncRefStart->SetCache    (instance, st.SyncRef);
                    HVVIPRMeasureTrigSyncRefLineStart->SetCache        (instance, *liter);

                    // disconnect from step trigger
                    HVVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_OFF);
                    HVVIPRMeasureTrigSyncRefStep->SetCache     (instance, emptyStr);
                    HVVIPRMeasureTrigSyncRefLineStep->SetCache (instance, -1);
                }
                else
                {
                    int instance = hvviIndexer->GetPinInstance( *piter );
                    
                    // connect to step trigger
                    HVVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_ON);
                    HVVIPRMeasureTrigSyncRefStep->SetCache     (instance, st.SyncRef);
                    HVVIPRMeasureTrigSyncRefLineStep->SetCache (instance, *liter);

                    // disconnect from start trigger
                    HVVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_OFF);
                    HVVIPRMeasureTrigSyncRefStart->SetCache    (instance, emptyStr);
                    HVVIPRMeasureTrigSyncRefLineStart->SetCache        (instance, -1);
                }
            }
        }
        break;

        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        {
            for (piter = pins.Begin(); !piter.End(); piter++) 
            {
                if (type == VI_TRIGGER_START)
                {
                    int instance = hvviIndexer->GetPinInstance( *piter );
                    HVVIPRMeasureTrigStatusStart->SetCache     (instance, CONNECT_OFF);
                    HVVIPRMeasureTrigSyncRefStart->SetCache    (instance, emptyStr);
                    HVVIPRMeasureTrigSyncRefLineStart->SetCache(instance, -1);
                }
                else    
                {
                    int instance = hvviIndexer->GetPinInstance( *piter );
                    HVVIPRMeasureTrigStatusStep->SetCache      (instance, CONNECT_OFF);
                    HVVIPRMeasureTrigSyncRefStep->SetCache     (instance, emptyStr);
                    HVVIPRMeasureTrigSyncRefLineStep->SetCache (instance, -1);
                }
            }
        }
        break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// end Trigger
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Compensation
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_AMMETER_COMPENSATION : public UTL_PROPERTY_BOOL_PM1D
{
public:
    HVVI_PR_AMMETER_COMPENSATION (int maxResources) :
        UTL_PROPERTY_BOOL_PM1D (
            VI_PR_AMMETER_COMPENSATION,
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxResources,
            FALSE,
            *hvviIndexer)
    {}
};
HVVI_PR_AMMETER_COMPENSATION	*HVVIPRAmmeterCompensation = NULL;

class HVVI_PR_BANDWIDTH_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_BANDWIDTH_FREQUENCY (int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_BANDWIDTH_FREQUENCY,
            UTL_PROPERTY_WITHOUT_READ,
            maxResources,
            HVVI_DEFAULT_BANDWIDTH,
            *hvviIndexer)
    {}
    void GetConstraints(double &mini, double &maxi) const {
        mini = HVVI_MIN_BANDWIDTH;
        maxi = HVVI_MAX_BANDWIDTH;
    }
	bool	Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value); 
};
HVVI_PR_BANDWIDTH_FREQUENCY		*HVVIPRBandwidthFrequency = NULL;  

bool	HVVI_PR_BANDWIDTH_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
	utl_IPinMLIter		piter;
	utl_IRFloatM1DIter	viter (value, piter);

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int		instance = hvviIndexer->GetPinInstance( *piter );
		double	bandwidth = *viter;

		// SPR146240 : Removed checking for HVVI_MIN_BANDWIDTH
		//             When specified to bandwidth is less then HVVI_MIN_BANDWIDTH,
		//             it will rounded to nearest possible setting (5300 Hz)
              
		if( bandwidth > HVVI_MAX_BANDWIDTH )
		{
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Bandwidth frequency out of range.",
				*piter,
				"Value", 		FloatS(bandwidth),
				"Max constraint", 	FloatS(HVVI_MAX_BANDWIDTH),
				__FILE__, __LINE__);
			return false;
		}
	}
	return true;
}

void HVVI_PR_BANDWIDTH_FREQUENCY::Write (const utl_IPinML& pins, const FloatM1D& value) 
{
    utl_IPinMLIter   pinItr;
    utl_IRFloatM1DIter valueItr (value, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        int instance = hvviIndexer->GetPinInstance( *pinItr );
        UINT   channel  = mapToHvviBoardChannel(pinItr);
        UINT   slot     = (*pinItr).GetBoardSlot();
        double const bandwidth(*valueItr);

        if (!HVVIPRBandwidthFrequency->IsRedundant (instance, bandwidth)) {
            hvvi->SetBandWidth (slot, channel, bandwidth); 
            double actualBandwidth;
            hvvi->GetBandWidth(slot, channel, actualBandwidth);
            SetCache(instance, actualBandwidth);
        }
    }
}

class HVVI_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:   
    HVVI_PR_DEFAULT_BANDWIDTH (): 
        UTL_PROPERTY_INT_PINML (VI_PR_DEFAULT_BANDWIDTH, 
                                UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter   piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = hvviIndexer->GetPinInstance( *piter );
            HVVIPRBandwidthFrequency->SetCache(instance, HVVI_DEFAULT_BANDWIDTH);
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Compensation properties
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Ripple
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_RIPPLE_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>
{
public:
    HVVI_PR_RIPPLE_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>(
            propertyId,
            usageFlags,
            maxResources,
            VI_RIPPLE_DISCONNECTED,
            *hvviIndexer)
    {
        AddConstraint(VI_RIPPLE_TO_DUT);
        AddConstraint(VI_RIPPLE_TO_DUT_DIFF);
        AddConstraint(VI_RIPPLE_TO_ABUS);
        AddConstraint(VI_RIPPLE_TO_ABUS_DIFF);
        AddConstraint(VI_RIPPLE_DISCONNECTED);
    }   
};
HVVI_PR_RIPPLE_CONNECT_PATH		*HVVIPRRipplePath = NULL;

class HVVI_PR_RIPPLE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>
{
public:
    HVVI_PR_RIPPLE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>(
            propertyId,
            usageFlags,
            maxResources,
            VI_RIPPLE_NONINVERTED,
            *hvviIndexer)
    {
        AddConstraint(VI_RIPPLE_NONINVERTED);
        AddConstraint(VI_RIPPLE_INVERTED);
    }  
};
HVVI_PR_RIPPLE_MODE		*HVVIPRRippleMode = NULL;

class HVVI_PR_RIPPLE_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_RIPPLE_GAIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(
            propertyId,
            usageFlags,
            maxResources,
            HVVI_RIPPLE_GAIN_MAX,
            *hvviIndexer)
    {
    }
    void GetConstraints(double &mini, double &maxi) const
    {
        mini = HVVI_RIPPLE_GAIN_MIN;
        maxi = HVVI_RIPPLE_GAIN_MAX;
    }
//    bool Validate (int hwType, int pinIndex, const FloatM& value) const;
    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);
    
};
HVVI_PR_RIPPLE_GAIN		*HVVIPRRippleGain = NULL;

#if 0
bool HVVI_PR_RIPPLE_GAIN::Validate (int hwType, int pinIndex, const FloatM& value) const
{
    SiteIter siter;
    int path = HVVIPRRipplePath->GetCache(pinIndex);

    for (siter = ActiveSites.Begin() ; !siter.End() ; ++siter)
    {
        float gain = value[*siter];

        switch (path)
        {
            case VI_RIPPLE_TO_DUT:
            case VI_RIPPLE_TO_ABUS:
            case VI_RIPPLE_TO_DUT_DIFF:
            case VI_RIPPLE_TO_ABUS_DIFF:
                if ( (fabs(gain - 5.0) > 1e-3) && (fabs(gain - 50.0) > 1e-3) )
                {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                        "Invalid gain value for connection", *siter, "Gain", (FloatS)gain, __FILE__, __LINE__);
                    return false;
                }
                break;

            default:
                return false;
                break;
        }
        return true;
    }//end for
    return true;
}
#endif

bool HVVI_PR_RIPPLE_GAIN::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    utl_IPinMLIter   pItr;
    utl_IRFloatM1DIter vItr (value, pItr);

    for (pItr = pins.Begin(); !pItr.End(); pItr++)
    {
        int instance = hvviIndexer->GetPinInstance( *pItr );

        int rippleConnectPath = HVVIPRRipplePath->GetCache(instance);

        switch (rippleConnectPath)
        {
            case VI_RIPPLE_TO_DUT:
            case VI_RIPPLE_TO_ABUS:
            case VI_RIPPLE_TO_DUT_DIFF:
            case VI_RIPPLE_TO_ABUS_DIFF:
                if ( (fabs(*vItr - 5.0) > 1e-3) && (fabs(*vItr - 50.0) > 1e-3) )
                {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                        "Invalid gain value for connection", *pItr, "Gain", (FloatS)(*vItr), __FILE__, __LINE__);
                    return false;
                }
                break;
            case VI_RIPPLE_DISCONNECTED:
                break;
        }
    }
    return true;
}

void HVVI_PR_RIPPLE_GAIN::Write (const utl_IPinML& pins, const FloatM1D& value)
{
    utl_IPinMLIter   pItr;
    utl_IRFloatM1DIter vItr (value, pItr);

    bool redundant = true;
    for (pItr = pins.Begin(); !pItr.End(); pItr++)
    {
        int instance = hvviIndexer->GetPinInstance( *pItr );
        UINT channel = mapToHvviBoardChannel(pItr);
        UINT slot = (*pItr).GetBoardSlot();
        double const rippleGain(*vItr);
        if (!HVVIPRRippleGain->IsRedundant(instance, rippleGain)) {
            UTL::VI_RIPPLE_MODE const rippleMode(HVVIPRRippleMode->GetCache(instance));
            UTL::VI_RIPPLE_CONNECT_PATH const ripplePath(HVVIPRRipplePath->GetCache(instance));

            HVVI_MODULATION mode = HVVI_MOD_100V_NORMAL;
            if ( fabs(rippleGain -  5.0) <= 1.0e-3 )
            {
                if (rippleMode == VI_RIPPLE_NONINVERTED)
                    mode = HVVI_MOD_10V_NORMAL;
                else
                    mode = HVVI_MOD_10V_INVERTED;
            }
            else if (fabs(rippleGain -  50.0) <= 1.0e-3 )
            {
                if (rippleMode == VI_RIPPLE_NONINVERTED)
                    mode = HVVI_MOD_100V_NORMAL;
                else
                    mode = HVVI_MOD_100V_INVERTED;
            }

            switch (ripplePath)
            {
                case VI_RIPPLE_TO_DUT:
                    hvvi->ConnectModulationIncomplete (slot, channel, HVVI_MOD_DUT, mode);
                    break;
                case VI_RIPPLE_TO_DUT_DIFF:
                    hvvi->ConnectModulation (slot, channel, HVVI_MODULATION_DUT, mode);
                    break;
                case VI_RIPPLE_TO_ABUS:
                    hvvi->ConnectModulationIncomplete (slot, channel, HVVI_MOD_ABUS3, mode);
                    break;
                case VI_RIPPLE_TO_ABUS_DIFF:
                    hvvi->ConnectModulation (slot, channel, HVVI_MODULATION_ABUS, mode);
                    break;
            }
            SetCache (instance, rippleGain);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// end Ripple
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Begin Force 
////////////////////////////////////////////////////////////////////////////////

//----the RAIL part below is brought up from BEGIN RAILS part below for HVVIPRVRailMax/Min availability in HVVI_PR_FORCEV_SETUP::Write
class HVVI_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_VRAIL_MAX (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_VRAIL_MAX,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_MAX_MAX_RAIL,
            *hvviIndexer)
    {
    }

    void GetConstraints (double &mini, double &maxi) const { mini = HVVI_MIN_MAX_RAIL; maxi = HVVI_MAX_MAX_RAIL;}

};
HVVI_PR_VRAIL_MAX		*HVVIPRVRailMax = NULL;


class HVVI_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_VRAIL_MIN (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_VRAIL_MIN,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_MAX_MIN_RAIL,
            *hvviIndexer)
    {
    }

    void GetConstraints (double &mini, double &maxi) const { mini = HVVI_MIN_MIN_RAIL; maxi = HVVI_MAX_MIN_RAIL;}

};
HVVI_PR_VRAIL_MIN		*HVVIPRVRailMin = NULL;

//----------------------------------------------------------------------------------------------------------------

class HVVI_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
    HVVI_PR_FORCE_TYPE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (
            VI_PR_FORCE_TYPE, 
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            VI_FORCE_V,
            *hvviIndexer)
    {
        AddConstraint(VI_FORCE_V); 
        AddConstraint(VI_FORCE_I);             
    }
};
HVVI_PR_FORCE_TYPE		*HVVIPRForceType = NULL;

class HVVI_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_MEASURE_VRANGE (int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_MEASURE_VRANGE,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_DEFAULT_VRANGE,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = hvvi_min_voltage;
        maxi = HVVI_MAX_VOLTAGE;
    }

};
HVVI_PR_MEASURE_VRANGE		*HVVIPRMeasureVRange = NULL;


class HVVI_PR_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_VFORCE_RANGE (int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_VFORCE_RANGE,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_DEFAULT_VRANGE,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
#if 0
        mini = hvvi_min_voltage;
        maxi = HVVI_MAX_VOLTAGE;
#else
        mini = hvvi_vclamp_min;
        maxi = HVVI_VCLAMP_MAX;
#endif
    }
};
HVVI_PR_VFORCE_RANGE		*HVVIPRVForceRange = NULL;        

class HVVI_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_VFORCE (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_VFORCE,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            HVVI_DEFAULT_VOLTAGE,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = hvvi_min_voltage;
        maxi = HVVI_MAX_VOLTAGE;
    }


};
HVVI_PR_VFORCE		*HVVIPRVForce = NULL; 


class HVVI_PR_VCLAMP: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_VCLAMP (VI_PR prop_id, double initValue, int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            prop_id, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            initValue,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = hvvi_vclamp_min;
        maxi = HVVI_VCLAMP_MAX;
    }
};
HVVI_PR_VCLAMP		*HVVIPRVClampMin = NULL;
HVVI_PR_VCLAMP		*HVVIPRVClampMax = NULL;

                
class HVVI_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_IRANGE (VI_PR prop_id, double initValue, int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            prop_id, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            initValue,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = -HVVI_MAX_IRANGE;
        maxi = HVVI_MAX_IRANGE;
    }

};
HVVI_PR_IRANGE		*HVVIPRIForceRange = NULL;

class HVVI_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_IFORCE (double initValue, int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_IFORCE,
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            initValue,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = -HVVI_MAX_IRANGE;
        maxi = HVVI_MAX_IRANGE;
    }

};
HVVI_PR_IFORCE		*HVVIPRIForce = NULL;



class HVVI_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HVVI_PR_FORCEV_SETUP (UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT_PINML (
            VI_PR_FORCEV_SETUP, 
            description) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    static void TrimClamps (double& clamp_max, double& clamp_min, double irange); 
    static void SetIRange  (UINT slot, UINT channel, int instance, double userRange);
};

bool HVVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    switch(st.Task)
    {
        case UTL_VI_FORCEV_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRVForce->Validate (pins, st.Vforce))
              return false;
            
        } 
        break;

        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRVForce->Validate (pins, st.Vforce))
              return false;
            if (!HVVIPRVForceRange->Validate (pins, st.Vrange))
              return false;

            utl_IPinMLIter     piter;
            utl_IRFloatM1DIter fvIter (st.Vforce, piter);          
            utl_IRFloatM1DIter frIter (st.Vrange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                double forceValue = *fvIter;
                double forceRange = *frIter;

                if ( fabs(forceValue) > fabs(forceRange) )
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Force voltage out of range.", 
                                     *piter,          
                                     "Value",           FloatS(forceValue),
                                     "Range",        FloatS(forceRange),
                                     __FILE__, __LINE__);
                    return false;
                }                                    
            }
            
        }
        break;

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRVForce->Validate (pins, st.Vforce))
              return false;
            if (!HVVIPRVForceRange->Validate (pins, st.Vrange))
              return false;
              
            if (!HVVIPRIClampMin->Validate (pins, st.Iclampmin))
              return false;
            if (!HVVIPRIClampMax->Validate (pins, st.Iclampmax))
              return false;

            utl_IPinMLIter              piter;
            utl_IRFloatM1DIter  fvIter  (st.Vforce, piter);          
            utl_IRFloatM1DIter  frIter  (st.Vrange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance    = hvviIndexer->GetPinInstance( *piter );
                double forceValue = *fvIter;
                double forceRange = *frIter;
                
                if ( fabs(forceValue) > fabs(forceRange) ) 
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                     "Force voltage out of range.", 
                                     *piter,          
                                     "Value",        FloatS(forceValue),
                                     "Range",        FloatS(forceRange),
                                   __FILE__, __LINE__);
                    return false;
                }                                    
            }

        }
        break;

        case UTL_VI_SET_ICLAMPS_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRIClampMin->Validate (pins, st.Iclampmin))
              return false;
            if (!HVVIPRIClampMax->Validate (pins, st.Iclampmax))
              return false;
        }
        break;

        default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                             "Unsupported API (VI.Force/ForceV)", 
                             NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false; 
    }
    return true;
}
    

void HVVI_PR_FORCEV_SETUP::TrimClamps (double& clampMax, double& clampMin, double irange)
// Trims the current clamp values to not exceed the current range and to
// not get closer to zero than 4% of the range.
{
    double clampSeparation = irange * 0.04;

    if (clampMin < -irange)           clampMin = -irange;
    if (clampMin > -clampSeparation)  clampMin = -clampSeparation;
    if (clampMax > irange)            clampMax = irange;
    if (clampMax < clampSeparation)   clampMax = clampSeparation;
}                                       

void HVVI_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel, int instance, double userRange)
// This function sets the current range. It's isolated because we need it
// for the stand-alone measure task and for the start-measure task.
{
    // Convert the current range:
    HVVI_RANGES irangeEnum        = hvvi->GetCurrentRange (userRange);
    double      irange            = hvvi->RangeMaximum (irangeEnum);
    HVVI_RANGES irangeEnum_actual = irangeEnum;
    double      irange_actual     = irange;

    if (HVVIPRForceType->GetCache (instance) == VI_FORCE_I)
    {
    	irange_actual = HVVIPRIForceRange->GetCache (instance);
        irangeEnum_actual = hvvi->GetCurrentRange (irange_actual);
    }
 
#if 0
	printf( "\n\t #######  HVVI_PR_FORCEV_SETUP::SetIRange : inst %2d slot %2d channel %2d :  user range %8.3g irangeenum %d  : Irange %8.3g\n",
				instance, slot, channel, userRange, (int)irangeEnum, irange );
#endif

    // Ignore the range in FI mode and update it in FV mode - previous measure may have been voltage so update
	//	
#if 0
    if ( HVVIPRForceType->GetCache (instance) == VI_FORCE_V )
#endif
    {
        // Get the clamps:                
        double clampMin = HVVIPRIClampMin->GetCache(instance);
        double clampMax = HVVIPRIClampMax->GetCache(instance);

        // Trim the clamps if necessary:
        TrimClamps (clampMax, clampMin, irange_actual);

        // TBD: need to come back to this
        // Program the HW:
        hvvi->SetIClamps (slot, channel, clampMax*100.0/irange_actual, clampMin*100.0/irange_actual, irangeEnum_actual);
        // to cache the measure mode and current measure range
        hvvi->SetMeasure (slot, channel, HVVI_MODE_CURRENT, irangeEnum_actual);
        
        // Update the cache.
        // The force and measure current ranges are the same.
        HVVIPRMeasureIRange->SetCache (instance, irange);
        
        // No need to wait for settling because the range switches
        // are fast.
    }   
}
  
void HVVI_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;
    double          settlingTime = 0;

    switch (st.Task)
    {  
        case  UTL_VI_FORCEV_TASK:                  // VI.ForceV (pin, v)
        case  UTL_VI_FORCEV_WITH_RANGE_TASK:       // VI.ForceV (pin, v, vrange)
        {
            utl_IRFloatM1DIter fvIter (st.Vforce, piter);
            utl_IRFloatM1DIter frIter (st.Vrange, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance = hvviIndexer->GetPinInstance( *piter );
                UINT   channel  = mapToHvviBoardChannel(piter);
                UINT   slot     = (*piter).GetBoardSlot();
                double vforce   = *fvIter;
                double vRange   = *frIter;

				if ( vRange > HVVI_MAX_VRANGE )
				{
					vRange = HVVI_MAX_VRANGE;
				}

				//-----------------
				double vrailmin, vrailmax;
                vrailmin = HVVIPRVRailMin->GetCache(instance);
                vrailmax = HVVIPRVRailMax->GetCache(instance);

                if (vforce < vrailmin)
                {
                	vforce = vrailmin;
                }

                if (vforce > vrailmax)
                {
                	vforce = vrailmax;
                }
                //-----------------

                // Get the actual voltage range:                
                HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange (vRange);  
                double      vrange = hvvi->RangeMaximum (vrangeEnum); 

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEV_SETUP <%d  FV/R> : inst %2d slot %2d channel %2d : force %8.3g Vrange %8.3g / %8.3g enum %d  : Iclamps %8.3g / %8.3g : Irange %8.3g\n",
						st.Task, instance, slot, channel, *fvIter, *frIter, vrange, (int)vrangeEnum, 
						HVVIPRIClampMax->GetCache(instance), HVVIPRIClampMin->GetCache(instance), HVVIPRMeasureIRange->GetCache(instance) );
#endif

#if 1
                if ( (HVVIPRForceType->GetCache(instance) != VI_FORCE_V) ||
                     !HVVIPRVForceRange->IsRedundant (instance, vrange)  ||
                     !HVVIPRVForce->IsRedundant (instance, vforce) )
#endif
                {
                    // Get the compensation settings:
                    double bandwidth = HVVIPRBandwidthFrequency->GetCache(instance);
                    bool ammeterComp = HVVIPRAmmeterCompensation->GetCache(instance);

                    // Get the clamps:                
                    double clampMin = HVVIPRIClampMin->GetCache(instance);
                    double clampMax = HVVIPRIClampMax->GetCache(instance);

                    // Get and convert the current range:
                    double       irange    = HVVIPRMeasureIRange->GetCache(instance);
                    HVVI_RANGES irangeEnum = hvvi->GetCurrentRange (irange);  

                    // Trim the clamps if necessary:
                    TrimClamps (clampMax, clampMin, irange);

#if 0
				printf( "\n\t                               <%d  FV/R> : inst %2d slot %2d channel %2d : force %8.3g Vrange %8.3g / %8.3g enum %d  : Iclamps %8.3g / %8.3g : Irange %8.3g\n",
						st.Task, instance, slot, channel, *fvIter, *frIter, vrange, (int)vrangeEnum, clampMax, clampMin, irange );
				printf( "\t                               ForceType  %d\n", HVVIPRForceType->GetCache(instance) );
#endif

                    // Program the HW:
                    // TBD: do we need to set the current clamps when forcing voltage?
					if ( HVVIPRForceType->GetCache(instance) != VI_FORCE_V )
					{
						hvvi->SetIClamps (slot, channel, clampMax*100.0/irange, clampMin*100.0/irange, irangeEnum);
					}
                    hvvi->SetVoltage (slot, channel, vforce, vrangeEnum, bandwidth, ammeterComp);

                    double actualBandwidth;
                    hvvi->GetBandWidth(slot, channel, actualBandwidth);
                               
                    // Figure out the settling time if it's gated on:
                    if (HVVIPRGateState->GetCache (instance) == VI_GATE_ON)
                        getFvSettlingTime (
                            HVVIPRVForce->GetCache (instance), 
                                              vforce, 
                            vrangeEnum,
                            irangeEnum, 
                            actualBandwidth, 
                            settlingTime);
      
                    // Update the cache:
                    HVVIPRForceType->SetCache(instance, VI_FORCE_V);
                    HVVIPRVForce->SetCache (instance, vforce);
                    HVVIPRVForceRange->SetCache (instance, vrange );
                    // actual bandwidth might change if switching between FV and FI
                    if (bandwidth != actualBandwidth)
                        HVVIPRBandwidthFrequency->SetCache(instance, actualBandwidth);
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:    
        {
            utl_IRFloatM1DIter fvIter   (st.Vforce, piter);
            utl_IRFloatM1DIter frIter   (st.Vrange, piter);
            utl_IRFloatM1DIter cmnIter  (st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Iclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = hvviIndexer->GetPinInstance( *piter );
                UINT channel    = mapToHvviBoardChannel(piter);
                UINT slot       = (*piter).GetBoardSlot();
                double vRange   = *frIter;
				if ( vRange > HVVI_MAX_VRANGE )
				{
					vRange = HVVI_MAX_VRANGE;
				}

                // Get and convert  voltage range:                
                HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange (vRange);  
                double      vrange = hvvi->RangeMaximum (vrangeEnum); 

                double       vforce = *fvIter;

                // Get and convert the current range:
                double       irange    = HVVIPRMeasureIRange->GetCache(instance);
                HVVI_RANGES irangeEnum = hvvi->GetCurrentRange (irange);  
                
                // Get the clamps:
                double clampMin = *cmnIter;
                double clampMax = *cmxIter;

#if 1
                if (HVVIPRForceType->GetCache(instance) != VI_FORCE_V   ||
                    !HVVIPRVForceRange->IsRedundant (instance, vrange)  ||
                    !HVVIPRVForce->IsRedundant (instance, vforce)       ||
                    !HVVIPRIClampMin->IsRedundant (instance, clampMin) ||
                    !HVVIPRIClampMax->IsRedundant (instance, clampMax))
#endif
                {
                    // Get the compensation settings:
                    double bandwidth = HVVIPRBandwidthFrequency->GetCache(instance);
                    bool ammeterComp = HVVIPRAmmeterCompensation->GetCache(instance);

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    HVVIPRIClampMin->SetCache(instance, clampMin);
                    HVVIPRIClampMax->SetCache(instance, clampMax);
                    TrimClamps (clampMax, clampMin, irange);

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEV_SETUP <%d FV/C> : inst %2d slot %2d channel %2d : force %8.3g Vrange %8.3g / %8.3g enum %d  : Iclamps %8.3g / %8.3g : Irange %8.3g\n",
						st.Task, instance, slot, channel, *fvIter, *frIter, vrange, (int)vrangeEnum, clampMax, clampMin, irange );
#endif

                    // Program the HW:
                    // TBD: do we need to set the current clamps?
                    hvvi->SetIClamps (slot, channel, clampMax*100.0/irange, clampMin*100.0/irange, irangeEnum);
                    hvvi->SetVoltage (slot, channel, vforce, vrangeEnum, bandwidth, ammeterComp);
                    double actualBandwidth;
                    hvvi->GetBandWidth(slot, channel, actualBandwidth);
                               
                    // Figure out the settling time if it's gated on:
                    if (HVVIPRGateState->GetCache (instance) == VI_GATE_ON)
                        getFvSettlingTime (
                            HVVIPRVForce->GetCache (instance), 
                            vforce,
                            vrangeEnum,
                            irangeEnum, 
                            actualBandwidth,
                            settlingTime);

                    // Update the cache:
                    HVVIPRVForce->SetCache (instance, vforce);
                    HVVIPRVForceRange->SetCache (instance, vrange);
                    HVVIPRForceType->SetCache(instance, VI_FORCE_V);
                    // actual bandwidth might change if switching between FV and FI
                    if (bandwidth != actualBandwidth)
                        HVVIPRBandwidthFrequency->SetCache(instance, actualBandwidth);
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_SET_ICLAMPS_TASK:
        {
            utl_IRFloatM1DIter cmnIter  (st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Iclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = hvviIndexer->GetPinInstance( *piter );
                UINT channel    = mapToHvviBoardChannel(piter);
                UINT slot       = (*piter).GetBoardSlot();

                // Get and convert the current range:
                double       irange    = HVVIPRMeasureIRange->GetCache(instance);
                HVVI_RANGES irangeEnum = hvvi->GetCurrentRange (irange);  
                
                // Get the clamps:
                double clampMin = *cmnIter;
                double clampMax = *cmxIter;

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEV_SETUP <%d  ICLAMPS> : inst %2d slot %2d channel %2d : Irange %8.3g enum %d  : Iclamps %8.3g / %8.3g\n",
						st.Task, instance, slot, channel, irange, (int)irangeEnum, clampMax, clampMin );
#endif

                if (HVVIPRForceType->GetCache(instance) != VI_FORCE_V)
                {
                    // SetClampsI() only valid in VI_FORCE_MODE; just cache new values for now
                    HVVIPRIClampMin->SetCache(instance, clampMin);
                    HVVIPRIClampMax->SetCache(instance, clampMax);
                }
                else 
#if 1
					if (!HVVIPRIClampMin->IsRedundant (instance, clampMin) ||
                         !HVVIPRIClampMax->IsRedundant (instance, clampMax))
#endif
                {
                    // Get the compensation settings:
                    double bandwidth = HVVIPRBandwidthFrequency->GetCache(instance);
                    bool ammeterComp = HVVIPRAmmeterCompensation->GetCache(instance);

                    // Get the force voltage and range:                 
                    double      vrange    = HVVIPRVForceRange->GetCache(instance);  
                    HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange (vrange);

                    double vforce = HVVIPRVForce->GetCache(instance);

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    HVVIPRIClampMin->SetCache(instance, clampMin);
                    HVVIPRIClampMax->SetCache(instance, clampMax);

					//	even if user is calling for pulsed mode
					//	allow clamps to be set	:		SPR 153677
					//
					if ( fabs(clampMin) > fabs(clampMax) )
					{
						SetIRange ( slot, channel, instance, clampMin );
					}
					else
					{
						SetIRange ( slot, channel, instance, clampMax );
					}
					irange    = HVVIPRMeasureIRange->GetCache(instance);
					irangeEnum = hvvi->GetCurrentRange (irange);  
                    TrimClamps (clampMax, clampMin, irange);

                    // Program the HW:
                    hvvi->SetIClamps (slot, channel, clampMax*100.0/irange, clampMin*100.0/irange, irangeEnum);
                    hvvi->SetVoltage (slot, channel, vforce, vrangeEnum, bandwidth, ammeterComp);
                    double actualBandwidth;
                    hvvi->GetBandWidth(slot, channel, actualBandwidth);

                    if (HVVIPRGateState->GetCache (instance) == VI_GATE_ON)
                        getFvSettlingTime (
                            vforce, 
                            vforce, 
                            vrangeEnum,
                            irangeEnum, 
                            actualBandwidth, 
                            settlingTime);
                    // actual bandwidth might change if switching between FV and FI
                    if (bandwidth != actualBandwidth)
                        HVVIPRBandwidthFrequency->SetCache(instance, actualBandwidth);
                } // redundant
            } // pin loop
        }
        break;
    }//switch;
    
    // Queue a settling delay:
    if (settlingTime != 0.0)
        delayMgr->QueueSystemDelay (settlingTime); 
}


class HVVI_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force current setup.
// The voltage clamps are tied to the measure voltage range. If a value outside of that
// range is passed, the corresponding clamp will be set to the maximum possible absolute
// value for the range and if a higher range that can accommodate the clamp setting is
// selected later on, the correct clamp value will be set automatically. In other words, the
// driver will always try to accommodate the clamp setting while clamps, ranges and modes
// are being changed, and if it can not, it will use the maximum possible absolute value for the
// current range.
{
public:    
    HVVI_PR_FORCEI_SETUP (UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEI_SETUP, description) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool HVVI_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;

    switch(st.Task)
    {
        case UTL_VI_FORCEI_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRIForce->Validate (pins, st.Iforce))
              return false;
            if (!HVVIPRIForceRange->Validate (pins, st.Irange))
              return false;
        } 
        break;

        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRIForce->Validate (pins, st.Iforce))
              return false;
            if (!HVVIPRIForceRange->Validate (pins, st.Irange))
              return false;
            
            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  fvIter (st.Iforce, piter);          
            utl_IRFloatM1DIter  frIter (st.Irange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance   = hvviIndexer->GetPinInstance( *piter );
                double forceValue = *fvIter;
                double forceRange = *frIter;

                if (fabs(forceValue) > fabs(forceRange))
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                     "Force current out of range.", 
                                     *piter,          
                                     "Value",           FloatS(forceValue),
                                     "Range", FloatS(forceRange),
                                     __FILE__, __LINE__);
                    return false;
                }                                    
            }
        }
        break;

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRIForce->Validate (pins, st.Iforce))
              return false;
            if (!HVVIPRIForceRange->Validate (pins, st.Irange))
              return false;
              
            if (!HVVIPRVClampMin->Validate (pins, st.Vclampmin))
              return false;
            if (!HVVIPRVClampMax->Validate (pins, st.Vclampmax))
              return false;
              
            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  fvIter  (st.Iforce, piter);          
            utl_IRFloatM1DIter  frIter  (st.Irange, piter);          
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance   = hvviIndexer->GetPinInstance( *piter );
                double forceValue = *fvIter;
                double forceRange = *frIter;

                if (fabs(forceValue) > fabs(forceRange))
                {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Force current out of range.", 
                                     *piter,          
                                     "Value", FloatS(forceValue),
                                     "Range", FloatS(forceRange),
                                     __FILE__, __LINE__);
                    return false;
                }                                    
            }
        }
        break;

        case UTL_VI_SET_VCLAMPS_TASK:
        {
            // Call this to check againt the pin type constraints:
            if (!HVVIPRVClampMin->Validate (pins, st.Vclampmin))
              return false;
            if (!HVVIPRVClampMax->Validate (pins, st.Vclampmax))
              return false;
        }
        break;

        default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                             "Unsupported API (VI.Force/ForceI)", 
                             NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false; 
    }
    return true;
}
    
void HVVI_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that the default compensation bandwidth (high) is used in FI mode - this
// is how it's done in the Cadence legacy wrapper.
// Also the Vclamps are not trimmed up to the Vmeas range.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;

    switch (st.Task)
    {  
        case  UTL_VI_FORCEI_TASK:
        case  UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
            utl_IRFloatM1DIter fvIter (st.Iforce, piter);
            utl_IRFloatM1DIter frIter (st.Irange, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int    instance = hvviIndexer->GetPinInstance( *piter );
                UINT   channel  = mapToHvviBoardChannel(piter);
                UINT   slot     = (*piter).GetBoardSlot();

                double iforce   = *fvIter;
                double irange   = *frIter;

                // Get the actual irange 
                HVVI_RANGES irangeEnum 	= hvvi->GetCurrentRange(irange);
            				irange 		= hvvi->RangeMaximum (irangeEnum);
                
#if 1
                if ( (HVVIPRForceType->GetCache(instance) != VI_FORCE_I) ||
                      !HVVIPRIForce->IsRedundant (instance, iforce)      ||
                      !HVVIPRIForceRange->IsRedundant (instance, irange) )
#endif
                {
                    // Get the compensation settings:
                    double bandwidth = HVVIPRBandwidthFrequency->GetCache(instance);
                    bool ammeterComp = HVVIPRAmmeterCompensation->GetCache(instance);

                    double 		vrange = 100.0;
                    HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange(vrange);

                    // Get the clamps:                
                    double clampMin = HVVIPRVClampMin->GetCache(instance);
                    double clampMax = HVVIPRVClampMax->GetCache(instance);

                    // Program the HW:
                    hvvi->SetVClamps (slot, channel, clampMax*100.0/vrange, clampMin*100.0/vrange, vrangeEnum);

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEI_SETUP <%d> : inst %2d slot %2d channel %2d : force %8.3g Irange %8.3g / %8.3g enum %d : Vclamps %8.3g / %8.3g\n",
						st.Task, instance, slot, channel, *fvIter, *frIter, irange, (int)irangeEnum, clampMax, clampMin );
#endif

                    hvvi->SetCurrent (slot, channel, iforce, irangeEnum, bandwidth, ammeterComp);

                    double actualBandwidth;
                    hvvi->GetBandWidth(slot, channel, actualBandwidth);
                    delayMgr->Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR 	137697

                    // the legacy wrapper sets the compensation after FI so we will do it here but we have to make sure
                    // we set it back to the user values before we FV.
             
                    // Update the cache:
                    // The force and measure current ranges are the same.
                    HVVIPRIForce		->SetCache (instance, iforce);
                    HVVIPRIForceRange	->SetCache (instance, irange);
                    HVVIPRMeasureIRange	->SetCache (instance, irange);
                    HVVIPRForceType		->SetCache (instance, VI_FORCE_I);

                    // actual bandwidth might change if switching between FV and FI
                    if (bandwidth != actualBandwidth)
					{
                        HVVIPRBandwidthFrequency->SetCache(instance, actualBandwidth);
					}
                } // redundant
            } // pin loop
        }
        break;

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:    
        {
            utl_IRFloatM1DIter fvIter   (st.Iforce, piter);
            utl_IRFloatM1DIter frIter   (st.Irange, piter);
            utl_IRFloatM1DIter cmnIter  (st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Vclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = hvviIndexer->GetPinInstance( *piter );
                UINT channel    = mapToHvviBoardChannel(piter);
                UINT slot       = (*piter).GetBoardSlot();

                double      iforce      = *fvIter;
                double      irange      = *frIter;
                HVVI_RANGES irangeEnum = hvvi->GetCurrentRange (*frIter);  
                			irange = hvvi->RangeMaximum (irangeEnum);
                double      clampMin = *cmnIter;
                double      clampMax = *cmxIter;

#if 1
                if ( (HVVIPRForceType->GetCache(instance) != VI_FORCE_I) ||
                      !HVVIPRIForce->IsRedundant (instance, iforce)      ||
                      !HVVIPRIForceRange->IsRedundant (instance, irange) ||
                      !HVVIPRVClampMin->IsRedundant (instance, clampMin) ||
                      !HVVIPRVClampMax->IsRedundant (instance, clampMax) )
#endif
                {
                    // Get the compensation settings:
                    double bandwidth = HVVIPRBandwidthFrequency->GetCache(instance);
                    bool ammeterComp = HVVIPRAmmeterCompensation->GetCache(instance);

                    double 		vrange = 100.0;
                    HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange(vrange);

                    // Program the HW:
                    hvvi->SetVClamps (slot, channel, clampMax*100.0/vrange, clampMin*100.0/vrange, vrangeEnum);
                    hvvi->SetCurrent (slot, channel, iforce, irangeEnum, bandwidth, ammeterComp);
                    double actualBandwidth;
                    hvvi->GetBandWidth(slot, channel, actualBandwidth);

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEI_SETUP <%d> : inst %2d slot %2d channel %2d : Iforce %8.3g Irange %8.3g / %8.3g enum %d : Vclamps %8.3g / %8.3g\n",
						st.Task, instance, slot, channel, *fvIter, *frIter, irange, (int)irangeEnum, clampMax, clampMin );
#endif

                    delayMgr->Wait(1e-6); // This is needed otherwise it causes the tester to hang SPR 	137697


                    // Update the cache. 
                    // The force and measure current ranges are the same.
                    HVVIPRIForce->SetCache (instance, iforce);
                    HVVIPRIForceRange->SetCache (instance, irange);
                    HVVIPRMeasureIRange->SetCache (instance, irange);
                    HVVIPRForceType->SetCache (instance, VI_FORCE_I);
                    HVVIPRVClampMin->SetCache (instance, clampMin);
                    HVVIPRVClampMax->SetCache (instance, clampMax);
                    // actual bandwidth might change if switching between FV and FI
                    if (bandwidth != actualBandwidth)
                        HVVIPRBandwidthFrequency->SetCache(instance, actualBandwidth);
                } // redundant
            } // pin loop
        }
        break;
        
        case UTL_VI_SET_VCLAMPS_TASK:
        {
            utl_IRFloatM1DIter cmnIter  (st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxIter  (st.Vclampmax, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance   = hvviIndexer->GetPinInstance( *piter );
                UINT channel    = mapToHvviBoardChannel(piter);
                UINT slot       = (*piter).GetBoardSlot();

                // Get the clamps:
                double clampMin = *cmnIter;
                double clampMax = *cmxIter;

                if (HVVIPRForceType->GetCache(instance) != VI_FORCE_I)
                {
                    // only valid in FORCE_I mode just cache the clamp values
                    HVVIPRVClampMin->SetCache(instance, clampMin);
                    HVVIPRVClampMax->SetCache(instance, clampMax);
                }
                else 
#if 1
					if ( !HVVIPRVClampMin->IsRedundant (instance, clampMin) ||
                          !HVVIPRVClampMax->IsRedundant (instance, clampMax) )
#endif
                {
                    double 		vrange = 100.0;
                    HVVI_RANGES vrangeEnum = hvvi->GetVoltageRange(vrange);

#if 0
				printf( "\n\t #######  HVVI_PR_FORCEI_SETUP <%d> : inst %2d slot %2d channel %2d : Irange %8.3g  enum %d : Vlamps %8.3g / %8.3g\n",
						st.Task, instance, slot, channel, vrange, (int)vrangeEnum, clampMax, clampMin );
#endif

                    // Program the HW:
                    hvvi->SetVClamps (slot, channel, clampMax*100.0/vrange, clampMin*100.0/vrange, vrangeEnum);

                    // Update the cache:
                    HVVIPRVClampMin->SetCache(instance, clampMin);
                    HVVIPRVClampMax->SetCache(instance, clampMax);
                } // redundant
            } // pin loop
        }
        break;
    }//switch;
}

////////////////////////////////////////////////////////////////////////////////
// end Force 
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Gate 
////////////////////////////////////////////////////////////////////////////////

void HVVI_PR_GATE_STATE::Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
{
    utl_IPinMLIter          piter;
    utl_IREnumM1DIter       viter (value, piter);
    double                  settlingTime = 0;
        
    // Update the HW and the cache:
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int                 instance       = hvviIndexer->GetPinInstance( *piter );
        VI_GATE_STATE       gateState      = (VI_GATE_STATE)*viter;
        if (!IsRedundant (instance, gateState))
        {
            UINT channel    = mapToHvviBoardChannel(piter);
            UINT slot       = (*piter).GetBoardSlot();

            switch(gateState)
            {
                case VI_GATE_ON:
                    hvvi->GateOn (slot, channel);              
                    break;
                case VI_GATE_OFF_LOZ:
                    hvvi->GateOff (slot, channel, HVVI_GATEOFF_LOW_Z);
                    // force 0V
                    break;
                case VI_GATE_OFF_HIZ:
                    hvvi->GateOff (slot, channel, HVVI_GATEOFF_HIGH_Z);
                    // force 0A
                    break;
            }
            SetCache (instance, gateState);

            // Calculate the settling time in FV mode:
            if (HVVIPRForceType->GetCache (instance) == VI_FORCE_V)
            {
                double actualBandwidth;
                hvvi->GetBandWidth(slot, channel, actualBandwidth);
                getFvSettlingTime (
                    0.0, 
                    HVVIPRVForce->GetCache (instance),
                    hvvi->GetVoltageRange (HVVIPRVForceRange->GetCache(instance)),
                    hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance)),
                    actualBandwidth, 
                    settlingTime);
            }
        }    
    }
    // Queue a settling delay:
    if (settlingTime != 0.0)
        delayMgr->QueueSystemDelay (settlingTime); 
}

static void GateOn_getFvSettlingTime (UINT slot, UINT chan, int instance, double & accumulatedTime)
{
    if (HVVIPRForceType->GetCache (instance) == VI_FORCE_V)
    {
        double settlingTime = 0;
    	double actualBandwidth;
    	hvvi->GetBandWidth(slot, chan, actualBandwidth);
    	getFvSettlingTime (
    			0.0,
    			HVVIPRVForce->GetCache (instance),
    			hvvi->GetVoltageRange (HVVIPRVForceRange->GetCache(instance)),
    			hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance)),
    			actualBandwidth,
    			settlingTime);
    	settlingTime *= 1e6;
        if (settlingTime > accumulatedTime)
            accumulatedTime = settlingTime;
    }
}

////////////////////////////////////////////////////////////////////////////////
// end Gate 
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Rail 
////////////////////////////////////////////////////////////////////////////////


class HVVI_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HVVI_PR_RAILSV_SETUP (): 
        UTL_PROPERTY_STRUCT_PINML (
            VI_PR_RAILSV_SETUP, 
            static_cast<UTL_PROPERTY_DESCRIPTION>( UTL_PROPERTY_WRITE_ONLY ))
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
	{
		if ( ! is_HVVI_PHX)
		{
			return false;		//	not valid for X series but no error generated either
		}
        UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
        if (val.Task == UTL_AUTO_RAILS_TASK) 
		{
            UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "EnableAutoRails is not supported for HVVI.",
                *hvviPropertyMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        utl_IPinMLIter 		pItr;
        utl_IREnumM1DIter 	modeItr 	(val.RailMode, 	pItr);
        utl_IRFloatM1DIter 	maxRailItr  (val.RailMax,	pItr);
        utl_IRFloatM1DIter 	minRailItr  (val.RailMin,	pItr);
        for (pItr = pins.Begin(); !pItr.End(); pItr++)
        {
			HVVI_POWER_RAIL	modeRail = HVVI_RAIL_AUTO;		//	not legal for HVVI
			HVVI_POWER_RAIL	voltRail  = HVVI_RAIL_AUTO;		//	not legal for HVVI

			//	determine what the given rail mode specifies
			//
			if ( val.RailMode != UTL_VOID )
			{
				switch ( *modeItr )
				{
					case	VI_RAILS_POSITIVE : { modeRail  = HVVI_RAIL_POSITIVE; break; }
					case	VI_RAILS_NEGATIVE : { modeRail  = HVVI_RAIL_NEGATIVE; break; }
					case	VI_RAILS_BALANCED : { modeRail  = HVVI_RAIL_BALANCED; break; }
					default :
						UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Trying to set invalid Mode for Rails",
								*hvviPropertyMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
						return false;
				}
			}
			if ( (val.RailMax == UTL_VOID) || (val.RailMax == UTL_VOID) )
			{
				continue;
			}

			//	determine what the given rail voltages specify
			//
			if ( (*maxRailItr <= HVVI_MIN_MAX_RAIL)				//	40.0 V
			  && (*minRailItr >= HVVI_MAX_MIN_RAIL) )			//	-40.0 V
			{
				continue;						//	can be any mode - determined during Write
			}
			if ( *maxRailItr > HVVI_MIN_MAX_RAIL )				//	40.0 V
			{
				if ( *minRailItr < HVVI_MAX_MIN_RAIL )			//	-40.0 V
				{
					UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Trying to set invalid Rail Voltages",
							*hvviPropertyMgr->GetCurrentPins(), NO_SITES, "Vmax", FloatS(*maxRailItr), "Vmin", FloatS(*minRailItr), __FILE__, __LINE__);
					return false;
				}
				else
				{
					if ( (modeRail != HVVI_RAIL_AUTO) && (HVVI_RAIL_POSITIVE != modeRail) )
					{
						UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Vmax not valid for Rail Mode",
							*hvviPropertyMgr->GetCurrentPins(), NO_SITES, "Vmax", FloatS( *maxRailItr ), "Vmin", FloatS(*minRailItr), __FILE__, __LINE__);
						return false;
					}
				}
			}
			else
			{
				if ( *minRailItr < HVVI_MAX_MIN_RAIL )				//	-40.0 V
				{
					if ( (modeRail != HVVI_RAIL_AUTO) && (HVVI_RAIL_NEGATIVE != modeRail) )
					{
						UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Vmin not valid for Rail Mode",
							*hvviPropertyMgr->GetCurrentPins(), NO_SITES, "Vmax", FloatS( *maxRailItr ), "Vmin", FloatS(*minRailItr), __FILE__, __LINE__);
						return false;
					}
				}
				else
				{
					if ( (modeRail != HVVI_RAIL_AUTO) && (HVVI_RAIL_BALANCED != modeRail) )
					{
						UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Rail Voltages not valid for Rail Mode",
							*hvviPropertyMgr->GetCurrentPins(), NO_SITES, "Vmax", FloatS( *maxRailItr ), "Vmin", FloatS(*minRailItr), __FILE__, __LINE__);
						return false;
					}
				}
			}
		}
		return true;
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
		if ( ! is_HVVI_PHX)
		{
			return;		//	not valid for X series but no error generated either
		}
        UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);

        utl_IPinMLIter 		pItr;
        utl_IREnumM1DIter 	modeItr 	(val.RailMode, 	pItr);
        utl_IRFloatM1DIter 	maxRailItr  (val.RailMax,	pItr);
        utl_IRFloatM1DIter 	minRailItr  (val.RailMin,	pItr);
        for (pItr = pins.Begin(); !pItr.End(); pItr++)
        {
            int 			instance = hvviIndexer->GetPinInstance( *pItr );
            UINT 			slot     = (*pItr).GetBoardSlot();
            UINT 			channel  = mapToHvviBoardChannel(pItr);
			HVVI_POWER_RAIL	rail 	 = HVVI_RAIL_POSITIVE;

			if ( val.RailMode == UTL_VOID )
			{
				if ( *maxRailItr <= HVVI_MIN_MAX_RAIL )			//	upper rail <= 40.0 V
				{
					if ( *minRailItr >= HVVI_MAX_MIN_RAIL )		//	lower rail >= -40.0 V
					{
						rail  = HVVI_RAIL_BALANCED;
					}
					else
					{
						rail  = HVVI_RAIL_NEGATIVE;
					}
				}
				else											//	upper rail > 40.0 V
				{
					if ( *minRailItr >= HVVI_MAX_MIN_RAIL )		//	lower rail >= -40.0 V
					{
						rail  = HVVI_RAIL_POSITIVE;
					}
					else
					{
						UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE, "Trying to set rails to +100V and -100V is not allowed",
								*hvviPropertyMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
						return;
					}
				}
			}
			else
			{
				switch ( *modeItr )
				{
					case	VI_RAILS_POSITIVE : { rail  = HVVI_RAIL_POSITIVE; break; }
					case	VI_RAILS_NEGATIVE : { rail  = HVVI_RAIL_NEGATIVE; break; }
					case	VI_RAILS_BALANCED : { rail  = HVVI_RAIL_BALANCED; break; }
					default :
						return;
				}
			}

			hvvi->SetPowerRails( slot, channel, rail );
			switch ( rail )
			{
				case	HVVI_RAIL_POSITIVE :
				{
                    HVVIPRVRailMax->SetCache (instance, HVVI_MAX_MAX_RAIL ); 		//	100.0 V
                    HVVIPRVRailMin->SetCache (instance, HVVI_MAX_MIN_RAIL ); 		//	-40.0 V
					break;
				}
				case	HVVI_RAIL_NEGATIVE :
				{
                    HVVIPRVRailMax->SetCache (instance, HVVI_MIN_MAX_RAIL ); 		//	   40.0 V
                    HVVIPRVRailMin->SetCache (instance, HVVI_MIN_MIN_RAIL ); 		//	 -100.0 V
					break;
				}
				case	HVVI_RAIL_BALANCED :
				{
                    HVVIPRVRailMax->SetCache (instance, HVVI_MIN_MAX_RAIL ); 		//	  40.0 V
                    HVVIPRVRailMin->SetCache (instance, HVVI_MAX_MIN_RAIL ); 		//	 -40.0 V
					break;
				}
			}
#if 0
			printf( "\t\t\t   >>>>>>   HVVI_PR_RAILSV_SETUP : inst %3d :: slot %3d channel %3d  : upper %8.3f <%8.3f>  lower %8.3f <%8.3f>  mode %2d : rail %2d\n",
					instance, slot, channel, *maxRailItr, HVVIPRVRailMax->GetCache (instance), *minRailItr, HVVIPRVRailMin->GetCache (instance),
					(val.RailMode == UTL_VOID) ? -1 : *modeItr, rail );
#endif

        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Rail 
////////////////////////////////////////////////////////////////////////////////

/*************************************************************************/
/* HVVI_PR_CONNECT_RIPPLE_SETUP BEGIN                                    */
/*************************************************************************/
class HVVI_PR_CONNECT_RIPPLE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HVVI_PR_CONNECT_RIPPLE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool HVVI_PR_CONNECT_RIPPLE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value; 

    if (st.Task == UTL_VI_CONNECT_RIPPLE_TASK)
    {
        const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value; 
        utl_IPinMLIter pItr;
        utl_IREnumM1DIter pathItr (st.Path, pItr);

        if (!hvviPropertyMgr->ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH, pins, st.Path) ||
            !hvviPropertyMgr->ValidateProperty(VI_PR_RIPPLE_MODE, pins, st.Mode))
            return false;

        for (pItr = pins.Begin(); !pItr.End(); pItr++)
        {
            int instance = hvviIndexer->GetPinInstance( *pItr );
            double gain = HVVIPRRippleGain->GetCache(instance);

            switch (*pathItr)
            {
                case VI_RIPPLE_TO_DUT:
                case VI_RIPPLE_TO_ABUS:
                case VI_RIPPLE_TO_DUT_DIFF:
                case VI_RIPPLE_TO_ABUS_DIFF:
                    if ( (fabs(gain - 5.0) > 1e-3) && (fabs(gain - 50.0) > 1e-3) )
                    {
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                            "Invalid gain value for connection", *pItr, "Gain", (FloatS)gain, __FILE__, __LINE__);
                        return false;
                    }
                break;

                default:
                   return false;
                break;
            }
        }//end for
    }
    else if (st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK)
    {
        //Nothing to validate here 
        //return true;
    }

    return true;
}//end Validate

#if 0
bool HVVI_PR_CONNECT_RIPPLE_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;

    if(st.Task == UTL_VI_CONNECT_RIPPLE_TASK)
    {
        const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value; 
        SiteIter sItr;
        double gain = HVVIPRRippleGain->GetCache(pinIndex);

        if (!HVVIPRRipplePath->Validate(hwType, st.Path[pinIndex]))
            return false;

        if (!HVVIPRRippleMode->Validate(hwType, st.Mode[pinIndex]))
            return false;

        for (sItr = ActiveSites.Begin() ; !sItr.End() ; ++sItr)
        {
            switch (st.Path[*sItr][pinIndex])
            {
                case VI_RIPPLE_TO_DUT:
                case VI_RIPPLE_TO_ABUS:
                case VI_RIPPLE_TO_DUT_DIFF:
                case VI_RIPPLE_TO_ABUS_DIFF:
                    if ( (fabs(gain - 5.0) > 1e-3) && (fabs(gain - 50.0) > 1e-3) )
                    {
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                            "Invalid gain value for connection", *sItr, "Gain", (FloatS)gain, __FILE__, __LINE__);
                        return false;
                    }
                break;

                default:
                    return false;
                 break;
             }
         }//end for
    }
    else if (st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK)
    {
        //Nothing to validate here 
        //return true;
    }
    return true; 
}
#endif

void HVVI_PR_CONNECT_RIPPLE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value; 

    utl_IPinMLIter   pItr;
    utl_IREnumM1DIter pathItr (st.Path, pItr);
    utl_IREnumM1DIter modeItr (st.Mode, pItr);

    if (st.Task == UTL_VI_CONNECT_RIPPLE_TASK)
    {
        for (pItr = pins.Begin(); !pItr.End(); pItr++)
        {
            int instance = hvviIndexer->GetPinInstance( *pItr );
            UINT channel = mapToHvviBoardChannel(pItr);
            UINT slot = (*pItr).GetBoardSlot();
            UTL::VI_RIPPLE_MODE const rippleMode((UTL::VI_RIPPLE_MODE)(*modeItr));
            UTL::VI_RIPPLE_CONNECT_PATH const ripplePath((UTL::VI_RIPPLE_CONNECT_PATH)(*pathItr));

            if (!HVVIPRRipplePath->IsRedundant(instance, ripplePath) ||
                !HVVIPRRippleMode->IsRedundant(instance, rippleMode))
            {
                double gain = HVVIPRRippleGain->GetCache(instance);
                HVVI_MODULATION mode = HVVI_MOD_100V_NORMAL;
                        if ( fabs(gain -  5.0) <= 1.0e-3 )
                        {
                    if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_10V_NORMAL;
                            else
                                mode = HVVI_MOD_10V_INVERTED;
                        }
                        else if (fabs(gain -  50.0) <= 1.0e-3 )
                        {
                    if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_100V_NORMAL;
                            else
                                mode = HVVI_MOD_100V_INVERTED;
                        }

                switch (ripplePath)
                {
                    case VI_RIPPLE_TO_DUT:
                        hvvi->ConnectModulationIncomplete (slot, channel, HVVI_MOD_DUT, mode);

                        HVVIPRRipplePath->SetCache(instance, ripplePath);
                        HVVIPRRippleMode->SetCache(instance, rippleMode);
                        break;

                    case VI_RIPPLE_TO_DUT_DIFF:
                        hvvi->ConnectModulation (slot, channel, HVVI_MODULATION_DUT, mode);

                        HVVIPRRipplePath->SetCache(instance, ripplePath);
                        HVVIPRRippleMode->SetCache(instance, rippleMode);
                        break;

                    case VI_RIPPLE_TO_ABUS:
                        hvvi->ConnectModulationIncomplete (slot, channel, HVVI_MOD_ABUS3, mode);

                        HVVIPRRipplePath->SetCache(instance, ripplePath);
                        HVVIPRRippleMode->SetCache(instance, rippleMode);
                        break;

                    case VI_RIPPLE_TO_ABUS_DIFF:
                        hvvi->ConnectModulation (slot, channel, HVVI_MODULATION_ABUS, mode);

                        HVVIPRRipplePath->SetCache(instance, ripplePath);
                        HVVIPRRippleMode->SetCache(instance, rippleMode);
                        break;

                    case VI_RIPPLE_DISCONNECTED:
                        hvvi->DisconnectModulation(slot, channel);

                        HVVIPRRippleGain->SetCache(instance, HVVI_RIPPLE_GAIN_MAX);
                        HVVIPRRippleMode->SetCache(instance, VI_RIPPLE_NONINVERTED);
                        HVVIPRRipplePath->SetCache(instance, VI_RIPPLE_DISCONNECTED);
                        break;
                }
		       
            }
        }//end for
    }
    else if (st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK)
    {
        for (pItr = pins.Begin(); !pItr.End(); pItr++)
        {
            int instance = hvviIndexer->GetPinInstance( *pItr );
            UINT channel = mapToHvviBoardChannel(pItr);
            UINT slot = (*pItr).GetBoardSlot();

            hvvi->DisconnectModulation(slot, channel);

            HVVIPRRippleGain->SetCache(instance, HVVI_RIPPLE_GAIN_MAX);
            HVVIPRRippleMode->SetCache (instance, VI_RIPPLE_NONINVERTED);
            HVVIPRRipplePath->SetCache (instance, VI_RIPPLE_DISCONNECTED);
        }//end for
    }//end if(st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK)
}//end Write

/*************************************************************************/
/* HVVI_PR_CONNECT_RIPPLE_SETUP END                                      */
/*************************************************************************/

////////////////////////////////////////////////////////////////////////////////
// begin Measure
////////////////////////////////////////////////////////////////////////////////
class HVVI_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
    HVVI_PR_INVALID_MEASURE_VALUE (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_INVALID_MEASURE_VALUE,
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
            maxResources,
            UTL_FAIL_VALUE,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = -DBL_MAX; 
        maxi =  DBL_MAX;
    }
};
HVVI_PR_INVALID_MEASURE_VALUE		*HVVIPRInvalidMeasureValue = NULL;


class HVVI_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    HVVI_PR_MEASURE_TYPE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (
            VI_PR_MEASURE_TYPE, 
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            VI_MEASURE_V,
            *hvviIndexer)
    {
        AddConstraint(VI_MEASURE_I);
        AddConstraint(VI_MEASURE_V);
        AddConstraint(VI_MEASURE_VDIFF);
        AddConstraint(VI_MEASURE_RAIL_MAX);
        AddConstraint(VI_MEASURE_RAIL_MIN);
    }   
};
HVVI_PR_MEASURE_TYPE		*HVVIPRMeasureType = NULL;


class HVVI_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
    HVVI_PR_MEASURE_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (
            VI_PR_MEASURE_MODE, 
            UTL_PROPERTY_CACHE_ONLY, 
            maxResources,
            VI_MEASURE_AVERAGE,
            *hvviIndexer)
    {
        AddConstraint(VI_MEASURE_AVERAGE);
        AddConstraint(VI_MEASURE_SAMPLES);
    }   
};
HVVI_PR_MEASURE_MODE		*HVVIPRMeasureMode = NULL;


class HVVI_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    HVVI_PR_MEASURE_FILTER_TYPE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (
            VI_PR_MEASURE_FILTER_TYPE, 
            UTL_PROPERTY_WRITE_ONLY, 
            maxResources,
            VI_FILTER_BYPASS,
            *hvviIndexer)
    {
    }  

    void Write (const utl_IPinML& pins, const  VIFilterTypeM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating the cache.
        // Only valid option for HVVI is VI_FILTER_BYPASS
    }

};
HVVI_PR_MEASURE_FILTER_TYPE		*HVVIPRMeasureFilterType = NULL;


class HVVI_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_MEASURE_FILTER_FREQUENCY (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D(
            VI_PR_MEASURE_FILTER_FREQUENCY, 
            UTL_PROPERTY_WRITE_ONLY, 
            maxResources,
            100e6,
            *hvviIndexer)     // not used in HVVI, but 'no fault' is produced
    {
    }

    void Write (const utl_IPinML& pins, const  FloatM1D& dontCare) 
    { 
        // This is intentionally left blank to prevent the user from updating the cache.
        // Filter Frequency is not applicable to HVVI
    }

};
HVVI_PR_MEASURE_FILTER_FREQUENCY	*HVVIPRMeasureFilterFreq = NULL;


class HVVI_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    HVVI_PR_MEASURE_METHOD (): 
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (
            VI_PR_MEASURE_METHOD, 
            UTL_PROPERTY_CACHE_ONLY, 
            MEASURE_PARALLEL)   
    {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL  );
    }   
};
HVVI_PR_MEASURE_METHOD		*HVVIPRMeasureMethod = NULL;


class HVVI_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
  // this property only applicable while in MEASURE_AVERAGE mode
public:
    HVVI_PR_MEASURE_DELAY (int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_MEASURE_DELAY, 
            UTL_PROPERTY_CACHE_ONLY,
            maxResources,
            measure_delay_min,
            *hvviIndexer)
    {
    }

    void GetConstraints(double &mini, double &maxi) const
    {
        mini = measure_delay_min;        // 4.0 us (HPVIx) or 5.04 us (HVVI)
        maxi = HVVI_MEASURE_DELAY_MAX;   // has to be less than 5.0 mS
    }

};
HVVI_PR_MEASURE_DELAY		*HVVIPRMeasureDelay = NULL;


// for VI_MEASURE_AVERAGE mode, samples should be limited to 1 - 32768
// it will be checked in HVVI_PR_MEASURE_SETUP()   kjin
class HVVI_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HVVI_PR_MEASURE_SAMPLES (int maxResources):
        UTL_PROPERTY_UNSIGNED_PM1D (
            VI_PR_MEASURE_SAMPLES, 
            UTL_PROPERTY_CACHE_ONLY,
// SPR 156245 : Validate HVVI_PR_MEASURE_SAMPLES property with HVVI_MAX_SAMPLES max value
//            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), 
            maxResources,
            HVVI_MIN_SAMPLES,
            *hvviIndexer)
    {
    }

    void GetConstraints(unsigned int &mini, unsigned int &maxi) const
    {
        mini = HVVI_MIN_SAMPLES;
        maxi = HVVI_MAX_SAMPLES;
    }
};
HVVI_PR_MEASURE_SAMPLES		*HVVIPRMeasureSamples = NULL;


class HVVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HVVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT (int maxResources):
        UTL_PROPERTY_UNSIGNED_PM1D (
            VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, 
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), 
            maxResources,
            1,
            *hvviIndexer)
    {
    }

};
HVVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT	*HVVIPRMeasureSamplesAverageCount = NULL;


class HVVI_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    HVVI_PR_MEASURE_SETUP (UTL_PROPERTY_DESCRIPTION description): 
        UTL_PROPERTY_STRUCT_PINML (VI_PR_MEASURE_SETUP, description) 
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    //bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void StartMeasure           (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure     (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartMeasureDiff       (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
};

bool HVVI_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;

    utl_IRFloatM1DIter  rangeiter    (st.Range, piter);

    switch (st.Task)
    {
        case UTL_VI_MEASURE_START_TASK:
        {
            const VI_MEASURE_TYPE measType = st.MeasType;

            if (measType != VI_MEASURE_I && measType != VI_MEASURE_V && measType != VI_MEASURE_RAIL_MAX && measType != VI_MEASURE_RAIL_MIN)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHVVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hvviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *piter ), measType);
                }
            }
                        
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;

            if (!hvviPropertyMgr->ValidateProperty (
                (measType == VI_MEASURE_V) ? VI_PR_MEASURE_VRANGE : VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   

            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
    
            return true;
        }
        
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
        {
            const VI_MEASURE_TYPE measType = st.MeasType;
            if (measType != VI_MEASURE_I && measType != VI_MEASURE_V && measType != VI_MEASURE_RAIL_MAX && measType != VI_MEASURE_RAIL_MIN)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHVVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hvviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *piter ), measType);
                }
            }
                        
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;
            
            return true;    
        }

        case UTL_VI_MEASURE_START_DIFF_TASK:
        {
            const VI_MEASURE_TYPE measType = st.MeasType;
            if (measType != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHVVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hvviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *piter ), measType);
                }
            }
                        
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;

            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
        
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   

            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
    
            return true;
        }
    
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
        {
            if (pins.GetNumPins() != st.RefPins.GetNumPins())
            {
                UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                 "The reference pin group must be of the same length as the measure pin group.", 
                                 st.RefPins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
                
            const VI_MEASURE_TYPE measType = st.MeasType;
            if (measType != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeHVVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!hvviPropertyMgr->GetProgramRunning())
            {
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *piter ), measType);
                }
            }
                        
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
                return false;
            
            return true;    
        }
    
        case UTL_VI_MEASURE_VRANGE_TASK:
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
            return true;

        case UTL_VI_MEASURE_IRANGE_TASK:
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            return true;
        case UTL_VI_MEASURE_SAMPLES_TASK:
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
                return false;   
            return true;

        case UTL_VI_MEASURE_DELAY_TASK:
            if (!hvviPropertyMgr->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
                return false;   
            return true;

        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        case UTL_VI_MEASURE_FILTER_TASK:
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
            // Defer the VDIFF check for the pins to belong to the same board 
            // until the Write for performance reasons.
            return true;
        
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported measure API",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return false;
}

void HVVI_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter              pinIter;
    utl_IRUnsignedM1DIter       samplesIter     (st.Samples,  pinIter);
    utl_IRFloatM1DIter          delayIter       (st.Delay,    pinIter);
    utl_IREnumM1DIter           measureModeIter (st.MeasMode, pinIter);
    utl_IRFloatM1DIter          rangeIter       (st.Range,    pinIter);
    VI_MEASURE_TYPE             measureType = st.MeasType;
    HVVI_CHANNEL_MODE           measureTypeEnum; // HVVI_MODE_CURRENT, HVVI_MODE_VOLTAGE, HVVI_MODE_POS_RAIL, HVVI_MODE_NEG_RAIL
    HVVI_MEASURE_MODE           triggerMode;     // legacy enum
    int                         triggerLine;     // legacy line num 0 thru 7
    
#if 0
	printf( "\n\t  ######### HVVI_PR_MEASURE_SETUP::StartMeasure()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument HPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}

	std::list< int >	 cpuTriggerStartSlot;
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel  = mapToHvviBoardChannel(pinIter);
        UINT slot     = (*pinIter).GetBoardSlot();

        unsigned samples = *samplesIter;
        double   delay   = *delayIter;

        // Check if there is enough space in the FIFO:
		int fifoCount = 0;
		if ( is_HVVI_PHX && ((measureType == VI_MEASURE_V) || (measureType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

	if ( fifoCount + samples > HVVI_MAX_SAMPLES)
	{
	    UTL_ReportError (UTL_ERR_INVALID_PIN, 
			     "Insufficient measure memory (shared per board)", 
			     (*pinIter), 
			     "Available memory", IntS(HVVI_MAX_SAMPLES - fifoCount),
			     "Requested samples", IntS(samples), 
			     __FILE__, __LINE__);
	    return;           
	}

        // Update the measure range:
        if (measureType == VI_MEASURE_I) 
        {
            // Update the HW and cache:
#if 0
            HVVI_PR_FORCEV_SETUP::SetIRange (slot, channel, instance, *rangeIter);
#else
			// Convert the current range:
			HVVI_RANGES irangeEnum = hvvi->GetCurrentRange(*rangeIter);
			double       irange    = hvvi->RangeMaximum (irangeEnum);

			// to cache the measure mode and current measure range
			hvvi->SetMeasure (slot, channel, HVVI_MODE_CURRENT, irangeEnum);
        
			// Update the cache.
			// The force and measure current ranges are the same.
			HVVIPRMeasureIRange->SetCache (instance, irange);
        
			// No need to wait for settling because the range switches
			// are fast.
#endif

			measureTypeEnum = HVVI_MODE_CURRENT;
        }
        else if (measureType == VI_MEASURE_V)
        {       
            HVVI_RANGES rangeEnum  = hvvi->GetMeasureVoltageRange (*rangeIter); 
            double       range     = hvvi->MVRangeMaximum (rangeEnum); 
       
            measureTypeEnum        = HVVI_MODE_VOLTAGE;

            // Update the shadow:
            hvvi->SetMeasure (slot, channel, measureTypeEnum, rangeEnum);
            
            // Update the cache:
            HVVIPRMeasureVRange->SetCache (instance, range);  
        }
        else if (measureType == VI_MEASURE_RAIL_MAX)
        {
             measureTypeEnum = HVVI_MODE_POS_RAIL;
             hvvi->MeasureRail(slot, channel, measureTypeEnum, samples, delay);
        } else 
        {
             measureTypeEnum = HVVI_MODE_NEG_RAIL;
             hvvi->MeasureRail(slot, channel, measureTypeEnum, samples, delay);
        }

        // Determine the trigger mode and line:
        if (HVVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_ASYNC_TRIGGER;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HVVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_SYNC;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HVVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

#if 0
		printf( "\t ##### StartMeasure  : MeasureSetup slot %2d chan %2d trMode %2d samples %4d delay %8.3g trLine %2d\n",
				slot, channel, triggerMode, samples, delay, triggerLine );
		printf( "\t       MeasType  %2d  measTypeEnum %2d\n", measureType, measureTypeEnum );
#endif

        // Start the measurement:
        hvvi->MeasureSetup ( slot, channel, triggerMode, samples, delay, (SYNCBUS_LINE)triggerLine, FALSE);
        
		if ( is_HVVI_PHX && (triggerMode == HVVI_INTERNAL) && (samples > 0) )		//	start mode 1 - CPU TRIGGER
		{
			cpuTriggerStartSlot.push_back( slot );
		}
#if 0
		printf( "\t\t\t ###### GetPinFifoCount : slot %3d chan %3d ; count %4d\n", slot, channel, fifoCount );
#endif

        // Update the cache:
        HVVIPRMeasureSamples->SetCache (instance, samples);
        HVVIPRMeasureDelay  ->SetCache (instance, delay);                
        HVVIPRMeasureMode   ->SetCache (instance, *measureModeIter);  // VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES
        HVVIPRMeasureType   ->SetCache (instance, measureType);       // VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN
    }
	if ( ! cpuTriggerStartSlot.empty() )
	{
		cpuTriggerStartSlot.sort();
		cpuTriggerStartSlot.unique();
		for ( std::list<int>::iterator  sl = cpuTriggerStartSlot.begin(); sl != cpuTriggerStartSlot.end(); sl++ )
		{
			hvvi->PinMeasureIntoFifo( *sl );		//	only need one trigger per slot
		}
		cpuTriggerStartSlot.clear();
	}

    // Save these for the read:
    for(Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        SlotToLastMeasureType   [sItr.getSlotId()] = measureTypeEnum;
        SlotToLastMeasureStarted[sItr.getSlotId()] = true;
    }
}


void HVVI_PR_MEASURE_SETUP::StartMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter              pinIter;
    utl_IRUnsignedM1DIter       samplesIter (st.Samples,  pinIter);
    utl_IRFloatM1DIter          delayIter   (st.Delay,    pinIter);
    utl_IREnumM1DIter           modeIter    (st.MeasMode, pinIter);
    utl_IRFloatM1DIter          rangeIter   (st.Range,    pinIter);
    HVVI_MEASURE_MODE           triggerMode;    // legacy enum
    int                         triggerLine;

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML refPins = UTL_GetInternalPinML (st.RefPins);

#if 0
	printf( "\n\t  ######### HVVI_PR_MEASURE_SETUP::StartMeasureDiff()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument HPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}

    for (pinIter = pins.Begin(), rpinIter = refPins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {    
        int  instance     = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel      = mapToHvviBoardChannel(pinIter);
        UINT slot         = (*pinIter).GetBoardSlot();

        UINT refChannel  = mapToHvviBoardChannel(rpinIter);
        UINT refSlot     = (*rpinIter).GetBoardSlot();
                
        // Check if both channels belong to the same slot:
        if (slot != refSlot)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                             "The reference and measure channels must belong to the same slot.", 
                             *pinIter,          
                             "Measure channel slot",   FloatS(slot),
                             "Reference channel slot", FloatS(refSlot),
                             __FILE__, __LINE__);
            return;
        }                                    

        unsigned samples = *samplesIter;
        double   delay   = *delayIter;

        // Check if there is enough space in the FIFO:
		int fifoCount = 0;
		VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

        if (fifoCount + samples > HVVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", (*pinIter), 
                             "Available memory", IntS(HVVI_MAX_SAMPLES - fifoCount),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
        }

        // Update the measure range:
        HVVI_RANGES rangeEnum  = hvvi->GetMeasureVoltageRange (*rangeIter); 
        double       range     = hvvi->MVRangeMaximum (rangeEnum); 

        hvvi->SetMeasure (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);

        // Determine the trigger mode and line:
        if (HVVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_ASYNC_TRIGGER;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HVVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_SYNC;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HVVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

#if 0
		printf( "\t ##### StartMeasureDiff  : MeasureSetup slot %2d chan %2d trMode %2d samples %4d delay %8.3g trLine %2d\n",
				slot, channel, triggerMode, samples, delay, triggerLine );
		printf( "\t       range %8.3g  rangeEnum %2d\n", range, rangeEnum );
#endif

        // Start the measurement:
        hvvi->MeasureSetup ( slot, channel, refChannel, triggerMode, samples, delay, (SYNCBUS_LINE)triggerLine, FALSE);
                        
        // Update the cache:
        HVVIPRMeasureVRange->SetCache (instance, range);  
        HVVIPRMeasureSamples->SetCache(instance, samples);
        HVVIPRMeasureDelay->SetCache  (instance, delay);
        HVVIPRMeasureMode->SetCache   (instance, *modeIter);
        HVVIPRMeasureType->SetCache   (instance, VI_MEASURE_VDIFF);
    }

    // Save these for the read:
    for(Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        SlotToLastMeasureType   [sItr.getSlotId()] = HVVI_MODE_DIFFERENTIAL;
        SlotToLastMeasureStarted[sItr.getSlotId()] = true;
    }
}


void HVVI_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter          pinIter;
    utl_IREnumM1DIter       modeIter (st.MeasMode, pinIter);
    VI_MEASURE_TYPE         measureType = st.MeasType;
    HVVI_CHANNEL_MODE       measureTypeEnum; 
    HVVI_MEASURE_MODE       triggerMode;     // legacy enum
    int                     triggerLine;

#if 0
	printf( "\n\t  ######### HVVI_PR_MEASURE_SETUP::StartAtomicMeasure()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument HPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}

	std::list< int >	 cpuTriggerStartSlot;
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel  = mapToHvviBoardChannel(pinIter);
        UINT slot     = (*pinIter).GetBoardSlot();

        unsigned  samples = HVVIPRMeasureSamples->GetCache (instance);
        double    delay   = HVVIPRMeasureDelay->GetCache (instance);

        // Check if there is enough space in the FIFO:
		int fifoCount = 0;
		if ( is_HVVI_PHX && ((measureType == VI_MEASURE_V) || (measureType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}


        if (fifoCount + samples > HVVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HVVI_MAX_SAMPLES - fifoCount),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
        }

        // Update the measure range if it's MV. MI is updated by its
        // own task.
        if (measureType == VI_MEASURE_I) 
        {
            double irange;
            if ((HVVIPRForceType->GetCache (instance) == VI_FORCE_I))
                irange = HVVIPRIForceRange->GetCache (instance);
            else
                irange = HVVIPRMeasureIRange->GetCache (instance);
            HVVI_RANGES irangeEnum = hvvi->GetCurrentRange (irange);

#if 0
            if ( (HVVIPRForceType->GetCache (instance) == VI_FORCE_V) )
#endif
            {
                // Get the clamps:
                double clampMin = HVVIPRIClampMin->GetCache(instance);
                double clampMax = HVVIPRIClampMax->GetCache(instance);

                // Trim the clamps if necessary:
                HVVI_PR_FORCEV_SETUP::TrimClamps (clampMax, clampMin, irange);

                // TBD: need to come back to this
                // Program the HW
                hvvi->SetIClamps (slot, channel, clampMax*100.0/irange, clampMin*100.0/irange, irangeEnum);
            }

            // Legacy measure type:
            measureTypeEnum = HVVI_MODE_CURRENT;

            // Update the shadow:
            hvvi->SetMeasure (slot, channel, measureTypeEnum, irangeEnum);
        }
        else if (measureType == VI_MEASURE_V)
        {       
            HVVI_RANGES rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
       
            // Legacy measure type:
            measureTypeEnum = HVVI_MODE_VOLTAGE;

            // Update the shadow:
            hvvi->SetMeasure (slot, channel, measureTypeEnum, rangeEnum);
        }
        else if (measureType == VI_MEASURE_RAIL_MAX)
        {
             measureTypeEnum = HVVI_MODE_POS_RAIL;
             hvvi->MeasureRail(slot, channel, measureTypeEnum, samples, delay);
        } else 
        {
             measureTypeEnum = HVVI_MODE_NEG_RAIL;
             hvvi->MeasureRail(slot, channel, measureTypeEnum, samples, delay);
        }

        // Determine the trigger mode and line:
        if (HVVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_ASYNC_TRIGGER;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HVVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_SYNC;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HVVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

#if 0
		printf( "\t ##### StartAtomicMeasure  : MeasureSetup slot %2d chan %2d trMode %2d samples %4d delay %8.3g trLine %2d\n",
				slot, channel, triggerMode, samples, delay, triggerLine );
		printf( "\t       MeasType  %2d  measTypeEnum %2d\n", measureType, measureTypeEnum );
#endif

        // Start the measurement:
        hvvi->MeasureSetup ( slot, channel, triggerMode, samples, delay, (SYNCBUS_LINE)triggerLine, FALSE);
        
		if ( is_HVVI_PHX && (triggerMode == HVVI_INTERNAL) && (samples > 0) )		//	start mode 1 - CPU TRIGGER
		{
			cpuTriggerStartSlot.push_back( slot );
		}
                
        // Update the cache:
        HVVIPRMeasureMode->SetCache (instance, *modeIter);
        HVVIPRMeasureType->SetCache (instance, measureType);
    }
	if ( ! cpuTriggerStartSlot.empty() )
	{
		cpuTriggerStartSlot.sort();
		cpuTriggerStartSlot.unique();
		for ( std::list<int>::iterator  sl = cpuTriggerStartSlot.begin(); sl != cpuTriggerStartSlot.end(); sl++ )
		{
			hvvi->PinMeasureIntoFifo( *sl );		//	only need one trigger per slot
		}
		cpuTriggerStartSlot.clear();
	}

    // Save these for the read:
    for(Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        SlotToLastMeasureType   [sItr.getSlotId()] = measureTypeEnum;
        SlotToLastMeasureStarted[sItr.getSlotId()] = true;
    }
}                                          


void HVVI_PR_MEASURE_SETUP::StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter     pinIter;
    utl_IREnumM1DIter  modeIter (st.MeasMode, pinIter);
    HVVI_MEASURE_MODE  triggerMode;   // legacy enum
    int                triggerLine;

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML refPins = UTL_GetInternalPinML (st.RefPins);

#if 0
	printf( "\n\t  ######### HVVI_PR_MEASURE_SETUP::StartAtomicMeasureDiff()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument HPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}

    for (pinIter = pins.Begin(), rpinIter = refPins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel  = mapToHvviBoardChannel(pinIter);
        UINT slot     = (*pinIter).GetBoardSlot();
        UINT refChannel  = mapToHvviBoardChannel(rpinIter);
        UINT refSlot     = (*rpinIter).GetBoardSlot();
                
        // Check if both channels belong to the same slot:
        if (slot != refSlot)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                             "The reference and measure channels must belong to the same slot.", 
                             *pinIter,          
                             "Measure channel slot",   FloatS(slot),
                             "Reference channel slot", FloatS(refSlot),
                             __FILE__, __LINE__);
            return;
        }                                    

        unsigned  samples = HVVIPRMeasureSamples->GetCache (instance);
        double    delay   = HVVIPRMeasureDelay->GetCache (instance);

        // Check if there is enough space in the FIFO:
		int fifoCount = 0;
		VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

        if ( fifoCount + samples > HVVI_MAX_SAMPLES)
        {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*pinIter), 
                             "Available memory", IntS(HVVI_MAX_SAMPLES - fifoCount),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
        }

        // Update the measure range:
        HVVI_RANGES rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 

        hvvi->SetMeasure (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);

        // Determine the trigger mode and line:
        if (HVVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_ASYNC_TRIGGER;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
        } 
        else if (HVVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
            triggerMode = HVVI_SYNC;
            triggerLine = HVVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
        }
        else
        {
            triggerMode = HVVI_INTERNAL;
            triggerLine = SYNCBUS_LINE_1;
        }

#if 0
		printf( "\t ##### StartAtomicMeasureDiff  : MeasureSetup slot %2d chan %2d trMode %2d samples %4d delay %8.3g trLine %2d\n",
				slot, channel, triggerMode, samples, delay, triggerLine );
		printf( "\t       range %8.3g  rangeEnum %2d\n", HVVIPRMeasureVRange->GetCache (instance), rangeEnum );
#endif

        // Start the measurement:
        hvvi->MeasureSetup ( slot, channel, refChannel, triggerMode, samples, delay, (SYNCBUS_LINE)triggerLine, FALSE);
                
        // Update the cache:
        HVVIPRMeasureMode->SetCache (instance, *modeIter);
        HVVIPRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
    }

    // Save these for the read:
    for(Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        SlotToLastMeasureType   [sItr.getSlotId()] = HVVI_MODE_DIFFERENTIAL;
        SlotToLastMeasureStarted[sItr.getSlotId()] = true;
    }
}

void HVVI_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

    switch(st.Task)
    {
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
	    {
		for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); pinIter++)
		{
                    // set to 1; not used in hvvi
		    HVVIPRMeasureSamplesAverageCount->SetCache(hvviIndexer->GetPinInstance( *pinIter ), 1);
		}
	    }
	    break;

        case UTL_VI_MEASURE_VRANGE_TASK:
        {
            // Convert the measure voltage range and save it in the cache:
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter rangeIter (st.Range, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                int          instance  = hvviIndexer->GetPinInstance( *pinIter );
                UINT         slot      = (*pinIter).GetBoardSlot();

                // if specified range exceeds the limit, clip it to it's limits
                double       absRange(fabs(*rangeIter));
                double       rangeV    = (absRange > HVVI_MAX_VRANGE) ? HVVI_MAX_VRANGE :
                                         (absRange < HVVI_MIN_VRANGE) ? HVVI_MIN_VRANGE : absRange; 

                HVVI_RANGES rangeEnum = hvvi->GetMeasureVoltageRange(rangeV);  

                rangeV    = hvvi->MVRangeMaximum (rangeEnum);

                HVVIPRMeasureVRange->SetCache (instance, rangeV);
            }
        }
        break;

        case UTL_VI_MEASURE_IRANGE_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter rangeIter (st.Range, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                int instance  = hvviIndexer->GetPinInstance( *pinIter );

                HVVI_PR_FORCEV_SETUP::SetIRange ( (*pinIter).GetBoardSlot(), 
													mapToHvviBoardChannel(pinIter),
													hvviIndexer->GetPinInstance( *pinIter ),
                                                   *rangeIter);
            }
        }
        break;

        case UTL_VI_MEASURE_SAMPLES_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRUnsignedM1DIter samplesIter (st.Samples, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureSamples->SetCache (hvviIndexer->GetPinInstance( *pinIter ), *samplesIter);
            }
        }
        break;

        case UTL_VI_MEASURE_DELAY_TASK:
        {
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter delayIter (st.Delay, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureDelay->SetCache (hvviIndexer->GetPinInstance( *pinIter ), *delayIter);
            }
        }
        break;

        case UTL_VI_MEASURE_VAVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_V);
                HVVIPRMeasureMode->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_AVERAGE);
                SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_VOLTAGE;
                SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            }    
        }
        break;

        case UTL_VI_MEASURE_VSAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_V);
                HVVIPRMeasureMode->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_SAMPLES);
                SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_VOLTAGE;
                SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            }    
        }
        break;
                
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureType->SetCache(hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_VDIFF);
                HVVIPRMeasureMode->SetCache(hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_AVERAGE);
                SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_DIFFERENTIAL;
                SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            }    
        }
        break;

        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
          utl_IPinMLIter pinIter;
          for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
          {
              HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_VDIFF);
              HVVIPRMeasureMode->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_SAMPLES);
              SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_DIFFERENTIAL;
              SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
          }    
        }
        break;

        case UTL_VI_MEASURE_IAVERAGE_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_I);
                HVVIPRMeasureMode->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_AVERAGE);
                SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_CURRENT;
                SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            }    
        }
        break;

        case UTL_VI_MEASURE_ISAMPLES_TASK:
        {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter pinIter;
            for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
            {
                HVVIPRMeasureType->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_I);
                HVVIPRMeasureMode->SetCache (hvviIndexer->GetPinInstance( *pinIter ), VI_MEASURE_SAMPLES);
                SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_CURRENT;
                SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            }    
        }
        break;

        case UTL_VI_MEASURE_START_TASK:
            StartMeasure (pins, st);
            break;

        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            StartAtomicMeasure (pins, st);
            break;

        case UTL_VI_MEASURE_START_DIFF_TASK:
            StartMeasureDiff (pins, st);
            break;

        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
            StartAtomicMeasureDiff (pins, st);
            break;
    }
}



class HVVI_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    HVVI_PR_MEASURE_INITIALIZE ():
        UTL_PROPERTY_INT_PINML (VI_PR_MEASURE_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter pinIter;
        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            int  instance = hvviIndexer->GetPinInstance( *pinIter );
            UINT channel  = mapToHvviBoardChannel(pinIter);
            UINT slot     = (*pinIter).GetBoardSlot();
            
            // Update the measure range and the cache:
            HVVI_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, HVVI_DEFAULT_IRANGE);
            hvvi->SetMeasure (slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);

            HVVIPRMeasureIRange->SetCache  (instance, HVVI_DEFAULT_IRANGE);
            HVVIPRMeasureVRange->SetCache  (instance, HVVI_DEFAULT_VRANGE);
            HVVIPRMeasureSamples->SetCache (instance, 1);
            HVVIPRMeasureDelay->SetCache   (instance, measure_delay_min);
            HVVIPRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE);

            SlotToLastMeasureStarted[pinIter->GetBoardSlot()] = false;
            SlotToLastMeasureType   [pinIter->GetBoardSlot()] = HVVI_MODE_VOLTAGE;
        }
    }
};


class HVVI_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
    HVVI_PR_MEASURE_CLEAR (): 
        UTL_PROPERTY_INT_PINML (VI_PR_MEASURE_CLEAR, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        // Use this array to skip the clearing of duplicate slots.

        utl_IPinMLIter pinIter;
        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
        {
            int  instance = hvviIndexer->GetPinInstance( *pinIter );
            UINT slot     = (*pinIter).GetBoardSlot();
            UINT channel  = mapToHvviBoardChannel(pinIter);
#if 0
			printf( "\t ########  HVVI_PR_MEASURE_CLEAR : slot %4d / channel %3d ::  instance %6d\n", slot, channel, instance );
#endif
            hvvi->ClearSampleMemory(slot, channel);
            hvvi->ClearChannelFIFO( slot, channel );
        }
#if 0
		printf( "\n" );
#endif
    }
};


class HVVI_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HVVI_PR_READ_MEASURE_COUNT (int maxResources):
        UTL_PROPERTY_UNSIGNED_PM1D (VI_PR_READ_MEASURE_COUNT, 
                                    UTL_PROPERTY_WITHOUT_CACHE, 
                                    maxResources,
                                    0,
                                    *hvviIndexer)
    {
    }

    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
    {
        // The legacy function returns the same fifo count for all channels
        // of the board, i.e. the channel argument is ignored.
        utl_IPinMLIter pinIter;
        utl_IRWUnsignedM1DIter valueIter (value, pinIter);

        for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
        {
          int const inst(hvviIndexer->GetPinInstance( *pinIter ));
            VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)HVVIPRMeasureMode->GetCache(inst));
            unsigned int samples(HVVIPRMeasureSamples->GetCache(inst));
          VI_MEASURE_TYPE mType = HVVIPRMeasureType->GetCache(inst);

          if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
          {
            *valueIter = hvvi->GetPinFIFOCount ((*pinIter).GetBoardSlot(), mapToHvviBoardChannel(pinIter));
          }
          else
          {
            if (!isSim())
            {
              *valueIter = hvvi->GetFIFOCount ((*pinIter).GetBoardSlot());
            }
            else
            {
                *valueIter = (measMode == VI_MEASURE_AVERAGE) ? 1 : samples;
            }
        }
    }
    }
};

class HVVI_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D   
{
public:
    HVVI_PR_READ_MEASURE_AVERAGE (UTL_PROPERTY_DESCRIPTION description, int maxResources):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_READ_MEASURE_AVERAGE, 
                                 description,
                                 maxResources,
                                 0,
                                 *hvviIndexer)
    {
    } 

    void Read                           (const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement         (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM1D& value, const Core::Resource &rsrcFilt);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM1D& value, const Core::Resource &rsrcFilt);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM1D& value);
};
HVVI_PR_READ_MEASURE_AVERAGE	*HVVIPRReadMeasureAverage = NULL;    

void HVVI_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
// This function covers the following cases:
// 1. A parallel measurement has been started. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
        utl_IPinMLIter piter;

#if 0
	printf( "\n\t ###### HVVI_PR_READ_MEASURE_AVERAGE::Read : thread %u\n", pthread_self() );
#endif

    // Determine pin meas mode supporting mixed modes.
    Core::Resource measStartedRsrcs;
    Core::Resource measDiffRsrcs;
    Core::Resource measNdifRsrcs;
    Core::Resource slotFilter; // Applied to Differential RefPins.

	// fill in rsrcs for measurement.
	int preSlot(-1);
    for (piter = pins.Begin() ; !piter.End() ; piter++) {
		const Core::ResourceItem &pinRsrcItem(piter->GetTesterBusResourceItem());
		int slot(piter->GetBoardSlot());
		if (slot != preSlot)
			slotFilter |= pinRsrcItem.getRegisterBus().getRsrcId();
		preSlot = slot;

        if (isLastMeasureStarted(slot))
            measStartedRsrcs |= pinRsrcItem;
        else if (getLastMeasureType(slot) == HVVI_MODE_DIFFERENTIAL)
            measDiffRsrcs    |= pinRsrcItem;
        else 
            measNdifRsrcs    |= pinRsrcItem;
    }

	int measTypes(0);
	if (measStartedRsrcs.any()) measTypes++;
	if (measDiffRsrcs.any())    measTypes++;
	if (measNdifRsrcs.any())    measTypes++;

    // Handle mix mode pins.
    if (measStartedRsrcs.any()) {

#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement : thread %u\n", pthread_self() );
#endif
		if (measTypes == 1) {
        ReadStartedMeasurement (pins, value);
			return;
		}
		utl_IPinML npins(pins);
		npins.FilterToTesterBusRsrc(measStartedRsrcs);
		ReadStartedMeasurement (npins, value);
    }

    if (HVVIPRMeasureMethod->GetCache() == MEASURE_SERIAL) 
    {
        if (measDiffRsrcs.any()) {
			if (measTypes == 1) {
				MeasureDifferentialSerial (pins, value, slotFilter);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measDiffRsrcs);
            MeasureDifferentialSerial (npins, value, slotFilter);
		}

        if (measNdifRsrcs.any()) {
			if (measTypes == 1) {
				MeasureNonDifferentialSerial (pins, value);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measNdifRsrcs);
            MeasureNonDifferentialSerial (npins, value);
		}
    }    
    else // parallel
    {
        if (measDiffRsrcs.any()) {
			if (measTypes == 1) {
				MeasureDifferentialParallel (pins, value, slotFilter);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measDiffRsrcs);
			MeasureDifferentialParallel (npins, value, slotFilter);
		}

        if (measNdifRsrcs.any()) {
			if (measTypes == 1) {
				MeasureNonDifferentialParallel (pins, value);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measNdifRsrcs);
			MeasureNonDifferentialParallel (npins, value);
		}
    }        
}


void HVVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter (value, pinIter);          

    double timeout = HVVIPRTimeout->GetCache();

    for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
    {
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT slot     = (*pinIter).GetBoardSlot();
        UINT channel  = mapToHvviBoardChannel(pinIter);

        UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
        double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
        double result 		= invalidValue;

        // Wait for the measurement to finish. This will not work well
        // if the user makes a new measurement before the results of
        // the previous one have been read or cleared. It's a minor hole
        // and it's not worth the effort to plug it.
        STISTATUS 		status 	= STISTATUS_OK;
		VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			status = hvvi->WaitForFifoCount (slot, channel, samples, timeout);
		}
		else
		{
			status = hvvi->WaitForFifoCount (slot, samples, timeout);
		}

        // Read the result:
		int fifoCount = 0;
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

        int readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount: 0;
		if ( isSim() && (readCount < 1) ) readCount = 1;
		if ( (status == STISTATUS_OK) && (readCount > 0) )
		{
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				result = hvvi->ReadMeasuredAverage (slot, channel, readCount);
			}
			else
			{
				result = hvvi->ReadMeasuredAverage (slot, readCount);
			}
		}
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement : inst %2d slot %2d chan %2d samples %4d  mType %3d : thread %u\n",
				instance, slot, channel, samples, mType, pthread_self() );
		printf( "\t\t                                                               status %d : fifoCount %4d : results %8.4g\n",
				status, fifoCount, result );
#endif

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) 
		{
			result = invalidValue;
		}
        
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }
}


void HVVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial (const utl_IPinML& pins, FloatM1D& value,
															  const Core::Resource &slotFilter)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter        pinIter;
    utl_IRWFloatM1DIter   valueIter (value, pinIter);          
    double                timeout = HVVIPRTimeout->GetCache();

    // Ref pins and iterator:
    utl_IPinMLIter        rpinIter;
    utl_IPinML            refPins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
	if ( is_HVVI_PHX )
	{
		refPins.FilterToTesterBusRsrc(slotFilter);		//	SPR 159350 - on Xseries, RefPin could vanish
	}
	else
	{
		refPins.SetFilter(pins.GetHWTypes());		// SPR 166876 - for Xseries
	}

#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    for (pinIter = pins.Begin(), rpinIter = refPins.Begin(); 
         !pinIter.End(); 
         pinIter++, rpinIter++)
    {    
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel  = mapToHvviBoardChannel(pinIter);
        UINT slot     = (*pinIter).GetBoardSlot();

        UINT refChannel  = mapToHvviBoardChannel(rpinIter);
        UINT refSlot     = (*rpinIter).GetBoardSlot();

        // Check if both channels belong to the same slot:
        if (slot != refSlot)
        {
            std::string hwTypeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(pinIter->GetHardwareType()));
            COSMOS_THROW(Cosmos::RuntimeError, "Invalid pin setup", 
                         "The reference and measure channels must belong to the same slot.\nHardware type: " + hwTypeName +
                         "\nMeasure channel slot: " + std::to_string(static_cast<long long unsigned int>(slot)) + "\nReference channel slot: " + std::to_string(static_cast<long long unsigned int>(refSlot)));
            return;
        }                                    

        // Get settings:   
        UINT          samples      = HVVIPRMeasureSamples->GetCache(instance);
        double        delay        = HVVIPRMeasureDelay->GetCache(instance);
        double        invalidValue = HVVIPRInvalidMeasureValue->GetCache(instance);
        HVVI_RANGES   rangeEnum    = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache(instance)); 
    
        // Start the measure:
        hvvi->SetMeasure   (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);
        hvvi->MeasureSetup (slot, channel, refChannel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

        // Wait for the measurement to finish:
        STISTATUS status = hvvi->WaitForMeasure (slot, timeout);

        // Read the result:
		int fifoCount = 0;
		VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

        int readCount = (samples <= fifoCount) 
                        ? samples : (fifoCount > 0) ? fifoCount: 0;
        double result = (status == STISTATUS_OK && readCount > 0) 
                        ? hvvi->ReadMeasuredAverage (slot, readCount): invalidValue;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalidValue;
        
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }    
}


void HVVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter      pinIter;
    utl_IRWFloatM1DIter valueIter (value, pinIter);          
    double              timeout = HVVIPRTimeout->GetCache();
                
#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial() : thread %u\n", pthread_self() );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++)
    {    
        int  instance = hvviIndexer->GetPinInstance( *pinIter );
        UINT channel  = mapToHvviBoardChannel(pinIter);
        UINT slot     = (*pinIter).GetBoardSlot();
    
        // Get settings:   
        UINT   samples         = HVVIPRMeasureSamples->GetCache(instance);
        double delay           = HVVIPRMeasureDelay->GetCache(instance);
        double invalidValue    = HVVIPRInvalidMeasureValue->GetCache (instance);

        HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(pinIter->GetBoardSlot());
	HVVI_RANGES         rangeEnum;
    
	if (channelMode == HVVI_MODE_CURRENT) 
	{
	    rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
	}
	else
	{
	    rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
	}

        // Start the measure:
        hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
        hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
		if ( is_HVVI_PHX && (samples > 0) )				//	start mode 1 - CPU TRIGGER
		{
			hvvi->PinMeasureIntoFifo( slot );
		}

        // Wait for the measurement to finish:
		STISTATUS 		status 	= STISTATUS_OK;
		VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			status = hvvi->WaitForMeasure (slot, channel, timeout);
		}
		else
		{
			status = hvvi->WaitForMeasure (slot, timeout);
		}

        // Read the result:
		int fifoCount = 0;
		if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
		}
		else
		{
			fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
		}

        int    readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount: 0;
		if ( isSim() && (readCount < 1) ) readCount = 1;
        double result    = invalidValue;
		if ( (status == STISTATUS_OK) && (readCount > 0) )
		{
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				result = hvvi->ReadMeasuredAverage (slot, channel, readCount);
			}
			else
			{
				result = hvvi->ReadMeasuredAverage (slot, readCount);
			}
		}

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) 
		{
			result = invalidValue;
		}
        // Save it in the destination and the cache for GDT:
        *valueIter = result;    
        SetCache (instance, result);
    }
}


void HVVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel (const utl_IPinML& pins, FloatM1D& value,
																const Core::Resource &slotFilter)
// Non-triggered differential measurement in parallel mode
{
    utl_IPinML refPins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
	if ( is_HVVI_PHX )
	{
		refPins.FilterToTesterBusRsrc(slotFilter);		//	SPR 159350 - on Xseries, RefPin could vanish
	}
	else
	{
		refPins.SetFilter(pins.GetHWTypes());		// SPR 166876 - for Xseries
	}

    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slotArray;
    int slotCount = UTL_VIPMSGroupChannels (pins, refPins,
                                            slotArray, 
                                            value,
                                            *hvviIndexer);
     
    // Check if there are pairs of channels that belong to different slots:
    if (slotCount < 0)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "Invalid pin setup", "The reference and measure channels must belong to the same slot.");
        return;
    }                                    

#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel() : thread %u\n", pthread_self() );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	utl_IPinMLIter      pinIter;
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
    }                                    

    // Go through the slots as many times as neccessacy and keep track in
    // remainingSlotCount of how many slots have groups to measure:
    int remainingSlotCount = slotCount;
    int slotIndex, groupIndex;
    double timeout = HVVIPRTimeout->GetCache();
    for (groupIndex = 0; remainingSlotCount > 0; groupIndex++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
        {
            if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);
                int                    instance        = channelDataPtr->Instance;
                UINT                   channel         = channelDataPtr->Channel;
                UINT                   slot            = slotArray[slotIndex]->Slot;
                UINT                   refChannel      = channelDataPtr->RefChannel;
                
                // Get settings:   
                UINT         samples  = HVVIPRMeasureSamples->GetCache(instance);
                double       delay    = HVVIPRMeasureDelay->GetCache(instance);
                HVVI_RANGES rangeEnum = hvvi->GetMeasureVoltageRange(HVVIPRMeasureVRange->GetCache(instance)); 
                
                // Start the measure:
                hvvi->SetMeasure (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);
                hvvi->MeasureSetup (slot, channel, refChannel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
        {
            if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);
                int                    instance        = channelDataPtr->Instance;
                UINT                   channel         = channelDataPtr->Channel;
                UINT                   slot            = slotArray[slotIndex]->Slot;
                
                // Get settings:   
                UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
                double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = hvvi->WaitForMeasure (slot, timeout);
                
                // Read the result:
				int fifoCount = 0;
				VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
				}
				else
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
				}

                int    readCount = (samples <= fifoCount) 
                                   ? samples : (fifoCount > 0) ? fifoCount: 0;
                double result    = (status == STISTATUS_OK && readCount > 0) 
                                   ? hvvi->ReadMeasuredAverage (slot, readCount): invalidValue;
                
                // Check for unlikely fallout because of bad HW:   
                if (result == INVALID_FLOAT) result = invalidValue;
                
                // Save it in the destination and the cache for GDT:
                *(channelDataPtr->ResultPtr) = result;    
                SetCache (instance, result);
            }
            else if (groupIndex == slotArray[slotIndex]->SerialChannelsCount)
            {
                remainingSlotCount--; // This slot is done
            }
        }
    }    
}


void HVVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in parallel mode
{
#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel() : thread %u\n", pthread_self() );
#endif

    double timeout = HVVIPRTimeout->GetCache();

	if ( is_HVVI_PHX )
	{
    std::set<int> slotArray;
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
    Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    
		utl_IPinMLIter pinIter;
		utl_IRWFloatM1DIter valueIter (value, pinIter);   
    
		// Start the measurements 
		for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		{
				int  instance = hvviIndexer->GetPinInstance( *pinIter );
				UINT channel  = mapToHvviBoardChannel(pinIter);
				UINT slot     = (*pinIter).GetBoardSlot();
        
        slotArray.insert(slot);
    
				// Get settings:   
				UINT         samples     = HVVIPRMeasureSamples->GetCache(instance);
				double       delay       = HVVIPRMeasureDelay->GetCache(instance);
  
        if (!IsSeqRecord() && (HVVIPRGateState->GetCache(instance) != VI_GATE_ON))
        {// Check for gate state if it is off pop up error message
          COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
        }
        
				HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);  
				HVVI_RANGES         rangeEnum;
#if 0 
				printf( "\t\t   ####  Averages : Setting Up Measures : instance %4d : slot %3d  channel %3d samples %5d : thread %u\n", instance, slot, channel, samples, pthread_self() );
#endif  
				if (channelMode == HVVI_MODE_CURRENT) 
				{
					rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
				}
				else
				{
					rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
				}
        
				// Start the measure:
				hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
				hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE, FALSE);
		}
    
    Cosmos::MicroSecDelay::wait(reg.getTag(20).get());
    
    for (std::set<int>::iterator sIter = slotArray.begin() ; sIter != slotArray.end(); ++sIter) {
      UINT slot = *sIter;
      HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);
      
      hvvi->MeasureStart(slot, channelMode);
    }
    
		// busy Wait for first channel to be ready
#if 0
		if ( is_HVVI_PHX )
		{
			bool	channelReady 	= false;
			bool	channelTimeout 	= false;
			Timer 	timer;
			timer.startTimer();
			for ( int slotIndex = 0; (slotIndex < slotCount) && ! (channelReady || channelTimeout); slotIndex++)
			{
				int chanCount = slotArray[slotIndex]->SerialChannelsCount;
				for ( int chanIndex = 0; (chanIndex < chanCount) && ! (channelReady || channelTimeout); chanIndex++)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[chanIndex]);
					int                    instance        = channelDataPtr->Instance;
					UINT                   channel         = channelDataPtr->Channel;
					UINT                   slot            = slotArray[slotIndex]->Slot;
					double  			  *dest            = channelDataPtr->ResultPtr;
					
					// Wait for the measurement to finish:
					STISTATUS 		status 	= STISTATUS_OK;
					VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
					status = hvvi->WaitForMeasure (slot, channel, 0.0);
					if ( STISTATUS_OK == status	)
					{
						channelReady = true;		//	if one channel is ready, others can not be far behind
					}
					else if ( timeout < timer.elapseTime() )
					{
						channelTimeout = true;		//	not really ready but the wait is over
					}
				}
			}
		}
#endif
		// Wait and read back the measurements 
		for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		{
				int  instance = hvviIndexer->GetPinInstance( *pinIter );
				UINT channel  = mapToHvviBoardChannel(pinIter);
				UINT slot     = (*pinIter).GetBoardSlot();
               
				// Get settings:   
				UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
				double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
#if 0
				printf( "\t\t   ####  Averages : Ready to Read Back Loop : instance %4d : slot %3d  channel %3d samples %5d : thread %u\n", instance, slot, channel, samples, pthread_self() );
#endif
				// Wait for the measurement to finish:
				STISTATUS 		status 	= STISTATUS_OK;
				VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
				if ( (mType == VI_MEASURE_V) || (mType == VI_MEASURE_I) )
				{
					status = hvvi->WaitForMeasure (slot, channel, timeout);
				}
				else
				{
					status = hvvi->WaitForMeasure (slot, timeout);
				}
				// Read the result:
				int fifoCount = 0;
				if ( (mType == VI_MEASURE_V) || (mType == VI_MEASURE_I) )
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
				}
				else
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
				}
				int    readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount : 0;
				if ( isSim() && (readCount < 1) ) readCount = 1;
				double result    = invalidValue;
				if ( (status == STISTATUS_OK) && (readCount > 0) )
				{
					if ( (mType == VI_MEASURE_V) || (mType == VI_MEASURE_I) )
					{
						result = hvvi->ReadMeasuredAverage (slot, channel, readCount);
					}
					else
					{
						result = hvvi->ReadMeasuredAverage (slot, readCount);
					}
				}
				// Check for unlikely fallout because of bad HW:   
				if (result == INVALID_FLOAT)
				{
					result = invalidValue;
				}
					
				// Save it in the destination and the cache for GDT:
				*valueIter = result;
				SetCache (instance, result);
		}
	}
	else
	{
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slotArray;
    int slotCount = UTL_VIPMSGroupChannels (pins, slotArray, value, *hvviIndexer);
    
    if (!IsSeqRecord())
    {
    // Check for gate state if it is off pop up error message
      utl_IPinMLIter pIter;
  
      for (pIter = pins.Begin() ; !pIter.End() ; pIter++)
      {
        int  instance = hvviIndexer->GetPinInstance( *pIter );
        if (HVVIPRGateState->GetCache(instance) != VI_GATE_ON)
        {
          COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
          break;
        }
      }
    }

		// Go through the slots as many times as neccessacy and keep track in
		// remainingSlotCount of how many slots have groups to measure:
		int remainingSlotCount = slotCount;
		int slotIndex, groupIndex;
		double timeout = HVVIPRTimeout->GetCache();
		for (groupIndex = 0; remainingSlotCount > 0; groupIndex++)
		{
			// Start the measurements for the current group on the participating slots:
			for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
			{
				if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);
					int                    instance        = channelDataPtr->Instance;
					UINT                   channel         = channelDataPtr->Channel;
					UINT                   slot            = slotArray[slotIndex]->Slot;
                
					// Get settings:   
					UINT         samples     = HVVIPRMeasureSamples->GetCache(instance);
					double       delay       = HVVIPRMeasureDelay->GetCache(instance);

					HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);  
					HVVI_RANGES         rangeEnum;
                
					if (channelMode == HVVI_MODE_CURRENT) 
					{
						rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
					}
					else
					{
						rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
					}
                
					// Start the measure:
					hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
					hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
				}
			}
                       
			// Finish the measurements for the current group on the participating slots:
			for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
			{
				if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);
					int                    instance        = channelDataPtr->Instance;
					UINT                   channel         = channelDataPtr->Channel;
					UINT                   slot            = slotArray[slotIndex]->Slot;
                
					// Get settings:   
					UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
					double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
                
					// Wait for the measurement to finish:
					STISTATUS 		status 	= STISTATUS_OK;
					VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
					status = hvvi->WaitForMeasure (slot, timeout);
                
					// Read the result:
					int fifoCount = 0;
          fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;

					int    readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount : 0;
					if ( isSim() && (readCount < 1) ) readCount = 1;
					double result    = invalidValue;
					if ( (status == STISTATUS_OK) && (readCount > 0) )
					{
						result = hvvi->ReadMeasuredAverage (slot, readCount);
					}
					// Check for unlikely fallout because of bad HW:   
					if (result == INVALID_FLOAT)
					{
						result = invalidValue;
					}
                
					// Save it in the destination and the cache for GDT:
					*(channelDataPtr->ResultPtr) = result;    
					SetCache (instance, result);
				}
				else if (groupIndex == slotArray[slotIndex]->SerialChannelsCount)
				{
					remainingSlotCount--; // This slot is done
				}
            }
        }
    }
}

class HVVI_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D   
{
public:

    HVVI_PR_READ_MEASURE_SAMPLES (UTL_PROPERTY_DESCRIPTION description): 
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, description) 
    {
    } 

    void Read                           (const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasure             (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM2D& value, const Core::Resource &rsrcFilt);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM2D& value, const Core::Resource &rsrcFilt);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM2D& value);

};    

void HVVI_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
// This function covers the following cases:
// 1. A parallel triggered measurement has been armed. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
        utl_IPinMLIter piter;

#if 0
		printf( "\n\t ###### HVVI_PR_READ_MEASURE_SAMPLES::Read : thread %u\n", pthread_self() );
#endif

    // Determine pin meas mode supporting mixed modes.
    Core::Resource measStartedRsrcs;
    Core::Resource measDiffRsrcs;
    Core::Resource measNdifRsrcs;
    Core::Resource slotFilter; // Applied to Differential RefPins.

	// fill in rsrcs for measurement.
	int preSlot(-1);
    for (piter = pins.Begin() ; !piter.End() ; piter++) {
		const Core::ResourceItem &pinRsrcItem(piter->GetTesterBusResourceItem());
		int slot(piter->GetBoardSlot());
		if (slot != preSlot)
			slotFilter |= pinRsrcItem.getRegisterBus().getRsrcId();
		preSlot = slot;

        if (isLastMeasureStarted(slot))
            measStartedRsrcs |= pinRsrcItem;
        else if (getLastMeasureType(slot) == HVVI_MODE_DIFFERENTIAL)
            measDiffRsrcs    |= pinRsrcItem;
        else 
            measNdifRsrcs    |= pinRsrcItem;
    }

	int measTypes(0);
	if (measStartedRsrcs.any()) measTypes++;
	if (measDiffRsrcs.any())    measTypes++;
	if (measNdifRsrcs.any())    measTypes++;

    // Handle mix mode pins.
    if (measStartedRsrcs.any()) {
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure\n" );
#endif
		if (measTypes == 1) {
        ReadStartedMeasure (pins, value);
			return;
		}
		utl_IPinML npins(pins);
		npins.FilterToTesterBusRsrc(measStartedRsrcs);
		ReadStartedMeasure (npins, value);
    }

    if (HVVIPRMeasureMethod->GetCache() == MEASURE_SERIAL) 
    {
        if (measDiffRsrcs.any()) {
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial\n" );
#endif
			if (measTypes == 1) {
				MeasureDifferentialSerial (pins, value, slotFilter);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measDiffRsrcs);
            MeasureDifferentialSerial (npins, value, slotFilter);
		}

        if (measNdifRsrcs.any()) {
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial\n" );
#endif
			if (measTypes == 1) {
				MeasureNonDifferentialSerial (pins, value);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measNdifRsrcs);
            MeasureNonDifferentialSerial (npins, value);
		}
    }    
    else // parallel
    {
        if (measDiffRsrcs.any()) {
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel\n" );
#endif
			if (measTypes == 1) {
				MeasureDifferentialParallel (pins, value, slotFilter);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measDiffRsrcs);
			MeasureDifferentialParallel (npins, value, slotFilter);
		}

        if (measNdifRsrcs.any()) {
#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel\n" );
#endif
			if (measTypes == 1) {
				MeasureNonDifferentialParallel (pins, value);
				return;
			}
			utl_IPinML npins(pins);
			npins.FilterToTesterBusRsrc(measNdifRsrcs);
			MeasureNonDifferentialParallel (npins, value);
		}
    }        
}


void HVVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int valueDim = value.GetSize(1);

    double timeout = HVVIPRTimeout->GetCache();
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef dataRef = value[*siter];
        dataRef.GetPointers(stptr, spptr);

        // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int         instance = hvviIndexer->GetPinInstance( *piter );
            UINT        slot     = (*piter).GetBoardSlot();
            int         channel  = mapToHvviBoardChannel(piter);
            double      *dest    = stptr + valueDim * (*piter).GetPinIndex();

            UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
            double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
			VI_MEASURE_TYPE mType 		 = HVVIPRMeasureType->GetCache( instance );

            // Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				hvvi->WaitForFifoCount (slot, channel, samples, timeout);
			}
			else
			{
            hvvi->WaitForFifoCount (slot, samples, timeout);
			}
            
            // Read the result:
			int fifoCount = 0;
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
			}
			else
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
			}

            int readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount: 0;
            if (readCount > valueDim)
            {
                std::string hwTypeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(piter->GetHardwareType()));
                COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                             "The array size is insufficient to store the collected samples.\nHardware type: " + hwTypeName + 
                             "\nArray size: " + std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
                return;
            }    

#if 0
		printf( "\t\t ###### HVVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure inst %2d slot %2d chan %2d samples %4d  mType %3d : thread %u\n",
				instance, slot, channel, samples, mType, pthread_self() );
		printf( "\t\t                                                                         : fifoCount %4d :\n", fifoCount );
#endif
			if ( isSim() && (readCount < 1) ) readCount = 1;
            if (readCount > 0)
			{
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					hvvi->ReadMeasured (slot, channel, dest, readCount);
				}
				else
				{
					hvvi->ReadMeasured (slot, dest, readCount);
				}
			}

            // Pad the destination with the invalid value:
            double *ptr = dest + readCount;
            double *endptr = dest + valueDim;
            while (ptr < endptr) 
                *ptr++ = invalidValue;
        }
    }    
}

void HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial (const utl_IPinML& pins, FloatM2D& value,
															  const Core::Resource &slotFilter)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter pinIter;
    double         *stptr, *spptr;
    int            valueDim = value.GetSize(1);
    double timeout = HVVIPRTimeout->GetCache();

    // Ref pins and iterator:
    utl_IPinMLIter rpinIter;
    utl_IPinML     refPins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
	if ( is_HVVI_PHX )
	{
		refPins.FilterToTesterBusRsrc(slotFilter);		//	SPR 159350 - on Xseries, RefPin could vanish
	}
	else
	{
		refPins.SetFilter(pins.GetHWTypes());		// SPR 166876 - for Xseries
	}

#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef dataRef = value[*siter];
        dataRef.GetPointers(stptr, spptr);

        // Measure the channels for the current site:
        for (pinIter = pins.Begin(*siter), rpinIter = refPins.Begin(*siter); 
             !pinIter.End(); 
             pinIter++, rpinIter++)
          {    
            int         instance   = hvviIndexer->GetPinInstance( *pinIter );
            UINT        channel    = mapToHvviBoardChannel(pinIter);
            UINT        slot       = (*pinIter).GetBoardSlot();
            UINT        refChannel = mapToHvviBoardChannel(rpinIter);
            UINT        refSlot    = (*rpinIter).GetBoardSlot();
            double      *dest      = stptr + valueDim * (*pinIter).GetPinIndex();

            // Check if both channels belong to the same slot:
            if (slot != refSlot)
            {
                std::string hwTypeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(pinIter->GetHardwareType()));
                COSMOS_THROW(Cosmos::RuntimeError, "Invalid pin setup", 
                             "The reference and measure channels must belong to the same slot.\nHardware type: " + hwTypeName + 
                             "\nMeasure channel slot: " + std::to_string(static_cast<long long unsigned int>(slot)) + "\nReference channel slot: " + std::to_string(static_cast<long long unsigned int>(refSlot)));
                return;
            }                                    

            // Get settings:   
            UINT         samples      = HVVIPRMeasureSamples->GetCache(instance);
            double       delay        = HVVIPRMeasureDelay->GetCache(instance);
            double       invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
            HVVI_RANGES rangeEnum     = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache(instance)); 
        
            // Start the measure:
            hvvi->SetMeasure   (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);
            hvvi->MeasureSetup (slot, channel, refChannel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

            // Wait for the measurement to finish:
            STISTATUS status = hvvi->WaitForMeasure (slot, timeout);

            // Read the result:
			int fifoCount = 0;
			VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
			}
			else
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
			}

            int readCount = (samples <= fifoCount) 
                            ? samples : (fifoCount > 0) ? fifoCount: 0;
            if (readCount > valueDim)
            {
                std::string hwTypeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(pinIter->GetHardwareType()));
                COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                             "The array size is insufficient to store the collected samples.\nHardware type: " + hwTypeName + 
                             "\nArray size: " + std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
                return;
            }    

			if ( isSim() && (readCount < 1) ) readCount = 1;
            if (readCount > 0)
			{
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					hvvi->ReadMeasured (slot, channel, dest, readCount);
				}
				else
				{
					hvvi->ReadMeasured (slot, dest, readCount);
				}
			}

            // Pad the destination with the invalid value:
            double *ptr = dest + readCount;
            double *endptr = dest + valueDim;
            while (ptr < endptr) 
                *ptr++ = invalidValue;
        }    
    }    
}   

void HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter pinIter;
    double *stptr, *spptr;
    int valueDim   = value.GetSize(1);
    double timeout = HVVIPRTimeout->GetCache();
                
#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef dataRef = value[*siter];
        dataRef.GetPointers(stptr, spptr);

        // Read the channels for the current site:
        for (pinIter = pins.Begin(*siter); !pinIter.End(); pinIter++)
        {    
            int         instance = hvviIndexer->GetPinInstance( *pinIter );
            UINT        channel  = mapToHvviBoardChannel(pinIter);
            UINT        slot     = (*pinIter).GetBoardSlot();
            double      *dest    = stptr + valueDim * (*pinIter).GetPinIndex();
            
            // Get settings:   
            UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
            double delay        = HVVIPRMeasureDelay->GetCache(instance);
            double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);

            HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);
	    HVVI_RANGES         rangeEnum;
            
	    if (channelMode == HVVI_MODE_CURRENT) 
	    {
		rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
	    }
	    else
	    {
	        rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
	    }

            // Start the measure:
            hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
            hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
			if ( is_HVVI_PHX && (samples > 0) )							//	start mode 1 - CPU TRIGGER
			{
				hvvi->PinMeasureIntoFifo( slot );
			}
            
            // Wait for the measurement to finish:
			//STISTATUS 		status 	= STISTATUS_OK;
			VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				/*status =*/ hvvi->WaitForMeasure (slot, channel, timeout);
			}
			else
			{
				/*status =*/ hvvi->WaitForMeasure (slot, timeout);
			}
            
            // Read the result:
			int fifoCount = 0;
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
			}
			else
			{
				fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
			}

            int readCount = (samples <= fifoCount) 
                            ? samples : (fifoCount > 0) ? fifoCount: 0;
            if (readCount > valueDim)
            {
                std::string hwTypeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(pinIter->GetHardwareType()));
                COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                             "The array size is insufficient to store the collected samples.\nHardware type: " + hwTypeName +
                             "\nArray size: " + std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
                return;
            }    

			if ( isSim() && (readCount < 1) ) readCount = 1;
            if (readCount > 0)
			{
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					hvvi->ReadMeasured (slot, channel, dest, readCount);
				}
				else
				{
					hvvi->ReadMeasured (slot, dest, readCount);
				}
			}
            
            // Pad the destination with the invalid value:
            double *ptr = dest + readCount;
            double *endptr = dest + valueDim;
            while (ptr < endptr) 
              *ptr++ = invalidValue;
        }
    }    
}        

void HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel (const utl_IPinML& pins, FloatM2D& value,
																const Core::Resource &slotFilter)
// Non-triggered differential measurement in parallel mode
{
    utl_IPinML refPins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
	if ( is_HVVI_PHX )
	{
		refPins.FilterToTesterBusRsrc(slotFilter);		//	SPR 159350 - on Xseries, RefPin could vanish
	}
	else
	{
		refPins.SetFilter(pins.GetHWTypes());		// SPR 166876 - for Xseries
	}

    int valueDim = value.GetSize(1);

    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slotArray;
    int slotCount = UTL_VIPMSGroupChannels (pins, refPins, 
                                            slotArray, 
                                            value,
                                            *hvviIndexer);
     
    // Check if there are pairs of channels that belong to different slots:
    if (slotCount < 0)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "Invalid pin setup", "The reference and measure channels must belong to the same slot.");
        return;
    }                                    

#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel()\n" );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	utl_IPinMLIter      pinIter;
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    // Go through the slots as many times as neccessacy and keep track in
    // remainingSlotCount of how many slots have groups to measure:
    int remainingSlotCount = slotCount;
    int slotIndex, groupIndex;
    double timeout  = HVVIPRTimeout->GetCache();
    for (groupIndex = 0; remainingSlotCount > 0; groupIndex++)
    {
        // Start the measurements for the current group on the participating slots:
        for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
        {
            if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);

                int    instance    = channelDataPtr->Instance;
                UINT   channel     = channelDataPtr->Channel;
                UINT   slot        = slotArray[slotIndex]->Slot;
                UINT   refChannel  = channelDataPtr->RefChannel;

                // Get settings:   
                UINT         samples  = HVVIPRMeasureSamples->GetCache(instance);
                double       delay    = HVVIPRMeasureDelay->GetCache(instance);
                HVVI_RANGES rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache(instance)); 
    
                // Start the measure:
                hvvi->SetMeasure   (slot, channel, HVVI_MODE_DIFFERENTIAL, rangeEnum);
                hvvi->MeasureSetup (slot, channel, refChannel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            }
        }
                
        // Finish the measurements for the current group on the participating slots:
        for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
        {     
            if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
            {
                UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);

                int     instance = channelDataPtr->Instance;
                UINT    channel  = channelDataPtr->Channel;
                UINT    slot     = slotArray[slotIndex]->Slot;
                double  *dest    = channelDataPtr->ResultPtr;

                // Get settings: 
                UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
                double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);

                // Wait for the measurement to finish:
                STISTATUS status = hvvi->WaitForMeasure (slot, timeout);

                // Read the result:
				int fifoCount = 0;
				VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
				}
				else
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
				}

                int readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount: 0;
                if (readCount > valueDim)
                {
                    COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                                 "The array size is insufficient to store the collected samples.\nArray size: " + 
                                 std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
                    return;
                }    
                if (readCount > 0)
				{
					if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
					{
						hvvi->ReadMeasured (slot, channel, dest, readCount);
					}
					else
					{
						hvvi->ReadMeasured (slot, dest, readCount);
					}
				}

                // Pad the destination with the invalid value:
                double *ptr = dest + readCount;
                double *endptr = dest + valueDim;
                while (ptr < endptr)
                    *ptr++ = invalidValue;
            }
            else if (groupIndex == slotArray[slotIndex]->SerialChannelsCount)
            {
                remainingSlotCount--; // This slot is done
            }
        }
    }    
}

void HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in parallel mode
{
    int valueDim = value.GetSize(1);

    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slotArray;
    int slotCount = UTL_VIPMSGroupChannels (pins, slotArray, value, *hvviIndexer);
     
#if 0
	printf( "\n\t  ######### HVVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel() : %u\n", pthread_self() );
#endif

	if (!IsSeqRecord())
	{
	// Check for gate state if it is off pop up error message
	utl_IPinMLIter      pinIter;
	VIGateStateM1D gateStateM1D  (pins.GetNumPins());
	hvviPropertyMgr->GetProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
	utl_IRWEnumM1DIter gateStateIter(gateStateM1D, pinIter);

	for (pinIter = pins.Begin() ; !pinIter.End() ; pinIter++)
		if (*gateStateIter != VI_GATE_ON)
		{
                        COSMOS_THROW(Cosmos::RuntimeError, "HPVIx not gated", "Instrument HPVIx should be gated on before starting the measurement.");
			break;
		}
	}

    double timeout = HVVIPRTimeout->GetCache();
	std::list< int >	 cpuTriggerStartSlot;

	if ( is_HVVI_PHX )
	{
		// Start the measurements 
		for ( int slotIndex = 0; slotIndex < slotCount; slotIndex++)
		{
			int chanCount = slotArray[slotIndex]->SerialChannelsCount;
			for ( int chanIndex = 0; chanIndex < chanCount; chanIndex++)
			{
				UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[chanIndex]);
				int                    instance        = channelDataPtr->Instance;
				UINT                   channel         = channelDataPtr->Channel;
				UINT                   slot            = slotArray[slotIndex]->Slot;
                
				// Get settings:   
				UINT         samples     = HVVIPRMeasureSamples->GetCache(instance);
				double       delay       = HVVIPRMeasureDelay->GetCache(instance);

				HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);  
				HVVI_RANGES         rangeEnum;
#if 0
				printf( "\t\t   ####  Samples : Setting Up Measures : instance %4d : slot %3d  channel %3d samples %5d : thread %u\n", instance, slot, channel, samples, pthread_self() );
#endif
				if (channelMode == HVVI_MODE_CURRENT) 
				{
					rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
				}
				else
				{
					rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
				}
			
				// Start the measure:
				hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
				hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
				if ( samples )						//	start mode 1 - CPU TRIGGER
				{
					hvvi->PinMeasureIntoFifo( slot );
				}
			}
		}

		// busy Wait for first channel to be ready
#if 0
		if ( is_HVVI_PHX )
		{
			bool	channelReady 	= false;
			bool	channelTimeout 	= false;
			Timer 	timer;
			timer.startTimer();
			for ( int slotIndex = 0; (slotIndex < slotCount) && ! (channelReady || channelTimeout); slotIndex++)
			{
				int chanCount = slotArray[slotIndex]->SerialChannelsCount;
				for ( int chanIndex = 0; (chanIndex < chanCount) && ! (channelReady || channelTimeout); chanIndex++)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[chanIndex]);
					int                    instance        = channelDataPtr->Instance;
					UINT                   channel         = channelDataPtr->Channel;
					UINT                   slot            = slotArray[slotIndex]->Slot;
					double  			  *dest            = channelDataPtr->ResultPtr;
					
					// Wait for the measurement to finish:
					STISTATUS 		status 	= STISTATUS_OK;
					VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
					status = hvvi->WaitForMeasure (slot, channel, 0.0);
					if ( STISTATUS_OK == status	)
					{
						channelReady = true;		//	if one channel is ready, others can not be far behind
					}
					else if ( timeout < timer.elapseTime() )
					{
						channelTimeout = true;		//	not really ready but the wait is over
					}
				}
			}
		}
#endif
                
		// Wait and read back the measurements 
		for ( int slotIndex = 0; slotIndex < slotCount; slotIndex++)
		{
			int chanCount = slotArray[slotIndex]->SerialChannelsCount;
			for ( int chanIndex = 0; chanIndex < chanCount; chanIndex++)
			{
				UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[chanIndex]);
				int                    instance        = channelDataPtr->Instance;
				UINT                   channel         = channelDataPtr->Channel;
				UINT                   slot            = slotArray[slotIndex]->Slot;
				double  			  *dest            = channelDataPtr->ResultPtr;
					
				// Get settings:   
				UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
				double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);
#if 0
				printf( "\t\t   ####  Samples : Ready to Read Back Loop : instance %4d : slot %3d  channel %3d samples %5d : thread %u\n", instance, slot, channel, samples, pthread_self() );
#endif
				// Wait for the measurement to finish:
				STISTATUS 		status 	= STISTATUS_OK;
				VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					status = hvvi->WaitForMeasure (slot, channel, timeout);
				}
				else
				{
					status = hvvi->WaitForMeasure (slot, timeout);
				}
                
				// Read the result:
				int fifoCount = 0;
				if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
				}
				else
				{
					fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
				}

				int    readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount : 0;
				if (readCount > valueDim)
				{
                                        COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                                                     "The array size is insufficient to store the collected samples.\nArray size: " + 
                                                     std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
					return;
				}    

				if ( isSim() && (readCount < 1) ) readCount = 1;
				double result    = invalidValue;
				if ( (status == STISTATUS_OK) && (readCount > 0) )
				{
					if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
					{
						hvvi->ReadMeasured(slot, channel, dest, readCount);
					}
					else
					{
						hvvi->ReadMeasured(slot, dest, readCount);
					}
				}
				
				// Pad the destination with the invalid value:
				double 	*ptr 	= dest + readCount;
				double 	*endptr = dest + valueDim;
				while (ptr < endptr) 
				{
					*ptr++ = invalidValue;
				}
			}
		}
	}
	else
	{
		// Go through the slots as many times as neccessacy and keep track in
		// remainingSlotCount of how many slots have groups to measure:
		int remainingSlotCount = slotCount;
		int slotIndex, groupIndex;
		double timeout = HVVIPRTimeout->GetCache();
		for (groupIndex = 0; remainingSlotCount > 0; groupIndex++)
		{
			// Start the measurements for the current group on the participating slots:
			for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
			{
				if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);

					int  instance           = channelDataPtr->Instance;
					UINT channel            = channelDataPtr->Channel;
					UINT slot               = slotArray[slotIndex]->Slot;
    
					// Get settings:   
					UINT          samples    = HVVIPRMeasureSamples->GetCache(instance);
					double        delay      = HVVIPRMeasureDelay->GetCache(instance);

					HVVI_CHANNEL_MODE   channelMode = getLastMeasureType(slot);
					HVVI_RANGES         rangeEnum;
    
					if (channelMode == HVVI_MODE_CURRENT) 
					{
						rangeEnum = hvvi->GetCurrentRange (HVVIPRMeasureIRange->GetCache(instance));
					}
					else
					{
						rangeEnum = hvvi->GetMeasureVoltageRange (HVVIPRMeasureVRange->GetCache (instance)); 
					}
    
					// Start the measure:
					hvvi->SetMeasure   (slot, channel, channelMode, rangeEnum);
					hvvi->MeasureSetup (slot, channel, HVVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
					if ( is_HVVI_PHX && (samples > 0) )							//	start mode 1 - CPU TRIGGER
					{
						cpuTriggerStartSlot.push_back( slot );
					}
				}
			}
			if ( ! cpuTriggerStartSlot.empty() )
			{
				cpuTriggerStartSlot.sort();
				cpuTriggerStartSlot.unique();
				for ( std::list<int>::iterator  sl = cpuTriggerStartSlot.begin(); sl != cpuTriggerStartSlot.end(); sl++ )
				{
					hvvi->PinMeasureIntoFifo( *sl );		//	only need one trigger per slot
				}
				cpuTriggerStartSlot.clear();
			}
                
			// Finish the measurements for the current group on the participating slots:
			for (slotIndex = 0; slotIndex < slotCount; slotIndex++)
			{
				if (groupIndex < slotArray[slotIndex]->SerialChannelsCount)
				{
					UTL_VIPMS_CHANNEL_DATA *channelDataPtr = &(slotArray[slotIndex]->SerialChannels[groupIndex]);

					int     instance        = channelDataPtr->Instance;
					UINT    channel         = channelDataPtr->Channel;
					UINT    slot            = slotArray[slotIndex]->Slot;
					double  *dest           = channelDataPtr->ResultPtr;

					// Get settings:   
					UINT   samples      = HVVIPRMeasureSamples->GetCache(instance);
					double invalidValue = HVVIPRInvalidMeasureValue->GetCache (instance);

					// Wait for the measurement to finish:
					//
					//STISTATUS 		status 	= STISTATUS_OK;
					VI_MEASURE_TYPE mType 	= HVVIPRMeasureType->GetCache( instance );
					if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
					{
						/*status =*/ hvvi->WaitForMeasure (slot, channel, timeout);
					}
					else
					{
						/*status =*/ hvvi->WaitForMeasure (slot, timeout);
					}

					// Read the result:
					int fifoCount = 0;
					if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
					{
						fifoCount = (!IsSeqRecording()) ? hvvi->GetPinFIFOCount(slot, channel) : 0;
					}
					else
					{
						fifoCount = (!IsSeqRecording()) ? hvvi->GetFIFOCount(slot) : 0;
					}

					int readCount = (samples <= fifoCount) ? samples : (fifoCount > 0) ? fifoCount : 0;
					if (readCount > valueDim)
					{
                                                COSMOS_THROW(Cosmos::RuntimeError, "Insufficient array size", 
                                                             "The array size is insufficient to store the collected samples.\nArray size: " + 
                                                             std::to_string(static_cast<long long unsigned int>(valueDim)) + "\nCollected samples: " + std::to_string(static_cast<long long unsigned int>(readCount)));
						return;
					}    

					if ( isSim() && (readCount < 1) ) readCount = 1;
					if (readCount > 0)
					{
						if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
						{
							hvvi->ReadMeasured (slot, channel, dest, readCount);
						}
						else
						{
							hvvi->ReadMeasured (slot, dest, readCount);
						}
					}

					// Pad the destination with the invalid value:
					double *ptr = dest + readCount;
					double *endptr = dest + valueDim;
					while (ptr < endptr) 
						*ptr++ = invalidValue;
				}
				else if (groupIndex == slotArray[slotIndex]->SerialChannelsCount)
				{    
					remainingSlotCount--; // This slot is done
				}
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// end Measure
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Transient Detect
////////////////////////////////////////////////////////////////////////////////
class HVVI_PR_TRANSIENTDETECT_ENABLE: public UTL_PROPERTY_BOOL_PM1D
{
public:
	HVVI_PR_TRANSIENTDETECT_ENABLE (int maxResources):
        UTL_PROPERTY_BOOL_PM1D (
        	VI_PR_TRANSIENTDETECT_ENABLE,
        	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
            maxResources,
            false,
            *hvviIndexer)
    {
    }
};
HVVI_PR_TRANSIENTDETECT_ENABLE	*HVVIPRTransientDetectEnable = NULL;


class HVVI_PR_TRANSIENTDETECT_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
{
public:
	HVVI_PR_TRANSIENTDETECT_TYPE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (
        	VI_PR_TRANSIENTDETECT_TYPE,
        	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
            maxResources,
            VI_MEASURE_V,
            *hvviIndexer)
    {
		AddConstraint (VI_MEASURE_V);
		AddConstraint (VI_MEASURE_I);
    }
};
HVVI_PR_TRANSIENTDETECT_TYPE	*HVVIPRTransientDetectType = NULL;


class HVVI_PR_TRANSIENTDETECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS>
{
public:
	HVVI_PR_TRANSIENTDETECT_MODE (int maxResources):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS> (
        	VI_PR_TRANSIENTDETECT_MODE,
        	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
            maxResources,
			VI_TRANSIENT_TRIP_BOTH,
			*hvviIndexer)
	{
		AddConstraint (VI_TRANSIENT_TRIP_HIGH);
		AddConstraint (VI_TRANSIENT_TRIP_LOW);
		AddConstraint (VI_TRANSIENT_TRIP_BOTH);
		AddConstraint (VI_TRANSIENT_TRIP_NONE);
    }
};
HVVI_PR_TRANSIENTDETECT_MODE	*HVVIPRTransientDetectMode = NULL;


//--------------------------------------
// property VI_PR_TRANSIENTDETECT_HILIM
//--------------------------------------

class HVVI_PR_TRANSIENTDETECT_HILIM: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	HVVI_PR_TRANSIENTDETECT_HILIM (int maxResources)
		: UTL_PROPERTY_FLOAT_PM1D (
			VI_PR_TRANSIENTDETECT_HILIM,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			maxResources,
			HVVI_MAX_VOLTAGE,
			*hvviIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			int instance = hvviIndexer->GetPinInstance( *pinItr );
			double configV = HVVIPRConfigV->GetCache(instance);

			*minItr = -configV - 1.0;
			*maxItr = configV + 1.0;
		}
	}

    void GetConstraints (int hw_type, double& min, double& max) const
	{
		min = hvvi_min_voltage - 1.0;
		max = HVVI_MAX_VOLTAGE + 1.0;
	}

	void GetConstraints (double& min, double& max) const
	{
		min = hvvi_min_voltage - 1.0;
		max = HVVI_MAX_VOLTAGE + 1.0;
	}
};
//} *HVVIPRTransientDetectHiLim;

HVVI_PR_TRANSIENTDETECT_HILIM *HVVIPRTransientDetectHiLim = NULL;

//--------------------------------------
// property VI_PR_TRANSIENTDETECT_LOLIM
//--------------------------------------

class HVVI_PR_TRANSIENTDETECT_LOLIM: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	HVVI_PR_TRANSIENTDETECT_LOLIM (int maxResources)
		: UTL_PROPERTY_FLOAT_PM1D (
			VI_PR_TRANSIENTDETECT_LOLIM,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			maxResources,
			hvvi_min_voltage,
			*hvviIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			int instance = hvviIndexer->GetPinInstance( *pinItr );
			double configV = HVVIPRConfigV->GetCache(instance);

			*minItr = -configV - 1.0;
			*maxItr = configV + 1.0;
		}
	}

    void GetConstraints (int hw_type, double& min, double& max) const
	{
		min = hvvi_min_voltage - 1.0;
		max = HVVI_MAX_VOLTAGE + 1.0;
	}

	void GetConstraints (double& min, double& max) const
	{
       	min = hvvi_min_voltage - 1.0;
       	max = HVVI_MAX_VOLTAGE + 1.0;
	}
};
//} *HVVIPRTransientDetectLoLim;

HVVI_PR_TRANSIENTDETECT_LOLIM  *HVVIPRTransientDetectLoLim = NULL;


//--------------------------------------
// property VI_PR_TRANSIENTDETECT_SETUP
//--------------------------------------

class HVVI_PR_TRANSIENTDETECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	HVVI_PR_TRANSIENTDETECT_SETUP() : UTL_PROPERTY_STRUCT_PINML (VI_PR_TRANSIENTDETECT_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


// Validation against pins. The structure-based properties need to have this, because the system does not know to which
// properties the structure members correspond.
bool HVVI_PR_TRANSIENTDETECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&) value;

	if (!is_HVVI_PHX) // isn't HVVIx ?
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			"Unsupported API: VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect, Transient Detect not supported for this type of HVVI",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	switch (st.Task)
	{
		// SetTransientLimits
		case UTL_TRANSIENTDETECT_TASK:
		{
			VI_MEASURE_TYPE VImode = st.VIMode;
			if (VImode != VI_MEASURE_I && VImode != VI_MEASURE_V)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Invalid Transient Detect measurement type",
					HWTypeHVVI, "Value", st.VIMode,
					__FILE__, __LINE__);
				return false;
			}

			VI_TRANSIENT_STATUS limMode = st.LimMode;
			if (limMode < VI_TRANSIENT_TRIP_HIGH || limMode > VI_TRANSIENT_TRIP_NONE)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Invalid Transient Detect limit mode",
					HWTypeHVVI, "Value", st.LimMode,
					__FILE__, __LINE__);
				return false;
			}

			utl_IPinMLIter 	   piter;
			utl_IRFloatM1DIter hliter (st.HighLimit, piter);
			utl_IRFloatM1DIter lliter (st.LowLimit, piter);

			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = hvviIndexer->GetPinInstance( *piter );
				double max_value = (VImode == VI_MEASURE_V) ? HVVI_MAX_VOLTAGE + 1.0  // +1V
															: HVVIPRMeasureIRange->GetCache(instance) * 1.1; // +10%

				double hvalue = *hliter;
				if ((hvalue > max_value || hvalue < -max_value) &&
					(limMode == VI_TRANSIENT_TRIP_HIGH || limMode == VI_TRANSIENT_TRIP_BOTH))
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Maximum limit of Transient Detect out of range.",
						*piter,
						"Value", 			  FloatS(hvalue),
						"Minimum constraint", FloatS(-max_value),
						"Maximum constraint", FloatS(max_value),
						__FILE__, __LINE__);
					return false;
				}

				double lvalue = *lliter;
				if ((lvalue > max_value || lvalue < -max_value) &&
					(limMode == VI_TRANSIENT_TRIP_LOW || limMode == VI_TRANSIENT_TRIP_BOTH))
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Minimum limit of Transient Detect out of range.",
						*piter,
						"Value", 			  FloatS(lvalue),
						"Minimum constraint", FloatS(-max_value),
						"Maximum constraint", FloatS(max_value),
						__FILE__, __LINE__);
					return false;
				}

#if 0
				printf ( "\t ########## Validate :: Instance %3d : VIMode %3d  LimMode %3d :: high %.6f  low %.6f :: max %.6f  min %.6f\n",
						instance, VImode, limMode, hvalue, lvalue, max_value, -max_value );
#endif

				if (lvalue >= hvalue && limMode == VI_TRANSIENT_TRIP_BOTH)
				{
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						"Minimum limit of Transient Detect should be less than the maximum limit.",
						*piter,
						"Minimum limit", FloatS(lvalue),
						"Maximum limit", FloatS(hvalue),
						__FILE__, __LINE__);
					return false;
				}
			}
			break;
		}

		// EnableTransientDetect / DisableTransientDetect
		case UTL_TRANSIENTDETECT_ENABLE_TASK:
			break;

		default:
			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
	}
	return true;
}

#if 0
// Validation against hardware types. The structure-based properties need to have this, because the system does not know to which
// properties the structure members correspond.
bool HVVI_PR_TRANSIENTDETECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
 	const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&)value;

	if (!is_HVVI_PHX) // isn't HVVIx ?
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			"Unsupported API: VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect, Transient Detect not supported for this type of HVVI",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	switch (st.Task)
	{
		// SetTransientLimits
		case UTL_TRANSIENTDETECT_TASK:
		{
			VI_MEASURE_TYPE VImode = st.VIMode;
			if (VImode != VI_MEASURE_I && VImode != VI_MEASURE_V)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Invalid Transient Detect measurement type",
					hw_type, "Value", st.VIMode,
					__FILE__, __LINE__);
				return false;
			}

			VI_TRANSIENT_STATUS limMode = st.LimMode;
			if (limMode < VI_TRANSIENT_TRIP_HIGH || limMode > VI_TRANSIENT_TRIP_NONE)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Invalid Transient Detect limit mode",
					hw_type, "Value", st.LimMode,
					__FILE__, __LINE__);
				return false;
			}

			double max_value = (VImode == VI_MEASURE_V) ? HVVI_MAX_VOLTAGE + 1.0 : HVVI_MAX_CURRENT * 1.1;
			double min_value = (VImode == VI_MEASURE_V) ? hvvi_min_voltage - 1.0 : HVVI_MIN_CURRENT * 1.1;

			FloatM hvalue = st.HighLimit[pin_index];
			if (hvalue > max_value || hvalue < min_value)
			{
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Maximum limit of Transient Detect out of range.",
					hw_type,
					"Value", 			  hvalue,
					"Minimum constraint", FloatS(min_value),
					"Maximum constraint", FloatS(max_value),
					__FILE__, __LINE__);
				return false;
			}

			FloatM lvalue = st.LowLimit[pin_index];
			if (lvalue > max_value || lvalue < min_value)
			{
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Minimum limit of Transient Detect out of range.",
					hw_type,
					"Value", 			  lvalue,
					"Minimum constraint", FloatS(min_value),
					"Maximum constraint", FloatS(max_value),
					__FILE__, __LINE__);
				return false;
			}

			if (lvalue >= hvalue && limMode == VI_TRANSIENT_TRIP_BOTH)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Minimum limit of Transient Detect should be less than the maximum limit.",
					hw_type,
					"Minimum limit", lvalue,
					"Maximum limit", hvalue,
					__FILE__, __LINE__);
				return false;
			}
			break;
		}

		// EnableTransientDetect / DisableTransientDetect
		case UTL_TRANSIENTDETECT_ENABLE_TASK:
			break;

		default:
			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect)",
				hw_type, UTL_VOID, __FILE__, __LINE__);
			return false;
	}
	return true;
}
#endif

void HVVI_PR_TRANSIENTDETECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&)value;

	switch (st.Task)
	{
		// SetTransientLimits -------------------------------------------------
		case UTL_TRANSIENTDETECT_TASK:
		{
			VI_MEASURE_TYPE VImode = st.VIMode;
			VI_TRANSIENT_STATUS limMode = st.LimMode;
			bool enable = (limMode != VI_TRANSIENT_TRIP_NONE);

			utl_IPinMLIter piter;
			utl_IRFloatM1DIter hliter (st.HighLimit, piter);
			utl_IRFloatM1DIter lliter (st.LowLimit, piter);

			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance 	 = hvviIndexer->GetPinInstance( *piter );
				UINT channel 	 = mapToHvviBoardChannel( piter );
				UINT slot 		 = (*piter).GetBoardSlot();
				double highlimit = *hliter;
				double lowlimit  = *lliter;
				double max_value = (VImode == VI_MEASURE_V) ? HVVIPRConfigV->GetCache(instance) : HVVIPRConfigI->GetCache(instance);
				HVVI_TRANSIENT_STATUS legacy_limMode;

				if (limMode == VI_TRANSIENT_TRIP_HIGH)
				{
					legacy_limMode = HVVI_TRANSIENT_TRIP_HIGH;
					lowlimit = -max_value;
				}
				else if (limMode == VI_TRANSIENT_TRIP_LOW)
				{
					legacy_limMode = HVVI_TRANSIENT_TRIP_LOW;
					highlimit = max_value;
				}
				else if (limMode == VI_TRANSIENT_TRIP_BOTH)
					legacy_limMode = HVVI_TRANSIENT_TRIP_BOTH;
				else
				{
					legacy_limMode = HVVI_TRANSIENT_TRIP_NONE;
					lowlimit = -max_value;
					highlimit = max_value;
				}

#if	0
				if (!HVVIPRTransientDetectType->IsRedundant (instance, VImode) ||
					!HVVIPRTransientDetectMode->IsRedundant (instance, limMode) ||
					!HVVIPRTransientDetectHiLim->IsRedundant (instance, highlimit) ||
					!HVVIPRTransientDetectLoLim->IsRedundant (instance, lowlimit) ||
					!HVVIPRTransientDetectEnable->IsRedundant (instance, enable))
#endif
				{
					if (enable)
					{
						// Set Transient Detect and enable
						HVVI_CHANNEL_MODE legacy_VImode = (VImode == VI_MEASURE_V) ? HVVI_MODE_VOLTAGE : HVVI_MODE_CURRENT ;

#if 0
				printf ( "\t ########## Write :: Instance %3d : VIMode %3d  LimMode %3d :: high %.6f  low %.6f :: max %.6f  min %.6f\n",
						instance, VImode, limMode, highlimit, lowlimit, max_value, -max_value );
#endif

						if(hvvi->SetTransientDetect(slot, channel, legacy_VImode, legacy_limMode, highlimit, lowlimit) == STISTATUS_ERROR)
						{
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect set and enable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}
					else
					{
						// Disable Transient Detect
						if(hvvi->DisableTransientDetect(slot, channel) == STISTATUS_ERROR)
			            {
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect disable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}
					// Update the cache
					HVVIPRTransientDetectType->SetCache (instance, VImode);
					HVVIPRTransientDetectMode->SetCache (instance, limMode);
					HVVIPRTransientDetectHiLim->SetCache(instance, highlimit);
					HVVIPRTransientDetectLoLim->SetCache(instance, lowlimit);
					HVVIPRTransientDetectEnable->SetCache(instance, enable);
				}
			}
			break;
		}

		// EnableTransientDetect / DisableTransientDetect ---------------------
		case UTL_TRANSIENTDETECT_ENABLE_TASK:
		{
			utl_IPinMLIter piter;
			bool enable = st.Enable;

			for (piter = pins.Begin() ; !piter.End() ; piter++)
			{
				int instance = hvviIndexer->GetPinInstance( *piter );
				UINT channel = mapToHvviBoardChannel( piter );
				UINT slot 	 = (*piter).GetBoardSlot();

				if (!HVVIPRTransientDetectEnable->IsRedundant (instance, enable))
		        {
					if (enable)
					{
						// Set Transient Detect and enable
						VI_MEASURE_TYPE VImode = HVVIPRTransientDetectType->GetCache(instance);
						VI_TRANSIENT_STATUS limMode = HVVIPRTransientDetectMode->GetCache(instance);
						double highlimit = HVVIPRTransientDetectHiLim->GetCache(instance);
						double lowlimit  = HVVIPRTransientDetectLoLim->GetCache(instance);

						HVVI_CHANNEL_MODE legacy_VImode = (VImode == VI_MEASURE_V) ? HVVI_MODE_VOLTAGE : HVVI_MODE_CURRENT ;
						HVVI_TRANSIENT_STATUS legacy_limMode;

						if (limMode == VI_TRANSIENT_TRIP_HIGH)
							legacy_limMode = HVVI_TRANSIENT_TRIP_HIGH;
						else if (limMode == VI_TRANSIENT_TRIP_LOW)
							legacy_limMode = HVVI_TRANSIENT_TRIP_LOW;
						else if (limMode == VI_TRANSIENT_TRIP_BOTH)
							legacy_limMode = HVVI_TRANSIENT_TRIP_BOTH;
						else
						{
							UTL_ReportError (UTL_ERR_GENERIC_WARNING,
								"Transient Detect limits mode is NONE and enable impossible",
								*piter,
								"Channel", IntS(instance),
								__FILE__, __LINE__);
							continue;
						}

						if(hvvi->SetTransientDetect(slot, channel, legacy_VImode, legacy_limMode, highlimit, lowlimit) == STISTATUS_ERROR)
						{
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect set and enable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}

					else
					{
						// Disable Transient Detect
						if(hvvi->DisableTransientDetect(slot, channel) == STISTATUS_ERROR)
						{
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect disable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}

					// Update the cache
					HVVIPRTransientDetectEnable->SetCache(instance, enable);
				}
			}
			break;
		}
	}
}

class HVVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D(VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT, UTL_PROPERTY_CACHE_ONLY, maxResources, HVVI_MAX_VOLTAGE, *hvviIndexer)
    {
        // Intentionally left blank
    }
    
    void GetConstraints (double& min, double& max) const
    {
        min = hvvi_min_voltage - 1.0;
        max = HVVI_MAX_VOLTAGE + 1.0;
    }
};

class HVVI_PR_TRANSIENTDETECT_CURRENT_LIMIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HVVI_PR_TRANSIENTDETECT_CURRENT_LIMIT (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D(VI_PR_TRANSIENTDETECT_CURRENT_LIMIT, UTL_PROPERTY_CACHE_ONLY, maxResources, HVVI_MAX_IRANGE, *hvviIndexer)
    {
        // Intentionally left blank
    }

    void GetConstraints (double& min, double& max) const
    {
        min = -HVVI_MAX_IRANGE * 1.1;
        max = HVVI_MAX_IRANGE * 1.1;
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Transient Detect
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// begin Initialize
////////////////////////////////////////////////////////////////////////////////
class HVVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    HVVI_PR_INITIALIZE (): 
        UTL_PROPERTY_INT_PINML (VI_PR_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) 
    {
    }


    void Write (const utl_IPinML& pins, const int& value) 
    {
        if (is_HVVI_PHX) {
            HVVI_MATRIX_PR_STATE *HVVIprMtxPRState(getPrMtxState());
        }

        bool slotInitialized [OEM_TOTAL_SLOTS];
        bzero (slotInitialized, sizeof(slotInitialized));

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
            int instance = hvviIndexer->GetPinInstance( *piter );
            if (!slotInitialized[slot])
            { 
                // Initialize the HW:
                hvvi->BoardInit (slot);

                // global property for all boards
                HVVIPRTimeout->SetCache(1.0);   // tested in EUT
                    
                // Update the cache for all channels of the slot:
                UINT channel = 1;
                int firstInstance = instance - (instance % LTXC::MAX_CHANNELS_PER_BOARD_HVVI);
                for (int i = firstInstance; i < (firstInstance + LTXC::MAX_CHANNELS_PER_BOARD_HVVI); i++, channel++)
                {
                    HVVIPRForceType->SetCache (i, VI_FORCE_V);

                    HVVIPRIClampMin->SetCache (i, HVVI_MIN_CONTINUOUS_CURRENT); // tested in EUT
                    HVVIPRIClampMax->SetCache (i, HVVI_MAX_CONTINUOUS_CURRENT); // tested in EUT

                    HVVI_PR_FORCEV_SETUP::SetIRange(slot, channel, i, HVVI_DEFAULT_IRANGE);
                    hvvi->SetMeasure (slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);

                    HVVIPRConfigMode->SetCache(i, VI_CONFIG_CONTINUOUS);        // tested in EUT
                    HVVIPRAccuracy->SetCache(i, VI_ACCURACY_HIGH);              // tested in EUT
                    HVVIPRMeasureFilterType->SetCache(i, VI_FILTER_BYPASS);     // tested in EUT

                    HVVIPRSwitchMode->SetCache (i, VI_SWITCH_AUTO);             // tested in EUT
                    HVVIPRConnectPath->SetCache (i, UTL::VI_DISCONNECTED);      // tested in EUT
                    HVVIPRHSConnectMode->SetCache (i, VI_MODE_LOCAL);       
                    HVVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE);          // tested in EUT
                    HVVIPRGateState->SetCache (i, VI_GATE_OFF_LOZ);             // tested in EUT

                    HVVIPRMeasureTrigStatusStart->SetCache (i, CONNECT_OFF);    // tested in EUT
                    HVVIPRMeasureTrigStatusStep->SetCache (i, CONNECT_OFF);     // tested in EUT
                    HVVIPRMeasureTrigSyncRefStart->SetCache (i, "");
                    HVVIPRMeasureTrigSyncRefStep->SetCache (i, "");
                    HVVIPRMeasureTrigSyncRefLineStart->SetCache (i, -1);
                    HVVIPRMeasureTrigSyncRefLineStep->SetCache (i, -1);

                    HVVIPRVRailMax->SetCache (i, HVVI_MAX_MAX_RAIL ); 
                    HVVIPRVRailMin->SetCache (i, HVVI_MAX_MIN_RAIL ); 

                    HVVIPRVForce->SetCache (i, HVVI_DEFAULT_VOLTAGE);
                    HVVIPRVForceRange->SetCache   (i, HVVI_DEFAULT_VRANGE);
                    HVVIPRMeasureVRange->SetCache (i, HVVI_DEFAULT_VRANGE);

                    HVVIPRVClampMin->SetCache (i, HVVI_DEFAULT_VCLAMP_MIN ); 	// tested in EUT
                    HVVIPRVClampMax->SetCache (i, HVVI_DEFAULT_VCLAMP_MAX ); 	// tested in EUT

                    HVVIPRIForce->SetCache        (i, HVVI_DEFAULT_CURRENT);
                    HVVIPRIForceRange->SetCache   (i, HVVI_DEFAULT_IRANGE);
                    HVVIPRMeasureIRange->SetCache (i, HVVI_DEFAULT_IRANGE);

                    HVVIPRMeasureSamples->SetCache (i, 1);                      // tested in EUT
                    HVVIPRMeasureDelay->SetCache (i, measure_delay_min);        // tested in EUT
                    HVVIPRInvalidMeasureValue->SetCache (i, UTL_FAIL_VALUE);    // tested in EUT
                    HVVIPRMeasureType->SetCache (i, VI_MEASURE_V ); 
                    HVVIPRMeasureMode->SetCache (i, VI_MEASURE_AVERAGE);
                    HVVIPRReadMeasureAverage->SetCache (i, 0);
                    
					HVVIPRMeasureSamplesAverageCount->SetCache(i, 1);            // always 1 for hvvi

		            HVVIPRRipplePath->SetCache(i, VI_RIPPLE_DISCONNECTED);
                    HVVIPRRippleGain->SetCache(i, HVVI_RIPPLE_GAIN_MAX);
                    HVVIPRRippleMode->SetCache(i, VI_RIPPLE_NONINVERTED);
					HVVIPRBandwidthFrequency->SetCache(i, HVVI_DEFAULT_BANDWIDTH);
					HVVIPRAmmeterCompensation->SetCache(i, false);

                }

                if (is_HVVI_PHX)
                {
                    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(HVVIprMtxPRState->GetIndexer());
                    int matrixInstance = mtxIndexer.GetPinInstance(*piter);
                    int firstMatrixInstance = matrixInstance - (matrixInstance % LTXC::MAX_CHANNELS_PER_BOARD_HVVI);
                    for (int mi = firstMatrixInstance; mi < (firstMatrixInstance + LTXC::MAX_CHANNELS_PER_BOARD_HVVI); mi++)
                    {
                        HVVIprMtxPRState->SetCache(mi, NO_MATRIX_PATH); // update the cache HF, HS, LS
                    }
                }

                hvvi->ClearClampAlarms (slot);
                hvvi->ClearGateAlarms (slot);

                slotInitialized[slot] = true;
            }    
        }   

        //open all SmartMatrix relays
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::SitelessHwResource allForceRsrcs(Core::Resource("HVVI_MtxHw_HF")); // all force resources.
        Core::SitelessHwResource allSenseRsrcs(Core::Resource("HVVI_MtxHw_Sense")); // all sense resources.
        Core::SitelessHwResource nsRsrc;

        for(Core::SegmentRsrcIter segItr(allSenseRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        	reg.setResource(nsRsrc); // Point to all sense relays
            reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays first
            reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1);
        }
        for(Core::SegmentRsrcIter segItr(allForceRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            reg.setResource(nsRsrc); // Point to all force relays
            reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Open force relays

            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get();
        }
        hwc.usDelay().wait();

        for(Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            SlotToLastMeasureStarted[sItr.getSlotId()] = false;
            SlotToLastMeasureType   [sItr.getSlotId()] = HVVI_MODE_VOLTAGE;
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// end Initialize
////////////////////////////////////////////////////////////////////////////////
enum HVVI_ABUS_CONNECTION_ID
{
    HVVI_ABUS_CONNECTION_ABUS_LOCAL,
    HVVI_ABUS_CONNECTION_ABUS_REMOTE,
    HVVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,
    HVVI_ABUS_CONNECTION_ABUS_VM,
    HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,
    HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF,
    HVVI_ABUS_CONNECTION_RIPPLE,
    HVVI_ABUS_CONNECTION_RIPPLE_DIFF
};


////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HVVI_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, 
                                                              UTL_PROPERTY_READ_ONLY) 
    {
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

#if 0
void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
{
    printf ("Connect query struct: %s\n", note);
    printf ("Path: %d, Mode: %d\n");
    int s = qs.ConnectionNum.GetSize();
    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int c = 0; c < s; c++)
        {
            int s2 = qs.ConnectionPoints.GetSize(2);
            printf ("ConnectionNum[Site %d][%d] = %d\n",int(*siter), c, qs.ConnectionNum[*siter][c]);
            for (int c2 = 0; c2 < s2; c2++)
            {
                printf ("\tConnectionID[Site %d][%d][%d] = %d   ",int(*siter), c, c2,
                        qs.ConnectionID[*siter][c][c2]);
                printf ("ConnectionPoints[Site %d][%d][%d] = 0X%0X\n",int(*siter), c, c2,
                        qs.ConnectionPoints[*siter][c][c2]);
                
            }
        }
    }
}
#endif

void HVVI_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    // Validate the path. We will do the validation here since this is a
    // Read property and the Validate method is not called. 
    if (query.Path != SYS_PATH_INSTRUMENT && query.Path != SYS_PATH_RIPPLE )
    {
        std::string pinName(hvviPropertyMgr->GetCurrentPins()->GetName());
        std::string qPath(query.Path.GetText());
        COSMOS_THROW(Cosmos::RuntimeError, "Invalid connection", "Invalid connect path specified.\nPin: " + pinName + "\nPath: " + qPath);
        return;
    }
    
    // The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int      instance  = hvviIndexer->GetPinInstance( *piter );
        UINT     slot      = (*piter).GetBoardSlot();
        int      channel   = mapToHvviBoardChannel(piter);
        int      pinIndex  = (*piter).GetPinIndex();
        SITE     site = (*piter).GetSite();

        if ( query.Path == SYS_PATH_INSTRUMENT )
        {
            // Since Abus - Abus is preferred.  Abus connections listed first.
            if ((channel == 1) || (channel == 2))
            {
                switch (query.Mode)
                {
                    case SYS_VI_MODE_LOCAL:
                    {
                        query.ConnectionNum[site][pinIndex] = 3;
                        query.ConnectionPoints[site][pinIndex][0]  = (channel == 1) ? UTL_ABUS_1: UTL_ABUS_3;
                        query.ConnectionID[site][pinIndex][0]      = HVVI_ABUS_CONNECTION_ABUS_LOCAL;
                        query.ConnectionPoints[site][pinIndex][1]  = UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pinIndex][1]      = HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pinIndex][2]  = UTL_CALBUS_HF;
                        query.ConnectionID[site][pinIndex][2]      = HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        break;
                    }
                    case SYS_VI_MODE_REMOTE:
                    {
                        query.ConnectionNum[site][pinIndex] = 1;
                        query.ConnectionPoints[site][pinIndex][0]  = (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
                        query.ConnectionID[site][pinIndex][0]      = HVVI_ABUS_CONNECTION_ABUS_REMOTE;
                        break;
                    }
                    case SYS_VI_MODE_REMOTE_HIZ:
                    {
                        query.ConnectionNum[site][pinIndex] = 1;
                        query.ConnectionPoints[site][pinIndex][0]  = (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
                        query.ConnectionID[site][pinIndex][0]      = HVVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ;
                        break;
                    }
                    case SYS_VI_MODE_VM:
                    {
                        query.ConnectionNum[site][pinIndex] = 1;
                        query.ConnectionPoints[site][pinIndex][0]  = (channel == 1) ? UTL_ABUS_2: UTL_ABUS_4;
                        query.ConnectionID[site][pinIndex][0]      = HVVI_ABUS_CONNECTION_ABUS_VM;
                        break;
                    }
                    default:
                    {
                        std::string pinName(hvviPropertyMgr->GetCurrentPins()->GetName());
                        std::string qMode(query.Mode.GetText());
                        COSMOS_THROW(Cosmos::RuntimeError, "Invalid connection", "Invalid connect mode specified.\nPin: " + pinName + "\nMode: " + qMode);
                    }
                }
            }        
            // Channels other than 1 or 2 can only use cal bus and support only local
            else 
            {
                switch (query.Mode)
                {
                    case SYS_VI_MODE_LOCAL:
                    {
                        query.ConnectionNum[site][pinIndex] = 2;
                        query.ConnectionPoints[site][pinIndex][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pinIndex][0]     = HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pinIndex][1] = UTL_CALBUS_HF;
                        query.ConnectionID[site][pinIndex][1]     = HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        break;
                    } 
                    default:
                    {
                        std::string pinName(hvviPropertyMgr->GetCurrentPins()->GetName());
                        std::string qMode(query.Mode.GetText());
                        COSMOS_THROW(Cosmos::RuntimeError, "Invalid connection", "Invalid connect mode; only valid in channels 1 and 2.\nPin: " + pinName + "\nMode: " + qMode);
                    }
                }
            }        
        }
        else  // query.Path = SYS_PATH_RIPPLE  (Validated above)
        {
            switch (query.Mode)
            {
                case SYS_VI_MODE_SE:
                {
                    query.ConnectionNum[site][pinIndex] = 1;
                    query.ConnectionPoints[site][pinIndex][0] = UTL_ABUS_3;
                    query.ConnectionID[site][pinIndex][0]     = HVVI_ABUS_CONNECTION_RIPPLE;
                    break;
                }
                case SYS_VI_MODE_DIFF:
                {
                    query.ConnectionNum[site][pinIndex] = 1;
                    query.ConnectionPoints[site][pinIndex][0] = UTL_ABUS_3 | UTL_ABUS_4;
                    query.ConnectionID[site][pinIndex][0]     = HVVI_ABUS_CONNECTION_RIPPLE_DIFF;
                    break;
                }
                default:
                {
                    std::string pinName(hvviPropertyMgr->GetCurrentPins()->GetName());
                    std::string qMode(query.Mode.GetText());
                    COSMOS_THROW(Cosmos::RuntimeError, "Invalid ripple mode", "Invalid ripple mode; only SYS_VI_MODE_SE and SYS_VI_MODE_DIFF.\nPin: " + pinName + "\nMode: " + qMode);
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    HVVI_PR_ABUS_CONNECT_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (
            VI_PR_ABUS_CONNECT_SETUP,
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)) 
    {
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};


void HVVI_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    double settlingTime = 0;
    int numPins = pins.GetNumPins();
    switch (setup.Task)
    {
        case UTL_ABUS_CONNECT_TASK:
        {
            utl_IPinMLIter  		piter;
            utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance = hvviIndexer->GetPinInstance( *piter );
                UINT slot     = (*piter).GetBoardSlot();
                int  channel  = mapToHvviBoardChannel(piter);
                    
                // Convert the switch mode:    
                HVVI_SWITCH_MODE legacySwitchMode;
                UTL::VI_SWITCH_MODE switchMode = HVVIPRSwitchMode->GetCache(instance);

                legacySwitchMode = (switchMode == VI_SWITCH_HOT) ? HVVI_HOT_SWITCH : HVVI_GATE_SWITCH;
                    
                // Call the legacy to connect and update the cache:
                switch (*iditer)
                {
                    case HVVI_ABUS_CONNECTION_ABUS_LOCAL:
                    {
                        hvvi->Connect (slot, channel, HVVI_LOCAL, legacySwitchMode);
                        HVVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_ABUS_REMOTE:
                    {
                        hvvi->Connect (slot, channel, HVVI_REMOTE, legacySwitchMode);
                        HVVIPRHSConnectMode->SetCache (instance, VI_MODE_REMOTE);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_ABUS_VM:
                    {
                        hvvi->Connect (slot, channel, HVVI_VM, legacySwitchMode);
                        HVVIPRHSConnectMode->SetCache (instance, VI_MODE_VM);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                    {
                        // Switch DZ to local and connect to CALLF path:
                        hvvi->ConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
                        
                        // Set the cache for all channels in that slot, because the
                        // feature is per slot:
						int lastInstance = (instance | 0x7) + 1;
                        for (int idx = (instance & 0xfff8) + 1; idx <= lastInstance; idx++)
						{
                            HVVIPRLSConnectMode->SetCache (idx, VI_MODE_LOCAL); 
						}

                        // Connect to CAL HF path:
                        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
               			PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // close KB3: BHF, KB4: BHL

                        // Accumulate the settling time:
                        getConnectSettlingTime ( HVVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settlingTime);
                        HVVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                    {
                        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
               			PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, false, false, false); // close KB3: BHF
                        HVVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_RIPPLE:
                    {
                        UTL::VI_RIPPLE_MODE const rippleMode(HVVIPRRippleMode->GetCache(instance));
                        double const rippleGain(HVVIPRRippleGain->GetCache(instance));

                        HVVI_MODULATION mode = HVVI_MOD_10V_NORMAL;
                        HVVI_MODULATION_SOURCE_INCOMPLETE source = HVVI_MOD_ABUS3;

                        if ( fabs(rippleGain -  5.0) <= 1.0e-3 )
                        {
                            if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_10V_NORMAL;
                            else
                                mode = HVVI_MOD_10V_INVERTED;
                        }
                        else if (fabs(rippleGain -  50.0) <= 1.0e-3 )
                        {
                            if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_100V_NORMAL;
                            else
                                mode = HVVI_MOD_100V_INVERTED;
                        }
                        hvvi->ConnectModulationIncomplete (slot, channel, source, mode);
                        HVVIPRRipplePath->SetCache (instance, VI_RIPPLE_TO_ABUS );
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_RIPPLE_DIFF:
                    {
                        UTL::VI_RIPPLE_MODE const rippleMode(HVVIPRRippleMode->GetCache(instance));
                        double const rippleGain(HVVIPRRippleGain->GetCache(instance));

                        HVVI_MODULATION mode = HVVI_MOD_10V_NORMAL;
                        HVVI_MODULATION_SOURCE source = HVVI_MODULATION_ABUS;

                        if ( fabs(rippleGain -  5.0) <= 1.0e-3 )
                        {
                            if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_10V_NORMAL;
                            else
                                mode = HVVI_MOD_10V_INVERTED;
                        }
                        else if (fabs(rippleGain -  50.0) <= 1.0e-3 )
                        {
                            if (rippleMode == VI_RIPPLE_NONINVERTED)
                                mode = HVVI_MOD_100V_NORMAL;
                            else
                                mode = HVVI_MOD_100V_INVERTED;
                        }
                        hvvi->ConnectModulation (slot, channel, source, mode);
                        HVVIPRRipplePath->SetCache (instance, VI_RIPPLE_TO_ABUS_DIFF );
                        break;
                    }
                }
					
                // Update more cache:
                HVVIPRConnectPath->SetCache (instance, VI_TO_ABUS);

                // Accumulate the settling time:
                getConnectSettlingTime (HVVI_CONNECTION_ABUS, CONNECT_ON, settlingTime);
            }
        }   
        break;    

        case UTL_ABUS_DISCONNECT_TASK:
	{
            // Call the disconnect property:
            VIConnectPathM1D pathM1D (numPins, UTL::VI_DISCONNECTED);
            VIConnectModeM1D modeM1D (numPins, VI_MODE_LOCAL);
            hvviPropertyMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

            // Disconnect from cal bus and switch the DZ if necessary:
            utl_IPinMLIter 			piter;
            utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int		instance = hvviIndexer->GetPinInstance( *piter );
                UINT 	slot   	 = (*piter).GetBoardSlot();
                int 	channel	 = mapToHvviBoardChannel(piter);
		
                // Convert the switch mode:    
                HVVI_SWITCH_MODE	legacySwitchMode;
                UTL::VI_SWITCH_MODE     switchMode = HVVIPRSwitchMode->GetCache(instance);

                switch (*iditer)
                {
                    case HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                    {
                        // Switch DZ to remote:
                        hvvi->ConnectLocalGroundSense (slot, HVVI_RELAY_OPEN); 
                        
                        // Set the cache for all channels in that slot, because the
                        // feature is per slot:
						int lastInstance = (instance | 0xf) + 1;
                        for (int i = (instance & 0xfff8); i < lastInstance; i++)
                            HVVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE); 

                        // Accumulate the settling time:
                        getConnectSettlingTime (HVVI_CONNECTION_FORCE_SENSE, CONNECT_OFF, settlingTime);
                            
                        // Disconnect the CAL HF path. The HSmode and path cache were
                        // updated by the disconnect property above.
                        hvvi->SetRelays (slot, channel, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
               			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // open all Cal bus relays
			
                        // Accumulate the settling time:
                        getConnectSettlingTime (HVVI_CONNECTION_ABUS, CONNECT_OFF, settlingTime);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                    {
                        // Disconnect for CAL HF. The HSmode and path cache were
                        // updated by the disconnect property above.
                        hvvi->SetRelays (slot, channel, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
               			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // open all Cal bus relays

                        // Accumulate the settling time:
                        getConnectSettlingTime (HVVI_CONNECTION_ABUS, CONNECT_OFF, settlingTime);
                        break;
                    }
                    case HVVI_ABUS_CONNECTION_ABUS_LOCAL:
                    case HVVI_ABUS_CONNECTION_ABUS_REMOTE:
                    case HVVI_ABUS_CONNECTION_ABUS_VM:
                        hvvi->Connect (slot, channel, HVVI_DISCONNECTED, legacySwitchMode);
                        break;
                    case HVVI_ABUS_CONNECTION_RIPPLE:
                    case HVVI_ABUS_CONNECTION_RIPPLE_DIFF:
                    {
                        hvvi->DisconnectModulation(slot, channel);
                        HVVIPRRipplePath->SetCache (instance, VI_RIPPLE_DISCONNECTED );

                        // Accumulate the settling time:
                        //getConnectSettlingTime (HVVI_CONNECTION_ABUS, CONNECT_OFF settlingTime);  
                        break;
                    }
                }
                HVVIPRRippleGain->SetCache(instance, HVVI_RIPPLE_GAIN_MAX);
            }
            break;    
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			    "Unsupported ABUS connect task", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    // Queue a settling delay:
    if (settlingTime != 0.0)
        delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}

////////////////////////////////////////////////////////////////////////////////
// begin wait
////////////////////////////////////////////////////////////////////////////////

class HVVI_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    HVVI_PR_WAIT_FOR_CHARGE (int maxResources):
        UTL_PROPERTY_BOOL_PM1D (
            VI_PR_WAIT_FOR_CHARGE, 
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE),
            maxResources,
            false,
            *hvviIndexer)
    {
    }

    bool waitForPulseReady(
        UINT slot,
        UINT channel,
        double const & timeout, // in seconds
        Timer const & timer)
    {
        // timeout is in seconds but stepDelay is in micro seconds
        int stepDelay((int) ((timeout / 1000) * 1e6)); // divide timeout into small steps
        if (stepDelay < MIN_STEP_DELAY)
            stepDelay = MIN_STEP_DELAY;
        if (stepDelay > MAX_STEP_DELAY)
            stepDelay = MAX_STEP_DELAY;
        bool done(false);
        bool busyStatus(false);
        bool timeoutStatus(false);
        bool isReady(false);
        Cosmos::MicroSecDelay::wait(MIN_STEP_DELAY);
        while (!done) {
            hvvi->IsPulseReady(slot, channel, isReady);
            if (isReady) {
                //double const elapsedTime(timer.elapseTime());
                // true if elapsed time is longer than timeout
                //timeoutStatus = (elapsedTime > timeout);
                timeoutStatus = false;
                done = true;
            } else {
                if (!isSim()) {
                    Cosmos::MicroSecDelay::wait(stepDelay);
                    double const elapsedTime(timer.elapseTime());
                    // true if elapsed time is longer than timeout
                    done = (elapsedTime > timeout);
                    if (done) {
                        hvvi->IsPulseReady(slot, channel, isReady);
                        timeoutStatus = isReady ? false : true;
                    }
                } else {
                    timeoutStatus = false;
                    done = true;
                }
            }
        }
        return timeoutStatus;
    }

    void Read (const utl_IPinML& pins, BoolM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);
        double const timeout(HVVIPRTimeout->GetCache());
        Timer timer;
        timer.startTimer(); // reset to current time
        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT channel  = (*piter).GetBoardChannel();
            UINT slot     = (*piter).GetBoardSlot();
            (*viter) = waitForPulseReady(slot, channel, timeout, timer);
        }
    }
};


class HVVI_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    HVVI_PR_WAIT (int maxResources):
        UTL_PROPERTY_BOOL_PM1D (
            VI_PR_WAIT, 
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 
            maxResources,
            false,
            *hvviIndexer)
    {
    }

    void Read (const utl_IPinML& pins, BoolM1D& value) 
    {
        // We will be getting the slot status here:
        int slotStatus [OEM_TOTAL_SLOTS][MAX_CHANNELS_PER_BOARD_HVVI + 1];
		// -1 means not waited yet

        memset(slotStatus, char(-1), sizeof(slotStatus));

        double timeout = HVVIPRTimeout->GetCache();   

        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot       = (*piter).GetBoardSlot();
            UINT chan       = (*piter).GetBoardChannel();
            int  instance   = hvviIndexer->GetPinInstance( *piter );
            UINT samples    = HVVIPRMeasureSamples->GetCache(instance);
			VIMeasureTypeS mType = HVVIPRMeasureType->GetCache( instance );
			if ( is_HVVI_PHX && ((mType == VI_MEASURE_V) || (mType == VI_MEASURE_I)))
            {
				if (slotStatus [slot][chan] < 0)
				{
					slotStatus[slot][chan] = hvvi->WaitForFifoCount (slot, chan, samples, timeout);
				}
				*viter = (slotStatus[slot][chan] == STISTATUS_ERROR);
			}
			else
			{
				if (slotStatus [slot][0] < 0)
				{
					slotStatus[slot][0] = hvvi->WaitForFifoCount (slot, samples, timeout);
				}
				*viter = (slotStatus[slot][0] == STISTATUS_ERROR);
			}
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// end wait
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Driver class Methods
////////////////////////////////////////////////////////////////////////////////
// Constructor
HVVI_DRIVER::HVVI_DRIVER() 
    : UTL_DRIVER( "hvvi", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    HWTypeHVVI = RegisterHardwareType("HVVI");
    // HWTypeHVVIMTX = RegisterHardwareType("HVVIMTX");
}


// BoardIDs  - sets flag to 'unload' driver if "HVVI" board does not exist
void HVVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  // clear board list
  HvviBoardList.clear();

  OkayToUnload = true;
  for (short i = 0 ; i < crate_board_info.size() ; i++)
	  if (crate_board_info[i].id == 259 || crate_board_info[i].id == 1565)
    {
            OkayToUnload = false;
      
      // add board structure to return list
      HvviBoardList.push_back(crate_board_info[i]);
    }

  //OkayToUnload = true;
  //UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "HVVI");
}

// Driver Initialization
void HVVI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
	int maxResources(0);

    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {           
#if 0
        HVVIResourceDescriptor = new UTL_RESOURCE_DESCRIPTOR("HVVI", 8, 1, 1, EVc_AnalogPin, PINTYPE_POWER_PIN );
#endif
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = HWTypeHVVI;
        boardInfo.BoardName    = "HVVI";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;

		// determine tester type
		//  only really valid for utlrt process where inventory is done after UTLDriverManager::bootTP()
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		if (!testerType.compare("PHX")) { // PHX tester
			Core::Resource hvvixRsrcs("PHX_HVVI");
			if (hvvixRsrcs.any())
				hvvix_indexer.SetTypeInfo(hvvixRsrcs.getInstrTypeInfo());
			hvviIndexer = &hvvix_indexer;

			maxResources = MAX_RESOURCES_PHX;
			resources_per_channel = MAX_RESOURCES_PER_CHANNEL_HVVI_PHX;
			resources_per_board = LTXC::MAX_CHANNELS_PER_BOARD_HVVI * MAX_RESOURCES_PER_CHANNEL_HVVI_PHX;
			measure_delay_min = HVVI_MEASURE_DELAY_MIN;
			hvvi_min_voltage = HVVI_MIN_VOLTAGE_PHX;
			hvvi_vclamp_min = HVVI_VCLAMP_MIN_PHX;
			is_HVVI_PHX = true;

			std::vector< std::string > hvviSuffixes;
			hvviSuffixes.push_back( "A_HF" );
			hvviSuffixes.push_back( "B_HF" );
			hvviSuffixes.push_back( "C_HF" );
			hvviSuffixes.push_back( "D_HF" );
			hvviSuffixes.push_back( "AltA_HF" );
			hvviSuffixes.push_back( "AltB_HF" );

			HVVIResourceDescriptor = new UTL_RESOURCE_DESCRIPTOR(  LTXC::UTL_HWTYPE_HVVI, LTXC::MAX_CHANNELS_PER_BOARD_HVVI,
																		 hvviSuffixes.size(), 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN );
			boardInfo.PartNumber   = "979-1565";  // Always use FRU part# seen by customer.
			HVVIResourceDescriptor->AddHardwareType( HWTypeHVVI, boardInfo );
			boardInfo.PartNumber   = "974-1565";  // Include base board.
			HVVIResourceDescriptor->AddHardwareType( HWTypeHVVI, boardInfo );

			std::vector< std::string > hvviPrefixes;
			hvviPrefixes.push_back( "VI" );
			HVVIResourceDescriptor->SetPrefixes( hvviPrefixes );
			HVVIResourceDescriptor->SetSuffixes( hvviSuffixes );

			// HVVIResourceDescriptor->AddHardwareType(HWType_HVVIMTX, "hvvi");
			RegisterResource( HVVIResourceDescriptor );
		}
		else { // legacy tester or in utlinv, use the Xseries as the default value.
			maxResources = MAX_RESOURCES_XS;
			resources_per_channel = 1;
			resources_per_board = MAX_RESOURCES_PER_BOARD_HVVI;
			measure_delay_min = HVVI_MEASURE_DELAY_MIN_CENTRAL;
			hvvi_min_voltage = HVVI_MIN_VOLTAGE;
			hvvi_vclamp_min = HVVI_VCLAMP_MIN;
			HVVIResourceDescriptor = new UTL_RESOURCE_DESCRIPTOR(  LTXC::UTL_HWTYPE_HVVI, LTXC::MAX_CHANNELS_PER_BOARD_HVVI, 1,1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN );
			boardInfo.PartNumber   = "974-0259";
			HVVIResourceDescriptor->AddHardwareType( HWTypeHVVI, boardInfo );

			std::vector< std::string > hvviPrefixes;
			hvviPrefixes.push_back( "VI" );
			HVVIResourceDescriptor->SetPrefixes( hvviPrefixes );
			is_HVVI_PHX = false;

			// HVVIResourceDescriptor->AddHardwareType(HWType_HVVIMTX, "hvvi");
			RegisterResource( HVVIResourceDescriptor );
		}	
    }

    // clear usage map (used in ganging)
    memset(UsageMap, char(-1), sizeof(UsageMap));

	// Threading disabled for any HVVI setup since this is used with the Data-Sequencer in many cases.
	//  The DataSequencer currently is not thread-safe.  SPR157524 and SPR157511 are triggered when threading is enabled.
    //  Disable threading: UTL_PROPERTY_DESCRIPTION HVVI_PROPERTY_THREAD_SAFE = is_HVVI_PHX ? UTL_PROPERTY_THREAD_SAFE : (UTL_PROPERTY_DESCRIPTION)0;
	UTL_PROPERTY_DESCRIPTION HVVI_PROPERTY_THREAD_SAFE = (UTL_PROPERTY_DESCRIPTION)0;
    UTL_PROPERTY_DESCRIPTION HVVI_READ_THREAD_SAFE = is_HVVI_PHX ? UTL_PROPERTY_THREAD_SAFE : (UTL_PROPERTY_DESCRIPTION)0;
    //	HVVI_READ_THREAD_SAFE = (UTL_PROPERTY_DESCRIPTION)0;

    HVVIprMtxPRState = 0;

    // Config
    RegisterProperty (HVVIPRConfigV       = new HVVI_PR_CONFIG_V(maxResources));
    RegisterProperty (HVVIPRConfigI       = new HVVI_PR_CONFIG_I(maxResources));
    RegisterProperty (HVVIPRConfigMode    = new HVVI_PR_CONFIG_MODE(maxResources));
    RegisterProperty (                      new HVVI_PR_CONFIG_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | HVVI_PROPERTY_THREAD_SAFE)));

    // Connect
    RegisterProperty (HVVIPRSwitchMode                  = new HVVI_PR_SWITCH_MODE(maxResources));
    RegisterProperty (HVVIPRConnectPath                 = new HVVI_PR_CONNECT_PATH(maxResources));
    RegisterProperty (HVVIPRHSConnectMode               = new HVVI_PR_HS_CONNECT_MODE(maxResources));
    RegisterProperty (HVVIPRLSConnectMode               = new HVVI_PR_LS_CONNECT_MODE(maxResources));
    RegisterProperty (HVVIPRGateState                   = new HVVI_PR_GATE_STATE(maxResources));
    RegisterProperty (                                    new HVVI_PR_CONNECT_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | HVVI_PROPERTY_THREAD_SAFE), maxResources));

    // Trigger
    RegisterProperty (HVVIPRMeasureTrigStatusStart      = new HVVI_PR_MEASURE_TRIGGER_STATUS_START(maxResources));
    RegisterProperty (HVVIPRMeasureTrigStatusStep       = new HVVI_PR_MEASURE_TRIGGER_STATUS_STEP(maxResources));
    RegisterProperty (HVVIPRMeasureTrigSyncRefStart     = new HVVI_PR_MEASURE_TRIGGER_SYNCREF_START(maxResources));
    RegisterProperty (HVVIPRMeasureTrigSyncRefStep      = new HVVI_PR_MEASURE_TRIGGER_SYNCREF_STEP(maxResources));
    RegisterProperty (HVVIPRMeasureTrigSyncRefLineStart = new HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START(maxResources));
    RegisterProperty (HVVIPRMeasureTrigSyncRefLineStep  = new HVVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP(maxResources));
    RegisterProperty (                                    new HVVI_PR_TRIGGER_CONNECT());

    // Compensation
    RegisterProperty(                                     new HVVI_PR_DEFAULT_BANDWIDTH() ); 
    RegisterProperty( HVVIPRBandwidthFrequency          = new HVVI_PR_BANDWIDTH_FREQUENCY(maxResources));
    RegisterProperty( HVVIPRAmmeterCompensation         = new HVVI_PR_AMMETER_COMPENSATION(maxResources));

    // Ripple
    RegisterProperty( HVVIPRRipplePath  = new HVVI_PR_RIPPLE_CONNECT_PATH (VI_PR_RIPPLE_CONNECT_PATH,UTL_PROPERTY_CACHE_ONLY, maxResources));
    RegisterProperty ( HVVIPRRippleMode = new HVVI_PR_RIPPLE_MODE         (VI_PR_RIPPLE_MODE,        UTL_PROPERTY_CACHE_ONLY, maxResources));
    RegisterProperty ( HVVIPRRippleGain = new HVVI_PR_RIPPLE_GAIN         (VI_PR_RIPPLE_GAIN,        UTL_PROPERTY_WRITE_ONLY, maxResources));
    RegisterProperty (new HVVI_PR_CONNECT_RIPPLE_SETUP (VI_PR_CONNECT_RIPPLE_SETUP, UTL_PROPERTY_WRITE_ONLY));


    // Force                                             
    RegisterProperty (HVVIPRVForce                      = new HVVI_PR_VFORCE(maxResources)                            );
    RegisterProperty (HVVIPRVForceRange                 = new HVVI_PR_VFORCE_RANGE(maxResources)                      );
    RegisterProperty (HVVIPRMeasureVRange               = new HVVI_PR_MEASURE_VRANGE(maxResources)                    );
    RegisterProperty (HVVIPRMeasureIRange               = new HVVI_PR_MEASURE_IRANGE(maxResources)                    );
    RegisterProperty (HVVIPRVClampMin                   = new HVVI_PR_VCLAMP( VI_PR_VCLAMP_MIN,     HVVI_DEFAULT_VCLAMP_MIN, maxResources ));
    RegisterProperty (HVVIPRVClampMax                   = new HVVI_PR_VCLAMP( VI_PR_VCLAMP_MAX,     HVVI_DEFAULT_VCLAMP_MAX, maxResources ));
    RegisterProperty (HVVIPRIForce                      = new HVVI_PR_IFORCE(HVVI_DEFAULT_CURRENT, maxResources)                           );
    RegisterProperty (HVVIPRIForceRange                 = new HVVI_PR_IRANGE( VI_PR_IFORCE_RANGE,   HVVI_DEFAULT_IRANGE, maxResources ));
    RegisterProperty (HVVIPRIClampMin                   = new HVVI_PR_ICLAMP_MIN(maxResources)                         );
    RegisterProperty (HVVIPRIClampMax                   = new HVVI_PR_ICLAMP_MAX(maxResources)                         );
    RegisterProperty (HVVIPRForceType                   = new HVVI_PR_FORCE_TYPE(maxResources)                         );
    RegisterProperty (new HVVI_PR_FORCEV_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | HVVI_PROPERTY_THREAD_SAFE)));
    RegisterProperty (new HVVI_PR_FORCEI_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | HVVI_PROPERTY_THREAD_SAFE)));

    // Measure
    RegisterProperty (HVVIPRInvalidMeasureValue         = new HVVI_PR_INVALID_MEASURE_VALUE(maxResources));
    RegisterProperty (HVVIPRMeasureType                 = new HVVI_PR_MEASURE_TYPE(maxResources)     );
    RegisterProperty (HVVIPRMeasureMode                 = new HVVI_PR_MEASURE_MODE(maxResources)     );
    RegisterProperty (HVVIPRMeasureSamples              = new HVVI_PR_MEASURE_SAMPLES(maxResources)  );
    RegisterProperty (HVVIPRMeasureDelay                = new HVVI_PR_MEASURE_DELAY(maxResources)    );
    RegisterProperty (HVVIPRMeasureSamplesAverageCount  = new HVVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT(maxResources));
    RegisterProperty (HVVIPRMeasureFilterType           = new HVVI_PR_MEASURE_FILTER_TYPE(maxResources));
    RegisterProperty (HVVIPRMeasureFilterFreq           = new HVVI_PR_MEASURE_FILTER_FREQUENCY(maxResources));
    RegisterProperty (HVVIPRMeasureMethod               = new HVVI_PR_MEASURE_METHOD()               );  
    RegisterProperty (                                    new HVVI_PR_MEASURE_SETUP ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | HVVI_PROPERTY_THREAD_SAFE)));
    RegisterProperty (                                    new HVVI_PR_MEASURE_INITIALIZE ()          );
    RegisterProperty (                                    new HVVI_PR_MEASURE_CLEAR ()               );
    RegisterProperty (                                    new HVVI_PR_READ_MEASURE_COUNT (maxResources));
    RegisterProperty (HVVIPRReadMeasureAverage          = new HVVI_PR_READ_MEASURE_AVERAGE ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | HVVI_READ_THREAD_SAFE), maxResources));
    RegisterProperty (                                    new HVVI_PR_READ_MEASURE_SAMPLES ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | HVVI_READ_THREAD_SAFE)));

    // Rail
    RegisterProperty (HVVIPRVRailMax                    = new HVVI_PR_VRAIL_MAX(maxResources));
    RegisterProperty (HVVIPRVRailMin                    = new HVVI_PR_VRAIL_MIN(maxResources));
    RegisterProperty (                                    new HVVI_PR_RAILSV_SETUP());

    // Misc
    RegisterProperty (HVVIPRTimeout                     = new HVVI_PR_TIMEOUT()             ); 
    RegisterProperty (HVVIPRAccuracy                    = new HVVI_PR_ACCURACY(maxResources));
    RegisterProperty (                                    new HVVI_PR_ALARM_STATUS(maxResources));
    RegisterProperty (                                    new HVVI_PR_DUTY_CYCLE_CREDIT(maxResources));
    RegisterProperty (                                    new HVVI_PR_WAIT_FOR_CHARGE(maxResources));
    RegisterProperty (                                    new HVVI_PR_WAIT(maxResources)    );
    RegisterProperty (                                    new HVVI_PR_INITIALIZE()          );
                                                                                              
    RegisterProperty (                                    new HVVI_PR_ABUS_CONNECT_QUERY()  );
    RegisterProperty (                                    new HVVI_PR_ABUS_CONNECT_SETUP()  );

    // Transient Detect
    RegisterProperty (HVVIPRTransientDetectEnable		= new HVVI_PR_TRANSIENTDETECT_ENABLE(maxResources));
    RegisterProperty (HVVIPRTransientDetectType			= new HVVI_PR_TRANSIENTDETECT_TYPE(maxResources));
    RegisterProperty (HVVIPRTransientDetectMode			= new HVVI_PR_TRANSIENTDETECT_MODE(maxResources));
    RegisterProperty (HVVIPRTransientDetectHiLim        = new HVVI_PR_TRANSIENTDETECT_HILIM(maxResources));
    RegisterProperty (HVVIPRTransientDetectLoLim        = new HVVI_PR_TRANSIENTDETECT_LOLIM(maxResources));
    RegisterProperty (new HVVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT(maxResources));
    RegisterProperty (new HVVI_PR_TRANSIENTDETECT_CURRENT_LIMIT(maxResources));
	RegisterProperty (new HVVI_PR_TRANSIENTDETECT_SETUP());

    // to support pkgTools, etc..
    RegisterProperty (new VI_LEVELS_INTERPRETER         (this, HWTypeHVVI));
    RegisterProperty (new VI_PIN_TYPE_INTERPRETER	(this, HWTypeHVVI));
    RegisterProperty (new VI_MCL_EXECUTIVE 		(this, HWTypeHVVI));

    HVVI_MATRIX_PR_STATE *HVVIprMtxPRState(getPrMtxState());

    // get pointer to hvvi legacy driver
    hvvi = (StiHvvi *)GetIDriverPointer(TH_SLOT_HVVI);

    // get point to the delay mananger
    delayMgr = ::HVVIDriver->GetDelayManager();
    
    // get pointer to the property manager
    hvviPropertyMgr = ::HVVIDriver->GetPropertyManager();

	// Register the GDT:
    RegisterGDTInstrument (new HVVI_GDT_Instrument(HWTypeHVVI));
    // RegisterGDTInstrument (new HVVI_GDT_Instrument(HWType_HVVIMTX));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HVVI_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HVVI_DRIVER::InitializeEntirePropertyCache ()
{
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HVVI_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Events processing:
void HVVI_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch ( driver_event )
    {
        
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
        case UTL_DRIVER_EVENT_POWER_CYCLED:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            InitializeEntirePropertyCache ();
            hvvi->AllBoardInit();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: 
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;  

            // Background checking of Transient Detect alarms in automatic mode:
            //==================================================================
    	case UTL_DRIVER_EVENT_TRANSIENT_DETECT:

    		// if there are installed instruments
    		if ((is_HVVI_PHX) && HVVIResourceDescriptor != NULL && !HVVIResourceDescriptor->GetInstalledSlots().empty())
    		{
    			int instance = 0;
    			int slot, channel;
    	    	HVVI_TRANSIENT_ALARM_STATE transient_state;

    			for(auto sItr(HVVIResourceDescriptor->GetInstalledSlots().begin()); !sItr.atEnd(); ++sItr) 
    			{
    				slot = *sItr;
        			for (channel = 1; channel <= LTXC::MAX_CHANNELS_PER_BOARD_HVVI; ++channel, ++instance)
        			{
        				// if Transient Detect enabled
        				if (HVVIPRTransientDetectEnable->GetCache(instance) == true)
						{
        					// read Transient Detect alarms from instrument
        		            transient_state = hvvi->TransientDetectAlarms(slot, channel);

        					// if has alarms
        					if (transient_state != HVVI_TRANSIENT_ALARM_NONE)
        					{
        						hvvi->ClearTransientDetectAlarms(slot, channel); // clear alarms in instrument

        		        	    // print message of Transient Detect alarms
        		        	    FlowNode activeFlowNode = RunTime.GetActiveFlowNode();
        		        	    UTL::TestGroup activeTest = RunTime.GetActiveTest();

        		        	    StringS FlowNodeName = activeFlowNode.GetName();
        		        	    StringS TestGroupName = activeTest.GetName();
        		        	    StringS TestBlockName = RunTime.GetActiveTestBlockName();
        		        	    const char *pin_name = HVVIResourceDescriptor->GetResourceNameFromInstance(instance * MAX_RESOURCES_PER_CHANNEL_HVVI_PHX);

        		        	    std::cout << "*** Transient Detect Alarm in HPVIx ***  Flow Node: " << FlowNodeName << " , Test Group: " << TestGroupName;
        		        	    std::cout << " , Test Block: " << TestBlockName << " >>> Pin: " << pin_name << "  ";
        		        	    if (transient_state == HVVI_TRANSIENT_ALARM_BOTH)
        		        	    	std::cout << "Both alarm bits set\n";
        		        	    else if (transient_state == HVVI_ALARM_TRANSIENT_HIGHLIMIT)
        		        	    	std::cout << "High alarm bit set\n";
        		        	    else
        		        	    	std::cout << "Low alarm bit set\n";
        					}
						}
        			}
    			}
    		}
            break;

        case UTL_DRIVER_EVENT_END_OF_TEST:
            {
            ConnID = 0;  // Used in abus connection manager.
            }
        default:
            break;
    }
}


extern "C" UTL_DRIVER* get_hvvi_driver_instance()
{
    if ( !HVVIDriver )
        HVVIDriver = new HVVI_DRIVER();

    return HVVIDriver;
}

// GDT Initialize
//
void HVVI_GDT_Instrument::InitializeSpecific (void)
{
	// Register the panel:
	///opt/ltx/releases/arhovsep_OSPREY_149532-Aug08/working/i686_linux_2.6.9/test_logs/idrivers/config/phx_hvvi/unit_test/configPhxHvviEUT.ut-out.txt
	RegisterPanel ("hvvi", VI_GDT_PANEL_MAIN, 
    		new UTL_GDT_PANEL ("GDT_HVVI_Link", "HVVI.xml", "HVVI", GetHardwareType()));

#if 0
	// Load config mode enum
	//
	LoadEnum (VI_GDT_PR_CONFIG_MODE,			0,	"VI_CONFIG_PULSED",		VI_CONFIG_PULSED	);
	LoadEnum (VI_GDT_PR_CONFIG_MODE,			1,	"VI_CONFIG_CONTINUOUS",	VI_CONFIG_CONTINUOUS);
#endif

	//	Load switch mode enum
	//
	LoadEnum (VI_GDT_PR_SWITCH_MODE,			0, "VI_SWITCH_AUTO", 		VI_SWITCH_AUTO);
	LoadEnum (VI_GDT_PR_SWITCH_MODE,			1, "VI_SWITCH_HOT",	 		VI_SWITCH_HOT);

	// Load connect path enum
	//
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 			0,	"VI_DISCONNECTED",		VI_DISCONNECTED);
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 			1,	"VI_TO_DUT",  			VI_TO_DUT);	
	//	LoadEnum (VI_GDT_PR_CONNECT_PATH, 		2,	"VI_TO_ABUS",  			VI_TO_ABUS);

	// Load	connect mode HS enum
	//
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 		0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 		1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);
	//	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 	2,	"VI_MODE_REMOTE_HIZ",	VI_MODE_REMOTE_HIZ);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 		2,	"VI_MODE_VM",			VI_MODE_VM);

	// Load connect LS mode enums
	//
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 		0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 		1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);

	// Load gate state enum
	//
	LoadEnum (VI_GDT_PR_GATE_STATE,				0,	"VI_GATE_ON",			VI_GATE_ON);
	LoadEnum (VI_GDT_PR_GATE_STATE,				1,	"VI_GATE_OFF_LOZ",		VI_GATE_OFF_LOZ);	
	LoadEnum (VI_GDT_PR_GATE_STATE,				2,	"VI_GATE_OFF_HIZ",		VI_GATE_OFF_HIZ);	

	// Load measure trigger start state enum
	//
	LoadEnum (VI_GDT_PR_MEAS_TRIG_START_STATE,	0,	"CONNECT_ON",			CONNECT_ON);
	LoadEnum (VI_GDT_PR_MEAS_TRIG_START_STATE,	1,	"CONNECT_OFF",			CONNECT_OFF);

	// Load measure trigger step state enum
	//
	LoadEnum (VI_GDT_PR_MEAS_TRIG_STEP_STATE,	0,	"CONNECT_ON",			CONNECT_ON);
	LoadEnum (VI_GDT_PR_MEAS_TRIG_STEP_STATE,	1,	"CONNECT_OFF",			CONNECT_OFF);

	// Load force type enum
	//
	LoadEnum (VI_GDT_PR_FORCE_TYPE,				0,	"VI_FORCE_V",			VI_FORCE_V);
	LoadEnum (VI_GDT_PR_FORCE_TYPE,				1,	"VI_FORCE_I",			VI_FORCE_I);

	// Load measure types
	//
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  			0, "VI_MEASURE_V", 			VI_MEASURE_V);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  			1, "VI_MEASURE_I", 			VI_MEASURE_I);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  			2, "VI_MEASURE_VDIFF", 		VI_MEASURE_VDIFF);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  			3, "VI_MEASURE_RAIL_MAX", 	VI_MEASURE_RAIL_MAX);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  			4, "VI_MEASURE_RAIL_MIN", 	VI_MEASURE_RAIL_MIN);

	// Load measure mode enum
	//
	LoadEnum (VI_GDT_PR_MEASURE_MODE, 			0,	"VI_MEASURE_AVERAGE", 	VI_MEASURE_AVERAGE);
	LoadEnum (VI_GDT_PR_MEASURE_MODE, 			1,	"VI_MEASURE_SAMPLES",	VI_MEASURE_SAMPLES);

	// Load measure method enum
	//
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 		0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL);
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 		1,	"MEASURE_SERIAL",		MEASURE_SERIAL);

	// Load filter type enum
	//
	LoadEnum (VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS);

	// Load ripple path enum
	//
	LoadEnum (VI_GDT_PR_RIPPLE_PATH,			0,	"VI_RIPPLE_DISCONNECTED",  	VI_RIPPLE_DISCONNECTED);
	LoadEnum (VI_GDT_PR_RIPPLE_PATH,			1,	"VI_RIPPLE_TO_DUT",  		VI_RIPPLE_TO_DUT);
	LoadEnum (VI_GDT_PR_RIPPLE_PATH,			2,	"VI_RIPPLE_TO_DUT_DIFF",  	VI_RIPPLE_TO_DUT_DIFF);
	LoadEnum (VI_GDT_PR_RIPPLE_PATH,			3,	"VI_RIPPLE_TO_ABUS",  		VI_RIPPLE_TO_ABUS);
	LoadEnum (VI_GDT_PR_RIPPLE_PATH,			4,	"VI_RIPPLE_TO_ABUS_DIFF",  	VI_RIPPLE_TO_ABUS_DIFF);

	//	Transient Detect Type Enums
	//
	LoadEnum( VI_GDT_PR_TRANSIENT_TYPE, 	0,	"VI_MEASURE_I",  		VI_MEASURE_I );			//	0 : Current
	LoadEnum( VI_GDT_PR_TRANSIENT_TYPE, 	1,	"VI_MEASURE_V",			VI_MEASURE_V );			//	1 : Voltage

	//	Transient Detect Mode Enums
	//
	LoadEnum( VI_GDT_PR_TRANSIENT_MODE, 	0,	"VI_TRANSIENT_TRIP_HIGH",  		VI_TRANSIENT_TRIP_HIGH );	//	0 : High Limit
	LoadEnum( VI_GDT_PR_TRANSIENT_MODE, 	1,	"VI_TRANSIENT_TRIP_LOW",		VI_TRANSIENT_TRIP_LOW );	//	1 : Low Limit
	LoadEnum( VI_GDT_PR_TRANSIENT_MODE, 	2,	"VI_TRANSIENT_TRIP_BOTH",		VI_TRANSIENT_TRIP_BOTH );	//	2 : Both Limits
	LoadEnum( VI_GDT_PR_TRANSIENT_MODE, 	3,	"VI_TRANSIENT_TRIP_NONE",		VI_TRANSIENT_TRIP_NONE );	//	3 : None

#if 0
	// Load ripple mode enum
	//
	LoadEnum (VI_GDT_PR_RIPPLE_MODE,			0,	"VI_RIPPLE_NONINVERTED",  	VI_RIPPLE_NONINVERTED);
	LoadEnum (VI_GDT_PR_RIPPLE_MODE,			1,	"VI_RIPPLE_INVERTED",  		VI_RIPPLE_INVERTED);
#endif

}

