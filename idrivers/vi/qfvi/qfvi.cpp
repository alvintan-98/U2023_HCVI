 ////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012
// Davit Baghdasaryan, Levon Babayan
// QFVI driver.
////////////////////////////////////////////////////////////////////////////////
#include "XDB/Phoenix/derived/registers/QFVI.h" // Must be defined before legacy QFVI due to #define usage in registers definitions.

#include "Qfvi/Qfvi.h"

#include "InitTester.h"
#undef min
#undef max
#include "UnisonDriver.h"
#include "qfvi.h"
#include <cmath>
#include "UTLLevelsDriverSupport.h"
#include "UTLConnectionManager.h"
#include "values.h"
#include "qfviCompensationMap.h"
#include "config/xseries_qfvi/QFVIGlobals.h"
#include "target_name.h"
// idrivers/support_lib
// lc-comp/core/testerbus
#include "manager/TesterBusIf.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "PhxXAdapterUtils.h"
#include "matrix/qfvi_mtx/qfvi_mtx.h"
#include "cosmlib/numeric/EngValue.h"                       // for SecondValue

using namespace LTXC;

namespace {
  QFVI_DRIVER *QFVIDriver	= NULL;
  UTL_PROPERTY_MANAGER *QFVIPropMan = NULL;
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_PROPERTY_MANAGER *matrixPropManager = NULL;
  UTL_DRIVER *mtxStateDriver = NULL;
  UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *QFVIprMtxPRState = NULL;

  int HWTypeQFVI = UTL_INVALID_HARDWARE_TYPE;
  StiQfvi *Qfvi;
#define VALID_QFVI_SAMPLE_PERIOD_MAXIMUM   983e-6  // (QFVI_SAMPLE_PERIOD_RESOLUTION * 0x7FFF)   // valid hw 15bits register
  Cosmos::Mutex g_mutex;

  int const MAX_RESOURCES_XS(MAX_BOARDS_XS * MAX_RESOURCES_PER_BOARD_QFVI_XS);
  int const MAX_RESOURCES_PER_CHANNEL_QFVI_PHX(12);
  int const MAX_RESOURCES_PHX(20/*MAX_PHYSICAL_SLOTS_PER_BUCKET*/ * MAX_CHANNELS_PER_BOARD_QFVI_PHX *
    (MAX_HIGH_RESOURCES_PER_CHANNEL_QFVI_PHX + MAX_LOW_RESOURCES_PER_CHANNEL_QFVI_PHX));

  double SET_MEASURE_DELAY(25e-6);
  double calculateMeasureSetupDelay(double samples, double samplePeriod) {
    // QFVI_SAMPLE_PERIOD_MINIMUM_R is the fpga pipeline delay. The added 5% (*1.05) could be tweaked down if needed
    return samples * samplePeriod * 1.05 + QFVI_SAMPLE_PERIOD_MINIMUM_R;
  }

    // Get IsSequenceRecording from unison (not testscape)
    bool IsSeqRecord()
    {
       return UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording();
    }

UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *getPrMtxState() 
{
    if (!QFVIprMtxPRState)
    {
        if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX")
        {
            UTL_PROPERTY_MANAGER *matrixPropManager(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME));
            UTL_DRIVER *mtxStateDriver(matrixPropManager->GetDriver(MATRIX_PR_STATE, QFVI_MTX_DRIVER::GetHardwareType()));
            QFVIprMtxPRState = dynamic_cast<UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *>(mtxStateDriver->GetProperty(MATRIX_PR_STATE));
        }
    }
    return QFVIprMtxPRState;
}

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class QFVI_GDT_Instrument: public UTL_VI_GDT_Instrument
{
public:

	QFVI_GDT_Instrument (int hw_type):
    	UTL_VI_GDT_Instrument (hw_type) {}

	void InitializeSpecific (void);
};

int 	PgidUsageMap[MAX_RESOURCES_PHX + 1]; 	// currently MAX_RESOURCES_PHX > MAX_RESOURCES_XS	- PinML
int 	InstUsageMap[MAX_RESOURCES_PHX + 1]; 	// currently MAX_RESOURCES_PHX > MAX_RESOURCES_XS	- instances
int 	UsageMap	[MAX_RESOURCES_PHX + 1]; 	// currently MAX_RESOURCES_PHX > MAX_RESOURCES_XS	- PinM

int MAX_CHANNEL_SIZE = QFVI_MAX_CHANNELS_XS;
int MAX_CHANNEL_PER_BOARD = LTXC::MAX_CHANNELS_PER_BOARD_QFVI_XS;
bool is_QFVI_PHX = false;

#define DEBUG_FLAG false

// Use this for constraints tracking:
enum EXTENDED_MODE
{
	EXTENDED_MODE_OFF,
	EXTENDED_MODE_ON
};

	// Pin/Cache indexer for the OSPREY/DiamondX QFVIx instrument.
	//  This has multiple dut connections for every instrument channel.
	//  The default UTL_Resource has 96 instances per board, which really only has 8 channels. 
    //   This object handles this mapping. 
   	class QFVIxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		QFVIxPinIndexer(const Core::InstrumentTypeInfo &tInfo): _typeInfo(tInfo) {}
		~QFVIxPinIndexer() {}

		static int ItemsPerInstr() {
			return Phoenix::QFVI_MatrixDefines::ChanSize;
		}

		int GetPinInstance(const utl_PinSRec &ps) const {
			const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
			int instance(Phoenix::QFVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
			instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr());
			return instance;
		}
		
		int GetNumInstances(int numInstances) const {
			int num(_typeInfo.getInstrumentList().size() * ItemsPerInstr());
			return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
		}
		
	private: // Disallow copies of any kind;
		QFVIxPinIndexer(const QFVIxPinIndexer&);
		QFVIxPinIndexer &operator=(const QFVIxPinIndexer&);
	};
	const UTL_PROPERTY_PINBASE_INDEXER *qfviIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());


// board list
static UTL_DRIVER::UTL_BOARD_ENTRY_LIST QFVIBoardList;

////////////////////////////////////////////////////////////////////////////////
// Settling time calculation

struct QFVI_settling_time_factors
{
	double OneOverAB, CD, EF;
};

// These arrays are addressed with the legacy VI_RANGES enum.
// The 5uA range delays were not provided by HW eng. The data here was measured
// by Todor by back to back ForceV and MeasureISamples.
// Note that for that range the Vmeas settles faster than Imeas. The Imeas
// slews because a 10nF capacitor is charged with the current limited to 5uA by
// the clamps.
QFVI_settling_time_factors QFVISmallCapSettlingAboveVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.386*(.0024*100+.7455)), (.0018*100+.7956)*9.05, 1.12*95}, 	// 100mA
    {1/(.386*(.0024*100+.7455)), (.0018*100+.7956)*9.05, 1.12*95}, 	// 50mA - not applicable - should be the same as 100mA
    {1/(.386*.865), 			 (.0035*100+.4862)*9.05, 1.06*95}, 	// 5mA
    {1/(.386*(.0093*100+.0265)), (.0083*100+.0278)*9.05, (.0024*100+.8332)*95},// 500uA
    {1/(.386*(.0023*100-.0032)), (.0024*100-.0221)*9.05,  .74*95}, 	// 50uA
    {183, 								0, 				 	 -33}   // 5uA
};

QFVI_settling_time_factors QFVISmallCapSettlingEqualOrBelowVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.386*(.0195*100-.0129)), .44*9.05, 				 1.27*95}, 	// 100mA
    {1/(.386*(.0195*100-.0129)), .44*9.05, 				 1.27*95}, 	// 50mA - not applicable - should be the same as 100mA
    {1/(.386*(.0195*100-.0129)), (.018*100-.0119)*9.05,  (.0150*100+.9036)*95},// 5mA
    {1/(.386*(.0105*100-.0035)), .44*9.05, 				 (.0011*100+1.163)*95},// 500uA
    {1/(.386*(.0028*100-.0199)), .11*9.05, 				 .675*95}, 	// 50uA
    {133, 								0, 				 	 467}   // 5uA
};

QFVI_settling_time_factors QFVILargeCapSettlingAboveVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.042*(.0004*100+.9107)), (.0043*100+.7476)*9.36, 1.0*1065+100},// 100mA - 100 fudge factor
    {1/(.042*(.0004*100+.9107)), (.0043*100+.7476)*9.36, 1.0*1065+100},// 50mA - not applicable - should be the same as 100mA
    {1/(.042*(.0004*100+.9107)), (.0043*100+.7476)*9.36, 1.0*1065+100},// 5mA - 100 fudge factor
    {1/(.042*(.0004*100+.9107)), (.0043*100+.7476)*9.36, 1.0*1065+100},// 500uA - 100 fudge factor
    {1/(.042*(.0092*100+.0107)), (.0119*100+.0211)*9.36, 1.0*1065+100},// 50uA - 100 fudge factor
    {147, 							0, 				  		     460} // 5uA
};

// The commented section came from HWeng, but is too big compared to the
// posted data for the 5mA range - 1200us. Todor replaced it with 1.2.
QFVI_settling_time_factors QFVILargeCapSettlingEqualOrBelowVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.042*(.0531*100+.1992)), .43*9.36, 				  /*(.3440*4.605+.0448)*/1.2*1065},// 100mA
    {1/(.042*(.0531*100+.1992)), .43*9.36, 				  /*(.3440*4.605+.0448)*/1.2*1065},// 50mA - not applicable - should be the same as 100mA
    {1/(.042*(.0243*100-.0221)), .43*9.36, 				  /*(.2352*4.605+.3615)*/1.2*1065},// 5mA
    {1/(.042*(.0243*100-.0221)), .43*9.36, 				  /*(.2288*4.605+.4144)*/1.2*1065},// 500uA
    {1/(.042*(.0141*100-.0227)), (.172*4.605-.2479)*9.36, /*(.3048*4.605+.0646)*/1.2*1065},// 50uA
    {146, 								0, 										  	  464} // 5uA
};

#if 0
void get_fv_settling_time (int hw_type, VI_COMPENSATION_TYPE comp_type,
						   double vstart, double vstop,
                           ::QFVI_RANGES irange_enum,
                           double& accumulated_time)
// This function calculates the settling time in us for FV mode and
// adds it to the accumulated_time argument. See the characterization documents
// by HWENG on the UTL project web page for the formulas and the data.
{
    double settling_time = 0;
    double vstep = fabs(vstop - vstart);
    {
    	QFVI_settling_time_factors *factors;
    	if (comp_type == VI_COMP_MIN_SETTLING_TIME)  //VI_HIBAND or small cap
    	{
            factors = (vstep > 9.05) ?
            	&QFVISmallCapSettlingAboveVsettle[irange_enum]:
                &QFVISmallCapSettlingEqualOrBelowVsettle[irange_enum];
    	}
    	else //bandwidth == VI_COMP_MIN_OVERSHOOT // VI_LOBAND or large cap
    	{
            factors = (vstep > 9.36) ?
            	&QFVILargeCapSettlingAboveVsettle[irange_enum]:
                &QFVILargeCapSettlingEqualOrBelowVsettle[irange_enum];
    	}

        settling_time = factors->OneOverAB * (vstep - factors->CD) +
        				factors->EF;
    }

	if (settling_time > accumulated_time)
    	accumulated_time = settling_time;
}
#endif

// ++
enum QFVI_CONNECTION_TYPE
{
	QFVI_CONNECTION_FORCE_SENSE,
    QFVI_CONNECTION_ABUS
};

// ++

void get_connect_settling_time (QFVI_CONNECTION_TYPE type, CONNECT_STATE state, double& accumulated_time)
// This function returns the connection settling time in us.
{
    double settling_time = 0;
    if (state == CONNECT_ON) // ON times
       switch (type)
         {
           case QFVI_CONNECTION_FORCE_SENSE:
               	settling_time = 500;
               	break;
           case QFVI_CONNECTION_ABUS:
               	settling_time = 300;
               	break;
         }
    else    // OFF times
       switch (type)
         {
           case QFVI_CONNECTION_FORCE_SENSE:
               	settling_time = 200;
               	break;
           case QFVI_CONNECTION_ABUS:
               	settling_time = 50;
               	break;
         }

	if (settling_time > accumulated_time)
    	accumulated_time = settling_time;
}

////////////////////////////////////////////////////////////////////////////////
// Gang mode information
//
struct QFVIGangInfo{
	double	MaxI, MaxV;
	// In some cases 1st and 3th channels can operate as master at the same time
    UINT    Num;

    QFVIGangInfo(): MaxI(0), MaxV(0), Num(0)
    {
    }
    QFVIGangInfo( const QFVIGangInfo &qgi)
    {
    	MaxI 		= qgi.MaxI;
    	MaxV 		= qgi.MaxV;
    	Num 		= qgi.Num;
    }
    QFVIGangInfo(double maxI, double maxV, UINT num)
		: MaxI(maxI), MaxV(maxV), Num(num)
    {
    }

    QFVIGangInfo &operator=( const QFVIGangInfo &qgi)
    {
    	MaxI 		= qgi.MaxI;
    	MaxV 		= qgi.MaxV;
    	Num 		= qgi.Num;
    	return *this;
    }

#if 0
//    static void GetGangMode( double maxV, double maxI, std::string &strMode)
//    {
//    	strMode = "";
//    	std::ostringstream out;
//    	int mI = (int) ceil( maxI / QFVI_MAX_CURRENT );
//    	int mV = (int) ceil( maxV / QFVI_MAX_VOLTAGE );
//    	int sum = 0;
//    	if ( mV > 1 )
//    	{
//    		sum += mV;
//    		out << "s" << mV;
//    	}
//    	if( mI > 1 )
//    	{
//    		sum += mI;
//    		out << "p" << mI;
//    	}
//    	if( sum > 4 )
//    		strMode = "";
//    	else
//    		strMode  = out.str() + "i1";
//    }
#endif
    static void GetGangInfo( double maxV, double maxI, UINT channel, bool continuous,
					std::string &strMode, UINT &master, UINT &num, UINT &paralleled, UINT &stacked );

    static void GetGangInfo( double maxV, double maxI, UINT channel, bool continuous,
					std::string &strMode, UINT &master, UINT &num )
	{
		UINT	paralleled  = 0;
		UINT	stacked 	= 0;
		GetGangInfo( maxV, maxI, channel, continuous, strMode, master, num, paralleled, stacked );
	}

    static void InitializeGangInfoMap();
};

std::map< std::string, QFVIGangInfo> QFVIGangInfoMap;
}

void QFVIGangInfo::InitializeGangInfoMap()
{
	double  maxContCurr = 1.5;
	if (is_QFVI_PHX)
	{
		maxContCurr = 2.5;
	}

	//	pulsed mode
	QFVIGangInfoMap["d1i1"]
	                = QFVIGangInfo( 5,    60,  1);	// independent	- 1111	all channels master
	QFVIGangInfoMap["d1p2i1"]
	                = QFVIGangInfo( 10,   60,  2);	// 1P2			- 1010	1,3,5 & 7 master
	QFVIGangInfoMap["d1p3i1"]
	                = QFVIGangInfo( 15,   60,  3);	// 1P2P3		- 1001	1,4,5 & 8 master
	QFVIGangInfoMap["d1p4i1"]
	                = QFVIGangInfo( 20,   60,  4);	// 1P2P3P4		- 1000	1 & 5 master
	QFVIGangInfoMap["d1s2i1"]
	                = QFVIGangInfo( 5,   120,  2);	// 1S2			- 1010	1,3,5 & 7 master
	QFVIGangInfoMap["d1s2p2i1"]
	                = QFVIGangInfo( 10,  120,  4);	// 1P2S3P4		- 1000	1 & 5 master
	QFVIGangInfoMap["d1s3i1"]
	                = QFVIGangInfo( 5,   180,  3);	// 1S2S3		- 1001	1,4,5 & 8
	QFVIGangInfoMap["d1s4i1"]
	                = QFVIGangInfo( 5,   240,  4);	// 1S2S3S4		- 1000	1 & 5 master

	//	continuous mode
	QFVIGangInfoMap["d1i1c"]
	                = QFVIGangInfo( maxContCurr,      60, 1);	// independent	- 1111	all channels master
	QFVIGangInfoMap["d1p2i1c"]
	                = QFVIGangInfo( maxContCurr * 2,  60, 2);	// 1P2			- 1010	1,3,5 & 7 master
	QFVIGangInfoMap["d1p3i1c"]
	                = QFVIGangInfo( maxContCurr * 3,  60, 3);	// 1P2P3		- 1001	1,4,5 & 8 master
	QFVIGangInfoMap["d1p4i1c"]
	                = QFVIGangInfo( maxContCurr * 4,  60, 4);	// 1P2P3P4		- 1000	1 & 5 master
	QFVIGangInfoMap["d1s2i1c"]
	                = QFVIGangInfo( maxContCurr,     120, 2);	// 1S2			- 1010	1,3,5 & 7 master
	QFVIGangInfoMap["d1s2p2i1c"]
	                = QFVIGangInfo( maxContCurr * 2, 120, 4);	// 1P2S3P4		- 1000	1 & 5 master
	QFVIGangInfoMap["d1s3i1c"]
	                = QFVIGangInfo( maxContCurr,     180, 3);	// 1S2S3		- 1001	1,4,5 & 8
	QFVIGangInfoMap["d1s4i1c"]
	                = QFVIGangInfo( maxContCurr,     240, 4);	// 1S2S3S4		- 1000	1 & 5 master
	if (is_QFVI_PHX)
	{
		//	pulsed mode
		QFVIGangInfoMap["d2i1"]
		                = QFVIGangInfo( -5,    60, 1);	// independent	- 1111	1,2,3 & 4 master
		QFVIGangInfoMap["d2p2i1"]
		                = QFVIGangInfo( -10,   60, 2);	// D2P2			- 1010	1 & 3 master
		QFVIGangInfoMap["d2p3i1"]
		                = QFVIGangInfo( -15,   60, 3);	// D2P2P3		- 1001	1,4 & 8 master
		QFVIGangInfoMap["d2p4i1"]
		                = QFVIGangInfo( -20,   60, 4);	// D2P2P3P4		- 1000	only 1st master
		QFVIGangInfoMap["d2s2i1"]
		                = QFVIGangInfo( -5,   120, 2);	// D2S2			- 1010	1 & 3 master
		QFVIGangInfoMap["d2s2p2i1"]
		                = QFVIGangInfo( -10,  120, 4);	// D2P2S3P4		- 1000	only 1st master
		QFVIGangInfoMap["d2s3i1"]
		                = QFVIGangInfo( -5,   180, 3);	// D2S2S3		- 1001	1,4 & 8 master
		QFVIGangInfoMap["d2s4i1"]
		                = QFVIGangInfo( -5,   240, 4);	// D2S2S3S4		- 1000	only 1st master

		//	continuous mode
		QFVIGangInfoMap["d2i1c"]
		                = QFVIGangInfo( -2.5,   60, 1);	// independent	- 1111	1,2,3 & 4 master
		QFVIGangInfoMap["d2p2i1c"]
		                = QFVIGangInfo( -5,     60, 2);	// D2P2			- 1010	1 & 3 master
		QFVIGangInfoMap["d2p3i1c"]
		                = QFVIGangInfo( -7.5,   60, 3);	// D2P2P3		- 1001	1,4 & 8 master
		QFVIGangInfoMap["d2p4i1c"]
		                = QFVIGangInfo( -10,    60, 4);	// D2P2P3P4		- 1000	only 1st master
		QFVIGangInfoMap["d2s2i1c"]
		                = QFVIGangInfo( -2.5,  120, 2);	// D2S2			- 1010	1 & 3 master
		QFVIGangInfoMap["d2s2p2i1c"]
		                = QFVIGangInfo( -5,    120, 4);	// D2P2S3P4		- 1000	only 1st master
		QFVIGangInfoMap["d2s3i1c"]
		                = QFVIGangInfo( -2.5,  180, 3);	// D2S2S3		- 1001	1,4 & 8 master
		QFVIGangInfoMap["d2s4i1c"]
		                = QFVIGangInfo( -2.5,  240, 4);	// D2S2S3S4		- 1000	only 1st master
	}
}

void QFVIGangInfo::GetGangInfo( double maxV, double maxI, UINT channel, bool continuous,
				std::string &strMode, UINT &master, UINT &num, UINT &paralleled, UINT &stacked )
{
	if( QFVIGangInfoMap.size() == 0 )
		QFVIGangInfo::InitializeGangInfoMap();

	double  maxCurrent  = QFVI_MAX_CURRENT;
	if ( continuous )
	{
		maxCurrent = is_QFVI_PHX ? 2.5 : 1.5;
	}
	paralleled = 1;
	stacked    = 1;
	strMode   = "";
	std::ostringstream out;
	int mI = (int) ceil( fabs(maxI / maxCurrent ));
	int mV = (int) ceil( fabs(maxV / QFVI_MAX_VOLTAGE ));
	int sum = 0;
	if (maxI >= 0)
		out << "d1";
	else
		out << "d2";
	if ( mV > 1 )
	{
		sum += mV;
		out << "s" << mV;
		stacked = mV;
	}
	if( mI > 1 )
	{
		sum += mI;
		out << "p" << mI;
		paralleled = mI;
	}
	if( sum > 4 )
		strMode = "";
	else
	{
		out << "i1";
		if ( continuous )
		{
			out << "c";
		}
		strMode  = out.str();
	}

	std::map<std::string, QFVIGangInfo>::const_iterator it = QFVIGangInfoMap.find(strMode);
	if (it == QFVIGangInfoMap.end())
	{
		strMode = "";
		master = 0;
		num = 0;
		return;
	}

	UINT  lchannel = channel;

	num = it->second.Num;
	master = lchannel;
	switch (num)
	{
	case 2:
		if (lchannel % 2 == 0)
		master = lchannel-1;
		break;
	case 3:
		if ((lchannel == 2) || (lchannel == 3))
			master = 1;
		if ((lchannel == 6) || (lchannel == 7))
			master = 5;
		break;
	case 4:
		master = (lchannel > 4) ? 5 : 1;
		break;
	}

#if 0
	printf( "\t ======>>>>>  GetGangInfo( maxV %8.3f, maxI %8.3f, cont %d, channel %d / lchannel %d <isChan5-8 %d>, master %d, num %d  :: mode '%-8s' ) :: par %d stack %d\n",
					maxV, maxI, continuous, channel, lchannel, isChan5_8, master, num, strMode.c_str(), paralleled, stacked );
#endif

}

////////////////////////////////////////////////////////////////////////////////
// Miscellaneous properties:
//
class QFVI_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
	QFVI_PR_TIMEOUT ():
        UTL_PROPERTY_FLOAT_S (VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY,  1.0)
        {}
    void GetConstraints (double& min, double& max) const
    {min = 0.0; max = 120.0;}
} *QFVIPRTimeout;


class QFVI_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
    QFVI_PR_WAIT ( int maxResources ):
    	UTL_PROPERTY_BOOL_PM1D ( VI_PR_WAIT,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE),
			maxResources, false, *qfviIndexer) {}

    void Read (const utl_IPinML& pins, BoolM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);
        
        double timeout = QFVIPRTimeout->GetCache();

        // wait for measurements to finish
        // generic VI.Wait() does not call WaitForSystem
        // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    	if(is_QFVI_PHX)
    	{
    	    Cosmos::Mutex::Lock lock(g_mutex);
    	    DelayManager->WaitForSystem( "QFVI_RM" );
    	}
    	else
    	{
    	    DelayManager->WaitForSystem( "QFVI_RM" );
    	}

    	// wait for the rails to reach the programmed settings
    	for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot     = (*piter).GetBoardSlot();
            UINT channel  = mapToQfviBoardChannel( piter );
            
            if ( Qfvi->IsWaitForFifo (slot, channel) ) {
              *viter = ( Qfvi->WaitForFifoCount (slot, channel, timeout) == STISTATUS_ERROR );
            } else {
              *viter = ( Qfvi->WaitForRailsReady (slot, channel) == STISTATUS_ERROR );
            }
        }
    }
};

class QFVI_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
	QFVI_PR_WAIT_FOR_CHARGE ( int maxResources ):
    	UTL_PROPERTY_BOOL_PM1D(
        	VI_PR_WAIT_FOR_CHARGE,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE),
            maxResources, false, *qfviIndexer) {}


    void Read_WFC_Optimized (const utl_IPinML& pins, BoolM1D& value)
    {
        std::map<int, std::map<int, QfviWFCState> > slot_channel_map;
        utl_IPinMLIter piter;

        int flag = 0;
        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
            UINT channel = mapToQfviBoardChannel(piter);
            slot_channel_map[slot][channel] = QfviWFCState();
        }

        Qfvi->WaitForPulseReadyPinGrp (slot_channel_map);

        utl_IRWBoolM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
            std::map<int, std::map<int, QfviWFCState> >::const_iterator slot_itr = slot_channel_map.find(slot);
            if (slot_itr != slot_channel_map.end())
            {
                UINT channel = mapToQfviBoardChannel(piter);
                std::map<int, QfviWFCState>::const_iterator pin_itr = slot_itr -> second.find(channel);
                if (pin_itr != slot_itr -> second.end())
                {
                    *viter = (pin_itr -> second.AnyFlagSet(QFVI_WFC_TIMED_OUT)) ? true : false;
                }
                else
                    *viter = 1;
            }
            else
                *viter = 1;
        }
    }

    void Read (const utl_IPinML& pins, BoolM1D& value)
    {
        Read_WFC_Optimized (pins, value);
    }

};


class QFVI_PR_AMMETER_COMPENSATION: public UTL_PROPERTY_BOOL_PM1D
{
public:
	QFVI_PR_AMMETER_COMPENSATION ( int maxResources ):
    	UTL_PROPERTY_BOOL_PM1D(
    		VI_PR_AMMETER_COMPENSATION,
    		(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ),
            maxResources, false, *qfviIndexer) {}
} *QFVIPRAmmeterCompensation;


class QFVI_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_DUTY_CYCLE_CREDIT ( int maxResources ):
    	UTL_PROPERTY_FLOAT_PM1D(
        	VI_PR_DUTY_CYCLE_CREDIT,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE),
            maxResources, 1, *qfviIndexer) {}

    void Read(const utl_IPinML& pins, FloatM1D& value)
	{
  		utl_IPinMLIter piter;
  		utl_IRWFloatM1DIter viter (value, piter);
  		for (piter = pins.Begin(); !piter.End(); piter++)
  		{
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel	= mapToQfviBoardChannel( piter );

    		*viter = Qfvi->ReadDutyCycleCredit( slot, channel );
  		}
	}
};

//---
class QFVI_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>
{
public:
    QFVI_PR_ACCURACY ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(
        	VI_PR_ACCURACY,
            UTL_PROPERTY_WITHOUT_VALIDATE,
            maxResources, VI_ACCURACY_HIGH, *qfviIndexer) {}

    void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare)
    {
        // This is intentionally left blank to prevent the user from updating
        // the cache.
    }
};

class QFVI_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:
    QFVI_PR_ALARM_STATUS ():
    	UTL_PROPERTY_STRUCT_PINML(
        	VI_PR_ALARM_STATUS,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)) {}

    // Read alarm flags from instrument and clear them by mask
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
    	UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    	int alarmToClear = st.AlarmsToClear;
    	QFVI_TRANSIENT_ALARM_STATE transient_state;

    	utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT channel    = mapToQfviBoardChannel( piter );
            UINT slot       = (*piter).GetBoardSlot();
            int  alarms 	= 0;
            QFVI_CLAMP_ALARM_STATE clamp_state = Qfvi->ClampAlarms(slot, channel);
            QFVI_GATE_ALARM_STATE  gate_state  = Qfvi->GateAlarms (slot, channel);
        	if (is_QFVI_PHX)
        	{
        		transient_state = Qfvi->TransientDetectAlarms(slot, channel);
    			if (transient_state & QFVI_ALARM_TRANSIENT_HIGHLIMIT)
                	alarms |= VI_ALARM_TRANSIENT_HIGHLIMIT;
    			if (transient_state & QFVI_ALARM_TRANSIENT_LOWLIMIT)
                	alarms |= VI_ALARM_TRANSIENT_LOWLIMIT;
        	}
			if (clamp_state & QFVI_ALARM_POSITIVE)
            	alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
			if (clamp_state & QFVI_ALARM_NEGATIVE)
            	alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;
			if (gate_state & QFVI_ALARM_GATE)
            	alarms |= VI_ALARM_GATE;
			if (gate_state & QFVI_ALARM_DUTY)
            	alarms |= VI_ALARM_DUTY_CYCLE;

            *viter = alarms;
            if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
        	Qfvi->ClearClampAlarms(slot, channel);
            if (alarmToClear & (VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE))
        	Qfvi->ClearGateAlarms(slot, channel);
        	if (is_QFVI_PHX)
        	{
        		if (alarmToClear & (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT))
        		{
        			if (alarmToClear & VI_ALARM_TRANSIENT_HIGHLIMIT)
        			{
        				transient_state = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
        				if (alarmToClear & VI_ALARM_TRANSIENT_LOWLIMIT)
        					transient_state = QFVI_TRANSIENT_ALARM_BOTH;
        			}
        			else
        				transient_state = QFVI_ALARM_TRANSIENT_LOWLIMIT;
        			Qfvi->ClearTransientDetectAlarms(slot, channel, transient_state);
        		}
        	}
        } // piter
    } // read
};

//-----------------------------------------------------------------------------------------------------
//-----------------------           Read output resistance                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class QFVI_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D{
public:
	QFVI_PR_READ_OUTPUT_RESISTANCE ( int maxResources )
	: UTL_PROPERTY_FLOAT_PM1D ( VI_PR_READ_OUTPUT_RESISTANCE,
			(UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_READ_ONLY,
		  maxResources, 0.0 , *qfviIndexer)  {}
	void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
	{
		utl_IPinMLIter piter;
		utl_IRWFloatM1DIter viter (invalue, piter);
		for (piter = pins.Begin(); !piter.End(); piter++)
			*viter = 0.0;
	}
};

////////////////////////////////////////////////////////////////////////////////
// Config properties
//
enum CHANNEL_STATE
{
	CS_MASTER,
	CS_SLAVE,
	CS_ALONE
};


class QFVI_PR_CHANNEL_STATE: public UTL_PROPERTY_ENUM_PM1D<CHANNEL_STATE>
{
public:
	QFVI_PR_CHANNEL_STATE ( int propertyId, int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CHANNEL_STATE>
        	(propertyId, UTL_PROPERTY_CACHE_ONLY,
			 maxResources, CS_ALONE, *qfviIndexer)
    {
        AddConstraint (CS_MASTER);
        AddConstraint (CS_SLAVE);
        AddConstraint (CS_ALONE);
    }
};
static QFVI_PR_CHANNEL_STATE* QFVIPRChannelState = NULL;

class QFVI_PR_CONFIG_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
public:
	QFVI_PR_CONFIG_MODE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
        	(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY,
			 maxResources, VI_CONFIG_PULSED, *qfviIndexer)
    {
        AddConstraint (VI_CONFIG_PULSED);
        AddConstraint (VI_CONFIG_CONTINUOUS);
    }
};
static QFVI_PR_CONFIG_MODE* QFVIPRConfigMode = NULL;


//---
class QFVI_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_CONFIG_V ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_V,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
            		| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
		    maxResources, QFVI_MAX_VOLTAGE, *qfviIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
};
static QFVI_PR_CONFIG_V*  QFVIPRConfigV = NULL;

void QFVI_PR_CONFIG_V::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(min, pinItr);
	utl_IRWFloatM1DIter maxItr(max, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
	{
		int instance = qfviIndexer->GetPinInstance( *pinItr );
	    *maxItr =  QFVIPRConfigV->GetCache( instance );
	    *minItr = -QFVIPRConfigV->GetCache( instance );
	}
}

class QFVI_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_CONFIG_I ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_I,
        		(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY
        		| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS ),
			    maxResources, QFVI_MAX_CURRENT, *qfviIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;

};
static QFVI_PR_CONFIG_I*  QFVIPRConfigI = NULL;

void QFVI_PR_CONFIG_I::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(min, pinItr);
	utl_IRWFloatM1DIter maxItr(max, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
	{
		int instance = qfviIndexer->GetPinInstance( *pinItr );
	    *maxItr =  QFVIPRConfigI->GetCache( instance );
	    *minItr = -QFVIPRConfigI->GetCache( instance );
	}
}

////////////////////////////////////////////////////////////////////////////////
// Connect properties

class QFVI_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
	QFVI_PR_SWITCH_MODE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (
        	VI_PR_SWITCH_MODE, UTL_PROPERTY_CACHE_ONLY,
        	maxResources, VI_SWITCH_AUTO, *qfviIndexer)
    {
        AddConstraint (VI_SWITCH_AUTO);
//        AddConstraint (VI_SWITCH_HOT);
    }
} *QFVIPRSwitchMode;


class QFVI_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
	QFVI_PR_HS_CONNECT_MODE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
        	VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY,
        	maxResources, VI_MODE_LOCAL, *qfviIndexer)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        AddConstraint(VI_MODE_VM);
    }
} *QFVIPRHSConnectMode;


class QFVI_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
	QFVI_PR_CONNECT_PATH ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (
        	VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY,
        	maxResources, UTL::VI_DISCONNECTED, *qfviIndexer)
    {
		AddConstraint(VI_TO_DUT);
	}

    void Get(const utl_IPinML& pins, UTL::EnumM1D<UTL::VI_CONNECT_PATH>& value) override;
} *QFVIPRConnectPath;

void QFVI_PR_CONNECT_PATH::Get(const utl_IPinML &pins, UTL::EnumM1D<UTL::VI_CONNECT_PATH> &value)
{
    if (is_QFVI_PHX)
    {
        static UTL_PROPERTY_PINBASE_INDEXER const &qfviIndexer(GetIndexer());
        static UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(getPrMtxState()->GetIndexer());
        static UTL_PROPERTY_PINBASE_INDEXER const &hsConnectModeIndexer(QFVIPRHSConnectMode->GetIndexer());

        utl_IPinMLIter pinIter(pins.Begin());
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue(value, pinIter);
        for (; !pinIter.End(); ++pinIter)
        {
            // Get connect path per channel from cache.
            *ivalue = GetCache(qfviIndexer.GetPinInstance(*pinIter));

            if ((*ivalue == VI_TO_DUT) && (QFVIPRHSConnectMode->GetCache(hsConnectModeIndexer.GetPinInstance(*pinIter)) != VI_MODE_VM))
            {
                // Check the matrix check whether the specific pin is connected to DUT.
                unsigned int pin_state = getPrMtxState()->GetCache(mtxIndexer.GetPinInstance(*pinIter));
                unsigned int channel_port = (*pinIter).GetInstance() % Phoenix::QFVI_MatrixDefines::PortSize;

                pin_state &= ((MATRIX_PATH_A_HF << channel_port) | (MATRIX_PATH_A_LF << channel_port));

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


class QFVI_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
	QFVI_PR_LS_CONNECT_MODE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
        	VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY,
        	maxResources, VI_MODE_REMOTE, *qfviIndexer)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
    }
} *QFVIPRLSConnectMode;


class QFVI_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QFVI_PR_CONNECT_SETUP (UTL_PROPERTY_DESCRIPTION description):
            UTL_PROPERTY_STRUCT_PINML (
            	VI_PR_CONNECT_SETUP, description) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool getSmuxState (int instance);
};

bool QFVI_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;;
    	case UTL_VI_CONNECT_TASK:
       		if (!QFVIPropMan->ValidateProperty (VI_PR_CONNECT_PATH, pins, (st.Path)) ||
       			!QFVIPropMan->ValidateProperty (VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
           		return false;
       		return true;;
    	case UTL_VI_CONNECT_DZ_TASK:
       		if (!QFVIPropMan->ValidateProperty (VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
           		return false;
       		return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}

#if 0
bool QFVI_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;
    	case UTL_VI_CONNECT_TASK:
       		if (!QFVIPRConnectPath->Validate (hw_type, st.Path[pin_index]) ||
            	!QFVIPRHSConnectMode->Validate (hw_type, st.HSMode[pin_index]))
          		return false;
        	return true;
    	case UTL_VI_CONNECT_DZ_TASK:
       		if (!QFVIPRLSConnectMode->Validate (hw_type, st.LSMode[pin_index]))
          		return false;
        	return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)",
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}
#endif

class MatrixPinHelper {
    const Core::ResourceItem *_hfRItem;
    const Core::ResourceItem *_lfRItem;
    int iRelId, mRelId, bsRsrc;

public:
    MatrixPinHelper():
        _hfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
        _lfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
        iRelId(-1), mRelId(-1), bsRsrc(0) { }
    ~MatrixPinHelper() { }

    void setRItem(const Core::ResourceItem &rItm) {
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
        iRelId = rItm.getInstrRelativeId();
        bsRsrc = rItm.getInstrInfo().getBaseRsrc();
		mRelId = Phoenix::QFVI_MatrixDefines::calcMatrixId(iRelId);
		int mBas(mRelId + bsRsrc);
		if (isLowForce()) mBas -= Phoenix::QFVI_MatrixDefines::HLRsrcOffs;
		_hfRItem = &rMgr.getResourceItem(mBas);
		mBas += Phoenix::QFVI_MatrixDefines::HLRsrcOffs;
		_lfRItem = &rMgr.getResourceItem(mBas);
    }

    const Core::ResourceItem &hfRItem()  const { return *_hfRItem; }
    const Core::ResourceItem &lfRItem()  const { return *_lfRItem; }

    int   rlyData() const { return Phoenix::QFVI_MatrixDefines::calcRlyData(iRelId); }

    bool isLowForce() const { return Phoenix::QFVI_MatrixDefines::isLoForce(iRelId); }

private: // Disallow copies of any kind;
    MatrixPinHelper(const MatrixPinHelper&);
    MatrixPinHelper &operator=(const MatrixPinHelper&);
};

class QFVI_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    QFVI_PR_GATE_STATE ( int maxResources ) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (
        	VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY,
            maxResources, VI_GATE_OFF_LOZ, *qfviIndexer)
    {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
        AddConstraint(VI_GATE_OFF_HIZ);
    }

    bool Validate (const utl_IPinML& pins, const VIGateStateM1D& value) const;
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value);

} *QFVIPRGateState;

bool QFVI_PR_CONNECT_SETUP::getSmuxState (int instance)
{
	unsigned int cacheState = QFVIprMtxPRState->GetCache(instance);
	bool isConnected = false;
	if ( ((cacheState & (MATRIX_PATH_A_HF | MATRIX_PATH_A_LF)) == (MATRIX_PATH_A_HF | MATRIX_PATH_A_LF)) ||
		 ((cacheState & (MATRIX_PATH_B_HF | MATRIX_PATH_B_LF)) == (MATRIX_PATH_B_HF | MATRIX_PATH_B_LF)) ||
		 ((cacheState & (MATRIX_PATH_C_HF | MATRIX_PATH_C_LF)) == (MATRIX_PATH_C_HF | MATRIX_PATH_C_LF)) ||
		 ((cacheState & (MATRIX_PATH_D_HF | MATRIX_PATH_D_LF)) == (MATRIX_PATH_D_HF | MATRIX_PATH_D_LF)) ||
		 ((cacheState & (MATRIX_PATH_ALTA_HF | MATRIX_PATH_ALTA_LF)) == (MATRIX_PATH_ALTA_HF | MATRIX_PATH_ALTA_LF)) ||
		 ((cacheState & (MATRIX_PATH_ALTB_HF | MATRIX_PATH_ALTB_LF)) == (MATRIX_PATH_ALTB_HF | MATRIX_PATH_ALTB_LF)) )
		isConnected = true;
	return isConnected;
}

void QFVI_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced
// voltage has already been queued if the instrument is cated on or will be at
// the gate on time. The FV does not need the instrument to be connected in
// order to settle since the scenario for which we have characterized the
// settling assumes no load.
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    double settling_time = 0;

    if (Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
    	if (QFVIprMtxPRState == NULL){
    		matrixPropManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME);
    		mtxStateDriver = matrixPropManager->GetDriver(MATRIX_PR_STATE, QFVI_MTX_DRIVER::GetHardwareType());
    		QFVIprMtxPRState = (UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *)mtxStateDriver->GetProperty(MATRIX_PR_STATE);
    	}
    }

//	#define	dbg
//	#define	SHOW_TIME
#ifdef	SHOW_TIME
	double settlingTime = 0;
	struct timeval startTime;
	struct timeval elapsedTime[ 20 ];
	std::string timeMark[ 20 ];
	int	idx = 0;
	int numChannels = 0;
	gettimeofday( &startTime, NULL );
#endif

    if (st.Task == UTL_VI_CONNECT_DZ_TASK) {
        utl_IPinMLIter piter(pins.Begin());
    		utl_IREnumM1DIter lsmiter (st.LSMode, piter);
        for( ; !piter.End(); ++piter) {
            int instance(qfviIndexer->GetPinInstance( *piter ));
            	VI_CONNECT_MODE ls_mode = (VI_CONNECT_MODE)*lsmiter;

            if (!QFVIPRLSConnectMode->IsRedundant (instance, ls_mode)) {
                  	// Update the HW:
                    Qfvi->ConnectLocalGroundSense ((*piter).GetBoardSlot(),
                        (ls_mode == VI_MODE_LOCAL) ? QFVI_RELAY_CLOSE: QFVI_RELAY_OPEN);

					// Set the cache for all channels in that slot, because the
                    // feature is per slot:
					int idx 		  = (instance & 0xfff8);
					int last_instance = (instance | 0x7) + 1;
					if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) // Xseries tester
					{
						idx 		  = (instance & 0xfffc);
						last_instance = (instance | 0x3) + 1;
					}
                    for ( ; idx < last_instance; idx++)
					{
                  		QFVIPRLSConnectMode->SetCache (idx, ls_mode);
					}

                    // Accumulate the settling time:
                    get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE,
                    		(ls_mode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF,
                    		settling_time);
            	}
            }
        // Queue a settling delay:
        if (settling_time != 0)
            DelayManager->QueueSystemDelay (settling_time * 1e-6); //us -> s

        return;
    }

#ifdef	dbg
 std::cout << std::endl << "****** VI.Connect() API ******"  << std::endl;
#endif

    // VI Connect / Disconnect task. 
    bool disconnect(st.Task != UTL_VI_CONNECT_TASK);
    std::vector<int> slaveTable; // Packed pin info, 32bit: low 16bits= slave#, upper 16bits= master# (# = HwRsrcNum)
    std::map<int,int> cacheTable; //  std::map<instance, rlyData> cacheTable (for the cache)

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

    // Handle Matrix control if HW is present.
    Core::SitelessHwResource frcRsrcs; // Accumulation of mtx force Rsrcs (siteless). PinSRec loop handles selected site(s).
    Core::SitelessHwResource snsRsrcs; //  and matrix SenseRsrcs
    Core::SitelessHwResource dconRsrcs; // Rsrcs to disconnect (force/sense)
    Core::SitelessHwResource tmpRsrc;
    typedef Core::SitelessResourceMemory<int> MatrixRelayData;
    MatrixRelayData mtxRelayData; // Organize data by unique values.
    if (!st.InstrToMatrixOnly && (Core::TesterBusIf().getSystemConfiguratorName() == "PHX")) {

        Cosmos::BitMask progDutPins; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
        Cosmos::BitMask hiPrimary;  // Accumulation of user defined hi/low Primary RsrcItem id's.
        Cosmos::BitMask loPrimary;
        Cosmos::BitMask mstrChans;
        // Calculate SmartMatrix program table.
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

		utl_IPinMLIter piter;
		utl_IREnumM1DIter hsmiter (st.HSMode, piter); // Local/Remote Sense mode is per-pin, 
		for(piter = pins.Begin(); !piter.End(); ++piter) { 
			const Core::ResourceItem &rItm((*piter).GetTesterBusResourceItem());
			int insRelId(rItm.getInstrRelativeId());
			int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());
		
			// Gain/Stacking determination.
			int cInstance(qfviIndexer->GetPinInstance( *piter ));
			CHANNEL_STATE cstat(QFVIPRChannelState->GetCache(cInstance));
			if (!disconnect && (cstat == CS_SLAVE)) {
				UTL_ReportError (UTL_ERR_GENERIC_WARNING,
								 "Slave channel can't be used for Force API in ganging mode",
								 *piter,
								 "Channel", 		IntS(cInstance),
								 __FILE__, __LINE__);
				//
				//
				//UTL_ReportError (UTL_ERR_GENERIC_WARNING,
				//"Slave channel cant be used in Connect statement."
				////*piter, 
				//"Channel",  IntS(cInstance), 
				//__FILE__, __LINE__);
				continue;
			}

			int mstrRid(Phoenix::QFVI_MatrixDefines::calcChanId(insRelId) +  // MasterRid is always the HF resourceId.
						Phoenix::QFVI_MatrixDefines::MatrixBaseOffs + rItm.getInstrInfo().getBaseRsrc());
			if ((cstat == CS_MASTER) && !mstrChans[mstrRid]) { // Fill in slaveChannel table;
				mstrChans += mstrRid; // Only process slave table once.  Hi/lo differences handled in tracking setup below.

				UINT  channel = mapToQfviBoardChannel( piter );				
				std::string strMode;
				UINT master;
				UINT num;
				bool	continuous = (QFVIPRConfigMode->GetCache( cInstance ) == VI_CONFIG_CONTINUOUS); 
				QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( cInstance ), QFVIPRConfigI->GetCache( cInstance ),
										   channel, continuous, strMode, master, num );
				
				for(int x(1); x < num; ++x) 
					slaveTable.push_back((mstrRid<<16) + (mstrRid+x));
			}

			const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
			if (!disconnect && frcRsrcs.hasIntersect(mtxRItem) && !progDutPins[rItm.getRsrcNum()]) {
				int aRelId(Phoenix::QFVI_MatrixDefines::calcInstrRelId((mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc()),
																	   mtxRelayData.find(mtxRItem).data()));
				const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc()));;
				const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
				std::stringstream detail;
				detail<<"Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
				if(is_QFVI_PHX)
				{
					Cosmos::Mutex::Lock lock(g_mutex);
					const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
					if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
				}
				else
				{
					const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
					if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
				}
				UTL_ReportError (UTL_ERR_INVALID_SETUP, "Multiple pin assignment detected.",
								 (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
				return;
			}
			progDutPins += rItm.getRsrcNum();
			if (Phoenix::QFVI_MatrixDefines::isLoForce(insRelId)) // Identify lowPrimary defines to determine tracking Lo's.
				loPrimary  += mtxRItem.getRsrcNum(); 
			else hiPrimary += mtxRItem.getRsrcNum(); 

			const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs)); // Get tracking sense resource
			// Accum force / sense Rsrcs.
			frcRsrcs |= mtxRItem;
			snsRsrcs |= snsRItem;

			if (!disconnect) { 
				VI_CONNECT_MODE mode((VI_CONNECT_MODE)*hsmiter);
				if (mode == VI_MODE_LOCAL) dconRsrcs |= snsRItem; // Local mode, sns rsrc is to Open.
				if (mode == VI_MODE_VM)    dconRsrcs |= mtxRItem; // VMeas mode, frc rsrc is to Open.

				tmpRsrc  = mtxRItem; // Accumulate user defined paths / datavalue.
				tmpRsrc |= snsRItem;
				int rlyData(Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
				mtxRelayData.assign(tmpRsrc, rlyData);

				// ***************
				int reldat = rlyData << 1;
				if (Phoenix::QFVI_MatrixDefines::isLoForce(insRelId))
					reldat += 1;
				cacheTable[cInstance] = reldat;
#ifdef	dbg
	std::cout<< std::hex  <<  "rlyData = " <<  rlyData <<  "  reldat = " <<  reldat << std::dec <<  "  insRelId = " <<  insRelId  << "  Instance = " <<  cInstance << std::endl;
#endif
			}
		}

		// Determine if tracking LoPrimary Matrix connections are needed.
		hiPrimary -= loPrimary; // Subtract user defined loPrimary to find hiPrimary only selections.
		loPrimary.shift(-Phoenix::QFVI_MatrixDefines::HLRsrcOffs);

		hiPrimary -= loPrimary; // Calculate loSide tracking resources we need to add to setup.
		for(Cosmos::BitMask::iterator bitr(hiPrimary.begin()); !bitr.atEnd(); ++bitr) {
			const Core::ResourceItem &lfRtm(rMgr.getResourceItem(*bitr+Phoenix::QFVI_MatrixDefines::HLRsrcOffs));
			const Core::ResourceItem &lsRtm(rMgr.getResourceItem(*bitr+Phoenix::QFVI_MatrixDefines::HLRsrcOffs +Phoenix::QFVI_MatrixDefines::FSRsrcOffs));

			// Add lowForce / Sense to program tables.
			frcRsrcs |= lfRtm;
			snsRsrcs |= lsRtm;

			if (!disconnect) {
				const Core::ResourceItem &hfRtm(rMgr.getResourceItem(*bitr));
				const Core::ResourceItem &hsRtm(rMgr.getResourceItem(*bitr+Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
				if (dconRsrcs.hasIntersect(hfRtm)) // If HiForce is to disconnect
					dconRsrcs |= lfRtm; // LoForce needs to disconnect also.

				if (dconRsrcs.hasIntersect(hsRtm)) // If HighSense is to disconnect
					dconRsrcs |= lsRtm; // LoSense needs to disconnect also.

				tmpRsrc  = lfRtm; // Accumulate user defined paths / datavalue.
				tmpRsrc |= lsRtm;
				int rlyData(mtxRelayData.find(hfRtm).data());
				mtxRelayData.assign(tmpRsrc, rlyData);

				// ***************
				int insRelId = lfRtm.getInstrRelativeId();
				int instance(Phoenix::QFVI_MatrixDefines::calcChanId(lfRtm.getInstrRelativeId()));
				instance += (lfRtm.getInstrInfo().getInstanceIndex() * Phoenix::QFVI_MatrixDefines::ChanSize);
				int reldat = rlyData << 1;
				if (Phoenix::QFVI_MatrixDefines::isLoForce(insRelId))
					reldat += 1;
				cacheTable[instance] = reldat;
#ifdef	dbg
  std::cout << std::hex <<  "rlyData = " <<  rlyData <<  "  reldat = " <<  reldat << std::dec <<  "  insRelId = " <<  insRelId << " Instance_h_l = " << instance << std::endl;
#endif
            }
        }

		// Handle tracking (gang/stacked) slave channels.  These match the primary (master) channel setup.
		for(int i(0); i < slaveTable.size(); ++i) {
			int mastrRid = (slaveTable[i] >> 16) & 0xffff;
			int slaveRid = slaveTable[i] & 0xffff;

			const Core::ResourceItem &slvHfRtm(rMgr.getResourceItem(slaveRid));
			const Core::ResourceItem &slvHsRtm(rMgr.getResourceItem(slaveRid+Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
			const Core::ResourceItem &slvLfRtm(rMgr.getResourceItem(slaveRid+Phoenix::QFVI_MatrixDefines::HLRsrcOffs));
			const Core::ResourceItem &slvLsRtm(rMgr.getResourceItem(slaveRid+Phoenix::QFVI_MatrixDefines::HLRsrcOffs +Phoenix::QFVI_MatrixDefines::FSRsrcOffs));

            // Add force / Sense to program tables.
			frcRsrcs |= slvHfRtm;
			frcRsrcs |= slvLfRtm;
			snsRsrcs |= slvHsRtm;
			snsRsrcs |= slvLsRtm;

			if (!disconnect) {
				const Core::ResourceItem &mstHfRtm(rMgr.getResourceItem(mastrRid));
				const Core::ResourceItem &mstHsRtm(rMgr.getResourceItem(mastrRid+Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
				const Core::ResourceItem &mstLfRtm(rMgr.getResourceItem(mastrRid+Phoenix::QFVI_MatrixDefines::HLRsrcOffs));
				if (dconRsrcs.hasIntersect(mstHfRtm)) { // If master Force is to disconnect
					dconRsrcs |= slvHfRtm; // slv HiForce needs to disconnect also.
					dconRsrcs |= slvLfRtm; // slv LoForce needs to disconnect also.
				}
				if (dconRsrcs.hasIntersect(mstHsRtm)) { // If master Sense is to disconnect
					dconRsrcs |= slvHsRtm; // slave HiSense needs to disconnect also.
					dconRsrcs |= slvLsRtm; // slave LoSense needs to disconnect also.
				}

				tmpRsrc  = slvHfRtm; // Accumulate user defined Hi paths / datavalue.
				tmpRsrc |= slvHsRtm;
				int mHiData(mtxRelayData.find(mstHfRtm).data()); // Slave Hi track Master Hi.
				mtxRelayData.assign(tmpRsrc, mHiData);

				// ***************
				int insRelId = slvHfRtm.getInstrRelativeId();
				int instance(Phoenix::QFVI_MatrixDefines::calcChanId(insRelId));
				instance += (slvHfRtm.getInstrInfo().getInstanceIndex() * Phoenix::QFVI_MatrixDefines::ChanSize);
				int reldat = mHiData << 1;
				if (Phoenix::QFVI_MatrixDefines::isLoForce(insRelId))
					reldat += 1;
				cacheTable[instance] = reldat;
#ifdef	dbg
  std::cout << std::hex <<  "mHiData = " <<  mHiData << "  reldat = " <<  reldat << std::dec <<  "  iRelId = " <<  insRelId <<  "  slaveRid = " <<  slaveRid << "  Instance_hf = " << instance << std::endl;
#endif

				tmpRsrc  = slvLfRtm; // Accumulate user defined Lo paths / datavalue.
				tmpRsrc |= slvLsRtm;
				int mLoData(mtxRelayData.find(mstLfRtm).data()); // Slave Lo track Master Lo.
				mtxRelayData.assign(tmpRsrc, mLoData);

				// ***************
				insRelId = slvLfRtm.getInstrRelativeId();
				instance = Phoenix::QFVI_MatrixDefines::calcChanId(insRelId);
				instance += (slvLfRtm.getInstrInfo().getInstanceIndex() * Phoenix::QFVI_MatrixDefines::ChanSize);
				reldat = mLoData << 1;
				if (Phoenix::QFVI_MatrixDefines::isLoForce(insRelId))
					reldat += 1;
				cacheTable[instance] = reldat;
#ifdef	dbg
  std::cout << std::hex<<  "mLoData = " <<  mLoData << "  reldat = " <<  reldat  << std::dec<<  "  iRelId = " <<  insRelId <<  "  slaveRid = " <<  slaveRid << "  Instance_lf = " << instance  << std::endl;
#endif
           }
        }
    }

#ifdef	SHOW_TIME
	timeMark[ idx ] = "MtxCalc";
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

	//Gate Off where need it to prevent the Hot Switching of SmartMatix relays
    utl_IPinMLIter pinIter;
	if (!frcRsrcs.empty() || !snsRsrcs.empty()) // Has SmartMatrix setup
	{
		for(pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
		{
			UINT chan = mapToQfviBoardChannel(pinIter);
			UINT slot = (*pinIter).GetBoardSlot();
			int instance = qfviIndexer->GetPinInstance( *pinIter );

#ifdef	SHOW_TIME
			numChannels++;
#endif
			if (QFVIPRGateState->GetCache( instance ) == VI_GATE_ON && !getSmuxState(instance))
				Qfvi->GateOff(slot, chan, QFVI_GATEOFF_DEFAULT);
		}
	}

    // Store the channels&slots to act upon here:
    int  			ary_idx = 0;
    USHORT 			*chan_ary = new USHORT[MAX_CHANNEL_SIZE];
    USHORT 			*slot_ary = new USHORT[MAX_CHANNEL_SIZE];

#ifdef	SHOW_TIME
	timeMark[ idx ] = "GateOff";
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    if (disconnect) {

        if (!snsRsrcs.empty()) {
            // Open "sense" Matrix paths prior to Disconnecting the instrument and force paths.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister());   // Open sense first.
            for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                reg.setResource(nsRsrc); // Point to sense resources.
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Disconnect opens entire sense node.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
            // Wait for sense Relays to open before changing instrument setting. 
            hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
        }

        QFVI_CONNECTION_MODE    legacy_hs_mode  = QFVI_DISCONNECTED;
        ::QFVI_SWITCH_MODE      legacy_switch_mode = QFVI_GATE_SWITCH;
        // Build the channel & slot arrays and update the cache:

#ifdef	SHOW_TIME
		timeMark[ idx ] = "MtxDely";
		gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

        for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
            int instance(qfviIndexer->GetPinInstance( *piter ));
            if (!QFVIPRConnectPath->IsRedundant (instance, UTL::VI_DISCONNECTED)) {
                QFVIPRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
                QFVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);

                chan_ary[ary_idx] = (UINT)mapToQfviBoardChannel( piter );
                slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
                ary_idx++;

                // Accumulate the settling time:
                get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE, CONNECT_OFF, settling_time);
            }
        }
#ifdef	SHOW_TIME
		settlingTime = settling_time;
		timeMark[ idx ] = "ChnCalc";
		gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

        if (ary_idx) {
            //          for (int i = 0; i< ary_idx; i++)
            //         	Qfvi->Disconnect (slot_ary[i], chan_ary[i]);
            Qfvi->ConnectM (chan_ary, ary_idx, legacy_hs_mode, legacy_switch_mode, slot_ary);
        }

#ifdef	SHOW_TIME
		timeMark[ idx ] = "ChnDisc";
		gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

		if (!frcRsrcs.empty()) {
#ifdef	dbg
 std::cout << std::endl << "****** DisConnection type ******"  << std::endl;
#endif
			Core::SitelessHwResource nsRsrc;
			Core::Register &reg(hwc.getRegister());
			for(Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				reg.setResource(nsRsrc); // Point to force resources.
				if (settling_time != 0)
					reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, ((int)settling_time)); // Post delay into SmartMatrix fifo.
				reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Open the Matrix Force path.
				Core::HwStatus::TagPtr tag(reg.getTag(0));
				tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
				hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
			} // the UTL_DelayManager is linked to the HWContext.usDelay();

			// ***************
			for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
				int instance(qfviIndexer->GetPinInstance( *piter ));
				QFVIprMtxPRState->SetCache (instance, 0);
#ifdef	dbg
  std::cout << std::hex << "pin_state = " << QFVIprMtxPRState->GetCache (instance) << std::dec << "  instance = " << instance  << std::endl;
#endif
			}

			if (!slaveTable.empty())
			for(int i(0); i < slaveTable.size(); ++i) {
				int slaveRid = slaveTable[i] & 0xffff;
				const Core::ResourceItem &slvHfRtm(rMgr.getResourceItem(slaveRid));
				int iRelId = slvHfRtm.getInstrRelativeId();
				int instance(Phoenix::QFVI_MatrixDefines::calcChanId(iRelId));
				instance += (slvHfRtm.getInstrInfo().getInstanceIndex() * Phoenix::QFVI_MatrixDefines::ChanSize);
				QFVIprMtxPRState->SetCache (instance, 0);
#ifdef	dbg
  std::cout << "iRelID_slaveTable = " <<  iRelId  << "  slaveRid = " << slaveRid <<  "  instance = " << instance << std::hex << "  pin_state = " << QFVIprMtxPRState->GetCache (instance) << std::dec << std::endl;
#endif
			}

		settling_time = 0; // Matrix/relay fifo handles the delay.
		}
    }
    else {  // Connection type.

#ifdef	dbg
  std::cout << std::endl << "*********** Connection type ***********" << std::endl;
#endif
		if (!mtxRelayData.empty()) {
			// Open "other" Matrix paths prior to connecting Instrument to Matrix.
			Core::SitelessHwResource nsRsrc;
			Core::Register &reg(hwc.getRegister());   // Open sense first.
			for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				reg.setResource(nsRsrc); // Point to force resources.
				 for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
					tmpRsrc  = valItr.getResource();
					tmpRsrc &= dconRsrcs;
					if (tmpRsrc.any()) { // Local mode pin Sense paths to open.
						reg.setResource(tmpRsrc); 
						int openRlys(valItr.data() & 0xff00); // OpenData = program control with data = 0.
						reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
					}
					tmpRsrc  = valItr.getResource();
					tmpRsrc -= dconRsrcs;
					if (tmpRsrc.any()) { // Active sense pins, needing other paths open.
						reg.setResource(tmpRsrc); 
						int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
						reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
					}
				}
				reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
				if (!nsRsrc.hasIntersect(frcRsrcs)) { // If no force pins, need to add the tag.
					Core::HwStatus::TagPtr tag(reg.getTag(0));
					tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
					hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
				}
			}

			for(Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
#ifdef	dbg
  std::cout << " ***** frcRsrcs  enter ***** " << std::endl;
#endif
				for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
					tmpRsrc  = valItr.getResource();
					tmpRsrc &= dconRsrcs;
					bool VMeaspath = false, ActivePath = false;

					if (tmpRsrc.any()) { // VMeas pins to open Force paths.
						reg.setResource(tmpRsrc); 
						int openRlys(valItr.data() & 0xff00); // OpenData = program control with data = 0.
						reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
						VMeaspath = true;
					}
					tmpRsrc  = valItr.getResource();
					tmpRsrc -= dconRsrcs;
					if (tmpRsrc.any()) { // Active force pins, needing other paths open.
						reg.setResource(valItr.getResource()); // Point to all force rsrcs.
						int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
						reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
						ActivePath = true;
					}
#ifdef	dbg
  std::cout << " ***** frcRsrcs  open relays ***** " << std::endl;
#endif
					// ***************
					for(std::map<int,int>::iterator it = cacheTable.begin(); it != cacheTable.end(); ++it) {
						int instance = it->first;
						int openRlys = it->second;
						int reldat = (openRlys >>1) & 0x3f;
						unsigned int pin_state = QFVIprMtxPRState->GetCache (instance);
						if (VMeaspath){
							openRlys = (reldat << 6) | reldat;
							pin_state &= ~openRlys;
						}
						if (ActivePath){
							openRlys = (reldat << 6) | reldat;
							pin_state &= openRlys;
						}
						QFVIprMtxPRState->SetCache(instance,pin_state);
#ifdef	dbg
  std::cout  << "VMeaspath = " <<  VMeaspath <<  "  ActivePath = " << ActivePath << std::hex  <<  "  openRlys = " << it->second  <<  "  openRlys_aft = " << openRlys << "  reldat = " <<  reldat << "  pin_state = " << pin_state << std::dec <<  "  instance = " << instance  << std::endl;
#endif
					}
				}
				Core::HwStatus::TagPtr tag(reg.getTag(0));
				tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
				hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
			}

			// Wait for SmartMatrix Relays to open before changing instrument setting.
			hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
		}
#ifdef	dbg
  std::cout << std::endl;
#endif

#ifdef	SHOW_TIME
		timeMark[ idx ] = "MtxDely";
		gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

        QFVI_CONNECTION_MODE    legacy_hs_mode;
        ::QFVI_SWITCH_MODE      legacy_switch_mode;
        VI_CONNECT_MODE         hs_mode;
        UTL::VI_SWITCH_MODE     switch_mode;
        VISwitchModeM1D         switch_mode_m1d;

        // Check to see if the connect mode and switch mode are scalar values.
        // In that case we can use the parallel legacy API.
        if (QFVIPRSwitchMode->GetScalar (pins, switch_mode_m1d) &&
            st.HSMode.GetDataConfig() == SV_SCALAR_S) {
            // Convert the connect mode:
            hs_mode = st.HSMode.GetScalarValue();
            if (hs_mode == VI_MODE_REMOTE)
                legacy_hs_mode = QFVI_REMOTE;
            else if (hs_mode == VI_MODE_VM)
                legacy_hs_mode = QFVI_VM;
            else
                legacy_hs_mode = QFVI_LOCAL;

            // Convert the switch mode:
            switch_mode = switch_mode_m1d.GetScalarValue();
            if (switch_mode == VI_SWITCH_HOT)
                legacy_switch_mode = QFVI_SWITCH_MODE_NO_CHANGE; //QFVI_HOT_SWITCH;
            else
                legacy_switch_mode = QFVI_GATE_SWITCH;

            // Build the channel&slot arrays and update the cache:
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                int instance(qfviIndexer->GetPinInstance( *piter ));
                if (!QFVIPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                    !QFVIPRConnectPath->IsRedundant (instance, VI_TO_DUT)) {
                    QFVIPRHSConnectMode->SetCache (instance, hs_mode);
                    QFVIPRConnectPath->SetCache (instance, VI_TO_DUT);

                    chan_ary[ary_idx] = (UINT)mapToQfviBoardChannel( piter );
                    slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
                    ary_idx++;

                    // Accumulate the settling time:
                    get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);
                }
            }
#ifdef	SHOW_TIME
			settlingTime = settling_time;
			timeMark[ idx ] = "ChnCalc";
			gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

            // Update the HW:
            if (ary_idx) {
                //              for (int i = 0; i< ary_idx; i++)
                //                 	Qfvi->Connect (slot_ary[i], chan_ary[i], legacy_hs_mode, legacy_switch_mode);
                Qfvi->ConnectM (chan_ary, ary_idx, legacy_hs_mode, legacy_switch_mode, slot_ary);
            }
        }
        else {  // non-scalar

            utl_IPinMLIter piter;
            utl_IREnumM1DIter hsmiter (st.HSMode, piter);
            utl_IREnumM1DIter smiter  (switch_mode_m1d, piter);
            for(piter = pins.Begin(); !piter.End(); ++piter) { 
                int instance(qfviIndexer->GetPinInstance( *piter ));
                VI_CONNECT_MODE hs_mode = (VI_CONNECT_MODE)*hsmiter;
                if (!QFVIPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                    !QFVIPRConnectPath->IsRedundant (instance, VI_TO_DUT)) {
                    // Convert the connect mode:
                    if (hs_mode == VI_MODE_REMOTE)
                        legacy_hs_mode = QFVI_REMOTE;
                    else if (hs_mode == VI_MODE_VM)
                        legacy_hs_mode = QFVI_VM;
                    else
                        legacy_hs_mode = QFVI_LOCAL;

                    // Convert the switch mode:
                    switch_mode = (UTL::VI_SWITCH_MODE)*smiter;
                    if (switch_mode == VI_SWITCH_HOT)
                        legacy_switch_mode = QFVI_SWITCH_MODE_NO_CHANGE; //QFVI_HOT_SWITCH;
                    else
                        legacy_switch_mode = QFVI_GATE_SWITCH;
                    // ++
                    UINT channel = mapToQfviBoardChannel( piter );
                    UINT slot    = (*piter).GetBoardSlot();

                    // Update the HW:
                    Qfvi->Connect (slot, channel, legacy_hs_mode, legacy_switch_mode);

                    // Update the cache:
                    QFVIPRHSConnectMode->SetCache (instance, hs_mode);
                    QFVIPRConnectPath->SetCache (instance, VI_TO_DUT);

                    // Accumulate the settling time:
                    get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);
                }
            }
#ifdef	SHOW_TIME
			settlingTime = settling_time;
			gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

        } // end non-scalar

#ifdef	SHOW_TIME
		timeMark[ idx ] = "ChnConn";
		gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

		if (!mtxRelayData.empty()) { // Has SmartMatrix setup.
			Core::SitelessHwResource nsRsrc;
			Core::Register &reg(hwc.getRegister());
			if (settling_time != 0) {
				tmpRsrc  = frcRsrcs;
				tmpRsrc |= snsRsrcs;
				for(Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
					reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.
					reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, ((int)settling_time)); // Post delay into SmartMatrix fifo.
				}
			}
#ifdef	dbg
  std::cout << " ***** frcRsrcs  close relays ***** " << std::endl;
#endif
            // Assure force path connection is complete prior to closing sense path.
			tmpRsrc  = frcRsrcs;
			tmpRsrc -= dconRsrcs;
			for(Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
					reg.setResource(valItr.getResource()); // Point to force side.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.

					// ******
					for(std::map<int,int>::iterator it = cacheTable.begin(); it != cacheTable.end(); ++it) {
						int instance  = it->first;
						int closeRlys = it->second;
						int reldat = (closeRlys >>1) & 0x3f;
						unsigned int pin_state = QFVIprMtxPRState->GetCache (instance);
						closeRlys = (reldat << 6) + reldat;
						pin_state |= closeRlys;
						QFVIprMtxPRState->SetCache(instance,pin_state);
#ifdef	dbg
  std::cout << std::hex <<  "valItr.data = " << valItr.data()  <<  "  closeRlys = " << it->second << "  reldat = " <<  reldat  << "  pin_state = " << pin_state << std::dec <<  "  instance = " << instance << std::endl;
#endif
 					}
				}
				reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Post a fifo wait for force connection settling.
			}
			for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				tmpRsrc  = nsRsrc;
				tmpRsrc -= dconRsrcs; // Subtract disconnect sense resources.
				if (tmpRsrc.empty())
					reg.setResource(nsRsrc); // Assure segment is referenced for tag.
				else // only program active sense resources.
					for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
						reg.setResource(valItr.getResource()); // Point to sense side.
						reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.
					}
				// Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
				Core::HwStatus::TagPtr tag(reg.getTag(0));
				tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
				hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
			} // the UTL_DelayManager is linked to the HWContext.usDelay();
			settling_time = 0; // Matrix/relay fifo handles the delay.
		}
#ifdef	dbg
  std::cout << " ***** End of connect section *****" << std::endl;
#endif
    } // End of connect section.

#ifdef	SHOW_TIME
	timeMark[ idx ] = "MtxDely";
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

    //back to Gate On state
    if (!frcRsrcs.empty() || !snsRsrcs.empty())
    {
    	utl_IREnumM1DIter modeIter (st.HSMode, pinIter);
    	for(pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    	{
    		UINT chan = mapToQfviBoardChannel(pinIter);
    		UINT slot = (*pinIter).GetBoardSlot();
    		int instance = qfviIndexer->GetPinInstance( *pinIter );

    		VI_CONNECT_MODE mode((VI_CONNECT_MODE)*modeIter);
//    		utl_IRWBoolM1DIter connectedIter(connected, pinIter);
//    		if ((*gateStateIter == VI_GATE_ON) && (mode != VI_MODE_VM) && !(*connectedIter))
       		if ((QFVIPRGateState->GetCache( instance ) == VI_GATE_ON) && (mode != VI_MODE_VM))
    			Qfvi->GateOn(slot, chan);
    	}
    }

#ifdef	SHOW_TIME
	timeMark[ idx ] = "GateRst";
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif

    // Queue a settling delay:
    if (settling_time != 0)
        DelayManager->QueueSystemDelay (settling_time * 1e-6); //us -> s

#if 0
#ifdef	SHOW_TIME
	gettimeofday( &elapsedTime[ idx++ ], NULL );
#endif
#endif

    delete[] chan_ary;
    delete[] slot_ary;
    cacheTable.clear();

#ifdef	SHOW_TIME
#if 0
	printf( "\n\t  #########  ElapsedTimes : %s : Settling time %9.6f \n", 
			disconnect ? "DISCONNECT" : "CONNECT", settlingTime );
	double	prevTime = 0.0;	
	for ( int num = 0; num < idx; num++ )
	{
		double testTime = (double)( elapsedTime[ num ].tv_sec - startTime.tv_sec ) 
								+ (double( elapsedTime[ num ].tv_usec - startTime.tv_usec ) * 1e-6); 
		printf( "\t\t %3d : Accum Time %9.6f  :  Incr %9.6f\n", num + 1, testTime, testTime - prevTime ); 
		prevTime = testTime;
	}
#else
#if 0
	if ( ! disconnect )
		printf( "\n" );
#endif
	printf( "%-12s : num chans %3d : incr ", 
			disconnect ? "DISCONNECT" : "CONNECT", numChannels );
	double	prevTime = 0.0;	
	double	testTime = 0.0;	
	for ( int num = 0; num < idx; num++ )
	{
		testTime = (double)( elapsedTime[ num ].tv_sec - startTime.tv_sec ) 
								+ (double( elapsedTime[ num ].tv_usec - startTime.tv_usec ) * 1e-6); 
		printf( "%-8s %9.6f :: ", timeMark[ num ].c_str(), testTime - prevTime ); 
		prevTime = testTime;
	}
	printf( " Total Time %9.6f\n", testTime );
#if 0
	printf( "  ==>> %-12s : Settling time %9.6f \n", 
			disconnect ? "DISCONNECT" : "CONNECT", settlingTime );
#endif
	if ( disconnect )
		printf( "\n" );
#endif
#endif

}//end connect setup Write


class QFVI_PR_GATE_TIME : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_GATE_TIME ( int maxResources ) :
    UTL_PROPERTY_FLOAT_PM1D (
    		VI_PR_GATE_TIME, UTL_PROPERTY_CACHE_ONLY,
            maxResources, QFVI_MIN_GATE_TIME, *qfviIndexer) {}

    void GetConstraints (double& min, double& max) const
    {
      min = QFVI_MIN_GATE_TIME;
      max = QFVI_MAX_GATE_TIME;
    }

//    void Write (const utl_IPinML& pins, const FloatM1D& value);

} *QFVIPRGateTime;


class QFVI_PR_GATE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_MODE>
{
public:
    QFVI_PR_GATE_MODE ( int maxResources ) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_MODE> (
        	VI_PR_GATE_MODE, UTL_PROPERTY_CACHE_ONLY,
            maxResources, UTL::VI_GATE_NO_AUTO_OFF, *qfviIndexer)
    {
        AddConstraint(UTL::VI_GATE_NO_AUTO_OFF);
        AddConstraint(UTL::VI_GATE_TRIGGERED);
    }

} *QFVIPRGateMode;


////////////////////////////////////////////////////////////////////////////////
// Trigger properties

class QFVI_PR_MEASURE_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    QFVI_PR_MEASURE_TRIGGER_STATUS_START( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
        	VI_PR_MEASURE_TRIGGER_STATUS_START,
            UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF, *qfviIndexer)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }
} *QFVIPRMeasureTrigStatusStart;


class QFVI_PR_MEASURE_TRIGGER_SYNCREF_START: public UTL_PROPERTY_STRING_PM1D
{
public:
    QFVI_PR_MEASURE_TRIGGER_SYNCREF_START( int maxResources ):
        UTL_PROPERTY_STRING_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_START,
			UTL_PROPERTY_CACHE_ONLY, maxResources, "", *qfviIndexer) {}

} *QFVIPRMeasureTrigSyncRefStart;

// ---- ??? ---
class QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START: public UTL_PROPERTY_INT_PM1D
{
public:
    QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START( int maxResources ):
    	UTL_PROPERTY_INT_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,
            UTL_PROPERTY_CACHE_ONLY, maxResources, -1, *qfviIndexer) {}

} *QFVIPRMeasureTrigSyncRefLineStart;


class QFVI_PR_MEASURE_TRIGGER_STATUS_STEP: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    QFVI_PR_MEASURE_TRIGGER_STATUS_STEP( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
        	VI_PR_MEASURE_TRIGGER_STATUS_STEP,
            UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF, *qfviIndexer)
    {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
    }
} *QFVIPRMeasureTrigStatusStep;


class QFVI_PR_MEASURE_TRIGGER_SYNCREF_STEP: public UTL_PROPERTY_STRING_PM1D
{
public:
    QFVI_PR_MEASURE_TRIGGER_SYNCREF_STEP( int maxResources ):
        UTL_PROPERTY_STRING_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
		    UTL_PROPERTY_CACHE_ONLY, maxResources, "", *qfviIndexer) {}

} *QFVIPRMeasureTrigSyncRefStep;

// ---- ??? ---
class QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP: public UTL_PROPERTY_INT_PM1D
{
public:
    QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP( int maxResources ):
    	UTL_PROPERTY_INT_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,
			UTL_PROPERTY_CACHE_ONLY, maxResources, -1, *qfviIndexer) {}

} *QFVIPRMeasureTrigSyncRefLineStep;


// ?????
class QFVI_PR_SOURCE_TRIGGER_STATUS_GATE: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    QFVI_PR_SOURCE_TRIGGER_STATUS_GATE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (VI_PR_SOURCE_TRIGGER_STATUS_GATE,
			UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF, *qfviIndexer)
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
} *QFVIPRSourceTrigStatusGate;


// ?????
class QFVI_PR_SOURCE_TRIGGER_SYNCREF_GATE: public UTL_PROPERTY_STRING_PM1D
{
public:
	QFVI_PR_SOURCE_TRIGGER_SYNCREF_GATE( int maxResources ):
        UTL_PROPERTY_STRING_PM1D (VI_PR_SOURCE_TRIGGER_SYNCREF_GATE,
			UTL_PROPERTY_CACHE_ONLY, maxResources, "", *qfviIndexer) {}

#if 0
    bool Validate (const utl_IPinML& pins, const StringM1D& syncRef) const
    {
       bool isValid = true;

       // TBD: need to implement the SyncRef validation per pin here

       return isValid;
    }

    bool Validate (int hw_type, const StringM& syncRef) const
    {
       bool isValid = true;

       // TBD: Need to implement the SyncRef validation for hw_type here

       return isValid;
    }
#endif

} *QFVIPRSourceTrigSyncRefGate;


class QFVI_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_TRIGGER_CONNECT() :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QFVI_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type = st.Type;
    switch (st.Task)
    {
    	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP)
            	return true;
    	case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
            if (type == VI_TRIGGER_GATE)
                return true;
    	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported trigger",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

#if 0
bool QFVI_PR_TRIGGER_CONNECT::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type = st.Type;
    switch (st.Task)
    {
    	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP)
            	return true;
    	case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
        	return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported trigger",
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}
#endif

void QFVI_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;

    const VI_TRIGGER_TYPE 	type = st.Type;
//    const StringS&          syncRef(st.SyncRef); // only scalar value from the structure
    const StringS 			empty_str("");
    utl_IPinMLIter   		piter;

	// Update the cache:
    switch (st.Task)
    {
    	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        {
    		utl_IRIntM1DIter liter (st.SyncRefLine, piter);
        	if (type == VI_TRIGGER_START)
           		for (piter = pins.Begin(); !piter.End(); piter++)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                    QFVIPRMeasureTrigStatusStart->SetCache		(instance, CONNECT_ON);
                    QFVIPRMeasureTrigStatusStep->SetCache		(instance, CONNECT_OFF);
                    QFVIPRMeasureTrigSyncRefStart->SetCache		(instance, st.SyncRef);
                    QFVIPRMeasureTrigSyncRefStep->SetCache		(instance, empty_str);
                    QFVIPRMeasureTrigSyncRefLineStart->SetCache	(instance, *liter);
                    QFVIPRMeasureTrigSyncRefLineStep->SetCache	(instance, -1);
                }
            else
           		for (piter = pins.Begin(); !piter.End(); piter++)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                    QFVIPRMeasureTrigStatusStep->SetCache		(instance, CONNECT_ON);
                    QFVIPRMeasureTrigStatusStart->SetCache		(instance, CONNECT_OFF);
                    QFVIPRMeasureTrigSyncRefStep->SetCache		(instance, st.SyncRef);
                    QFVIPRMeasureTrigSyncRefStart->SetCache		(instance, empty_str);
                    QFVIPRMeasureTrigSyncRefLineStep->SetCache	(instance, *liter);
                    QFVIPRMeasureTrigSyncRefLineStart->SetCache	(instance, -1);
                }
        	break;
        }
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START)
           		for (piter = pins.Begin(); !piter.End(); piter++)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                    QFVIPRMeasureTrigStatusStart->SetCache		(instance, CONNECT_OFF);
                    QFVIPRMeasureTrigSyncRefStart->SetCache		(instance, empty_str);
                    QFVIPRMeasureTrigSyncRefLineStart->SetCache	(instance, -1);
                }
            else
           		for (piter = pins.Begin(); !piter.End(); piter++)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                    QFVIPRMeasureTrigStatusStep->SetCache		(instance, CONNECT_OFF);
                    QFVIPRMeasureTrigSyncRefStep->SetCache		(instance, empty_str);
                    QFVIPRMeasureTrigSyncRefLineStep->SetCache	(instance, -1);
                }
        	break;
    	case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    	  {
        	utl_IRIntM1DIter lineiter (st.SyncRefLine, piter);
        	if (type == VI_TRIGGER_GATE)
            for (piter = pins.Begin(); !piter.End(); piter++) {
                int instance = qfviIndexer->GetPinInstance( *piter );
                UINT channel = mapToQfviBoardChannel( piter );
                UINT slot    = (*piter).GetBoardSlot();
                if (!QFVIPRSourceTrigStatusGate->IsRedundant(instance, CONNECT_ON) ||
                    !QFVIPRSourceTrigSyncRefGate->IsRedundant(instance, st.SyncRef))
                {
                    //  set hardware to connect source trigger here for the start

                    VI_GATE_MODE gateMode = QFVIPRGateMode->GetCache(instance);
                	double gateTime = QFVIPRGateTime->GetCache(instance);

                    int line(*lineiter);
    				STISTATUS status = STISTATUS_OK;
                    if (gateMode == UTL::VI_GATE_NO_AUTO_OFF)
                      {
                          status = Qfvi->PulseSetup (slot, channel, gateTime, QFVI_SYNCBUS, QFVI_EDGE, (::SYNCBUS_LINE)line);
                      }
                    else  if (gateMode == UTL::VI_GATE_TRIGGERED)
                      {
                    	status = Qfvi->PulseSetup (slot, channel, gateTime, QFVI_SYNCBUS, QFVI_EDGE, (::SYNCBUS_LINE)line);
                      }

    				if ( STISTATUS_ERROR == status )
    				{
    					UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to PulseSetup function in legacy driver failed",
    									*((const utl_PinSRec*)piter), UTL_VOID,
    									__FILE__, __LINE__);
    				}

                    // update the cache
                	QFVIPRSourceTrigStatusGate->SetCache(instance, CONNECT_ON);
                	QFVIPRSourceTrigSyncRefGate->SetCache(instance, st.SyncRef);
                }
            }
        	break;
    	  }
    	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_GATE)
            for (piter = pins.Begin(); !piter.End(); piter++) {
                int instance = qfviIndexer->GetPinInstance( *piter );
//                UINT channel = mapToQfviBoardChannel( piter );
//                UINT slot = (*piter).GetBoardSlot();
                if (!QFVIPRSourceTrigStatusGate->IsRedundant(instance, CONNECT_OFF) ||
                    !QFVIPRSourceTrigSyncRefGate->IsRedundant(instance, empty_str))
                {
                    // update the cache
                	QFVIPRSourceTrigStatusGate->SetCache(instance, CONNECT_OFF);
                	QFVIPRSourceTrigSyncRefGate->SetCache(instance, empty_str);
                }
            }
        	break;
    }
}


////////////////////////////////////////////////////////////////////////////////
// Compensation properties

class QFVI_PR_COMPENSATIONV_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
    QFVI_PR_COMPENSATIONV_TYPE ( int maxResources ):
    	UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> (
        	VI_PR_COMPENSATIONV_TYPE, UTL_PROPERTY_CACHE_ONLY,
            maxResources, VI_COMP_MIN_OVERSHOOT, *qfviIndexer)
	{
    	AddConstraint(VI_COMP_MIN_RISE_TIME);     // NOT SUPPORT, but should not fault
        AddConstraint(VI_COMP_MIN_SETTLING_TIME);
        AddConstraint(VI_COMP_MIN_OVERSHOOT);
    }
} *QFVIPRCompensationVType;


class QFVI_PR_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
// This property is a noop but caching the user value.
{
public:
    QFVI_PR_COMPENSATIONV_CLOAD ( int maxResources ):
    	UTL_PROPERTY_FLOAT_PM1D (VI_PR_COMPENSATIONV_CLOAD,
        						 UTL_PROPERTY_CACHE_ONLY,
        						 maxResources, 0, *qfviIndexer) {}

    void GetConstraints (double& min, double& max) const
    {min = 0; max = DBL_MAX; }
} *QFVIPRCompensationVCLoad;


////////////////////////////////////////////////////////////////////////////////
//              Ripple
class QFVI_PR_RIPPLE_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>
{
public:
	QFVI_PR_RIPPLE_CONNECT_PATH (int maxResources):
        UTL_PROPERTY_ENUM_PM1D <UTL::VI_RIPPLE_CONNECT_PATH> (
			VI_PR_RIPPLE_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxResources, VI_RIPPLE_DISCONNECTED, *qfviIndexer)
        {
        AddConstraint(VI_RIPPLE_TO_DUT);
        AddConstraint(VI_RIPPLE_DISCONNECTED);
        }
} *QFVIPRRippleConnectPath;


class QFVI_PR_RIPPLE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>
{
public:
	QFVI_PR_RIPPLE_MODE (int maxResources)
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE> (
			  VI_PR_RIPPLE_MODE, UTL_PROPERTY_CACHE_ONLY, maxResources, VI_RIPPLE_INVERTED, *qfviIndexer)
        {
        AddConstraint(VI_RIPPLE_INVERTED);
        }
} *QFVIPRRippleMode;

class QFVI_PR_RIPPLE_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_RIPPLE_GAIN (int maxResources):
	 UTL_PROPERTY_FLOAT_PM1D (VI_PR_RIPPLE_GAIN, UTL_PROPERTY_CACHE_ONLY, maxResources, 1, *qfviIndexer) {}
    void GetConstraints (double& min, double& max) const { min = 1; max = 1;}
    //no write this is always -1 (1 and inverted)
} *QFVIPRRippleGain;



////////////////////////////////////////////////////
//       Ripple  Connection
//--------------------------------------------------
class QFVI_PR_CONNECT_RIPPLE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_CONNECT_RIPPLE_SETUP ():
        UTL_PROPERTY_STRUCT_PINML(VI_PR_CONNECT_RIPPLE_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QFVI_PR_CONNECT_RIPPLE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
	if ( st.Task == UTL_VI_CONNECT_RIPPLE_TASK )
	{
		if ( !QFVIPropMan->ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH, pins, st.Path) ||
			!QFVIPropMan->ValidateProperty(VI_PR_RIPPLE_MODE, pins, st.Mode) )
			return false;
		return true;
	}
	if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )
		return true;
	else
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Unsupported API (QFVI_PR_CONNECT_RIPPLE_SETUP)",
						NO_SITES,
						UTL_VOID,
						__FILE__, __LINE__);
		return false;
	}

	return true;
}

#if 0
bool QFVI_PR_CONNECT_RIPPLE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	if ( DEBUG_FLAG )	printf("QFVI_PR_CONNECT_RIPPLE_SETUP Validate hdw type \n ");
	const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
	bool isValid = true;

	if ( st.Task == UTL_VI_CONNECT_RIPPLE_TASK )
	{
		const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
		if ( DEBUG_FLAG )	printf("QFVI_PR_CONNECT_RIPPLE_SETUP inside validate HW_TYPE st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK \n");
		if ( !QFVIPRRippleConnectPath->Validate(hw_type, st.Path[pin_index]) ||
				!QFVIPRRippleMode->Validate(hw_type, st.Mode[pin_index]) )
			return false;
		return true;
	}
	if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )
	{
		//Nothing to validate here
		return true;
	}
	else
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Unsupported API (QFVI_PR_CONNECT_RIPPLE_SETUP)",
						NO_SITES,
						UTL_VOID,
						__FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void  QFVI_PR_CONNECT_RIPPLE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
	if ( DEBUG_FLAG )printf("inside QFVI_PR_CONNECT_RIPPLE_SETUP::Write \n");
	utl_IPinMLIter piter;

	if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )
		for ( piter = pins.Begin() ; !piter.End() ; piter++ )
		{
			UINT slot       = (*piter).GetBoardSlot();
			UINT channel    = mapToQfviBoardChannel( piter );
			int instance    = qfviIndexer->GetPinInstance( *piter );
			Qfvi->DisconnectModulation (slot, channel);
			QFVIPRRippleConnectPath->SetCache(instance, VI_RIPPLE_DISCONNECTED);
		} //piter
	else
		for ( piter = pins.Begin() ; !piter.End() ; piter++ )
		{
			UINT slot       = (*piter).GetBoardSlot();
			UINT channel    = mapToQfviBoardChannel( piter );
			int instance    = qfviIndexer->GetPinInstance( *piter );

			if ( STISTATUS_ERROR == Qfvi->ConnectModulation (slot, channel) )
			{
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL,
								"In ganging mode VI.ConnectRipple can be called only for master channel",
								*((const utl_PinSRec*)piter), UTL_VOID,
								__FILE__, __LINE__);
				continue;
			}
			QFVIPRRippleConnectPath->SetCache(instance, VI_RIPPLE_TO_DUT);
		} //for ( piter = pins.Begin() ; !piter.End() ; piter++ )
} // void  QFVI_PR_CONNECT_RIPPLE_SETUP::Write (const utl_IPinML&, const UTL_GENERIC_STRUCT&)


////////////////////////////////////////////////////////////////////////////////
// Rail properties

//-----------------
class QFVI_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_VRAIL_MAX ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MAX,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			 maxResources, QFVI_ZERO_MAX_VOLTAGE, *qfviIndexer ) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	  		int  instance = qfviIndexer->GetPinInstance( *pinItr );
	  		double configV = QFVIPRConfigV->GetCache( instance );

	    	*minItr = -configV;
        	*maxItr = configV;
    	}
	}
} *QFVIPRVRailMax;


//---------------
class QFVI_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_VRAIL_MIN ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MIN,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			 maxResources, QFVI_ZERO_MIN_VOLTAGE, *qfviIndexer ) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	  		int  instance = qfviIndexer->GetPinInstance( *pinItr );
	  		double configV = QFVIPRConfigV->GetCache( instance );

	    	*minItr = -configV;
        	*maxItr = configV;
    	}
	}
} *QFVIPRVRailMin;

class QFVI_PR_VRAIL_AUTO_ENABLED: public UTL_PROPERTY_BOOL_PM1D
{
public:
	QFVI_PR_VRAIL_AUTO_ENABLED ( int maxResources)
		: UTL_PROPERTY_BOOL_PM1D (VI_PR_RAILS_AUTO_ENABLED,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
				 maxResources, true, *qfviIndexer ) {}
} *QFVIPRVRailAuto;

class QFVI_PR_RAILS_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RAILS_MODE>
{
public:
	QFVI_PR_RAILS_MODE (  int maxResources )
		: UTL_PROPERTY_ENUM_PM1D<UTL::VI_RAILS_MODE>
			(VI_PR_RAILS_MODE,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
			 maxResources, VI_RAILS_BALANCED, *qfviIndexer )
	{
		AddConstraint (VI_RAILS_POSITIVE);
		AddConstraint (VI_RAILS_NEGATIVE);
		AddConstraint (VI_RAILS_BALANCED);
	}
} *QFVIPRRailsMode;

////////////////////////////////////////////////////////////////////////////////
// Force properties

class QFVI_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
    QFVI_PR_FORCE_TYPE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (VI_PR_FORCE_TYPE,
		    UTL_PROPERTY_CACHE_ONLY, maxResources, VI_FORCE_V, *qfviIndexer)
        {
            AddConstraint(VI_FORCE_V);
            AddConstraint(VI_FORCE_I);
        }
} *QFVIPRForceType;


class QFVI_PR_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
// We will use this class
// for the force voltage range, force voltage value, and measure voltage range.
// The clamps depend on the measure range and the force value depends on the
// force range, but we are not going to code that in the constraints for
// performance reasons, because these constraints are not constant and we would
// end up with multiple pin loops in the setup properties. The user has direct
// access to the range and clamp constraints and in both cases it will be
// fine to do the tighter checks in the setup property - no tighter chek for the
// range and the clamps should be silent if overranged.
{
public:
    QFVI_PR_VRANGE (VI_PR prop_id, double init_value, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (prop_id,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
				  maxResources, init_value, *qfviIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	  		int  instance = qfviIndexer->GetPinInstance( *pinItr );
	  		double configV = QFVIPRConfigV->GetCache( instance );

	    	*minItr = -configV;
        	*maxItr = configV;
    	}
	}

    void GetConstraints (int hw_type, double& min, double& max) const
    {
        min = QFVI_MIN_VOLTAGE * MAX_CHANNEL_PER_BOARD;
        max = QFVI_MAX_VOLTAGE * MAX_CHANNEL_PER_BOARD;
    }

} 	*QFVIPRVForce, *QFVIPRVForceRange, *QFVIPRMeasureVRange;


class QFVI_PR_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_VCLAMP_MAX (VI_PR prop_id, double init_value, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (prop_id,
            	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
            			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
				   maxResources, init_value, *qfviIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	    	*minItr = 0;
        	*maxItr = QFVIPRConfigV->GetCache( qfviIndexer->GetPinInstance( *pinItr ) );
    	}
	}
} 	*QFVIPRVClampMax;


class QFVI_PR_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_VCLAMP_MIN (VI_PR prop_id, double init_value, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (prop_id,
            	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
            			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
				   maxResources, init_value, *qfviIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	    	*minItr = -QFVIPRConfigV->GetCache( qfviIndexer->GetPinInstance( *pinItr ) );
        	*maxItr = 0;
    	}
	}
} 	*QFVIPRVClampMin;

//tmankuly
class QFVI_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
// for the force current range, the force current value, and the measure current
// range.
// The clamps depend on the measure range and the force value depends on the
// force range, but we are not going to code that in the constraints for
// performance reasons, because these constraints are not constant and we would
// end up with multiple pin loops in the setup properties. The user has direct
// access to the range and clamp constraints and in both cases it will be
// fine to do the tighter checks in the setup property - no tighter chek for the
// range and the clamps should be silent if overranged.
{
public:
    QFVI_PR_IRANGE (VI_PR prop_id, double init_value, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (prop_id,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
				   maxResources, init_value, *qfviIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	  		double configI = QFVIPRConfigI->GetCache( qfviIndexer->GetPinInstance( *pinItr ) );
	    	*minItr = -configI;
        	*maxItr = configI;
    	}
	}

    void GetConstraints (int hw_type, double& min, double& max) const
    {
        min = QFVI_MIN_CURRENT * MAX_CHANNEL_PER_BOARD;
        max = QFVI_MAX_CURRENT * MAX_CHANNEL_PER_BOARD;
	}

} 	*QFVIPRIForceRange, *QFVIPRMeasureIRange;


//    RegisterProperty (QFVIPRIForce 		= new QFVI_PR_IFORCE(0,	maxResources ));
class QFVI_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_IFORCE (double init_value, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_IFORCE, UTL_PROPERTY_CACHE_ONLY, maxResources, init_value, *qfviIndexer) {}

    void GetConstraints (double& min, double& max) const
    {
        min = QFVI_MIN_CURRENT * MAX_CHANNEL_PER_BOARD;
        max = QFVI_MAX_CURRENT * MAX_CHANNEL_PER_BOARD;
    }

} 	*QFVIPRIForce;


class QFVI_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
// The current clamps depend on the measure range in two ways:
// - Can't be bigger than it, but the desired behavior is that we are silent
// about it and restore the clamps when the range allows that.
// - Can't be closer to zero than 4% of the measure range.
{
public:
    QFVI_PR_ICLAMP_MIN ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D ( VI_PR_ICLAMP_MIN,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			 maxResources, QFVI_MIN_CURRENT, *qfviIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	    	*minItr = -QFVIPRConfigI->GetCache( qfviIndexer->GetPinInstance( *pinItr ) );
        	*maxItr = 0;
    	}
	}
} 	*QFVIPRIClampMin;


class QFVI_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
// The current clamps depend on the measure range in two ways:
// - Can't be bigger than it, but the desired behavior is that we are silent
// about it and restore the clamps when the range allows that.
// - Can't be closer to zero than 4% of the measure range.
{
public:
    QFVI_PR_ICLAMP_MAX ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D ( VI_PR_ICLAMP_MAX,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY
        			| UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			 maxResources, QFVI_MAX_CURRENT, *qfviIndexer ) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
		{
	    	*minItr = 0;
        	*maxItr = QFVIPRConfigI->GetCache( qfviIndexer->GetPinInstance( *pinItr ) );
    	}
	}
} 	*QFVIPRIClampMax;

class QFVI_PR_BANDWIDTH_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_BANDWIDTH_FREQUENCY ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_FREQUENCY,
    	                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY),
                                 maxResources, QFVI_MIN_BANDWIDTH, *qfviIndexer) {}

    void GetConstraints (double& min, double& max) const
    { min = QFVI_MIN_BANDWIDTH; max = QFVI_MAX_BANDWIDTH; }

    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);
    static double getActualFreq( double userFreq );
} *QFVIPRBandwidthFrequency;


static double VRangeList [] =
{
	  1.0,	//   QFVI_RANGE_1V,	only for Measure V Range
      2.5,	//   QFVI_RANGE_2P5V,
      5.0,	//   QFVI_RANGE_5V,
     10.0,	//   QFVI_RANGE_10V,
     25.0,	//   QFVI_RANGE_25V,
     60.0,	//   QFVI_RANGE_60V,
     9999	//	Last value
 };


class QFVI_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup.
// The current clamps are tied to the measure current range. If a value outside of that
// range is passed, the corresponding clamp will be set to the maximum possible absolute
// value for the range and if a higher range that can accommodate the clamp setting is
// selected later on, the correct clamp value will be set automatically. In other words, the
// driver will always try to accommodate the clamp setting while clamps, ranges and modes
// are being changed, and if it can not, it will use the maximum possible absolute value for the
// current range.
{
public:
    QFVI_PR_FORCEV_SETUP (UTL_PROPERTY_DESCRIPTION description) :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEV_SETUP, description) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static void TrimClamps (double& clamp_max, double& clamp_min, double irange);
    static void TrimClamps (double& clamp_max, double& clamp_min, double irange, bool positive, int multiplier = 1.0);
	static void SetIRange  (UINT slot, UINT channel, int instance, double user_range);
	static double getActualVRange( int instance, UINT channel, double userRange, bool fMeasure = false );
	static double getActualVRange( int instance, UINT channel, double userRange, double &multiplier,
									bool fMeasure = false );
	static double getVMultiplier( int instance, UINT channel );
};

class QFVI_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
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
    QFVI_PR_FORCEI_SETUP (UTL_PROPERTY_DESCRIPTION description) :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEI_SETUP, description) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static double getActualIRange( int instance, UINT channel, double userRange );
    static double getActualIRange( int instance, UINT channel, double userRange, double &multiplier );
    static double getIMultiplier( int instance, UINT channel );
    static bool checkVClamps( int instance, double vClampMin, double vClampMax, double multiplier );
};

// class QFVI_PR_FORCEV_SETUP implementation

double QFVI_PR_FORCEV_SETUP::getActualVRange( int instance, UINT channel, double userRange, bool fMeasure )
{
	double actualRange = 0.0;
    std::string strMode;
    UINT master;
    UINT num;
	double multiplier;
	int nStart = ( fMeasure ? 0 : 1 );	// 1.0V range only for MeasureVRange

	//	math is based on non-continuous settings so no nned to adjust table for it
    QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

    multiplier = QFVIGangInfoMap[ strMode ].MaxV / QFVI_MAX_VOLTAGE ;

    for ( int n = nStart; VRangeList[ n ] < 9999; n++ )
    {
    	actualRange = VRangeList[ n ] * multiplier;
    	if( userRange >= -actualRange && userRange <= actualRange )
    		break;
    }
    return actualRange;
}

double QFVI_PR_FORCEV_SETUP::getActualVRange( int instance, UINT channel, double userRange,
												double &multiplier, bool fMeasure )
{
	double actualRange = 0.0;
    std::string strMode;
    UINT master;
    UINT num;
	int nStart = ( fMeasure ? 0 : 1 );	// 1.0V range only for MeasureVRange

	//	math is based on non-continuous settings so no nned to adjust table for it
    QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

    multiplier = QFVIGangInfoMap[ strMode ].MaxV / QFVI_MAX_VOLTAGE ;

    for ( int n = nStart; VRangeList[ n ] < 9999; n++ )
    {
    	actualRange = VRangeList[ n ] * multiplier;
    	if( userRange >= -actualRange && userRange <= actualRange )
    		break;
    }
    return actualRange;
}

double QFVI_PR_FORCEV_SETUP::getVMultiplier( int instance, UINT channel )
{
    std::string strMode;
    UINT master;
    UINT num;

	//	math is based on non-continuous settings so no nned to adjust table for it
    QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

    return ( QFVIGangInfoMap[ strMode ].MaxV / QFVI_MAX_VOLTAGE );
}

bool QFVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins,
									 const UTL_GENERIC_STRUCT& value) const
// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    switch(st.Task)
    {
    	case UTL_VI_FORCEV_TASK:
        {
		//tmankuly
        	//if (!QFVIPropMan->ValidateProperty( VI_PR_VFORCE, pins, st.Vforce ) )
            	//return false;
		
		// Call this to check against the pin type constraints:
		if (!QFVIPRVForce->Validate(pins, st.Vforce))
            	return false;

			utl_IPinMLIter 	   piter;
        	utl_IRFloatM1DIter fviter (st.Vforce, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
                double force_value	= *fviter;

    			double bandwidth = QFVIPRBandwidthFrequency->GetCache( instance );
    			if( bandwidth > QFVI_MAX_BANDWIDTH_V )
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        				"Please at first set correct Bandwidth frequency value.",
        				*piter,
        				"Value", 						FloatS(bandwidth),
        				"Max constraint for ForceV", 	FloatS(QFVI_MAX_BANDWIDTH_V),
        				__FILE__, __LINE__);
					return false;
                }

    			if( !QFVIPRVRailAuto->GetCache( instance ) )
    			{
                    double rail_min		= QFVIPRVRailMin->GetCache( instance );
                    double rail_max		= QFVIPRVRailMax->GetCache( instance );
					if ( force_value < rail_min || force_value > rail_max )
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Force voltage out of rails range.",
							*piter,
							"Value", 		FloatS(force_value),
							"Minimum rail", FloatS(rail_min),
							"Maximum rail", FloatS(rail_max),
							__FILE__, __LINE__);
						return false;
					}
					if( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS )
					{
						UTL_ReportError (UTL_ERR_INVALID_SETUP,
							"CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
							NO_SITES, UTL_VOID,
							__FILE__, __LINE__);
						return false;
					}
    			}

				//	if this instance is in continuous mode, its Paired instance must be:
				//			*	in pulse mode;
				//			* 	or continuous mode using the same pgid;
				//	or do not allow this channel to either change or gate on
				if( is_QFVI_PHX && (QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS) )
				{
					if( QFVIPRConfigMode->GetCache (instPair ) == VI_CONFIG_CONTINUOUS )
					{
						if ( (PgidUsageMap[ instance ] != -1 ) && ( PgidUsageMap[ instance ] != PgidUsageMap[ instPair ] ) )
						{
							if (QFVIPRGateState->GetCache( instPair ) == VI_GATE_ON)
							{
								char msgBuff[ 128 ];
								strcpy( msgBuff, "Paired pin already Gated On in Continuous Mode but is not used with this pin" );
								PinML this_pin 	= UTL_GetPinMLFromPgid((*piter).GetPgid());
								PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
								UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msgBuff, this_pin, (*piter).GetSite(), other_pin, __FILE__, __LINE__);
								return false;
							}
						}
					}
				}
        	}
            break;
 		}
   		case UTL_VI_FORCEV_WITH_RANGE_TASK:
        {
			// Call this to check against the pin type constraints:
		//tmankuly
        	//if (!QFVIPropMan->ValidateProperty (VI_PR_VFORCE_RANGE, pins, st.Vrange))
            	//return false;
		
			// Call this to check against the pin type constraints:	
		if (!QFVIPRVForceRange->Validate(pins, st.Vrange))
            		return false;
		
		if (!QFVIPRVForce->Validate(pins, st.Vforce))
        	   	return false;



			// Check the force value against the range:
        	utl_IPinMLIter 	   piter;
        	utl_IRFloatM1DIter fviter (st.Vforce, piter);
        	utl_IRFloatM1DIter friter (st.Vrange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
                double force_value	= *fviter;
                double force_range 	= *friter;

    			double bandwidth = QFVIPRBandwidthFrequency->GetCache( instance );
    			if( bandwidth > QFVI_MAX_BANDWIDTH_V )
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        				"Please at first set correct Bandwidth frequency value.",
        				*piter,
        				"Value", 						FloatS(bandwidth),
        				"Max constraint for ForceV", 	FloatS(QFVI_MAX_BANDWIDTH_V),
        				__FILE__, __LINE__);
					return false;
                }

    			if( !QFVIPRVRailAuto->GetCache( instance ) )
                {
    				if( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS )
    				{
    					UTL_ReportError (UTL_ERR_INVALID_SETUP,
    						"CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
    						NO_SITES, UTL_VOID,
    						__FILE__, __LINE__);
    					return false;
    				}
                    double rail_min		= QFVIPRVRailMin->GetCache( instance );
                    double rail_max		= QFVIPRVRailMax->GetCache( instance );
					if ( force_value < rail_min || force_value > rail_max )
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Force voltage range out of rails.",
							*piter,
							"Range", 		FloatS(force_range),
							"Minimum rail", FloatS(rail_min),
							"Maximum rail", FloatS(rail_max),
							__FILE__, __LINE__);
						return false;
					}
                }

				//	if this instance is in continuous mode, its Paired instance must be:
				//			*	in pulse mode;
				//			* 	or continuous mode using the same pgid;
				//	or do not allow this channel to either change or gate on
				if( is_QFVI_PHX && (QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS) )
				{
					if( QFVIPRConfigMode->GetCache (instPair ) == VI_CONFIG_CONTINUOUS )
					{
						if ( (PgidUsageMap[ instance ] != -1 ) && ( PgidUsageMap[ instance ] != PgidUsageMap[ instPair ] ) )
						{
							if (QFVIPRGateState->GetCache( instPair ) == VI_GATE_ON)
							{
								char msgBuff[ 128 ];
								strcpy( msgBuff, "Paired pin already Gated On in Continuous Mode but is not used with this pin" );
								PinML this_pin 	= UTL_GetPinMLFromPgid((*piter).GetPgid());
								PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
								UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msgBuff, this_pin, (*piter).GetSite(), other_pin, __FILE__, __LINE__);
								return false;
							}
						}
					}
				}

    			if( fabs(force_value) > fabs(force_range) )
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Force voltage out of range.",
						*piter,
						"Value", 		FloatS(force_value),
                       	"Range", 		FloatS(force_range),
						__FILE__, __LINE__);
					return false;
				}
        	}
            break;
        }

    	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_VFORCE_RANGE, pins, st.Vrange))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_ICLAMP_MIN, pins, st.Iclampmin))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_ICLAMP_MAX, pins, st.Iclampmax))
            	//return false;
		
		
			// Call this to check against the pin type constraints:
          	if (!QFVIPRVForce->Validate(pins, st.Vforce))
	            	return false;
    		
		if (!QFVIPRVForceRange->Validate(pins, st.Vrange))
               		return false;
    		
		if (!QFVIPRIClampMin->Validate(pins, st.Iclampmin))
    		   	return false;
    		
		if (!QFVIPRIClampMax->Validate(pins, st.Iclampmax))
    		   	return false;

		

			// Check the force value against the range and the clamp spacing:
        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  fviter  (st.Vforce, piter);
        	utl_IRFloatM1DIter  friter  (st.Vrange, piter);
        	utl_IRFloatM1DIter  cmniter (st.Iclampmin, piter);
        	utl_IRFloatM1DIter  cmxiter (st.Iclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
				UINT 	channel  	= (*piter).GetBoardChannel();
                double force_value 	= *fviter;
                double force_range 	= *friter;
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;
                double rail_min		= QFVI_MIN_VOLTAGE;
                bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );

    			double bandwidth = QFVIPRBandwidthFrequency->GetCache( instance );
    			if( bandwidth > QFVI_MAX_BANDWIDTH_V )
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        				"Please at first set correct Bandwidth frequency value.",
        				*piter,
        				"Value", 						FloatS(bandwidth),
        				"Max constraint for ForceV", 	FloatS(QFVI_MAX_BANDWIDTH_V),
        				__FILE__, __LINE__);
					return false;
                }

    			if ( clamp_max <= clamp_min )
				{
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   		"Max clamp can't be less than Min clamp.",
                       	*piter,
                       	"Max Clamp", 	FloatS( clamp_max ),
                       	"Min Clamp",	FloatS( clamp_min ),
                   		__FILE__, __LINE__);
                	return false;
                }

                if( !QFVIPRVRailAuto->GetCache( instance ) )
				{
					if ( continuous )
					{
						UTL_ReportError (UTL_ERR_INVALID_SETUP,
							"CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return false;
					}
                    double rail_min		= QFVIPRVRailMin->GetCache( instance );
                    double rail_max		= QFVIPRVRailMax->GetCache( instance );
					if ( force_value < rail_min || force_value > rail_max )
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Force voltage range out of rails.",
							*piter,
							"Range", 		FloatS(force_range),
							"Minimum rail", FloatS(rail_min),
							"Maximum rail", FloatS(rail_max),
							__FILE__, __LINE__);
						return false;
					}
				}
				else if ( continuous )
				{
                   // Get Config mode
					std::string strMode;
					UINT master;
					UINT num;
					UINT paralleled = 0;
					UINT stacked  = 0;
					QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
							channel, continuous, strMode, master, num, paralleled, stacked );

					bool result = true;
					float 	minLimit = -QFVI_MAX_CURRENT_CONT;
					float 	maxLimit =  QFVI_MAX_CURRENT_CONT;

					if( is_QFVI_PHX )
					{
						minLimit = -FPVIx_MAX_CURRENT_CONT;
						maxLimit =  FPVIx_MAX_CURRENT_CONT;
					}
					maxLimit *= paralleled;
					minLimit *= paralleled;

					if ( clamp_min < minLimit )
					{
						clamp_min = minLimit;
					}
					if ( clamp_max > maxLimit )
					{
						clamp_max = maxLimit;
					}
				}

				//	if this instance is in continuous mode, its Paired instance must be:
				//			*	in pulse mode;
				//			* 	or continuous mode using the same pgid;
				//	or do not allow this channel to either change or gate on
				if( is_QFVI_PHX && (QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS) )
				{
					if( QFVIPRConfigMode->GetCache (instPair ) == VI_CONFIG_CONTINUOUS )
					{
						if ( (PgidUsageMap[ instance ] != -1 ) && ( PgidUsageMap[ instance ] != PgidUsageMap[ instPair ] ) )
						{
							if (QFVIPRGateState->GetCache( instPair ) == VI_GATE_ON)
							{
								char msgBuff[ 128 ];
								strcpy( msgBuff, "Paired pin already Gated On in Continuous Mode but is not used with this pin" );
								PinML this_pin 	= UTL_GetPinMLFromPgid((*piter).GetPgid());
								PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
								UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msgBuff, this_pin, (*piter).GetSite(), other_pin, __FILE__, __LINE__);
								return false;
							}
						}
					}
				}

				if( fabs(force_value) > fabs(force_range) )
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Force voltage out of range.",
						*piter,
						"Value", 		FloatS(force_value),
                       	"Range", 		FloatS(force_range),
						__FILE__, __LINE__);
					return false;
				}
            }
            break;
        }

    	case UTL_VI_SET_ICLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_ICLAMP_MIN, pins, st.Iclampmin))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_ICLAMP_MAX, pins, st.Iclampmax))
            	//return false;
		
			// Call this to check against the pin type constraints:
      		if (!QFVIPRIClampMin->Validate(pins, st.Iclampmin))
        		return false;
			
        	if (!QFVIPRIClampMax->Validate(pins, st.Iclampmax))
        		return false;

		
		
        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  cmniter (st.Iclampmin, piter);
        	utl_IRFloatM1DIter  cmxiter (st.Iclampmax, piter);
            double clamp_min;
            double clamp_max;

        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance  = qfviIndexer->GetPinInstance( *piter );
				UINT 	channel   = (*piter).GetBoardChannel();
                clamp_min 	= *cmniter;
                clamp_max 	= *cmxiter;

				if ( clamp_max <= clamp_min )
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Max clamp can't be less than Min clamp.",
						*piter,
						"Max Clamp", 	FloatS( clamp_max ),
						"Min Clamp",	FloatS( clamp_min ),
						__FILE__, __LINE__);
					return false;
				}

				bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );
                if ( continuous )
				{
                   // Get Config mode
					std::string strMode;
					UINT master;
					UINT num;
					UINT paralleled = 0;
					UINT stacked  = 0;
					QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
							channel, continuous, strMode, master, num, paralleled, stacked );

					float 	minLimit = -QFVI_MAX_CURRENT_CONT;
					float 	maxLimit = QFVI_MAX_CURRENT_CONT;
					if( is_QFVI_PHX )
					{
						minLimit = -FPVIx_MAX_CURRENT_CONT;
						maxLimit = FPVIx_MAX_CURRENT_CONT;
					}
					maxLimit *= paralleled;
					minLimit *= paralleled;
					if ( clamp_min < minLimit )
					{
						clamp_min = minLimit;
					}
					if ( clamp_max > maxLimit )
					{
						clamp_max = maxLimit;
					}
				}
        	}
            break;
        }

    	default:
      		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceV)",
                NO_SITES, UTL_VOID, __FILE__, __LINE__);
      		return false;
    }
    return true;
}	// bool QFVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& , const UTL_GENERIC_STRUCT& ) const

#if 0
bool QFVI_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index,
									 const UTL_GENERIC_STRUCT& value) const
// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        	if (!QFVIPRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) ||
                !QFVIPRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
            	return false;
			// Fall through:
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        	if (!QFVIPRVForceRange->Validate(hw_type, st.Vrange[pin_index]))
            	return false;
			// Fall through:
    	case UTL_VI_FORCEV_TASK:
        	if (!QFVIPRVForce->Validate(hw_type, st.Vforce[pin_index]))
            	return false;
            break;

    	case UTL_VI_SET_ICLAMPS_TASK:
        	if (!QFVIPRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) ||
            	!QFVIPRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
            	return false;
            break;

        default:
    	  	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceV)",
                hw_type, UTL_VOID, __FILE__, __LINE__);
      		return false;
    }
    return true;
}
#endif

void QFVI_PR_FORCEV_SETUP::TrimClamps (double& clamp_max, double& clamp_min, double irange)
// Trims the current clamp values to not exceed the current range and to
// not get closer to zero than 4% of the range.
{
#if 0
	printf( "\t\t\t $$$$$$    QFVI_PR_FORCEV_SETUP::TrimClamps ( max %8.3f, min %8.3f, irange %8.3f\n", clamp_max, clamp_min, irange );
#endif

    if (clamp_min < -irange) 	clamp_min = -irange;
    if (clamp_min > 0) 			clamp_min = 0;
    if (clamp_max > irange)		clamp_max = irange;
    if (clamp_max < 0)			clamp_max = 0;

#if 0
	printf( "\t\t\t                               ::TrimClamps ( max %8.3f, min %8.3f, irange %8.3f\n", clamp_max, clamp_min, irange );
#endif

}

void QFVI_PR_FORCEV_SETUP::TrimClamps (double& clamp_max, double& clamp_min, double irange, bool positive, int multiplier )
// In the Continuous voltage supply mode current clamp should be
// in the -0.75A to 1.5A or 2.5A for FPVIx range for positive voltage
// and in the -1.5A or -2.5A for FPVIx to 0.75A range for negative voltage
// Trims the current clamp values to not exceed the current range and to
// not get closer to zero than 4% of the range.
{
#if 0
	printf( "\t\t\t $$$$$$    QFVI_PR_FORCEV_SETUP::TrimClamps ( max %8.3f, min %8.3f, irange %8.3f  :: pos %d  :: mult %d\n", 
			clamp_max, clamp_min, irange, positive, multiplier );
#endif

	float minLimit = positive ? QFVI_MIN_CURRENT_CONT : -QFVI_MAX_CURRENT_CONT;
	float maxLimit = positive ? QFVI_MAX_CURRENT_CONT : -QFVI_MIN_CURRENT_CONT;

	if( is_QFVI_PHX )
	{
		minLimit = positive ? QFVI_MIN_CURRENT_CONT  : -FPVIx_MAX_CURRENT_CONT;
		maxLimit = positive ? FPVIx_MAX_CURRENT_CONT : -QFVI_MIN_CURRENT_CONT;
	}
	maxLimit *= multiplier;
	minLimit *= multiplier;

	if ( clamp_min < minLimit ) clamp_min = minLimit;
	if ( clamp_max > maxLimit ) clamp_max = maxLimit;

    if (clamp_min < -irange) 	clamp_min = -irange;
    if (clamp_min > 0) 			clamp_min = 0;
    if (clamp_max > irange)		clamp_max = irange;
    if (clamp_max < 0)			clamp_max = 0;

#if 0
	printf( "\t\t\t           QFVI_PR_FORCEV_SETUP::TrimClamps :: max %8.3f, min %8.3f\n", clamp_max, clamp_min );
#endif

}

void QFVI_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel,
								      int instance, double user_range)
// This function sets the current range. It's isolated because we need it
// for the stand-alone measure task and for the start-measure task.
{
	    double irange = QFVI_PR_FORCEI_SETUP::getActualIRange (instance, channel, user_range); // SPR 162621

    // Ignore the range in FI mode and update it in FV mode if not
    // redundant:
    if (QFVIPRForceType->GetCache (instance) == VI_FORCE_V &&
    	!QFVIPRMeasureIRange->IsRedundant (instance, irange))
    {
		// Get the clamps:
    	double clamp_min = QFVIPRIClampMin->GetCache(instance);
    	double clamp_max = QFVIPRIClampMax->GetCache(instance);

		// Trim the clamps if necessary:
        TrimClamps (clamp_max, clamp_min, irange);

    	Qfvi->SetIClamps (slot, channel, clamp_max, clamp_min, irange);

        // Update the cache.
        // The force and measure current ranges are the same.
    	QFVIPRMeasureIRange->SetCache (instance, irange);
    	QFVIPRIForceRange->SetCache (instance, irange);

        // No need to wait for settling because the range switches
        // are fast.
    }
}

void QFVI_PR_FORCEV_SETUP::Write (const utl_IPinML& pins,
								  const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;
    double 			settling_time = 0;
    double 			settling_time_temp = 0;
    QFVICompensationMap *pCompMap = QFVICompensationMap::getInstance();
    VI_FORCE_TYPE	oldMode;

    switch (st.Task)
    {
    	case  UTL_VI_FORCEV_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Vforce, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= qfviIndexer->GetPinInstance( *piter );
            	int hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
            	double vMultiplier;
				double vforce   = *fviter;
            	double vrange	= getActualVRange( instance, channel, vforce, vMultiplier );

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                oldMode = QFVIPRForceType->GetCache(instance);
            	if (!QFVIPRVForce->IsRedundant (instance, vforce) ||
                	!QFVIPRVForceRange->IsRedundant (instance, vrange) ||
                	oldMode != VI_FORCE_V)
            	{
            		// Get the clamps:
                	double clamp_min = QFVIPRIClampMin->GetCache(instance);
                	double clamp_max = QFVIPRIClampMax->GetCache(instance);

					// Get the current range:
                    double irange = QFVIPRMeasureIRange->GetCache(instance);

                    // Get Config mode
                    bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );
					std::string strMode;
					UINT master;
					UINT num;
					UINT paralleled = 0;
					UINT stacked	= 0;
					QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
							channel, continuous, strMode, master, num, paralleled, stacked );

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    if( continuous )
                    	TrimClamps ( clamp_max, clamp_min, irange, ( vforce >= 0 ), paralleled );
                    else
                    	TrimClamps ( clamp_max, clamp_min, irange );

                	if( // oldMode != VI_FORCE_V &&
                			Qfvi->SetIClamps (slot, channel, clamp_max, clamp_min, irange) == STISTATUS_ERROR)
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Clamps are incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

                     // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );

#if 0
	printf( "\n\t  ###########  UTL_VI_FORCEV_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, vrange %8.3f, Iclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, vforce, vrange, clamp_min, clamp_max, continuous ? "CONT" : "PULSED" );
#endif

					// Program the HW:
                    if( Qfvi->SetVoltage (slot, channel, vforce, vrange, ampComp, continuous ) == STISTATUS_ERROR)
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Voltage is incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

                    double vforceold = QFVIPRVForce->GetCache ( instance );
                	double freq 	= QFVIPRBandwidthFrequency->GetCache( instance );
                	if (QFVIPRGateState->GetCache( instance ) == VI_GATE_ON)
                	{
                		settling_time_temp =
                				pCompMap->getFVSettlingTime( vforce / vMultiplier,
                						vforceold / vMultiplier, freq, vrange / vMultiplier,
                						irange / QFVI_PR_FORCEI_SETUP::getIMultiplier( instance, channel ) );
                		if( settling_time < settling_time_temp)
                			settling_time = settling_time_temp;
                	}
                	// Update the cache:
               		QFVIPRVForce->SetCache (instance, vforce);
                	QFVIPRVForceRange->SetCache (instance, vrange);
                	QFVIPRForceType->SetCache(instance, VI_FORCE_V);

#if 0
	printf( "\n\t                UTL_VI_FORCEV_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, Iclamp %8.3f / %8.3f, rail %8.3f / %8.3f, mode %d ) :: config current %8.3f\n", 
			slot, channel, QFVIPRVForce->GetCache(instance ), QFVIPRIClampMin->GetCache(instance ), QFVIPRIClampMax->GetCache(instance ),
                	QFVIPRVRailMin->GetCache(instance ), QFVIPRVRailMax->GetCache(instance ), QFVIPRConfigMode->GetCache(instance ), QFVIPRConfigI->GetCache(instance ) );
#endif
			
            	} // redundant
        	} // pin loop
            break;
		}

		case  UTL_VI_FORCEV_WITH_RANGE_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Vforce, piter);
			utl_IRFloatM1DIter friter (st.Vrange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= qfviIndexer->GetPinInstance( *piter );
            	int hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
            	double vMultiplier;
				double vforce   = *fviter;
            	double vrange	= getActualVRange( instance, channel, *friter, vMultiplier );

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                oldMode = QFVIPRForceType->GetCache(instance);
                if (!QFVIPRVForce->IsRedundant (instance, vforce) ||
                	!QFVIPRVForceRange->IsRedundant (instance, vrange) ||
                	oldMode != VI_FORCE_V)
            	{
            		// Get the clamps:
                	double clamp_min = QFVIPRIClampMin->GetCache(instance);
                	double clamp_max = QFVIPRIClampMax->GetCache(instance);

					// Get the current range:
                    double irange = QFVIPRMeasureIRange->GetCache(instance);

                    // Get Config mode
                    bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );
					std::string strMode;
					UINT master;
					UINT num;
					UINT paralleled = 0;
					UINT stacked	= 0;
					QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
							channel, continuous, strMode, master, num, paralleled, stacked );

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    if( continuous )
                    	TrimClamps ( clamp_max, clamp_min, irange, ( vforce >= 0 ), paralleled );
                    else
                    	TrimClamps ( clamp_max, clamp_min, irange );

                	if( // oldMode != VI_FORCE_V &&
                			Qfvi->SetIClamps (slot, channel, clamp_max, clamp_min, irange) == STISTATUS_ERROR)
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Clamps are incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

                     // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );

#if 0
	printf( "\n\t  ###########   UTL_VI_FORCEV_WITH_RANGE_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, vrange %8.3f, Iclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, vforce, vrange, clamp_min, clamp_max, continuous ? "CONT" : "PULSED" );
#endif

					// Program the HW:
                    if( Qfvi->SetVoltage (slot, channel, vforce, vrange, ampComp, continuous ) == STISTATUS_ERROR)
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Voltage is incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

                    double vforceold = QFVIPRVForce->GetCache ( instance );
                	double freq 	= QFVIPRBandwidthFrequency->GetCache( instance );
                	if (QFVIPRGateState->GetCache( instance ) == VI_GATE_ON)
                	{
                		settling_time_temp =
                				pCompMap->getFVSettlingTime( vforce / vMultiplier,
                						vforceold / vMultiplier, freq, vrange / vMultiplier,
                						irange / QFVI_PR_FORCEI_SETUP::getIMultiplier( instance, channel ) );
                		if( settling_time < settling_time_temp)
                			settling_time = settling_time_temp;
                	}
                	// Update the cache:
               		QFVIPRVForce->SetCache (instance, vforce);
                	QFVIPRVForceRange->SetCache (instance, vrange);
                	QFVIPRForceType->SetCache(instance, VI_FORCE_V);

#if 0
	printf( "\n\t                UTL_VI_FORCEV_WITH_RANGE_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, Iclamp %8.3f / %8.3f, rail %8.3f / %8.3f, mode %d ) :: config current %8.3f\n", 
			slot, channel, QFVIPRVForce->GetCache(instance ), QFVIPRIClampMin->GetCache(instance ), QFVIPRIClampMax->GetCache(instance ),
                	QFVIPRVRailMin->GetCache(instance ), QFVIPRVRailMax->GetCache(instance ), QFVIPRConfigMode->GetCache(instance ), QFVIPRConfigI->GetCache( instance ) );
#endif
			
            	} // redundant
        	} // pin loop
            break;
		}

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
		{
			utl_IRFloatM1DIter fviter  	(st.Vforce, piter);
			utl_IRFloatM1DIter friter  	(st.Vrange, piter);
            utl_IRFloatM1DIter cmniter 	(st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxiter 	(st.Iclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance 	= qfviIndexer->GetPinInstance( *piter );
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
            	double vMultiplier;
            	double vrange 	= getActualVRange( instance, channel, *friter, vMultiplier );
				double vforce	= *fviter;

				// Get and convert the current range:
                double irange = QFVIPRMeasureIRange->GetCache(instance);

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

            	if (!QFVIPRVForce->IsRedundant (instance, vforce) ||
                	!QFVIPRVForceRange->IsRedundant (instance, vrange) ||
                    QFVIPRForceType->GetCache(instance) != VI_FORCE_V ||
                    !QFVIPRIClampMin->IsRedundant (instance, clamp_min) ||
                    !QFVIPRIClampMax->IsRedundant (instance, clamp_max))
            	{
                    // Get Config mode
                    bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );
					std::string strMode;
					UINT master;
					UINT num;
					UINT paralleled = 0;
					UINT stacked	= 0;
					QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
							channel, continuous, strMode, master, num, paralleled, stacked );

                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                	QFVIPRIClampMin->SetCache(instance, clamp_min);
                	QFVIPRIClampMax->SetCache(instance, clamp_max);
                    if( continuous )
                    	TrimClamps ( clamp_max, clamp_min, irange, ( vforce >= 0 ), paralleled );
                    else
                    	TrimClamps ( clamp_max, clamp_min, irange );

                    // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );

#if 0
	printf( "\n\t  ###########   UTL_VI_FORCEV_WITH_CLAMPS_TASK  UTL_VI_FORCEV_WITH_CLAMPS_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, vrange %8.3f, Iclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, vforce, vrange, clamp_min, clamp_max, continuous ? "CONT" : "PULSED" );
#endif

                	if( Qfvi->SetIClamps (slot, channel, clamp_max, clamp_min, irange) == STISTATUS_ERROR ||
                			Qfvi->SetVoltage (slot, channel, vforce, vrange, ampComp, continuous ) == STISTATUS_ERROR )
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Clamps or Voltage are incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

                    double vforceold = QFVIPRVForce->GetCache ( instance );
                	double freq 	= QFVIPRBandwidthFrequency->GetCache( instance );
                	if (QFVIPRGateState->GetCache( instance ) == VI_GATE_ON)
                	{
                		settling_time_temp =
                				pCompMap->getFVSettlingTime( vforce / vMultiplier,
                						vforceold / vMultiplier, freq, vrange / vMultiplier,
                						irange / QFVI_PR_FORCEI_SETUP::getIMultiplier( instance, channel ) );
                		if( settling_time < settling_time_temp)
                			settling_time = settling_time_temp;
                	}
                	// Update the cache:
               		QFVIPRVForce->SetCache (instance, vforce);
                	QFVIPRVForceRange->SetCache (instance, vrange);
                	QFVIPRForceType->SetCache(instance, VI_FORCE_V);

#if 0
	printf( "\n\t                UTL_VI_FORCEV_WITH_CLAMPS_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, Iclamp %8.3f / %8.3f, rail %8.3f / %8.3f, mode %d :: config current %8.3f )\n", 
			slot, channel, QFVIPRVForce->GetCache(instance ), QFVIPRIClampMin->GetCache(instance ), QFVIPRIClampMax->GetCache(instance ),
                	QFVIPRVRailMin->GetCache(instance ), QFVIPRVRailMax->GetCache(instance ), QFVIPRConfigMode->GetCache(instance ), QFVIPRConfigI->GetCache( instance ) );
#endif

            	} // redundant
        	} // pin loop
            break;
		}
		case UTL_VI_SET_ICLAMPS_TASK:
		{
            utl_IRFloatM1DIter cmniter 	(st.Iclampmin, piter);
            utl_IRFloatM1DIter cmxiter 	(st.Iclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance 	= qfviIndexer->GetPinInstance( *piter );
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();

            	double irange	= QFVIPRMeasureIRange->GetCache(instance);

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for SetClamp API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

				if (QFVIPRForceType->GetCache(instance) != VI_FORCE_V)
                {
                	QFVIPRIClampMin->SetCache(instance, clamp_min);
                	QFVIPRIClampMax->SetCache(instance, clamp_max);
                }
                else if (!QFVIPRIClampMin->IsRedundant (instance, clamp_min) ||
                    	 !QFVIPRIClampMax->IsRedundant (instance, clamp_max))
            	{
					// Trim the clamps if necessary, but save the originals
                    // in the cache.
                	QFVIPRIClampMin->SetCache(instance, clamp_min);
                	QFVIPRIClampMax->SetCache(instance, clamp_max);
                    TrimClamps (clamp_max, clamp_min, irange);

#if 0
	printf( "\n\t    ##########  UTL_VI_SET_ICLAMPS_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, Iclamp %8.3f / %8.3f, rail %8.3f / %8.3f, mode %d ) :: config current %8.3f\n", 
			slot, channel, QFVIPRVForce->GetCache(instance ), QFVIPRIClampMin->GetCache(instance ), QFVIPRIClampMax->GetCache(instance ),
                	QFVIPRVRailMin->GetCache(instance ), QFVIPRVRailMax->GetCache(instance ), QFVIPRConfigMode->GetCache(instance ), QFVIPRConfigI->GetCache( instance ) );
#endif
			
					// Program the HW:
                	if( Qfvi->SetIClamps (slot, channel, clamp_max, clamp_min, irange) == STISTATUS_ERROR )
                	{
                       	UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
                       		"Clamps are incorrect.",
                           	*piter, UTL_VOID,
                       		__FILE__, __LINE__);
                    	return;
                	}

#if 0
	printf( "\n\t                UTL_VI_SET_ICLAMPS_TASK  QFVI_PR_FORCEV_SETUP::Write ( slot %3d, chan %3d, vforce %8.3f, Iclamp %8.3f / %8.3f, rail %8.3f / %8.3f, mode %d ) :: config current %8.3f\n", 
			slot, channel, QFVIPRVForce->GetCache(instance ), QFVIPRIClampMin->GetCache(instance ), QFVIPRIClampMax->GetCache(instance ),
                	QFVIPRVRailMin->GetCache(instance ), QFVIPRVRailMax->GetCache(instance ), QFVIPRConfigMode->GetCache(instance ), QFVIPRConfigI->GetCache( instance ) );
#endif
			
            	} // redundant
        	} // pin loop
            break;
		}
    }//switch;

    // Queue a settling delay:
    if (settling_time != 0)
    	DelayManager->QueueSystemDelay ( settling_time ); // s
}	// void QFVI_PR_FORCEV_SETUP::Write (const utl_IPinML& , const UTL_GENERIC_STRUCT& )


static double IRangeList [] =
{
	5e-6,	// QFVI_RANGE_5UA,
	5e-5,	// QFVI_RANGE_50UA,
	5e-4,	// QFVI_RANGE_500UA,
	0.005,	// QFVI_RANGE_5MA,
	0.05,	// QFVI_RANGE_50MA,
	0.5,	// QFVI_RANGE_500MA,
	5,		// QFVI_RANGE_5A,
	9999	//	Last value
 };

// class QFVI_PR_FORCEI_SETUP implementation
double QFVI_PR_FORCEI_SETUP::getActualIRange( int instance, UINT channel, double userRange )
{
	double actualRange = 0.0;
	std::string strMode;
	UINT master;
	UINT num;
	double multiplier;

	//	math is based on non-continuous settings so no need to adjust table for it
	QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

	multiplier = fabs(QFVIGangInfoMap[ strMode ].MaxI / QFVI_MAX_CURRENT);

    for ( int n = 0; IRangeList[ n ] < 9999; n++ )
    {
    	actualRange = IRangeList[ n ] * multiplier;
    	if( userRange >= -actualRange && userRange <= actualRange )
    		break;
    }
	return actualRange;
}

#if 0
double QFVI_PR_FORCEI_SETUP::getActualIRange( int instance, UINT channel, double userRange,
												double &multiplier )
{
	double actualRange = 0.0;
	std::string strMode;
	UINT master;
	UINT num;

	//	math is based on non-continuous settings so no nned to adjust table for it
	QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

	multiplier = fabs(QFVIGangInfoMap[ strMode ].MaxI / QFVI_MAX_CURRENT);

    for ( int n = 0; IRangeList[ n ] < 9999; n++ )
    {
    	actualRange = IRangeList[ n ] * multiplier;
    	if( userRange >= -actualRange && userRange <= actualRange )
    		break;
    }
	return actualRange;
}
#endif

double QFVI_PR_FORCEI_SETUP::getIMultiplier( int instance, UINT channel )
{
	std::string strMode;
	UINT master;
	UINT num;

	//	math is based on non-continuous settings so no nned to adjust table for it
	QFVIGangInfo::GetGangInfo( QFVIPRConfigV->GetCache( instance ), QFVIPRConfigI->GetCache( instance ),
					channel, false, strMode, master, num );

	return ( fabs(QFVIGangInfoMap[ strMode ].MaxI / QFVI_MAX_CURRENT) );
}

bool QFVI_PR_FORCEI_SETUP::checkVClamps( int instance, double vClampMin, double vClampMax, double multiplier )
{
	bool validClamps = false;
	double vClampLo = vClampMin / multiplier;
	double vClampHi = vClampMax / multiplier;
	if( QFVI_POS_MIN_VOLTAGE <= vClampLo && vClampHi <= QFVI_MAX_VOLTAGE )
		validClamps = true;
	else if( QFVI_ZERO_MIN_VOLTAGE <= vClampLo && vClampHi <= QFVI_ZERO_MAX_VOLTAGE )
		validClamps = true;
	else if( QFVI_MIN_VOLTAGE <= vClampLo && vClampHi <= QFVI_NEG_MAX_VOLTAGE )
		validClamps = true;
	if ( !validClamps )
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						"Qfvi: VClamps don't match any VRails region",
						HWTypeQFVI,
						"VClamp Min", FloatS( vClampLo ),
						"VClamp Max", FloatS( vClampHi ),
						__FILE__, __LINE__);
	}
	return validClamps;
}

bool QFVI_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins,
									 const UTL_GENERIC_STRUCT& value) const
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
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_IFORCE_RANGE, pins, st.Iforce))
            	//return false;
		
			// Call this to check against the pin type constraints:
		if (!QFVIPRIForce->Validate(pins, st.Iforce))
            		return false;
		
		if (!QFVIPRIForceRange->Validate(pins, st.Irange))
			return false;


			utl_IPinMLIter 		piter;
			utl_IRFloatM1DIter 	fviter (st.Iforce, piter);
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int 	instance = qfviIndexer->GetPinInstance( *piter );
				int 	instPair = ((instance / 8 ) * 8 ) + (instance + 4) % 8;
				if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
				{
					PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while pin is in voltage supply mode",
									this_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									__FILE__, __LINE__);
					return false;
				}
				else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
				{
					PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while Paired pin is in voltage supply mode",
									other_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									__FILE__, __LINE__);
					return false;
				}
			}
            break;
 		}
   		case UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
			// Call this to check againt the pin type constraints:
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_IFORCE_RANGE, pins, st.Irange))
            	//return false;
		
			// Call this to check against the pin type constraints:
        	if (!QFVIPRIForceRange->Validate(pins, st.Irange))
        		return false;

        	if (!QFVIPRIForce->Validate(pins, st.Iforce))
        		return false;
			


        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter 	fviter (st.Iforce, piter);
        	utl_IRFloatM1DIter 	friter (st.Irange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance = qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
                double force_value 	= *fviter;
                double force_range 	= *friter;

				if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
				{
					PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while pin is in voltage supply mode",
									this_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									"Range",   (FloatS)(*friter), 
									__FILE__, __LINE__);
					return false;
				}
				else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
				{
					PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while Paired pin is in voltage supply mode",
									other_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									__FILE__, __LINE__);
					return false;
				}

                if (fabs(force_value) > fabs(force_range))
				{
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   		"Force current out of range.",
                       	*piter,
                       	"Value", FloatS(force_value),
                       	"Range", FloatS(force_range),
                   		__FILE__, __LINE__);
                	return false;
                }
            }

            break;
        }

    	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_IFORCE_RANGE, pins, st.Irange))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_VCLAMP_MIN, pins, st.Vclampmin))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_VCLAMP_MAX, pins, st.Vclampmax))
            	//return false;
		
		if (!QFVIPRIForce->Validate(pins, st.Iforce))
                	return false;
			
            	if (!QFVIPRIForceRange->Validate(pins, st.Irange))
                	return false;
			
            	if (!QFVIPRVClampMin->Validate(pins, st.Vclampmin))
                	return false;
			
            	if (!QFVIPRVClampMax->Validate(pins, st.Vclampmax))
                	return false;


        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  fviter  (st.Iforce, piter);
        	utl_IRFloatM1DIter  friter  (st.Irange, piter);
        	utl_IRFloatM1DIter  cmniter (st.Vclampmin, piter);
        	utl_IRFloatM1DIter  cmxiter (st.Vclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
                double 	force_value = *fviter;
                double 	force_range = *friter;
                double 	clamp_min 	= *cmniter;
                double 	clamp_max 	= *cmxiter;

				if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
				{
					PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while pin is in voltage supply mode",
									this_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									"Range",   (FloatS)(*friter), 
									__FILE__, __LINE__);
					return false;
				}
				else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
				{
					PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not force current while Paired pin is in voltage supply mode",
									other_pin, (*piter).GetSite(),
									"Current", (FloatS)(*fviter), 
									__FILE__, __LINE__);
					return false;
				}
                if (fabs(force_value) > fabs(force_range))
				{
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   		"Force current out of range.",
                       	*piter,
                       	"Value", FloatS(force_value),
                       	"Range", FloatS(force_range),
                   		__FILE__, __LINE__);
                	return false;
                }

				// Check the clamps:
                if ( clamp_max <= clamp_min )
				{
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   		"Max clamp can't be less or equal to Min clamp.",
                       	*piter,
                       	"Max clamp", 	FloatS( clamp_max ),
                       	"Min clamp",	FloatS( clamp_min ),
                   		__FILE__, __LINE__);
                	return false;
                }
            }
            break;
        }

    	case UTL_VI_SET_VCLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
		//tmankuly
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_VCLAMP_MIN, pins, st.Vclampmin))
            	//return false;
		//	if (!QFVIPropMan->ValidateProperty (VI_PR_VCLAMP_MAX, pins, st.Vclampmax))
            	//return false;
		
		if (!QFVIPRVClampMin->Validate(pins, st.Vclampmin))
               		return false;
			
           	if (!QFVIPRVClampMax->Validate(pins, st.Vclampmax))
           		return false;


        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  cmniter (st.Vclampmin, piter);
        	utl_IRFloatM1DIter  cmxiter (st.Vclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;

				if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
				{
					PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not set V clamps while pin is in voltage supply mode",
									this_pin, (*piter).GetSite(),
									"VclampMax", (FloatS)(*cmxiter), 
									"VclampMin",   (FloatS)(*cmniter), 
									__FILE__, __LINE__);
					return false;
				}
				else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
				{
					PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
									"Can not set V clamps while Paired pin is in voltage supply mode",
									other_pin, (*piter).GetSite(),
									"VclampMax", (FloatS)(*cmxiter), 
									"VclampMin",   (FloatS)(*cmniter), 
									__FILE__, __LINE__);
					return false;
				}
                if ( clamp_max <= clamp_min )
				{
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Max clamp can't be less or equal to Min clamp.",
						*piter,
						"Max clamp", 	FloatS( clamp_max ),
						"Min clamp",	FloatS( clamp_min ),
                   		__FILE__, __LINE__);
                	return false;
                }
            }
            break;
        }

    	default:
      		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceI)",
                NO_SITES, UTL_VOID, __FILE__, __LINE__);
      		return false;
    }
    return true;
}

#if 0
bool QFVI_PR_FORCEI_SETUP::Validate (int hw_type, int pin_index,
									 const UTL_GENERIC_STRUCT& value) const
// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        	if (!QFVIPRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) ||
                !QFVIPRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
            	return false;
			// Fall through:
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        	if (!QFVIPRIForceRange->Validate(hw_type, st.Irange[pin_index]))
            	return false;
			// Fall through:
    	case UTL_VI_FORCEI_TASK:
        	if (!QFVIPRIForce->Validate(hw_type, st.Iforce[pin_index]))
            	return false;
            break;

    	case UTL_VI_SET_VCLAMPS_TASK:
        	if (!QFVIPRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) ||
            	!QFVIPRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
            	return false;
            break;

        default:
    	  	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceI)",
                hw_type, UTL_VOID, __FILE__, __LINE__);
      		return false;
    }
    return true;
}
#endif

void QFVI_PR_FORCEI_SETUP::Write (const utl_IPinML& pins,
								  const UTL_GENERIC_STRUCT& value)
// Note that the default compensation bandwidth (high) is used in FI mode - this
// is how it's done in the Cadence legacy wrapper.
// Also the Vclamps are not trimmed up to the Vmeas range.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;
    VI_FORCE_TYPE	oldMode;

    switch (st.Task)
    {
    	case  UTL_VI_FORCEI_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Iforce, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= qfviIndexer->GetPinInstance( *piter );
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
				double iforce 	= *fviter;
            	double irange	= getActualIRange( instance, channel, iforce );

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                oldMode = QFVIPRForceType->GetCache(instance);
            	if (!QFVIPRIForce->IsRedundant (instance, iforce) ||
                	!QFVIPRIForceRange->IsRedundant (instance, irange) ||
                	oldMode != VI_FORCE_I)
            	{
					// Get the voltage range:
            		double clamp_min = QFVIPRVClampMin->GetCache (instance);
            		double clamp_max = QFVIPRVClampMax->GetCache (instance);
                	double vrange = QFVIPRMeasureVRange->GetCache(instance);

                	if( // oldMode != VI_FORCE_I &&
                			Qfvi->SetVClamps (slot, channel, clamp_max, clamp_min, vrange) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Clamps are incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

#if 0
	printf( "\n\t  ###########   UTL_VI_FORCEI_TASK  QFVI_PR_FORCEI_SETUP::Write ( slot %3d, chan %3d, iforce %8.3f, irange %8.3f, Vclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, iforce, irange, clamp_min, clamp_max, "PULSED" );
	printf( "\t                UTL_VI_FORCEI_TASK   VRange  %8.3f :: IClamp %10.6f / %10.6f\n",  QFVIPRMeasureVRange->GetCache(instance), QFVIPRIClampMin->GetCache(instance), QFVIPRIClampMax->GetCache(instance) );
#endif

                    // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );
                    if( Qfvi->SetCurrent (slot, channel, iforce, irange, ampComp ) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Current is incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

                	// Update the cache:
                    // The force and measure current ranges are the same.
               		QFVIPRIForce->SetCache (instance, iforce);
                	QFVIPRIForceRange->SetCache (instance, irange);
                	QFVIPRMeasureIRange->SetCache (instance, irange);
                	QFVIPRForceType->SetCache (instance, VI_FORCE_I);
                	// Disable continuous mode
                	QFVIPRConfigMode->SetCache (instance, VI_CONFIG_PULSED);
            	} // redundant
        	} // pin loop
            break;
		}

		case  UTL_VI_FORCEI_WITH_RANGE_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Iforce, piter);
			utl_IRFloatM1DIter friter (st.Irange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= qfviIndexer->GetPinInstance( *piter );
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
				double iforce 	= *fviter;
            	double irange	= getActualIRange( instance, channel, *friter );

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                oldMode = QFVIPRForceType->GetCache(instance);
            	if (!QFVIPRIForce->IsRedundant (instance, iforce) ||
                	!QFVIPRIForceRange->IsRedundant (instance, irange) ||
                	oldMode != VI_FORCE_I)
            	{
					// Get the voltage range:
            		double clamp_min = QFVIPRVClampMin->GetCache (instance);
            		double clamp_max = QFVIPRVClampMax->GetCache (instance);
                	double vrange = QFVIPRMeasureVRange->GetCache(instance);
                	if( // oldMode != VI_FORCE_I &&
                			Qfvi->SetVClamps (slot, channel, clamp_max, clamp_min, vrange) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Clamps are incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

#if 0
	printf( "\n\t  ###########   UTL_VI_FORCEI_WITH_RANGE_TASK  QFVI_PR_FORCEI_SETUP::Write ( slot %3d, chan %3d, iforce %8.3f, irange %8.3f, Vclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, iforce, irange, clamp_min, clamp_max, "PULSED" );
	printf( "\t                UTL_VI_FORCEI_WITH_RANGE_TASK   VRange  %8.3f :: IClamp %10.6f / %10.6f\n",  QFVIPRMeasureVRange->GetCache(instance), QFVIPRIClampMin->GetCache(instance), QFVIPRIClampMax->GetCache(instance) );
#endif

                    // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );
                    if( Qfvi->SetCurrent (slot, channel, iforce, irange, ampComp ) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Current is incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

                	// Update the cache:
                    // The force and measure current ranges are the same.
               		QFVIPRIForce->SetCache (instance, iforce);
                	QFVIPRIForceRange->SetCache (instance, irange);
                	QFVIPRMeasureIRange->SetCache (instance, irange);
                	QFVIPRForceType->SetCache (instance, VI_FORCE_I);
                	// Disable continuous mode
                	QFVIPRConfigMode->SetCache (instance, VI_CONFIG_PULSED);
            	} // redundant
        	} // pin loop
            break;
		}

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
		{
			utl_IRFloatM1DIter fviter  	(st.Iforce, piter);
			utl_IRFloatM1DIter friter  	(st.Irange, piter);
            utl_IRFloatM1DIter cmniter 	(st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxiter 	(st.Vclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance 	= qfviIndexer->GetPinInstance( *piter );
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();
            	double irange	= getActualIRange( instance, channel, *friter );
				double iforce	= *fviter;

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for Force API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;
                double multiplier = QFVI_PR_FORCEV_SETUP::getVMultiplier( instance, channel );

                //SPR 145059
                if( st.IsCalledFromMclExecutive
                		&& fabs( clamp_min / multiplier + QFVI_INIT_VRANGE ) < FLOAT_TOLLERANCE
							&& fabs( clamp_max / multiplier - QFVI_INIT_VRANGE ) < FLOAT_TOLLERANCE )
                	switch ( Qfvi->GetPowerSupplyProgrammedMode (slot, channel) )
                	{
						case QFVI_RAIL_POS:
							clamp_min = QFVI_POS_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_MAX_VOLTAGE * multiplier;
							break;
						case QFVI_RAIL_NEG:
							clamp_min = QFVI_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_NEG_MAX_VOLTAGE * multiplier;
							break;
						case QFVI_RAIL_ZERO:
							clamp_min = QFVI_ZERO_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_ZERO_MAX_VOLTAGE * multiplier;
							break;
						default:
							break;
					}
                //SPR 141393
                else if( ! checkVClamps( instance, clamp_min, clamp_max, multiplier ) )
					continue;	// checkVClamps() will report about wrong clamps

            	if (!QFVIPRIForce->IsRedundant (instance, iforce) ||
                	!QFVIPRIForceRange->IsRedundant (instance, irange) ||
                    QFVIPRForceType->GetCache(instance) != VI_FORCE_I ||
                    !QFVIPRVClampMin->IsRedundant (instance, clamp_min) ||
                    !QFVIPRVClampMax->IsRedundant (instance, clamp_max))
            	{
					// Get and convert the voltage range:
                	double vrange = QFVIPRMeasureVRange->GetCache(instance);

#if 0
	printf( "\n\t  ###########   UTL_VI_FORCEI_WITH_CLAMPS_TASK  QFVI_PR_FORCEI_SETUP::Write ( slot %3d, chan %3d, iforce %8.3f, irange %8.3f, Vclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, iforce, irange, clamp_min, clamp_max, "PULSED" );
	printf( "\t                UTL_VI_FORCEI_WITH_CLAMPS_TASK   VRange  %8.3f :: IClamp %10.6f / %10.6f\n",  QFVIPRMeasureVRange->GetCache(instance), QFVIPRIClampMin->GetCache(instance), QFVIPRIClampMax->GetCache(instance) );
#endif

                    // Get AmpMeterCompensation value
                    bool ampComp = QFVIPRAmmeterCompensation->GetCache( instance );
                	if( Qfvi->SetVClamps (slot, channel, clamp_max, clamp_min, vrange) == STISTATUS_ERROR ||
                			Qfvi->SetCurrent (slot, channel, iforce, irange, ampComp ) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Clamps or Current are incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

                	// Update the cache.
                    // The force and measure current ranges are the same.
               		QFVIPRIForce->SetCache (instance, iforce);
                	QFVIPRIForceRange->SetCache (instance, irange);
                	QFVIPRMeasureIRange->SetCache (instance, irange);
                	QFVIPRForceType->SetCache (instance, VI_FORCE_I);
                	QFVIPRVClampMin->SetCache (instance, clamp_min);
                	QFVIPRVClampMax->SetCache (instance, clamp_max);
                	// Disable continuous mode
                	QFVIPRConfigMode->SetCache (instance, VI_CONFIG_PULSED);
            	} // redundant
        	} // pin loop
            break;
		}
		case UTL_VI_SET_VCLAMPS_TASK:
		{
            utl_IRFloatM1DIter cmniter 	(st.Vclampmin, piter);
            utl_IRFloatM1DIter cmxiter 	(st.Vclampmax, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance 	= qfviIndexer->GetPinInstance( *piter );
            	UINT channel	= mapToQfviBoardChannel( piter );
            	UINT slot		= (*piter).GetBoardSlot();

                if( QFVIPRChannelState->GetCache( instance ) == CS_SLAVE )
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for SetClamp API in ganging mode",
						*piter,
						"Channel", 		IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;
                double multiplier = QFVI_PR_FORCEV_SETUP::getVMultiplier( instance, channel );

                //SPR 145059
                if( st.IsCalledFromMclExecutive
                		&& fabs( clamp_min / multiplier + QFVI_INIT_VRANGE ) < FLOAT_TOLLERANCE
							&& fabs( clamp_max / multiplier - QFVI_INIT_VRANGE ) < FLOAT_TOLLERANCE )
                	switch ( Qfvi->GetPowerSupplyProgrammedMode (slot, channel) )
                	{
						case QFVI_RAIL_POS:
							clamp_min = QFVI_POS_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_MAX_VOLTAGE * multiplier;
							break;
						case QFVI_RAIL_NEG:
							clamp_min = QFVI_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_NEG_MAX_VOLTAGE * multiplier;
							break;
						case QFVI_RAIL_ZERO:
							clamp_min = QFVI_ZERO_MIN_VOLTAGE * multiplier;
							clamp_max = QFVI_ZERO_MAX_VOLTAGE * multiplier;
							break;
						default:
							break;
					}
                //SPR 141393
                else if( ! checkVClamps( instance, clamp_min, clamp_max, multiplier ) )
					continue;	// checkVClamps() will report about wrong clamps

                if (QFVIPRForceType->GetCache(instance) != VI_FORCE_I)
                {
                	QFVIPRVClampMin->SetCache(instance, clamp_min);
                	QFVIPRVClampMax->SetCache(instance, clamp_max);
                }
                else if (!QFVIPRVClampMin->IsRedundant (instance, clamp_min) ||
                    	 !QFVIPRVClampMax->IsRedundant (instance, clamp_max))
            	{

#if 0
	printf( "\n\t  ###########   UTL_VI_SET_VCLAMPS_TASK  QFVI_PR_FORCEI_SETUP::Write ( slot %3d, chan %3d, iforce %8.3f, irange %8.3f, Vclamp %8.3f / %8.3f, %s )\n", 
			slot, channel, QFVIPRIForce->GetCache( instance ), QFVIPRIForceRange->GetCache( instance ), clamp_min, clamp_max, "PULSED" );
	printf( "\t                UTL_VI_SET_VCLAMPS_TASK   VRange  %8.3f :: IClamp %10.6f / %10.6f\n",  QFVIPRMeasureVRange->GetCache(instance), QFVIPRIClampMin->GetCache(instance), QFVIPRIClampMax->GetCache(instance) );
#endif

					// Get the voltage range:
                	double vrange = QFVIPRMeasureVRange->GetCache(instance);
                	if( Qfvi->SetVClamps (slot, channel, clamp_max, clamp_min, vrange) == STISTATUS_ERROR )
                	{
						UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
							"Clamps are incorrect.",
							*piter, UTL_VOID,
							__FILE__, __LINE__);
						return;
                	}

                	// Update the cache:
                	QFVIPRVClampMin->SetCache(instance, clamp_min);
                	QFVIPRVClampMax->SetCache(instance, clamp_max);
            	} // redundant
        	} // pin loop
            break;
		}
    }//switch;
}	// void QFVI_PR_FORCEI_SETUP::Write (const utl_IPinML& , const UTL_GENERIC_STRUCT& )


bool QFVI_PR_GATE_STATE::Validate (const utl_IPinML& pins, const VIGateStateM1D& value) const
{
    utl_IPinMLIter    	piter;
    utl_IREnumM1DIter 	viter (value, piter);

    // check the operation is valid
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
       	int 	instance = qfviIndexer->GetPinInstance( *piter );
		int 	instPair = ((instance / 8 ) * 8 ) + (instance + 4) % 8;

		//	if this instance is in continuous mode, its Paired instance must be:
		//			*	in pulse mode;
		//			* 	or continuous mode using the same pgid;
		//	or do not allow this channel to gate on
		if ( *viter == VI_GATE_ON )
		{
			if( is_QFVI_PHX && (QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS) )
			{
				if( QFVIPRConfigMode->GetCache (instPair ) == VI_CONFIG_CONTINUOUS )
				{
					if ( (PgidUsageMap[ instance ] != -1 ) && ( PgidUsageMap[ instance ] != PgidUsageMap[ instPair ] ) )
					{
						if (QFVIPRGateState->GetCache( instPair ) == VI_GATE_ON)
						{
							char msgBuff[ 128 ];
							strcpy( msgBuff, "Can not Gate Pin ON : Paired pin Gated ON in Continuous Mode but not used with this pin" );
							PinML this_pin 	= UTL_GetPinMLFromPgid((*piter).GetPgid());
							PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msgBuff, this_pin, (*piter).GetSite(), other_pin, __FILE__, __LINE__);
							return false;
						}
					}
				}
			}
		}
	}
	return true;
}

void QFVI_PR_GATE_STATE::Write (const utl_IPinML& pins, const VIGateStateM1D& value)
{
    utl_IPinMLIter    	piter;
    utl_IREnumM1DIter 	viter (value, piter);
    double				settling_time = 0;
    QFVICompensationMap *pCompMap = QFVICompensationMap::getInstance();

    // Update the HW and the cache:
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
       	int instance 	= qfviIndexer->GetPinInstance( *piter );
        VI_GATE_STATE	gate_state 	= (VI_GATE_STATE)*viter;
    	UINT channel	= mapToQfviBoardChannel( piter );

        if (!IsRedundant (instance, gate_state))
        {
        	int  hw_type 	= (*piter).GetHardwareType();
        	UINT channel	= mapToQfviBoardChannel( piter );
        	UINT slot		= (*piter).GetBoardSlot();

            switch(gate_state)
            {
              case VI_GATE_ON:
                   Qfvi->GateOn (slot, channel);
                   if (QFVIPRRippleConnectPath->GetCache(instance) == VI_RIPPLE_TO_DUT)
                       Qfvi->ConnectModulation (slot, channel);
                   break;
              case VI_GATE_OFF_LOZ:
                   if (QFVIPRRippleConnectPath->GetCache(instance) == VI_RIPPLE_TO_DUT)
                       Qfvi->DisconnectModulation (slot, channel);
                   Qfvi->GateOff (slot, channel, QFVI_GATEOFF_LOW_Z);
                   // force 0V
                   break;
              case VI_GATE_OFF_HIZ:
                   if (QFVIPRRippleConnectPath->GetCache(instance) == VI_RIPPLE_TO_DUT)
                       Qfvi->DisconnectModulation (slot, channel);
                   Qfvi->GateOff (slot, channel, QFVI_GATEOFF_HIGH_Z);
                   // force 0A
                   break;
            }

            if(QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
        	{
            	double freq = QFVIPRBandwidthFrequency->GetCache( instance );
            	double vforce = QFVIPRVForce->GetCache(instance);
            	double vMultiplier;
            	double vrange	= QFVI_PR_FORCEV_SETUP::getActualVRange( instance, channel, vforce, vMultiplier );
                double irange = QFVIPRMeasureIRange->GetCache(instance);
            	double clamp_min = QFVIPRIClampMin->GetCache(instance);
            	double clamp_max = QFVIPRIClampMax->GetCache(instance);

                // Get Config mode
                bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );

                // Trim the clamps if necessary, but save the originals
                // in the cache.
                if( continuous )
                	QFVI_PR_FORCEV_SETUP::TrimClamps ( clamp_max, clamp_min, irange, ( vforce >= 0 ) );
                else
                	QFVI_PR_FORCEV_SETUP::TrimClamps ( clamp_max, clamp_min, irange );
        		double settling_time_temp =
        				pCompMap->getFVSettlingTime( vforce / vMultiplier,
        						0, freq, vrange / vMultiplier,
        						irange / QFVI_PR_FORCEI_SETUP::getIMultiplier( instance, channel ) );
        		if( settling_time < settling_time_temp)
        			settling_time = settling_time_temp;
        	}

        	SetCache (instance, gate_state);

#if 0
            // Calculate the settling time in FV mode:
//                if(QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
//                	get_fv_settling_time (hw_type,
//                		QFVIPRCompensationVType->GetCache(instance),
//                        0, QFVIPRVForce->GetCache (instance),
//                        Qfvi_key->GetCurrentRangeWr (slot, channel, QFVIPRMeasureIRange->GetCache(instance)),
//                        settling_time);
#endif
        }
    }

	// Queue a settling delay:
	if (settling_time != 0)
		DelayManager->QueueSystemDelay (settling_time);
}



////////////////////////////////////////////////////////////////////////////////
// begin PinType section
////////////////////////////////////////////////////////////////////////////////
class QFVI_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
    QFVI_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type )
		: VI_PIN_TYPE_INTERPRETER (parent_driver, hw_type)
    {
    }

    virtual void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void QFVI_PIN_TYPE_INTERPRETER::Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;

    utl_IPinMLIter      piter;
    if (pt_struct.DoReset)
    {
        memset(PgidUsageMap, char(-1), sizeof(PgidUsageMap)); // reset our pgid usage map, new configuration coming
        memset(InstUsageMap, char(-1), sizeof(InstUsageMap));
        memset(    UsageMap, char(-1), sizeof(    UsageMap));
        // un-gang all qfvi channels in legacy driver; get ready for new PinTypes
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
			int instance    = qfviIndexer->GetPinInstance( *piter );
			UINT channel	= mapToQfviBoardChannel( piter );
			UINT slot		= (*piter).GetBoardSlot();

			STISTATUS status = Qfvi->SetInterconnectMode(slot, channel, QFVI_MAX_VOLTAGE, QFVI_MAX_CURRENT, false);
			if (status == STISTATUS_ERROR)
			{
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetInterconnectMode in legacy driver failed",
								*((const utl_PinSRec*)piter), UTL_VOID,
								__FILE__, __LINE__);
			}
        }
        return;
    }

    // UNcomment next line to debug this method
    //EV_BreakPoint("QFVI_PIN_TYPE_INTERPRETER::Write");

    // invoke write() of base class for default setup
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);

    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid())
    {
		UINT num_channels = 1;
		FloatS ICCMax = QFVI_MAX_CURRENT;
		FloatS VCCMax = QFVI_MAX_VOLTAGE;
        if (PT.GetBasicType() == PINTYPE_VI_PIN)
        {
            UTLVIPinType PPT = PT.GetVIPinType();
            if (PPT.Valid() && PPT.CheckControlFlag(UTLVIPinType::AllowGanging))
            {
                ICCMax = PPT.GetMaxAbsoluteCurrent();
                if (ICCMax == UTL_VOID) // user defined current
                {
                	ICCMax = QFVI_MAX_CURRENT;
                }
                UTL::Expression expr = PT.GetMaxAbsExpr (PINTYPE_VOLTAGE);
                if ( expr.Valid() )
                	VCCMax = expr.GetFloatValue().GetScalarValue();
                if (VCCMax == UTL_VOID) // user defined current
                {
                	VCCMax = QFVI_MAX_VOLTAGE;
                }
            }
        }

        utl_IPinMLIter pinItr;
		std::string gangMode;
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // check for improper usage
        {
            bool HasErrors  = false;
            int  instance   = qfviIndexer->GetPinInstance( *pinItr );
            UINT  channel    = mapToQfviBoardChannel( pinItr );
            int  slot       = (*pinItr).GetBoardSlot();
            UINT  master;

            //////////////////////////////////////////////////
            // Check for maximum allowed for ganged condition
            //////////////////////////////////////////////////
            QFVIGangInfo::GetGangInfo( VCCMax, ICCMax, channel, false, gangMode, master, num_channels );
            if ( gangMode.length() < 2 )	// gangMode doesn't determined
            {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "QFVI doesn't allow gang mode with following values.",
                                *pinItr, "MaxI", ICCMax, "MaxV", VCCMax,
                                __FILE__, __LINE__);
                PT.SetResolveError();
                HasErrors = true;
            }

            //////////////////////////////////////////////////
            // Check for master channel
            //////////////////////////////////////////////////
            else if ( channel != master )  // it's ganged but not master channel
            {
                PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Channel usage error - specified pin is not master channel of ganged group",
                                this_pin,
                                (*pinItr).GetSite(),
                                IntS(instance),
                                __FILE__,
                                __LINE__);
                PT.SetResolveError();
                HasErrors = true;
            }

            /////////////////////////////////////////////////////////////
            // Check for availability of all the pins in the ganged group
            /////////////////////////////////////////////////////////////
            for (int ii = 0; ii < num_channels; ii++) // check for usage conflicts
            {
                if (UsageMap[instance+ii] >= 0) // error condition, channel already used
                {
                    PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instance + ii]);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Channel usage error - channel already used by another pin or site",
                                    this_pin,
                                    (*pinItr).GetSite(),
                                    other_pin,
                                    __FILE__,
                                    __LINE__);
                    PT.SetResolveError();
                    HasErrors = true;
                }
            }

            // if no erorrs and channels need to be ganged, then call legacy driver
            if (false == HasErrors)
            {
				STISTATUS status = STISTATUS_OK;
				if (num_channels > 1)
					status = Qfvi->SetInterconnectMode(slot, channel, VCCMax, ICCMax, false);


				if ( STISTATUS_ERROR == status )
				{
					UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to SetParallel in legacy driver failed",
									*((const utl_PinSRec*)pinItr), UTL_VOID,
									__FILE__, __LINE__);
				}
				else
				{
					if (num_channels > 1)
					{
						// update usage map
						if ((instance >= 0) && (instance < MAX_RESOURCES_XS))
						{
							int pgid = (*pinItr).GetPgid();
							UsageMap[instance] = pgid;
							QFVIPRChannelState->SetCache (instance, CS_MASTER );
							for (int ii = 1; ii < num_channels; ii++)
							{
								UsageMap[instance + ii] = pgid;
								QFVIPRChannelState->SetCache (instance + ii, CS_SLAVE );
							}
						}
					}
					else
						QFVIPRChannelState->SetCache (instance, CS_ALONE );

					QFVIPRConfigI->SetCache( instance, ICCMax );
					QFVIPRIClampMax->SetCache( instance, ICCMax );
					QFVIPRIClampMin->SetCache( instance, -ICCMax );
					QFVIPRMeasureIRange->SetCache( instance, ICCMax );

					QFVIPRConfigV->SetCache( instance, VCCMax );
					QFVIPRVClampMax->SetCache( instance, VCCMax );
					QFVIPRVClampMin->SetCache( instance, -VCCMax );
					QFVIPRMeasureVRange->SetCache( instance, VCCMax );
				}
			}
        }

        PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, -ICCMax, ICCMax ); // update my constraint values
        PT.UpdateHWConstraint(GetHWType(), PINTYPE_VOLTAGE, -VCCMax, VCCMax ); // update my constraint values
    }	// if (PT.Valid())

}	// void QFVI_PIN_TYPE_INTERPRETER::Write (const utl_IPinML &, const UTL_GENERIC_STRUCT &)

////////////////////////////////////////////////////////////////////////////////
// end PinType section
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Rails setup:
//
class QFVI_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_RAILSV_SETUP ():
    	 UTL_PROPERTY_STRUCT_PINML (VI_PR_RAILSV_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QFVI_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins,
									 const UTL_GENERIC_STRUCT& value) const
{
   const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

#if 0
		printf( "\n\t  ###########   QFVI_PR_RAILSV_SETUP::Validate ()\n" );
#endif

   switch (st.Task)
   {
	   case  UTL_RAILSV_TASK:
	   {
			utl_IPinMLIter 		piter;
			if( st.RailMode != UTL_VOID )
			{
				utl_IRFloatM1DIter mniter (st.RailMin, piter);
				utl_IRFloatM1DIter mxiter (st.RailMax, piter);
		        utl_IREnumM1DIter  rmiter (st.RailMode, piter);
				for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int 	instance = qfviIndexer->GetPinInstance( *piter );
					int 	instPair = ((instance / 8 ) * 8 ) + (instance + 4) % 8;
					if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
					{
						PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
						UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
										"Can not change rails while pin is in voltage supply mode",
										this_pin, (*piter).GetSite(),
										"VMax", (FloatS)(*mxiter), "VMin", (FloatS)(*mniter),
										"RailMode", (VIRailsModeS)(*rmiter),
										__FILE__, __LINE__);
						return false;
					}
					else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
					{
						PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
						UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
										"Can not change rails while Paired pin is in voltage supply mode",
										other_pin, (*piter).GetSite(),
										"VMax", (FloatS)(*mxiter), "VMin", (FloatS)(*mniter),
										"RailMode", (VIRailsModeS)(*rmiter),
										__FILE__, __LINE__);
						return false;
					}

					UTL::VI_RAILS_MODE vi_rail_mode = (UTL::VI_RAILS_MODE)(*rmiter);
					if( vi_rail_mode > VI_RAILS_BALANCED )
						return false;
				}
			}
			else
			{
				if (!QFVIPropMan->ValidateProperty (VI_PR_VRAIL_MIN, pins, st.RailMin ) ||
						!QFVIPropMan->ValidateProperty (VI_PR_VRAIL_MAX, pins, st.RailMax ) )
					return false;

				utl_IRFloatM1DIter mniter (st.RailMin, piter);
				utl_IRFloatM1DIter mxiter (st.RailMax, piter);

				for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int 	instance = qfviIndexer->GetPinInstance( *piter );
					int 	instPair = ((instance / 8 ) * 8 ) + (instance + 4) % 8;
					if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
					{
						PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
						UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
										"Can not change rails while pin is in voltage supply mode",
										this_pin, (*piter).GetSite(),
										"VMax", (FloatS)(*mxiter), "VMin", (FloatS)(*mniter),
										__FILE__, __LINE__);
						return false;
					}
					else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
					{
						PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
						UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
										"Can not change rails while Paired pin is in voltage supply mode",
										other_pin, (*piter).GetSite(),
										"VMax", (FloatS)(*mxiter), "VMin", (FloatS)(*mniter),
										__FILE__, __LINE__);
					}

					double 	rail_min = *mniter;
					double 	rail_max = *mxiter;
					if( rail_min >= rail_max )
					return false;

					if (rail_max <= rail_min)
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
										"Maximum rail  <=  Minimum rail.",
										*piter,
										"Value", 			FloatS(0),
										"Maximum rail", 	FloatS(rail_max),
										"Minimum rail", 	FloatS(rail_min),
										__FILE__, __LINE__);
						return false;
					}
				}
			}

	   }
	   return true;
	case  UTL_AUTO_RAILS_TASK:
	   {

		utl_IPinMLIter 		piter;
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int 	instance = qfviIndexer->GetPinInstance( *piter );
			int 	instPair = ((instance / 8 ) * 8 ) + (instance + 4) % 8;
			if ( QFVIPRConfigMode->GetCache( instance ) == VI_CONFIG_CONTINUOUS )
			{
				PinML this_pin = UTL_GetPinMLFromPgid((*piter).GetPgid());
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"EnableAutomaticRails disabled for pin in voltage supply mode",
								this_pin, (*piter).GetSite(), (IntS)instance, __FILE__, __LINE__);
				return false;
			}
			else if ( is_QFVI_PHX && (QFVIPRConfigMode->GetCache( instPair ) == VI_CONFIG_CONTINUOUS) )
			{
				PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instPair]);
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"EnableAutomaticRails disabled for Paired pin in voltage supply mode",
								other_pin, (*piter).GetSite(), (IntS)instPair, __FILE__, __LINE__);
				return false;
			}
		}

		return true;
	   }
    default:
	        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
	            "Unsupported API (VI.SetRailsV)",
	            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
   } //switch;
}

#if 0
bool QFVI_PR_RAILSV_SETUP::Validate (int hw_type, int pin_index,
									 const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

    switch( st.Task )
    {
		case UTL_RAILSV_TASK:
		{
			if( st.RailMode != UTL_VOID && !QFVIPRRailsMode->Validate (hw_type, st.RailMode[pin_index]))
				return false;
			else if (!QFVIPRVRailMax->Validate (hw_type, st.RailMax[pin_index]) ||
				!QFVIPRVRailMin->Validate (hw_type, st.RailMin[pin_index]))
				return false;
			return true;
		}
		case UTL_AUTO_RAILS_TASK:
			return true;
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
							"Unsupported API (VI.SetRailsV)",
							hw_type, UTL_VOID, __FILE__, __LINE__);
			return false;
    }
}
#endif

void QFVI_PR_RAILSV_SETUP::Write (const utl_IPinML& pins,
								  const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

  switch (st.Task)
  {
    case  UTL_RAILSV_TASK:
    {
      utl_IPinMLIter     piter;
      utl_IRFloatM1DIter railmaxiter (st.RailMax, piter);
      utl_IRFloatM1DIter railminiter (st.RailMin, piter);
      utl_IREnumM1DIter  rmiter (st.RailMode, piter);

#if 0
		printf( "\n\t  ###########   (Expert) QFVI_PR_RAILSV_SETUP::Write ()\n" );
#endif

   	  for (piter = pins.Begin(); !piter.End(); piter++)
      {
          int  instance   = qfviIndexer->GetPinInstance( *piter );
          bool continuous = ( QFVIPRConfigMode->GetCache (instance ) == VI_CONFIG_CONTINUOUS );
          if ( continuous )
          {
        	  UTL_ReportError (UTL_ERR_INVALID_SETUP,
        			  "Can't switch to the expert rails mode while in voltage supply mode",
        			  *piter, UTL_VOID,
        			  __FILE__, __LINE__);
        	  continue;
		  }

          UINT slot		  = (*piter).GetBoardSlot();
          UINT channel    = mapToQfviBoardChannel( piter );
       	  double  rail_max = *railmaxiter;
          double  rail_min = *railminiter;
          double  limit_rail_min = QFVI_MIN_VOLTAGE;
          double  limit_rail_max = QFVI_MAX_VOLTAGE;

            QFVI_POWER_RAIL   rail_mode = QFVI_RAIL_AUTO;

    		// Convert the rails mode:
            if (st.RailMode != UTL_VOID)
             {
                UTL::VI_RAILS_MODE vi_rail_mode = (UTL::VI_RAILS_MODE)(*rmiter);
               if (vi_rail_mode == VI_RAILS_POSITIVE)
  			    {
  				  rail_mode = QFVI_RAIL_POS;
                  limit_rail_min = QFVI_POS_MIN_VOLTAGE;
                  limit_rail_max = QFVI_MAX_VOLTAGE;
  			    }
    		   else  if (vi_rail_mode == VI_RAILS_NEGATIVE)
                {
                  rail_mode = QFVI_RAIL_NEG;
                  limit_rail_min = QFVI_MIN_VOLTAGE;
                  limit_rail_max = QFVI_NEG_MAX_VOLTAGE;
                }
               else  if (vi_rail_mode == VI_RAILS_BALANCED)
                {
    			  rail_mode = QFVI_RAIL_ZERO;
                  limit_rail_min = QFVI_ZERO_MIN_VOLTAGE;
                  limit_rail_max = QFVI_ZERO_MAX_VOLTAGE;
                }

#if 0
			printf( "\n\t  ###########   (Expert) QFVI_PR_RAILSV_SETUP::Write ( slot %3d, chan %3d, limMinRail %8.3f, limMaxRail %8.3f, rail_mode %3d ) : instance %d\n", 
					slot, channel, limit_rail_min, limit_rail_max, rail_mode, instance );
#endif

               if( Qfvi->SetPowerRails(slot, channel, limit_rail_min, limit_rail_max, rail_mode) == STISTATUS_ERROR )
               {
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Rails parameters is incorrect.",
						*piter,
						"Minimum rail", FloatS(rail_min),
						"Maximum rail", FloatS(rail_max),
						__FILE__, __LINE__);
            	   return;
               }
               QFVIPRRailsMode->SetCache( instance, vi_rail_mode );

             }
  			else
			 {

#if 0
			printf( "\n\t  ###########   (Mode) QFVI_PR_RAILSV_SETUP::Write ( slot %3d, chan %3d, limMinRail %8.3f, limMaxRail %8.3f (rail_mode %3d) ) : instance %d\n", 
					slot, channel, rail_min, rail_max, rail_mode, instance );
#endif

  				if ( Qfvi->SetPowerRails(slot, channel, rail_min, rail_max) == STISTATUS_ERROR )
  				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Rails parameters is incorrect.",
						*piter,
						"Minimum rail", FloatS(rail_min),
						"Maximum rail", FloatS(rail_max),
						__FILE__, __LINE__);
            	   return;
  				}
            //               rail_mode = Qfvi->GetPowerSupplyProgrammedMode (slot, channel);
               limit_rail_min = rail_min;
               limit_rail_max = rail_max;
               UTL::VI_RAILS_MODE lastRailMode = QFVIPRRailsMode->GetCache(instance);
               if ((lastRailMode == VI_RAILS_BALANCED && (rail_max > QFVI_ZERO_MAX_VOLTAGE || rail_min < QFVI_ZERO_MIN_VOLTAGE)) ||
                   (lastRailMode == VI_RAILS_POSITIVE && rail_min < QFVI_POS_MIN_VOLTAGE) ||
                   (lastRailMode == VI_RAILS_NEGATIVE && rail_max > QFVI_NEG_MAX_VOLTAGE))
               {
            	   if (rail_max > QFVI_ZERO_MAX_VOLTAGE)
            		   lastRailMode = VI_RAILS_POSITIVE;
            	   else
            	   {
            		   if (rail_min < QFVI_ZERO_MIN_VOLTAGE )
            			   lastRailMode = VI_RAILS_NEGATIVE;
            		   else
            			   lastRailMode = VI_RAILS_BALANCED;
            	   }
            	   QFVIPRRailsMode->SetCache(instance, lastRailMode);
               }
			 }
    		QFVIPRVRailMax->SetCache (instance, limit_rail_max);
    		QFVIPRVRailMin->SetCache (instance, limit_rail_min);
#if 0
    		QFVIPRVRailAuto->SetCache(instance, false );
#else
			if ( QFVI_RAIL_AUTO == rail_mode )
			{
				QFVIPRVRailAuto->SetCache(instance, true );
			}
			else
			{
				QFVIPRVRailAuto->SetCache(instance, false );
			}
#endif

            // No need to queue a settling time - it's 15us and will be absorbed
            // by the following output voltage settling time.
   	  }   // piter
      break;
    }
    case  UTL_AUTO_RAILS_TASK:
    {
      utl_IPinMLIter     piter;

   	  for (piter = pins.Begin(); !piter.End(); piter++)
      {
         int  instance   = qfviIndexer->GetPinInstance( *piter );
         UINT slot		  = (*piter).GetBoardSlot();
         UINT channel    = mapToQfviBoardChannel( piter );

         double rail_max = TR_NO_FLOAT;
         double rail_min = TR_NO_FLOAT;
         QFVI_POWER_RAIL rail_mode = QFVI_RAIL_AUTO;

#if 0
		printf( "\n\t  ###########   (Auto) QFVI_PR_RAILSV_SETUP::Write ( slot %3d, chan %3d, limMinRail %8.3f, limMaxRail %8.3f, rail_mode %3d ) : instance %d\n", 
					slot, channel, QFVI_ZERO_MIN_VOLTAGE, QFVI_ZERO_MAX_VOLTAGE, VI_RAILS_BALANCED, instance );
#endif

         Qfvi->SetPowerRails(slot, channel, rail_min, rail_max, rail_mode);

         QFVIPRRailsMode->SetCache( instance, VI_RAILS_BALANCED );
         QFVIPRVRailMax->SetCache (instance, QFVI_ZERO_MAX_VOLTAGE);
         QFVIPRVRailMin->SetCache (instance, QFVI_ZERO_MIN_VOLTAGE);
         QFVIPRVRailAuto->SetCache(instance, true );
   	  } // piter
      break;
    }
    default:
       break;
  } // switch
}


////////////////////////////////////////////////////////////////////////////////
// Bandwidth and compensation setup:
//
class QFVI_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_BANDWIDTHV_SETUP ():
    	UTL_PROPERTY_STRUCT_PINML(
        	VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
       	const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

       	if(st.Task == UTL_VI_BANDWIDTHV_TASK)
       	{
			if (!QFVIPropMan->ValidateProperty (VI_PR_COMPENSATIONV_TYPE,
            								  pins, st.CompensationType))
                return false;
            return true;
       	}
		else
       	{
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported compensation API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
       	}

    	return false;
    }

#if 0
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        if(st.Task == UTL_VI_BANDWIDTHV_TASK)
        {
            if (!QFVIPRCompensationVType->Validate(hw_type, st.CompensationType[pin_index]))
                return false;
			return true;
        }
		else
       	{
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported compensation API",
				hw_type, UTL_VOID, __FILE__, __LINE__);
       	}

    	return false;
    }
#endif

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        utl_IPinMLIter      piter;
        utl_IREnumM1DIter   ctiter (st.CompensationType, piter);
        if( st.Load != UTL_VOID )
        {
			utl_IRFloatM1DIter  cliter (st.Load, piter);
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = qfviIndexer->GetPinInstance( *piter );

				// Replace the comp type we don't support:
				VI_COMPENSATION_TYPE comp_type = (VI_COMPENSATION_TYPE)*ctiter;
				if (comp_type == VI_COMP_MIN_RISE_TIME)
					comp_type = VI_COMP_MIN_SETTLING_TIME;

				if (!QFVIPRCompensationVType->IsRedundant (instance, comp_type) &&
					 QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
				{
					UINT channel = mapToQfviBoardChannel( piter );
					UINT slot    = (*piter).GetBoardSlot();

					// Program the HW:
	//??	     Qfvi->SetCompensation  only returns STISTATUS_OK, and do nothing
	//           Qfvi->SetCompensation (slot, channel, *cliter);
				}

				// Update the cache. Allow update in FI mode.
				QFVIPRCompensationVType->SetCache (instance, comp_type);
				QFVIPRCompensationVCLoad->SetCache (instance, *cliter);
			}
        }
        else
        {
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = qfviIndexer->GetPinInstance( *piter );

				// Replace the comp type we don't support:
				VI_COMPENSATION_TYPE comp_type = (VI_COMPENSATION_TYPE)*ctiter;
				if (comp_type == VI_COMP_MIN_RISE_TIME)
					comp_type = VI_COMP_MIN_SETTLING_TIME;

				if (!QFVIPRCompensationVType->IsRedundant (instance, comp_type) &&
					 QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
				{
					UINT channel = mapToQfviBoardChannel( piter );
					UINT slot    = (*piter).GetBoardSlot();

					// Program the HW:
	//??	     Qfvi->SetCompensation  only returns STISTATUS_OK, and do nothing
	//           Qfvi->SetCompensation (slot, channel, *cliter);
				}

				// Update the cache. Allow update in FI mode.
				QFVIPRCompensationVType->SetCache (instance, comp_type);
			}
        }
    }

};


class QFVI_PR_BANDWIDTH_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_BANDWIDTH_GAIN ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_GAIN,
                                 UTL_PROPERTY_CACHE_ONLY,
                                 maxResources, 0, *qfviIndexer) {}

    void GetConstraints (double& min, double& max) const
    {
        min = 0;
        max = QFVI_MAX_BANDWIDTH_GAIN;
    }
} *QFVIPRBandwidthGain;


class QFVI_PR_BANDWIDTH_T1: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_BANDWIDTH_T1 ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_T1,
                                 UTL_PROPERTY_WITHOUT_VALIDATE,
                                 maxResources, 0.0, *qfviIndexer) {}
} *QFVIPRBandwidthT1;


class QFVI_PR_BANDWIDTH_T2: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_BANDWIDTH_T2 ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_T2,
                                 UTL_PROPERTY_WITHOUT_VALIDATE,
                                 maxResources, 0.0, *qfviIndexer) {}
} *QFVIPRBandwidthT2;


double QFVI_PR_BANDWIDTH_FREQUENCY::getActualFreq( double userFreq )
{
	double actualFreq = 5000;
	if( 5000 < userFreq && userFreq <= 10000)
		actualFreq = 10000;
	else if( 10000 < userFreq && userFreq <= 20000)
		actualFreq = 20000;
	else if( 20000 < userFreq && userFreq <= 40000)
		actualFreq = 40000;
	else if( 40000 < userFreq && userFreq <= 80000)
		actualFreq = 80000;
	else if( 80000 < userFreq && userFreq <= 160000)
		actualFreq = 160000;
	else if( 160000 < userFreq && userFreq <= 320000)
		actualFreq = 320000;
	else if( 320000 < userFreq && userFreq <= 640000)
		actualFreq = 640000;

	return actualFreq;
}

bool QFVI_PR_BANDWIDTH_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    utl_IPinMLIter		piter;
    utl_IRFloatM1DIter	viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = qfviIndexer->GetPinInstance( *piter );
        double bandwidth = *viter;
        if( QFVIPRForceType->GetCache( instance ) == VI_FORCE_V
				&& bandwidth > QFVI_MAX_BANDWIDTH_V )
        {
           	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
				"Bandwidth frequency out of range.",
				*piter,
				"Value", 						FloatS(bandwidth),
				"Min constraint", 				FloatS(QFVI_MIN_BANDWIDTH_V),
				"Max constraint for ForceV", 	FloatS(QFVI_MAX_BANDWIDTH_V),
				__FILE__, __LINE__);
        	return false;
        }
        else if( bandwidth < QFVI_MIN_BANDWIDTH || bandwidth > QFVI_MAX_BANDWIDTH )
        {
           	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
           		"Bandwidth frequency out of range.",
               	*piter,
               	"Value", 			FloatS(bandwidth),
               	"Min constraint", 	FloatS(QFVI_MIN_BANDWIDTH),
               	"Max constraint", 	FloatS(QFVI_MAX_BANDWIDTH),
           		__FILE__, __LINE__);
        	return false;
        }
    }
    return true;
}	// bool QFVI_PR_BANDWIDTH_FREQUENCY::Validate (const utl_IPinML& , const FloatM1D& ) const

void  QFVI_PR_BANDWIDTH_FREQUENCY::Write (const utl_IPinML& pins, const FloatM1D& value)
{
    utl_IPinMLIter       piter;
    utl_IRFloatM1DIter  viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = qfviIndexer->GetPinInstance( *piter );
        double bandwidth = getActualFreq( *viter );

//        if (!QFVIPRCompensationVType->IsRedundant (instance,VI_COMP_MIN_OVERSHOOT) &&
//             QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
        if (!QFVIPRBandwidthFrequency->IsRedundant (instance,bandwidth) )
        {
        	UINT channel = mapToQfviBoardChannel( piter );
        	UINT slot    = (*piter).GetBoardSlot();
        	double fgain    = QFVIPRBandwidthGain->GetCache (instance);

        	Qfvi->SetBandWidth (slot, channel, bandwidth, fgain);
		}
        // Update the cache. Allow update in FV mode.
        QFVIPRBandwidthFrequency->SetCache(instance, bandwidth);
    }
}	// void  QFVI_PR_BANDWIDTH_FREQUENCY::Write (const utl_IPinML& , FloatM1D& )


class QFVI_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:
    QFVI_PR_DEFAULT_BANDWIDTH ():
    	UTL_PROPERTY_INT_PINML (VI_PR_DEFAULT_BANDWIDTH, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value)
    {
        utl_IPinMLIter    piter;

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = qfviIndexer->GetPinInstance( *piter );

//            if (!QFVIPRCompensationVType->IsRedundant (instance,VI_COMP_MIN_OVERSHOOT) &&
//                 QFVIPRForceType->GetCache (instance) == VI_FORCE_V)
            if (!QFVIPRBandwidthFrequency->IsRedundant (instance, QFVI_MIN_BANDWIDTH) &&
            		!QFVIPRBandwidthGain->IsRedundant (instance, 0.0) )
            {
            	UINT channel = mapToQfviBoardChannel( piter );
            	UINT slot    = (*piter).GetBoardSlot();
//            	double default_gain   = 0.0;
//            	double default_cLoad  = 0.0;

            	Qfvi->SetBandWidth (slot, channel, QFVI_MIN_BANDWIDTH, 0.0);
//            	Qfvi->SetCompensation (slot, channel, default_cLoad);
			}

            // Update the cache. Allow update in FV mode.
//            QFVIPRCompensationVType->  SetCache (instance, VI_COMP_MIN_OVERSHOOT);
//            QFVIPRCompensationVCLoad-> SetCache (instance, 0);
            QFVIPRBandwidthFrequency->SetCache(instance, QFVI_MIN_BANDWIDTH);
            QFVIPRBandwidthGain-> SetCache( instance, 0.0 );
        }
    }
};


class QFVI_PR_BANDWIDTH_FACTORS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QFVI_PR_BANDWIDTH_FACTORS_SETUP ():
        UTL_PROPERTY_STRUCT_PINML( VI_PR_BANDWIDTH_FACTORS_SETUP,
        		                   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        // validate Task
        if ( st.Task != UTL_VI_BANDWIDTH_FACTORS_TASK )
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported compensation Task",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        // validate loop gain
        if (!QFVIPropMan->ValidateProperty (VI_PR_BANDWIDTH_GAIN, pins, st.Gain))
        {
            return false;
        }

        // validate time constant and loop gain
        // kjin check to see if  this is valid pair ?

        return true;
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        utl_IPinMLIter      piter;
        utl_IRFloatM1DIter  gainIter (st.Gain, piter);

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = qfviIndexer->GetPinInstance( *piter );
            UINT slot    = (*piter).GetBoardSlot();
            UINT channel = mapToQfviBoardChannel( piter );

            // The proportional gain feature is not available for channel 4 of each QFVI
            if( channel == 4 )
            {
#if 0
//				UTL_ReportError (UTL_ERR_GENERIC_WARNING,
//					"The proportional gain feature is not available for channel 4 of each QFVI",
//					*piter,
//					"Instance", 	IntS(instance),
//					"Gain value",	FloatS(*gainIter),
//					__FILE__, __LINE__);
#endif
            	return;
            }
            // check for redundance using two properties
            if (!QFVIPRBandwidthGain->IsRedundant (instance, *gainIter))
            {
                double bandwidth = QFVIPRBandwidthFrequency-> GetCache(instance);
                // Program the HW:
            	Qfvi->SetBandWidth (slot, channel, bandwidth, *gainIter);
            }

            // Update the cache. Allow update in FI mode.
            QFVIPRBandwidthGain->SetCache (instance, *gainIter);
        }
    }
};


////////////////////////////////////////////////////////////////////////////////
// Measure properties

class QFVI_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_INVALID_MEASURE_VALUE ( int maxResources ):
    	UTL_PROPERTY_FLOAT_PM1D (VI_PR_INVALID_MEASURE_VALUE,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
            UTL_PROPERTY_WITHOUT_VALIDATE),
			maxResources, UTL_FAIL_VALUE, *qfviIndexer) {}
    void GetConstraints (double& min, double& max) const
    	{min = -DBL_MAX; max = DBL_MAX;}
} *QFVIPRInvalidMeasureValue;


class QFVI_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    QFVI_PR_MEASURE_TYPE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (
        	VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY,
            maxResources, VI_MEASURE_UNDEFINED, *qfviIndexer)
    {
        AddConstraint(VI_MEASURE_I);
        AddConstraint(VI_MEASURE_V);
    }
} *QFVIPRMeasureType;


class QFVI_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
    QFVI_PR_MEASURE_MODE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (
        	VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY,
            maxResources, VI_MEASURE_AVERAGE, *qfviIndexer)
    {
        AddConstraint(VI_MEASURE_AVERAGE);
        AddConstraint(VI_MEASURE_SAMPLES);
    }
} *QFVIPRMeasureMode;


class QFVI_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    QFVI_PR_MEASURE_FILTER_TYPE ( int maxResources ):
        UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (
        	VI_PR_MEASURE_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY,
            maxResources, VI_FILTER_LOW_PASS, *qfviIndexer)
    {
        AddConstraint(VI_FILTER_BYPASS);
        AddConstraint(VI_FILTER_LOW_PASS);
    }
} *QFVIPRMeasureFilterType;


class QFVI_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_MEASURE_FILTER_FREQUENCY ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D(
        	VI_PR_MEASURE_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY,
            maxResources, 20e3, *qfviIndexer)  {}
} *QFVIPRMeasureFilterFreq;


class QFVI_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    QFVI_PR_MEASURE_METHOD ():
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (
        	VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL)
    {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL);
    }
} *QFVIPRMeasureMethod;


class QFVI_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_MEASURE_DELAY ( int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (
        	VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY,
            maxResources, QFVI_SAMPLE_PERIOD_MINIMUM_R, *qfviIndexer) {}
    void GetConstraints (double& min, double& max) const
    	{min = QFVI_SAMPLE_PERIOD_MINIMUM_R; max = QFVI_SAMPLE_PERIOD_MAXIMUM;}
} *QFVIPRMeasureDelay;


class QFVI_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    QFVI_PR_MEASURE_SAMPLES ( int maxResources ):
        UTL_PROPERTY_UNSIGNED_PM1D (
        	VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY,
            maxResources, 1, *qfviIndexer) {}
    void GetConstraints (unsigned int & min, unsigned int& max) const
    {min = 1; max = QFVI_MAX_SAMPLES;}
} *QFVIPRMeasureSamples;



class QFVI_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_MEASURE_SETUP (UTL_PROPERTY_DESCRIPTION description):
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_MEASURE_SETUP,
        						   description) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void StartMeasure 			(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure 	(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);

    // The following attributes carry setup information to the Read properties that
    // execute or finish the last measurement.
    static bool   		    	LastMeasureStarted;
    static QFVI_CHANNEL_MODE	LastMeasureType;
private:
    bool extendedValidateMeasureDelay(const utl_IPinML &pins, const FloatM1D& delay) const;
};

bool              QFVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
QFVI_CHANNEL_MODE QFVI_PR_MEASURE_SETUP::LastMeasureType    = QFVI_MODE_VOLTAGE;

// Extended validation: Warning the user if measure delay is > (0x7FFF * 30.3ns) 
bool QFVI_PR_MEASURE_SETUP::extendedValidateMeasureDelay (const utl_IPinML& pins, const FloatM1D& delay) const
{    
    int numResourceError = 0;
    std::ostringstream pinError;              
    utl_IPinMLIter pinItr = pins.Begin();
    utl_IRFloatM1DIter delayItr(delay, pinItr);
    for (; !pinItr.End() && numResourceError <= 5; ++pinItr)
    {
        int instance = pinItr->GetInstance();
        if (*delayItr > VALID_QFVI_SAMPLE_PERIOD_MAXIMUM)  
        {
            const utl_PinSRec &pRec = *pinItr;
            pinError << "  Pin \'" << pRec.GetPinName() << "\'"
                     << ", Site_" << pRec.GetSite()
                     << ", Resource \'" << pRec.GetResourceName() << "\' requested measure delay = "
                     << Cosmos::SecondsValue((double)(*delayItr)) 
                     << ". The actual programmed value will be " 
                     << Cosmos::SecondsValue(fmod(*delayItr, VALID_QFVI_SAMPLE_PERIOD_MAXIMUM)) << "." << std::endl;

            if (++numResourceError >= 5) {
                pinError << "..." << std::endl << std::endl;
            }
        }
    }
    if (numResourceError) 
    {
        std::ostringstream msg;
        msg << "QFVI::Warning: Invalid Measure Delay is found for \'" 
            << *(QFVIPropMan->GetCurrentPins()) << "\'" << std::endl
            << "Valid QFVI Programming Measure delay is between " << Cosmos::SecondsValue((double)QFVI_SAMPLE_PERIOD_MINIMUM_R)
            << " and " << Cosmos::SecondsValue((double)VALID_QFVI_SAMPLE_PERIOD_MAXIMUM) << "." << std::endl
            << "Any requested value larger than " << Cosmos::SecondsValue((double)VALID_QFVI_SAMPLE_PERIOD_MAXIMUM) 
            << " will be programmed as \'requested delay % " << Cosmos::SecondsValue((double)VALID_QFVI_SAMPLE_PERIOD_MAXIMUM) << "'\'." << std::endl
            << pinError.str().c_str();
        UTL_ReportExtValidationWarning(msg.str().c_str());
        return false;
    }         
    return true;
}

bool QFVI_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins,
									  const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;

    utl_IRFloatM1DIter  rangeiter    (st.Range, piter);

    switch (st.Task)
    {
    	case UTL_VI_MEASURE_START_TASK:
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"Invalid measurement type",
                   	HWTypeQFVI, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling
            // the prop man to validate this parameter:
            if (!QFVIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), meas_type);
            }

        	if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            if (!QFVIPropMan->ValidateProperty ((meas_type == VI_MEASURE_V) ?
                                             VI_PR_MEASURE_VRANGE: VI_PR_MEASURE_IRANGE, pins, st.Range))
                	return false;

        	if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;

	        if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
            	return false;
         // Extended validation: Warning the user if measure delay is > (0x7FFF - 110) * 30.3ns 
         else if (UTL_DRIVER_MANAGER::IsExtendedValidation()) 
             return extendedValidateMeasureDelay(pins, st.Delay);

        	return true;
    	}

        case UTL_VI_ATOMIC_MEASURE_START_TASK:
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"Invalid measurement type",
                   	HWTypeQFVI, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling
            // the prop man to validate this parameter:
            if (!QFVIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), meas_type);
            }

        	if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            return true;
    	}

    	case UTL_VI_MEASURE_START_DIFF_TASK:
        	return true;
    	case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
        	return true;

    	case UTL_VI_MEASURE_VRANGE_TASK:
            if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
            return true;

	    case UTL_VI_MEASURE_IRANGE_TASK:
            if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            return true;
	    case UTL_VI_MEASURE_SAMPLES_TASK:
        	if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;
            return true;

	    case UTL_VI_MEASURE_DELAY_TASK:
	        if (!QFVIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
            	return false;
         // Extended validation: Warning the user if measure delay is > (0x7FFF - 110) * 30.3ns 
         else if (UTL_DRIVER_MANAGER::IsExtendedValidation()) 
             return extendedValidateMeasureDelay(pins, st.Delay);           	
            return true;

    	case UTL_VI_MEASURE_FILTER_TASK:
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
    	case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        	return true;

        default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported measure API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    return false;
}

#if 0
bool QFVI_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index,
									  const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    switch (st.Task)
    {
    	case UTL_VI_MEASURE_START_TASK:
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"Invalid measurement type",
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!QFVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;

        	if(meas_type == VI_MEASURE_I)
            {
            	if (!QFVIPRMeasureIRange->Validate (hw_type, st.Range[pin_index]))
                	return false;
            }
        	else
            	if (!QFVIPRMeasureVRange->Validate (hw_type, st.Range[pin_index]))
                	return false;

        	if (!QFVIPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))
            	return false;

        	if (!QFVIPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))
            	return false;

        	return true;
    	}

        case UTL_VI_ATOMIC_MEASURE_START_TASK:
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"Invalid measurement type",
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!QFVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;

        	return true;
    	}

    	case UTL_VI_MEASURE_START_DIFF_TASK:
        	return true;
    	case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
        	return true;

   		 case UTL_VI_MEASURE_VRANGE_TASK:
            if (!QFVIPRMeasureVRange->Validate (hw_type, st.Range[pin_index]))
                return false;
            return true;

	    case UTL_VI_MEASURE_IRANGE_TASK:
            if (!QFVIPRMeasureIRange->Validate (hw_type, st.Range[pin_index]))
                return false;
            return true;

	    case UTL_VI_MEASURE_SAMPLES_TASK:
        	if (!QFVIPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))
            	return false;
            return true;

	    case UTL_VI_MEASURE_DELAY_TASK:
        	if (!QFVIPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))
            	return false;
            return true;

	    case UTL_VI_MEASURE_FILTER_TASK:
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
    	case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            return true;

    	default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
            	"Unsupported measure API",
                hw_type, UTL_VOID, __FILE__, __LINE__);
    }

    return false;
}
#endif

void QFVI_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins,
										  const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure task is isolated here for readability.
{
    utl_IPinMLIter piter;

    utl_IRUnsignedM1DIter	smiter (st.Samples,  piter);
    utl_IRFloatM1DIter 		diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;
	QFVI_CHANNEL_MODE 		meas_type_enum; // legacy enum
	QFVI_MEASURE_MODE 		trigger_mode; 	// legacy enum
	int						trigger_line;
	double totalDelay(0.0);

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	StiQfviBoard*   Qfvi_board = (StiQfviBoard*) GetIDriverPointer (TH_SLOT_QFVI);

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
    {
    	utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

		unsigned samples = *smiter;
        double 	 delay	 = *diter;

	if (!isSeqRecording)
	{
	    // Check if there is enough space in the FIFO:
	    int SampleCount = Qfvi->ReadSampleCount (slot, channel);
	    if (SampleCount + samples > QFVI_MAX_SAMPLES)
	    {
       		UTL_ReportError (UTL_ERR_INVALID_PIN,
				 "Insufficient measure memory (shared per board)",
				 pinsrec,
				 "Available memory", IntS(QFVI_MAX_SAMPLES - SampleCount),
				 "Requested samples", IntS(samples),
				 __FILE__, __LINE__);
        	return;
	    }
	}

		// Update the measure range:
       	BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;
    	if (meas_type == VI_MEASURE_I)
    	{
			// Update the HW and cache:
        	QFVI_PR_FORCEV_SETUP::SetIRange (slot, channel, instance, *riter);

            // Legacy measure type:
       		meas_type_enum = QFVI_MODE_CURRENT;

            double range = QFVIPRMeasureIRange->GetCache(instance);

			// Update the shadow:
        	Qfvi->SetMeasure( slot, channel, meas_type_enum, range, measFilter );
    	}
    	else
        {
//       		double range = getMeasureVRange(*riter);
        	double range = QFVI_PR_FORCEV_SETUP::getActualVRange(instance, channel, *riter, true);
       		// Legacy measure type:
       		meas_type_enum = QFVI_MODE_VOLTAGE;

			// Update the shadow:
        	Qfvi->SetMeasure( slot, channel, meas_type_enum, range, measFilter );

			// Update the cache:
       		QFVIPRMeasureVRange->SetCache (instance, range);
    	}
    	Core::RegisterBus &regbus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
    	if (!isSeqRecording) { // sequencer is always in sync with hw
        // sync with hw
        reg.setRegisterBus(regbus);
        reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
      }
    	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    	DelayManager->Wait(SET_MEASURE_DELAY);

		// Determine the trigger mode and line:
    	if (QFVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = QFVI_ASYNC_TRIGGER;
            trigger_line = QFVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
		}
    	else if (QFVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = QFVI_SYNC;
            trigger_line = QFVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = QFVI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

		// Start the measurement:
		// do not call WaitForSystem() since generic VI.StartMeasure already calls it
        Qfvi->MeasureSetup (slot, channel, trigger_mode, samples, delay,
        		              (SYNCBUS_LINE)trigger_line, FALSE);

        double tempDelay(calculateMeasureSetupDelay(samples, delay));
        if( totalDelay < tempDelay )  totalDelay = tempDelay ;

		// Update the cache:
    	QFVIPRMeasureSamples->SetCache (instance, samples);
    	QFVIPRMeasureDelay->SetCache (instance, delay);
    	QFVIPRMeasureMode->SetCache (instance, *mditer);
    	QFVIPRMeasureType->SetCache (instance, meas_type);

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync totalDelay with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(regbus);
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
    }
    // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    DelayManager->QueueSystemDelay("QFVI_RM", totalDelay); // delay waited in ReadStartedMeasure*()

    // Save these for the read:
    LastMeasureType = meas_type_enum;
	LastMeasureStarted = true;
}


void QFVI_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins,
										        const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure task is isolated here for readability.
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;
	QFVI_CHANNEL_MODE 		meas_type_enum; // legacy enum
	QFVI_MEASURE_MODE 		trigger_mode; 	// legacy enum
	int						trigger_line;
	double totalDelay(0.0);

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	StiQfviBoard*   Qfvi_board = (StiQfviBoard*) GetIDriverPointer (TH_SLOT_QFVI);

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
	for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
    {
    	utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

        unsigned  samples = QFVIPRMeasureSamples->GetCache (instance);
        double 	  delay	  = QFVIPRMeasureDelay->GetCache (instance);

	if (!isSeqRecording)
	{
	    // Check if there is enough space in the FIFO:
	    int SampleCount = Qfvi->ReadSampleCount (slot, channel);
	    if (SampleCount + samples > QFVI_MAX_SAMPLES)
	    {
       		UTL_ReportError (UTL_ERR_INVALID_PIN,
				 "Insufficient measure memory (shared per board)",
				 pinsrec,
				 "Available memory", IntS(QFVI_MAX_SAMPLES - SampleCount),
				 "Requested samples", IntS(samples),
				 __FILE__, __LINE__);
        	return;
	    }
	}

		// Update the measure range if it's MV.
        // MI is updated by its own task.
       	BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;
    	if (meas_type == VI_MEASURE_I)
    	{
            // Legacy measure type:
       		meas_type_enum = QFVI_MODE_CURRENT;
       		double range = QFVIPRMeasureIRange->GetCache(instance);

			// Update the shadow:
        	Qfvi->SetMeasure( slot, channel, meas_type_enum, range, measFilter );
    	}
    	else
        {
            // Legacy measure type:
       		meas_type_enum = QFVI_MODE_VOLTAGE;
    		double range =  QFVIPRMeasureVRange->GetCache (instance);

			// Update the shadow:
        	Qfvi->SetMeasure( slot, channel, meas_type_enum, range, measFilter );
    	}
    	Core::RegisterBus &regbus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
    	if (!isSeqRecording) { // sequencer is always in sync with hw
        // sync with hw
        reg.setRegisterBus(regbus);
        reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
      }
    	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    	DelayManager->Wait(SET_MEASURE_DELAY);

		// Determine the trigger mode and line:
    	if (QFVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = QFVI_ASYNC_TRIGGER;
            trigger_line = QFVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
		}
    	else if (QFVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = QFVI_SYNC;
            trigger_line = QFVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = QFVI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

		// Start the measurement:
		// do not call WaitForSystem() since generic VI.StartMeasure already calls it
        Qfvi->MeasureSetup (slot, channel, trigger_mode, samples, delay,
                             (SYNCBUS_LINE)trigger_line, FALSE);

        double tempDelay(calculateMeasureSetupDelay(samples, delay));
        if( totalDelay < tempDelay )  totalDelay = tempDelay ;

        // Update the cache:
    	QFVIPRMeasureMode->SetCache (instance, *mditer);
    	QFVIPRMeasureType->SetCache (instance, meas_type);

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync totalDelay with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(regbus);
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
    }
    // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    DelayManager->QueueSystemDelay("QFVI_RM", totalDelay); // delay waited in ReadStartedMeasure*()

	// Save these for the read:
    LastMeasureType = meas_type_enum;
	LastMeasureStarted = true;
}


void QFVI_PR_MEASURE_SETUP::Write (const utl_IPinML& pins,
								   const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_MEASURE_VRANGE_TASK:
        {
        	// Convert the range and save it in the cache:
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter riter (st.Range, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance = qfviIndexer->GetPinInstance( *piter );
            	UINT slot 	 = (*piter).GetBoardSlot();
            	UINT channel = mapToQfviBoardChannel( piter );
            	double range = QFVI_PR_FORCEV_SETUP::getActualVRange(instance, channel, *riter, true);
           		QFVIPRMeasureVRange->SetCache (instance, range);
            }
        	break;
		}
    	case UTL_VI_MEASURE_IRANGE_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter riter (st.Range, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
                QFVI_PR_FORCEV_SETUP::SetIRange ((*piter).GetBoardSlot(),
												mapToQfviBoardChannel( piter ),
                			                    qfviIndexer->GetPinInstance( *piter ), *riter);
        	break;
		}
    	case UTL_VI_MEASURE_SAMPLES_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRUnsignedM1DIter smiter (st.Samples, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
           		QFVIPRMeasureSamples->SetCache (qfviIndexer->GetPinInstance( *piter ), *smiter);
        	break;
		}
    	case UTL_VI_MEASURE_DELAY_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter diter (st.Delay, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
           		QFVIPRMeasureDelay->SetCache (qfviIndexer->GetPinInstance( *piter ), *diter);
        	break;
		}
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
        {
        	// Just save the mode and the measure type.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_V);
           		QFVIPRMeasureMode->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_AVERAGE);
            }
            LastMeasureType = QFVI_MODE_VOLTAGE;
			LastMeasureStarted = false;
        	break;
        }
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
        {
        	// Just save the mode and the measure type.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_V);
           		QFVIPRMeasureMode->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_SAMPLES);
            }
            LastMeasureType = QFVI_MODE_VOLTAGE;
			LastMeasureStarted = false;
        	break;
    	}
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
        {
        	// Just save the mode and the measure type.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_I);
           		QFVIPRMeasureMode->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_AVERAGE);
            }
            LastMeasureType = QFVI_MODE_CURRENT;
			LastMeasureStarted = false;
        	break;
    	}
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
        {
        	// Just save the mode and the measure type.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		QFVIPRMeasureType->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_I);
           		QFVIPRMeasureMode->SetCache (qfviIndexer->GetPinInstance( *piter ), VI_MEASURE_SAMPLES);
            }
            LastMeasureType = QFVI_MODE_CURRENT;
			LastMeasureStarted = false;
        	break;
    	}
    	case UTL_VI_MEASURE_START_TASK:
        	StartMeasure (pins, st);
        	break;
    	case UTL_VI_ATOMIC_MEASURE_START_TASK:
        	StartAtomicMeasure (pins, st);
        	break;
    	case UTL_VI_MEASURE_FILTER_TASK:
        {
#if 0
        	// Just save the mode and the measure type.
            // The actual measurement will be done by the read property.
//    		utl_IPinMLIter piter;
//    	    VIFilterTypeM1D    filterTypes(pins.GetNumPins(), VIFilterTypeM(st.FilterType));
//		    utl_IREnumM1DIter  filterTypeItr (filterTypes, piter);
//        	for (piter = pins.Begin(); !piter.End(); piter++)
//            {
//               int instance = qfviIndexer->GetPinInstance( *piter );
//               const VI_FILTER_TYPE   filterType ((VI_FILTER_TYPE)(*filterTypeItr));
//		       if (!QFVIPRMeasureFilterType-> IsRedundant (instance, filterType))
//		    	    QFVIPRMeasureFilterType-> SetCache (instance, filterType);
//            }
#endif
        	QFVIPRMeasureFilterType-> SetCache ( pins, EnumM1D<UTL::VI_FILTER_TYPE> (pins.GetNumPins(), VIFilterTypeM( st.FilterType) ) );
        	break;
    	}
    	case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    		break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Config Setup

class QFVI_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QFVI_PR_CONFIG_SETUP (UTL_PROPERTY_DESCRIPTION description) :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_CONFIG_SETUP, description) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void SetPinsIndependent(const utl_IPinML& pins);
};

void QFVI_PR_CONFIG_SETUP::SetPinsIndependent(const utl_IPinML& pins)
{

#if 0
	printf( "\n\t\t  $$$$$$$$$$ QFVI_PR_CONFIG_SETUP::SetPinsIndependent :: gate off and disconnect\n" );
#endif

    int num_pins = pins.GetNumPins();
	VIGateStateM1D gateStateM1D  (num_pins, VI_GATE_OFF_LOZ);
    QFVIPropMan->WriteProperty(VI_PR_GATE_STATE, pins, gateStateM1D);

    VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
    VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
    QFVIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins,
                               UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

	utl_IPinMLIter piter;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int      instance  = qfviIndexer->GetPinInstance( *piter );
		UINT     slot      = (*piter).GetBoardSlot();
		UINT     channel   = mapToQfviBoardChannel( piter );
		int      hwType    = (*piter).GetHardwareType();
		unsigned pinTypeID = (*piter).GetPinTypeID();

		//	previous configuration
		double 			maxV 		= QFVIPRConfigV->GetCache( instance );
		double 			maxI 		= QFVIPRConfigI->GetCache( instance );
		VI_CONFIG_MODE  configMode  = QFVIPRConfigMode->GetCache( instance );
		bool			continuous  = (configMode == VI_CONFIG_CONTINUOUS); 

		UINT numChannels = 0;
		UINT masterChannel = 0;
		std::string gangMode;
		QFVIGangInfo::GetGangInfo( maxV, maxI, channel, continuous, gangMode, masterChannel, numChannels );

#if 0
	printf( "\t\t  ======>>>>>  GetGangInfo( maxV %8.3f, maxI %8.3f, cont %d, channel %d, master %d, num %d  :: mode '%-8s' ) : instance %3d\n",
					maxV, maxI, continuous, channel, masterChannel, numChannels, gangMode.c_str(), instance );
#endif

		masterChannel += (UINT)( floor( instance / MAX_CHANNEL_PER_BOARD ) * MAX_CHANNEL_PER_BOARD );
		int ch=channel;
		for (int idx = masterChannel, incr = instance; idx < masterChannel + numChannels; idx++, ch++, incr++)
		{
			Qfvi->SetInterconnectMode(slot, ch, QFVI_MAX_VOLTAGE, QFVI_MAX_CURRENT, false);
			Qfvi->SetPowerRailsMode  (slot, ch, FALSE );
			Qfvi->SetPowerRailsMode  (slot, ch, TRUE );
			PgidUsageMap[idx] 	= -1;
			InstUsageMap[idx] 	= -1;
				UsageMap[idx] 	= -1;
			QFVIPRConfigI->SetCache      ( incr,  QFVI_MAX_CURRENT );
			QFVIPRIClampMax->SetCache    ( incr,  QFVI_MAX_CURRENT  );
			QFVIPRIClampMin->SetCache    ( incr, -QFVI_MAX_CURRENT  );
			QFVIPRMeasureIRange->SetCache( incr,  QFVI_MAX_CURRENT );

			QFVIPRConfigV->SetCache      ( incr,  QFVI_MAX_VOLTAGE );
			QFVIPRVClampMax->SetCache    ( incr,  QFVI_MAX_VOLTAGE  );
			QFVIPRVClampMin->SetCache    ( incr, -QFVI_MAX_VOLTAGE  );
			QFVIPRMeasureVRange->SetCache( incr,  QFVI_MAX_VOLTAGE );

			QFVIPRConfigMode->SetCache   (incr, VI_CONFIG_PULSED);
			QFVIPRChannelState->SetCache (incr, CS_ALONE );
		}
		UTLPinTypeStruct ptStruct( pinTypeID );
		UTLPinType       pinType( ptStruct.PinTypeObjID );

		// update hw constraints
		if(is_QFVI_PHX)
		{
			Cosmos::Mutex::Lock lock(g_mutex);
			pinType.UpdateHWConstraint( hwType, PINTYPE_CURRENT, -QFVI_MAX_CURRENT, QFVI_MAX_CURRENT );
			pinType.UpdateHWConstraint( hwType, PINTYPE_VOLTAGE, -QFVI_MAX_VOLTAGE, QFVI_MAX_VOLTAGE );
		}
		else
		{
			pinType.UpdateHWConstraint( hwType, PINTYPE_CURRENT, -QFVI_MAX_CURRENT, QFVI_MAX_CURRENT );
			pinType.UpdateHWConstraint( hwType, PINTYPE_VOLTAGE, -QFVI_MAX_VOLTAGE, QFVI_MAX_VOLTAGE );
		}
	}
#if 0
	printf( "\t\t   $$$$$$$$$$  QFVI_PR_CONFIG_SETUP::SetPinsIndependent :: done\n\n" );
#endif

}

bool QFVI_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	bool validated = true;
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
	FloatM1D        maxV (pins.GetNumPins(), st.MaxV);
	FloatM1D        maxI (pins.GetNumPins(), st.MaxI);
	VIConfigModeM1D config (pins.GetNumPins(), (st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK) ?  VIConfigModeM(VI_CONFIG_PULSED) : st.Config);
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
#if 0
			printf( "\n\t #############  QFVI_PR_CONFIG_SETUP::Validate : case UTL_VI_SET_CONFIG_INDEPENDENT_TASK\n" );
#endif
				// "SetConfigIndependent() can be applied to any channel
				// and will automatically set all other channels in group to the independent mode also,
        	break;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        {
            utl_IPinMLIter piter;
			utl_IRWFloatM1DIter maxVIter (maxV, piter);
			utl_IRWFloatM1DIter maxIIter (maxI, piter);
			utl_IREnumM1DIter   configIter( config, piter );

#if 0
			printf( "\n\t #############  QFVI_PR_CONFIG_SETUP::Validate : case UTL_VI_SET_CONFIG_WITH_MODE_TASK or UTL_VI_SET_CONFIG_NO_MODE_TASK\n" );
#endif
			int 	pinsPgid  = pins.GetPgid();
			int		idx = 0;
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                unsigned pinTypeID 	= (*piter).GetPinTypeID();
                int      hwType    	= (*piter).GetHardwareType();
				int 	 pinPgid   	= (*piter).GetPgid();
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;

#if 0
				printf( "\t\t  #####  Validate ::  idx %2d : pinsPgid %5d ==> pinTypeID %3d :: instance %5d :: pgid %5d :: '%s' :: PgidMap-%d %5d : %5d/%3d || PgidMap-%d %5d : %5d/%5d\n", 
								idx++, pinsPgid, pinTypeID, instance, pinPgid, ((std::string)(*piter).GetPinName()).c_str(),
								instance, PgidUsageMap[ instance ], InstUsageMap[ instance ], UsageMap[ instance ], 
								instPair, PgidUsageMap[ instPair ], InstUsageMap[ instPair ], UsageMap[ instPair ]);
#endif

                // bail out if pinTypeID is invalid
                if ( pinTypeID == utl_PinSRec::MaxPinTypeID )
                {
                    // pinType is invalid
                    UTL_ReportError (UTL_ERR_INVALID_PIN,
                                     "Invalid Pin specified for SetConfig().",
                                     *((const utl_PinSRec*)piter), UTL_VOID, __FILE__, __LINE__);
                    validated = false;
                }
                else
                {
                    UTLPinTypeStruct ptStruct(pinTypeID);
                    UTLPinType       pinType(ptStruct.PinTypeObjID);
                    if ( pinType.GetBasicType() == PINTYPE_VI_PIN )
                    {
                        UTLVIPinType powerPT = pinType.GetVIPinType();
                        if (powerPT.Valid() && powerPT.CheckControlFlag(UTLVIPinType::AllowGanging))
                        {
                            if (powerPT.GetMaxAbsoluteCurrent() > QFVI_MAX_CURRENT)
                            {
                                // this is ganged from package tool; not valid to use with SetConfig()
                                UTL_ReportError (UTL_ERR_INVALID_PIN,
                                                 "Invalid Pin (Ganged) specified for SetConfig().",
                                                 *((const utl_PinSRec*)piter), UTL_VOID, __FILE__, __LINE__);
                                validated = false;
                            }
                        }
                    }
                    else
                    {
                        // Invalid pin; must be PINTYPE_VI_PIN
                        UTL_ReportError (UTL_ERR_INVALID_PIN,
                                         "Invalid Pin Type specified for SetConfig().",
                                         *((const utl_PinSRec*)piter), UTL_VOID, __FILE__, __LINE__);
                        validated = false;
                    }
                }
#if 0
				if ( VI_CONFIG_CONTINUOUS == *configIter )
				{
					if( is_QFVI_PHX )
					{
						if ( FPVIx_MAX_CURRENT_CONT < *maxIIter )				//	DMDx max continous current
						{
							UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
								"For Continuous mode, maximum current should be <= 2.5 A",
								*piter,
								"Specified current", FloatS(*maxIIter),
								__FILE__, __LINE__);
								validated = false;
						}
					}
					else
					{
						if ( QFVI_MAX_CURRENT_CONT < *maxIIter )					//	X series max continous current
						{
							UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
								"For Continuous mode, maximum current should be <= 1.5 A",
								*piter,
								"Specified current", FloatS(*maxIIter),
								__FILE__, __LINE__);
								validated = false;
						}
					}
				}
#endif
            }
    		if ( validated && st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK )
    		{
                VIConfigModeM1D config(pins.GetNumPins(), st.Config);
                if (!QFVIPropMan->ValidateProperty (VI_PR_CONFIG_MODE, pins, config) )
    		        validated = false;
   	        }
            break;
        }
        default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.SetConfig)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	  		validated = false;
    }
    return validated;
}

void QFVI_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

	switch (st.Task)
	{
		case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
		{
#if 0
			printf( "\n\t #############  QFVI_PR_CONFIG_SETUP::Write : case UTL_VI_SET_CONFIG_INDEPENDENT_TASK\n" );
#endif
			SetPinsIndependent(pins);
			break;
		}

		case  UTL_VI_SET_CONFIG_NO_MODE_TASK:
		case  UTL_VI_SET_CONFIG_WITH_MODE_TASK:
		{
			FloatM1D        maxV (pins.GetNumPins(), st.MaxV);
			FloatM1D        maxI (pins.GetNumPins(), st.MaxI);
			VIConfigModeM1D config (pins.GetNumPins(), (st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK) ?
							VIConfigModeM(VI_CONFIG_PULSED) : st.Config);

#if 0
			printf( "\n\t #############  QFVI_PR_CONFIG_SETUP::Write : case UTL_VI_SET_CONFIG_WITH_MODE_TASK or UTL_VI_SET_CONFIG_NO_MODE_TASK\n" );
					std::cout << "\t $$$$$$$$$  MAXV   = " << maxV << std::endl;
					std::cout << "\t $$$$$$$$$  MAXI   = " << maxI << std::endl;
					std::cout << "\t $$$$$$$$$  CONFIG = " << config << std::endl;
#endif
			bool redundant = true;
			utl_IPinMLIter      piter;
			utl_IRWFloatM1DIter maxVIter (maxV, piter);
			utl_IRWFloatM1DIter maxIIter (maxI, piter);
			utl_IREnumM1DIter   configIter( config, piter );

			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = qfviIndexer->GetPinInstance( *piter );
				if (! QFVIPRConfigV->IsRedundant (instance, *maxVIter) ||
						! QFVIPRConfigI->IsRedundant (instance, *maxIIter) ||
						((st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK) && !QFVIPRConfigMode->IsRedundant (instance, *configIter)))
				{
					redundant = false;
					break;
				}
			}
			if (redundant)
			{
				break;
			}

			SetPinsIndependent(pins);

			int 	pinsPgid  = pins.GetPgid();
#if 0
			int		idx = 0;
            for (piter = pins.Begin(); !piter.End(); piter++, idx++)
            {
				int 	 pinPgid   	= (*piter).GetPgid();
            	int 	instance 	= qfviIndexer->GetPinInstance( *piter );
				int 	instPair 	= ((instance / 8 ) * 8 ) + (instance + 4) % 8;

				printf( "\t\t  #####   Write :: idx %2d : pinsPgid %5d ==> :: instance %5d :: pgid %5d :: '%s' :: PgidMap-%d %5d : %3d || PgidMap-%d %5d : %3d\n", 
								idx, pinsPgid, instance, pinPgid, ((std::string)(*piter).GetPinName()).c_str(),
								instance, PgidUsageMap[ instance ], UsageMap[ instance ], 
								instPair, PgidUsageMap[ instPair ], UsageMap[ instPair ]);
			}
#endif

            for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int 	pinPgid  = (*piter).GetPgid();
				int 	instance = qfviIndexer->GetPinInstance( *piter );
				UINT 	channel  = mapToQfviBoardChannel( piter );
				UINT slot	= (*piter).GetBoardSlot();

				double vmax = *maxVIter;
				double imax = *maxIIter;
				VI_CONFIG_MODE  configMode = (VI_CONFIG_MODE)*configIter;
				bool			continuous = (configMode == VI_CONFIG_CONTINUOUS); 

				STISTATUS status = Qfvi->SetInterconnectMode(slot, channel, vmax, imax, continuous );
				if (status == STISTATUS_ERROR)
				{
					UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Could not resolve configuration",
									*((const utl_PinSRec*)piter), 
									"Vmax", (FloatS)vmax,
									"Imax", (FloatS)imax,
									"Config Mode", (VIConfigModeS)configMode,
									__FILE__, __LINE__);
				}
				else
				{
					UINT numChannels = 0;
					UINT masterChannel = 0;
					std::string gangMode;
					// update usagemap
					QFVIGangInfo::GetGangInfo( vmax, imax, channel, continuous, gangMode, masterChannel, numChannels );

					masterChannel += (UINT) ( floor( instance / MAX_CHANNEL_PER_BOARD ) * MAX_CHANNEL_PER_BOARD );
#if 0
					printf( "\n\t\t   #########  QFVI_PR_CONFIG_SETUP:: Write ==>> instance %5d :: masterChannel %3d  numChan %3d  :: vmax %8.3f  imax %8.3f  :: %s\n",
											instance, masterChannel, numChannels, vmax, imax, continuous ? "CONT" : "PULSED" );
#endif
					for (int idx = masterChannel, incr = instance; idx < masterChannel + numChannels; idx++, incr++)
					{
						PgidUsageMap[ incr ] = pinsPgid;
						InstUsageMap[ incr ] = instance;
							UsageMap[ incr ] = pinPgid;
#if 0
						printf( "\t\t                      idx %2d : pinsPgid %5d ==> instance %5d  :: pgid %5d :: '%s'\n", 
								idx, pinsPgid, incr, pinPgid, ((std::string)(*piter).GetPinName()).c_str() );
#endif
						QFVIPRConfigV->SetCache (incr, vmax);
						QFVIPRConfigI->SetCache (incr, imax);
						if (st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK)
								QFVIPRConfigMode->SetCache (incr, configMode);
					}
					QFVIPRChannelState->SetCache (instance, CS_MASTER );

					UTLPinTypeStruct ptStruct( (*piter).GetPinTypeID() );
					UTLPinType       pinType( ptStruct.PinTypeObjID );
					int      hwType    = (*piter).GetHardwareType();

					// update hw constraints
					if(is_QFVI_PHX)
					{
						Cosmos::Mutex::Lock lock(g_mutex);
						pinType.UpdateHWConstraint( hwType, PINTYPE_CURRENT, -imax, imax );
						pinType.UpdateHWConstraint( hwType, PINTYPE_VOLTAGE, -vmax, vmax );
					}
					else
					{
						pinType.UpdateHWConstraint( hwType, PINTYPE_CURRENT, -imax, imax );
						pinType.UpdateHWConstraint( hwType, PINTYPE_VOLTAGE, -vmax, vmax );
					}
				}
			}	// for (piter = pins.Begin(); !piter.End(); piter++)
		    int num_pins = pins.GetNumPins();
			VIGateStateM1D gateStateM1D  (num_pins, VI_GATE_OFF_LOZ);
            QFVIPropMan->WriteProperty(VI_PR_GATE_STATE, pins, gateStateM1D);
            VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
            VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
            QFVIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins,
                                       UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

#if 0
			printf( "\n\t  ################  SetConfig done...\n\n" );
#endif

			break;
		}

		default:
		break;
  }
}



class QFVI_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    QFVI_PR_MEASURE_INITIALIZE ():
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value)
    {
        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = qfviIndexer->GetPinInstance( *piter );
            UINT channel = mapToQfviBoardChannel( piter );
            UINT slot = (*piter).GetBoardSlot();

			// Figure out the ranges based on the rails:
            double vmax, imax;

            imax = QFVI_MAX_CURRENT;
            vmax = QFVI_MAX_VOLTAGE;


            // Update the measure range and the cache:
			QFVI_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, imax);
			Qfvi->SetMeasure( slot, channel, QFVI_MODE_VOLTAGE, QFVI_INIT_VRANGE, VI_FILTER_LOW_PASS );
      // no need to wait for SET_MEASURE_DELAY since not immediately followed by MeasureSetup()
      Qfvi->ClearSampleMemory(slot, channel);

            QFVIPRMeasureVRange->SetCache  (instance, vmax);
            QFVIPRMeasureSamples->SetCache (instance, 1);
            QFVIPRMeasureDelay->SetCache   (instance, QFVI_SAMPLE_PERIOD_MINIMUM_R);
            QFVIPRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE);
            QFVIPRMeasureFilterType->SetCache (instance, VI_FILTER_LOW_PASS);
            QFVIPRMeasureType->SetCache (instance, VI_MEASURE_V);
        }
		QFVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
		QFVI_PR_MEASURE_SETUP::LastMeasureType    = QFVI_MODE_VOLTAGE;
    }
};


class QFVI_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:
    QFVI_PR_MEASURE_CLEAR ():
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_CLEAR, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value)
    {
        // Use this array to skip the clearing of duplicate slots.

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot    = (*piter).GetBoardSlot();
            UINT channel = mapToQfviBoardChannel( piter );
           	Qfvi->ClearSampleMemory(slot, channel);
        }
    }
};


class QFVI_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    QFVI_PR_READ_MEASURE_COUNT ( int maxResources ):
        UTL_PROPERTY_UNSIGNED_PM1D (
        	VI_PR_READ_MEASURE_COUNT, UTL_PROPERTY_WITHOUT_CACHE,
            maxResources, 0, *qfviIndexer)  {}

    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
    {
    	// The legacy function returns the same fifo count for all channels
        // of the board, i.e. the channel argument is ignored.
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter (value, piter);
        // generic VI.ReadMeasureCount() does not call WaitForSystem
        // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
	if(is_QFVI_PHX)
	{
	    Cosmos::Mutex::Lock lock(g_mutex);
	    DelayManager->WaitForSystem( "QFVI_RM" );
	}
	else
	{
	    DelayManager->WaitForSystem( "QFVI_RM" );
	}

	for (piter = pins.Begin() ; !piter.End() ; piter++)
		*viter = Qfvi->ReadSampleCount ((*piter).GetBoardSlot(), mapToQfviBoardChannel( piter ));
    }
};


class QFVI_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_READ_MEASURE_AVERAGE ( UTL_PROPERTY_DESCRIPTION description, int maxResources ):
        UTL_PROPERTY_FLOAT_PM1D (
        	VI_PR_READ_MEASURE_AVERAGE, description,
            maxResources, 0, *qfviIndexer) {}

    void Read 							(const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement 		(const utl_IPinML& pins, FloatM1D& value);
    void MeasureSerial                  (const utl_IPinML& pins, FloatM1D& value);
    void MeasureParallel                (const utl_IPinML& pins, FloatM1D& value);

} *QFVIPRReadMeasureAverage;

void QFVI_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
//        This function covers the following cases:
// 1. A parallel measurement has been started. In this case it needs
//    to wait and read the results.
// 2. An immediate measurement in serial mode has been acknowledged. In
//    this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In
//    this case it needs to separate the channels in parallel groups and
//    arm/wait/read the groups one at a time.
{
	// generic VI.ReadMeasureAverage() does not call WaitForSystem, handles it in callees
	if (QFVI_PR_MEASURE_SETUP::LastMeasureStarted)
    	ReadStartedMeasurement (pins, value);
    else if (QFVIPRMeasureMethod->GetCache() == MEASURE_SERIAL)
    	MeasureSerial (pins, value);
    else // parallel
    	MeasureParallel (pins, value);
}

void QFVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
// There is one measurement per board that has been started.
// We need to wait for it and read the result.
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);

  // wait delay appended at measure start
  // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
  if(is_QFVI_PHX) {
    Cosmos::Mutex::Lock lock(g_mutex);
    DelayManager->WaitForSystem("QFVI_RM");
  }
  else
    DelayManager->WaitForSystem("QFVI_RM");

    double timeout = QFVIPRTimeout->GetCache();

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int  instance = qfviIndexer->GetPinInstance( *piter );
        UINT slot     = (*piter).GetBoardSlot();
        UINT channel  = mapToQfviBoardChannel( piter );

        UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
		double invalid_value = QFVIPRInvalidMeasureValue->GetCache (instance);
        STISTATUS status = STISTATUS_OK;

		// Read the result:
        int fifo_count = Qfvi->ReadSampleCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ?
        	Qfvi->ReadMeasuredAverage (slot, channel, read_count): invalid_value;

        // Check for unlikely fallout because of bad HW:
        if (result == INVALID_FLOAT) result = invalid_value;

        // Save it in the destination and the cache for GDT:
        *viter = result;
        SetCache (instance, result);
    }
}

void QFVI_PR_READ_MEASURE_AVERAGE::MeasureSerial (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    double timeout = QFVIPRTimeout->GetCache();

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
    {
    	utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

        double range = (QFVI_PR_MEASURE_SETUP::LastMeasureType == QFVI_MODE_CURRENT) ?
                        QFVIPRMeasureIRange->GetCache(instance):
                        QFVIPRMeasureVRange->GetCache(instance);
       	BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;

    	// Start the measure:
    	Qfvi->SetMeasure  ( slot, channel, QFVI_PR_MEASURE_SETUP::LastMeasureType, range, measFilter );

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
    }
    // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    DelayManager->Wait(SET_MEASURE_DELAY);

    for (piter = pins.Begin(); !piter.atEnd(); ++piter)
    {
    	utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

    	// Get settings:
    	UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
    	double delay		 = QFVIPRMeasureDelay->GetCache(instance);
		double invalid_value = QFVIPRInvalidMeasureValue->GetCache(instance);

    	Qfvi->MeasureSetup (slot, channel, QFVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

    	// Wait for the measurement to finish:
    	if (!isSeqRecording) { // sequencer is always in sync with hw
    	  reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
    	  reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
    	}
    	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    	DelayManager->Wait(calculateMeasureSetupDelay(samples, delay));

		// Read the result:
        int fifo_count = Qfvi->ReadSampleCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            	         (fifo_count > 0) ? fifo_count: 0;
        double result = (read_count > 0) ?
        	   Qfvi->ReadMeasuredAverage (slot,channel,read_count): invalid_value;

        // Check for unlikely fallout because of bad HW:
        if (result == INVALID_FLOAT) result = invalid_value;

        // Save it in the destination and the cache for GDT:
        *viter = result;
        SetCache (instance, result);
    }
}


void QFVI_PR_READ_MEASURE_AVERAGE::MeasureParallel (const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in parallel mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);
    double timeout = QFVIPRTimeout->GetCache();

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
    {
    	utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

		double range = (QFVI_PR_MEASURE_SETUP::LastMeasureType == QFVI_MODE_CURRENT) ?
			            QFVIPRMeasureIRange->GetCache (instance):
			            QFVIPRMeasureVRange->GetCache (instance);
       	BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;

		// Start the measure:
		Qfvi->SetMeasure  ( slot, channel, QFVI_PR_MEASURE_SETUP::LastMeasureType, range, measFilter );

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
    }
    // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    DelayManager->Wait(SET_MEASURE_DELAY);

    double timewait(0.0);
    for (piter = pins.Begin(); !piter.atEnd(); ++piter)
    {
      utl_PinSRec const &pinsrec(*piter);
    	int  instance = qfviIndexer->GetPinInstance(pinsrec);
    	UINT channel  = pinsrec.GetBoardChannel();
    	UINT slot     = pinsrec.GetBoardSlot();

		// Get settings:
		UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
		double delay		 = QFVIPRMeasureDelay->GetCache(instance);

		Qfvi->MeasureSetup (slot, channel, QFVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
    	double delayl(calculateMeasureSetupDelay(samples, delay));
    	if (timewait < delayl)
    	  timewait = delayl;

    	if (!isSeqRecording) { // sequencer is always in sync with hw
        // sync with hw to "flush" before next MeasureSetup() of same slot and as last sync point if not same slot
        // else viQfviHUT fails Ripple test and FIMVIAverage intermittently fails marginally
        reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
        reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
      }
    }
    // Wait for the measurement to finish:
    // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    DelayManager->Wait(timewait);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance = qfviIndexer->GetPinInstance( *piter );
    	UINT channel  = mapToQfviBoardChannel( piter );
    	UINT slot     = (*piter).GetBoardSlot();

		// Get settings:
		UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
		double invalid_value = QFVIPRInvalidMeasureValue->GetCache (instance);

		STISTATUS status = STISTATUS_OK;

		// Read the result:
        int fifo_count = Qfvi->ReadSampleCount (slot, channel);
		int read_count = (samples <= fifo_count) ? samples:
    					 (fifo_count > 0) ? fifo_count: 0;
		double result = (status == STISTATUS_OK && read_count > 0) ?
		Qfvi->ReadMeasuredAverage (slot,channel,read_count): invalid_value;

		// Check for unlikely fallout because of bad HW:
		if (result == INVALID_FLOAT) result = invalid_value;

		// Save it in the destination and the cache for GDT:
		*(viter) = result;
		SetCache (instance, result);
    }
}


class QFVI_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    QFVI_PR_READ_MEASURE_SAMPLES (UTL_PROPERTY_DESCRIPTION description):
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, description) {}

    void Read 							(const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasure 			(const utl_IPinML& pins, FloatM2D& value);
    void MeasureSerial                  (const utl_IPinML& pins, FloatM2D& value);
    void MeasureParallel                (const utl_IPinML& pins, FloatM2D& value);
};

void QFVI_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
// This function covers the following cases:
// 1. A parallel triggered measurement has been armed. In this case it needs
//    to wait and read the results.
// 2. An immediate measurement in serial mode has been acknowledged. In
//    this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In
//    this case it needs to separate the channels in parallel groups and
//    arm/wait/read the groups one at a time.
{
	// generic VI.ReadMeasureSamples() does not call WaitForSystem, handles it in callees
	if (QFVI_PR_MEASURE_SETUP::LastMeasureStarted)
    	ReadStartedMeasure (pins, value);
    else if (QFVIPRMeasureMethod->GetCache() == MEASURE_SERIAL)
   		MeasureSerial (pins, value);
    else // parallel
   		MeasureParallel (pins, value);
}

void QFVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);

  // wait delay appended at measure start
  // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
  if(is_QFVI_PHX) {
    Cosmos::Mutex::Lock lock(g_mutex);
    DelayManager->WaitForSystem("QFVI_RM");
  }
  else
    DelayManager->WaitForSystem("QFVI_RM");

    double timeout = QFVIPRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int 	instance = qfviIndexer->GetPinInstance( *piter );
            UINT 	slot   	 = (*piter).GetBoardSlot();
            UINT 	channel  = mapToQfviBoardChannel( piter );
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
			double invalid_value = QFVIPRInvalidMeasureValue->GetCache (instance);

			// Read the result:
            int fifo_count = Qfvi->ReadSampleCount (slot, channel);
            int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;

            if (read_count > value_dim)
            {
            	UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"The array size is insufficient to store the collected samples.",
                    *piter,
                    "Array size", 			FloatS(value_dim),
                    "Collected samples", 	FloatS(read_count),
                   	__FILE__, __LINE__);
                return;
            }

            if (read_count > 0)
              if (QFVIPRChannelState->GetCache( instance ) == CS_MASTER)
                {
            	  UINT *pin_res = &channel;
            	  Qfvi->ReadMeasuredM (&slot, pin_res, 1, &dest, &read_count);
                }
              else if (QFVIPRChannelState->GetCache( instance ) == CS_ALONE)
            	  Qfvi->ReadMeasured (slot, channel, dest, read_count);
              else if (QFVIPRChannelState->GetCache( instance ) == CS_SLAVE)
				{
				  UTL_ReportError (UTL_ERR_GENERIC_WARNING,
					 "Slave channel can't be used for ReadMeasureSamples API in ganging mode",
					 *piter,
					 "Channel",  IntS(instance),
					 __FILE__, __LINE__);
				  continue;
				}

              // Pad the destination with the invalid value:
              double *ptr = dest + read_count;
              double *endptr = dest + value_dim;
              while (ptr < endptr)
            	   *ptr++ = invalid_value;
        }
    }
}

void QFVI_PR_READ_MEASURE_SAMPLES::MeasureSerial (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int    value_dim = value.GetSize(1);
    double timeout = QFVIPRTimeout->GetCache();

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
	for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
	{
		utl_PinSRec const &pinsrec(*piter);
		int  instance = qfviIndexer->GetPinInstance(pinsrec);
		UINT channel  = pinsrec.GetBoardChannel();
		UINT slot     = pinsrec.GetBoardSlot();

			double range = (QFVI_PR_MEASURE_SETUP::LastMeasureType == QFVI_MODE_CURRENT) ?
				            QFVIPRMeasureIRange->GetCache (instance):
				            QFVIPRMeasureVRange->GetCache (instance);
			BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;

        	// Start the measure:
        	Qfvi->SetMeasure  ( slot, channel, QFVI_PR_MEASURE_SETUP::LastMeasureType,	range, measFilter );

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
	}
	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
	DelayManager->Wait(SET_MEASURE_DELAY);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.atEnd(); ++piter)
        {
        	utl_PinSRec const &pinsrec(*piter);
        	int     instance = qfviIndexer->GetPinInstance(pinsrec);
        	UINT 	channel  = pinsrec.GetBoardChannel();
        	UINT 	slot     = pinsrec.GetBoardSlot();
        	double	*dest    = stptr + value_dim * pinsrec.GetPinIndex();

        	// Get settings:
        	UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
        	double delay		 = QFVIPRMeasureDelay->GetCache(instance);
			double invalid_value = QFVIPRInvalidMeasureValue->GetCache (instance);

        	Qfvi->MeasureSetup (slot, channel, QFVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

    	// Wait for the measurement to finish:
    	if (!isSeqRecording) { // sequencer is always in sync with hw
    	  reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
    	  reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
    	}
    	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
    	DelayManager->Wait(calculateMeasureSetupDelay(samples, delay));

			// Read the result:
            int fifo_count = Qfvi->ReadSampleCount (slot, channel);
            int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;
            if (read_count > value_dim)
            {
            	UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                	"The array size is insufficient to store the collected samples.",
                    *piter,
                    "Array size", 			FloatS(value_dim),
                    "Collected samples", 	FloatS(read_count),
                   	__FILE__, __LINE__);
                return;
            }
			if (read_count > 0)
	          if (QFVIPRChannelState->GetCache( instance ) == CS_MASTER)
	            {
	          	  UINT *pin_res = &channel;
	           	  Qfvi->ReadMeasuredM (&slot, pin_res, 1, &dest, &read_count);
	            }
	          else if (QFVIPRChannelState->GetCache( instance ) == CS_ALONE)
	              Qfvi->ReadMeasured (slot, channel, dest, read_count);
	          else if (QFVIPRChannelState->GetCache( instance ) == CS_SLAVE)
				{
				  UTL_ReportError (UTL_ERR_GENERIC_WARNING,
					 "Slave channel can't be used for ReadMeasureSamples API in ganging mode",
					 *piter,
					 "Channel",  IntS(instance),
					 __FILE__, __LINE__);
				  continue;
				}

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr)
            	*ptr++ = invalid_value;
        }
    }
}


void QFVI_PR_READ_MEASURE_SAMPLES::MeasureParallel (const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in parallel mode
{

    utl_IPinMLIter piter;
    int    value_dim = value.GetSize(1);
    double timeout = QFVIPRTimeout->GetCache();
	double  *stptr, *spptr;

    UINT   *chan_ary = new UINT[MAX_CHANNEL_SIZE];
    UINT   *slot_ary = new UINT[MAX_CHANNEL_SIZE];
    int    *samplesArr = new int[MAX_CHANNEL_SIZE];
    unsigned short  cnt = 0;

	bool isSeqRecording(IsSeqRecord());
	if (!isSeqRecording)
	{
	// Check for gate state if it is off pop up error message
	for (piter = pins.Begin() ; !piter.End() ; piter++){
		int instance = qfviIndexer->GetPinInstance( *piter );
		if (QFVIPRGateState->GetCache( instance ) != VI_GATE_ON)
		{
			UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, "Instrument FPVIx should be gated on before starting the measurement.",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			break;
		}
	}
	}

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
	for (piter = pins.Begin(); !piter.atEnd(); ) // increment at end of block
	{
		utl_PinSRec const &pinsrec(*piter);
		int  instance = qfviIndexer->GetPinInstance(pinsrec);
		UINT channel  = pinsrec.GetBoardChannel();
		UINT slot     = pinsrec.GetBoardSlot();

        	double range =  (QFVI_PR_MEASURE_SETUP::LastMeasureType == QFVI_MODE_CURRENT) ?
        			QFVIPRMeasureIRange->GetCache (instance):
        				QFVIPRMeasureVRange->GetCache (instance);
			BOOL  measFilter = (QFVIPRMeasureFilterType->GetCache ( instance ) == VI_FILTER_LOW_PASS) ? TRUE : FALSE;

        			// Start the measure:
   			Qfvi->SetMeasure( slot, channel, QFVI_PR_MEASURE_SETUP::LastMeasureType, range, measFilter );

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
	}
	// must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
	DelayManager->Wait(SET_MEASURE_DELAY);

	double timewait(0.0);
  // must keep site-pin loops because cnt (used in later site-pin loops) depends on it
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    for (piter = pins.Begin(*siter); !piter.atEnd(); ) { // increment at end of block
      utl_PinSRec const &pinsrec(*piter);
      int  instance = qfviIndexer->GetPinInstance(pinsrec);
      UINT channel  = pinsrec.GetBoardChannel();
      UINT slot     = pinsrec.GetBoardSlot();

        	// Get settings:
        	UINT   samples 		 = QFVIPRMeasureSamples->GetCache(instance);
        	double delay		 = QFVIPRMeasureDelay->GetCache(instance);
   			Qfvi->MeasureSetup (slot, channel, QFVI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
    	double delayl(calculateMeasureSetupDelay(samples, delay));
    	if (timewait < delayl)
    	  timewait = delayl;

      slot_ary[cnt]   = slot;
      chan_ary[cnt]   = channel;
      samplesArr[cnt] = samples;
      ++cnt;

    	++piter; // increment after last use of value iters
    	if (!isSeqRecording) // sequencer is always in sync with hw
        // sync totalDelay with hw on slot switch (next best to "last MeasureSetup() of each slot")
        if (piter.atEnd() || (!piter.atEnd() && slot != (*piter).GetBoardSlot())) {
          reg.setRegisterBus(pinsrec.GetTesterBusResourceItem().getRegisterBus());
          reg.getTag(0); // translates in blocking read on XSeries, tag sync point on DMDx
        }
    }
  // Wait for the measurement to finish:
  // must use DelayManager instead of hwc.usDelay() to get Sequencer support on XSeries
  DelayManager->Wait(timewait);

    double **results2d;
    results2d = new double  * [cnt];
    for (int i = 0; i< cnt; i++)
    	results2d [i] = new double [value_dim];

    Qfvi->ReadMeasuredM(slot_ary, chan_ary, cnt, results2d, samplesArr);
    int chanCount = 0;

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
    	SITE site = *siter;
    	FloatS2DRef data_ref = value[site];
    	data_ref.GetPointers(stptr, spptr);

    	// Read the channels for the current site:
        for (piter = pins.Begin(site); !piter.End(); piter++)
    	{
        	int  pinIndex = (*piter).GetPinIndex();
    		int  instance = qfviIndexer->GetPinInstance( *piter );
    		UINT samples  = QFVIPRMeasureSamples->GetCache(instance);
    		double invalid_value = QFVIPRInvalidMeasureValue->GetCache (instance);
            double  *dest    = stptr + value_dim * pinIndex;

			if (samplesArr[chanCount]<samples)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						"The array size is insufficient to store the collected samples.",
						HWTypeQFVI,
						"Array size", 			FloatS(samples),
						"Collected samples", 	FloatS(samplesArr[chanCount]),
						__FILE__, __LINE__);
				for (int i = 0; i< cnt; i++)
					delete [] results2d [i];
				delete [] results2d;

				delete[] chan_ary;
				delete[] slot_ary;
				delete[] samplesArr;
				return;
			}
    		for (int i=0; i<samples; i++)
    		{
    			if (i < samplesArr[chanCount])
    				*dest++ = results2d[chanCount][i];
    			else
    				*dest++ = invalid_value;
    		}
   			chanCount++;
    	}
    }
    for (int i = 0; i< cnt; i++)
    	 delete [] results2d [i];
    delete [] results2d;

    delete[] chan_ary;
    delete[] slot_ary;
    delete[] samplesArr;
}


///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

//-------------------------------------
// property VI_PR_TRANSIENTDETECT_MODE
//-------------------------------------

class QFVI_PR_TRANSIENTDETECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS>
{
public:
	QFVI_PR_TRANSIENTDETECT_MODE (int maxResources)
		: UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS> (
			VI_PR_TRANSIENTDETECT_MODE,
			(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
			maxResources, VI_TRANSIENT_TRIP_BOTH, *qfviIndexer)
	{
		AddConstraint (VI_TRANSIENT_TRIP_HIGH);
		AddConstraint (VI_TRANSIENT_TRIP_LOW);
		AddConstraint (VI_TRANSIENT_TRIP_BOTH);
		AddConstraint (VI_TRANSIENT_TRIP_NONE);
	}
} *QFVIPRTransientDetectMode;

//-------------------------------------
// property VI_PR_TRANSIENTDETECT_TYPE
//-------------------------------------

class QFVI_PR_TRANSIENTDETECT_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
{
public:
	QFVI_PR_TRANSIENTDETECT_TYPE (int maxResources)
		: UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (
			VI_PR_TRANSIENTDETECT_TYPE,
			(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
			maxResources, VI_MEASURE_V, *qfviIndexer)
	{
		AddConstraint (VI_MEASURE_V);
		AddConstraint (VI_MEASURE_I);
	}
} *QFVIPRTransientDetectType;

//--------------------------------------
// property VI_PR_TRANSIENTDETECT_HILIM
//--------------------------------------

class QFVI_PR_TRANSIENTDETECT_HILIM: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_TRANSIENTDETECT_HILIM (int maxResources)
		: UTL_PROPERTY_FLOAT_PM1D (
			VI_PR_TRANSIENTDETECT_HILIM,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			maxResources, QFVI_MAX_VOLTAGE, *qfviIndexer) {}
#if 0
	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			int instance = qfviIndexer->GetPinInstance(*pinItr);
			double configV = QFVIPRConfigV->GetCache(instance);

			*minItr = -configV - 1.0;
			*maxItr = configV + 1.0;
		}
	}
#endif

} *QFVIPRTransientDetectHiLim;

//--------------------------------------
// property VI_PR_TRANSIENTDETECT_LOLIM
//--------------------------------------

class QFVI_PR_TRANSIENTDETECT_LOLIM: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QFVI_PR_TRANSIENTDETECT_LOLIM (int maxResources)
		: UTL_PROPERTY_FLOAT_PM1D (
			VI_PR_TRANSIENTDETECT_LOLIM,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
			maxResources, QFVI_MIN_VOLTAGE, *qfviIndexer) {}
#if 0
	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter pinItr;
		utl_IRWFloatM1DIter minItr(min, pinItr);
		utl_IRWFloatM1DIter maxItr(max, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
		{
			int instance = qfviIndexer->GetPinInstance(*pinItr);
			double configV = QFVIPRConfigV->GetCache(instance);

			*minItr = -configV - 1.0;
			*maxItr = configV + 1.0;
		}
	}
#endif

} *QFVIPRTransientDetectLoLim;

//---------------------------------------
// property VI_PR_TRANSIENTDETECT_ENABLE
//---------------------------------------

class QFVI_PR_TRANSIENTDETECT_ENABLE: public UTL_PROPERTY_BOOL_PM1D
{
public:
	QFVI_PR_TRANSIENTDETECT_ENABLE (int maxResources)
		: UTL_PROPERTY_BOOL_PM1D (
			VI_PR_TRANSIENTDETECT_ENABLE,
			(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
			maxResources, false, *qfviIndexer) {}
} *QFVIPRTransientDetectEnable;

//--------------------------------------
// property VI_PR_TRANSIENTDETECT_SETUP
//--------------------------------------

class QFVI_PR_TRANSIENTDETECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QFVI_PR_TRANSIENTDETECT_SETUP() : UTL_PROPERTY_STRUCT_PINML (VI_PR_TRANSIENTDETECT_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


// Validation against pins. The structure-based properties need to have this, because the system does not know to which
// properties the structure members correspond.
bool QFVI_PR_TRANSIENTDETECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&) value;

	if (!is_QFVI_PHX) // isn't QFVIx ?
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			"Unsupported API: VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect, Transient Detect not supported for this type of QFVI",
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
					HWTypeQFVI, "Value", st.VIMode,
					__FILE__, __LINE__);
				return false;
			}

			VI_TRANSIENT_STATUS limMode = st.LimMode;
			if (limMode < VI_TRANSIENT_TRIP_HIGH || limMode > VI_TRANSIENT_TRIP_NONE)
			{
				UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
					"Invalid Transient Detect limit mode",
					HWTypeQFVI, "Value", st.LimMode,
					__FILE__, __LINE__);
				return false;
			}

			utl_IPinMLIter 	   piter;
			utl_IRFloatM1DIter hliter (st.HighLimit, piter);
			utl_IRFloatM1DIter lliter (st.LowLimit, piter);

			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = qfviIndexer->GetPinInstance(*piter);
				double max_value = (VImode == VI_MEASURE_V) ? QFVIPRConfigV->GetCache(instance) + 1.0  // +1V
				                                            : QFVIPRMeasureIRange->GetCache(instance) * 1.1; // +10%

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

				if (lvalue >= hvalue && limMode == VI_TRANSIENT_TRIP_BOTH)
				{
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						"Minimum limit of Transient Detect don't less than maximum limit.",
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
bool QFVI_PR_TRANSIENTDETECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
 	const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&)value;

	if (!is_QFVI_PHX) // isn't QFVIx ?
	{
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			"Unsupported API: VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect, Transient Detect not supported for this type of QFVI",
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

			double max_value = MAX_CHANNEL_PER_BOARD * (VImode == VI_MEASURE_V) ? QFVI_MAX_VOLTAGE + 1.0 : QFVI_MAX_CURRENT * 1.1;
			double min_value = MAX_CHANNEL_PER_BOARD * (VImode == VI_MEASURE_V) ? QFVI_MIN_VOLTAGE + 1.0 : QFVI_MIN_CURRENT * 1.1;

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
					"Minimum limit of Transient Detect don't less than maximum limit.",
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

void QFVI_PR_TRANSIENTDETECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
				int instance 	 = qfviIndexer->GetPinInstance( *piter );
				UINT channel 	 = mapToQfviBoardChannel( piter );
				UINT slot 		 = (*piter).GetBoardSlot();
				double highlimit = *hliter;
				double lowlimit  = *lliter;
				double max_value = (VImode == VI_MEASURE_V) ? QFVIPRConfigV->GetCache(instance) : QFVIPRConfigI->GetCache(instance);
				QFVI_TRANSIENT_STATUS legacy_limMode;

				if (QFVIPRChannelState->GetCache(instance) == CS_SLAVE)
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for SetTransientLimits API in ganging mode",
						*piter,
						"Channel", IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

				if (limMode == VI_TRANSIENT_TRIP_HIGH)
				{
					legacy_limMode = QFVI_TRANSIENT_TRIP_HIGH;
					lowlimit = -max_value;
				}
				else if (limMode == VI_TRANSIENT_TRIP_LOW)
				{
					legacy_limMode = QFVI_TRANSIENT_TRIP_LOW;
					highlimit = max_value;
				}
				else if (limMode == VI_TRANSIENT_TRIP_BOTH)
					legacy_limMode = QFVI_TRANSIENT_TRIP_BOTH;
				else
				{
					legacy_limMode = QFVI_TRANSIENT_TRIP_NONE;
					lowlimit = -max_value;
					highlimit = max_value;
				}

#if 0
				if (!QFVIPRTransientDetectType->IsRedundant (instance, VImode) ||
					!QFVIPRTransientDetectMode->IsRedundant (instance, limMode) ||
					!QFVIPRTransientDetectHiLim->IsRedundant (instance, highlimit) ||
					!QFVIPRTransientDetectLoLim->IsRedundant (instance, lowlimit) ||
					!QFVIPRTransientDetectEnable->IsRedundant (instance, enable))
#endif
				{
					if (enable)
					{
						// Set Transient Detect and enable
						QFVI_CHANNEL_MODE legacy_VImode = (VImode == VI_MEASURE_V) ? QFVI_MODE_VOLTAGE : QFVI_MODE_CURRENT ;

						if(Qfvi->SetTransientDetect(slot, channel, legacy_VImode, legacy_limMode, highlimit, lowlimit) == STISTATUS_ERROR)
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
						if(Qfvi->DisableTransientDetect(slot, channel) == STISTATUS_ERROR)
			            {
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect disable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}
					// Update the cache
					QFVIPRTransientDetectType->SetCache (instance, VImode);
					QFVIPRTransientDetectMode->SetCache (instance, limMode);
					QFVIPRTransientDetectHiLim->SetCache(instance, highlimit);
					QFVIPRTransientDetectLoLim->SetCache(instance, lowlimit);
					QFVIPRTransientDetectEnable->SetCache(instance, enable);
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
				int instance = qfviIndexer->GetPinInstance( *piter );
				UINT channel = mapToQfviBoardChannel( piter );
				UINT slot 	 = (*piter).GetBoardSlot();

				if (QFVIPRChannelState->GetCache(instance) == CS_SLAVE)
				{
					UTL_ReportError (UTL_ERR_GENERIC_WARNING,
						"Slave channel can't be used for EnableTransientDetect or DisableTransientDetect API in ganging mode",
						*piter,
						"Channel", IntS(instance),
						__FILE__, __LINE__);
					continue;
				}

				if (!QFVIPRTransientDetectEnable->IsRedundant (instance, enable))
		        {
					if (enable)
					{
						// Set Transient Detect and enable
						VI_MEASURE_TYPE VImode = QFVIPRTransientDetectType->GetCache(instance);
						VI_TRANSIENT_STATUS limMode = QFVIPRTransientDetectMode->GetCache(instance);
						double highlimit = QFVIPRTransientDetectHiLim->GetCache(instance);
						double lowlimit  = QFVIPRTransientDetectLoLim->GetCache(instance);

						QFVI_CHANNEL_MODE legacy_VImode = (VImode == VI_MEASURE_V) ? QFVI_MODE_VOLTAGE : QFVI_MODE_CURRENT ;
						QFVI_TRANSIENT_STATUS legacy_limMode;

						if (limMode == VI_TRANSIENT_TRIP_HIGH)
							legacy_limMode = QFVI_TRANSIENT_TRIP_HIGH;
						else if (limMode == VI_TRANSIENT_TRIP_LOW)
							legacy_limMode = QFVI_TRANSIENT_TRIP_LOW;
						else if (limMode == VI_TRANSIENT_TRIP_BOTH)
							legacy_limMode = QFVI_TRANSIENT_TRIP_BOTH;
						else
						{
							UTL_ReportError (UTL_ERR_GENERIC_WARNING,
								"Transient Detect limits mode is NONE and enable impossible",
								*piter,
								"Channel", IntS(instance),
								__FILE__, __LINE__);
							continue;
						}

						if(Qfvi->SetTransientDetect(slot, channel, legacy_VImode, legacy_limMode, highlimit, lowlimit) == STISTATUS_ERROR)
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
						if(Qfvi->DisableTransientDetect(slot, channel) == STISTATUS_ERROR)
						{
							UTL_ReportError (UTL_ERR_XLEGACY_CRITICAL,
								"Transient Detect disable error.",
								*piter, UTL_VOID,
								__FILE__, __LINE__);
							return;
						}
					}

					// Update the cache
					QFVIPRTransientDetectEnable->SetCache(instance, enable);
				}
			}
			break;
		}
	}
}

//---------------------------------------------
// property VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT
//---------------------------------------------

class QFVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
            maxResources, QFVI_MAX_VOLTAGE, *qfviIndexer)
    {
        // Intentionally left blank
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter minItr(min, pinItr);
        utl_IRWFloatM1DIter maxItr(max, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            int instance = qfviIndexer->GetPinInstance(*pinItr);
            UINT channel = mapToQfviBoardChannel(pinItr);
            double multiplier = QFVI_PR_FORCEV_SETUP::getVMultiplier(instance, channel);

            *minItr = (QFVI_MIN_VOLTAGE * multiplier) - 1.0;
            *maxItr = (QFVI_MAX_VOLTAGE * multiplier) + 1.0;
        }
    }

};

//---------------------------------------------
// property VI_PR_TRANSIENTDETECT_CURRENT_LIMIT
//---------------------------------------------

class QFVI_PR_TRANSIENTDETECT_CURRENT_LIMIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QFVI_PR_TRANSIENTDETECT_CURRENT_LIMIT (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
            VI_PR_TRANSIENTDETECT_CURRENT_LIMIT,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
            maxResources, QFVI_MAX_CURRENT, *qfviIndexer)
    {
        // Intentionally left blank
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter minItr(min, pinItr);
        utl_IRWFloatM1DIter maxItr(max, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            int instance = qfviIndexer->GetPinInstance(*pinItr);
            UINT channel = mapToQfviBoardChannel(pinItr);
            double multiplier = QFVI_PR_FORCEI_SETUP::getIMultiplier(instance, channel);

            *minItr = (QFVI_MIN_CURRENT * multiplier) * 1.1;
            *maxItr = (QFVI_MAX_CURRENT * multiplier) * 1.1;
        }
    }

};

// End of Transient Detect section

///////////////////////////////////////////////////////////////////////////////
// Analog/Cal BUS Connection Query and Setup
//

enum QFVI_ABUS_CONNECTION_ID
{
    //QFVI_ABUS_CONNECTION_ABUS_LOCAL,       // not supported
    //QFVI_ABUS_CONNECTION_ABUS_REMOTE,      // not supported
    //QFVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,  // not supported
    //QFVI_ABUS_CONNECTION_ABUS_VM,          // not supported
    QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,    // supported - only cal bus is supported in legacy driver
    QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF   // supported - only cal bus is supported in legacy driver
};

class QFVI_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY) {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

void QFVI_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    // Validate the path. We will do the validation here since this is a
    // Read property and the Validate method is not called.
    if (query.Path != SYS_PATH_INSTRUMENT)
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",
					*(QFVIPropMan->GetCurrentPins()), NO_SITES,
                    "Path", query.Path, __FILE__, __LINE__);
		return;
    }

    // The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance  = qfviIndexer->GetPinInstance( *piter );
    	UINT channel   = mapToQfviBoardChannel( piter );
    	UINT slot      = (*piter).GetBoardSlot();
    	int  pin_index = (*piter).GetPinIndex();
    	SITE site      = (*piter).GetSite();

    	switch (query.Mode)
    	{
			case SYS_VI_MODE_LOCAL:
				query.ConnectionNum[site][pin_index] = 2;
				query.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
				query.ConnectionID[site][pin_index][0] 	   = QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
				query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF;
				query.ConnectionID[site][pin_index][1] 	   = QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
				break;

			default:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Invalid connect mode specified",
						*(QFVIPropMan->GetCurrentPins()), NO_SITES,
						"Mode", query.Mode, __FILE__, __LINE__);
    	}
    }
}


class QFVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QFVI_PR_ABUS_CONNECT_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,
                                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)) {}

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void QFVI_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    double settling_time = 0;
    int num_pins = pins.GetNumPins();
    switch (setup.Task)
    {
        case UTL_ABUS_CONNECT_TASK:
        {
        	utl_IPinMLIter        piter;
        	utl_IRUnsignedM1DIter iditer (setup.ConnectionID, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance = qfviIndexer->GetPinInstance( *piter );
            	UINT channel  = mapToQfviBoardChannel( piter );
            	UINT slot     = (*piter).GetBoardSlot();

				// Call the legacy to connect and update the cache:
				switch (*iditer)
				{
					case QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
					{
						// Connect to CAL HF and LF path:
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);
						PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // close KB3: BHF, KB4: BHL

						// Accumulate the settling time:
						get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);
						QFVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
						break;
					}

					case QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
					{
						// Connect to CAL HF path:
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);
						PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, false, false, false); // close KB3: BHF

						// Accumulate the settling time:
						get_connect_settling_time (QFVI_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);
						QFVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
					    break;
					}

					default:
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
								"Analog Bus not supported - use Cal Bus only",
								NO_SITES, UTL_VOID, __FILE__, __LINE__);
				}

				// Update more cache:
				QFVIPRConnectPath->SetCache (instance, VI_TO_ABUS);

        		// Accumulate the settling time:
        		get_connect_settling_time (QFVI_CONNECTION_ABUS, CONNECT_ON, settling_time);
        	}
        	break;
        }

        case UTL_ABUS_DISCONNECT_TASK:
        {
        	// Call the disconnect property:
        	VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
        	VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
        	QFVIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins,
									   UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

        	// Disconnect from cal bus:
        	utl_IPinMLIter 		  piter;
        	utl_IRUnsignedM1DIter iditer (setup.ConnectionID, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int  instance = qfviIndexer->GetPinInstance( *piter );
            	UINT channel  = mapToQfviBoardChannel( piter );
            	UINT slot     = (*piter).GetBoardSlot();

				switch (*iditer)
				{
					case QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
					{
						// Disconnect the CAL HF and LF path. The HSmode and path cache were
						// updated by the disconnect property above.
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
						PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // open all Cal bus relays

						// Accumulate the settling time:
						get_connect_settling_time (QFVI_CONNECTION_ABUS, CONNECT_OFF, settling_time);
					    break;
					}

					case QFVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
					{
						// Disconnect for CAL HF. The HSmode and path cache were
						// updated by the disconnect property above.
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);
						Qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
						PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // open all Cal bus relays

						// Accumulate the settling time:
						get_connect_settling_time (QFVI_CONNECTION_ABUS, CONNECT_OFF, settling_time);
					    break;
					}

					default:
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
									"Analog Bus not supported - use Cal Bus only",
									NO_SITES, UTL_VOID, __FILE__, __LINE__);
				}
        	}
        	break;
        }

        default:
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Unsupported ABUS connect task",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    // Queue a settling delay:
    if (settling_time != 0)
    	DelayManager->QueueSystemDelay (settling_time * 1e-6); //us -> s
}


////////////////////////////////////////////////////////////////////////////////
// Initialize
class QFVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    QFVI_PR_INITIALIZE ():
    	UTL_PROPERTY_INT_PINML (VI_PR_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}


    void Write (const utl_IPinML& pins, const int& value)
    // Note that this will initialize slots, i.e. unwanted channels may
    // be initialized, but that's not a big deal. What's more important
    // is to get the cache of those channels to match.
    {
        if (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")))
        {
        	if (QFVIprMtxPRState == NULL){
        		matrixPropManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME);
        		mtxStateDriver = matrixPropManager->GetDriver(MATRIX_PR_STATE, QFVI_MTX_DRIVER::GetHardwareType());
        		QFVIprMtxPRState = (UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *)mtxStateDriver->GetProperty(MATRIX_PR_STATE);
        	}
        }

        bool slot_initialized [OEM_TOTAL_SLOTS];
    	bzero (slot_initialized, sizeof(slot_initialized));

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
        	if (!slot_initialized[slot])
            {
            	// Initialize the HW:
                Qfvi->BoardInit (slot);
                slot_initialized[slot] = true;

                // Update the cache for all channels of the slot:
                int instance = qfviIndexer->GetPinInstance( *piter );
                UINT channel = mapToQfviBoardChannel( piter );

        	    // if (!testerType.compare("Xseries")) { // legacy tester
                int idx 			= (instance & 0xfff8);
                int last_instance = (instance | 0x7);
				int	maxChannel		= 8;
                if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) // Xseries tester
                {
                	idx			  = (instance & 0xfffc);
                	last_instance = (instance | 0x3);
					maxChannel	  = 4;
                }

				for ( int chan = 1; chan <= maxChannel; chan++ )	//	all channel, not just one
                {
                    Qfvi->SetVClamps (slot, chan, QFVI_INIT_VCLAMP_MAX, QFVI_INIT_VCLAMP_MIN, 	QFVI_INIT_VRANGE);
                    Qfvi->SetIClamps (slot, chan, QFVI_INIT_ICLAMP_MAX, QFVI_INIT_ICLAMP_MIN, 	QFVI_INIT_IRANGE);
                    Qfvi->SetMeasure (slot, chan, QFVI_MODE_VOLTAGE, 	QFVI_INIT_VRANGE, 	  	VI_FILTER_LOW_PASS );
                    // no need to wait for SET_MEASURE_DELAY since not immediately followed by MeasureSetup()
                    Qfvi->SetCurrent (slot, chan, 0.0, 					QFVI_INIT_IRANGE, 		false );
                    Qfvi->ClearSampleMemory(slot, chan);
                    Qfvi->ClearClampAlarms(slot, chan);
                    Qfvi->ClearGateAlarms (slot, chan);
                    Qfvi->ClearTransientDetectAlarms(slot, chan, QFVI_TRANSIENT_ALARM_BOTH);
                }

#if 0
//        		if (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")))
//            	{
//					idx =  instance / QFVIxPinIndexer::ItemsPerInstr();
//					idx *= QFVIxPinIndexer::ItemsPerInstr();
//            		last_instance = idx + QFVIxPinIndexer::ItemsPerInstr() - 1;
//            	}
#endif

               	for (; idx <= last_instance; idx++)
                {
                    PgidUsageMap[ idx ] = -1;		// update Pgid usagemap
                    InstUsageMap[ idx ] = -1;		// update Channel usagemap
						UsageMap[ idx ] = -1;		// update usagemap

                    QFVIPRConfigMode->SetCache(idx, VI_CONFIG_PULSED);
                    QFVIPRConfigV->SetCache( idx, QFVI_MAX_VOLTAGE );
                    QFVIPRConfigI->SetCache( idx, QFVI_MAX_CURRENT );
                    QFVIPRChannelState->SetCache (idx, CS_ALONE );

                    QFVIPRSwitchMode->SetCache (idx, VI_SWITCH_AUTO);
                    QFVIPRConnectPath->SetCache (idx, UTL::VI_DISCONNECTED);
                    QFVIPRHSConnectMode->SetCache (idx, VI_MODE_LOCAL);
                    QFVIPRLSConnectMode->SetCache (idx, VI_MODE_REMOTE);
                    QFVIPRGateState->SetCache (idx, VI_GATE_OFF_LOZ);
                    QFVIPRGateMode->SetCache (idx, VI_GATE_NO_AUTO_OFF);
                    QFVIPRGateTime->SetCache (idx, QFVI_MIN_GATE_TIME);

                    QFVIPRMeasureTrigStatusStart->SetCache (idx, CONNECT_OFF);
                    QFVIPRMeasureTrigStatusStep->SetCache (idx, CONNECT_OFF);
                    QFVIPRMeasureTrigSyncRefStart->SetCache (idx, "");
                    QFVIPRMeasureTrigSyncRefStep->SetCache (idx, "");
                    QFVIPRMeasureTrigSyncRefLineStart->SetCache (idx, -1);
                    QFVIPRMeasureTrigSyncRefLineStep->SetCache (idx, -1);

                    QFVIPRVRailAuto->SetCache (idx, true	);
                    QFVIPRVRailMax->SetCache (idx, QFVI_ZERO_MAX_VOLTAGE );
                    QFVIPRVRailMin->SetCache (idx, QFVI_ZERO_MIN_VOLTAGE );
                    QFVIPRRailsMode->SetCache (idx, VI_RAILS_BALANCED );

                    QFVIPRVForce->SetCache (idx, 0.0);
                    QFVIPRVForceRange->SetCache (idx, QFVI_INIT_VRANGE);
                    QFVIPRMeasureVRange->SetCache (idx, QFVI_INIT_VRANGE);
                    QFVIPRVClampMin->SetCache (idx, QFVI_INIT_VCLAMP_MIN);
                    QFVIPRVClampMax->SetCache (idx, QFVI_INIT_VCLAMP_MAX);
                    QFVIPRForceType->SetCache (idx, VI_FORCE_V);

                    QFVIPRIForce->SetCache (idx, 0.0);
                    QFVIPRIForceRange->SetCache (idx, QFVI_INIT_IRANGE);
                    QFVIPRMeasureIRange->SetCache (idx, QFVI_INIT_IRANGE);
                    QFVIPRIClampMin->SetCache (idx, QFVI_INIT_ICLAMP_MIN);
                    QFVIPRIClampMax->SetCache (idx, QFVI_INIT_ICLAMP_MAX);

                    QFVIPRMeasureSamples->SetCache (idx, 1);
                    QFVIPRMeasureDelay->SetCache (idx, QFVI_SAMPLE_PERIOD_MINIMUM_R);
                    QFVIPRMeasureFilterType->SetCache (idx, VI_FILTER_LOW_PASS);
                    QFVIPRInvalidMeasureValue->SetCache (idx, UTL_FAIL_VALUE);
                    QFVIPRMeasureType->SetCache (idx, VI_MEASURE_UNDEFINED);
                    QFVIPRMeasureMode->SetCache (idx, VI_MEASURE_AVERAGE);
                    QFVIPRReadMeasureAverage->SetCache (idx, 0);

                    QFVIPRCompensationVType->SetCache (idx, VI_COMP_MIN_OVERSHOOT);
                    QFVIPRCompensationVCLoad->SetCache (idx, 0);
                    QFVIPRRippleConnectPath->SetCache (idx, VI_RIPPLE_DISCONNECTED);
                    QFVIPRRippleMode->SetCache (idx, VI_RIPPLE_INVERTED);
                    QFVIPRRippleGain->SetCache (idx, 1);
                    QFVIPRBandwidthFrequency->SetCache (idx, QFVI_MIN_BANDWIDTH);
                    QFVIPRAmmeterCompensation->SetCache(idx, false);

                    QFVIPRTransientDetectMode->SetCache(idx, VI_TRANSIENT_TRIP_BOTH);
                    QFVIPRTransientDetectType->SetCache(idx, VI_MEASURE_V);
                    QFVIPRTransientDetectHiLim->SetCache (idx, QFVI_MAX_VOLTAGE);
                    QFVIPRTransientDetectLoLim->SetCache (idx, QFVI_MIN_VOLTAGE);
                    QFVIPRTransientDetectEnable->SetCache(idx, false);

                    if (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")))
                      QFVIprMtxPRState->SetCache (idx, 0x0); // update the cache   HF, LF
                }
            }
        	int      hwType    = (*piter).GetHardwareType();
        	unsigned pinTypeID = (*piter).GetPinTypeID();
			UTLPinTypeStruct ptStruct( pinTypeID );
			UTLPinType       pinType( ptStruct.PinTypeObjID );

			// update hw constraints
			pinType.UpdateHWConstraint( hwType, PINTYPE_CURRENT,
								-QFVI_MAX_CURRENT, QFVI_MAX_CURRENT );
			pinType.UpdateHWConstraint( hwType, PINTYPE_VOLTAGE,
								-QFVI_MAX_VOLTAGE, QFVI_MAX_VOLTAGE );

        }

        //open all SmartMatrix relays
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::SitelessHwResource allForceRsrcs(Core::Resource("QFVI_MtxHw_Force")); // all force resources.
        Core::SitelessHwResource allSenseRsrcs(Core::Resource("QFVI_MtxHw_Sense")); // all sense resources.
		Core::SitelessHwResource nsRsrc;

        for(Core::SegmentRsrcIter segItr(allSenseRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        	reg.setResource(nsRsrc); // Point to all sense relays
            reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays first
            reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1);
        }
        for(Core::SegmentRsrcIter segItr(allForceRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            reg.setResource(nsRsrc); // Point to all force relays
            reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Open force relays

            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get();
        }
        hwc.usDelay().wait();


		QFVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
		QFVI_PR_MEASURE_SETUP::LastMeasureType    = QFVI_MODE_VOLTAGE;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Non-property stuff

// Constructor:
QFVI_DRIVER::QFVI_DRIVER (void):
	UTL_DRIVER ("qfvi", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
	// Register the HW types:
	HWTypeQFVI	= RegisterHardwareType ("QFVI");
	// HWType_QFVI2XMTX = RegisterHardwareType("QFVI2XMTX");
}

// Board IDs:
void QFVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
	// clear board list
	QFVIBoardList.clear();

	OkayToUnload = true;
	for (short i = 0 ; i < crate_board_info.size() ; i++)
		if (crate_board_info[i].id == 1073 || crate_board_info[i].id == 1603 || crate_board_info[i].id == 1562)
		{
            OkayToUnload = false;

			// add board structure to return list
			QFVIBoardList.push_back(crate_board_info[i]);
        }
//  OkayToUnload = true;
	//UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "QFVI_VI");
	//UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "QFVI_VI_2");
}


// Driver initialization:
void QFVI_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
		return; // no tester type found (when no user_config)


	int maxBoards(0);
	int maxResources(0);

	UTL_RESOURCE_BOARD_INFO boardInfo;
	boardInfo.HardwareType = HWTypeQFVI;
	boardInfo.Revision     = "";
	boardInfo.MinVariation = 0;
	boardInfo.MaxVariation = 255;

	if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
	    if (!testerType.compare("Xseries")) { // legacy tester
			// maxBoards = LTXC::MAX_BOARDS_XS;
	      maxResources = MAX_RESOURCES_XS;
			QFVIResDes = new UTL_RESOURCE_DESCRIPTOR(LTXC::UTL_HWTYPE_QFVI, LTXC::MAX_RESOURCES_PER_BOARD_QFVI_XS, 1, 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN );
			MAX_CHANNEL_SIZE = QFVI_MAX_CHANNELS_XS;
			MAX_CHANNEL_PER_BOARD = LTXC::MAX_CHANNELS_PER_BOARD_QFVI_XS;
			is_QFVI_PHX = false;

			boardInfo.PartNumber   = "974-1073";
			boardInfo.BoardName    = "QFVI_VI";
			QFVIResDes->AddHardwareType( HWTypeQFVI, boardInfo );

			boardInfo.BoardName    = "QFVI_VI_2";
			boardInfo.PartNumber   = "974-1603";
			QFVIResDes->AddHardwareType( HWTypeQFVI, boardInfo );

			std::vector< std::string > qfviPrefixes;
			qfviPrefixes.push_back( "VI" );
			QFVIResDes->SetPrefixes( qfviPrefixes );

			RegisterResource (QFVIResDes);
	    }
	    else if (!testerType.compare("PHX")) { // PHX tester
			// maxBoards = LTXC::MAX_PHYSICAL_SLOTS_PER_BUCKET;
	      maxResources = MAX_RESOURCES_PHX;

			Core::Resource qfvixRsrcs("PHX_QFVI");
			if (qfvixRsrcs.any())
				qfviIndexer = new QFVIxPinIndexer(qfvixRsrcs.getInstrTypeInfo());

			boardInfo.BoardName    = "PHX_QFVI";
			MAX_CHANNEL_SIZE = QFVI_MAX_CHANNELS_PHX;
			MAX_CHANNEL_PER_BOARD = LTXC::MAX_CHANNELS_PER_BOARD_QFVI_PHX;
			is_QFVI_PHX = true;
			std::vector< std::string > qfviSuffixes;
			qfviSuffixes.push_back( "A_HF" );
			qfviSuffixes.push_back( "B_HF" );
			qfviSuffixes.push_back( "C_HF" );
			qfviSuffixes.push_back( "D_HF" );
			qfviSuffixes.push_back( "AltA_HF" );
			qfviSuffixes.push_back( "AltB_HF" );
			qfviSuffixes.push_back( "A_LF" );
			qfviSuffixes.push_back( "B_LF" );
			qfviSuffixes.push_back( "C_LF" );
			qfviSuffixes.push_back( "D_LF" );
			qfviSuffixes.push_back( "AltA_LF" );
			qfviSuffixes.push_back( "AltB_LF" );

			QFVIResDes = new UTL_RESOURCE_DESCRIPTOR(LTXC::UTL_HWTYPE_QFVI, LTXC::MAX_CHANNELS_PER_BOARD_QFVI_PHX,
													 qfviSuffixes.size(), 1, EVc_AnalogPin, UTL::PINTYPE_VI_PIN );

			boardInfo.PartNumber   = "979-1562"; // Always use FRU part# seen by customer.
			QFVIResDes->AddHardwareType( HWTypeQFVI, boardInfo );
			boardInfo.PartNumber   = "974-1562"; // Include base board.
			QFVIResDes->AddHardwareType( HWTypeQFVI, boardInfo );

			std::vector< std::string > qfviPrefixes;
			qfviPrefixes.push_back( "VI" );
			QFVIResDes->SetPrefixes( qfviPrefixes );
			QFVIResDes->SetSuffixes( qfviSuffixes );

		    RegisterResource (QFVIResDes);
	    }
	    else // this idriver does not support this tester type
	      return;
    }

	// Threading disabled for any HVVI setup since this is used with the Data-Sequencer in many cases.
	//  The DataSequencer currently is not thread-safe.  SPR157524 and SPR157511 are triggered when threading is enabled.
    //  Disable threading: UTL_PROPERTY_DESCRIPTION QFVI_PROPERTY_THREAD_SAFE = is_QFVI_PHX ? UTL_PROPERTY_THREAD_SAFE : (UTL_PROPERTY_DESCRIPTION)0;
	UTL_PROPERTY_DESCRIPTION QFVI_PROPERTY_THREAD_SAFE = (UTL_PROPERTY_DESCRIPTION)0;
    UTL_PROPERTY_DESCRIPTION QFVI_READ_THREAD_SAFE = is_QFVI_PHX ? UTL_PROPERTY_THREAD_SAFE : (UTL_PROPERTY_DESCRIPTION)0;

	// Register properties:
    RegisterProperty (QFVIPRConfigV 	= new QFVI_PR_CONFIG_V( maxResources ));
    RegisterProperty (QFVIPRConfigI 	= new QFVI_PR_CONFIG_I( maxResources ));
    RegisterProperty (QFVIPRConfigMode 	= new QFVI_PR_CONFIG_MODE( maxResources ));
					QFVIPRChannelState = new QFVI_PR_CHANNEL_STATE( VI_PR_NUM + 1, maxResources );
    RegisterProperty (new QFVI_PR_CONFIG_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | QFVI_PROPERTY_THREAD_SAFE)));

    RegisterProperty (QFVIPRSwitchMode 		= new QFVI_PR_SWITCH_MODE( maxResources ));
    RegisterProperty (QFVIPRConnectPath 	= new QFVI_PR_CONNECT_PATH( maxResources ));
    RegisterProperty (QFVIPRHSConnectMode	= new QFVI_PR_HS_CONNECT_MODE( maxResources ));
    RegisterProperty (QFVIPRLSConnectMode 	= new QFVI_PR_LS_CONNECT_MODE( maxResources ));
    RegisterProperty (QFVIPRGateState 		= new QFVI_PR_GATE_STATE( maxResources ));
    RegisterProperty (QFVIPRGateMode 		= new QFVI_PR_GATE_MODE( maxResources ));   //++
    RegisterProperty (QFVIPRGateTime 		= new QFVI_PR_GATE_TIME( maxResources ));   //++
    RegisterProperty (new QFVI_PR_CONNECT_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | QFVI_PROPERTY_THREAD_SAFE)));

    RegisterProperty (QFVIPRMeasureTrigStatusStart  	= new QFVI_PR_MEASURE_TRIGGER_STATUS_START( maxResources ));
    RegisterProperty (QFVIPRMeasureTrigStatusStep   	= new QFVI_PR_MEASURE_TRIGGER_STATUS_STEP( maxResources ));
    RegisterProperty (QFVIPRMeasureTrigSyncRefStart 	= new QFVI_PR_MEASURE_TRIGGER_SYNCREF_START( maxResources ));
    RegisterProperty (QFVIPRMeasureTrigSyncRefStep  	= new QFVI_PR_MEASURE_TRIGGER_SYNCREF_STEP( maxResources ));
    RegisterProperty (QFVIPRMeasureTrigSyncRefLineStart = new QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START( maxResources ));
    RegisterProperty (QFVIPRMeasureTrigSyncRefLineStep  = new QFVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP( maxResources ));
    RegisterProperty (new QFVI_PR_TRIGGER_CONNECT());
    RegisterProperty (QFVIPRSourceTrigStatusGate        = new QFVI_PR_SOURCE_TRIGGER_STATUS_GATE( maxResources ));   //++
    RegisterProperty (QFVIPRSourceTrigSyncRefGate       = new QFVI_PR_SOURCE_TRIGGER_SYNCREF_GATE( maxResources ));  //++

    RegisterProperty (QFVIPRVRailMin  = new QFVI_PR_VRAIL_MIN( maxResources ));
    RegisterProperty (QFVIPRVRailMax  = new QFVI_PR_VRAIL_MAX( maxResources ));
    RegisterProperty (QFVIPRVRailAuto = new QFVI_PR_VRAIL_AUTO_ENABLED( maxResources ) );
	RegisterProperty (QFVIPRRailsMode = new QFVI_PR_RAILS_MODE( maxResources ));
	RegisterProperty (new QFVI_PR_RAILSV_SETUP());

    RegisterProperty (QFVIPRVForce 			= new QFVI_PR_VRANGE(VI_PR_VFORCE, 			0,						maxResources ));
    RegisterProperty (QFVIPRVForceRange 	= new QFVI_PR_VRANGE(VI_PR_VFORCE_RANGE, 	QFVI_INIT_VRANGE,		maxResources ));
    RegisterProperty (QFVIPRMeasureVRange 	= new QFVI_PR_VRANGE(VI_PR_MEASURE_VRANGE, 	QFVI_INIT_VRANGE,		maxResources ));
    RegisterProperty (QFVIPRVClampMin 		= new QFVI_PR_VCLAMP_MIN(VI_PR_VCLAMP_MIN, 	QFVI_INIT_VCLAMP_MIN,	maxResources ));
    RegisterProperty (QFVIPRVClampMax 		= new QFVI_PR_VCLAMP_MAX(VI_PR_VCLAMP_MAX, 	QFVI_INIT_VCLAMP_MAX,	maxResources ));

	//tmankuly
    //RegisterProperty (QFVIPRIForce 		= new QFVI_PR_IRANGE(VI_PR_IFORCE, 			0,					maxResources ));
    RegisterProperty (QFVIPRIForce 		= new QFVI_PR_IFORCE(0,	maxResources ));
    
    RegisterProperty (QFVIPRIForceRange 	= new QFVI_PR_IRANGE(VI_PR_IFORCE_RANGE, 	QFVI_INIT_IRANGE,	maxResources ));
    RegisterProperty (QFVIPRMeasureIRange 	= new QFVI_PR_IRANGE(VI_PR_MEASURE_IRANGE, 	QFVI_INIT_IRANGE,	maxResources ));
    RegisterProperty (QFVIPRIClampMin 		= new QFVI_PR_ICLAMP_MIN( maxResources ));
    RegisterProperty (QFVIPRIClampMax 		= new QFVI_PR_ICLAMP_MAX( maxResources ));
    RegisterProperty (QFVIPRForceType 		= new QFVI_PR_FORCE_TYPE( maxResources ));

    RegisterProperty (new QFVI_PR_FORCEV_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | QFVI_PROPERTY_THREAD_SAFE)));
    RegisterProperty (new QFVI_PR_FORCEI_SETUP((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | QFVI_PROPERTY_THREAD_SAFE)));

    RegisterProperty (QFVIPRInvalidMeasureValue	= new QFVI_PR_INVALID_MEASURE_VALUE( maxResources ));
    RegisterProperty (QFVIPRMeasureType     	= new QFVI_PR_MEASURE_TYPE( maxResources ));
    RegisterProperty (QFVIPRMeasureMode     	= new QFVI_PR_MEASURE_MODE( maxResources ));
    RegisterProperty (QFVIPRMeasureSamples  	= new QFVI_PR_MEASURE_SAMPLES( maxResources ));
    RegisterProperty (QFVIPRMeasureDelay    	= new QFVI_PR_MEASURE_DELAY( maxResources ));
    RegisterProperty (QFVIPRMeasureFilterType 	= new QFVI_PR_MEASURE_FILTER_TYPE( maxResources ));
    RegisterProperty (QFVIPRMeasureFilterFreq 	= new QFVI_PR_MEASURE_FILTER_FREQUENCY( maxResources ));
    RegisterProperty (QFVIPRMeasureMethod   	= new QFVI_PR_MEASURE_METHOD());
    RegisterProperty (new QFVI_PR_MEASURE_SETUP ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | QFVI_PROPERTY_THREAD_SAFE)));
    RegisterProperty (new QFVI_PR_MEASURE_INITIALIZE ());
    RegisterProperty (new QFVI_PR_MEASURE_CLEAR ());
    RegisterProperty (new QFVI_PR_READ_MEASURE_COUNT ( maxResources ));
    RegisterProperty (QFVIPRReadMeasureAverage = new QFVI_PR_READ_MEASURE_AVERAGE ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | QFVI_READ_THREAD_SAFE), maxResources));
    RegisterProperty (new QFVI_PR_READ_MEASURE_SAMPLES ((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | QFVI_READ_THREAD_SAFE)));

    RegisterProperty (QFVIPRCompensationVType 	= new QFVI_PR_COMPENSATIONV_TYPE( maxResources ));
    RegisterProperty (QFVIPRCompensationVCLoad 	= new QFVI_PR_COMPENSATIONV_CLOAD( maxResources ));
    RegisterProperty (QFVIPRRippleConnectPath 	= new QFVI_PR_RIPPLE_CONNECT_PATH( maxResources )); //++
    RegisterProperty (QFVIPRRippleMode          = new QFVI_PR_RIPPLE_MODE( maxResources )); //++
    RegisterProperty (QFVIPRRippleGain          = new QFVI_PR_RIPPLE_GAIN( maxResources )); //++
    RegisterProperty (new QFVI_PR_CONNECT_RIPPLE_SETUP ()); //++

    RegisterProperty (new QFVI_PR_BANDWIDTHV_SETUP ());
    RegisterProperty (new QFVI_PR_DEFAULT_BANDWIDTH ());
    RegisterProperty (QFVIPRBandwidthGain       = new QFVI_PR_BANDWIDTH_GAIN( maxResources ));
    RegisterProperty (QFVIPRBandwidthT1			= new QFVI_PR_BANDWIDTH_T1( maxResources ));
    RegisterProperty (QFVIPRBandwidthT2			= new QFVI_PR_BANDWIDTH_T2( maxResources ));
    RegisterProperty (QFVIPRBandwidthFrequency  = new QFVI_PR_BANDWIDTH_FREQUENCY( maxResources ));
    RegisterProperty (QFVIPRAmmeterCompensation = new QFVI_PR_AMMETER_COMPENSATION( maxResources ));
    RegisterProperty (new QFVI_PR_BANDWIDTH_FACTORS_SETUP());

    RegisterProperty (QFVIPRTimeout = new QFVI_PR_TIMEOUT());
    RegisterProperty (new QFVI_PR_WAIT( maxResources ));
  	RegisterProperty (new QFVI_PR_WAIT_FOR_CHARGE( maxResources ));
    RegisterProperty (new QFVI_PR_DUTY_CYCLE_CREDIT( maxResources ));
    RegisterProperty (new QFVI_PR_ACCURACY( maxResources ));
    RegisterProperty (new QFVI_PR_ALARM_STATUS());
    RegisterProperty (new QFVI_PR_INITIALIZE());
	RegisterProperty (new QFVI_PR_READ_OUTPUT_RESISTANCE ( maxResources ));

    RegisterProperty (new QFVI_PR_ABUS_CONNECT_QUERY() );
    RegisterProperty (new QFVI_PR_ABUS_CONNECT_SETUP() );

	RegisterProperty (QFVIPRTransientDetectMode = new QFVI_PR_TRANSIENTDETECT_MODE(maxResources));
	RegisterProperty (QFVIPRTransientDetectType = new QFVI_PR_TRANSIENTDETECT_TYPE(maxResources));
    RegisterProperty (QFVIPRTransientDetectHiLim = new QFVI_PR_TRANSIENTDETECT_HILIM(maxResources));
    RegisterProperty (QFVIPRTransientDetectLoLim = new QFVI_PR_TRANSIENTDETECT_LOLIM(maxResources));
	RegisterProperty (QFVIPRTransientDetectEnable = new QFVI_PR_TRANSIENTDETECT_ENABLE(maxResources));
	RegisterProperty (new QFVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT(maxResources));
	RegisterProperty (new QFVI_PR_TRANSIENTDETECT_CURRENT_LIMIT(maxResources));
	RegisterProperty (new QFVI_PR_TRANSIENTDETECT_SETUP());

    // Levels object support. The HWType argument shouldn't matter anymore.
    RegisterProperty (new VI_LEVELS_INTERPRETER 	(this, HWTypeQFVI));
  	RegisterProperty (new QFVI_PIN_TYPE_INTERPRETER   (this, HWTypeQFVI));
    RegisterProperty (new VI_MCL_EXECUTIVE 			(this, HWTypeQFVI));

	// Get managers:
    QFVIPropMan 	= GetPropertyManager();

    if (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")))
    {
    	if (QFVIprMtxPRState == NULL){
    		matrixPropManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME);
    		mtxStateDriver = matrixPropManager->GetDriver(MATRIX_PR_STATE, QFVI_MTX_DRIVER::GetHardwareType());
    		QFVIprMtxPRState = (UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *)mtxStateDriver->GetProperty(MATRIX_PR_STATE);
    	}
    }

	// Get the legacy driver:
    Qfvi = (StiQfvi*) GetIDriverPointer (TH_SLOT_QFVI);

	// Register the GDTs:
    RegisterGDTInstrument (new QFVI_GDT_Instrument(HWTypeQFVI));
}

// Events processing:
void QFVI_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    	case UTL_DRIVER_EVENT_POWER_CYCLED:
            // Initialize all the cache:
    		for (int i = 0; i < GetPropertiesNum(); i++)
        		if (GetProperty(i))
            		GetProperty(i)->InitializeCache();
		Qfvi->AllBoardInit();

    		// Update the pin type constraints:
//    		QFVIPRPinTypeInterpreter->UpdateHWCountersAndConstraints (
//            	HWTypeQFVI, EXTENDED_MODE_ON);

		// Fall through:
    	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;

            // Background checking of Transient Detect alarms in automatic mode:
            //==================================================================
    	case UTL_DRIVER_EVENT_TRANSIENT_DETECT:

    		// if there are installed instruments
    		if ((is_QFVI_PHX) && QFVIResDes != NULL && !QFVIResDes->GetInstalledSlots().empty())
    		{
    			int instance = 0;
    			int slot, channel;
    			QFVI_TRANSIENT_ALARM_STATE transient_state;

    			for(auto sItr(QFVIResDes->GetInstalledSlots().begin()); !sItr.atEnd(); ++sItr)
    			{
    				slot = *sItr;
        			for (channel = 1; channel <= MAX_CHANNEL_PER_BOARD; ++channel, ++instance)
        			{
        				// if Transient Detect enabled
        				if (QFVIPRTransientDetectEnable->GetCache(instance) == true)
						{
        					// read Transient Detect alarms from instrument
        		            transient_state = Qfvi->TransientDetectAlarms(slot, channel);

        					// if has alarms
        					if (transient_state != QFVI_TRANSIENT_ALARM_NONE)
        					{
        		        	    Qfvi->ClearTransientDetectAlarms(slot, channel); // clear alarms in instrument

        		        	    // print message of Transient Detect alarms
        		        	    FlowNode activeFlowNode = RunTime.GetActiveFlowNode();
        		        	    UTL::TestGroup activeTest = RunTime.GetActiveTest();

        		        	    StringS FlowNodeName = activeFlowNode.GetName();
        		        	    StringS TestGroupName = activeTest.GetName();
        		        	    StringS TestBlockName = RunTime.GetActiveTestBlockName();
        		        	    const char *pin_name = QFVIResDes->GetResourceNameFromInstance(instance * MAX_RESOURCES_PER_CHANNEL_QFVI_PHX);

        		        	    std::cout << "*** Transient Detect Alarm in FPVIx ***  Flow Node: " << FlowNodeName << " , Test Group: " << TestGroupName;
        		        	    std::cout << " , Test Block: " << TestBlockName << " >>> Pin: " << pin_name << "  ";
        		        	    if (transient_state == QFVI_TRANSIENT_ALARM_BOTH)
        		        	    	std::cout << "Both alarm bits set\n";
        		        	    else if (transient_state == QFVI_ALARM_TRANSIENT_HIGHLIMIT)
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
#if 0
// A decision was made to not disconnect stuff upon the end of test and let the
// user do that in the OnPowerDown flow.
//             // Disconnect the connected channels:
//             int  ary_idx = 0;
//             int	 chan, slot;
//             UINT chan_ary[VI16_MAX_CHANNELS];
//             UINT slot_ary[VI16_MAX_CHANNELS];
//
//  			// Build the slot&chan arrays, gate off, and set the cache.
//             // No need to queue settling times because the following connect
//             // will take longer.
//             for (int instance = 1; instance <= VI16_MAX_CHANNELS; instance++)
//             {
//             	if (VI16PRConnectPath->GetCache (instance) != UTL::VI_DISCONNECTED)
//             	{
//                 	VI16ResDes->GetSlotAndChannel (
//                     	VI16ResDes->GetResource (instance), slot, chan);
//
//                    	slot_ary[ary_idx] = slot;
//                     chan_ary[ary_idx] = chan;
//                     ary_idx++;
//
//                     // Gate off here since there is no array-based API:
//                     Ovi->GateOff (slot, chan);
//
//                 	VI16PRGateState->SetCache (instance, VI_GATE_OFF_LOZ);
//                     VI16PRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
//                     VI16PRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
//                 }
// 				VI16PRVRailMax->SetCache (instance, VI16_MAX_VOLTAGE);
//             }
//             // Disconnect:
//             if (ary_idx)
//                 Ovi->Disconnect (slot_ary, chan_ary, ary_idx);
//          	break;
#endif
        }
    }
}

// Driver instantiation:
extern "C" UTL_DRIVER* get_qfvi_driver_instance()
{
    if (!QFVIDriver)
        QFVIDriver = new QFVI_DRIVER();

    return QFVIDriver;
}

// GDT Initialize
void QFVI_GDT_Instrument::InitializeSpecific (void)
{
	// Register the panel:
	RegisterPanel ("qfvi", VI_GDT_PANEL_MAIN,
    		new UTL_GDT_PANEL ("GDT_QFVI_Link", "QFVI.xml", "QFVI", GetHardwareType()));

	// Load force type enum
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		0,	"VI_FORCE_V",		VI_FORCE_V);
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		1,	"VI_FORCE_I",		VI_FORCE_I);

	// Load connect path enum
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT);
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	1,	"VI_DISCONNECTED",		UTL::VI_DISCONNECTED);

	// Load	connect mode HS enum
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 2,	"VI_MODE_VM",			VI_MODE_VM);

	// Load connect LS mode enums
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);

	// Load gate state enum
	LoadEnum (VI_GDT_PR_GATE_STATE,		0,	"VI_GATE_ON",			VI_GATE_ON);
	LoadEnum (VI_GDT_PR_GATE_STATE,		1,	"VI_GATE_OFF_LOZ",		VI_GATE_OFF_LOZ);
	LoadEnum (VI_GDT_PR_GATE_STATE,		2,	"VI_GATE_OFF_HIZ",		VI_GATE_OFF_HIZ); //++

	//	Load switch mode enum
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);

	// Load measure types
	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_UNDEFINED",	VI_MEASURE_UNDEFINED);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", 			VI_MEASURE_V);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  2, "VI_MEASURE_I", 			VI_MEASURE_I);

	// Load measure method enum
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL);
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",		MEASURE_SERIAL);

	// Load filter type enum
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS",   VI_FILTER_BYPASS );   // BYPASS
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 1, "VI_FILTER_LOW_PASS", VI_FILTER_LOW_PASS ); // LOW PASS

	// Load compensation type enum
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	0, "VI_COMP_MIN_SETTLING_TIME",	VI_COMP_MIN_SETTLING_TIME);
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	1, "VI_COMP_MIN_OVERSHOOT",	 	VI_COMP_MIN_OVERSHOOT);

    LoadEnum( VI_GDT_PR_RIPPLE_PATH,    0,  "VI_RIPPLE_TO_DUT",   VI_RIPPLE_TO_DUT );	            // 0 TO_DUT
    LoadEnum( VI_GDT_PR_RIPPLE_PATH,    1,  "VI_RIPPLE_DISCONNECTED",   VI_RIPPLE_DISCONNECTED );	// 5 DISCONNECT

	// Load Rails mode
	LoadEnum (VI_GDT_PR_RAILS_MODE,	0, "VI_RAILS_POSITIVE",	VI_RAILS_POSITIVE);
	LoadEnum (VI_GDT_PR_RAILS_MODE,	1, "VI_RAILS_NEGATIVE",	VI_RAILS_NEGATIVE);
	LoadEnum (VI_GDT_PR_RAILS_MODE,	2, "VI_RAILS_BALANCED",	VI_RAILS_BALANCED);

	// Load Gate mode
	LoadEnum (VI_GDT_PR_GATE_MODE,	0, "VI_GATE_NO_AUTO_OFF",	VI_GATE_NO_AUTO_OFF);
	LoadEnum (VI_GDT_PR_GATE_MODE,	1, "VI_GATE_TRIGGERED",		VI_GATE_TRIGGERED);

	//	Transient Detect Type Enums
	LoadEnum (VI_GDT_PR_TRANSIENT_TYPE,	0,	"VI_MEASURE_I",	VI_MEASURE_I ); // 0 : Current
	LoadEnum (VI_GDT_PR_TRANSIENT_TYPE, 1,	"VI_MEASURE_V",	VI_MEASURE_V ); // 1 : Voltage

	//	Transient Detect Mode Enums
	LoadEnum (VI_GDT_PR_TRANSIENT_MODE, 0,	"VI_TRANSIENT_TRIP_HIGH",	VI_TRANSIENT_TRIP_HIGH); // 0 : High Limit
	LoadEnum (VI_GDT_PR_TRANSIENT_MODE, 1,	"VI_TRANSIENT_TRIP_LOW",    VI_TRANSIENT_TRIP_LOW);  // 1 : Low Limit
	LoadEnum (VI_GDT_PR_TRANSIENT_MODE, 2,	"VI_TRANSIENT_TRIP_BOTH",	VI_TRANSIENT_TRIP_BOTH); // 2 : Both Limits
	LoadEnum (VI_GDT_PR_TRANSIENT_MODE, 3,	"VI_TRANSIENT_TRIP_NONE",	VI_TRANSIENT_TRIP_NONE); // 3 : None
}

