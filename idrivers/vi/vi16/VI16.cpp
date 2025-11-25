////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, Todor Petrov
// VI16 driver.
////////////////////////////////////////////////////////////////////////////////
#include "Ovi/Ovi.h"
#include "Ovi/ViPropertySet.h"
#include "target_name.h"
#include "config/xseries_vi16/VI16Globals.h"

#include "InitTester.h"
#include "UnisonDriver.h"
#include "VI16.h"
#include <cmath>
#undef min
#undef max
#include "dev/UTLLevelsDriverSupport.h"
#include "UTLVIParallelMeasureSupport.h" 
#include "dev/UTLConnectionManager.h"
#include "values.h"

//#define VI16_DEBUG_IDXER
#ifdef VI16_DEBUG_IDXER
#include <iomanip>
#endif

using namespace LTXC;

////////////////////////////////////////////////////////////////////////////////
// Globals:
namespace {
#define VI16_MAX_CHANNELS 		1216

#define VI16_MIN_VOLTAGE  		-16.0
#define VI16_MAX_VOLTAGE   		16.0
#define VI16B_MIN_VOLTAGE  		-4.0
#define VI16B_MAX_VOLTAGE   	44.0

#define VI16_MIN_CURRENT  		-0.1	// VI16&B
#define VI16_MAX_CURRENT   		0.1		// VI16&B
#define VI16E_MIN_CURRENT  		-0.05	// VI16B in extended mode
#define VI16E_MAX_CURRENT   	0.05	// VI16B in extended mode

#define VI16_INIT_ICLAMP_MAX   	0.00005	
#define VI16_INIT_ICLAMP_MIN   	-0.00005	
#define VI16_INIT_VCLAMP_MAX   	16
#define VI16_INIT_VCLAMP_MIN   	-4
#define VI16_INIT_VRANGE  		16.0	
#define VI16_INIT_IRANGE  		0.0005	
#define VI16_VCLAMP_SEPARATION	(16 * 0.04)
#define VI16_MAX_SAMPLES   		4096

VI16_DRIVER  			*VI16Driver	= NULL;
UTL_PROPERTY_MANAGER	*VIPropMan 	= NULL;
UTL_DELAY_MANAGER 		*DelayMan	= NULL;

int 					HWTypeVI16 	= UTL_INVALID_HARDWARE_TYPE;
int 					HWTypeVI16B	= UTL_INVALID_HARDWARE_TYPE;

StiVi* 					Ovi;

  // Pin/Cache indexer for the VI16 and VI16B instruments.
  // The default UTL_Resource has 16 instances for only one instrument type
  // but the property caches should handle both VI16 and VI16B instrument types
  // This object handles this mapping.
  // warning: SERIALIZER still crashing with indexer other than default indexer so don't use SERIALIZER with this indexer
  class VI16PinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
  public:
    VI16PinIndexer(Core::InstrumentTypeInfo const &tInfoVi16, Core::InstrumentTypeInfo const &tInfoVi16b, int itemsPerInstr = MAX_RESOURCES_PER_BOARD_VI16) :
      slotOffset(((tInfoVi16.getSlotList().last() > tInfoVi16b.getSlotList().last()) ? tInfoVi16.getSlotList().last() : tInfoVi16b.getSlotList().last()) + 1, 0),
      itemsPerInstr(itemsPerInstr) {
      // VI16 caches followed by VI16B caches
      int cacheOffs(0);
      for(Cosmos::BitMask::iterator itr(tInfoVi16.getSlotList().begin()); !itr.atEnd(); ++itr, cacheOffs += itemsPerInstr)
        slotOffset[*itr] = cacheOffs;
      for(Cosmos::BitMask::iterator itr(tInfoVi16b.getSlotList().begin()); !itr.atEnd(); ++itr, cacheOffs += itemsPerInstr)
        slotOffset[*itr] = cacheOffs;

      cacheSize = cacheOffs;
#ifdef VI16_DEBUG_IDXER
std::cout<<"VI16PinIndexer"<<itemsPerInstr<<" cacheSize"<<cacheSize<<", slotOffset size="<<slotOffset.size()<<std::endl;
int idx(-1);
for (IndexOffsetBySlot::const_iterator gtr(slotOffset.begin()), gEnd(slotOffset.end()); gtr != gEnd; ++gtr)
  std::cout<<" ["<<std::setw(2)<<(++idx)<<"]="<<(*gtr)<<std::endl;
#endif
    }
    ~VI16PinIndexer() {}

    virtual int GetPinInstance(utl_PinSRec const &pinSRec) const {
#ifdef VI16_DEBUG_IDXER
std::cout<<"VI16PinIndexer"<<itemsPerInstr<<"::GetPinInstance(S"<<std::setw(2)<<pinSRec.GetBoardSlot()<<".C"<<std::setw(2)<<pinSRec.GetBoardChannel()<<") = "<<std::setw(4)<<(slotOffset[pinSRec.GetBoardSlot()] + (pinSRec.GetTesterBusResourceItem().getInstrRelativeId() % itemsPerInstr))<<" vs "<<std::setw(4)<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)<<std::endl;
#endif
      return slotOffset[pinSRec.GetBoardSlot()] + (pinSRec.GetTesterBusResourceItem().getInstrRelativeId() % itemsPerInstr);
    }

    int GetNumInstances(int numInstances) const {
#ifdef VI16_DEBUG_IDXER
std::cout<<"VI16PinIndexer"<<itemsPerInstr<<"::GetNumInstances("<<numInstances<<") "<<((!numInstances) ? numInstances : cacheSize)<<" vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)<<std::endl;
#endif
      return (!numInstances) ? numInstances : cacheSize;
    }

  private:
    int itemsPerInstr;

    typedef std::vector<int> IndexOffsetBySlot; // [slot] = cache offset
    IndexOffsetBySlot slotOffset;
    int cacheSize;

    VI16PinIndexer(VI16PinIndexer const &) = delete;
    VI16PinIndexer &operator=(VI16PinIndexer const &) = delete;
  };
  UTL_PROPERTY_PINBASE_INDEXER const *indexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class VI16_GDT_Instrument: public UTL_VI_GDT_Instrument
{
public:

	VI16_GDT_Instrument (int hw_type): 
    	UTL_VI_GDT_Instrument (hw_type) {}

	void InitializeSpecific (void);
};

// Use this for constraints tracking:
enum EXTENDED_MODE
{
	EXTENDED_MODE_OFF,
	EXTENDED_MODE_ON
};    

////////////////////////////////////////////////////////////////////////////////
// Settling time calculation

struct vi16_settling_time_factors
{
	double OneOverAB, CD, EF;
};

// These arrays are addressed with the legacy VI_RANGES enum.
// The 5uA range delays were not provided by HW eng. The data here was measured
// by Todor by back to back ForceV and MeasureISamples.
// Note that for that range the Vmeas settles faster than Imeas. The Imeas
// slews because a 10nF capacitor is charged with the current limited to 5uA by
// the clamps.
vi16_settling_time_factors VI16SmallCapSettlingAboveVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.386*(.0024*100+.7455)), (.0018*100+.7956)*9.05, 1.12*95}, 	// 100mA 
    {1/(.386*(.0024*100+.7455)), (.0018*100+.7956)*9.05, 1.12*95}, 	// 50mA - not applicable - should be the same as 100mA
    {1/(.386*.865), 			 (.0035*100+.4862)*9.05, 1.06*95}, 	// 5mA
    {1/(.386*(.0093*100+.0265)), (.0083*100+.0278)*9.05, (.0024*100+.8332)*95},// 500uA
    {1/(.386*(.0023*100-.0032)), (.0024*100-.0221)*9.05,  .74*95}, 	// 50uA 
    {183, 								0, 				 	 -33}   // 5uA 
};    

vi16_settling_time_factors VI16SmallCapSettlingEqualOrBelowVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.386*(.0195*100-.0129)), .44*9.05, 				 1.27*95}, 	// 100mA 
    {1/(.386*(.0195*100-.0129)), .44*9.05, 				 1.27*95}, 	// 50mA - not applicable - should be the same as 100mA
    {1/(.386*(.0195*100-.0129)), (.018*100-.0119)*9.05,  (.0150*100+.9036)*95},// 5mA
    {1/(.386*(.0105*100-.0035)), .44*9.05, 				 (.0011*100+1.163)*95},// 500uA
    {1/(.386*(.0028*100-.0199)), .11*9.05, 				 .675*95}, 	// 50uA
    {133, 								0, 				 	 467}   // 5uA 
};    

vi16_settling_time_factors VI16LargeCapSettlingAboveVsettle[] =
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
vi16_settling_time_factors VI16LargeCapSettlingEqualOrBelowVsettle[] =
{
	{0},{0},{0},{0},{0},{0},{0},		// V ranges and 1A
    {1/(.042*(.0531*100+.1992)), .43*9.36, 				  /*(.3440*4.605+.0448)*/1.2*1065},// 100mA 
    {1/(.042*(.0531*100+.1992)), .43*9.36, 				  /*(.3440*4.605+.0448)*/1.2*1065},// 50mA - not applicable - should be the same as 100mA
    {1/(.042*(.0243*100-.0221)), .43*9.36, 				  /*(.2352*4.605+.3615)*/1.2*1065},// 5mA
    {1/(.042*(.0243*100-.0221)), .43*9.36, 				  /*(.2288*4.605+.4144)*/1.2*1065},// 500uA
    {1/(.042*(.0141*100-.0227)), (.172*4.605-.2479)*9.36, /*(.3048*4.605+.0646)*/1.2*1065},// 50uA
    {146, 								0, 										  	  464} // 5uA 
};    


void get_fv_settling_time (int hw_type, VI_COMPENSATION_TYPE comp_type, 
						   double vstart, double vstop,
                           ::VI_RANGES irange_enum, 
                           double& accumulated_time) 
// This function calculates the settling time in us for FV mode and 
// adds it to the accumulated_time argument. See the characterization documents
// by HWENG on the UTL project web page for the formulas and the data.
{
    double settling_time = 0;
    double vstep = fabs(vstop - vstart);

	if (hw_type == HWTypeVI16B) // VI16B
    {
    	if (irange_enum == VI_RANGE_5UA)
        	settling_time = vstep * 95; // it just slews in the small range - 95us/V is a fudge factor.
    	else if (comp_type == VI_COMP_MIN_SETTLING_TIME)  //VI_HIBAND or small cap
            settling_time = ((vstep > 20.86) ? 1/.652*(vstep - 20.86): 0) + 136;
    	else //bandwidth == VI_COMP_MIN_OVERSHOOT // VI_LOBAND or large cap
            settling_time = ((vstep > 17.82) ? 1/.620*(vstep - 17.82): 0) + 156;
    }
    else // VI16
    {
    	vi16_settling_time_factors *factors;
    	if (comp_type == VI_COMP_MIN_SETTLING_TIME)  //VI_HIBAND or small cap
    	{
            factors = (vstep > 9.05) ?
            	&VI16SmallCapSettlingAboveVsettle[irange_enum]:
                &VI16SmallCapSettlingEqualOrBelowVsettle[irange_enum];
    	}
    	else //bandwidth == VI_COMP_MIN_OVERSHOOT // VI_LOBAND or large cap
    	{   
            factors = (vstep > 9.36) ?
            	&VI16LargeCapSettlingAboveVsettle[irange_enum]:
                &VI16LargeCapSettlingEqualOrBelowVsettle[irange_enum];
    	}
        
        settling_time = factors->OneOverAB * (vstep - factors->CD) + 
        				factors->EF;
    }

	if (settling_time > accumulated_time)
    	accumulated_time = settling_time;
}

enum VI16_CONNECTION_TYPE
{
	VI16_CONNECTION_FORCE_SENSE,
    VI16_CONNECTION_ABUS
};       

void get_connect_settling_time (int hw_type, VI16_CONNECTION_TYPE type,
								CONNECT_STATE state, double& accumulated_time) 
// This function returns the connection settling time in us.
{
    double settling_time = 0;

	if (hw_type == HWTypeVI16B) // VI16B
    {
    	if (state == CONNECT_ON) // ON times
        	switch (type)
            {
            	case VI16_CONNECTION_FORCE_SENSE:
                	settling_time = 2000;
                	break;
            	case VI16_CONNECTION_ABUS:
                	settling_time = 300;
                	break;
            }
        else    // OFF times
        	switch (type)
            {
            	case VI16_CONNECTION_FORCE_SENSE:
                	settling_time = 1000;
                	break;
            	case VI16_CONNECTION_ABUS:
                	settling_time = 50;
                	break;
            }
    }
    else        // VI16
    {
    	if (state == CONNECT_ON) // ON times
        	switch (type)
            {
            	case VI16_CONNECTION_FORCE_SENSE:
                	settling_time = 500;
                	break;
            	case VI16_CONNECTION_ABUS:
                	settling_time = 300;
                	break;
            }
        else    // OFF times
        	switch (type)
            {
            	case VI16_CONNECTION_FORCE_SENSE:
                	settling_time = 200;
                	break;
            	case VI16_CONNECTION_ABUS:
                	settling_time = 50;
                	break;
            }
    }

	if (settling_time > accumulated_time)
    	accumulated_time = settling_time;
}       
}

////////////////////////////////////////////////////////////////////////////////
// Miscellaneous properties:

class VI16_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    VI16_PR_TIMEOUT ():
        UTL_PROPERTY_FLOAT_S (VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY,  1.0) 
        {}
    void GetConstraints (double& min, double& max) const 
    {min = 0.0; max = 120.0;}
} *VI16PRTimeout;


class VI16_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	VI16_PR_WAIT_FOR_CHARGE (): 
    	UTL_PROPERTY_BOOL_PM1D(
        	VI_PR_WAIT_FOR_CHARGE, 
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY +
            	UTL_PROPERTY_WITHOUT_CACHE),
            VI16_MAX_CHANNELS, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value)
	{
  		utl_IPinMLIter piter;
  		utl_IRWBoolM1DIter viter (value, piter);
  		for (piter = pins.Begin(); !piter.End(); piter++)
    		*viter = false;
  	}
};


class VI16_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_DUTY_CYCLE_CREDIT (): 
    	UTL_PROPERTY_FLOAT_PM1D(
        	VI_PR_DUTY_CYCLE_CREDIT, 
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY +
            	UTL_PROPERTY_WITHOUT_CACHE), 
            VI16_MAX_CHANNELS, 1) {}
 
    void Read(const utl_IPinML& pins, FloatM1D& value)
	{
  		utl_IPinMLIter piter;
  		utl_IRWFloatM1DIter viter (value, piter);
  		for (piter = pins.Begin(); !piter.End(); piter++)
    		*viter = 1;
	}
};

class VI16_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
    VI16_PR_ALARM_STATUS (): 
    	UTL_PROPERTY_STRUCT_PINML(
        	VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)) {}
 
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
    	bool slot_read [OEM_TOTAL_SLOTS];
    	bzero (slot_read, sizeof(slot_read));
        
    	UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    	int alarmToClear = st.AlarmsToClear;
    	utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT channel    = (*piter).GetBoardChannel();
            UINT slot       = (*piter).GetBoardSlot();
            int  alarms 	= 0;
            VI_ALARM_STATE clamp_state = Ovi->ClampAlarms(slot, channel);
			if (clamp_state & VI_ALARM_POSITIVE)
            	alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
			if (clamp_state & VI_ALARM_NEGATIVE)
            	alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;
			if (Ovi->TemperatureAlarms(slot, channel))
            	alarms |= VI_ALARM_TEMP;
#if 0
			if ( alarms > 0 )
			{
				printf( "\t  !!!!!!!!!! slot %3d channel %4d : alarm %0#4X\n", 
						slot, channel, alarms );
			}
#endif
            *viter = alarms;
            slot_read[slot] = true;
        }
        
        // Clear the alarms. Note that this is on a per slot basis 
        // and may wipe out alarms that have not been read.
        for (int i = 0; i < OEM_TOTAL_SLOTS; i++)
        	if (slot_read[i]) 
            {
        	    if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
            	    Ovi->ClearClampAlarms(i);
                if (alarmToClear & VI_ALARM_TEMP)
            	    Ovi->ClearTemperatureAlarms(i);
            }
    }
};


////////////////////////////////////////////////////////////////////////////////
// Config properties

UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> *VI16PRConfigMode;

class VI16_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_CONFIG_V (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_V, 
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE+
             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
            VI16_MAX_CHANNELS, VI16_MAX_VOLTAGE) {}
    
    void Read (const utl_IPinML& pins, FloatM1D& value) 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = ((*piter).GetHardwareType() == HWTypeVI16B) ?
            	VI16B_MAX_VOLTAGE: VI16_MAX_VOLTAGE;
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
        	if ((*piter).GetHardwareType() == HWTypeVI16B)
            {
            	*mniter = VI16B_MIN_VOLTAGE;
            	*mxiter = VI16B_MAX_VOLTAGE;
            }
            else
            {
            	*mniter = VI16_MIN_VOLTAGE;
            	*mxiter = VI16_MAX_VOLTAGE;
            }
        }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
    	if (hw_type == HWTypeVI16B)
        {
        	min = VI16B_MIN_VOLTAGE;
        	max = VI16B_MAX_VOLTAGE;
        }
        else
        {
        	min = VI16_MIN_VOLTAGE;
        	max = VI16_MAX_VOLTAGE;
        }
	}
} *VI16PRConfigV;


class VI16_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_CONFIG_I(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
    	UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}
    
    void GetConstraints (double& min, double& max) const 
    {min = VI16_MIN_CURRENT; max = VI16_MAX_CURRENT;}

} *VI16PRConfigI;


class VI16_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VI16_PR_CONFIG_SETUP () : 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_CONFIG_SETUP, UTL_PROPERTY_WITHOUT_WRITE) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
};

bool VI16_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        	return true;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        {
            VIConfigModeM1D config(pins.GetNumPins(), st.Config);
            if (!VIPropMan->ValidateProperty (VI_PR_CONFIG_MODE, pins, config))
                return false;
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
        {
            FloatM1D maxV (pins.GetNumPins(), st.MaxV);
            FloatM1D maxI (pins.GetNumPins(), st.MaxI);

            if (!VIPropMan->ValidateProperty (VI_PR_CONFIG_V, pins, maxV) ||
                !VIPropMan->ValidateProperty (VI_PR_CONFIG_I, pins, maxI))
                return false;
        	return true;
        }
        default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.SetConfig)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

bool VI16_PR_CONFIG_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        	return true;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            if (!VI16PRConfigMode->Validate (hw_type, st.Config))
                return false;
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
            if (!VI16PRConfigV->Validate (hw_type, st.MaxV) ||
            	!VI16PRConfigI->Validate (hw_type, st.MaxI))
                return false;
        	return true;
        default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.SetConfig)", 
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Connect properties

UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> *VI16PRSwitchMode;
UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> *VI16PRConnectPath;
UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> *VI16PRHSConnectMode;
UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> *VI16PRLSConnectMode;


class VI16_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VI16_PR_CONNECT_SETUP (): 
            UTL_PROPERTY_STRUCT_PINML (
            	VI_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool VI16_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;;
    	case UTL_VI_CONNECT_TASK:
       		if (!VIPropMan->ValidateProperty (VI_PR_CONNECT_PATH, pins, (st.Path)) ||
       			!VIPropMan->ValidateProperty (VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
           		return false;
       		return true;;
    	case UTL_VI_CONNECT_DZ_TASK:
       		if (!VIPropMan->ValidateProperty (VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
           		return false;
       		return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}

bool VI16_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;
    	case UTL_VI_CONNECT_TASK:
       		if (!VI16PRConnectPath->Validate (hw_type, st.Path[pin_index]) ||
            	!VI16PRHSConnectMode->Validate (hw_type, st.HSMode[pin_index])) 
          		return false;
        	return true;
    	case UTL_VI_CONNECT_DZ_TASK:
       		if (!VI16PRLSConnectMode->Validate (hw_type, st.LSMode[pin_index]))
          		return false;
        	return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)", 
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}

void VI16_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced 
// voltage has already been queued if the instrument is cated on or will be at
// the gate on time. The FV does not need the instrument to be connected in 
// order to settle since the scenario for which we have characterized the 
// settling assumes no load.
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    double settling_time = 0;

	// Store the channels&slots to act upon here:
    int  			ary_idx = 0;
    UINT 			chan_ary[VI16_MAX_CHANNELS];
    UINT 			slot_ary[VI16_MAX_CHANNELS];

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRConnectPath->GetIndexer());
    utl_IPinMLIter 	piter;

    switch (st.Task)
    {
    	case  UTL_VI_DISCONNECT_TASK:
        	// Build the channel&slot arrays and update the cache:
        	for (piter = pins.Begin(); !piter.End(); piter++)
         	{
            	int instance = indexer.GetPinInstance(*piter);
                if (!VI16PRConnectPath->IsRedundant ( instance, UTL::VI_DISCONNECTED))
                {    
             		VI16PRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
             		VI16PRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);

             		chan_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();
             		slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
             		ary_idx++;
                    
                    // Accumulate the settling time:
                    get_connect_settling_time ((*piter).GetHardwareType(),
                    							VI16_CONNECTION_FORCE_SENSE,
                                                CONNECT_OFF, settling_time);                    							
         		}
            }

            // Update the HW:
            if (ary_idx)    
         		Ovi->Disconnect (slot_ary, chan_ary, ary_idx);
        	break;

      	case  UTL_VI_CONNECT_TASK:
        {
    		VI_CONNECTION_MODE 	legacy_hs_mode;
            ::VI_SWITCH_MODE	legacy_switch_mode;
            VI_CONNECT_MODE 	hs_mode;
            UTL::VI_SWITCH_MODE switch_mode;
            VISwitchModeM1D 	switch_mode_m1d;
            
            // Check to see if the connect mode and switch mode are scalar values.
         	// In that case we can use the parallel legacy API.
         	if (VI16PRSwitchMode->GetScalar (pins, switch_mode_m1d) && 
            	st.HSMode.GetDataConfig() == SV_SCALAR_S)
			{
				// Convert the connect mode:
    			hs_mode = st.HSMode.GetScalarValue();
              	if (hs_mode == VI_MODE_REMOTE)
                    legacy_hs_mode = OVI_REMOTE;
                else if (hs_mode == VI_MODE_VM)
                    legacy_hs_mode = OVI_VM;
                else    
                   	legacy_hs_mode = OVI_LOCAL;
                    
                // Convert the switch mode:    
                switch_mode = switch_mode_m1d.GetScalarValue();
              	if (switch_mode == VI_SWITCH_HOT)
                    legacy_switch_mode = VI_HOT_SWITCH;
                else    
                    legacy_switch_mode = VI_GATE_SWITCH;

         		// Build the channel&slot arrays and update the cache:
         		for (piter = pins.Begin(); !piter.End(); piter++)
         		{
            		int instance = indexer.GetPinInstance(*piter);
            		if (!VI16PRHSConnectMode->IsRedundant (instance, hs_mode) ||
                		!VI16PRConnectPath->IsRedundant (instance, VI_TO_DUT))
            		{
                  		VI16PRHSConnectMode->SetCache (instance, hs_mode);
                  		VI16PRConnectPath->SetCache (instance, VI_TO_DUT);

             			chan_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();
             			slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
             			ary_idx++;

                    	// Accumulate the settling time:
                    	get_connect_settling_time ((*piter).GetHardwareType(),
                    								VI16_CONNECTION_FORCE_SENSE,
                            	                    CONNECT_ON, settling_time);                    							
                    }
                }
                
                // Update the HW:    
                if (ary_idx)   
                	Ovi->Connect (slot_ary, chan_ary, ary_idx, 
                    	legacy_hs_mode, legacy_switch_mode);
            }
         	else // non-scalar
            {
    			utl_IREnumM1DIter hsmiter (st.HSMode, piter);
    			utl_IREnumM1DIter smiter  (switch_mode_m1d, piter);
         		for (piter = pins.Begin(); !piter.End(); piter++)
         		{
            		int instance = indexer.GetPinInstance(*piter);
    				VI_CONNECT_MODE hs_mode = (VI_CONNECT_MODE)*hsmiter;
            		if (!VI16PRHSConnectMode->IsRedundant (instance, hs_mode) ||
                		!VI16PRConnectPath->IsRedundant (instance, VI_TO_DUT))
                    {    
						// Convert the connect mode:
              			if (hs_mode == VI_MODE_REMOTE)
                    		legacy_hs_mode = OVI_REMOTE;
                		else if (hs_mode == VI_MODE_VM)
                    		legacy_hs_mode = OVI_VM;
                    	else    
                    		legacy_hs_mode = OVI_LOCAL;
                    
	                	// Convert the switch mode:    
                		switch_mode = (UTL::VI_SWITCH_MODE)*smiter;
              			if (switch_mode == VI_SWITCH_HOT)
                    		legacy_switch_mode = VI_HOT_SWITCH;
                		else    
                    		legacy_switch_mode = VI_GATE_SWITCH;
					
                    	// Update the HW:
                    	Ovi->Connect ((*piter).GetBoardSlot(), 
                    				  (*piter).GetBoardChannel(), 
                            	      legacy_hs_mode, legacy_switch_mode);  
                                  
                    	// Update the cache:              
                  		VI16PRHSConnectMode->SetCache (instance, hs_mode);
                  		VI16PRConnectPath->SetCache (instance, VI_TO_DUT);
                    
                    	// Accumulate the settling time:
                    	get_connect_settling_time ((*piter).GetHardwareType(),
                    								VI16_CONNECTION_FORCE_SENSE,
                                                	CONNECT_ON, settling_time);                    							
                  	}                           
            	}
         	} // end non-scalar
         
         	break;
		}

      	case  UTL_VI_CONNECT_DZ_TASK:
        {
    		UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(VI16PRLSConnectMode->GetIndexer());
    		utl_IREnumM1DIter lsmiter (st.LSMode, piter);
         	for (piter = pins.Begin(); !piter.End(); piter++)
         	{
            	int instanceBoard = indexerBoard.GetPinInstance(*piter);
            	VI_CONNECT_MODE ls_mode = (VI_CONNECT_MODE)*lsmiter;

            	if (!VI16PRLSConnectMode->IsRedundant(instanceBoard, ls_mode))
            	{
                  	// Update the HW:
                    Ovi->ConnectLocalGroundSense ((*piter).GetBoardSlot(), 
                        (ls_mode == VI_MODE_LOCAL) ? OVI_RELAY_CLOSE: OVI_RELAY_OPEN); 
                        
                    VI16PRLSConnectMode->SetCache(instanceBoard, ls_mode); 

                    // Accumulate the settling time:
                    get_connect_settling_time ((*piter).GetHardwareType(),
                    	VI16_CONNECTION_FORCE_SENSE,
                        (ls_mode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF,
                         settling_time);                    							
            	}
            }
         	break;
    	}
    }//end switch
    
    // Queue a settling delay:
    if (settling_time != 0)
    	DelayMan->QueueSystemDelay (settling_time * 1e-6); //us -> s
}//end connect setup Write


////////////////////////////////////////////////////////////////////////////////
// Trigger properties

UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *VI16PRMeasureTrigStatusStart;
UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> *VI16PRMeasureTrigStatusStep;
UTL_PROPERTY_STRING_PM1D *VI16PRMeasureTrigSyncRefStart;
UTL_PROPERTY_STRING_PM1D *VI16PRMeasureTrigSyncRefStep;
UTL_PROPERTY_INT_PM1D *VI16PRMeasureTrigSyncRefLineStart;
UTL_PROPERTY_INT_PM1D *VI16PRMeasureTrigSyncRefLineStep;

class VI16_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    VI16_PR_TRIGGER_CONNECT() : 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VI16_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type = st.Type; 
    switch (st.Task) 
    {
    	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
         return true;
    	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP)
            	return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported trigger", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

bool VI16_PR_TRIGGER_CONNECT::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type = st.Type; 
    switch (st.Task) 
    {
    	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
         return true;
    	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP)
            	return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported trigger", 
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}

void VI16_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    
    const VI_TRIGGER_TYPE 	type = st.Type; 
    const StringS 			empty_str("");
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureTrigStatusStart->GetIndexer());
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
                	int instance = indexer.GetPinInstance(*piter);
                    VI16PRMeasureTrigStatusStart->SetCache		(instance, CONNECT_ON);
                    VI16PRMeasureTrigStatusStep->SetCache		(instance, CONNECT_OFF);
                    VI16PRMeasureTrigSyncRefStart->SetCache		(instance, st.SyncRef);
                    VI16PRMeasureTrigSyncRefStep->SetCache		(instance, empty_str);
                    VI16PRMeasureTrigSyncRefLineStart->SetCache	(instance, *liter);
                    VI16PRMeasureTrigSyncRefLineStep->SetCache	(instance, -1);
                }
            else    
           		for (piter = pins.Begin(); !piter.End(); piter++) 
                {
                	int instance = indexer.GetPinInstance(*piter);
                    VI16PRMeasureTrigStatusStep->SetCache		(instance, CONNECT_ON);
                    VI16PRMeasureTrigStatusStart->SetCache		(instance, CONNECT_OFF);
                    VI16PRMeasureTrigSyncRefStep->SetCache		(instance, st.SyncRef);
                    VI16PRMeasureTrigSyncRefStart->SetCache		(instance, empty_str);
                    VI16PRMeasureTrigSyncRefLineStep->SetCache	(instance, *liter);
                    VI16PRMeasureTrigSyncRefLineStart->SetCache	(instance, -1);
                }
        	break;
        }    
    	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        	if (type == VI_TRIGGER_START)
           		for (piter = pins.Begin(); !piter.End(); piter++) 
                {
                	int instance = indexer.GetPinInstance(*piter);
                    VI16PRMeasureTrigStatusStart->SetCache		(instance, CONNECT_OFF);
                    VI16PRMeasureTrigSyncRefStart->SetCache		(instance, empty_str);
                    VI16PRMeasureTrigSyncRefLineStart->SetCache	(instance, -1);
                }
            else    
           		for (piter = pins.Begin(); !piter.End(); piter++) 
                {
                	int instance = indexer.GetPinInstance(*piter);
                    VI16PRMeasureTrigStatusStep->SetCache		(instance, CONNECT_OFF);
                    VI16PRMeasureTrigSyncRefStep->SetCache		(instance, empty_str);
                    VI16PRMeasureTrigSyncRefLineStep->SetCache	(instance, -1);
                }
        	break;
    }
}


////////////////////////////////////////////////////////////////////////////////
// Compensation properties

UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE> *VI16PRCompensationVType;

class VI16_PR_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
// This property is a noop but caching the user value.
{  
public:
    VI16_PR_COMPENSATIONV_CLOAD(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
    	UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (double& min, double& max) const 
    {min = 0; max = DBL_MAX; }
} *VI16PRCompensationVCLoad;


////////////////////////////////////////////////////////////////////////////////
// Rail properties

class VI16_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
// The rail depends on the HW type.
{
public:
    VI16_PR_VRAIL_MAX(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
    	UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
        	*mxiter = ((*piter).GetHardwareType() == HWTypeVI16B) ?
            	VI16B_MAX_VOLTAGE: VI16_MAX_VOLTAGE;
            *mniter = 0;
            
        }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
    	max = (hw_type == HWTypeVI16B) ? VI16B_MAX_VOLTAGE: VI16_MAX_VOLTAGE;
        min = 0;
	}
} *VI16PRVRailMax;

   
class VI16_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
// This property depends on the HW type.
{
public:
    VI16_PR_VRAIL_MIN (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MIN, 
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE+
             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
        	0, 0.0) {}

    void Read (const utl_IPinML& pins, FloatM1D& value) 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            *viter = ((*piter).GetHardwareType() == HWTypeVI16B) ?
            	VI16B_MIN_VOLTAGE: VI16_MIN_VOLTAGE;
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
        	*mniter = ((*piter).GetHardwareType() == HWTypeVI16B) ?
            	VI16B_MIN_VOLTAGE: VI16_MIN_VOLTAGE;
            *mxiter = 0;
        }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
    	min = (hw_type == HWTypeVI16B) ? VI16B_MIN_VOLTAGE: VI16_MIN_VOLTAGE;
        max = 0;
	}
} *VI16PRVRailMin;

////////////////////////////////////////////////////////////////////////////////
// Determine the extended mode:
EXTENDED_MODE get_extended_mode (int instance)
{
	return (VI16PRVRailMax->GetCache(instance) > VI16_MAX_VOLTAGE) ? 
    	EXTENDED_MODE_ON: EXTENDED_MODE_OFF;
}

////////////////////////////////////////////////////////////////////////////////
// Force properties

UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> *VI16PRForceType;


class VI16_PR_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
// This depends on the HW type and the extended mode. We will use this class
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
    VI16_PR_VRANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRVRailMax->GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        	if ((*piter).GetHardwareType() == HWTypeVI16B)
            {
            	*mniter = VI16B_MIN_VOLTAGE;
            	*mxiter = VI16PRVRailMax->GetCache(indexer.GetPinInstance(*piter));
            }
            else
            {
            	*mniter = VI16_MIN_VOLTAGE;
            	*mxiter = VI16_MAX_VOLTAGE;
            }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
    	if (hw_type == HWTypeVI16B)
        {
        	min = VI16B_MIN_VOLTAGE;
        	max = VI16B_MAX_VOLTAGE;
        }
        else
        {
        	min = VI16_MIN_VOLTAGE;
        	max = VI16_MAX_VOLTAGE;
        }
	}
} 	*VI16PRVForceRange,
    *VI16PRMeasureVRange;

class VI16_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_VFORCE(UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(VI_PR_VFORCE, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (double& min, double& max) const 
    {
      min = VI16_MIN_VOLTAGE;
      max = VI16B_MAX_VOLTAGE;
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
      if (hw_type == HWTypeVI16B) {
        min = VI16B_MIN_VOLTAGE;
        max = VI16B_MAX_VOLTAGE;
      } else {
        min = VI16_MIN_VOLTAGE;
        max = VI16_MAX_VOLTAGE;
      }
    }
}   *VI16PRVForce;

class VI16_PR_VCLAMP: public UTL_PROPERTY_FLOAT_PM1D
// This depends on the HW type, but not on the extended mode. 
// Will support both voltage clamps.
{
public:
    VI16_PR_VCLAMP(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRVRailMax->GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        	if ((*piter).GetHardwareType() == HWTypeVI16B)
            {
            	*mniter = VI16B_MIN_VOLTAGE;
            	*mxiter = VI16PRVRailMax->GetCache(indexer.GetPinInstance(*piter));
            }
            else
            {
            	*mniter = VI16_MIN_VOLTAGE;
            	*mxiter = VI16_MAX_VOLTAGE;
            }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
    	if (hw_type == HWTypeVI16B)
        {
        	min = VI16B_MIN_VOLTAGE;
        	max = VI16B_MAX_VOLTAGE;
        }
        else
        {
        	min = VI16_MIN_VOLTAGE;
        	max = VI16_MAX_VOLTAGE;
        }
	}
} 	*VI16PRVClampMin, *VI16PRVClampMax;

                
class VI16_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
// The current range depends on the HW type and the extended mode.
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
    VI16_PR_IRANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            if (get_extended_mode(indexer.GetPinInstance(*piter)) == EXTENDED_MODE_ON) 
            {
            	// Less current in extended mode:
            	*mniter = VI16E_MIN_CURRENT;
            	*mxiter = VI16E_MAX_CURRENT;
            }
            else
            {
            	*mniter = VI16_MIN_CURRENT;
            	*mxiter = VI16_MAX_CURRENT;
            }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VI16_MIN_CURRENT;
        max = VI16_MAX_CURRENT;
	}
} 	*VI16PRIForceRange,
    *VI16PRMeasureIRange;

class VI16_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_IFORCE(UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(VI_PR_IFORCE, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (double& min, double& max) const 
    {
        min = VI16_MIN_CURRENT;
        max = VI16_MAX_CURRENT;
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VI16_MIN_CURRENT;
        max = VI16_MAX_CURRENT;
    }

}   *VI16PRIForce;

class VI16_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
// The current clamps depend on the measure range in two ways:
// - Can't be bigger than it, but the desired behavior is that we are silent
// about it and restore the clamps when the range allows that. 
// - Can't be closer to zero than 4% of the measure range.
{
public:
    VI16_PR_ICLAMP_MIN(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            if (get_extended_mode(indexer.GetPinInstance(*piter)) == EXTENDED_MODE_ON) 
            	*mniter = VI16E_MIN_CURRENT;
            else
            	*mniter = VI16_MIN_CURRENT;
            *mxiter = 0;
        }    
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VI16_MIN_CURRENT;
        max = 0;
	}
} 	*VI16PRIClampMin;
       

class VI16_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
// The current clamps depend on the measure range in two ways:
// - Can't be bigger than it, but the desired behavior is that we are silent
// about it and restore the clamps when the range allows that. 
// - Can't be closer to zero than 4% of the measure range.
{
public:
    VI16_PR_ICLAMP_MAX(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            if (get_extended_mode(indexer.GetPinInstance(*piter)) == EXTENDED_MODE_ON) 
            	*mxiter = VI16E_MAX_CURRENT;
            else
            	*mxiter = VI16_MAX_CURRENT;
            *mniter = 0;
        }    
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = 0;
        max = VI16_MAX_CURRENT;
	}
} 	*VI16PRIClampMax;
       

class VI16_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    VI16_PR_GATE_STATE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, VI_GATE_STATE init, UTL_PROPERTY_PINBASE_INDEXER const &idxer, std::vector<VI_GATE_STATE> const &&constraints) :
        UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>(property_id, usageFlags, maxRsrcPerBucket, init, idxer, std::move(constraints)) {}

    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(GetIndexer());
        utl_IPinMLIter    	piter;
        utl_IREnumM1DIter 	viter (value, piter);
        double				settling_time = 0;
        
        // Update the HW and the cache:
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
           	int 			instance 	= indexer.GetPinInstance(*piter);
            VI_GATE_STATE	gate_state 	= (VI_GATE_STATE)*viter;
            if (!IsRedundant (instance, gate_state))
            {
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

           		if (*viter == VI_GATE_ON) 
               		Ovi->GateOn (slot, channel);              
           		else 
                	Ovi->GateOff (slot, channel);          
           
           		SetCache (instance, gate_state);
                
                // Calculate the settling time in FV mode:
                if(VI16PRForceType->GetCache (instance) == VI_FORCE_V)
                	get_fv_settling_time (hw_type, 
                		VI16PRCompensationVType->GetCache(instance), 
                        0, VI16PRVForce->GetCache (instance),
                        Ovi->GetCurrentRange (slot, 
                        	VI16PRMeasureIRange->GetCache(instance)),
                        settling_time);
            }    
        }
        
    	// Queue a settling delay:
    	if (settling_time != 0)
    		DelayMan->QueueSystemDelay (settling_time * 1e-6); //us -> s
    }
} *VI16PRGateState;


class VI16_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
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
    VI16_PR_FORCEV_SETUP () :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEV_SETUP, 
        						   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    static void TrimClamps (double& clamp_max, double& clamp_min, double irange); 
	static void SetIRange  (UINT slot, UINT channel, int instance, double user_range);
};

bool VI16_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, 
									 const UTL_GENERIC_STRUCT& value) const
// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureIRange->GetIndexer());
    switch(st.Task)
    {
    	case UTL_VI_FORCEV_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRVForceRange->Validate(pins, st.Vrange))
            return false;
          if (!VI16PRVForce->Validate(pins, st.Vforce))
            return false;
          break;
        } 
   		case UTL_VI_FORCEV_WITH_RANGE_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRVForceRange->Validate(pins, st.Vrange))
            return false;
          if (!VI16PRVForce->Validate(pins, st.Vforce))
            return false;

			// Check the force value against the range:
        	utl_IPinMLIter 	   piter;
        	utl_IRFloatM1DIter fviter (st.Vforce, piter);          
        	utl_IRFloatM1DIter friter (st.Vrange, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
                double force_value 	= *fviter;
                double force_range 	= *friter;
                double rail_min		= 
                	((*piter).GetHardwareType() == HWTypeVI16B) ?
                    VI16B_MIN_VOLTAGE: VI16_MIN_VOLTAGE;

                if (fabs(force_value) > fabs(force_range) ||
                    force_value < rail_min)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Force voltage out of range.", 
                       	*piter,          
                       	"Value", 		FloatS(force_value),
                       	"Range", 		FloatS(force_range),
                       	"Minimum rail", FloatS(rail_min),
                   		__FILE__, __LINE__);
                	return false;
                }                                    
          }
          break;
        }

    	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRVForceRange->Validate(pins, st.Vrange))
            return false;
          if (!VI16PRVForce->Validate(pins, st.Vforce))
            return false;
      
          if (!VI16PRIClampMin->Validate(pins, st.Iclampmin))
            return false;
          if (!VI16PRIClampMax->Validate(pins, st.Iclampmax))
            return false;
      
			// Check the force value against the range and the clamp spacing:
        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  fviter  (st.Vforce, piter);          
        	utl_IRFloatM1DIter  friter  (st.Vrange, piter);          
        	utl_IRFloatM1DIter  cmniter (st.Iclampmin, piter);          
        	utl_IRFloatM1DIter  cmxiter (st.Iclampmax, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance = indexer.GetPinInstance(*piter);
                double force_value 	= *fviter;
                double force_range 	= *friter;
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;
                double rail_min		= 
                	((*piter).GetHardwareType() == HWTypeVI16B) ?
                    VI16B_MIN_VOLTAGE: VI16_MIN_VOLTAGE;
                double meas_range 	= VI16PRMeasureIRange->GetCache(instance);

                if (fabs(force_value) > fabs(force_range) ||
                	force_value < rail_min)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Force voltage out of range.", 
                       	*piter,          
                       	"Value", 		FloatS(force_value),
                       	"Range", 		FloatS(force_range),
                       	"Minimum rail", FloatS(rail_min),
                   		__FILE__, __LINE__);
                	return false;
                }                                    

                if (clamp_min < VI16_MIN_CURRENT || clamp_min > 0)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Low current clamp out of range.", 
                       	*piter,          
                       	"Value", FloatS(clamp_min),
                       	"Min constraint", 	FloatS(VI16_MIN_CURRENT),
                       	"Max constraint", 	FloatS(0),
                   		__FILE__, __LINE__);
                	return false;
                }                                    
                    
                if (clamp_max > VI16_MAX_CURRENT || clamp_max < 0)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"High current clamp out of range.", 
                       	*piter,          
                       	"Value", FloatS(clamp_max),
                       	"Min constraint", 	FloatS(0),
                       	"Max constraint", 	FloatS(VI16_MAX_CURRENT),
                   		__FILE__, __LINE__);
                	return false;
                }                                    
            }
            break;
        }

    	case UTL_VI_SET_ICLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRIClampMin->Validate(pins, st.Iclampmin))
            return false;
          if (!VI16PRIClampMax->Validate(pins, st.Iclampmax))
            return false;

        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  cmniter (st.Iclampmin, piter);          
        	utl_IRFloatM1DIter  cmxiter (st.Iclampmax, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance = indexer.GetPinInstance(*piter);
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;
                double meas_range 	= VI16PRMeasureIRange->GetCache(instance);

                if (clamp_min < VI16_MIN_CURRENT || clamp_min > 0)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Low current clamp out of range.", 
                       	*piter,          
                       	"Value", FloatS(clamp_min),
                       	"Min constraint", 	FloatS(VI16_MIN_CURRENT),
                       	"Max constraint", 	FloatS(0),
                   		__FILE__, __LINE__);
                	return false;
                }                                    
                    
                if (clamp_max > VI16_MAX_CURRENT || clamp_max < 0)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"High current clamp out of range.", 
                       	*piter,          
                       	"Value", FloatS(clamp_max),
                       	"Min constraint", 	FloatS(0),
                       	"Max constraint", 	FloatS(VI16_MAX_CURRENT),
                   		__FILE__, __LINE__);
                	return false;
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
}
    
bool VI16_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index, 
									 const UTL_GENERIC_STRUCT& value) const
// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.    
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        	if (!VI16PRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) ||
                !VI16PRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
            	return false;
			// Fall through:
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        	if (!VI16PRVForceRange->Validate(hw_type, st.Vrange[pin_index]))
            	return false;
			// Fall through:
    	case UTL_VI_FORCEV_TASK:
        	if (!VI16PRVForce->Validate(hw_type, st.Vforce[pin_index]))
            	return false;
            break;    

    	case UTL_VI_SET_ICLAMPS_TASK:
        	if (!VI16PRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) ||
            	!VI16PRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]))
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

void VI16_PR_FORCEV_SETUP::TrimClamps (double& clamp_max, double& clamp_min, 
									   double irange)
// Trims the current clamp values to not exceed the current range and to
// not get closer to zero than 4% of the range.
{
    double clamp_separation = irange * 0.04;

    if (clamp_min < -irange) 			clamp_min = -irange;
    if (clamp_min > -clamp_separation) 	clamp_min = -clamp_separation;
    if (clamp_max > irange) 			clamp_max = irange;
    if (clamp_max < clamp_separation)	clamp_max = clamp_separation;
}                                       

void VI16_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel, 
								      int instance, double user_range)
// This function sets the current range. It's isolated because we need it
// for the stand-alone measure task and for the start-measure task.
{
	// Convert the current range:
    ::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, user_range);
    double irange = Ovi->RangeMaximum (irange_enum);
		
    // Ignore the range in FI mode and update it in FV mode if not
    // redundant:
    if (VI16PRForceType->GetCache (instance) == VI_FORCE_V && 
    	!VI16PRMeasureIRange->IsRedundant (instance, irange))
    {
		// Get the force voltage and range:                 
    	::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, 
        	VI16PRVForceRange->GetCache(instance));  
		double vforce = VI16PRVForce->GetCache(instance);

    	// Get and convert the compensation settings:
        VI_COMPENSATION_TYPE comp_type = 
    		VI16PRCompensationVType->GetCache(instance);
    	VI_CONTROL_MODE bandwidth = 
        	(comp_type == VI_COMP_MIN_OVERSHOOT) ? 
            VI_LOBAND: VI_HIBAND;

		// Get the clamps:                
    	double clamp_min = VI16PRIClampMin->GetCache(instance);
    	double clamp_max = VI16PRIClampMax->GetCache(instance);

		// Trim the clamps if necessary:
        TrimClamps (clamp_max, clamp_min, irange);

		// Program the HW:
    	Ovi->SetVoltage (slot, channel, vforce, 
    		clamp_max, clamp_min, irange_enum, 
            vrange_enum, bandwidth);
        
        // Update the cache.
        // The force and measure current ranges are the same.
    	VI16PRMeasureIRange->SetCache (instance, irange);
    	VI16PRIForceRange->SetCache (instance, irange);
        
        // No need to wait for settling because the range switches
        // are fast.
    }   
}
  
void VI16_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, 
								  const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRVForce->GetIndexer());
    utl_IPinMLIter  piter;
    double 			settling_time = 0;

    switch (st.Task)
    {  
    	case  UTL_VI_FORCEV_TASK:
		case  UTL_VI_FORCEV_WITH_RANGE_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Vforce, piter);
			utl_IRFloatM1DIter friter (st.Vrange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= indexer.GetPinInstance(*piter);
            	int hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

				// Get the actual voltage range:                 
            	::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, (*friter));  
            	double vrange = Ovi->RangeMaximum (vrange_enum); 
				double vforce = *fviter;
                
            	if (!VI16PRVForce->IsRedundant (instance, vforce) || 
                	!VI16PRVForceRange->IsRedundant (instance, vrange) || 
                    VI16PRForceType->GetCache(instance) != VI_FORCE_V)
            	{
                	// Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = 
                		VI16PRCompensationVType->GetCache(instance);
                	VI_CONTROL_MODE bandwidth = 
                    	(comp_type == VI_COMP_MIN_OVERSHOOT) ? 
                        VI_LOBAND: VI_HIBAND;

					// Get the clamps:                
                	double clamp_min = VI16PRIClampMin->GetCache(instance);
                	double clamp_max = VI16PRIClampMax->GetCache(instance);

					// Get and convert the current range:
                    double irange = VI16PRMeasureIRange->GetCache(instance);
            		::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, irange);  

					// Trim the clamps if necessary:
                    TrimClamps (clamp_max, clamp_min, irange);

					// Program the HW:
                	Ovi->SetVoltage (slot, channel, vforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, bandwidth);
                               
                	// Figure out the settling time if it's gated on:
                	if(VI16PRGateState->GetCache (instance) == VI_GATE_ON)
                    	get_fv_settling_time (hw_type, comp_type, 
                        					  VI16PRVForce->GetCache (instance), 
                                              vforce, irange_enum, settling_time);

                	// Update the cache:
               		VI16PRVForce->SetCache (instance, vforce);
                	VI16PRVForceRange->SetCache (instance, vrange);
                	VI16PRForceType->SetCache(instance, VI_FORCE_V);
                                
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
            	int  instance 	= indexer.GetPinInstance(*piter);
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

				// Get the actual voltage range:                 
            	::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, (*friter));  
            	double vrange = Ovi->RangeMaximum (vrange_enum); 
				double vforce = *fviter;

				// Get and convert the current range:
                double irange = VI16PRMeasureIRange->GetCache(instance);
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, irange);  
                
                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

            	if (!VI16PRVForce->IsRedundant (instance, vforce) || 
                	!VI16PRVForceRange->IsRedundant (instance, vrange) || 
                    VI16PRForceType->GetCache(instance) != VI_FORCE_V ||
                    !VI16PRIClampMin->IsRedundant (instance, clamp_min) ||
                    !VI16PRIClampMax->IsRedundant (instance, clamp_max))
            	{
                	// Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = 
                		VI16PRCompensationVType->GetCache(instance);
                	VI_CONTROL_MODE bandwidth = 
                    	(comp_type == VI_COMP_MIN_OVERSHOOT) ? 
                        VI_LOBAND: VI_HIBAND;

					// Trim the clamps if necessary, but save the originals
                    // in the cache.
                	VI16PRIClampMin->SetCache(instance, clamp_min);
                	VI16PRIClampMax->SetCache(instance, clamp_max);
                    TrimClamps (clamp_max, clamp_min, irange);

					// Program the HW:
                	Ovi->SetVoltage (slot, channel, vforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, bandwidth);
                               
                	// Figure out the settling time if it's gated on:
                	if(VI16PRGateState->GetCache (instance) == VI_GATE_ON)
                    	get_fv_settling_time (hw_type, comp_type, 
                        					  VI16PRVForce->GetCache (instance), 
                                              vforce, irange_enum, settling_time);

                	// Update the cache:
               		VI16PRVForce->SetCache (instance, vforce);
                	VI16PRVForceRange->SetCache (instance, vrange);
                	VI16PRForceType->SetCache(instance, VI_FORCE_V);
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
            	int  instance 	= indexer.GetPinInstance(*piter);
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

				// Get and convert the current range:
                double irange = VI16PRMeasureIRange->GetCache(instance);
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, irange);  
                
                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

				if (VI16PRForceType->GetCache(instance) != VI_FORCE_V)
                {
                	VI16PRIClampMin->SetCache(instance, clamp_min);
                	VI16PRIClampMax->SetCache(instance, clamp_max);
                }
                else if (!VI16PRIClampMin->IsRedundant (instance, clamp_min) ||
                    	 !VI16PRIClampMax->IsRedundant (instance, clamp_max))
            	{
					// Get the force voltage and range:                 
            		::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, 
                    	VI16PRVForceRange->GetCache(instance));  
					double vforce = VI16PRVForce->GetCache(instance);

                	// Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = 
                		VI16PRCompensationVType->GetCache(instance);
                	VI_CONTROL_MODE bandwidth = 
                    	(comp_type == VI_COMP_MIN_OVERSHOOT) ? 
                        VI_LOBAND: VI_HIBAND;

					// Trim the clamps if necessary, but save the originals
                    // in the cache.
                	VI16PRIClampMin->SetCache(instance, clamp_min);
                	VI16PRIClampMax->SetCache(instance, clamp_max);
                    TrimClamps (clamp_max, clamp_min, irange);

					// Program the HW:
                	Ovi->SetVoltage (slot, channel, vforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, bandwidth);
            	} // redundant
        	} // pin loop
            break;
		}
    }//switch;
    
    // Queue a settling delay:
    if (settling_time != 0)
    	DelayMan->QueueSystemDelay (settling_time * 1e-6); //us -> s
}


class VI16_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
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
    VI16_PR_FORCEI_SETUP () :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEI_SETUP, 
        						   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool VI16_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, 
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
          if (!VI16PRIForceRange->Validate(pins, st.Irange))
            return false;
          if (!VI16PRIForce->Validate(pins, st.Iforce))
            return false;
          break;
        } 
   		case UTL_VI_FORCEI_WITH_RANGE_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRIForceRange->Validate(pins, st.Irange))
            return false;
          if (!VI16PRIForce->Validate(pins, st.Iforce))
            return false;

        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter 	fviter (st.Iforce, piter);          
        	utl_IRFloatM1DIter 	friter (st.Irange, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
                double force_value 	= *fviter;
                double force_range 	= *friter;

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
          if (!VI16PRIForceRange->Validate(pins, st.Irange))
            return false;
          if (!VI16PRIForce->Validate(pins, st.Iforce))
            return false;
      
          if (!VI16PRVClampMin->Validate(pins, st.Vclampmin))
            return false;
          if (!VI16PRVClampMax->Validate(pins, st.Vclampmax))
            return false;

        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  fviter  (st.Iforce, piter);          
        	utl_IRFloatM1DIter  friter  (st.Irange, piter);          
        	utl_IRFloatM1DIter  cmniter (st.Vclampmin, piter);          
        	utl_IRFloatM1DIter  cmxiter (st.Vclampmax, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
                double force_value 	= *fviter;
                double force_range 	= *friter;
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;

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
                if (clamp_max - clamp_min < VI16_VCLAMP_SEPARATION)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Voltage clamp separation too small.", 
                       	*piter,          
                       	"Value", 		FloatS(fabs(clamp_max - clamp_min)),
                       	"Constraint",	FloatS(VI16_VCLAMP_SEPARATION),
                   		__FILE__, __LINE__);
                	return false;
                }                                                        
          }
          break;
        }

    	case UTL_VI_SET_VCLAMPS_TASK:
        {
			// Call this to check againt the pin type constraints:
          if (!VI16PRVClampMin->Validate(pins, st.Vclampmin))
            return false;
          if (!VI16PRVClampMax->Validate(pins, st.Vclampmax))
            return false;

        	utl_IPinMLIter 		piter;
        	utl_IRFloatM1DIter  cmniter (st.Vclampmin, piter);          
        	utl_IRFloatM1DIter  cmxiter (st.Vclampmax, piter);          
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
                double clamp_min 	= *cmniter;
                double clamp_max 	= *cmxiter;
                double limit_clamp_min;
                double limit_clamp_max;

                if (clamp_max - clamp_min < VI16_VCLAMP_SEPARATION)
                {
                   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                   		"Voltage clamp separation too small.", 
                       	*piter,          
                       	"Value", 		FloatS(fabs(clamp_max - clamp_min)),
                       	"Constraint",	FloatS(VI16_VCLAMP_SEPARATION),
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
    
bool VI16_PR_FORCEI_SETUP::Validate (int hw_type, int pin_index, 
									 const UTL_GENERIC_STRUCT& value) const
// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.    
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        	if (!VI16PRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) ||
                !VI16PRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
            	return false;
			// Fall through:
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
        	if (!VI16PRIForceRange->Validate(hw_type, st.Irange[pin_index]))
            	return false;
			// Fall through:
    	case UTL_VI_FORCEI_TASK:
        	if (!VI16PRIForce->Validate(hw_type, st.Iforce[pin_index]))
            	return false;
            break;    

    	case UTL_VI_SET_VCLAMPS_TASK:
        	if (!VI16PRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) ||
            	!VI16PRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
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
  
void VI16_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, 
								  const UTL_GENERIC_STRUCT& value) 
// Note that the default compensation bandwidth (high) is used in FI mode - this
// is how it's done in the Cadence legacy wrapper.
// Also the Vclamps are not trimmed up to the Vmeas range.
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRIForce->GetIndexer());
    utl_IPinMLIter  piter;

    switch (st.Task)
    {  
    	case  UTL_VI_FORCEI_TASK:
		case  UTL_VI_FORCEI_WITH_RANGE_TASK:
		{
			utl_IRFloatM1DIter fviter (st.Iforce, piter);
			utl_IRFloatM1DIter friter (st.Irange, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= indexer.GetPinInstance(*piter);
            	int hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

				// Get the actual current range:                 
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, (*friter));  
            	double irange = Ovi->RangeMaximum (irange_enum); 
				double iforce = *fviter;
                
            	if (!VI16PRIForce->IsRedundant (instance, iforce) || 
                	!VI16PRIForceRange->IsRedundant (instance, irange) || 
                    VI16PRForceType->GetCache(instance) != VI_FORCE_I)
            	{
					// Get the clamps:                
                	double clamp_min = VI16PRVClampMin->GetCache(instance);
                	double clamp_max = VI16PRVClampMax->GetCache(instance);

					// Get and convert the voltage range:
                    double vrange = VI16PRMeasureVRange->GetCache(instance);
            		::VI_RANGES vrange_enum = Ovi->GetMeasureVoltageRange (slot, vrange);  

					// Program the HW:
                	Ovi->SetCurrent (slot, channel, iforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, VI_BAND_DEFAULT);

                	// Update the cache:
                    // The force and measure current ranges are the same.
               		VI16PRIForce->SetCache (instance, iforce);
                	VI16PRIForceRange->SetCache (instance, irange);
                	VI16PRMeasureIRange->SetCache (instance, irange);
                	VI16PRForceType->SetCache (instance, VI_FORCE_I);
                                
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
            	int  instance 	= indexer.GetPinInstance(*piter);
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

				// Get the actual current range:                 
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, (*friter));  
            	double irange = Ovi->RangeMaximum (irange_enum); 
				double iforce = *fviter;

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

            	if (!VI16PRIForce->IsRedundant (instance, iforce) || 
                	!VI16PRIForceRange->IsRedundant (instance, irange) || 
                    VI16PRForceType->GetCache(instance) != VI_FORCE_I ||
                    !VI16PRVClampMin->IsRedundant (instance, clamp_min) ||
                    !VI16PRVClampMax->IsRedundant (instance, clamp_max))
            	{
					// Get and convert the voltage range:
                	double vrange = VI16PRMeasureVRange->GetCache(instance);
            		::VI_RANGES vrange_enum = Ovi->GetMeasureVoltageRange (slot, vrange);  
                
					// Program the HW:
                	Ovi->SetCurrent (slot, channel, iforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, VI_BAND_DEFAULT);
                               
                	// Update the cache. 
                    // The force and measure current ranges are the same.
               		VI16PRIForce->SetCache (instance, iforce);
                	VI16PRIForceRange->SetCache (instance, irange);
                	VI16PRMeasureIRange->SetCache (instance, irange);
                	VI16PRForceType->SetCache (instance, VI_FORCE_I);
                	VI16PRVClampMin->SetCache (instance, clamp_min);
                	VI16PRVClampMax->SetCache (instance, clamp_max);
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
            	int  instance 	= indexer.GetPinInstance(*piter);
            	int  hw_type 	= (*piter).GetHardwareType();
            	UINT channel	= (*piter).GetBoardChannel();
            	UINT slot		= (*piter).GetBoardSlot();

                // Get the clamps:
                double clamp_min = *cmniter;
                double clamp_max = *cmxiter;

				if (VI16PRForceType->GetCache(instance) != VI_FORCE_I)
                {
                	VI16PRVClampMin->SetCache(instance, clamp_min);
                	VI16PRVClampMax->SetCache(instance, clamp_max);
                }
                else if (!VI16PRVClampMin->IsRedundant (instance, clamp_min) ||
                    	 !VI16PRVClampMax->IsRedundant (instance, clamp_max))
            	{
					// Get the force current and range:                 
            		::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, 
                    	VI16PRIForceRange->GetCache(instance));  
					double iforce = VI16PRIForce->GetCache(instance);

					// Get and convert the voltage range:
                	double vrange = VI16PRMeasureVRange->GetCache(instance);
            		::VI_RANGES vrange_enum = Ovi->GetMeasureVoltageRange (slot, vrange);  

					// Program the HW:
                	Ovi->SetCurrent (slot, channel, iforce, 
                		clamp_max, clamp_min, irange_enum, 
                        vrange_enum, VI_BAND_DEFAULT);
                               
                	// Update the cache:
                	VI16PRVClampMin->SetCache(instance, clamp_min);
                	VI16PRVClampMax->SetCache(instance, clamp_max);
            	} // redundant
        	} // pin loop
            break;
		}
    }//switch;
}

////////////////////////////////////////////////////////////////////////////////
// Properties that need a forward declaration of other property instances:

////////////////////////////////////////////////////////////////////////////////
// Rails setup:
class VI16_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    VI16_PR_RAILSV_SETUP (): 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_RAILSV_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate 	(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate 	(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 		(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool VI16_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, 
									 const UTL_GENERIC_STRUCT& value) const
{
   const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

   if (st.Task == UTL_RAILSV_TASK)
   {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRGateState->GetIndexer());
        utl_IPinMLIter 		piter;
        utl_IRFloatM1DIter mniter (st.RailMin, piter);          
        utl_IRFloatM1DIter mxiter (st.RailMax, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int 	instance = indexer.GetPinInstance(*piter);
            double 	rail_min = *mniter;
            double 	rail_max = *mxiter;
            double 	limit_rail_min;
            double 	limit_rail_max;
          	if ((*piter).GetHardwareType() == HWTypeVI16B)
            {
            	limit_rail_min = VI16B_MIN_VOLTAGE;
            	limit_rail_max = VI16B_MAX_VOLTAGE;
                
        		// Check if all channels of the board are gated off:
        		int last_instance = (instance | 0xf);
        		for (int i = (instance & 0xfff0); i <= last_instance; i++)
                	if (VI16PRGateState->GetCache(i) == VI_GATE_ON)
                    {
               			UTL_ReportError (UTL_ERR_INVALID_CONTEXT,
               				"All channels of a board must be gated off when changing the rails.", 
                   			HWTypeVI16B, UTL_VOID,
               				__FILE__, __LINE__);
                    	return false;
                    }
            }
            else    
            {
            	limit_rail_min = VI16_MIN_VOLTAGE;
            	limit_rail_max = VI16_MAX_VOLTAGE;
            }

            if (rail_min < limit_rail_min || rail_min > 0)
            {    
               	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
               		"Minimum rail out of range.", 
                   	*piter,          
                   	"Value", 			FloatS(rail_min),
                   	"Min constraint", 	FloatS(limit_rail_min),
                   	"Max constraint", 	FloatS(0),
               		__FILE__, __LINE__);
            	return false;
            }

            if (rail_max > limit_rail_max || rail_max < 0)
            {    
               	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
               		"Maximum rail out of range.", 
                   	*piter,          
                   	"Value", 			FloatS(rail_max),
                   	"Min constraint", 	FloatS(0),
                   	"Max constraint", 	FloatS(limit_rail_max),
               		__FILE__, __LINE__);
            	return false;
            }
        }
        return true;        
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Unsupported API (VI.SetRailsV)", 
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false; 
}

bool VI16_PR_RAILSV_SETUP::Validate (int hw_type, int pin_index, 
									 const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

    if(st.Task == UTL_RAILSV_TASK)
    {
        if (!VI16PRVRailMax->Validate (hw_type, st.RailMax[pin_index]) ||
            !VI16PRVRailMin->Validate (hw_type, st.RailMin[pin_index]))
        	return false;
        return true;    
    }
    else 
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Unsupported API (VI.SetRailsV)", 
            hw_type, UTL_VOID, __FILE__, __LINE__);
    return false; 
}

void VI16_PR_RAILSV_SETUP::Write (const utl_IPinML& pins, 
								  const UTL_GENERIC_STRUCT& value) 
{
	const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRVRailMax->GetIndexer());
   	utl_IPinMLIter     piter;
   	utl_IRFloatM1DIter mxiter (st.RailMax, piter);          
   	for (piter = pins.Begin(); !piter.End(); piter++)
   	{
        int  instance 	= indexer.GetPinInstance(*piter);
        UINT slot		= (*piter).GetBoardSlot();
       	double rail_max = (*mxiter > VI16_MAX_VOLTAGE) ? 
              			  VI16B_MAX_VOLTAGE: VI16_MAX_VOLTAGE;
       	if (!VI16PRVRailMax->IsRedundant (instance, rail_max) &&
            (*piter).GetHardwareType() == HWTypeVI16B)
        {
        	EXTENDED_MODE new_extended_mode = (rail_max > VI16_MAX_VOLTAGE) ? 
                EXTENDED_MODE_ON: EXTENDED_MODE_OFF;
            
            // Program the HW:
	    	Ovi->SetVi16BExtended (slot, new_extended_mode == EXTENDED_MODE_ON);	
        
        	// Update the rail and other cache for the whole board:
        	int last_instance = (instance | 0xf);
        	for (int i = (instance & 0xfff0); i <= last_instance; i++)
            {
        		VI16PRVRailMax->SetCache (i, rail_max); 

				// Clip the output voltage/current and ranges if necessary:
                if (new_extended_mode == EXTENDED_MODE_OFF)
                { 
                	if (VI16PRMeasureVRange->GetCache(i) > VI16_MAX_VOLTAGE)
                		VI16PRMeasureVRange->SetCache(i, VI16_MAX_VOLTAGE);

                	if (VI16PRVForceRange->GetCache(i) > VI16_MAX_VOLTAGE)
                    {
                		VI16PRVForceRange->SetCache(i, VI16_MAX_VOLTAGE);
                		if (VI16PRVForce->GetCache(i) > VI16_MAX_VOLTAGE)
                			VI16PRVForce->SetCache(i, VI16_MAX_VOLTAGE);
                            
                        if (VI16PRForceType->GetCache(i) == VI_FORCE_V)
                        {
							// Apply the changed Vrange/Vforce to keep the 
                            // legacy driver in sync, which will be important
                            // if the user just gates the channel on after 
                            // this statement.
            				::VI_RANGES vrange_enum = Ovi->GetVoltageRange (
                            	slot, VI16PRVForceRange->GetCache(i));  
                    		double irange = VI16PRMeasureIRange->GetCache(i);
            				::VI_RANGES irange_enum = Ovi->GetCurrentRange (
                            	slot, irange);  
                
                			// Get and convert the compensation settings:
                    		VI_COMPENSATION_TYPE comp_type = 
                				VI16PRCompensationVType->GetCache(i);
		                	VI_CONTROL_MODE bandwidth = 
        		            	(comp_type == VI_COMP_MIN_OVERSHOOT) ? 
                		        VI_LOBAND: VI_HIBAND;

							// Get the clamps:                
                			double clamp_min = VI16PRIClampMin->GetCache(i);
                			double clamp_max = VI16PRIClampMax->GetCache(i);

							// Trim the clamps if necessary:
							VI16_PR_FORCEV_SETUP::TrimClamps (clamp_max, clamp_min, irange);
							
                            // Program the HW:
                			Ovi->SetVoltage (slot, i + 1 - (instance & 0xfff0), 
                            	VI16PRVForce->GetCache(i), 
                				clamp_max, clamp_min, 
                                irange_enum, vrange_enum, bandwidth);
                        }
                    }        
                }
                else        
                	if (VI16PRMeasureIRange->GetCache(i) > VI16E_MAX_CURRENT)
                    {
                		VI16PRMeasureIRange->SetCache(i, VI16E_MAX_CURRENT);
                		VI16PRIForceRange->SetCache(i, VI16E_MAX_CURRENT);

                		if (VI16PRIForce->GetCache(i) > VI16E_MAX_CURRENT)
                			VI16PRIForce->SetCache(i, VI16E_MAX_CURRENT);

                		if (VI16PRIForce->GetCache(i) < VI16E_MIN_CURRENT)
                			VI16PRIForce->SetCache(i, VI16E_MIN_CURRENT);
                        
                        if (VI16PRForceType->GetCache(i) == VI_FORCE_I)
                        {
							// Apply the changed Irange/Iforce to keep the 
                            // legacy driver in sync, which will be important
                            // if the user just gates the channel on after 
                            // this statement.

            				::VI_RANGES irange_enum = Ovi->GetCurrentRange (
                            	slot, VI16PRIForceRange->GetCache(i));  
            				::VI_RANGES vrange_enum = Ovi->GetMeasureVoltageRange (
                            	slot, VI16PRMeasureVRange->GetCache(i));  

							// Program the HW:
                			Ovi->SetCurrent (slot, i + 1 - (instance & 0xfff0), 
                            	VI16PRIForce->GetCache(i), 
                				VI16PRVClampMax->GetCache(i), 
                                VI16PRVClampMin->GetCache(i), 
                                irange_enum, vrange_enum, VI_BAND_DEFAULT);
                        }        
                    }    
            }    
            
            // No need to queue a settling time - it's 10us and will be absorbed 
            // by the following output voltage settling time.
       	}
   	}    
}


class VI16_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VI16_PR_BANDWIDTHV_SETUP (): 
    	UTL_PROPERTY_STRUCT_PINML(
        	VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
       	const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

       	if(st.Task == UTL_VI_BANDWIDTHV_TASK)
       	{
			if (!VIPropMan->ValidateProperty (VI_PR_COMPENSATIONV_TYPE, 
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

    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        if(st.Task == UTL_VI_BANDWIDTHV_TASK)
        {
            if (!VI16PRCompensationVType->Validate(hw_type, st.CompensationType[pin_index]))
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

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRCompensationVType->GetIndexer());
        utl_IPinMLIter    piter;
        utl_IREnumM1DIter ctiter (st.CompensationType, piter);
        utl_IRFloatM1DIter  cliter (st.Load, piter);

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = indexer.GetPinInstance(*piter);
			
            // Replace the comp type we don't support:
            VI_COMPENSATION_TYPE comp_type = (VI_COMPENSATION_TYPE)*ctiter;
            if (comp_type == VI_COMP_MIN_RISE_TIME)
            	comp_type = VI_COMP_MIN_SETTLING_TIME; 

            if (!VI16PRCompensationVType->IsRedundant (instance, comp_type) &&
                 VI16PRForceType->GetCache (instance) == VI_FORCE_V)
            {                      
            	UINT channel = (*piter).GetBoardChannel();
            	UINT slot    = (*piter).GetBoardSlot();
                
            	VI_CONTROL_MODE bandwidth = 
                    (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;

				// Obtain the necessary settings:	
                double clamp_min = VI16PRIClampMin->GetCache (instance);
                double clamp_max = VI16PRIClampMax->GetCache (instance);
                double vforce 	 = VI16PRVForce->GetCache (instance);
                double vrange    = VI16PRVForceRange->GetCache (instance);
                double irange 	 = VI16PRMeasureIRange->GetCache (instance);
                ::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, vrange);  
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, irange);  

				// Trim the clamps if necessary:
				VI16_PR_FORCEV_SETUP::TrimClamps (clamp_max, clamp_min, irange);
                
				// Program the HW:
                Ovi->SetVoltage (slot, channel, vforce, 
                	clamp_max, clamp_min, irange_enum, 
                    vrange_enum, bandwidth);
			}
            
            // Update the cache. Allow update in FI mode.
            VI16PRCompensationVType->SetCache (instance, comp_type);
            VI16PRCompensationVCLoad->SetCache (instance, *cliter);
        }
    }
    
};


class VI16_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:   
    VI16_PR_DEFAULT_BANDWIDTH (): 
    	UTL_PROPERTY_INT_PINML (VI_PR_DEFAULT_BANDWIDTH, 
        						UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRCompensationVType->GetIndexer());
        utl_IPinMLIter    piter;

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = indexer.GetPinInstance(*piter);
			
            if (!VI16PRCompensationVType->IsRedundant (instance, 
            		VI_COMP_MIN_OVERSHOOT) &&
                 VI16PRForceType->GetCache (instance) == VI_FORCE_V)
            {                      
            	UINT channel = (*piter).GetBoardChannel();
            	UINT slot    = (*piter).GetBoardSlot();
                
				// Obtain the necessary settings:	
                double clamp_min = VI16PRIClampMin->GetCache (instance);
                double clamp_max = VI16PRIClampMax->GetCache (instance);
                double vforce 	 = VI16PRVForce->GetCache (instance);
                double vrange    = VI16PRVForceRange->GetCache (instance);
                double irange 	 = VI16PRMeasureIRange->GetCache (instance);
                ::VI_RANGES vrange_enum = Ovi->GetVoltageRange (slot, vrange);  
            	::VI_RANGES irange_enum = Ovi->GetCurrentRange (slot, irange);  

				// Trim the clamps if necessary:
				VI16_PR_FORCEV_SETUP::TrimClamps (clamp_max, clamp_min, irange);
				
                // Program the HW:
                Ovi->SetVoltage (slot, channel, vforce, 
                	clamp_max, clamp_min, irange_enum, 
                    vrange_enum, VI_LOBAND);
			}
            
            // Update the cache. Allow update in FI mode.
            VI16PRCompensationVType->SetCache (instance, VI_COMP_MIN_OVERSHOOT);
            VI16PRCompensationVCLoad->SetCache (instance, 0);
        }
    }
};


////////////////////////////////////////////////////////////////////////////////
// Measure properties

UTL_PROPERTY_FLOAT_PM1D *VI16PRInvalidMeasureValue;
UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> *VI16PRMeasureType;
UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> *VI16PRMeasureMode;


class VI16_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    VI16_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL::MEASURE_METHOD init, std::vector<UTL::MEASURE_METHOD> const &&constraints = std::vector<MEASURE_METHOD>()) :
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD>(propertyId, usageFlags, init) {
        for (auto itr(constraints.begin()), iEnd(constraints.end()); itr != iEnd; ++itr)
            AddConstraint(*itr);
    }   
} *VI16PRMeasureMethod;


class VI16_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VI16_PR_MEASURE_DELAY(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_FLOAT_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (double& min, double& max) const 
    	{min = SAMPLE_PERIOD_MINIMUM; max = SAMPLE_PERIOD_MAXIMUM;}
} *VI16PRMeasureDelay;


class VI16_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VI16_PR_MEASURE_SAMPLES(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned init, UTL_PROPERTY_PINBASE_INDEXER const &idxer) :
        UTL_PROPERTY_UNSIGNED_PM1D(property_id, usageFlags, maxRsrcPerBucket, init, idxer) {}

    void GetConstraints (unsigned int & min, unsigned int& max) const 
    {min = 1; max = VI16_MAX_SAMPLES;}
} *VI16PRMeasureSamples;


class VI16_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    VI16_PR_MEASURE_SETUP (): 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_MEASURE_SETUP, 
        						   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void StartMeasure 			(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure 	(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartMeasureDiff 		(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    
	// The following attributes carry setup information to the Read properties that
    // execute or finish the last mesurement.
    static bool   			LastMeasureStarted;
    static VI_CHANNEL_MODE	LastMeasureType;  
    
};

bool  		    VI16_PR_MEASURE_SETUP::LastMeasureStarted = false;
VI_CHANNEL_MODE VI16_PR_MEASURE_SETUP::LastMeasureType    = VI_MODE_VOLTAGE;

bool VI16_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, 
									  const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureType->GetIndexer());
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
                   	HWTypeVI16, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), meas_type);
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            if (!VIPropMan->ValidateProperty ((meas_type == VI_MEASURE_V) ? 
                	VI_PR_MEASURE_VRANGE: VI_PR_MEASURE_IRANGE, pins, st.Range))
                	return false;
        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;   

	        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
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
                   	HWTypeVI16, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), meas_type);
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;
            
            return true;    
    	}

    	case UTL_VI_MEASURE_START_DIFF_TASK:
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	HWTypeVI16, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), meas_type);
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;   

	        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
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
        	
            const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	HWTypeVI16, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
            		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), meas_type);
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;
            
            return true;    
    	}
    
    	case UTL_VI_MEASURE_VRANGE_TASK:
            if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
            return true;

	    case UTL_VI_MEASURE_IRANGE_TASK:
            if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_IRANGE, pins, st.Range))
                return false;
            return true;
	    case UTL_VI_MEASURE_SAMPLES_TASK:
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;   
            return true;

	    case UTL_VI_MEASURE_DELAY_TASK:
	        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
            	return false;   
            return true;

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

bool VI16_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, 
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

        	if (!VI16PRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
        	if(meas_type == VI_MEASURE_I)   
            {
            	if (!VI16PRMeasureIRange->Validate (hw_type, st.Range[pin_index]))  
                	return false;
            }        
        	else
            	if (!VI16PRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                	return false;

        	if (!VI16PRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   

        	if (!VI16PRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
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

        	if (!VI16PRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
        	return true;
    	}
    
    	case UTL_VI_MEASURE_START_DIFF_TASK:  
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!VI16PRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
            if (!VI16PRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                return false;

        	if (!VI16PRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   

        	if (!VI16PRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
            	return false;   
        
        	return true;
    	}
    
    	case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:  
    	{
        	const VI_MEASURE_TYPE meas_type = st.MeasType;
			if (meas_type != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!VI16PRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
        	return true;
    	}

   		 case UTL_VI_MEASURE_VRANGE_TASK:
            if (!VI16PRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                return false;
            return true;    

	    case UTL_VI_MEASURE_IRANGE_TASK:
            if (!VI16PRMeasureIRange->Validate (hw_type, st.Range[pin_index]))  
                return false;
            return true;    

	    case UTL_VI_MEASURE_SAMPLES_TASK:
        	if (!VI16PRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   
            return true;    

	    case UTL_VI_MEASURE_DELAY_TASK:
        	if (!VI16PRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
            	return false;   
            return true;    

	    case UTL_VI_MEASURE_FILTER_TASK:
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
    	case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
    	case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
            return true;    

    	default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
            	"Unsupported measure API", 
                hw_type, UTL_VOID, __FILE__, __LINE__);
    }

    return false;
}

void VI16_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, 
										  const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure task is isolated here for readability.                                          
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureIRange->GetIndexer());
    utl_IPinMLIter piter;

    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));

    utl_IRUnsignedM1DIter	smiter (st.Samples,  piter);
    utl_IRFloatM1DIter 		diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;
	VI_CHANNEL_MODE 		meas_type_enum; // legacy enum
	::VI_MEASURE_MODE 		trigger_mode; 	// legacy enum
	int						trigger_line;
    
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance = indexer.GetPinInstance(*piter);
    	UINT channel  = (*piter).GetBoardChannel();
    	UINT slot     = (*piter).GetBoardSlot();

   		// Check if there is a measurement for the slot already:
        if (slot_in_use[slot])
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Attempt to start more than one measurement per board", 
            	(*piter), UTL_VOID, __FILE__, __LINE__);
        	return;           
		}

		unsigned samples = *smiter;
        double 	 delay	 = *diter;

   		// Check if there is enough space in the FIFO:
        if (Ovi->GetSetupSampleCount(slot) + samples > VI16_MAX_SAMPLES)
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Insufficient measure memory (shared per board)", 
            	(*piter), 
                "Available memory", IntS(VI16_MAX_SAMPLES - Ovi->GetSetupSampleCount(slot)),
                "Requested samples", IntS(samples), 
                __FILE__, __LINE__);
        	return;           
		}

		// Update the measure range:
    	if (meas_type == VI_MEASURE_I) 
    	{
			// Update the HW and cache:
        	VI16_PR_FORCEV_SETUP::SetIRange (slot, channel, instance, *riter);
       		
            // Legacy measure type:
       		meas_type_enum = VI_MODE_CURRENT;

    		::VI_RANGES range_enum = Ovi->GetCurrentRange (slot, 
            	VI16PRMeasureIRange->GetCache (instance)); 

			// Update the shadow:
        	Ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
    	}
    	else
        {       
    		::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, *riter); 
       		double range = Ovi->MVRangeMaximum (range_enum); 
       
            // Legacy measure type:
       		meas_type_enum = VI_MODE_VOLTAGE;

			// Update the shadow:
        	Ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
            
			// Update the cache:
       		VI16PRMeasureVRange->SetCache (instance, range);  
    	}

		// Determine the trigger mode and line:
    	if (VI16PRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = VI16PRMeasureTrigSyncRefLineStart->GetCache(instance);
		} 
    	else if (VI16PRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_SYNC;
            trigger_line = VI16PRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

		// Start the measurement:
        Ovi->MeasureSetup (slot, channel, meas_type_enum, trigger_mode, samples, 
        	delay, (SYNCBUS_LINE)trigger_line, false);
		
        // Mark the slot as used:
        slot_in_use[slot] = true;    
        
		// Update the cache:
    	VI16PRMeasureSamples->SetCache (instance, samples);
    	VI16PRMeasureDelay->SetCache (instance, delay);
    	VI16PRMeasureMode->SetCache (instance, *mditer);
    	VI16PRMeasureType->SetCache (instance, meas_type);
    }

	// Save these for the read:
    LastMeasureType = meas_type_enum;
	LastMeasureStarted = true;
}                                          

void VI16_PR_MEASURE_SETUP::StartMeasureDiff (const utl_IPinML& pins, 
										      const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure-diff task is isolated here for readability.                                          
{
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureTrigStatusStart->GetIndexer());
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter	smiter (st.Samples,  piter);
    utl_IRFloatM1DIter 		diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
	::VI_MEASURE_MODE 		trigger_mode; 	// legacy enum
	int						trigger_line;

	// Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

    for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
    	!piter.End(); piter++, rpiter++)
    {    
    	int  instance = indexer.GetPinInstance(*piter);
    	UINT channel  = (*piter).GetBoardChannel();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT ref_channel  = (*rpiter).GetBoardChannel();
    	UINT ref_slot     = (*rpiter).GetBoardSlot();
		
        // Check if both channels belong to the same slot:
        if (slot != ref_slot)
		{
           	UTL_ReportError (UTL_ERR_INVALID_PIN,
           		"The reference and measure channels must belong to the same slot.", 
               	*piter,          
               	"Measure channel slot",   FloatS(slot),
               	"Reference channel slot", FloatS(ref_slot),
           		__FILE__, __LINE__);
        	return;
        }                                    

   		// Check if there is a measurement for the slot already:
        if (slot_in_use[slot])
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Attempt to start more than one measurement per board", 
            	(*piter), UTL_VOID, __FILE__, __LINE__);
        	return;           
		}

		unsigned samples = *smiter;
        double 	 delay	 = *diter;

   		// Check if there is enough space in the FIFO:
        if (Ovi->GetSetupSampleCount(slot) + samples > VI16_MAX_SAMPLES)
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Insufficient measure memory (shared per board)", 
            	(*piter), 
                "Available memory", IntS(VI16_MAX_SAMPLES - Ovi->GetSetupSampleCount(slot)),
                "Requested samples", IntS(samples), 
                __FILE__, __LINE__);
        	return;           
		}

		// Update the measure range:
    	::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, *riter); 
       	double range = Ovi->MVRangeMaximum (range_enum); 
        Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);

		// Determine the trigger mode and line:
    	if (VI16PRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = VI16PRMeasureTrigSyncRefLineStart->GetCache(instance);
		} 
    	else if (VI16PRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_SYNC;
            trigger_line = VI16PRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

		// Start the measurement:
        Ovi->MeasureSetup (slot, channel, ref_channel, trigger_mode, samples, 
        	delay, (SYNCBUS_LINE)trigger_line, false);
			
        // Mark the slot as used:
        slot_in_use[slot] = true;    
        	
		// Update the cache:
       	VI16PRMeasureVRange->SetCache (instance, range);  
    	VI16PRMeasureSamples->SetCache (instance, samples);
    	VI16PRMeasureDelay->SetCache (instance, delay);
    	VI16PRMeasureMode->SetCache (instance, *mditer);
    	VI16PRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
    }

	// Save these for the read:
    LastMeasureType = VI_MODE_DIFFERENTIAL;
	LastMeasureStarted = true;
}                                          

void VI16_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, 
										        const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure task is isolated here for readability.                                          
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
        	
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));

    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;
	VI_CHANNEL_MODE 		meas_type_enum; // legacy enum
	::VI_MEASURE_MODE 		trigger_mode; 	// legacy enum
	int						trigger_line;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance = indexer.GetPinInstance(*piter);
    	UINT channel  = (*piter).GetBoardChannel();
    	UINT slot     = (*piter).GetBoardSlot();

   		// Check if there is a measurement for the slot already:
        if (slot_in_use[slot])
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Attempt to start more than one measurement per board", 
            	(*piter), UTL_VOID, __FILE__, __LINE__);
        	return;           
		}
		
        unsigned  samples = VI16PRMeasureSamples->GetCache (instance);
        double 	  delay	  = VI16PRMeasureDelay->GetCache (instance);

   		// Check if there is enough space in the FIFO:
        if (Ovi->GetSetupSampleCount(slot) + samples > VI16_MAX_SAMPLES)
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Insufficient measure memory (shared per board)", 
            	(*piter), 
                "Available memory", IntS(VI16_MAX_SAMPLES - Ovi->GetSetupSampleCount(slot)),
                "Requested samples", IntS(samples), 
                __FILE__, __LINE__);
        	return;           
		}

		// Update the measure range if it's MV. MI is updated by its
        // own task.
    	if (meas_type == VI_MEASURE_I) 
    	{
            // Legacy measure type:
       		meas_type_enum = VI_MODE_CURRENT;

    		::VI_RANGES range_enum = Ovi->GetCurrentRange (slot, 
            	VI16PRMeasureIRange->GetCache (instance)); 

			// Update the shadow:
        	Ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
    	}
    	else
        {       
    		::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot,
            	VI16PRMeasureVRange->GetCache (instance)); 
       
            // Legacy measure type:
       		meas_type_enum = VI_MODE_VOLTAGE;

			// Update the shadow:
        	Ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
    	}

		// Determine the trigger mode and line:
    	if (VI16PRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = VI16PRMeasureTrigSyncRefLineStart->GetCache(instance);
		} 
    	else if (VI16PRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_SYNC;
            trigger_line = VI16PRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

		// Start the measurement:
        Ovi->MeasureSetup (slot, channel, meas_type_enum, trigger_mode, samples,
        	delay, (SYNCBUS_LINE)trigger_line, false);
		
        // Mark the slot as armed:
        slot_in_use[slot] = true;    
            
		// Update the cache:
    	VI16PRMeasureMode->SetCache (instance, *mditer);
    	VI16PRMeasureType->SetCache (instance, meas_type);
    }

	// Save these for the read:
    LastMeasureType = meas_type_enum;
	LastMeasureStarted = true;
}                                          

void VI16_PR_MEASURE_SETUP::StartAtomicMeasureDiff (const utl_IPinML& pins, 
										            const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure-diff task is isolated here for readability.                                          
{
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
    utl_IREnumM1DIter mditer (st.MeasMode, piter);
	::VI_MEASURE_MODE trigger_mode;   // legacy enum
	int				  trigger_line;

	// Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

    for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
    	!piter.End(); piter++, rpiter++)
    {
    	int  instance = indexer.GetPinInstance(*piter);
    	UINT channel  = (*piter).GetBoardChannel();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT ref_channel  = (*rpiter).GetBoardChannel();
    	UINT ref_slot     = (*rpiter).GetBoardSlot();
		
        // Check if both channels belong to the same slot:
        if (slot != ref_slot)
		{
           	UTL_ReportError (UTL_ERR_INVALID_PIN,
           		"The reference and measure channels must belong to the same slot.", 
               	*piter,          
               	"Measure channel slot",   FloatS(slot),
               	"Reference channel slot", FloatS(ref_slot),
           		__FILE__, __LINE__);
        	return;
        }                                    

   		// Check if there is a measurement for the slot already:
        if (slot_in_use[slot])
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Attempt to start more than one measurement per board", 
            	(*piter), UTL_VOID, __FILE__, __LINE__);
        	return;           
		}

		unsigned  samples = VI16PRMeasureSamples->GetCache (instance);
        double 	  delay	  = VI16PRMeasureDelay->GetCache (instance);

   		// Check if there is enough space in the FIFO:
        if (Ovi->GetSetupSampleCount(slot) + samples > VI16_MAX_SAMPLES)
        {
       		UTL_ReportError (UTL_ERR_INVALID_PIN, 
        		"Insufficient measure memory (shared per board)", 
            	(*piter), 
                "Available memory", IntS(VI16_MAX_SAMPLES - Ovi->GetSetupSampleCount(slot)),
                "Requested samples", IntS(samples), 
                __FILE__, __LINE__);
        	return;           
		}

		// Update the measure range:
    	::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, 
            VI16PRMeasureVRange->GetCache (instance)); 
        Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);

		// Determine the trigger mode and line:
    	if (VI16PRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = VI16PRMeasureTrigSyncRefLineStart->GetCache(instance);
		} 
    	else if (VI16PRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON)
        {
        	trigger_mode = VI_SYNC;
            trigger_line = VI16PRMeasureTrigSyncRefLineStep->GetCache(instance);
		}
        else
        {
        	trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
		}

        Ovi->MeasureSetup (slot, channel, ref_channel, trigger_mode, samples, 
        	delay, (SYNCBUS_LINE)trigger_line, false);
		
        // Mark the slot as armed:
        slot_in_use[slot] = true;    
            
		// Update the cache:
    	VI16PRMeasureMode->SetCache (instance, *mditer);
    	VI16PRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
    }

	// Save these for the read:
    LastMeasureType = VI_MODE_DIFFERENTIAL;
	LastMeasureStarted = true;
}                                          

void VI16_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, 
								   const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureVRange->GetIndexer());
    switch(st.Task)
    {
    	case UTL_VI_MEASURE_VRANGE_TASK:
        {
        	// Convert the range ans save it in the cache:
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter riter (st.Range, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
        	{
            	int instance 	= indexer.GetPinInstance(*piter);
            	UINT slot 		= (*piter).GetBoardSlot();
            	double range 	= Ovi->MVRangeMaximum (
                	Ovi->GetMeasureVoltageRange (slot, (*riter))); 
                VI16PRMeasureVRange->SetCache (instance, range);
            }
        	break;
		}
    	case UTL_VI_MEASURE_IRANGE_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter riter (st.Range, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
                VI16_PR_FORCEV_SETUP::SetIRange (
                			  (*piter).GetBoardSlot(), 
                			  (*piter).GetBoardChannel(), 
                			  indexer.GetPinInstance(*piter), *riter);
        	break;
		}
    	case UTL_VI_MEASURE_SAMPLES_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRUnsignedM1DIter smiter (st.Samples, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
           		VI16PRMeasureSamples->SetCache(indexer.GetPinInstance(*piter), *smiter);
        	break;
		}
    	case UTL_VI_MEASURE_DELAY_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter diter (st.Delay, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
           		VI16PRMeasureDelay->SetCache(indexer.GetPinInstance(*piter), *diter);
        	break;
		}
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
        {
        	// Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_V);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType = VI_MODE_VOLTAGE;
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
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_V);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_SAMPLES);
            }    
            LastMeasureType = VI_MODE_VOLTAGE;
			LastMeasureStarted = false;
        	break;
    	}
    	case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        {
        	// Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_VDIFF);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType = VI_MODE_DIFFERENTIAL;
			LastMeasureStarted = false;
        	break;
    	}
    	case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
        {
        	// Just save the mode and the measure type. 
            // The ref pins are saved by the generic driver.
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_VDIFF);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_SAMPLES);
            }    
            LastMeasureType = VI_MODE_DIFFERENTIAL;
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
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_I);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_AVERAGE);
            }    
            LastMeasureType = VI_MODE_CURRENT;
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
           		VI16PRMeasureType->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_I);
           		VI16PRMeasureMode->SetCache(indexer.GetPinInstance(*piter), VI_MEASURE_SAMPLES);
            }    
            LastMeasureType = VI_MODE_CURRENT;
			LastMeasureStarted = false;
        	break;
    	}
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


class VI16_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    VI16_PR_MEASURE_INITIALIZE ():
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureVRange->GetIndexer());
        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)\
        {
            int instance = indexer.GetPinInstance(*piter);
            UINT channel = (*piter).GetBoardChannel();
            UINT slot = (*piter).GetBoardSlot();
            
			// Figure out the ranges based on the rails:
            double vmax, imax;
            if (get_extended_mode(instance) == EXTENDED_MODE_ON) 
            {
            	imax = VI16E_MAX_CURRENT;
                vmax = VI16B_MAX_VOLTAGE;
            }
            else
            {
            	imax = VI16_MAX_CURRENT;
                vmax = VI16_MAX_VOLTAGE;
            }
            
            // Update the measure range and the cache:
			VI16_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, imax);
            VI16PRMeasureVRange->SetCache  (instance, vmax);
            VI16PRMeasureSamples->SetCache (instance, 1);
            VI16PRMeasureDelay->SetCache   (instance, SAMPLE_PERIOD_MINIMUM);
            VI16PRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE);
        }
		VI16_PR_MEASURE_SETUP::LastMeasureStarted = false;
		VI16_PR_MEASURE_SETUP::LastMeasureType    = VI_MODE_VOLTAGE;
    }
};


class VI16_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
    VI16_PR_MEASURE_CLEAR (): 
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_CLEAR, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        // Use this array to skip the clearing of duplicate slots.
    	bool slot_cleared [OEM_TOTAL_SLOTS];
        bzero (slot_cleared, sizeof(slot_cleared));

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();
            if (!slot_cleared[slot])
            {
            	Ovi->ClearFifo(slot);   
                slot_cleared[slot] = true;
            }    
        }
    }
};


class VI16_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VI16_PR_READ_MEASURE_COUNT (): 
        UTL_PROPERTY_UNSIGNED_PM1D (
        	VI_PR_READ_MEASURE_COUNT, UTL_PROPERTY_WITHOUT_CACHE, 
            VI16_MAX_CHANNELS, 0)  {}

    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
    {
    	// The legacy function returns the same fifo count for all channels
        // of the board, i.e. the channel argument is ignored.
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++)
            *viter = Ovi->GetFIFOCount (
            	(*piter).GetBoardSlot(), (*piter).GetBoardChannel());
    }
};


class VI16_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D   
{
public:
    VI16_PR_READ_MEASURE_AVERAGE (): 
        UTL_PROPERTY_FLOAT_PM1D (
        	VI_PR_READ_MEASURE_AVERAGE, UTL_PROPERTY_READ_ONLY,
            VI16_MAX_CHANNELS, 0) {} 

    void Read 							(const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement 		(const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialSerial 		(const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialSerial 	(const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialParallel 	(const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialParallel	(const utl_IPinML& pins, FloatM1D& value);
} *VI16PRReadMeasureAverage;    

void VI16_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
// This function covers the following cases:
// 1. A parallel measurement has been started. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
	if (VI16_PR_MEASURE_SETUP::LastMeasureStarted)
    	ReadStartedMeasurement (pins, value);
    else if (VI16PRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if (VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL)
    		MeasureDifferentialSerial (pins, value);
        else    
    		MeasureNonDifferentialSerial (pins, value);
    }    
    else // parallel
    {
        if (VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL)
    		MeasureDifferentialParallel (pins, value);
        else    
    		MeasureNonDifferentialParallel (pins, value);
    }        
}

void VI16_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          

    double timeout = VI16PRTimeout->GetCache();

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int instance = indexer.GetPinInstance(*piter);
        UINT slot    = (*piter).GetBoardSlot();
        UINT channel = (*piter).GetBoardChannel();

        UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
		double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);
		// Wait for the measurement to finish. This will not work well
        // if the user makes a new measurement before the results of
        // the previous one have been read or cleared. It's a minor hole
        // and it's not worth the effort to plug it.
        STISTATUS status = Ovi->WaitForFifoCount (slot, samples, timeout);

		// Read the result:
        int fifo_count = Ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
        	Ovi->ReadMeasuredAverage (slot, read_count): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}

void VI16_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in serial mode
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = VI16PRTimeout->GetCache();

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
	{    
		int  instance = indexer.GetPinInstance(*piter);
		UINT channel  = (*piter).GetBoardChannel();
		UINT slot     = (*piter).GetBoardSlot();
		UINT ref_channel  = (*rpiter).GetBoardChannel();
		UINT ref_slot     = (*rpiter).GetBoardSlot();

    	// Check if both channels belong to the same slot:
    	if (slot != ref_slot)
		{
       		UTL_ReportError (UTL_ERR_INVALID_PIN,
       			"The reference and measure channels must belong to the same slot.", 
           		*piter,          
           		"Measure channel slot",   FloatS(slot),
           		"Reference channel slot", FloatS(ref_slot),
       			__FILE__, __LINE__);
    		return;
    	}                                    

		// Get settings:   
    	UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    	double delay		 = VI16PRMeasureDelay->GetCache(instance);
		double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);
		::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, 
        	VI16PRMeasureVRange->GetCache(instance)); 
    
    	// Start the measure:
    	Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
    	Ovi->MeasureSetup (slot, channel, ref_channel, 
        	VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

		// Wait for the measurement to finish:
        STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

		// Read the result:
        int fifo_count = Ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
        	Ovi->ReadMeasuredAverage (slot, read_count): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }    
}

void VI16_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in serial mode
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = VI16PRTimeout->GetCache();
    		
    for (piter = pins.Begin(); !piter.End(); piter++)
    {    
    	int  instance = indexer.GetPinInstance(*piter);
    	UINT channel  = (*piter).GetBoardChannel();
    	UINT slot     = (*piter).GetBoardSlot();
    
    	// Get settings:   
    	UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    	double delay		 = VI16PRMeasureDelay->GetCache(instance);
		double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);
    	::VI_RANGES range_enum = 
        	(VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
			Ovi->GetCurrentRange (slot, 
            	VI16PRMeasureIRange->GetCache (instance)): 
			Ovi->GetMeasureVoltageRange (slot,
        		VI16PRMeasureVRange->GetCache (instance)); 
    
    	// Start the measure:
    	Ovi->SetMeasure (slot, channel, VI16_PR_MEASURE_SETUP::LastMeasureType,
        	range_enum);
    	Ovi->MeasureSetup (slot, channel, 
        	VI16_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,  
            samples, delay, SYNCBUS_LINE_1, TRUE);

		// Wait for the measurement to finish:
        STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

		// Read the result:
        int fifo_count = Ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            	(fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
        	Ovi->ReadMeasuredAverage (slot, read_count): invalid_value;

        // Check for unlikely fallout because of bad HW:   
        if (result == INVALID_FLOAT) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}        

void VI16_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in parallel mode
{
	// Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
	int slot_count = UTL_VIPMSGroupChannels (pins, 
    	UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), slot_array, value, VI16PRMeasureSamples->GetIndexer());
     
    // Check if there are pairs of channels that belong to different slots:
    if (slot_count < 0)
	{
       	UTL_ReportError (UTL_ERR_INVALID_PIN,
       		"The reference and measure channels must belong to the same slot.", 
        	HWTypeVI16, UTL_VOID, __FILE__, __LINE__);
    	return;
    }                                    

	// Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = VI16PRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
		// Start the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;
				UINT ref_channel  	= channel_data_ptr->RefChannel;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    			double delay		 = VI16PRMeasureDelay->GetCache(instance);
				::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, 
        			VI16PRMeasureVRange->GetCache(instance)); 
    
    			// Start the measure:
    			Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
    			Ovi->MeasureSetup (slot, channel, ref_channel, 
        			VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
			}
		
        // Finish the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
				double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);

				// Wait for the measurement to finish:
        		STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

				// Read the result:
        		int fifo_count = Ovi->GetFIFOCount (slot, channel);
        		int read_count = (samples <= fifo_count) ? samples:
            					 (fifo_count > 0) ? fifo_count: 0;
        		double result = (status == STISTATUS_OK && read_count > 0) ? 
        			Ovi->ReadMeasuredAverage (slot, read_count): invalid_value;

        		// Check for unlikely fallout because of bad HW:   
        		if (result == INVALID_FLOAT) result = invalid_value;
        
        		// Save it in the destination and the cache for GDT:
        		*(channel_data_ptr->ResultPtr) = result;    
        		SetCache (instance, result);
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            	remaining_slot_count--; // This slot is done
    }    
}

void VI16_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in parallel mode
{
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
	int slot_count = UTL_VIPMSGroupChannels(pins, slot_array, value, VI16PRMeasureSamples->GetIndexer());
     
	// Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = VI16PRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
		// Start the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;
    
    			// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    			double delay		 = VI16PRMeasureDelay->GetCache(instance);
    			::VI_RANGES range_enum = 
        			(VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
					Ovi->GetCurrentRange (slot, 
            			VI16PRMeasureIRange->GetCache (instance)): 
					Ovi->GetMeasureVoltageRange (slot,
        				VI16PRMeasureVRange->GetCache (instance)); 
    
    			// Start the measure:
    			Ovi->SetMeasure (slot, channel, VI16_PR_MEASURE_SETUP::LastMeasureType,
        			range_enum);
    			Ovi->MeasureSetup (slot, channel,  
        			VI16_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,
            		samples, delay, SYNCBUS_LINE_1, TRUE);
			}
		
        // Finish the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
				double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);

				// Wait for the measurement to finish:
        		STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

				// Read the result:
        		int fifo_count = Ovi->GetFIFOCount (slot, channel);
        		int read_count = (samples <= fifo_count) ? samples:
            					 (fifo_count > 0) ? fifo_count: 0;
        		double result = (status == STISTATUS_OK && read_count > 0) ? 
        			Ovi->ReadMeasuredAverage (slot, read_count): invalid_value;

        		// Check for unlikely fallout because of bad HW:   
        		if (result == INVALID_FLOAT) result = invalid_value;
        
        		// Save it in the destination and the cache for GDT:
        		*(channel_data_ptr->ResultPtr) = result;    
        		SetCache (instance, result);
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            	remaining_slot_count--; // This slot is done
    }
}        



class VI16_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D   
{
public:
    VI16_PR_READ_MEASURE_SAMPLES (): 
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, UTL_PROPERTY_READ_ONLY) {} 

    void Read 							(const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasure 			(const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialSerial 		(const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialSerial 	(const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialParallel 	(const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialParallel	(const utl_IPinML& pins, FloatM2D& value);
};    

void VI16_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
// This function covers the following cases:
// 1. A parallel triggered measurement has been armed. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
	if (VI16_PR_MEASURE_SETUP::LastMeasureStarted)
    	ReadStartedMeasure (pins, value);
    else if (VI16PRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if (VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL)
    		MeasureDifferentialSerial (pins, value);
        else    
    		MeasureNonDifferentialSerial (pins, value);
    }    
    else // parallel
    {
        if (VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL)
    		MeasureDifferentialParallel (pins, value);
        else    
    		MeasureNonDifferentialParallel (pins, value);
    }        
}

void VI16_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);

    double timeout = VI16PRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int 	instance = indexer.GetPinInstance(*piter);
            UINT 	slot   	 = (*piter).GetBoardSlot();
            int 	channel  = (*piter).GetBoardChannel();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
			double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);

			// Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
            Ovi->WaitForFifoCount (slot, samples, timeout);
            
			// Read the result:
            int fifo_count = Ovi->GetFIFOCount (slot, channel);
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
            	Ovi->ReadMeasured (slot, dest, read_count);

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }
    }    
}

void VI16_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in serial mode
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = VI16PRTimeout->GetCache();

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Measure the channels for the current site:
		for (piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
			!piter.End(); piter++, rpiter++)
		{    
			int  	instance 	= indexer.GetPinInstance(*piter);
			UINT 	channel  	= (*piter).GetBoardChannel();
			UINT 	slot     	= (*piter).GetBoardSlot();
			UINT 	ref_channel = (*rpiter).GetBoardChannel();
			UINT 	ref_slot    = (*rpiter).GetBoardSlot();
            double	*dest    	= stptr + value_dim * (*piter).GetPinIndex();

        	// Check if both channels belong to the same slot:
        	if (slot != ref_slot)
			{
           		UTL_ReportError (UTL_ERR_INVALID_PIN,
           			"The reference and measure channels must belong to the same slot.", 
               		*piter,          
               		"Measure channel slot",   FloatS(slot),
               		"Reference channel slot", FloatS(ref_slot),
           			__FILE__, __LINE__);
        		return;
        	}                                    

			// Get settings:   
        	UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
        	double delay		 = VI16PRMeasureDelay->GetCache(instance);
			double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);
			::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, 
            	VI16PRMeasureVRange->GetCache(instance)); 
        
        	// Start the measure:
        	Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
        	Ovi->MeasureSetup (slot, channel, ref_channel, 
            	VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);

			// Wait for the measurement to finish:
            STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

			// Read the result:
            int fifo_count = Ovi->GetFIFOCount (slot, channel);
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
            	Ovi->ReadMeasured (slot, dest, read_count);

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }    
    }    
}   

void VI16_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in serial mode
{
    UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = VI16PRTimeout->GetCache();
    		
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {    
        	int  	instance = indexer.GetPinInstance(*piter);
        	UINT 	channel  = (*piter).GetBoardChannel();
        	UINT 	slot     = (*piter).GetBoardSlot();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();
        
        	// Get settings:   
        	UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
        	double delay		 = VI16PRMeasureDelay->GetCache(instance);
			double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);
        	::VI_RANGES range_enum = 
            	(VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
				Ovi->GetCurrentRange (slot, 
                	VI16PRMeasureIRange->GetCache (instance)): 
				Ovi->GetMeasureVoltageRange (slot,
            		VI16PRMeasureVRange->GetCache (instance)); 
        
        	// Start the measure:
        	Ovi->SetMeasure (slot, channel, VI16_PR_MEASURE_SETUP::LastMeasureType,
            	range_enum);
        	Ovi->MeasureSetup (slot, channel, 
            	VI16_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,  
                samples, delay, SYNCBUS_LINE_1, TRUE);

			// Wait for the measurement to finish:
            STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

			// Read the result:
            int fifo_count = Ovi->GetFIFOCount (slot, channel);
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
            	Ovi->ReadMeasured (slot, dest, read_count);

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }
    }    
}        

void VI16_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in parallel mode
{
    int value_dim = value.GetSize(1);

	// Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
	int slot_count = UTL_VIPMSGroupChannels (pins, 
    	UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), slot_array, value, VI16PRMeasureSamples->GetIndexer());
     
    // Check if there are pairs of channels that belong to different slots:
    if (slot_count < 0)
	{
       	UTL_ReportError (UTL_ERR_INVALID_PIN,
       		"The reference and measure channels must belong to the same slot.", 
        	HWTypeVI16, UTL_VOID, __FILE__, __LINE__);
    	return;
    }                                    

	// Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = VI16PRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
		// Start the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;
				UINT ref_channel  	= channel_data_ptr->RefChannel;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    			double delay		 = VI16PRMeasureDelay->GetCache(instance);
				::VI_RANGES range_enum = Ovi->GetMeasureVoltageRange (slot, 
        			VI16PRMeasureVRange->GetCache(instance)); 
    
    			// Start the measure:
    			Ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
    			Ovi->MeasureSetup (slot, channel, ref_channel, 
        			VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
			}
		
        // Finish the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  	instance 	= channel_data_ptr->Instance;
				UINT 	channel  	= channel_data_ptr->Channel;
				UINT 	slot     	= slot_array[slot_index]->Slot;
				double	*dest		= channel_data_ptr->ResultPtr;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
				double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);

				// Wait for the measurement to finish:
        		STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

				// Read the result:
                int fifo_count = Ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                	(fifo_count > 0) ? fifo_count: 0;
                if (read_count > value_dim)
                {
                	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                    	"The array size is insufficient to store the collected samples.", 
                        HWTypeVI16,          
                        "Array size", 			FloatS(value_dim),
                        "Collected samples", 	FloatS(read_count),
                       	__FILE__, __LINE__);
                    return;
                }    
				if (read_count > 0)
                	Ovi->ReadMeasured (slot, dest, read_count);

				// Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while (ptr < endptr) 
                	*ptr++ = invalid_value;
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            	remaining_slot_count--; // This slot is done
    }    
}

void VI16_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in parallel mode
{
    int value_dim = value.GetSize(1);

	// Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
	int slot_count = UTL_VIPMSGroupChannels (pins, slot_array, value, VI16PRMeasureSamples->GetIndexer());
     
	// Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = VI16PRTimeout->GetCache();
    for (group_index = 0; remaining_slot_count > 0; group_index++)
    {
		// Start the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  instance 		= channel_data_ptr->Instance;
				UINT channel  		= channel_data_ptr->Channel;
				UINT slot     		= slot_array[slot_index]->Slot;
    
    			// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
    			double delay		 = VI16PRMeasureDelay->GetCache(instance);
    			::VI_RANGES range_enum = 
        			(VI16_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
					Ovi->GetCurrentRange (slot, 
            			VI16PRMeasureIRange->GetCache (instance)): 
					Ovi->GetMeasureVoltageRange (slot,
        				VI16PRMeasureVRange->GetCache (instance)); 
    
    			// Start the measure:
    			Ovi->SetMeasure (slot, channel, VI16_PR_MEASURE_SETUP::LastMeasureType,
        			range_enum);
    			Ovi->MeasureSetup (slot, channel,  
        			VI16_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,
            		samples, delay, SYNCBUS_LINE_1, TRUE);
			}
		
        // Finish the measurements for the current group on the participating slots:
    	for (slot_index = 0; slot_index < slot_count; slot_index++)
        	if (group_index < slot_array[slot_index]->SerialChannelsCount)
            {
            	UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                	&(slot_array[slot_index]->SerialChannels[group_index]);
				int  	instance 	= channel_data_ptr->Instance;
				UINT 	channel  	= channel_data_ptr->Channel;
				UINT 	slot     	= slot_array[slot_index]->Slot;
				double	*dest		= channel_data_ptr->ResultPtr;

				// Get settings:   
    			UINT   samples 		 = VI16PRMeasureSamples->GetCache(instance);
				double invalid_value = VI16PRInvalidMeasureValue->GetCache (instance);

				// Wait for the measurement to finish:
        		STISTATUS status = Ovi->WaitForMeasure (slot, timeout);

				// Read the result:
                int fifo_count = Ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                	(fifo_count > 0) ? fifo_count: 0;
                if (read_count > value_dim)
                {
                	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                    	"The array size is insufficient to store the collected samples.", 
                        HWTypeVI16,          
                        "Array size", 			FloatS(value_dim),
                        "Collected samples", 	FloatS(read_count),
                       	__FILE__, __LINE__);
                    return;
                }    
				if (read_count > 0)
                	Ovi->ReadMeasured (slot, dest, read_count);

				// Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while (ptr < endptr) 
                	*ptr++ = invalid_value;
            }
            else if (group_index == slot_array[slot_index]->SerialChannelsCount)
            	remaining_slot_count--; // This slot is done
    }
}        


class VI16_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    VI16_PR_WAIT (): 
    	UTL_PROPERTY_BOOL_PM1D (
        	VI_PR_WAIT, UTL_PROPERTY_WITHOUT_CACHE, VI16_MAX_CHANNELS, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value) 
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
        // We will be getting the slot status here:
        int slot_status [OEM_TOTAL_SLOTS];
        for (int i = 0; i < OEM_TOTAL_SLOTS; i++)
        	slot_status[i] = -1; // means not waited yet

        double timeout = VI16PRTimeout->GetCache();   

        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot       = (*piter).GetBoardSlot();
            int  instance   = indexer.GetPinInstance(*piter);
            UINT samples    = VI16PRMeasureSamples->GetCache(instance);

            if (slot_status [slot] < 0)
                slot_status[slot] = Ovi->WaitForFifoCount (slot, samples, timeout);
           
            *viter = (slot_status[slot] == STISTATUS_ERROR);
        }
    }
};


////////////////////////////////////////////////////////////////////////////////
// Initialize
class VI16_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    VI16_PR_INITIALIZE (): 
    	UTL_PROPERTY_INT_PINML (VI_PR_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}


    void Write (const utl_IPinML& pins, const int& value) 
    // Note that this will initialize slots, i.e. unwanted channels may
    // be initialized, but that's not a big deal. What's more important
    // is to get the cache of those channels to match.
    {
    	UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRMeasureSamples->GetIndexer());
    	UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(VI16PRLSConnectMode->GetIndexer());
    	bool slot_initialized [OEM_TOTAL_SLOTS];
    	bzero (slot_initialized, sizeof(slot_initialized));

#if 0
		printf( "\t ####### VI16_PR_INITIALIZE::Write()\n" );
#endif

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();

#if 0
			printf( "\t\t Resource %5d : instance %5d :: slot %4d  channel %4d : hwtype %4d\n",
					(*piter).GetResource(), 
					indexer.GetPinInstance(*piter),
					(*piter).GetBoardSlot(), 
					(*piter).GetBoardChannel(),
					(*piter).GetHardwareType());
#endif

        	if (!slot_initialized[slot])
            { 
            	// Initialize the HW:
                Ovi->BoardInit (slot);
                slot_initialized[slot] = true;
                
                // Update the cache for all channels of the slot:
                int instance = indexer.GetPinInstance(*piter);
                int instanceBoard = indexerBoard.GetPinInstance(*piter);
                VI16PRLSConnectMode->SetCache(instanceBoard, VI_MODE_REMOTE);
        		int last_instance = (instance | 0xf);
                for (int i = (instance & 0xfff0); i <= last_instance; i++)
				{
                    VI16PRSwitchMode->SetCache (i, VI_SWITCH_AUTO);
                    VI16PRConnectPath->SetCache (i, UTL::VI_DISCONNECTED);
                    VI16PRHSConnectMode->SetCache (i, VI_MODE_LOCAL);
                    VI16PRGateState->SetCache (i, VI_GATE_OFF_LOZ);

                    VI16PRMeasureTrigStatusStart->SetCache (i, CONNECT_OFF);
                    VI16PRMeasureTrigStatusStep->SetCache (i, CONNECT_OFF);
                    VI16PRMeasureTrigSyncRefStart->SetCache (i, "");
                    VI16PRMeasureTrigSyncRefStep->SetCache (i, "");
                    VI16PRMeasureTrigSyncRefLineStart->SetCache (i, -1);
                    VI16PRMeasureTrigSyncRefLineStep->SetCache (i, -1);

                    VI16PRVRailMax->SetCache (i, VI16_MAX_VOLTAGE ); 

                    VI16PRVForce->SetCache (i, 0.0);
                    VI16PRVForceRange->SetCache (i, VI16_INIT_VRANGE);
                    VI16PRMeasureVRange->SetCache (i, VI16_INIT_VRANGE);
                    VI16PRVClampMin->SetCache (i, VI16_INIT_VCLAMP_MIN);
                    VI16PRVClampMax->SetCache (i, VI16_INIT_VCLAMP_MAX);
					VI16PRForceType->SetCache (i, VI_FORCE_V);

                    VI16PRIForce->SetCache (i, VI16_INIT_IRANGE);
                    VI16PRIForceRange->SetCache (i, VI16_INIT_IRANGE);
                    VI16PRMeasureIRange->SetCache (i, VI16_INIT_IRANGE);
                    VI16PRIClampMin->SetCache (i, VI16_INIT_ICLAMP_MIN); 
                    VI16PRIClampMax->SetCache (i, VI16_INIT_ICLAMP_MAX);  

                    VI16PRMeasureSamples->SetCache (i, 1);
                    VI16PRMeasureDelay->SetCache (i, SAMPLE_PERIOD_MINIMUM);
                    VI16PRInvalidMeasureValue->SetCache (i, UTL_FAIL_VALUE);
                    VI16PRMeasureType->SetCache (i, VI_MEASURE_UNDEFINED); 
                    VI16PRMeasureMode->SetCache (i, VI_MEASURE_AVERAGE);
                    VI16PRReadMeasureAverage->SetCache (i, 0);
                    
                    VI16PRCompensationVType->SetCache (i, VI_COMP_MIN_OVERSHOOT);
                    VI16PRCompensationVCLoad->SetCache (i, 0);
                }
            }    
        }   
		VI16_PR_MEASURE_SETUP::LastMeasureStarted = false;
		VI16_PR_MEASURE_SETUP::LastMeasureType    = VI_MODE_VOLTAGE;
    }
};

enum VI16_ABUS_CONNECTION_ID
{
	VI16_ABUS_CONNECTION_ABUS_LOCAL,
	VI16_ABUS_CONNECTION_ABUS_REMOTE,
	VI16_ABUS_CONNECTION_ABUS_VM,
	VI16_ABUS_CONNECTION_CALBUS_LOCAL_HF,
	VI16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF
};

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
class VI16_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VI16_PR_ABUS_CONNECT_QUERY ():
        UTL_PROPERTY_STRUCT_PINML(VI_PR_ABUS_CONNECT_QUERY, 
        	UTL_PROPERTY_READ_ONLY) {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
        UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

		// Validate the path. We will do the validation here since this is a
        // Read property and the Validate method is not called. 
    	if (query.Path != SYS_PATH_INSTRUMENT)
    	{
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",  
                        *(VIPropMan->GetCurrentPins()), NO_SITES, 
                        "Path", query.Path, __FILE__, __LINE__); 
			return;
    	}
	    
		// The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
        	UINT 	slot   	 = (*piter).GetBoardSlot();
        	int 	channel  = (*piter).GetBoardChannel();
        	int  	pin_index = (*piter).GetPinIndex();
		    SITE 	site = (*piter).GetSite();

            // Since Abus - Abus is preferred.  Abus connections listed first.
            if ((channel == 1) || (channel == 2))
            	switch (query.Mode)
            	{
                	case SYS_VI_MODE_LOCAL:
                    	query.ConnectionNum[site][pin_index] = 3;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_1: UTL_ABUS_3;
                        query.ConnectionID[site][pin_index][0] 		= VI16_ABUS_CONNECTION_ABUS_LOCAL;
                        query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pin_index][1] 		= VI16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pin_index][2] 	= UTL_CALBUS_HF;
                        query.ConnectionID[site][pin_index][2] 		= VI16_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        break;
                	case SYS_VI_MODE_REMOTE:
                    	query.ConnectionNum[site][pin_index] = 1;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
                        query.ConnectionID[site][pin_index][0] 		= VI16_ABUS_CONNECTION_ABUS_REMOTE;
                        break;
                	case SYS_VI_MODE_VM:
                    	query.ConnectionNum[site][pin_index] = 1;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_2: UTL_ABUS_4;
                        query.ConnectionID[site][pin_index][0] 		= VI16_ABUS_CONNECTION_ABUS_VM;
                        break;
                    default:
        				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        	"Invalid connect mode specified",  
                    		*(VIPropMan->GetCurrentPins()), NO_SITES, 
                    		"Mode", query.Mode, __FILE__, __LINE__); 
                }        
            // Channels other than 1 or 2 can only use cal bus and support only local
            else  
            	switch (query.Mode)
            	{
                	case SYS_VI_MODE_LOCAL:
                    	query.ConnectionNum[site][pin_index] = 2;
                        query.ConnectionPoints[site][pin_index][0] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pin_index][0] 		= VI16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF;
                        query.ConnectionID[site][pin_index][1] 		= VI16_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        break;
                    default:
        				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        	"Invalid connect mode specified",  
                    		*(VIPropMan->GetCurrentPins()), NO_SITES, 
                    		"Mode", query.Mode, __FILE__, __LINE__); 
                }        
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
class VI16_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VI16_PR_ABUS_CONNECT_SETUP ():
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,
       		(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + 
            UTL_PROPERTY_WITHOUT_VALIDATE)) {}

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        UTL_PROPERTY_PINBASE_INDEXER const &indexer(VI16PRSwitchMode->GetIndexer());
    		UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(VI16PRLSConnectMode->GetIndexer());
        UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

   		double settling_time = 0;
    	int num_pins = pins.GetNumPins();
        switch (setup.Task)
        {
        	case UTL_ABUS_CONNECT_TASK:
            {
        		utl_IPinMLIter  		piter;
        		utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
        		for (piter = pins.Begin(); !piter.End(); piter++)
        		{
                    int		instance = indexer.GetPinInstance(*piter);
                    UINT 	slot   	 = (*piter).GetBoardSlot();
                    int 	channel	 = (*piter).GetBoardChannel();
                    
	                // Convert the switch mode:    
                    ::VI_SWITCH_MODE	legacy_switch_mode;
                    UTL::VI_SWITCH_MODE switch_mode =
                    	VI16PRSwitchMode->GetCache(instance);
                    if (switch_mode == VI_SWITCH_HOT)
                    	legacy_switch_mode = VI_HOT_SWITCH;
                    else    
                    	legacy_switch_mode = VI_GATE_SWITCH;
                    
                    // Call the legacy to connect and update the cache:
                    switch (*iditer)
                    {
                    	case VI16_ABUS_CONNECTION_ABUS_LOCAL:
                        	Ovi->ConnectAnalog (slot, channel, VI_LOCAL, legacy_switch_mode);
                  			VI16PRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                            break;
                    	case VI16_ABUS_CONNECTION_ABUS_REMOTE:
                        	Ovi->ConnectAnalog (slot, channel, VI_REMOTE, legacy_switch_mode);
                  			VI16PRHSConnectMode->SetCache (instance, VI_MODE_REMOTE);
                            break;
                    	case VI16_ABUS_CONNECTION_ABUS_VM:
                        	Ovi->ConnectAnalog (slot, channel, VI_VM, legacy_switch_mode);
                  			VI16PRHSConnectMode->SetCache (instance, VI_MODE_VM);
                            break;
                    	case VI16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                        {
                        	// Switch DZ to local and connect to CALLF path:
                    		Ovi->ConnectLocalGroundSense (slot, OVI_RELAY_CLOSE); 
                        
                    		VI16PRLSConnectMode->SetCache(indexerBoard.GetPinInstance(*piter), VI_MODE_LOCAL);

                    		// Accumulate the settling time:
                    		get_connect_settling_time ((*piter).GetHardwareType(),
                    			VI16_CONNECTION_FORCE_SENSE, CONNECT_ON, settling_time);                    							
                            
                            // Connect to CAL HF path:
                        	Ovi->SetRelays (slot, channel, OVI_RELAY_CLOSE,
                            	OVI_RELAY_CALIBRATION);
                  			VI16PRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                            break;
                        }    
                    	case VI16_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                        	Ovi->SetRelays (slot, channel, OVI_RELAY_CLOSE,
                            	OVI_RELAY_CALIBRATION);
                  			VI16PRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                            break;
                    }
					
                    // Update more cache:
                    VI16PRConnectPath->SetCache (instance, VI_TO_ABUS);

                    // Accumulate the settling time:
                    get_connect_settling_time ((*piter).GetHardwareType(),
                    							VI16_CONNECTION_ABUS,
                                                CONNECT_ON, settling_time);                    							
                }   
                break;    
        	}
        	case UTL_ABUS_DISCONNECT_TASK:
            {
            	// Call the disconnect property:
    			VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
    			VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
    			VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                	UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, 
                    pathM1D, modeM1D, UTL_VOID));

				// Disconnectr from cal bus and switch the DZ if necessary:
        		utl_IPinMLIter 			piter;
        		utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
        		for (piter = pins.Begin(); !piter.End(); piter++)
                {
                    UINT 	slot   	 = (*piter).GetBoardSlot();
                    int 	channel	 = (*piter).GetBoardChannel();

                    switch (*iditer)
                    {
                    	case VI16_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                        {
                        	// Switch DZ to remote:
                    		Ovi->ConnectLocalGroundSense (slot, OVI_RELAY_OPEN); 
                        
                    		VI16PRLSConnectMode->SetCache(indexerBoard.GetPinInstance(*piter), VI_MODE_REMOTE); 

                    		// Accumulate the settling time:
                    		get_connect_settling_time ((*piter).GetHardwareType(),
                    			VI16_CONNECTION_FORCE_SENSE, CONNECT_OFF, settling_time);                    							
                            
                            // Disconnect the CAL HF path. The HSmode and path cache were
                            // updated by the disconnect property above.
                        	Ovi->SetRelays (slot, channel, OVI_RELAY_OPEN,
                            	OVI_RELAY_CALIBRATION);

		                    // Accumulate the settling time:
        		            get_connect_settling_time ((*piter).GetHardwareType(),
                		    							VI16_CONNECTION_ABUS,
                        		                        CONNECT_OFF, settling_time);                    							
                            break;
                        }    
                    	case VI16_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                        	// Disconnect for CAL HF. The HSmode and path cache were
                            // updated by the disconnect property above.
                        	Ovi->SetRelays (slot, channel, OVI_RELAY_OPEN,
                            	OVI_RELAY_CALIBRATION);

		                    // Accumulate the settling time:
        		            get_connect_settling_time ((*piter).GetHardwareType(),
                		    							VI16_CONNECTION_ABUS,
                        		                        CONNECT_OFF, settling_time);                    							
                            break;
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
    		DelayMan->QueueSystemDelay (settling_time * 1e-6); //us -> s
    }
};


////////////////////////////////////////////////////////////////////////////////
// Non-property stuff

// Constructor:
VI16_DRIVER::VI16_DRIVER (void):
	UTL_DRIVER ("vi16", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
	// Register the HW types:
	HWTypeVI16	= RegisterHardwareType(UTL_HWTYPE_VI16);
	HWTypeVI16B	= RegisterHardwareType(UTL_HWTYPE_VI16B);
}

VI16_DRIVER::~VI16_DRIVER()
{
  if (&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer() != indexer) {
    delete indexer;
    indexer = &UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer();
  }
  if (&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer() != indexerBoard) {
    delete indexerBoard;
    indexerBoard = &UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer();
  }
}

// Board IDs:
static	bool	Vi16Installed 	= false;
static	bool	Vi16BInstalled 	= false;
void VI16_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  for (int idx = 0; idx < crate_board_info.size(); idx++) 
	{
        if (strcmp((const char *)(crate_board_info[idx].brd_name), "HEX_VIB") == 0) 
		{
            OkayToUnload   = false;
			Vi16BInstalled = true;
        }
        if (strcmp((const char *)(crate_board_info[idx].brd_name), "HEX_VI") == 0) 
		{
            OkayToUnload  = false;
			Vi16Installed = true;
        }
		if ( Vi16BInstalled && Vi16Installed )
		{
			break;				//	both flavors have already been found
		}
	}
}

// Driver initialization:
void VI16_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
    {
        vector<std::string> vi16Prefixes;
        vi16Prefixes.push_back("VI");

        // Register the resource descriptors:
        if (Vi16Installed) {
            UTL_RESOURCE_DESCRIPTOR *VI16ResDes = new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_VI16,  16, 1, 1, EVc_AnalogPin, PINTYPE_VI_PIN);
            if ( VI16ResDes == NULL )
            {
        	printf ( "Insufficient memory for VI16ResDes\n" );
            }
            UTL_RESOURCE_BOARD_INFO boardInfoVI16;
            boardInfoVI16.HardwareType  = HWTypeVI16;
            boardInfoVI16.BoardName     = "HEX_VI";
            boardInfoVI16.PartNumber    = "974-0230";
            boardInfoVI16.Revision      = "";
            boardInfoVI16.MinVariation  = 0;
            boardInfoVI16.MaxVariation  = 255;

 	    if ( VI16ResDes != NULL )
            {
            	VI16ResDes->AddHardwareType(HWTypeVI16, boardInfoVI16);
            	VI16ResDes->SetPrefixes(vi16Prefixes);
	    }
            RegisterResource(VI16ResDes);
        }

        if (Vi16BInstalled) {
            UTL_RESOURCE_DESCRIPTOR *VI16BResDes = new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_VI16B, 16, 1, 1, EVc_AnalogPin, PINTYPE_VI_PIN);
            if ( VI16BResDes == NULL )
            {
        	printf ( "Insufficient memory for VI16BResDes\n" );
            }
            UTL_RESOURCE_BOARD_INFO boardInfoVI16B;
            boardInfoVI16B.HardwareType  = HWTypeVI16B;
            boardInfoVI16B.BoardName     = "HEX_VIB";
            boardInfoVI16B.PartNumber    = "974-1025";
            boardInfoVI16B.Revision      = "";
            boardInfoVI16B.MinVariation  = 0;
            boardInfoVI16B.MaxVariation  = 255;
            if ( VI16BResDes != NULL )
            {
            	VI16BResDes->AddHardwareType(HWTypeVI16B, boardInfoVI16B);
            	VI16BResDes->SetPrefixes(vi16Prefixes);
            }  
	    RegisterResource(VI16BResDes);
            
        }
    }

    Core::Resource rsrcsVi16(UTL_HWTYPE_VI16);
    Core::Resource rsrcsVi16b(UTL_HWTYPE_VI16B);
    indexer = new VI16PinIndexer(rsrcsVi16.getInstrTypeInfo(), rsrcsVi16b.getInstrTypeInfo());
    indexerBoard = new VI16PinIndexer(rsrcsVi16.getInstrTypeInfo(), rsrcsVi16b.getInstrTypeInfo(), 1);

    // Register properties:
    RegisterProperty (VI16PRConfigV 	= new VI16_PR_CONFIG_V()); 
    RegisterProperty (VI16PRConfigI 	= new VI16_PR_CONFIG_I(VI_PR_CONFIG_I, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI16_MAX_CURRENT, *indexer)); 
    RegisterProperty (VI16PRConfigMode 	= new UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_CONFIG_CONTINUOUS, *indexer, {VI_CONFIG_CONTINUOUS, VI_CONFIG_PULSED})); 
    RegisterProperty (new VI16_PR_CONFIG_SETUP()); 

    RegisterProperty (VI16PRSwitchMode 		= new UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>(VI_PR_SWITCH_MODE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_SWITCH_AUTO, *indexer, {VI_SWITCH_AUTO, VI_SWITCH_HOT})); 
    RegisterProperty (VI16PRConnectPath 	= new UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, UTL::VI_DISCONNECTED, *indexer, {UTL::VI_DISCONNECTED, VI_TO_DUT})); 
    RegisterProperty (VI16PRHSConnectMode	= new UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_MODE_LOCAL, *indexer, {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM})); 
    RegisterProperty (VI16PRLSConnectMode	= new UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_MODE_REMOTE, *indexerBoard, {VI_MODE_REMOTE, VI_MODE_LOCAL})); 
    RegisterProperty (VI16PRGateState 		= new VI16_PR_GATE_STATE(VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, VI16_MAX_CHANNELS, VI_GATE_OFF_LOZ, *indexer, {VI_GATE_OFF_LOZ, VI_GATE_ON})); 
    RegisterProperty (new VI16_PR_CONNECT_SETUP()); 

    RegisterProperty (VI16PRMeasureTrigStatusStart  	= new UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, CONNECT_OFF, *indexer, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty (VI16PRMeasureTrigStatusStep   	= new UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(VI_PR_MEASURE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, CONNECT_OFF, *indexer, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty (VI16PRMeasureTrigSyncRefStart 	= new UTL_PROPERTY_STRING_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, "", *indexer));
    RegisterProperty (VI16PRMeasureTrigSyncRefStep  	= new UTL_PROPERTY_STRING_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, "", *indexer));
    RegisterProperty (VI16PRMeasureTrigSyncRefLineStart = new UTL_PROPERTY_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, -1, *indexer));
    RegisterProperty (VI16PRMeasureTrigSyncRefLineStep  = new UTL_PROPERTY_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, -1, *indexer));
    RegisterProperty (new VI16_PR_TRIGGER_CONNECT());

    RegisterProperty (VI16PRVRailMin  = new VI16_PR_VRAIL_MIN());
    RegisterProperty (VI16PRVRailMax  = new VI16_PR_VRAIL_MAX(VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_MAX_VOLTAGE, *indexer));
    RegisterProperty (new VI16_PR_RAILSV_SETUP());

    RegisterProperty (VI16PRVForce 			= new VI16_PR_VFORCE(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), VI16_MAX_CHANNELS, 0, *indexer));
    
    RegisterProperty (VI16PRVForceRange 	= new VI16_PR_VRANGE(VI_PR_VFORCE_RANGE, 	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_VRANGE, *indexer));
    RegisterProperty (VI16PRMeasureVRange 	= new VI16_PR_VRANGE(VI_PR_MEASURE_VRANGE, 	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_VRANGE, *indexer));
    RegisterProperty (VI16PRVClampMin 		= new VI16_PR_VCLAMP(VI_PR_VCLAMP_MIN, 		static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_VCLAMP_MIN, *indexer));
    RegisterProperty (VI16PRVClampMax 		= new VI16_PR_VCLAMP(VI_PR_VCLAMP_MAX, 		static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_VCLAMP_MAX, *indexer));

    RegisterProperty (VI16PRIForce 			= new VI16_PR_IFORCE(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), VI16_MAX_CHANNELS, VI16_INIT_IRANGE, *indexer));
    
    RegisterProperty (VI16PRIForceRange 	= new VI16_PR_IRANGE(VI_PR_IFORCE_RANGE, 	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_IRANGE, *indexer));
    RegisterProperty (VI16PRMeasureIRange 	= new VI16_PR_IRANGE(VI_PR_MEASURE_IRANGE, 	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_IRANGE, *indexer));
    RegisterProperty (VI16PRIClampMin 		= new VI16_PR_ICLAMP_MIN(VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_ICLAMP_MIN, *indexer));
    RegisterProperty (VI16PRIClampMax 		= new VI16_PR_ICLAMP_MAX(VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), VI16_MAX_CHANNELS, VI16_INIT_ICLAMP_MAX, *indexer));
    RegisterProperty (VI16PRForceType 		= new UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_FORCE_V, *indexer, {VI_FORCE_V, VI_FORCE_I}));

    RegisterProperty (new VI16_PR_FORCEV_SETUP());
    RegisterProperty (new VI16_PR_FORCEI_SETUP());

    RegisterProperty (VI16PRInvalidMeasureValue	= new UTL_PROPERTY_FLOAT_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), VI16_MAX_CHANNELS, UTL_FAIL_VALUE, *indexer));
    RegisterProperty (VI16PRMeasureType     	= new UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>(VI_PR_MEASURE_TYPE,UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_MEASURE_UNDEFINED, *indexer, {VI_MEASURE_I, VI_MEASURE_V, VI_MEASURE_VDIFF}));
    RegisterProperty (VI16PRMeasureMode     	= new UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>(VI_PR_MEASURE_MODE,UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_MEASURE_AVERAGE, *indexer, {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES}));
    RegisterProperty (VI16PRMeasureSamples  	= new VI16_PR_MEASURE_SAMPLES(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, 1, *indexer));
    RegisterProperty (VI16PRMeasureDelay    	= new VI16_PR_MEASURE_DELAY(VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, SAMPLE_PERIOD_MINIMUM, *indexer));
    RegisterProperty (new UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>(VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_FILTER_BYPASS, *indexer));
    RegisterProperty (new UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), 0, 100e3, *indexer));
    RegisterProperty (VI16PRMeasureMethod   	= new VI16_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL, {MEASURE_PARALLEL, MEASURE_SERIAL}));
    RegisterProperty (new VI16_PR_MEASURE_SETUP ());
    RegisterProperty (new VI16_PR_MEASURE_INITIALIZE ());
    RegisterProperty (new VI16_PR_MEASURE_CLEAR ());
    RegisterProperty (new VI16_PR_READ_MEASURE_COUNT ());  
    RegisterProperty (VI16PRReadMeasureAverage = new VI16_PR_READ_MEASURE_AVERAGE ());  
    RegisterProperty (new VI16_PR_READ_MEASURE_SAMPLES ());  

    RegisterProperty (VI16PRCompensationVType	= new UTL_PROPERTY_ENUM_PM1D<VI_COMPENSATION_TYPE>(VI_PR_COMPENSATIONV_TYPE, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, VI_COMP_MIN_OVERSHOOT, *indexer, {VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME}));
    RegisterProperty (VI16PRCompensationVCLoad 	= new VI16_PR_COMPENSATIONV_CLOAD(VI_PR_COMPENSATIONV_CLOAD, UTL_PROPERTY_CACHE_ONLY, VI16_MAX_CHANNELS, 0.0, *indexer));
    RegisterProperty (new VI16_PR_BANDWIDTHV_SETUP ()); 
    RegisterProperty (new VI16_PR_DEFAULT_BANDWIDTH ()); 

    RegisterProperty (VI16PRTimeout = new VI16_PR_TIMEOUT()); 
    RegisterProperty (new VI16_PR_WAIT());
  	RegisterProperty (new VI16_PR_WAIT_FOR_CHARGE());
    RegisterProperty (new VI16_PR_DUTY_CYCLE_CREDIT());
    RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_ACCURACY_HIGH, *indexer, {VI_ACCURACY_HIGH, VI_ACCURACY_LOW}));
    RegisterProperty (new VI16_PR_ALARM_STATUS());  
    RegisterProperty (new VI16_PR_INITIALIZE());
    
    RegisterProperty (new VI16_PR_ABUS_CONNECT_QUERY());
    RegisterProperty (new VI16_PR_ABUS_CONNECT_SETUP());

    // Levels object support. The HWType argument shouldn't matter anymore.
    RegisterProperty (new VI_LEVELS_INTERPRETER 	(this, HWTypeVI16));
    RegisterProperty (new VI_MCL_EXECUTIVE 			(this, HWTypeVI16));
  	RegisterProperty (new VI_PIN_TYPE_INTERPRETER   (this, HWTypeVI16B));

	// Get managers:
    VIPropMan 	= GetPropertyManager();
	DelayMan	= GetDelayManager();

	// Get the legacy driver:
    Ovi = (StiVi*)GetIDriverPointer (TH_SLOT_OVI);

	// Register the GDTs:
    RegisterGDTInstrument (new VI16_GDT_Instrument(HWTypeVI16));
    RegisterGDTInstrument (new VI16_GDT_Instrument(HWTypeVI16B));
}

// Events processing:
void VI16_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
    	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
    	case UTL_DRIVER_EVENT_POWER_CYCLED:
            // Initialize all the cache:
    		for (int i = 0; i < GetPropertiesNum(); i++)
        		if (GetProperty(i))
            		GetProperty(i)->InitializeCache();
    
            // Fall through:
    	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        	// Do not call the following here. The OVI driver will do that and 
            // it is a mandatory driver.
            // ovi->AllBoardInit();
            
            break;
	    case UTL_DRIVER_EVENT_END_OF_TEST:
        {
// A decision was made to not disconnect stuff upon the end of test and let the 
// user do that in the OnPowerDown flow.    
        }    
            break;
    }
}

// Driver instantiation:
extern "C" UTL_DRIVER* get_vi16_driver_instance()
{
    if (!VI16Driver)
        VI16Driver = new VI16_DRIVER();

    return VI16Driver;
}

// GDT Initialize
void VI16_GDT_Instrument::InitializeSpecific (void)
{
	// Register the panel:
    if (GetHardwareType() == HWTypeVI16)
		RegisterPanel ("vi16", VI_GDT_PANEL_MAIN, 
    		new UTL_GDT_PANEL ("GDT_VI16_Link", "VI16.xml", UTL_HWTYPE_VI16, GetHardwareType()));
    else         
		RegisterPanel ("vi16", VI_GDT_PANEL_MAIN, 
    		new UTL_GDT_PANEL ("GDT_VI16B_Link", "VI16B.xml", UTL_HWTYPE_VI16B, GetHardwareType()));

	// Load force type enum
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		0,	"VI_FORCE_V",		VI_FORCE_V);
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		1,	"VI_FORCE_I",		VI_FORCE_I);

	// Load connect path enum
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT);	
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	1,	"VI_TO_ABUS",  			VI_TO_ABUS);
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	2,	"VI_DISCONNECTED",		UTL::VI_DISCONNECTED);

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

	//	Load switch mode enum
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	1, "VI_SWITCH_HOT",	 VI_SWITCH_HOT);

	// Load measure types
	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_UNDEFINED",	VI_MEASURE_UNDEFINED);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", 			VI_MEASURE_V);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  2, "VI_MEASURE_I", 			VI_MEASURE_I);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  3, "VI_MEASURE_VDIFF", 		VI_MEASURE_VDIFF);

	// Load measure method enum
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL);
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",		MEASURE_SERIAL);

	// Load filter type enum
	LoadEnum (VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS);

	// Load compensation type enum
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	0, "VI_COMP_MIN_SETTLING_TIME",	VI_COMP_MIN_SETTLING_TIME);
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	1, "VI_COMP_MIN_OVERSHOOT",	 	VI_COMP_MIN_OVERSHOOT);
}
