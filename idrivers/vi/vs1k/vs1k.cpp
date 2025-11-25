////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K driver
////////////////////////////////////////////////////////////////////////////////

#undef min
#undef max
#include "vs1k.h"
#include "vs1khdw.h"
#include "include/target_name.h"
#include <cmath>
#include "UTLConnectionManager.h"
#include "values.h"

// lc-comp/core/testerbus
//
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"


// Notes: errors are in /vobs/source/include/dev


////////////////////////////////////////////////////////////////////////////////
// Globals:
namespace {
VS1K_DRIVER *VS1KDriver = NULL;
VS1K_HARDWARE *VS1Khdw = NULL;
UTL_RESOURCE_DESCRIPTOR *VS1KResDes = NULL;
UTL_PROPERTY_MANAGER *VIPropMan = NULL;
UTL_DELAY_MANAGER *DelayMan = NULL;

int HWTypeVS1K = UTL_INVALID_HARDWARE_TYPE;

bool VS1KIsDiag = false;

std::map< int, std::string>	vs1kSerialNumberBySlot;

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class VS1K_GDT_Instrument: public UTL_VI_GDT_Instrument
{
public:

	VS1K_GDT_Instrument (int hw_type): 
    	UTL_VI_GDT_Instrument (hw_type) {}

	void InitializeSpecific (void);

	bool	MeasurementInProgress( void );

};
}

UINT VS1KDebug = 0; // externed
extern       bool LtxSoftwareUnitTest;

const	float	MAX_CALBUS_VOLTAGE = 100.0;

static	VI_MEASURE_TYPE	lastMeasureType	 [ VS1K_MAX_CHANNEL_NUM + 1 ]; 	//	because it is one based add the 1
static	bool			measureInProgress[ VS1K_MAX_CHANNEL_NUM + 1 ]; 	//	used by GDT for start / read sequences 
static	bool			connectedToCalbus[ OEM_TOTAL_SLOTS   + 1 ];

////////////////////////////////////////////////////////////////////////////////
// Settling time calculation

// FROG straighten out settling time calcs and functions between here and
// vs1khdw.cpp -- the functions are here, but there are some hard-coded values
// there.  We can do this after the DCV suite is modified to not include a
// linked copy of vs1khdw.cpp.  Functions and settling times belong here,
// since that's where the programming knowledge is.

void get_fv_settling_time (double vstart, double vstop,
                           double bandwidth, VI_COMPENSATION_TYPE comp_type, 
                           double& accumulated_time) 
{
    // Settling time has two components: slew rate from old voltage to new, and a settling
    // time at the end.  Slew rate is dependent on bandwidth and compensation type.
    // Settling at the end is dependent on bandwidth.
    // We don't know what the actual numbers are yet, so for now take a best guess.

    double swing = fabs(vstop - vstart);
    double swingtime, settletime, settling_time; 

    // Components that make up the settling time
    // FROG these are best guesses; need characterization
    const double loopfast = 1e-3;
    const double loopslow = 2e-3;
    const double bwtime = 1e-5;
    const double bwsettle = 1e-5;

    swingtime = (comp_type == VI_COMP_MIN_RISE_TIME ? loopfast : loopslow) +
      (bandwidth * bwtime);
    settletime = bandwidth * bwsettle;

    settling_time = swingtime + settletime;
    if (settling_time > accumulated_time)
      accumulated_time = settling_time;

}

// Return the settling time for the connect relay
void get_connect_settling_time (bool onoff, double& accumulated_time) 
{
    // Pickering relay, 104 series, 104-1-A-12/3D
    // Settling time not in data sheet, it's about 3ms
    double settling_time = 3.0e-3;
    if (settling_time > accumulated_time)
      accumulated_time = settling_time;
}


////////////////////////////////////////////////////////////////////////////////
// Miscellaneous properties:

class VS1K_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    VS1K_PR_TIMEOUT ():
        UTL_PROPERTY_FLOAT_S (VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY,  1.0) 
        {}
    void GetConstraints (double& min, double& max) const 
    {min = 0.0; max = 120.0;}
} *VS1KPRTimeout;


class VS1K_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VS1K_PR_WAIT_FOR_CHARGE ():
        UTL_PROPERTY_BOOL_PM1D (
            VI_PR_WAIT_FOR_CHARGE, 
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 
            VS1K_MAX_CHANNEL_NUM,
            false) 
    {
    }

    void Read (const utl_IPinML& pins, BoolM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);

        double timeout = VS1KPRTimeout->GetCache();

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            UINT slot     = (*piter).GetBoardSlot();
            UINT channel  = (*piter).GetBoardChannel();
            bool tmo = VS1Khdw->WaitForEnergy(slot, channel, timeout);
            (*viter) = tmo;
        }
    } 
};



class VS1K_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
    VS1K_PR_ALARM_STATUS (): 
    	UTL_PROPERTY_STRUCT_PINML(
        	VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)) {}
 
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
    	bool slot_read [OEM_TOTAL_SLOTS];
        UINT temp_alarms[OEM_TOTAL_SLOTS];
        UINT mv_alarms[OEM_TOTAL_SLOTS];
        UINT mi_alarms[OEM_TOTAL_SLOTS];
        UINT energy_alarms[OEM_TOTAL_SLOTS];

    	bzero (slot_read, sizeof(slot_read));

    	UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    	int alarmToClear = st.AlarmsToClear;
    	utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel    = (*piter).GetBoardChannel();

            if (!slot_read[slot])
            {
                temp_alarms[slot] = VS1Khdw->ReadTemperatureAlarms(slot);
                mv_alarms[slot] = VS1Khdw->ReadMeasureVoltageAlarms(slot);
                mi_alarms[slot] = VS1Khdw->ReadMeasureCurrentAlarms(slot);
                energy_alarms[slot] = VS1Khdw->ReadEnergyAlarms(slot);
                slot_read[slot] = true;
            }

            UINT chmasklower = 1 << (channel-1);
            UINT chmaskupper = chmasklower << 8;

            int  alarms 	= 0;

            if (temp_alarms[slot] & chmasklower)
			{
                alarms |= VI_ALARM_TEMP;
			}
            if ((mv_alarms[slot] & chmaskupper) || (mi_alarms[slot] & chmaskupper))
			{
                alarms |= VI_ALARM_MEASURE_OVERFLOW;
			}
            if ((mv_alarms[slot] & chmasklower) || (mi_alarms[slot] & chmasklower))
			{
                alarms |= VI_ALARM_MEASURE_UNDERFLOW;
			}
            if (energy_alarms[slot] & chmaskupper) // the NO_ENERGY bits are the upper half
			{
                alarms |= VI_ALARM_GATE;
                if (alarmToClear & VI_ALARM_GATE)
                VS1Khdw->ClearOutOfEnergy(slot, channel);
			}

            *viter = alarms;

            // Clearing the alarms would normally be done here.
            // However temperature alarms can't be cleared, and shouldn't.  
            // Measure alarms cannot be cleared; they are automatically
            // cleared by the next measure start.  We decided to leave it
            // this way and document it.

        }
        
    }
};

class VS1K_PR_CHARGE_WAIT_THRESHOLD: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_CHARGE_WAIT_THRESHOLD ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_CHARGE_WAIT_THRESHOLD,
    	                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY),
                                 VS1K_MAX_CHANNEL_NUM, 0.5) {}

    void GetConstraints (double& min, double& max) const
    { min = 0; max = 1; }

    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);
} *VS1KPRChargeWaitThreshold;


bool VS1K_PR_CHARGE_WAIT_THRESHOLD::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    utl_IPinMLIter		piter;
    utl_IRFloatM1DIter	viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        double threshold = *viter;
        if( threshold < 0.0 || threshold > 1.0 )
        {
           	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
           		"Charge Wait Threshold out of range.",
               	*piter,
               	"Value", 			FloatS(threshold),
               	"Min constraint", 	FloatS(0.0),
               	"Max constraint", 	FloatS(1.0),
           		__FILE__, __LINE__);
        	return false;
        }
    }
    return true;
}

void  VS1K_PR_CHARGE_WAIT_THRESHOLD::Write (const utl_IPinML& pins, const FloatM1D& value)
{
    utl_IPinMLIter       piter;
    utl_IRFloatM1DIter  viter (value, piter);

    bool slot_written [OEM_TOTAL_SLOTS];
    bzero (slot_written, sizeof(slot_written));

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        double threshold = *viter;

        if (!VS1KPRChargeWaitThreshold->IsRedundant (instance, threshold))
        {
        	UINT slot    = (*piter).GetBoardSlot();

            // Energy threshold is per-slot not per-pin.
            if (!slot_written[slot]) {
                VS1Khdw->SetEnergyThreshold (slot, threshold);
                slot_written[slot] = true;
            }
            VS1KPRChargeWaitThreshold-> SetCache(instance, threshold);
		}

    }
}

class VS1K_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_DUTY_CYCLE_CREDIT (): 
        UTL_PROPERTY_FLOAT_PM1D(
            VI_PR_DUTY_CYCLE_CREDIT, 
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 
            VS1K_MAX_CHANNEL_NUM, 1) 
    {
    }
 
    void Read(const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter (value, piter);

        // FROG This can be optimized to run all of the measurements for a 
        // given slot in parallel, and then fish through the data
        for (piter = pins.Begin(); !piter.End(); piter++) {
        	UINT slot    = (*piter).GetBoardSlot();
        	UINT channel = (*piter).GetBoardChannel();

            double level = VS1Khdw->ReadEnergyLevel(slot, channel);  // just to see it
            *viter = level/100.0;   // covert it to percentage to decimal
        }
    }
};






////////////////////////////////////////////////////////////////////////////////
// Config properties

class VS1K_PR_CONFIG_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
public:
    VS1K_PR_CONFIG_MODE ():
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> 
        	(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, VI_CONFIG_CONTINUOUS) 
    {
        AddConstraint (VI_CONFIG_CONTINUOUS);
    } 
} *VS1KPRConfigMode;

class VS1K_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  VS1K_PR_CONFIG_V (): 
    UTL_PROPERTY_FLOAT_PM1D (VI_PR_CONFIG_V, 
			     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE+
							UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
			     VS1K_MAX_CHANNEL_NUM, VS1K_MAX_VOLTAGE) {}
  
  void Read (const utl_IPinML& pins, FloatM1D& value) 
  {
    utl_IPinMLIter 		piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    for (piter = pins.Begin(); !piter.End(); piter++)
      *viter = VS1K_MAX_VOLTAGE;
  }
  
  void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
  {
    utl_IPinMLIter 		piter;
    utl_IRWFloatM1DIter mniter (min, piter);          
    utl_IRWFloatM1DIter mxiter (max, piter);          
    for (piter = pins.Begin(); !piter.End(); piter++)
      {
	*mniter = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
	*mxiter = VS1K_MAX_VOLTAGE;
      }
  }
  
  void GetConstraints (int hw_type, double& min, double& max) const 
  {
    min = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
    max = VS1K_MAX_VOLTAGE;
  }
} *VS1KPRConfigV;


class VS1K_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VS1K_PR_CONFIG_SETUP () : 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_CONFIG_SETUP, UTL_PROPERTY_WITHOUT_WRITE) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
};

bool VS1K_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

            if (!VIPropMan->ValidateProperty (VI_PR_CONFIG_V, pins, maxV))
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

bool VS1K_PR_CONFIG_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&)value;
    switch (st.Task)
    {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        	return true;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            if (!VS1KPRConfigMode->Validate (hw_type, st.Config))
                return false;
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
	  if (!VS1KPRConfigV->Validate (hw_type, st.MaxV))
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
// Compensation properties


class VS1K_PR_COMPENSATIONV_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
    VS1K_PR_COMPENSATIONV_TYPE ():
    	UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> (
        	VI_PR_COMPENSATIONV_TYPE, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, VI_COMP_MIN_OVERSHOOT) 
	{
    	AddConstraint(VI_COMP_MIN_RISE_TIME);  
        AddConstraint(VI_COMP_MIN_SETTLING_TIME); 
        AddConstraint(VI_COMP_MIN_OVERSHOOT);   
    }
} *VS1KPRCompensationVType;

class VS1K_PR_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
// This property is a noop but caching the user value.
{  
public:
    VS1K_PR_COMPENSATIONV_CLOAD ():
    	UTL_PROPERTY_FLOAT_PM1D (VI_PR_COMPENSATIONV_CLOAD,
        						 UTL_PROPERTY_CACHE_ONLY,
        						 VS1K_MAX_CHANNEL_NUM, 0) {}

    void GetConstraints (double& min, double& max) const 
    {min = 0; max = DBL_MAX; }
} *VS1KPRCompensationVCLoad;



class VS1K_PR_BANDWIDTH_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_BANDWIDTH_FREQUENCY ():
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_BANDWIDTH_FREQUENCY,
    	                        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY),
                                 VS1K_MAX_CHANNEL_NUM, VS1K_MIN_BANDWIDTH) {}

    void GetConstraints (double& min, double& max) const
    { min = VS1K_MIN_BANDWIDTH; max = VS1K_MAX_BANDWIDTH; }

    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);
} *VS1KPRBandwidthFrequency;

bool VS1K_PR_BANDWIDTH_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    utl_IPinMLIter		piter;
    utl_IRFloatM1DIter	viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        double bandwidth = *viter;
        if( bandwidth < VS1K_MIN_BANDWIDTH || bandwidth > VS1K_MAX_BANDWIDTH )
        {
           	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
           		"Bandwidth frequency out of range.",
               	*piter,
               	"Value", 			FloatS(bandwidth),
               	"Min constraint", 	FloatS(VS1K_MIN_BANDWIDTH),
               	"Max constraint", 	FloatS(VS1K_MAX_BANDWIDTH),
           		__FILE__, __LINE__);
        	return false;
        }
    }
    return true;
}

void  VS1K_PR_BANDWIDTH_FREQUENCY::Write (const utl_IPinML& pins, const FloatM1D& value)
{
    utl_IPinMLIter       piter;
    utl_IRFloatM1DIter  viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        double user_bandwidth = *viter;

        double bandwidth = VS1Khdw->GetActualBandwidth (user_bandwidth);

        if (!VS1KPRBandwidthFrequency->IsRedundant (instance, bandwidth))
        {
        	UINT slot    = (*piter).GetBoardSlot();
        	UINT channel = (*piter).GetBoardChannel();

        	VS1Khdw->SetBandwidth (slot, channel, bandwidth);

            VS1KPRBandwidthFrequency-> SetCache(instance, bandwidth);
		}

    }
}


////////////////////////////////////////////////////////////////////////////////
// Force properties

class VS1K_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
    VS1K_PR_FORCE_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (VI_PR_FORCE_TYPE, 
        	UTL_PROPERTY_CACHE_ONLY, VS1K_MAX_CHANNEL_NUM, VI_FORCE_V) 
        {
            AddConstraint(VI_FORCE_V); 
        }
} *VS1KPRForceType;


class VS1K_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_VFORCE (VI_PR prop_id, double init_value): 
        UTL_PROPERTY_FLOAT_PM1D (prop_id, 
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+
             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
        	VS1K_MAX_CHANNEL_NUM, init_value) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
          {
          *mniter = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
          *mxiter = VS1K_MAX_VOLTAGE;
          }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
        max = VS1K_MAX_VOLTAGE;
    }

    void GetConstraints (double& min, double& max) const 
    {
        min = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
        max = VS1K_MAX_VOLTAGE;
	}
} *VS1KPRVForce;

class VS1K_PR_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
// Used for force voltage range and measure voltage range.
{
public:
    VS1K_PR_VRANGE (VI_PR prop_id, double init_value): 
        UTL_PROPERTY_FLOAT_PM1D (prop_id, 
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+
             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
        	VS1K_MAX_CHANNEL_NUM, init_value) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
          {
          *mniter = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
          *mxiter = VS1K_MAX_VOLTAGE;
          }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
        max = VS1K_MAX_VOLTAGE;
    }

    void GetConstraints (double& min, double& max) const 
    {
        min = VS1KIsDiag ? VS1K_MIN_VOLTAGE_DIAG : VS1K_MIN_VOLTAGE;
        max = VS1K_MAX_VOLTAGE;
	}
} *VS1KPRVForceRange, *VS1KPRMeasureVRange;

                
class VS1K_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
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
    VS1K_PR_IRANGE (VI_PR prop_id, double init_value): 
        UTL_PROPERTY_FLOAT_PM1D (prop_id, 
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY+
             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), 
             VS1K_MAX_CHANNEL_NUM, init_value) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const 
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter mniter (min, piter);          
        utl_IRWFloatM1DIter mxiter (max, piter);          
        for (piter = pins.Begin(); !piter.End(); piter++)
            {
            	*mniter = VS1K_MIN_IRANGE;
            	*mxiter = VS1K_MAX_IRANGE;
            }
    }

    void GetConstraints (int hw_type, double& min, double& max) const 
    {
        min = VS1K_MIN_IRANGE;
        max = VS1K_MAX_IRANGE;
	}

    void GetConstraints (double& min, double& max) const 
    {
        min = VS1K_MIN_IRANGE;
        max = VS1K_MAX_IRANGE;
	}
} *VS1KPRMeasureIRange;



class VS1K_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    VS1K_PR_GATE_STATE () : 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, 
						    VS1K_MAX_CHANNEL_NUM, VI_GATE_OFF_LOZ) 
    {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
    }   

    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
    {
        utl_IPinMLIter    	piter;
        utl_IREnumM1DIter 	viter (value, piter);
        double				settling_time = 0;
        
        // Update the HW and the cache:
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int	instance = (*piter).GetInstance();
            VI_GATE_STATE gate_state = (VI_GATE_STATE)*viter;
            if (!IsRedundant (instance, gate_state))
            {
            	UINT slot		= (*piter).GetBoardSlot();
            	UINT channel	= (*piter).GetBoardChannel();

                // VS1K doesn't have a gate per se, so instead we set the force voltage to zero for
                // "gate off", and restore it to its original value for "gate on".  Unless of course
                // it's at zero volts, in which case we don't have to do anything.
                double vforce = VS1KPRVForce->GetCache (instance);
                    double vrange = VS1KPRVForceRange->GetCache (instance);

                    if (gate_state == VI_GATE_ON) {
					VS1Khdw->ForceV(slot, channel, vforce, vrange);
					get_fv_settling_time (0, vforce, VS1KPRBandwidthFrequency->GetCache(instance),
										  VS1KPRCompensationVType->GetCache(instance), settling_time);
				}
				else {
					VS1Khdw->ForceV(slot, channel, 0.0, vrange);
					VS1KPRVForce->SetCache (instance, 0.0);

					get_fv_settling_time (vforce, 0, VS1KPRBandwidthFrequency->GetCache(instance),
										  VS1KPRCompensationVType->GetCache(instance), settling_time);
                }
           		SetCache (instance, gate_state);
            }    
        }
        
    	// Queue a settling delay:
    	if (settling_time != 0)
    		DelayMan->QueueSystemDelay (settling_time);
    }
} *VS1KPRGateState;


class VS1K_PR_GATE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_MODE>
{
public:
    VS1K_PR_GATE_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_MODE> (VI_PR_GATE_MODE, UTL_PROPERTY_CACHE_ONLY, 
						     VS1K_MAX_CHANNEL_NUM, VI_GATE_AUTO_OFF) 
    {
        AddConstraint (VI_GATE_AUTO_OFF);
    }   
} *VS1KPRGateMode;


class VS1K_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
    VS1K_PR_ACCURACY (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (VI_PR_ACCURACY, UTL_PROPERTY_CACHE_ONLY, 
						     VS1K_MAX_CHANNEL_NUM, VI_ACCURACY_HIGH) 
    {
        AddConstraint (VI_ACCURACY_HIGH);
    }   
} *VS1KPRAccuracy;



class VS1K_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup.
{
public:    
    VS1K_PR_FORCEV_SETUP () :
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_FORCEV_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

    static void SetIRange  (UINT slot, UINT channel, int instance, double user_range);
};

bool VS1K_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, 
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
	  // Call this to check against the pin type constraints:
	  //tmankuly
	  //if (!VIPropMan->ValidateProperty (VI_PR_VFORCE_RANGE, pins, st.Vforce))
	  //  return false;

	  if (!VS1KPRVForceRange->Validate(pins, st.Vrange))
	  	return false;

	  if (!VS1KPRVForce->Validate(pins, st.Vforce))
	  	return false;


	  // Save the value into the cache in data-entry mode manually since
	  // we are not using ValidateProperty for Vforce:
	  //tmankuly - needs to be removed
	  //if (!VIPropMan->GetProgramRunning())
	  //  VS1KPRVForce->SetCache(pins, st.Vforce);
	  
	  break;
	} 
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:  //Clamps are ignored
        {
	  // Call this to check against the pin type constraints:
	  //tmankuly
	  //if (!VIPropMan->ValidateProperty (VI_PR_VFORCE_RANGE, pins, st.Vrange))
	  //  return false;

	  if (!VS1KPRVForceRange->Validate(pins, st.Vrange))
	  	return false;

	  // Check the force value against the range:
	  utl_IPinMLIter 	   piter;
	  utl_IRFloatM1DIter fviter (st.Vforce, piter);          
	  utl_IRFloatM1DIter friter (st.Vrange, piter);          
	  for (piter = pins.Begin(); !piter.End(); piter++)
	    {
	      int instance = (*piter).GetInstance();
	      double force_value 	= *fviter;
	      double force_range 	= *friter;

              if (fabs(force_value) > fabs(force_range))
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
            
            // Save the value into the cache in data-entry mode manually since
            // we are not using ValidateProperty for Vforce:
	    //tmankuly
            //if (!VIPropMan->GetProgramRunning())
            //	VS1KPRVForce->SetCache(pins, st.Vforce);
            break;
        }

    	case UTL_VI_SET_ICLAMPS_TASK:
	  // Do nothing.
	  break;

    	default:
      		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceV)", 
                NO_SITES, UTL_VOID, __FILE__, __LINE__);
      		return false; 
    }

    return true;
}
    
bool VS1K_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index, 
				     const UTL_GENERIC_STRUCT& value) const
// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.    
{

    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    switch(st.Task)
    {
    	case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
        	if (!VS1KPRVForceRange->Validate(hw_type, st.Vrange[pin_index]))
            	return false;
			// Fall through:
    	case UTL_VI_FORCEV_TASK:
        	if (!VS1KPRVForce->Validate(hw_type, st.Vforce[pin_index]))
            	return false;
            break;    

    	case UTL_VI_SET_ICLAMPS_TASK:
	  // Do nothing
            break;    
	
        default:
    	  	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Unsupported API (VI.Force/ForceV)", 
                hw_type, UTL_VOID, __FILE__, __LINE__);
      		return false; 
    }

    return true; 
}



void VS1K_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel, 
								      int instance, double user_range)
// This function sets the current range. It's isolated because we need it
// for the stand-alone measure task and for the start-measure task.
{
	// Convert the current range:
    double irange = VS1Khdw->GetActualMIRange (user_range);
		
    // Current range has no effect on forcing voltage, so all we do here is set the
    // cache to the actual value
    if (!VS1KPRMeasureIRange->IsRedundant (instance, irange))
    {
    	VS1KPRMeasureIRange->SetCache (instance, irange);
    }   
}


void VS1K_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, 
								  const UTL_GENERIC_STRUCT& value) 
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

    utl_IPinMLIter  piter;
    double 			settling_time = 0;

    switch (st.Task)
    {  
    	case  UTL_VI_FORCEV_TASK:
        case  UTL_VI_FORCEV_WITH_RANGE_TASK:
        case  UTL_VI_FORCEV_WITH_CLAMPS_TASK:	
		{
			utl_IRFloatM1DIter fviter (st.Vforce, piter);
			utl_IRFloatM1DIter friter (st.Vrange, piter);
#if 0
        	for (piter = pins.Begin(); !piter.End(); piter++)
          	{
            	UINT slot		= (*piter).GetBoardSlot();
				if ( connectedToCalbus[ slot ] && (*fviter > MAX_CALBUS_VOLTAGE) )
				{
					UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
								"Trying to set force voltage too high with ABUS connected", *piter, 
								"Value", 		FloatS( *fviter ),
								"Max value", 	FloatS( MAX_CALBUS_VOLTAGE ),
								__FILE__, __LINE__);
					return;
				}
			}
#endif

        	for (piter = pins.Begin(); !piter.End(); piter++)
          	{
            	int instance 	= (*piter).GetInstance();
            	UINT slot		= (*piter).GetBoardSlot();
            	UINT channel	= (*piter).GetBoardChannel();

				double vforce = *fviter;
                double vrange;

				// Get the actual voltage range:                 
                if (st.Task == UTL_VI_FORCEV_TASK)
                    vrange = VS1Khdw->GetActualFVRange(vforce);
                else
                    vrange = VS1Khdw->GetActualFVRange(*friter);

                if ((vforce > 0.0) && ! VS1Khdw->CheckBulk(slot))
                {
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                                     "Cannot set voltage, Bulk supply is down",
                                     *piter, UTL_VOID, __FILE__, __LINE__);

                    return;
                }               

            	if ( ! VS1KPRVForce			->IsRedundant (instance, vforce) 
				  || ! VS1KPRVForceRange	->IsRedundant (instance, vrange)
				  //	|| (VS1KPRForceType	->GetCache(instance) != VI_FORCE_V) 
				  )
            	{
                    // We only program the hardware if the gate is on
                	if( (VS1KPRGateState->GetCache (instance) == VI_GATE_ON) || (vforce < 0.1) )
                    {
                        VS1Khdw->ForceV (slot, channel, vforce, vrange);

                        // Figure out the settling time
                        get_fv_settling_time (0, VS1KPRVForce->GetCache (instance), 
                                              VS1KPRBandwidthFrequency->GetCache (instance), 
                                              VS1KPRCompensationVType->GetCache(instance),
                                              settling_time);
                    }

                	//	Update the cache even if Gate was off
					//	When Gate is turned back on, this is the value to set
					//	pseudo-gate
					//
               		VS1KPRVForce->SetCache (instance, vforce);
                	VS1KPRVForceRange->SetCache (instance, vrange);
                	VS1KPRForceType->SetCache(instance, VI_FORCE_V);
                                
            	} // redundant
        	} // pin loop

            break;
		}

    case UTL_VI_SET_ICLAMPS_TASK:
		{
          // Do nothing
		  break;
		}
    }//switch;
    
    // Queue a settling delay:
    if (settling_time != 0)
    	DelayMan->QueueSystemDelay (settling_time);
}


class VS1K_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VS1K_PR_BANDWIDTHV_SETUP (): 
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
            if (!VS1KPRCompensationVType->Validate(hw_type, st.CompensationType[pin_index]))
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

        utl_IPinMLIter    piter;
        utl_IREnumM1DIter ctiter (st.CompensationType, piter);
        utl_IRFloatM1DIter  cliter (st.Load, piter);

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
			
            // Map MIN_SETTLING_TIME to MIN_OVERSHOOT
            VI_COMPENSATION_TYPE comp_type = (VI_COMPENSATION_TYPE)*ctiter;
            if (comp_type == VI_COMP_MIN_SETTLING_TIME)
            	comp_type = VI_COMP_MIN_OVERSHOOT; 

            if (!VS1KPRCompensationVType->IsRedundant (instance, comp_type) &&
                 VS1KPRForceType->GetCache (instance) == VI_FORCE_V)
            {                      
            	UINT slot    = (*piter).GetBoardSlot();
            	UINT channel = (*piter).GetBoardChannel();
                
				// Program the HW:
                VS1Khdw->SetCompensation(slot, channel, comp_type);
			}

            // Update the cache.
            VS1KPRCompensationVType->SetCache (instance, comp_type);
        }
    }
    
};

class VS1K_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:   
    VS1K_PR_DEFAULT_BANDWIDTH (): 
    	UTL_PROPERTY_INT_PINML (VI_PR_DEFAULT_BANDWIDTH, 
        						UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter    piter;

        //VS1Khdw->CheckerHack(10);
        //VS1Khdw->CalHack(10);

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            UINT slot    = (*piter).GetBoardSlot();
            UINT channel = (*piter).GetBoardChannel();

            // Set the loop to minimum overshoot, and the bandwidth to minimum

            if (!VS1KPRCompensationVType->IsRedundant (instance, VI_COMP_MIN_OVERSHOOT))
            {                      
                VS1Khdw->SetCompensation(slot, channel, VI_COMP_MIN_OVERSHOOT);
                // Update the cache.
                VS1KPRCompensationVType->SetCache (instance, VI_COMP_MIN_OVERSHOOT);
			}

            if (!VS1KPRBandwidthFrequency->IsRedundant (instance, VS1K_MIN_BANDWIDTH))
            {                      
                VS1Khdw->SetBandwidth(slot, channel, VS1K_MIN_BANDWIDTH);
                // Update the cache.
                VS1KPRBandwidthFrequency->SetCache (instance, VS1K_MIN_BANDWIDTH);
			}

        }
    }
};


////////////////////////////////////////////////////////////////////////////////
// Connect properties

class VS1K_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
    VS1K_PR_SWITCH_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (VI_PR_SWITCH_MODE, UTL_PROPERTY_CACHE_ONLY, 
						     VS1K_MAX_CHANNEL_NUM, VI_SWITCH_AUTO) 
    {
        AddConstraint (VI_SWITCH_AUTO);
        // Hot switching not supported for this instrument
        // AddConstraint (VI_SWITCH_HOT);
    }   
} *VS1KPRSwitchMode;


class VS1K_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
    VS1K_PR_CONNECT_PATH (): 
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, 
						 VS1K_MAX_CHANNEL_NUM, UTL::VI_DISCONNECTED) 
    {
      AddConstraint(VI_TO_DUT);
    } 
} *VS1KPRConnectPath;


class VS1K_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    VS1K_PR_HS_CONNECT_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
        	VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY,
        	VS1K_MAX_CHANNEL_NUM, VI_MODE_LOCAL) 
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        AddConstraint(VI_MODE_THROUGH);  //used for ALT connection
    }   
} *VS1KPRHSConnectMode;

//Not used.
//class VS1K_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
//{
//public:
//    VS1K_PR_LS_CONNECT_MODE ():
//        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (
//        	VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY,
//        	VS1K_MAX_CHANNEL_NUM, VI_MODE_REMOTE) 
//    {
//        AddConstraint(VI_MODE_LOCAL);
//        AddConstraint(VI_MODE_REMOTE);
//    }   
//} *VS1KPRLSConnectMode;


// The relay is written in VS1K_PR_MS_CONNECT below
class VS1K_PR_MS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MS_MODE>
{
public:
    VS1K_PR_MS_CONNECT_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MS_MODE> (
            VI_PR_MS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, 
        	VS1K_MAX_CHANNEL_NUM, VI_CONNECT_MS_BOTH) 
    {
        AddConstraint(VI_CONNECT_MS_HS);
        AddConstraint(VI_CONNECT_MS_LS);
        AddConstraint(VI_CONNECT_MS_BOTH);
    }   

} *VS1KPRMSConnectMode;

class VS1K_PR_MS_CONNECT: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    VS1K_PR_MS_CONNECT ():
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (
              VI_PR_MS_CONNECT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY+UTL_PROPERTY_WITHOUT_VALIDATE), 
              VS1K_MAX_CHANNEL_NUM, UTL::CONNECT_OFF) 
	{
		AddConstraint(UTL::CONNECT_ON);
		AddConstraint(UTL::CONNECT_OFF);
	} 

	void Write (const utl_IPinML& pins, const  ConnectStateM1D& value) 
  	{
        // Get the existing mode and write
        utl_IPinMLIter   piter;

        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int instance = (*piter).GetInstance();
            UINT slot = (*piter).GetBoardSlot();
            UINT channel = (*piter).GetBoardChannel();
            utl_IREnumM1DIter viter (value, piter);

            if (*viter == CONNECT_ON) {
                VI_CONNECT_MS_MODE mode = VS1KPRMSConnectMode->GetCache (instance);
                VS1Khdw->ConnectMS(slot, channel, mode);
            }
            else
                VS1Khdw->DisconnectMS(slot, channel);

            SetCache (instance, *viter);

           }//end for
    }
} *VS1KPRMSConnect;


class VS1K_PR_GUARD_DISCONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GUARD_MODE>
{
public:
    VS1K_PR_GUARD_DISCONNECT_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_GUARD_MODE> (VI_PR_GUARD_DISCONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, 
						     VS1K_MAX_CHANNEL_NUM, VI_GUARD_FLOATING) 
    {
        AddConstraint (VI_GUARD_FLOATING);
        AddConstraint (VI_GUARD_GROUNDED);
    }   
} *VS1KPRGuardDisconnectMode;




class VS1K_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VS1K_PR_CONNECT_SETUP (): 
            UTL_PROPERTY_STRUCT_PINML (VI_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
    static void TemporaryGate (const utl_IPinML& pins, VI_GATE_STATE temp_gate);
};

bool VS1K_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;;
    	case UTL_VI_CONNECT_TASK:
       		if (!VIPropMan->ValidateProperty (VI_PR_CONNECT_PATH, pins, (st.Path)))
		  return false;
       		return true;;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)", 
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}

bool VS1K_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

    switch (st.Task)
    {
    	case UTL_VI_DISCONNECT_TASK:
        	return true;
    	case UTL_VI_CONNECT_TASK:
          if (!VS1KPRConnectPath->Validate (hw_type, st.Path[pin_index]))
            return false;
          return true;
    	default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (VI.Connect/Disconnect)", 
				hw_type, UTL_VOID, __FILE__, __LINE__);
    }
	return false;
}

// Temporarily gate the channels on or off, to support auto switch
void VS1K_PR_CONNECT_SETUP::TemporaryGate(const utl_IPinML& pins, VI_GATE_STATE temp_gate)
{
    utl_IPinMLIter piter;
    double settling_time = 0;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {

        int	instance = (*piter).GetInstance();

        double vforce = VS1KPRVForce->GetCache (instance);
        VI_GATE_STATE gate_state = VS1KPRGateState->GetCache(instance);

        // We only have to deal with the channels that are producing a voltage
        if ((vforce > 0.0) && (gate_state == VI_GATE_ON)) 
		{
            double vrange = VS1KPRVForceRange->GetCache (instance);
            UINT slot    = (*piter).GetBoardSlot();
            UINT channel = (*piter).GetBoardChannel();

            if (temp_gate == VI_GATE_ON) {
                VS1Khdw->ForceV(slot, channel, vforce, vrange);
                get_fv_settling_time (0, vforce, VS1KPRBandwidthFrequency->GetCache(instance),
                                      VS1KPRCompensationVType->GetCache(instance), 
                                      settling_time);
            }
            else {
                VS1Khdw->ForceV(slot, channel, 0.0, vrange);
                get_fv_settling_time (vforce, 0, VS1KPRBandwidthFrequency->GetCache(instance),
                                      VS1KPRCompensationVType->GetCache(instance), 
                                      settling_time);
            }           
        }
    }

    // Queue a settling delay:
    if (settling_time != 0)
        DelayMan->QueueSystemDelay (settling_time);
}


void VS1K_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
// Note that we are not waiting for the FV settling time in addition to the
// relay settling time here. This is because the settling time for the forced 
// voltage has already been queued if the instrument is gated on or will be at
// the gate on time. The FV does not need the instrument to be connected in 
// order to settle since the scenario for which we have characterized the 
// settling assumes no load.
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    double settling_time = 0;
	int 			instance;
    utl_IPinMLIter 	piter;

    switch (st.Task)
    {
    	case  UTL_VI_DISCONNECT_TASK:

            // First run through and gate off all the channels 
            TemporaryGate(pins, VI_GATE_OFF_LOZ);

            // Unfortunately we have to wait for settling before opening relays
            DelayMan->WaitForSystem();
            
            // Now open the relays
        	// Build the channel&slot arrays and update the cache:
        	for (piter = pins.Begin(); !piter.End(); piter++)
         	{
            	instance = (*piter).GetInstance();
                if (!VS1KPRConnectPath->IsRedundant (instance, UTL::VI_DISCONNECTED))
                  {    

                      UINT slot    = (*piter).GetBoardSlot();
                      UINT channel = (*piter).GetBoardChannel();

                      // The guard mode and connection could be different
                      // for each channel, so we need to run through these
                      // individually.

                      VI_CONNECT_MODE connectmode = VS1KPRHSConnectMode->GetCache(instance);
                      VI_GUARD_MODE guardmode = VS1KPRGuardDisconnectMode->GetCache(instance);

                      // Update the HW:
                      VS1Khdw->Disconnect1(slot, channel, connectmode, guardmode);
                      
                      VS1KPRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
                    
                      // Accumulate the settling time:
                      get_connect_settling_time (false, settling_time);
                  }
            }

            // Wait for relays to settle before turning on channels
            DelayMan->WaitForSystem();

            // Now turn channels back on (and we don't have to wait)
            TemporaryGate(pins, VI_GATE_ON);

            break;

        case  UTL_VI_CONNECT_TASK:
        {

            // Check to see if the connect mode is a scalar value.
         	if (st.HSMode.GetDataConfig() == SV_SCALAR_S)
			{

                // Store the channels&slots to act upon here:
                UINT slot_ary[VS1K_MAX_CHANNELS];
                UINT chan_ary[VS1K_MAX_CHANNELS];
                int ary_idx = 0;

                VI_CONNECT_MODE	hs_mode;

				// Map Remote to Local since we don't have a Kelvin at the DUT
    			hs_mode = st.HSMode.GetScalarValue();
              	if (hs_mode == VI_MODE_REMOTE)
                  hs_mode = VI_MODE_LOCAL;

                // First run through and gate off all the channels 
                TemporaryGate(pins, VI_GATE_OFF_LOZ);

                // Unfortunately we have to wait for settling before opening relays
                DelayMan->WaitForSystem();

                bool slot_checked [OEM_TOTAL_SLOTS];
                bzero (slot_checked, sizeof(slot_checked));
                
				// Build the channel&slot arrays and update the cache: 
         		for (piter = pins.Begin(); !piter.End(); piter++)
         		{
            		instance = (*piter).GetInstance();
            		if (!VS1KPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                		!VS1KPRConnectPath->IsRedundant (instance, VI_TO_DUT))
            		{
             			slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
             			chan_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();

                        // Check interlocks, but only once per slot
                        if (!slot_checked[slot_ary[ary_idx]] && !(VS1KDebug & VS1K_DEBUG_INTERCONNECT_CHECK)) {
                            if (!VS1Khdw->CheckCableInterlocks(slot_ary[ary_idx])) {
                                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                                                 "Cannot connect, Cable Interlock is not active", 
                                                 *piter, UTL_VOID, __FILE__, __LINE__);
                                return;
                            }
                            slot_checked[slot_ary[ary_idx]] = true;
                        }

             			ary_idx++;

                  		VS1KPRHSConnectMode->SetCache (instance, hs_mode);
                  		VS1KPRConnectPath->SetCache (instance, VI_TO_DUT);

                    	// Accumulate the settling time:
                    	get_connect_settling_time (true, settling_time);                    							
                        // Queue a settling delay:
                        if (settling_time != 0)
                            DelayMan->QueueSystemDelay (settling_time);
                    }
                }
                
                // Update the HW:    
                if (ary_idx)   
                  VS1Khdw->Connect (slot_ary, chan_ary, ary_idx, hs_mode);

                // Wait for relays to settle before turning on channels
                DelayMan->WaitForSystem();
                
                // Now turn channels back on (and we don't have to wait)
                TemporaryGate(pins, VI_GATE_ON);

            }
         	else // non-scalar
            {

                // First run through and gate off all the channels 
                TemporaryGate(pins, VI_GATE_OFF_LOZ);

                // Unfortunately we have to wait for settling before opening relays
                DelayMan->WaitForSystem();

                bool slot_checked [OEM_TOTAL_SLOTS];
                bzero (slot_checked, sizeof(slot_checked));
                
    			utl_IREnumM1DIter hsmiter (st.HSMode, piter);
         		for (piter = pins.Begin(); !piter.End(); piter++)
         		{
            		instance = (*piter).GetInstance();
    				VI_CONNECT_MODE hs_mode = (VI_CONNECT_MODE)*hsmiter;
            		if (!VS1KPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                		!VS1KPRConnectPath->IsRedundant (instance, VI_TO_DUT))
                    {    
                        // Map Remote to Local since we don't have a Kelvin at the DUT
              			if (hs_mode == VI_MODE_REMOTE)
                    		hs_mode = VI_MODE_LOCAL;

             			UINT slot = (UINT)(*piter).GetBoardSlot();
             			UINT channel = (UINT)(*piter).GetBoardChannel();

                        // Check interlocks, but only once per slot
                        if (!slot_checked[slot] && !(VS1KDebug & VS1K_DEBUG_INTERCONNECT_CHECK)) {
                            if (!VS1Khdw->CheckCableInterlocks(slot)) {
                                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                                                 "Cannot connect, Cable Interlock is not active", 
                                                 *piter, UTL_VOID, __FILE__, __LINE__);
                                return;
                            }
                            slot_checked[slot] = true;
                        }

                    	// Update the HW:
                    	VS1Khdw->Connect1 (slot, channel, hs_mode);
                                  
                    	// Update the cache:              
                  		VS1KPRHSConnectMode->SetCache (instance, hs_mode);
                  		VS1KPRConnectPath->SetCache (instance, VI_TO_DUT);
                    
                    	// Accumulate the settling time:
                    	get_connect_settling_time (true, settling_time);                    							
                        // Queue a settling delay:
                        if (settling_time != 0)
                            DelayMan->QueueSystemDelay (settling_time);
                  	}                           
            	}
                
                // Wait for relays to settle before turning on channels
                DelayMan->WaitForSystem();
                
                // Now turn channels back on (and we don't have to wait)
                TemporaryGate(pins, VI_GATE_ON);


         	} // end non-scalar

         	break;
		}
}//end switch
    
}//end connect setup Write


////////////////////////////////////////////////////////////////////////////////
// Measure properties


class VS1K_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
    VS1K_PR_INVALID_MEASURE_VALUE (): 
    	UTL_PROPERTY_FLOAT_PM1D (VI_PR_INVALID_MEASURE_VALUE,
        	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY + 
            UTL_PROPERTY_WITHOUT_VALIDATE),
            VS1K_MAX_CHANNEL_NUM, UTL_FAIL_VALUE) {}

    void GetConstraints (double& min, double& max) const 
        {min = -DBL_MAX; max = DBL_MAX;}

} *VS1KPRInvalidMeasureValue;


class VS1K_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    VS1K_PR_MEASURE_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (
        	VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, VI_MEASURE_UNDEFINED) 
    {
        AddConstraint(VI_MEASURE_I);
        AddConstraint(VI_MEASURE_V);
        AddConstraint(VI_MEASURE_V_I);
        AddConstraint(VI_MEASURE_VDIFF);
        AddConstraint(VI_MEASURE_MS_HS);
        AddConstraint(VI_MEASURE_MS_LS);
        AddConstraint(VI_MEASURE_MS_DIFF);
        AddConstraint(VI_MEASURE_GROUND);
        AddConstraint(VI_MEASURE_THEVENIN);

		for ( int idx = 0; idx < VS1K_MAX_CHANNEL_NUM; idx++ )
		{
			lastMeasureType[ idx ] = VI_MEASURE_UNDEFINED;
		}
    }   

} *VS1KPRMeasureType;

class VS1K_PR_MEASURE_STARTED: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VS1K_PR_MEASURE_STARTED (): 
        UTL_PROPERTY_BOOL_PM1D (
        	VI_PR_MEASURE_STARTED, UTL_PROPERTY_CACHE_ONLY, VS1K_MAX_CHANNEL_NUM, false) 
    {
    }   
} *VS1KPRMeasureStarted;


class VS1K_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
    VS1K_PR_MEASURE_MODE (): 
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (
        	VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, VI_MEASURE_AVERAGE)
    {
        AddConstraint(VI_MEASURE_AVERAGE);
        AddConstraint(VI_MEASURE_SAMPLES);
    }   
} *VS1KPRMeasureMode;


class VS1K_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    VS1K_PR_MEASURE_FILTER_TYPE (): 
        UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (
        	VI_PR_MEASURE_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, VI_FILTER_BYPASS)
    {
        AddConstraint(VI_FILTER_BYPASS);
        AddConstraint(VI_FILTER_LOW_PASS);
    }   
} *VS1KPRMeasureFilterType;


//This doesn't do anything, but I think we still need it defined
class VS1K_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_MEASURE_FILTER_FREQUENCY (): 
        UTL_PROPERTY_FLOAT_PM1D(
        	VI_PR_MEASURE_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, 100e3)  {}
} *VS1KPRMeasureFilterFreq;


class VS1K_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    VS1K_PR_MEASURE_METHOD (): 
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (
        	VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL)   
    {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL);
    }   
} *VS1KPRMeasureMethod;

class VS1K_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_MEASURE_DELAY (): 
        UTL_PROPERTY_FLOAT_PM1D (
        	VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY,
            VS1K_MAX_CHANNEL_NUM, VS1K_MV_SAMPLE_DELAY) {}
    void GetConstraints (double& min, double& max) const 
    {
        min = VS1K_MV_SAMPLE_DELAY; 
        max = VS1K_MI_SAMPLE_DELAY;
    }
} *VS1KPRMeasureDelay;


class VS1K_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VS1K_PR_MEASURE_SAMPLES (): 
        UTL_PROPERTY_UNSIGNED_PM1D (
        	VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, 
            VS1K_MAX_CHANNEL_NUM, 128) {}
    void GetConstraints (unsigned int & min, unsigned int& max) const 
     {
       min = VS1K_MIN_SAMPLES; 
       max = VS1K_MAX_SAMPLES;
     }
} *VS1KPRMeasureSamples;


class VS1K_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    VS1K_PR_MEASURE_SETUP (): 
    	UTL_PROPERTY_STRUCT_PINML (VI_PR_MEASURE_SETUP, 
        						   UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void StartMeasure 			(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure 	(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartMeasureDiff 		(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    
};

bool VS1K_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, 
									  const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;

    utl_IRFloatM1DIter  rangeiter    (st.Range, piter);

    switch (st.Task)
    {
    	case UTL_VI_MEASURE_START_TASK:
    	{
            // None of the other VI instruments use ValidateProperty for measType,
            // so we won't either.  Not entirely clear why.
            // They're all legal except for VI_MEASURE_VDIFF
			if (st.MeasType == VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                    HWTypeVS1K, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int  instance = (*piter).GetInstance();
					lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
            		VS1KPRMeasureType->SetCache ( instance, st.MeasType );
				}
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            if (!VIPropMan->ValidateProperty ((st.MeasType == VI_MEASURE_I) ? 
                	VI_PR_MEASURE_IRANGE: VI_PR_MEASURE_VRANGE, pins, st.Range))
                	return false;
        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;   

            //	        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
            //            	return false;   
    
        	return true;
    	}
    	
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
    	{
            // None of the other VI instruments use ValidateProperty for measType,
            // so we won't either.  Not entirely clear why.
            // They're all legal except for VI_MEASURE_VDIFF
			if (st.MeasType == VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                    HWTypeVS1K, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int  instance = (*piter).GetInstance();
					lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
            		VS1KPRMeasureType->SetCache ( instance, st.MeasType);
				}
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;
            
            return true;    
    	}

    	case UTL_VI_MEASURE_START_DIFF_TASK:
    	{
			if (st.MeasType != VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	HWTypeVS1K, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int  instance = (*piter).GetInstance();
					lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
            		VS1KPRMeasureType->SetCache ( instance, st.MeasType);
				}
            }
                        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode))
            	return false;

            if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range))
                return false;
        
        	if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            	return false;   

            //	        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay))
            //            	return false;   
    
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
                   	HWTypeVS1K, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if (!VIPropMan->GetProgramRunning())
            {
        		utl_IPinMLIter piter;
        		for (piter = pins.Begin(); !piter.End(); piter++)
				{
					int  instance = (*piter).GetInstance();
					lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
            		VS1KPRMeasureType->SetCache ( instance, meas_type);
				}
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

    	case UTL_VI_MEASURE_FILTER_TASK:
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
        	return true;
    	
        case UTL_VI_MEASURE_DELAY_TASK:
		{
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "User setting of measure delay is not allowed", 
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return true;
		}

        default:
		{
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported measure API",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}

    }

    return false;
}

bool VS1K_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, 
									  const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    switch (st.Task)
    {
    	case UTL_VI_MEASURE_START_TASK:
    	{
            // None of the other VI instruments use ValidateProperty for measType,
            // so we won't either.  Not entirely clear why.
            // They're all legal except for VI_MEASURE_VDIFF
			if (st.MeasType == VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!VS1KPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
        	if(st.MeasType == VI_MEASURE_I)   
            {
            	if (!VS1KPRMeasureIRange->Validate (hw_type, st.Range[pin_index]))  
                	return false;
            }        
        	else
            	if (!VS1KPRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                	return false;

        	if (!VS1KPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   

            // User doesn't set the measure delay
            // if (!VS1KPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
            // return false;   
        
        	return true;
    	}
    	
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
    	{
            // None of the other VI instruments use ValidateProperty for measType,
            // so we won't either.  Not entirely clear why.
            // They're all legal except for VI_MEASURE_VDIFF
			if (st.MeasType == VI_MEASURE_VDIFF)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"Invalid measurement type", 
                   	hw_type, "Value", st.MeasType,
                	__FILE__, __LINE__);
                return false;
            }

        	if (!VS1KPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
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

        	if (!VS1KPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
            if (!VS1KPRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                return false;

        	if (!VS1KPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   

            // User doesn't set the measure delay
            // if (!VS1KPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
            // return false;   
        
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

        	if (!VS1KPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]))
            	return false;       
        
        	return true;
    	}

   		 case UTL_VI_MEASURE_VRANGE_TASK:
            if (!VS1KPRMeasureVRange->Validate (hw_type, st.Range[pin_index]))  
                return false;
            return true;    

	    case UTL_VI_MEASURE_IRANGE_TASK:
            if (!VS1KPRMeasureIRange->Validate (hw_type, st.Range[pin_index]))  
                return false;
            return true;    

	    case UTL_VI_MEASURE_SAMPLES_TASK:
        	if (!VS1KPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]))  
            	return false;   
            return true;    

        // User doesn't set the measure delay  
        // case UTL_VI_MEASURE_DELAY_TASK:
            // if (!VS1KPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]))  
            // return false;   
            //     return true;    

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

void VS1K_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, 
										  const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter	smiter (st.Samples,  piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;
    
	// Store the channels&slots to act upon here:
    int  			ary_idx = 0;
    UINT 			chan_ary[VS1K_MAX_CHANNELS];
    UINT 			slot_ary[VS1K_MAX_CHANNELS];
    UINT 			sample_ary[VS1K_MAX_CHANNELS];

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();

        chan_ary[ary_idx] = channel;
        slot_ary[ary_idx] = slot;
		sample_ary[ary_idx] = *smiter;

        double user_range = *riter;
        double range;

        // Note, for Thevenin this will start the first measurement, the rest is done on read
        if (meas_type == VI_MEASURE_THEVENIN) {
            
            VI_MEASURE_TYPE vm_meas_type;
            CONNECT_STATE connect = VS1KPRMSConnect->GetCache (instance);
            VI_CONNECT_MS_MODE mode = VS1KPRMSConnectMode->GetCache (instance);
            
            if (connect == CONNECT_OFF) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "One measure input must be connected for Thevenin measurement", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            else {
                if (mode == VI_CONNECT_MS_BOTH) 
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Only one measure input can be connected for Thevenin measurement", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                else if (mode == VI_CONNECT_MS_HS)
                    vm_meas_type = VI_MEASURE_MS_HS;
                else
                    vm_meas_type = VI_MEASURE_MS_LS;
            }
            
            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
                VS1Khdw->ConnectVM(slot, channel, vm_meas_type);
        }
        
        if (meas_type != VI_MEASURE_I ) //	&& !VS1KPRMeasureType->IsRedundant (instance, meas_type))
		{
            
            // Make the voltmeter connection if necessary
            if ((meas_type != VI_MEASURE_THEVENIN) && ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0))
                VS1Khdw->ConnectVM(slot, channel, meas_type);

            // Set the voltmeter sample rate if necessary
            VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );
            if ((meas_type == VI_MEASURE_V_I) && (last_meas_type != VI_MEASURE_V_I))
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MI_SAMPLE_PERIOD);
            if ((meas_type != VI_MEASURE_V_I) && (last_meas_type == VI_MEASURE_V_I))
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
        }

    	if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I)) {
          range = VS1Khdw->GetActualMIRange(user_range);  
          VS1KPRMeasureIRange->SetCache (instance, range);  //update cache with actual range
          VS1Khdw->SetMeasureI(slot, channel, range, sample_ary[ary_idx]);
          VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
        }
        // All the other measurements are voltage
    	if (meas_type != VI_MEASURE_I) {
          range = VS1Khdw->GetActualMVRange(user_range);  
          VS1KPRMeasureVRange->SetCache (instance, range);  //update cache with actual range
          VS1Khdw->SetMeasureV(slot, channel, range, sample_ary[ary_idx]);
          VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
        }

		// Update the cache:
    	VS1KPRMeasureSamples->SetCache (instance, sample_ary[ary_idx]);
    	VS1KPRMeasureMode->SetCache (instance, *mditer);

		lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
    	VS1KPRMeasureType->SetCache (instance, meas_type);
		VS1KPRMeasureStarted->SetCache( instance, true );

		measureInProgress[ instance ] = true; 		//	used by GDT for start / read sequences 

        ary_idx++;

    }

    // Start the measurement
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);
}                                          

void VS1K_PR_MEASURE_SETUP::StartMeasureDiff (const utl_IPinML& pins, 
										      const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter	smiter (st.Samples,  piter);
    //    utl_IRFloatM1DIter 		diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);

	// Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

	// Store the channels&slots to act upon here:
    int  ary_idx = 0;
    UINT chan_ary[VS1K_MAX_CHANNELS*2];
    UINT slot_ary[VS1K_MAX_CHANNELS*2];
    UINT sample_ary[VS1K_MAX_CHANNELS*2];

    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;

    for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
    	!piter.End(); piter++, rpiter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();
    	int  ref_instance = (*rpiter).GetInstance();
    	UINT ref_slot     = (*rpiter).GetBoardSlot();
    	UINT ref_channel  = (*rpiter).GetBoardChannel();

		unsigned samples = *smiter;

        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
		sample_ary[ary_idx] = *smiter;
        ary_idx++;
        slot_ary[ary_idx] = ref_slot;
        chan_ary[ary_idx] = ref_channel;
		sample_ary[ary_idx] = *smiter;
        ary_idx++;

        double user_range = *riter;
        double range;

        VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );

        // Make the voltmeter connection if necessary
#if 0
        if (!VS1KPRMeasureType->IsRedundant (instance, meas_type) && ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0))
#else
        if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
#endif
            VS1Khdw->ConnectVM(slot, channel, meas_type);

        // Set the voltmeter sample rate if necessary
        if (last_meas_type == VI_MEASURE_V_I)
            VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);

        range = VS1Khdw->GetActualMVRange(user_range);  
        VS1KPRMeasureVRange->SetCache (instance, range);  //update cache with actual range
        VS1Khdw->SetMeasureV(slot, channel, range, *smiter);

		// Update the cache:
    	VS1KPRMeasureSamples->SetCache (instance, *smiter);
    	VS1KPRMeasureMode->SetCache (instance, *mditer);

		lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
    	VS1KPRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
		VS1KPRMeasureStarted->SetCache( instance, true );
        VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);

		measureInProgress[ instance ] = true; 		//	used by GDT for start / read sequences 
    }

    // Start the measurement
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);
}                                          

void VS1K_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, 
										        const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure task is isolated here for readability.                                          
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    VI_MEASURE_TYPE			meas_type = st.MeasType;

	// Store the channels&slots to act upon here:
    int	ary_idx = 0;
    UINT chan_ary[VS1K_MAX_CHANNELS];
    UINT slot_ary[VS1K_MAX_CHANNELS];
    UINT sample_ary[VS1K_MAX_CHANNELS];

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();

        chan_ary[ary_idx] = channel;
        slot_ary[ary_idx] = slot;
        sample_ary[ary_idx] = VS1KPRMeasureSamples->GetCache (instance);

        // Note, for Thevenin this will start the first measurement, the rest is done on read
        if (meas_type == VI_MEASURE_THEVENIN) {
            
            VI_MEASURE_TYPE vm_meas_type;
            CONNECT_STATE connect = VS1KPRMSConnect->GetCache (instance);
            VI_CONNECT_MS_MODE mode = VS1KPRMSConnectMode->GetCache (instance);
            
            if (connect == CONNECT_OFF) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "One measure input must be connected for Thevenin measurement", 
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            else {
                if (mode == VI_CONNECT_MS_BOTH) 
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Only one measure input can be connected for Thevenin measurement", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                else if (mode == VI_CONNECT_MS_HS)
                    vm_meas_type = VI_MEASURE_MS_HS;
                else
                    vm_meas_type = VI_MEASURE_MS_LS;
            }

            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
                VS1Khdw->ConnectVM(slot, channel, vm_meas_type);
        }

        if (meas_type != VI_MEASURE_I) //	&& !VS1KPRMeasureType->IsRedundant (instance, meas_type)) 
		{
            // Make the voltmeter connection if necessary
            if ((meas_type != VI_MEASURE_THEVENIN) && ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0))
                VS1Khdw->ConnectVM(slot, channel, meas_type);

            // Set the voltmeter sample rate if necessary
            VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );
            if ((meas_type == VI_MEASURE_V_I) && (last_meas_type != VI_MEASURE_V_I))
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MI_SAMPLE_PERIOD);
            if ((meas_type != VI_MEASURE_V_I) && (last_meas_type == VI_MEASURE_V_I))
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
        }

    	if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I)) {
            double range = VS1KPRMeasureIRange->GetCache(instance);
            VS1Khdw->SetMeasureI(slot, channel, range, sample_ary[ary_idx]);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
	    DelayMan->QueueSystemDelay (75.0e-3);
        }
        // All the other measurements are voltage
        if (meas_type != VI_MEASURE_I) {
            double range = VS1KPRMeasureVRange->GetCache(instance);
            VS1Khdw->SetMeasureV(slot, channel, range, sample_ary[ary_idx]);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
        }

        // Update the cache:
        VS1KPRMeasureMode->SetCache (instance, *mditer);

		lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
        VS1KPRMeasureType->SetCache (instance, meas_type);
		VS1KPRMeasureStarted->SetCache( instance, true );

		measureInProgress[ instance ] = true; 		//	used by GDT for start / read sequences 

        ary_idx++;

    }
            
    // Now start the measurement
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);
}                                          

void VS1K_PR_MEASURE_SETUP::StartAtomicMeasureDiff (const utl_IPinML& pins, 
										            const UTL_VI_MEASURE_SETUP_STRUCT& st)
// The start-atomic-measure-diff task is isolated here for readability.                                          
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter mditer (st.MeasMode, piter);

	// Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);

	// Store the channels&slots to act upon here:
    int  			ary_idx = 0;
    UINT 			chan_ary[VS1K_MAX_CHANNELS*2];
    UINT 			slot_ary[VS1K_MAX_CHANNELS*2];
    UINT 			sample_ary[VS1K_MAX_CHANNELS*2];

    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;

    for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
    	!piter.End(); piter++, rpiter++)
    {
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();
    	int  ref_instance = (*rpiter).GetInstance();
    	UINT ref_slot     = (*rpiter).GetBoardSlot();
    	UINT ref_channel  = (*rpiter).GetBoardChannel();
		
		unsigned  samples = VS1KPRMeasureSamples->GetCache (instance);

        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
	sample_ary[ary_idx] = samples;
        ary_idx++;
        slot_ary[ary_idx] = ref_slot;
        chan_ary[ary_idx] = ref_channel;
	sample_ary[ary_idx] = samples;
        ary_idx++;

        VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );

        // Make the voltmeter connection if necessary
#if 0
        if (!VS1KPRMeasureType->IsRedundant (instance, meas_type) && ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0))
#else
        if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
#endif
	{
            VS1Khdw->ConnectVM(slot,     channel,     meas_type);
            VS1Khdw->ConnectVM(ref_slot, ref_channel, meas_type);
	}

        // Set the voltmeter sample rate if necessary
        if (last_meas_type == VI_MEASURE_V_I)
	{
            VS1Khdw->SetMeasureVDelay(slot,     channel,     VS1K_MV_SAMPLE_PERIOD);
            VS1Khdw->SetMeasureVDelay(ref_slot, ref_channel, VS1K_MV_SAMPLE_PERIOD);

	    VS1KPRMeasureDelay->SetCache (instance,     VS1K_MV_SAMPLE_DELAY);
	    VS1KPRMeasureDelay->SetCache (ref_instance, VS1K_MV_SAMPLE_DELAY);
	}

        double range = VS1KPRMeasureVRange->GetCache (instance); 
        VS1Khdw->SetMeasureV(slot,     channel,     range, samples);
        VS1Khdw->SetMeasureV(ref_slot, ref_channel, range, samples);
	
	// set the cache for ref_instance with range and samples from instance
	VS1KPRMeasureVRange->SetCache  (ref_instance, range); 
	VS1KPRMeasureSamples->SetCache (ref_instance, samples);

	VS1KPRMeasureStarted->SetCache( instance,     true );
	VS1KPRMeasureStarted->SetCache( ref_instance, true );

	lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
	VS1KPRMeasureType		->SetCache( instance,     VI_MEASURE_VDIFF );
	VS1KPRMeasureType		->SetCache( ref_instance, VI_MEASURE_VDIFF );
		measureInProgress[ instance ] = true; 		//	used by GDT for start / read sequences 

    }

    // Start the measurement
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);
}                                          


void VS1K_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, 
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
            	int instance 	= (*piter).GetInstance();
                VS1KPRMeasureVRange->SetCache (instance, VS1Khdw->GetActualMVRange(*riter));
            }
        	break;
		}
    	case UTL_VI_MEASURE_IRANGE_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRFloatM1DIter riter (st.Range, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
              VS1K_PR_FORCEV_SETUP::SetIRange ((*piter).GetBoardSlot(), 
                                               (*piter).GetBoardChannel(), 
                                               (*piter).GetInstance(), *riter);
        	break;
		}
    	case UTL_VI_MEASURE_SAMPLES_TASK:
        {
    		utl_IPinMLIter piter;
    		utl_IRUnsignedM1DIter smiter (st.Samples, piter);
        	for (piter = pins.Begin(); !piter.End(); piter++)
           		VS1KPRMeasureSamples->SetCache ((*piter).GetInstance(), *smiter);
        	break;
		}
        // User doesn't set measure delay
        //        case UTL_VI_MEASURE_DELAY_TASK:
        //        {
        //            utl_IPinMLIter piter;
        //            utl_IRFloatM1DIter diter (st.Delay, piter);
        //            for (piter = pins.Begin(); !piter.End(); piter++)
        //              VS1KPRMeasureDelay->SetCache ((*piter).GetInstance(), *diter);
        //            break;
        //        }
    	case UTL_VI_MEASURE_VAVERAGE_TASK:
        {
        	// Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
           		VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_V );
           		VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_AVERAGE );
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 

            }    
        	break;
        }
    	case UTL_VI_MEASURE_VSAMPLES_TASK:
        {
        	// Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
           		VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_V);
           		VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_SAMPLES);
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
            }    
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
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
                VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_VDIFF);
                VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_AVERAGE);
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
            }    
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
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
                VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_VDIFF);
                VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_SAMPLES);
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
            }    
            break;
          	}
    	case UTL_VI_MEASURE_IAVERAGE_TASK:
        {
        	// Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
           		VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_I);
           		VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_AVERAGE);
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
            }    
        	break;
    	}
    	case UTL_VI_MEASURE_ISAMPLES_TASK:
        {
        	// Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
    		utl_IPinMLIter piter;
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
            	int instance 	= (*piter).GetInstance();
				lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
           		VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_I);
           		VS1KPRMeasureMode		->SetCache( instance, VI_MEASURE_SAMPLES);
				VS1KPRMeasureStarted	->SetCache( instance, false );

				measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
            }    
        	break;
    	}
    	case UTL_VI_MEASURE_FILTER_TASK:
        {
    		utl_IPinMLIter piter;

            int	ary_idx = 0;
            UINT slot_ary[VS1K_MAX_CHANNELS];
            UINT chan_ary[VS1K_MAX_CHANNELS];

            // Write the hardware here, since it has a large settling time and the user is probably
            // only going to do it once.
        	for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance = (*piter).GetInstance();

                if (!VS1KPRMeasureFilterType->IsRedundant (instance, st.FilterType))
                {
                    slot_ary[ary_idx] = (*piter).GetBoardSlot();
                    chan_ary[ary_idx] = (*piter).GetBoardChannel();
                    ary_idx++;

                    // Update the cache
                    VS1KPRMeasureFilterType->SetCache (instance, st.FilterType);
                }
            }
            VS1Khdw->SetMeasureFilter(slot_ary, chan_ary, ary_idx, st.FilterType);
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


class VS1K_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    VS1K_PR_MEASURE_INITIALIZE ():
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)\
        {
            int instance = (*piter).GetInstance();
            UINT slot = (*piter).GetBoardSlot();
            UINT channel = (*piter).GetBoardChannel();
            
            // Update the measure range and the cache:
            VS1K_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, VS1K_INIT_MIRANGE);
            VS1KPRMeasureVRange->SetCache  (instance, VS1K_INIT_MVRANGE);
            VS1KPRMeasureSamples->SetCache (instance, 128);
            VS1KPRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE);
            VS1KPRMeasureFilterType	->SetCache (instance, VI_FILTER_BYPASS);
			lastMeasureType[ instance ] = VS1KPRMeasureType->GetCache ( instance );
			VS1KPRMeasureType		->SetCache( instance, VI_MEASURE_V );
			VS1KPRMeasureStarted	->SetCache( instance, false );

			measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
        }
    }
};

//Keep this function, but there's nothing to do since we don't have a FIFO.
class VS1K_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
    VS1K_PR_MEASURE_CLEAR (): 
    	UTL_PROPERTY_INT_PINML (
        	VI_PR_MEASURE_CLEAR, UTL_PROPERTY_WITHOUT_VALIDATE) {}

    void Write (const utl_IPinML& pins, const int& value) 
    {
        utl_IPinMLIter piter;
        for (piter = pins.Begin() ; !piter.End() ; piter++) {

            int instance = (*piter).GetInstance();
			VS1KPRMeasureStarted->SetCache( instance, false );

			measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
		}
    }
};


class VS1K_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VS1K_PR_READ_MEASURE_COUNT (): 
        UTL_PROPERTY_UNSIGNED_PM1D (
        	VI_PR_READ_MEASURE_COUNT, UTL_PROPERTY_WITHOUT_CACHE, 
            VS1K_MAX_CHANNEL_NUM, 0)  {}

    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
    {
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++) {

            int instance = (*piter).GetInstance();
            UINT slot = (*piter).GetBoardSlot();
            UINT channel = (*piter).GetBoardChannel();

            //VS1K returns the number of remaining samples, so do the subtraction here
            UINT samples = VS1KPRMeasureSamples->GetCache (instance);
            UINT remaining = VS1Khdw->ReadRemainingSamples(slot, channel, VS1KPRMeasureType->GetCache( instance ) );
            *viter = samples - remaining;
        }

    }
};


class VS1K_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D   
{
public:
    VS1K_PR_READ_MEASURE_AVERAGE (): 
        UTL_PROPERTY_FLOAT_PM1D (
        	VI_PR_READ_MEASURE_AVERAGE, UTL_PROPERTY_READ_ONLY,
            VS1K_MAX_CHANNEL_NUM, 0) {} 

    void Read 							(const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement 		(const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedDifferentialMeasurement (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialSerial 		(const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialSerial 	(const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialParallel 	(const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialParallel	(const utl_IPinML& pins, FloatM1D& value);
    double CalculateThevenin            (const double v20, const double v10);
} *VS1KPRReadMeasureAverage;    


void VS1K_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
// This function covers the following cases:
// 1. A parallel measurement has been started. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
    utl_IPinMLIter	piter;
	VI_MEASURE_TYPE	meas_type;
	bool			LastMeasureStarted = false;
	for (piter = pins.Begin() ; !piter.End() ; piter++) 
	{
		int instance = (*piter).GetInstance();

		meas_type = VS1KPRMeasureType->GetCache( instance );

		if ( VS1KPRMeasureStarted->GetCache( instance ) )		//	even one true qualifies as started
		{
			LastMeasureStarted = true;
			break;
		}
    }

    // Wait for things to settle
	//
    DelayMan->WaitForSystem();

	if ( LastMeasureStarted )
	{
        if (meas_type == VI_MEASURE_VDIFF)
        {
            ReadStartedDifferentialMeasurement (pins, value);
        }
        else
        {
            ReadStartedMeasurement (pins, value);
        }
	}
    else if (VS1KPRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if (meas_type == VI_MEASURE_VDIFF)
		{
    		MeasureDifferentialSerial (pins, value);
		}
        else    
		{
    		MeasureNonDifferentialSerial (pins, value);
		}
    }    
    else // parallel
    {
        if (meas_type == VI_MEASURE_VDIFF)
		{
    		MeasureDifferentialParallel (pins, value);
		}
        else    
		{
    		MeasureNonDifferentialParallel (pins, value);
		}
    }        
}

void VS1K_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
// Wait for measurements to complete, and read results
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          

    double timeout = VS1KPRTimeout->GetCache();
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int instance = (*piter).GetInstance();
        UINT slot    = (*piter).GetBoardSlot();
        UINT channel = (*piter).GetBoardChannel();

        UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

		VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );

        double range;
        if (last_meas_type == VI_MEASURE_I)
		{
            range = VS1KPRMeasureIRange->GetCache (instance);
		}
        else
		{
            range = VS1KPRMeasureVRange->GetCache (instance);
		}

		// Wait for the measurement to finish. This will not work well
        // if the user makes a new measurement before the results of
        // the previous one have been read or cleared. It's a minor hole
        // and it's not worth the effort to plug it.
        bool timedout = VS1Khdw->WaitForMeasureDone(slot, channel, last_meas_type, timeout);

        double result = (timedout ? invalid_value : 
                         VS1Khdw->ReadMeasureAverage(slot, channel, last_meas_type, samples, range));

        if (last_meas_type == VI_MEASURE_THEVENIN) {

            double v20 = result;

            // Now add in the other 20M resistor and run another measurement
            VS1Khdw->ConnectRelMeasShort(slot, channel, true);

            VS1Khdw->StartMeasure1(slot, channel, samples, last_meas_type);
            timedout = VS1Khdw->WaitForMeasureDone(slot, channel, last_meas_type, timeout);
            double v10 = (timedout ? invalid_value : 
                   VS1Khdw->ReadMeasureAverage(slot, channel, last_meas_type, samples, range));

            // Now add in the other 20M resistor and run another measurement
            VS1Khdw->ConnectRelMeasShort(slot, channel, false);

            result = CalculateThevenin(v20, v10);
        }

		//	if we reset this to false, a START / READ / READ sequence causes the second read to be 
		//	a MEASURE and anot a START / READ value
		//
		//	VS1KPRMeasureStarted->SetCache( instance, false );

		measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 

        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}

void VS1K_PR_READ_MEASURE_AVERAGE::ReadStartedDifferentialMeasurement (const utl_IPinML& pins, FloatM1D& value)
// Wait for measurements to complete, and read results
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    double timeout = VS1KPRTimeout->GetCache();
	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
    {
        int instance = (*piter).GetInstance();
        UINT slot    = (*piter).GetBoardSlot();
        UINT channel = (*piter).GetBoardChannel();
		int  ref_instance = (*rpiter).GetInstance();
		UINT ref_slot     = (*rpiter).GetBoardSlot();
		UINT ref_channel  = (*rpiter).GetBoardChannel();

        UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

        double range = VS1KPRMeasureVRange->GetCache (instance);

		// Wait for the measurement to finish. 
        bool timedout = VS1Khdw->WaitForMeasureDone(slot, channel, VI_MEASURE_VDIFF, timeout);
        timedout |= VS1Khdw->WaitForMeasureDone(ref_slot, ref_channel, VI_MEASURE_VDIFF, timeout);

        double result = (timedout ? invalid_value : 
                         VS1Khdw->ReadMeasureAverage(slot, channel, VI_MEASURE_VDIFF, samples, range));
        double ref_result = (timedout ? invalid_value : 
                             VS1Khdw->ReadMeasureAverage(ref_slot, ref_channel, VI_MEASURE_VDIFF, samples, range));

        result -= ref_result;

		//	if we reset this to false, a START / READ / READ sequence causes the second read to be 
		//	a MEASURE and anot a START / READ value
		//
		//	VS1KPRMeasureStarted->SetCache( instance, false );

		measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
		measureInProgress[ ref_instance ] = false;	//	used by GDT for start / read sequences 

        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}

void VS1K_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = VS1KPRTimeout->GetCache();

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;

	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
	{    
		int  instance = (*piter).GetInstance();
		UINT slot     = (*piter).GetBoardSlot();
		UINT channel  = (*piter).GetBoardChannel();
		int  ref_instance = (*rpiter).GetInstance();
		UINT ref_slot     = (*rpiter).GetBoardSlot();
		UINT ref_channel  = (*rpiter).GetBoardChannel();

		// Get settings:   
    	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

        double range = VS1KPRMeasureVRange->GetCache (instance); 

        VS1Khdw->SetMeasureV(slot, channel, range, samples);
        VS1Khdw->SetMeasureV(ref_slot, ref_channel, range, samples);

		// Can't optimize here, since the cache is already set.
		if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0) {
			VS1Khdw->ConnectVM(slot, channel, meas_type);
			VS1Khdw->ConnectVM(ref_slot, ref_channel, meas_type);
		}

        VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
        VS1Khdw->SetMeasureVDelay(ref_slot, ref_channel, VS1K_MV_SAMPLE_PERIOD);
        VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
        VS1KPRMeasureDelay->SetCache (ref_instance, VS1K_MV_SAMPLE_DELAY);

    	// Start the measure on both channels
        UINT slot_ary[2] = { slot, ref_slot };
        UINT chan_ary[2] = { channel, ref_channel };
        UINT sample_ary[2] = { samples, samples };

        VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, 2, meas_type);

        bool timedout = VS1Khdw->WaitForMeasureDone (slot_ary, chan_ary, 2, meas_type, timeout);

		// Read the result:  clean up later, keep variables separate for debug
        double avg = VS1Khdw->ReadMeasureAverage(slot, channel, meas_type, samples, range);
        double refavg = VS1Khdw->ReadMeasureAverage(ref_slot, ref_channel, meas_type, samples, range);

        double result = (timedout ? invalid_value : (avg - refavg));
        
		VS1KPRMeasureStarted->SetCache( instance, false );

        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }    
}

void VS1K_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = VS1KPRTimeout->GetCache();

    for (piter = pins.Begin(); !piter.End(); piter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();
    
    	// Get settings:   
    	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);
        double range;

		VI_MEASURE_TYPE meas_type = VS1KPRMeasureType->GetCache( instance );

        // Run the whole measurement and return the result

        if (meas_type == VI_MEASURE_I) {
            range = VS1KPRMeasureIRange->GetCache (instance);
            VS1Khdw->SetMeasureI(slot, channel, range, samples);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
        }
        else {
            range = VS1KPRMeasureVRange->GetCache (instance); 
            VS1Khdw->SetMeasureV(slot, channel, range, samples);

            VI_MEASURE_TYPE vm_meas_type;

            // Note, for Thevenin this will start the first measurement, the rest is done on read
            if (meas_type == VI_MEASURE_THEVENIN) {

                CONNECT_STATE connect = VS1KPRMSConnect->GetCache (instance);
                VI_CONNECT_MS_MODE mode = VS1KPRMSConnectMode->GetCache (instance);

                if (connect == CONNECT_OFF) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "One measure input must be connected for Thevenin measurement", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                else {
                    if (mode == VI_CONNECT_MS_BOTH) 
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Only one measure input can be connected for Thevenin measurement", 
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    else if (mode == VI_CONNECT_MS_HS)
                        vm_meas_type = VI_MEASURE_MS_HS;
                    else
                        vm_meas_type = VI_MEASURE_MS_LS;
                }
            }

            else
                vm_meas_type = meas_type;

            // Can't optimize here, since the cache is already set.
            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
                VS1Khdw->ConnectVM(slot, channel, vm_meas_type);

            if (meas_type == VI_MEASURE_V_I) {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MI_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
            }
            else {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
            }
        }

        VS1Khdw->StartMeasure1(slot, channel, samples, meas_type);

        bool timedout = VS1Khdw->WaitForMeasureDone (slot, channel, meas_type, timeout);

        double result = (timedout ? invalid_value : 
                         VS1Khdw->ReadMeasureAverage(slot, channel, meas_type, 
                                                     samples, range));

        if (meas_type == VI_MEASURE_THEVENIN) {

            double v20 = result;

            // Now add in the other 20M resistor and run another measurement
            VS1Khdw->ConnectRelMeasShort(slot, channel, true);

            VS1Khdw->StartMeasure1(slot, channel, samples, meas_type);
            timedout = VS1Khdw->WaitForMeasureDone(slot, channel, meas_type, timeout);
            double v10 = (timedout ? invalid_value : 
                   VS1Khdw->ReadMeasureAverage(slot, channel, meas_type, samples, range));

            // Now add in the other 20M resistor and run another measurement
            VS1Khdw->ConnectRelMeasShort(slot, channel, false);

            result = CalculateThevenin(v20, v10);
        }

        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}        


void VS1K_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered differential measurement in parallel mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    double timeout = VS1KPRTimeout->GetCache();
    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;
    		
    int	ary_idx = 0;
    UINT slot_ary[VS1K_MAX_CHANNELS*2];
    UINT chan_ary[VS1K_MAX_CHANNELS*2];
    UINT sample_ary[VS1K_MAX_CHANNELS*2];

	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();
    	int  ref_instance = (*rpiter).GetInstance();
        UINT ref_slot    = (*rpiter).GetBoardSlot();
        UINT ref_channel = (*rpiter).GetBoardChannel();

    	// Get settings:   
    	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);

        // Stuff the info away so we can pass it to start routine, for both pin and ref
        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;

        slot_ary[ary_idx] = ref_slot;
        chan_ary[ary_idx] = ref_channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;

        double range = VS1KPRMeasureVRange->GetCache (instance); 

        VS1Khdw->SetMeasureV(slot, channel, range, samples);
        VS1Khdw->SetMeasureV(ref_slot, ref_channel, range, samples);

		// Can't optimize here, since the cache is already set.
		if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0) {
			VS1Khdw->ConnectVM(slot, channel, meas_type);
			VS1Khdw->ConnectVM(ref_slot, ref_channel, meas_type);
		}

        VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
        VS1Khdw->SetMeasureVDelay(ref_slot, ref_channel, VS1K_MV_SAMPLE_PERIOD);
        VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
        VS1KPRMeasureDelay->SetCache (ref_instance, VS1K_MV_SAMPLE_DELAY);
    }

    // Now start all of the measurements, in parallel
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);

    // Now run through the loop again and read back the data
    bool timedout = VS1Khdw->WaitForMeasureDone (slot_ary, chan_ary, ary_idx, meas_type, timeout);

	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();
        UINT ref_slot    = (*rpiter).GetBoardSlot();
        UINT ref_channel = (*rpiter).GetBoardChannel();

        double range = VS1KPRMeasureVRange->GetCache (instance); 
    	UINT samples = VS1KPRMeasureSamples->GetCache(instance);
		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

        double avg = VS1Khdw->ReadMeasureAverage(slot, channel, meas_type, samples, range);
        double refavg = VS1Khdw->ReadMeasureAverage(ref_slot, ref_channel, meas_type, samples, range);

        double result = (timedout ? invalid_value : (avg - refavg));
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
    }
}        

void VS1K_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel (
	const utl_IPinML& pins, FloatM1D& value)
// Non-triggered non-differential measurement in parallel mode
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = VS1KPRTimeout->GetCache();
    		
    int	ary_idx = 0;
    UINT slot_ary[VS1K_MAX_CHANNELS];
    UINT chan_ary[VS1K_MAX_CHANNELS];
    UINT sample_ary[VS1K_MAX_CHANNELS];
    
    VI_MEASURE_TYPE meas_type;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();

    	// Get settings:   
    	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);

        // Stuff the info away so we can pass it to start routine
        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;

		meas_type = VS1KPRMeasureType->GetCache( instance );

		double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);
        double range;

        // Run the whole measurement and return the result

        if (meas_type == VI_MEASURE_I) {
            range = VS1KPRMeasureIRange->GetCache (instance);
            VS1Khdw->SetMeasureI(slot, channel, range, samples);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
        }
        else {
            range = VS1KPRMeasureVRange->GetCache (instance); 
            VS1Khdw->SetMeasureV(slot, channel, range, samples);

            VI_MEASURE_TYPE vm_meas_type;

            // Note, for Thevenin this will start the first measurement, the rest is done on read
            if (meas_type == VI_MEASURE_THEVENIN) {

                CONNECT_STATE connect = VS1KPRMSConnect->GetCache (instance);
                VI_CONNECT_MS_MODE mode = VS1KPRMSConnectMode->GetCache (instance);

                if (connect == CONNECT_OFF) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "One measure input must be connected for Thevenin measurement", 
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                else {
                    if (mode == VI_CONNECT_MS_BOTH) 
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Only one measure input can be connected for Thevenin measurement", 
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    else if (mode == VI_CONNECT_MS_HS)
                        vm_meas_type = VI_MEASURE_MS_HS;
                    else
                        vm_meas_type = VI_MEASURE_MS_LS;
                }
            }

            else
                vm_meas_type = meas_type;

            // Can't optimize here, since the cache is already set.
            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
                VS1Khdw->ConnectVM(slot, channel, vm_meas_type);

            if (meas_type == VI_MEASURE_V_I) {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MI_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
            }
            else {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
            }
        }
    }

    // Now start all of the measurements, in parallel
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);

    // Now read back the data
    ReadStartedMeasurement(pins, value);
    
}        

double VS1K_PR_READ_MEASURE_AVERAGE::CalculateThevenin (double v20, double v10)
{
    // v20 is the voltage measured with only the 20M load
    // v10 is the voltage measured with the additional 20M load in parallel

    //    std::cout << "v20 = " << v20 << "   v10 = " << v10 << std::endl;

    // Calculate the currents for each measurement
    double i20 = v20 / 20.0e6;
    double i10 = v10 / 10.0e6;

    //    std::cout << "i20 = " << i20 << "   i10 = " << i10 << std::endl;

    // Calculate the deltas
    double deltaV = v20 - v10;
    double deltaI = i10 - i20; // current through 10M is larger

    //    std::cout << "deltaV = " << deltaV << "   deltaI = " << deltaI << std::endl;


    // The DUT series resistance is deltaV/deltaI.  If we ever want to add a way
    // to return it to the user, here it is.
    double rDut = deltaV/deltaI;

    // Next we add the voltage drop across rDut to the measured voltage, yielding the
    // actual output voltage of the DUT.
    double vDut = v20 + (i20 * rDut);

    //    std::cout << "rDut = " << rDut << "   vDut = " << vDut << std::endl;


    return(vDut);
}


class VS1K_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D   
{
public:
    VS1K_PR_READ_MEASURE_SAMPLES (): 
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, UTL_PROPERTY_READ_ONLY) {} 

    void Read 							(const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasurement			(const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedDifferentialMeasurement (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialSerial 		(const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialSerial 	(const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialParallel 	(const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialParallel	(const utl_IPinML& pins, FloatM2D& value);
};    

void VS1K_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
// This function covers the following cases:
// 1. A parallel triggered measurement has been armed. In this case it needs
// to wait and read the results. 
// 2. An immediate measurement in serial mode has been acknowledged. In 
// this case it needs to arm/wait/read one channel at a time.
// 3. An immediate measurement in parallel mode has been acknowledged. In 
// this case it needs to separate the channels in parallel groups and 
// arm/wait/read the groups one at a time.
{
    utl_IPinMLIter	piter;
	VI_MEASURE_TYPE	meas_type;
	bool			LastMeasureStarted = false;
	for (piter = pins.Begin() ; !piter.End() ; piter++) 
	{
		int instance = (*piter).GetInstance();

		meas_type = VS1KPRMeasureType->GetCache( instance );

		if ( VS1KPRMeasureStarted->GetCache( instance ) )		 //	even one true qualifies as started
		{
			LastMeasureStarted = true;
			break;
		}
    }

    // Wait for things to settle
	//
    DelayMan->WaitForSystem();

	if (LastMeasureStarted)
	{
        if (meas_type == VI_MEASURE_VDIFF)
        {
            ReadStartedDifferentialMeasurement (pins, value);
        }
        else
        {
            ReadStartedMeasurement (pins, value);
        }
	}
    else if (VS1KPRMeasureMethod->GetCache() == MEASURE_SERIAL)
    {
        if ( meas_type == VI_MEASURE_VDIFF)
    		MeasureDifferentialSerial (pins, value);
        else    
    		MeasureNonDifferentialSerial (pins, value);
    }    
    else // parallel
    {
        if ( meas_type == VI_MEASURE_VDIFF)
    		MeasureDifferentialParallel (pins, value);
        else    
    		MeasureNonDifferentialParallel (pins, value);
    }        
}

void VS1K_PR_READ_MEASURE_SAMPLES::ReadStartedMeasurement (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);

    double timeout = VS1KPRTimeout->GetCache();

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {
            int 	instance = (*piter).GetInstance();
            UINT 	slot   	 = (*piter).GetBoardSlot();
            int 	channel  = (*piter).GetBoardChannel();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
			double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

			VI_MEASURE_TYPE	last_meas_type = VS1KPRMeasureType->GetCache( instance );

            // FROG this section of code is duplicated in NonDifferentialSerial.  Fix it.

			// Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
            bool timedout = VS1Khdw->WaitForMeasureDone (slot, channel, last_meas_type, timeout);

            // Get all the samples in the capture.
            int read_count = (timedout ? 0 : samples);

            // Destination size is twice as large for MEASURE_V_I
            int capture_size = (last_meas_type == VI_MEASURE_V_I) ? (read_count * 2) : read_count;

            if (capture_size > value_dim)
            {
            	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"The array size is insufficient to store the collected samples.", 
                    *piter,          
                    "Array size", 			FloatS(value_dim),
                    "Collected samples", 	FloatS(capture_size),
                   	__FILE__, __LINE__);
                return;
            }    

            if (last_meas_type == VI_MEASURE_V_I) {

                double vrange = VS1KPRMeasureVRange->GetCache (instance);
                double irange = VS1KPRMeasureIRange->GetCache (instance);

                if (read_count > 0) {

                    // Read both V and I captures into arrays
                    double vdest[read_count], idest[read_count];
                    VS1Khdw->ReadMeasureSamples(slot, channel, VI_MEASURE_V, read_count, vrange, vdest);
                    VS1Khdw->ReadMeasureSamples(slot, channel, VI_MEASURE_I, read_count, irange, idest);

                    // Interleave them in (v,i) pairs into the destination
                    double *ptr = dest, *vptr = vdest, *iptr = idest;
                    double *endptr = dest + capture_size;
                    while (ptr < endptr) {
                        *ptr++ = *vptr++;
                        *ptr++ = *iptr++;
                    }
                }
            }
            else {

                double range;
                if (last_meas_type == VI_MEASURE_I)
                    range = VS1KPRMeasureIRange->GetCache (instance);
                else
                    range = VS1KPRMeasureVRange->GetCache (instance);

                if (read_count > 0)
                    VS1Khdw->ReadMeasureSamples(slot, channel, last_meas_type, read_count, range, dest);
            }

			//	if we reset this to false, a START / READ / READ sequence causes the second read to be 
			//	a MEASURE and anot a START / READ value
			//
			//	VS1KPRMeasureStarted->SetCache( instance, false );

			measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 

			// Pad the destination with the invalid value:
            double *ptr = dest + capture_size;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }
    }    

}

void VS1K_PR_READ_MEASURE_SAMPLES::ReadStartedDifferentialMeasurement (const utl_IPinML& pins, FloatM2D& value)
// There is one measurement per board that has been started. We
// need to wait for it and read the result.
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);

    double timeout = VS1KPRTimeout->GetCache();

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
		for (piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
			!piter.End(); piter++, rpiter++)
        {
            int 	instance = (*piter).GetInstance();
            UINT 	slot   	 = (*piter).GetBoardSlot();
            int 	channel  = (*piter).GetBoardChannel();
			int  	ref_instance= (*rpiter).GetInstance();
			UINT 	ref_slot    = (*rpiter).GetBoardSlot();
			UINT 	ref_channel = (*rpiter).GetBoardChannel();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
			double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

            // FROG this section of code is duplicated in NonDifferentialSerial.  Fix it.

			// Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
            bool timedout = VS1Khdw->WaitForMeasureDone (slot, channel, VI_MEASURE_VDIFF, timeout);
            timedout |= VS1Khdw->WaitForMeasureDone (ref_slot, ref_channel, VI_MEASURE_VDIFF, timeout);

            // Get all the samples in the capture.
            int read_count = (timedout ? 0 : samples);
            int capture_size = read_count;

            if (capture_size > value_dim)
            {
            	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"The array size is insufficient to store the collected samples.", 
                    *piter,          
                    "Array size", 			FloatS(value_dim),
                    "Collected samples", 	FloatS(capture_size),
                   	__FILE__, __LINE__);
                return;
            }    

            double range = VS1KPRMeasureVRange->GetCache (instance);
            
            if (read_count > 0) {

                // Read the pin
                VS1Khdw->ReadMeasureSamples(slot, channel, VI_MEASURE_VDIFF, read_count, range, dest)
                    ;
                // Read the reference pin into a temp array
                double ref_dest[read_count];
                VS1Khdw->ReadMeasureSamples(ref_slot, ref_channel, VI_MEASURE_VDIFF, read_count, range, ref_dest);
                
                // Subtract
                double *ptr = dest, *refptr = ref_dest;
                double *endptr = dest + capture_size;
                while (ptr < endptr) {
                    *ptr++ -= *refptr++;
                }
            }

			//	if we reset this to false, a START / READ / READ sequence causes the second read to be 
			//	a MEASURE and anot a START / READ value
			//
			//	VS1KPRMeasureStarted->SetCache( instance, false );

			measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 
			measureInProgress[ ref_instance ] = false;	//	used by GDT for start / read sequences 

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
            
        }

    }
}

void VS1K_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in serial mode
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = VS1KPRTimeout->GetCache();

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Measure the channels for the current site:
		for (piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
			!piter.End(); piter++, rpiter++)
		{    
			int  	instance 	= (*piter).GetInstance();
			UINT 	slot     	= (*piter).GetBoardSlot();
			UINT 	channel  	= (*piter).GetBoardChannel();
			int  	ref_instance= (*rpiter).GetInstance();
			UINT 	ref_slot    = (*rpiter).GetBoardSlot();
			UINT 	ref_channel = (*rpiter).GetBoardChannel();
            double	*dest    	= stptr + value_dim * (*piter).GetPinIndex();

			// Get settings:   
        	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
			double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

            double range = VS1KPRMeasureVRange->GetCache (instance);

            // Can't optimize here, since the cache is already set.
            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0) {
                VS1Khdw->ConnectVM(slot, channel, meas_type);
                VS1Khdw->ConnectVM(ref_slot, ref_channel, meas_type);
            }
            
            VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
            VS1Khdw->SetMeasureVDelay(ref_slot, ref_channel, VS1K_MV_SAMPLE_PERIOD);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
            VS1KPRMeasureDelay->SetCache (ref_instance, VS1K_MV_SAMPLE_DELAY);

            // Start the measure on both channels
            UINT slot_ary[2] = { slot, ref_slot };
            UINT chan_ary[2] = { channel, ref_channel };
            UINT sample_ary[2] = { samples, samples };

            VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, 2, meas_type);

            bool timedout = VS1Khdw->WaitForMeasureDone (slot_ary, chan_ary, 2, meas_type, timeout);

            // Get all the samples in the capture.
            int read_count = (timedout ? 0 : samples);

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

            // Grab the data for the pin and the reference, and subtract
			if (read_count > 0) {
                double ref_data[read_count];
                VS1Khdw->ReadMeasureSamples(slot, channel, meas_type, read_count, range, dest);
                VS1Khdw->ReadMeasureSamples(ref_slot, ref_channel, meas_type, read_count, range, ref_data);
                double *ptr = dest;
                double *refptr = ref_data;
                double *endptr = dest + read_count;
                while (ptr < endptr)
                  *ptr++ -= *refptr++;
            }

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }    
    }    
}   

void VS1K_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in serial mode
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = VS1KPRTimeout->GetCache();
		
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        {    
        	int  	instance = (*piter).GetInstance();
        	UINT 	slot     = (*piter).GetBoardSlot();
        	UINT 	channel  = (*piter).GetBoardChannel();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();
            
            UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
            double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);
            double range;

			VI_MEASURE_TYPE	meas_type = VS1KPRMeasureType->GetCache( instance );

            // Run the whole measurement and return the result
            if (meas_type == VI_MEASURE_I) {
                range = VS1KPRMeasureIRange->GetCache (instance);
                VS1Khdw->SetMeasureI(slot, channel, range, samples);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
           }
            else {
                range = VS1KPRMeasureVRange->GetCache (instance); 
                VS1Khdw->SetMeasureV(slot, channel, range, samples);

                // Can't optimize here, since the cache is already set.
                if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0)
                    VS1Khdw->ConnectVM(slot, channel, meas_type);
                
                if (meas_type == VI_MEASURE_V_I) {
                    VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MI_SAMPLE_PERIOD);
                    VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
                }
                else {
                    VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
                    VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
                }
            }

            VS1Khdw->StartMeasure1(slot, channel, samples, meas_type);

            // FROG this section of code is duplicated in ReadStartedMeasurement.  Fix it.

            // Wait for the measurement to finish.
            bool timedout = VS1Khdw->WaitForMeasureDone (slot, channel, meas_type, timeout);

            // Get all the samples in the capture.
            int read_count = (timedout ? 0 : samples);

            // Destination size is twice as large for MEASURE_V_I
            int capture_size = (meas_type == VI_MEASURE_V_I) ? (read_count * 2) : read_count;

            if (capture_size > value_dim)
            {
            	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                	"The array size is insufficient to store the collected samples.", 
                    *piter,          
                    "Array size", 			FloatS(value_dim),
                    "Collected samples", 	FloatS(capture_size),
                   	__FILE__, __LINE__);
                return;
            }    

            if (meas_type == VI_MEASURE_V_I) {

                double vrange = VS1KPRMeasureVRange->GetCache (instance);
                double irange = VS1KPRMeasureIRange->GetCache (instance);
                
                if (read_count > 0) {
                    
                    // Read both V and I captures into arrays
                    double vdest[read_count], idest[read_count];
                    VS1Khdw->ReadMeasureSamples(slot, channel, VI_MEASURE_V, read_count, vrange, vdest);
                    VS1Khdw->ReadMeasureSamples(slot, channel, VI_MEASURE_I, read_count, irange, idest);
                    
                    // Interleave them in (v,i) pairs into the destination
                    double *ptr = dest, *vptr = vdest, *iptr = idest;
                    double *endptr = dest + capture_size;
                    while (ptr < endptr) {
                        *ptr++ = *vptr++;
                        *ptr++ = *iptr++;
                    }
                }
            }
            else {
                
                double range;
                if (meas_type == VI_MEASURE_I)
                    range = VS1KPRMeasureIRange->GetCache (instance);
                else
                    range = VS1KPRMeasureVRange->GetCache (instance);
                
                if (read_count > 0)
                    VS1Khdw->ReadMeasureSamples(slot, channel, meas_type, read_count, range, dest);
            }
            
			// Pad the destination with the invalid value:
            double *ptr = dest + capture_size;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }
    }    
}        

void VS1K_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered differential measurement in parallel mode
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int value_dim = value.GetSize(1);

	// Ref pins and iterator:
	utl_IPinMLIter rpiter;
	utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());

    double timeout = VS1KPRTimeout->GetCache();
    VI_MEASURE_TYPE meas_type = VI_MEASURE_VDIFF;
    		
    int	ary_idx = 0;
    UINT slot_ary[VS1K_MAX_CHANNELS*2];
    UINT chan_ary[VS1K_MAX_CHANNELS*2];
    UINT sample_ary[VS1K_MAX_CHANNELS*2];


    for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
         !piter.End(); piter++, rpiter++)
    {            
        int  instance = (*piter).GetInstance();
        UINT slot     = (*piter).GetBoardSlot();
        UINT channel  = (*piter).GetBoardChannel();
        int  ref_instance = (*rpiter).GetInstance();
        UINT ref_slot    = (*rpiter).GetBoardSlot();
        UINT ref_channel = (*rpiter).GetBoardChannel();
        
        // Get settings:   
        UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
        
        // Stuff the info away so we can pass it to start routine
        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;
        
        slot_ary[ary_idx] = ref_slot;
        chan_ary[ary_idx] = ref_channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;
        
        double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);
        
        double range = VS1KPRMeasureVRange->GetCache (instance); 

        VS1Khdw->SetMeasureV(slot, channel, range, samples);
        VS1Khdw->SetMeasureV(ref_slot, ref_channel, range, samples);

 		// Can't optimize here, since the cache is already set.
		if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0) {
			VS1Khdw->ConnectVM(slot, channel, meas_type);
			VS1Khdw->ConnectVM(ref_slot, ref_channel, meas_type);
		}

        VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
        VS1Khdw->SetMeasureVDelay(ref_slot, ref_channel, VS1K_MV_SAMPLE_PERIOD);
        VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
        VS1KPRMeasureDelay->SetCache (ref_instance, VS1K_MV_SAMPLE_DELAY);
    }

    // Now start all of the measurements, in parallel
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);

    // Now run through the loop again and read back the data
    bool timedout = VS1Khdw->WaitForMeasureDone (slot_ary, chan_ary, ary_idx, meas_type, timeout);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
    	data_ref.GetPointers(stptr, spptr);

	    // Read the channels for the current site:
        for (piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
             !piter.End(); piter++, rpiter++)
            {
            int 	instance = (*piter).GetInstance();
            UINT 	slot   	 = (*piter).GetBoardSlot();
            int 	channel  = (*piter).GetBoardChannel();
            UINT ref_slot    = (*rpiter).GetBoardSlot();
            UINT ref_channel = (*rpiter).GetBoardChannel();
            double	*dest    = stptr + value_dim * (*piter).GetPinIndex();

            UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);
            double range = VS1KPRMeasureVRange->GetCache (instance); 
			double invalid_value = VS1KPRInvalidMeasureValue->GetCache (instance);

            // Get all the samples in the capture.
            int read_count = (timedout ? 0 : samples);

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

            // Grab the data for the pin and the reference, and subtract
			if (read_count > 0) {
                double ref_data[read_count];
                VS1Khdw->ReadMeasureSamples(slot, channel, meas_type, read_count, range, dest);
                VS1Khdw->ReadMeasureSamples(ref_slot, ref_channel, meas_type, read_count, range, ref_data);
                double *ptr = dest;
                double *refptr = ref_data;
                double *endptr = dest + read_count;
                while (ptr < endptr)
                  *ptr++ -= *refptr++;
            }

			// Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while (ptr < endptr) 
            	*ptr++ = invalid_value;
        }
    }    
}


void VS1K_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel (
	const utl_IPinML& pins, FloatM2D& value)
// Non-triggered non-differential measurement in parallel mode
{
    utl_IPinMLIter piter;
    		
    int	ary_idx = 0;
    UINT slot_ary[VS1K_MAX_CHANNELS];
    UINT chan_ary[VS1K_MAX_CHANNELS];
    UINT sample_ary[VS1K_MAX_CHANNELS];
    
    VI_MEASURE_TYPE meas_type;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {    
    	int  instance = (*piter).GetInstance();
    	UINT slot     = (*piter).GetBoardSlot();
    	UINT channel  = (*piter).GetBoardChannel();

    	// Get settings:   
    	UINT   samples 		 = VS1KPRMeasureSamples->GetCache(instance);

        // Stuff the info away so we can pass it to start routine
        slot_ary[ary_idx] = slot;
        chan_ary[ary_idx] = channel;
        sample_ary[ary_idx] = samples;
        ary_idx++;

        double range;

		meas_type = VS1KPRMeasureType->GetCache( instance );

        // Run the whole measurement and return the result

        if (meas_type == VI_MEASURE_I) {
            range = VS1KPRMeasureIRange->GetCache (instance);
            VS1Khdw->SetMeasureI(slot, channel, range, samples);
            VS1KPRMeasureDelay->SetCache (instance, VS1K_MI_SAMPLE_DELAY);
        }
        else {
            range = VS1KPRMeasureVRange->GetCache (instance); 
            VS1Khdw->SetMeasureV(slot, channel, range, samples);

            // Can't optimize here, since the cache is already set.
            if ((VS1KDebug & VS1K_DEBUG_METER_INTERNAL) == 0) 
                VS1Khdw->ConnectVM(slot, channel, meas_type);

            if (meas_type == VI_MEASURE_V_I) {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
            }
            else {
                VS1Khdw->SetMeasureVDelay(slot, channel, VS1K_MV_SAMPLE_PERIOD);
                VS1KPRMeasureDelay->SetCache (instance, VS1K_MV_SAMPLE_DELAY);
            }
        }
    }

    // Now start all of the measurements, in parallel
    VS1Khdw->StartMeasure(slot_ary, chan_ary, sample_ary, ary_idx, meas_type);

    // Now read back the data
    ReadStartedMeasurement(pins, value);

}


class VS1K_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    VS1K_PR_WAIT (): 
    	UTL_PROPERTY_BOOL_PM1D (
        	VI_PR_WAIT, UTL_PROPERTY_WITHOUT_CACHE, VS1K_MAX_CHANNEL_NUM, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value) 
    {
        double timeout = VS1KPRTimeout->GetCache();   

        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
			int  instance	= (*piter).GetInstance();
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel    = (*piter).GetBoardChannel();

			VI_MEASURE_TYPE	meas_type = VS1KPRMeasureType->GetCache( instance );

            *viter = VS1Khdw->WaitForMeasureDone(slot, channel, meas_type, timeout);
        }
    }
};



////////////////////////////////////////////////////////////////////////////////
// Rails

class VS1K_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_VRAIL_MAX (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MAX, 
                                 UTL_PROPERTY_CACHE_ONLY,
                                 VS1K_MAX_CHANNEL_NUM, 
                                 VS1K_MAX_VOLTAGE) {}
    
} *VS1KPRVRailMax;

class VS1K_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VS1K_PR_VRAIL_MIN (): 
        UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MIN, 
                                 UTL_PROPERTY_CACHE_ONLY,
                                 VS1K_MAX_CHANNEL_NUM, 
                                 VS1K_MIN_VOLTAGE) {}
    
} *VS1KPRVRailMin;


////////////////////////////////////////////////////////////////////////////////
// Initialize
class VS1K_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    VS1K_PR_INITIALIZE (): 
    	UTL_PROPERTY_INT_PINML (VI_PR_INITIALIZE, UTL_PROPERTY_WITHOUT_VALIDATE) {}


    void Write (const utl_IPinML& pins, const int& value) 
    // Note that this will initialize slots, i.e. unwanted channels may
    // be initialized, but that's not a big deal. What's more important
    // is to get the cache of those channels to match.
    {
    	bool slot_initialized [OEM_TOTAL_SLOTS];
    	bzero (slot_initialized, sizeof(slot_initialized));

//	#define	INIT_TIMING
#ifdef	INIT_TIMING
		int	idx = 0;
		timeval		intervalTimers[ 10 ];
		gettimeofday( &intervalTimers[ idx++ ], NULL );
#endif

        utl_IPinMLIter piter;
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            UINT slot = (*piter).GetBoardSlot();

            if (!slot_initialized[slot])
            { 
              // Initialize the HW:
              if (!VS1Khdw->Initialize(slot)) {
                  UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                                   "VS1K Initialization failed", 
                                   HWTypeVS1K, "Slot", IntS(slot), __FILE__, __LINE__);
              }
              slot_initialized [ slot ] = true;
			  connectedToCalbus[ slot ] = false;

              // Update the cache for all channels of the slot:
              int instance = (*piter).GetInstance();
              int last_instance = (instance | 0xf) + 1;
              for (int idx = (instance & 0xfff0); idx < last_instance; idx++)
                {
                    VS1KPRSwitchMode->SetCache (idx, VI_SWITCH_AUTO);
                    VS1KPRConnectPath->SetCache (idx, UTL::VI_DISCONNECTED);
                    VS1KPRHSConnectMode->SetCache (idx, VI_MODE_LOCAL);
                    // VS1KPRLSConnectMode->SetCache (idx, VI_MODE_REMOTE); // not used
                    VS1KPRMSConnect->SetCache (idx, CONNECT_OFF);
                    VS1KPRMSConnectMode->SetCache (idx, VI_CONNECT_MS_BOTH);
                    VS1KPRGateState->SetCache (idx, VI_GATE_OFF_LOZ);
                    VS1KPRGuardDisconnectMode->SetCache(idx, VI_GUARD_FLOATING);

                    VS1KPRVForce->SetCache (idx, VS1K_INIT_VFORCE);
                    VS1KPRVForceRange->SetCache (idx, VS1K_INIT_VRANGE);
                    VS1KPRMeasureVRange->SetCache (idx, VS1K_INIT_MVRANGE);
                    VS1KPRMeasureIRange->SetCache (idx, VS1K_INIT_MIRANGE);

                    //VS1KPRVClampMin->SetCache (idx, VS1K_INIT_VCLAMP_MIN);
                    //VS1KPRVClampMax->SetCache (idx, VS1K_INIT_VCLAMP_MAX);

                    VS1KPRForceType->SetCache (idx, VI_FORCE_V);
		    
                    //VS1KPRIForce->SetCache (idx, VS1K_INIT_IRANGE);
                    //VS1KPRIForceRange->SetCache (idx, VS1K_INIT_IRANGE);
                    //VS1KPRIClampMin->SetCache (idx, VS1K_INIT_ICLAMP_MIN); 
                    //VS1KPRIClampMax->SetCache (idx, VS1K_INIT_ICLAMP_MAX);  

                    VS1KPRInvalidMeasureValue->SetCache (idx, UTL_FAIL_VALUE);
					lastMeasureType[ idx ] = VI_MEASURE_UNDEFINED;
                    VS1KPRMeasureType->SetCache (idx, VI_MEASURE_UNDEFINED); 
                    VS1KPRMeasureMode->SetCache (idx, VI_MEASURE_AVERAGE);
                    VS1KPRMeasureSamples->SetCache (idx, 128);
                    VS1KPRMeasureDelay->SetCache (idx, VS1K_MV_SAMPLE_DELAY);
                    VS1KPRMeasureFilterType->SetCache(idx, VI_FILTER_BYPASS);
                    VS1KPRReadMeasureAverage->SetCache (idx, 0);
                    
					VS1KPRBandwidthFrequency->SetCache (idx, VS1K_MIN_BANDWIDTH);
                    VS1KPRCompensationVType	->SetCache (idx, VI_COMP_MIN_OVERSHOOT);
                    VS1KPRChargeWaitThreshold->SetCache(idx, 0.5);
					VS1KPRMeasureStarted	->SetCache( idx, false );

					measureInProgress[ instance ] = false; 		//	used by GDT for start / read sequences 

                }
            }    

        }   

#ifdef	INIT_TIMING
		gettimeofday( &intervalTimers[ idx++ ], NULL );

		int		val		= 1;
		double 	timeVal =  0.0;
		for ( val; val < idx; val++ )
		{
			timeVal =  (double)( intervalTimers[ val ].tv_sec - intervalTimers[ val - 1 ].tv_sec ) +
						( (double)( intervalTimers[ val ].tv_usec - intervalTimers[ val - 1 ].tv_usec ) * 1e-6 ); 

			printf( "\t $$$$$$$$$$ Time %d : %.6f\n", val, timeVal );
		}
		timeVal =  (double)( intervalTimers[ val - 1 ].tv_sec - intervalTimers[ 0 ].tv_sec ) +
					( (double)( intervalTimers[ val - 1 ].tv_usec - intervalTimers[ 0 ].tv_usec ) * 1e-6 ); 
		printf( "\t $$$$$$$$$$ Total Time : %.6f\n", timeVal );
#endif

    }
};


////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
////////////////////////////////////////////////////////////////////////////////

// Allow HF and LF, or HF only.  Note that VS1K gangs the force and sense relays 
// on the instrument; there is no Kelvin here.
// And we don't talk to the ABUS at all, though we'll keep the name for consistency
// with other instruments
enum VS1K_ABUS_CONNECTION_ID
{
    VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HFLF,
    VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HF
};

class VS1K_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VS1K_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, 
                                                              UTL_PROPERTY_READ_ONLY) 
    {
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

//This is lifted verbatim from hvvi -- looks handy
void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
{
    printf ("Connect query struct: %s\n", note);
    printf ("Path: , Mode: \n");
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

void VS1K_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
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
    
    // The instrument supports only the calbus -- allow connections independently, or both
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int      instance  = (*piter).GetInstance();
        UINT     slot      = (*piter).GetBoardSlot();
        int      channel   = (*piter).GetBoardChannel();
        int      pinIndex  = (*piter).GetPinIndex();
        SITE     site = (*piter).GetSite();

        // Note, we don't have to test query.Path here since INSTRUMENT is the only legal one,
        // and we validated it above

        switch (query.Mode)
        {
            case SYS_VI_MODE_LOCAL:
            {
                query.ConnectionNum[site][pinIndex] = 2;
                query.ConnectionPoints[site][pinIndex][1]  = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pinIndex][1]      = VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                query.ConnectionPoints[site][pinIndex][2]  = UTL_CALBUS_HF;
                query.ConnectionID[site][pinIndex][2]      = VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                break;
            }
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                "Invalid connect mode specified",  
                                *(VIPropMan->GetCurrentPins()), NO_SITES, 
                                "Mode", query.Mode, __FILE__, __LINE__); 
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class VS1K_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    VS1K_PR_ABUS_CONNECT_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (
            VI_PR_ABUS_CONNECT_SETUP,
            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)) 
    {
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};


void VS1K_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    double settlingTime = 0;
    int numPins = pins.GetNumPins();
    switch (setup.Task)
    {
        case UTL_ABUS_CONNECT_TASK:
        {
            // Now do our work
            utl_IPinMLIter  		piter;
            utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
#if 0
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int		instance = (*piter).GetInstance();
				UINT    slot     = (*piter).GetBoardSlot();

				//	all channels on the board that includes this channel need to be checked
				//
				int	  firstBoardChan	= (( instance / VS1K_NUM_CHANNELS) * VS1K_NUM_CHANNELS);
				for ( int chan = 0, bdChan = firstBoardChan; chan < VS1K_NUM_CHANNELS; chan++, bdChan++ )
				{
					double	vforce = VS1KPRVForce->GetCache ( bdChan );
					if ( vforce > MAX_CALBUS_VOLTAGE )
					{
						UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
									"Can not connect ABUS - force voltage too high", *piter, 
									"Forcing Voltage", 	FloatS( vforce ),
									"Max Voltage", 		FloatS( MAX_CALBUS_VOLTAGE ),
									"Channel",			IntS( instance ),
									__FILE__, __LINE__);
						return;
					}
				}
			}
#endif

            // First gate the channel(s) off
            VS1K_PR_CONNECT_SETUP::TemporaryGate(pins, VI_GATE_OFF_LOZ);

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int  instance = (*piter).GetInstance();
                UINT slot     = (*piter).GetBoardSlot();
                UINT channel  = (*piter).GetBoardChannel();

                switch (*iditer)
                {
                    case VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
					{
                        // FROG fix this - should only do syscalbus once per slot
                        VS1Khdw->ConnectSysCalbus(slot, true, true);
                        // FROG we don't use REL_CAL_LO at all.  Probably want to fix this in the query.
                        VS1Khdw->ConnectChanCalbus(slot, channel, true, false);

						connectedToCalbus[ slot ] = true;
                        break;
					}

                    case VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HF:
					{
                        // FROG fix this - should only do syscalbus once per slot
                        VS1Khdw->ConnectSysCalbus(slot, true, false);
                        VS1Khdw->ConnectChanCalbus(slot, channel, true, false);

						connectedToCalbus[ slot ] = true;
                        break;
					}

                    default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Unsupported ABUS connection", 
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

                }
            }

            // Now gate the channel(s) back on
            VS1K_PR_CONNECT_SETUP::TemporaryGate(pins, VI_GATE_ON);
        }   
        break;

        case UTL_ABUS_DISCONNECT_TASK:
    	{

            // First gate the channel(s) off
            VS1K_PR_CONNECT_SETUP::TemporaryGate(pins, VI_GATE_OFF_LOZ);

            // Now do our work
            utl_IPinMLIter 			piter;
            utl_IRUnsignedM1DIter 	iditer (setup.ConnectionID, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int		instance = (*piter).GetInstance();
                UINT 	slot   	 = (*piter).GetBoardSlot();
                int 	channel	 = (*piter).GetBoardChannel();
		
                switch (*iditer)
                {
                    case VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                    case VS1K_ABUS_CONNECTION_CALBUS_LOCAL_HF:
					{
                        VS1Khdw->DisconnectSysCalbus(slot);
                        VS1Khdw->DisconnectChanCalbus(slot, channel);

						connectedToCalbus[ slot ] = false;
                        break;
					}
                    default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Unsupported ABUS connection", 
                                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

                }
            }
            // Now gate the channel(s) back on
            VS1K_PR_CONNECT_SETUP::TemporaryGate(pins, VI_GATE_ON);

            }
            break;    

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			    "Unsupported ABUS connect task", 
			    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

}

class VS1K_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VS1K_PR_TRIGGER_CONNECT():
        UTL_PROPERTY_STRUCT_PINML(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_CACHE_ONLY) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
    {
        const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
        
        switch (st.Task) 
        {
            case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
                return true;

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Triggers are not supported by VS1K.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
        }
    }

    bool Validate(int hwtype_id, int pin_index, UTL_GENERIC_STRUCT const &value) const
    {
        const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
        
        switch (st.Task) 
        {
            case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
                return true;

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Triggers are not supported by VS1K.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// Non-property stuff

// Constructor:
VS1K_DRIVER::VS1K_DRIVER (void):
  UTL_DRIVER ("vs1k", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register the HW types:
  HWTypeVS1K	= RegisterHardwareType ("VS1K");
}

// destructor:
VS1K_DRIVER::~VS1K_DRIVER (void)
{
    if ( VS1Khdw != NULL )
	{
		delete VS1Khdw;
		VS1Khdw = NULL;
	}
}

// Board IDs:
void VS1K_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
	OkayToUnload = true;
	UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "VS1K");

	vs1kSerialNumberBySlot.clear();
	if ( ! OkayToUnload )
	{
		//	std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

		LTXC::Core::TesterBusIf testerBusIf;
	  	LTXC::Core::TesterBus::InstrumentTable			  			&instTable = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	  	LTXC::Core::TesterBus::UserSystemTranslator 		  const	&translator 	( testerBusIf.getUserSystemTranslator() 	);
	  	LTXC::Core::TesterBus::InstrumentTable::InstrBaseList const &instruments	( instTable.getInstruments() 				);
		std::string 										  const &systemType		( testerBusIf.getSystemConfiguratorName() 	);

	  	if ( systemType.compare("Xseries") == 0 ) 
	  	{
			LTXC::Cosmos::BitMask const 												&xseriesSlots(instTable.getLabeledSlots("Xseries"));
		  	for (LTXC::Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator 	itrInstr(instruments.begin()), iEnd(instruments.end()); itrInstr != iEnd; ++itrInstr) 
		  	{
			  	LTXC::Core::InstrumentBase *const 	instBase( *itrInstr );
				int									slotTB  ( instBase->getSlotId() 			   );	//	1 based
				short								slotUTL ( translator.system2userSlot( slotTB ) );	//	1 based
				LTXC::Core::InstrumentId const 		&instID ( instBase->getId() 				   );
	
				std::string 	const	&boardName  ( instID.getName() );
				if ( boardName.compare( "VS1K" ) == 0 )
				{
                                    //SPR188783 and SPR188785. Remove the PNrevision, PNprefix and PNnumber variables, they are not used
					std::string				serial      ( instID.serialNum() );

#if 0
					std::cout << "\t ####### boardName     : " << boardName << std::endl;
					std::cout << "\t         slot   number : " << slotTB 	<< std::endl;
					std::cout << "\t         serial number : " << serial 	<< std::endl;
#endif

					if ( LtxSoftwareUnitTest )
					{
						serial = "123456" ;
					}
					vs1kSerialNumberBySlot[ slotTB ] = serial;
				}
		  	}
#if 0
			typedef std::map< int, std::string >::const_iterator ISIter;
			std::cout << std::endl;
			for ( ISIter loop = vs1kSerialNumberBySlot.begin(); loop != vs1kSerialNumberBySlot.end(); ++loop )
			{
				std::cout << "\t ##### slot : " << loop->first << " : serial : " << loop->second << std::endl;
			}
			std::cout << std::endl;
#endif
	  	}
  	}
}

// Driver initialization:
void VS1K_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
    if (driver_mode == UTL_DRIVER_MODE_RUNTIME)
      {
          // Register the resource descriptors:
      	VS1KResDes = new UTL_RESOURCE_DESCRIPTOR("VS1K", VS1K_NUM_CHANNELS, 1, 1, EVc_AnalogPin, PINTYPE_POWER_PIN );

      	UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = HWTypeVS1K;
        boardInfo.BoardName    = "VS1K";
        boardInfo.PartNumber   = "974-1309";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        VS1KResDes->AddHardwareType( HWTypeVS1K, boardInfo );

      	std::vector< std::string > vs1kPrefixes;
      	vs1kPrefixes.push_back( "VI" );
      	VS1KResDes->SetPrefixes( vs1kPrefixes );

          RegisterResource (VS1KResDes);
      }

    // 3pdi interface for DCV, not used
    // RegisterProperty( new VS1K_DCV_DISPATCH( VI_PR_DCV_DISPATCH,
    //                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY +
    //                     UTL_PROPERTY_WITHOUT_CACHE +
    //                     UTL_PROPERTY_WITHOUT_VALIDATE +
    //                     UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS +
    //                     UTL_PROPERTY_WITHOUT_GLOBAL_SS +
    //                     UTL_PROPERTY_WITHOUT_LOCAL_SS)));
    
    // Register properties:
    RegisterProperty (VS1KPRConfigV 	= new VS1K_PR_CONFIG_V()); 
    RegisterProperty (VS1KPRConfigMode 	= new VS1K_PR_CONFIG_MODE()); 
    RegisterProperty (new VS1K_PR_CONFIG_SETUP()); 

    RegisterProperty (VS1KPRSwitchMode 		= new VS1K_PR_SWITCH_MODE()); 
    RegisterProperty (VS1KPRConnectPath 	= new VS1K_PR_CONNECT_PATH()); 
    RegisterProperty (VS1KPRHSConnectMode 	= new VS1K_PR_HS_CONNECT_MODE()); 
    //    RegisterProperty (VS1KPRLSConnectMode 	= new VS1K_PR_LS_CONNECT_MODE()); 
    RegisterProperty (VS1KPRMSConnect 	    = new VS1K_PR_MS_CONNECT()); 
    RegisterProperty (VS1KPRMSConnectMode 	= new VS1K_PR_MS_CONNECT_MODE()); 
    RegisterProperty (VS1KPRGuardDisconnectMode	= new VS1K_PR_GUARD_DISCONNECT_MODE()); 
    RegisterProperty (VS1KPRGateState 		= new VS1K_PR_GATE_STATE()); 
    RegisterProperty (VS1KPRGateMode 		= new VS1K_PR_GATE_MODE()); 
    RegisterProperty (VS1KPRAccuracy 		= new VS1K_PR_ACCURACY()); 
    RegisterProperty (new VS1K_PR_CONNECT_SETUP()); 

    RegisterProperty (VS1KPRVForce		= new VS1K_PR_VFORCE(VI_PR_VFORCE, VS1K_INIT_VFORCE));
    RegisterProperty (VS1KPRVForceRange 	= new VS1K_PR_VRANGE(VI_PR_VFORCE_RANGE, 
								     VS1K_INIT_VRANGE));
    RegisterProperty (VS1KPRMeasureVRange 	= new VS1K_PR_VRANGE(VI_PR_MEASURE_VRANGE,
								     VS1K_INIT_MVRANGE));

    RegisterProperty (VS1KPRMeasureIRange 	= new VS1K_PR_IRANGE(VI_PR_MEASURE_IRANGE,
								     VS1K_INIT_MIRANGE));
    RegisterProperty (VS1KPRForceType 		= new VS1K_PR_FORCE_TYPE());

    RegisterProperty (new VS1K_PR_FORCEV_SETUP());

    RegisterProperty (VS1KPRInvalidMeasureValue	= new VS1K_PR_INVALID_MEASURE_VALUE());
    RegisterProperty (VS1KPRMeasureType     	= new VS1K_PR_MEASURE_TYPE());
    RegisterProperty (VS1KPRMeasureStarted    	= new VS1K_PR_MEASURE_STARTED());
    RegisterProperty (VS1KPRMeasureMode     	= new VS1K_PR_MEASURE_MODE());
    RegisterProperty (VS1KPRMeasureSamples  	= new VS1K_PR_MEASURE_SAMPLES());
    RegisterProperty (VS1KPRMeasureDelay    	= new VS1K_PR_MEASURE_DELAY());    
    RegisterProperty (VS1KPRMeasureFilterType 	= new VS1K_PR_MEASURE_FILTER_TYPE());
    RegisterProperty (VS1KPRMeasureFilterFreq 	= new VS1K_PR_MEASURE_FILTER_FREQUENCY());
    RegisterProperty (VS1KPRMeasureMethod   	= new VS1K_PR_MEASURE_METHOD());  
    RegisterProperty (new VS1K_PR_MEASURE_SETUP ());
    RegisterProperty (new VS1K_PR_MEASURE_INITIALIZE ());
    RegisterProperty (new VS1K_PR_MEASURE_CLEAR ());
    RegisterProperty (new VS1K_PR_READ_MEASURE_COUNT ());  
    RegisterProperty (VS1KPRReadMeasureAverage = new VS1K_PR_READ_MEASURE_AVERAGE ());  
    RegisterProperty (new VS1K_PR_READ_MEASURE_SAMPLES ());  

    RegisterProperty (VS1KPRCompensationVType 	= new VS1K_PR_COMPENSATIONV_TYPE()); 
	RegisterProperty (VS1KPRCompensationVCLoad 	= new VS1K_PR_COMPENSATIONV_CLOAD());
    RegisterProperty (new VS1K_PR_BANDWIDTHV_SETUP ()); 
    RegisterProperty (new VS1K_PR_DEFAULT_BANDWIDTH ()); 
    RegisterProperty (VS1KPRBandwidthFrequency = new VS1K_PR_BANDWIDTH_FREQUENCY ()); 

    RegisterProperty (VS1KPRTimeout = new VS1K_PR_TIMEOUT()); 
    RegisterProperty (new VS1K_PR_WAIT());
    RegisterProperty (new VS1K_PR_WAIT_FOR_CHARGE());
    RegisterProperty (new VS1K_PR_DUTY_CYCLE_CREDIT());

    RegisterProperty (VS1KPRVRailMax = new VS1K_PR_VRAIL_MAX()); 
    RegisterProperty (VS1KPRVRailMin = new VS1K_PR_VRAIL_MIN()); 

    RegisterProperty (VS1KPRChargeWaitThreshold = new VS1K_PR_CHARGE_WAIT_THRESHOLD());
    RegisterProperty (new VS1K_PR_ALARM_STATUS());  
    RegisterProperty (new VS1K_PR_INITIALIZE());

    RegisterProperty (new VS1K_PR_ABUS_CONNECT_QUERY());
    RegisterProperty (new VS1K_PR_ABUS_CONNECT_SETUP());

    RegisterProperty (new VS1K_PR_TRIGGER_CONNECT());
  
    // Get managers:
    VIPropMan 	= GetPropertyManager();
    DelayMan	= GetDelayManager();

    // Instantiate the hardware interface
    VS1Khdw = new VS1K_HARDWARE();

	// register diag properties
	VS1KIsDiag = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;
	if (VS1KIsDiag)
		RegisterDiagProperties(VS1K_NUM_CHANNELS);

    // Register the GDTs:
    RegisterGDTInstrument (new VS1K_GDT_Instrument(HWTypeVS1K));

	PowerUpBulkInit( true );
}

void VS1K_DRIVER::PowerUpBulkInit( bool init )
{
	if ( VS1KResDes != NULL )
	{
		for ( int instance = 0; instance < VS1K_MAX_CHANNEL_NUM; instance += VS1K_NUM_CHANNELS )
		{
			int		vs1kRes   	= VS1KResDes->GetResource( instance );
#if 0
			bool	installed 	= VS1KResDes->IsResourceInstalled( vs1kRes );
#else
			bool	installed 	= true;
#endif
			if ( installed && ! LtxSoftwareUnitTest )
			{
				int		slot 		= 0;
				int		chan 		= 0;
				VS1KResDes->GetSlotAndChannel(vs1kRes, slot, chan);
				if ( (slot > 0) && (chan > 0) )
				{
					if ( init )
					{
						VS1Khdw->InitTemperatureSensors( slot, VS1K_TEMPERATURE_LIMIT_MIN, VS1K_TEMPERATURE_LIMIT_MAX );
						VS1Khdw->PowerUpBulk( slot );
					}
					else
					{
						VS1Khdw->SetBulk  ( slot, 0, 0 );
						VS1Khdw->PowerBulk( slot, false);
					}
				}
			}
		}
	}
}

void VS1K_DRIVER::InitializeHardware( void )
{
	if ( VS1KResDes != NULL )
	{
		for ( int instance = 0; instance < VS1K_MAX_CHANNEL_NUM; instance += VS1K_NUM_CHANNELS )
		{
			int		vs1kRes   	= VS1KResDes->GetResource( instance );
#if 0
			bool	installed 	= VS1KResDes->IsResourceInstalled( vs1kRes );
#else
			bool	installed 	= true;
#endif
			if ( installed && ! LtxSoftwareUnitTest )
			{
				int		slot 		= 0;
				int		chan 		= 0;
				VS1KResDes->GetSlotAndChannel(vs1kRes, slot, chan);
				if ( (slot > 0) && (chan > 0) )
				{
					VS1Khdw->Initialize( slot );
				}
			}
		}
	}
}

void VS1K_DRIVER::ResetSlots( void )
{
	if ( VS1KResDes != NULL )
	{
		for ( int instance = 0; instance < VS1K_MAX_CHANNEL_NUM; instance += VS1K_NUM_CHANNELS )
		{
			int		vs1kRes   	= VS1KResDes->GetResource( instance );
#if 0
			bool	installed 	= VS1KResDes->IsResourceInstalled( vs1kRes );
#else
			bool	installed 	= true;
#endif
			if ( installed && ! LtxSoftwareUnitTest )
			{
				int		slot 		= 0;
				int		chan 		= 0;
				VS1KResDes->GetSlotAndChannel(vs1kRes, slot, chan);
				if ( (slot > 0) && (chan > 0) )
				{
					VS1Khdw->ResetSlot( slot, true, false );
				}
			}
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void	VS1K_DRIVER::InitializeEntirePropertyCache ()
{
    for ( int idx = 0 ; idx < GetPropertiesNum() ; idx++ )
	{
        if ( GetProperty (idx) )
		{
            GetProperty (idx)->InitializeCache();
		}
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_DRIVER::GetSerialNum()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
std::string VS1K_DRIVER::GetSerialNumber ( unsigned int slot )
{
    return vs1kSerialNumberBySlot[slot];
}

//
// Events processing:
void VS1K_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
  //  here are the legal values, stolen from UTLDriverCommon.h
  //  UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD,
  //  UTL_DRIVER_EVENT_PROGRAM_PINMAP, // Called at end of Adapterboard resolve
  //  UTL_DRIVER_EVENT_PROGRAM_POST_LOAD,
  //  UTL_DRIVER_EVENT_PROGRAM_START,
  //  UTL_DRIVER_EVENT_END_OF_TEST,
  //  UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD,
  //  UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD,
  //  UTL_DRIVER_EVENT_POWER_CYCLED,
  //  UTL_DRIVER_GLOBAL_STORED_STATE_OPENED,
  //  UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED,
  //  UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED,
  //  UTL_DRIVER_MESSAGE_SYNCBUS_FREE,
  //  UTL_DRIVER_EVENT_POST_INITIALIZE
{
  	switch (driver_event)
  	{
    	case UTL_DRIVER_EVENT_POWER_CYCLED:
		{
			PowerUpBulkInit( true );

			// Initialize all the cache:
			InitializeEntirePropertyCache();
			break;
		}
        
    	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
		{
			InitializeHardware();

			// Initialize all the cache:
			InitializeEntirePropertyCache();
			break;
		}
        
    	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
		{
			ResetSlots();  // opens output relays

			// Initialize all the cache:
			InitializeEntirePropertyCache();
			break;
		}
    }
}


// Driver instantiation:
extern "C" UTL_DRIVER* get_vs1k_driver_instance()
{
    if (!VS1KDriver)
        VS1KDriver = new VS1K_DRIVER();

    return VS1KDriver;
}

/////////////////////////////////////////////////////////////////////////////////////
//
//		GDT class specialization
//
/////////////////////////////////////////////////////////////////////////////////////
//
bool	VS1K_GDT_Instrument::MeasurementInProgress( void ) 
{ 

	//	return true;

	//	std::cout <<  "\t ####  MeasurementInProgress :" ;

	for (int idx = 0; idx < VS1K_MAX_CHANNEL_NUM + 1; idx++ )
	{
		if ( measureInProgress[ idx ] )
		{
			return	true;
		}
	}
	return false; 
}

// GDT Initialize
//
void VS1K_GDT_Instrument::InitializeSpecific (void)
{
    // Register the panel:
    RegisterPanel ("vs1k", VI_GDT_PANEL_MAIN, 
		   new UTL_GDT_PANEL ("GDT_VS1K_Link", "VS1K.xml", "VS1K", GetHardwareType()));

	// Load force type enum
	LoadEnum (VI_GDT_PR_FORCE_TYPE,		0,	"VI_FORCE_V",		VI_FORCE_V);
	//	LoadEnum (VI_GDT_PR_FORCE_TYPE,		1,	"VI_FORCE_I",		VI_FORCE_I);

	// Load connect path enum
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT);	
    //	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	1,	"VI_TO_ABUS",  			VI_TO_ABUS);
	LoadEnum (VI_GDT_PR_CONNECT_PATH, 	1,	"VI_DISCONNECTED",		UTL::VI_DISCONNECTED);

	// Load	connect mode HS enum
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_HS, 2,	"VI_MODE_THROUGH",		VI_MODE_THROUGH);

	// Load	connect mode MS enum
	LoadEnum (VI_GDT_PR_CONNECT_MODE_MS, 0,	"VI_CONNECT_MS_HS",  			VI_CONNECT_MS_HS);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_MS, 1,	"VI_CONNECT_MS_LS",				VI_CONNECT_MS_LS);
	LoadEnum (VI_GDT_PR_CONNECT_MODE_MS, 2,	"VI_CONNECT_MS_BOTH",			VI_CONNECT_MS_BOTH);

	// Load connect LS mode enums
    //	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_LOCAL",  		VI_MODE_LOCAL);
    //	LoadEnum (VI_GDT_PR_CONNECT_MODE_LS, 1,	"VI_MODE_REMOTE",		VI_MODE_REMOTE);

	// Load gate state enum
	LoadEnum (VI_GDT_PR_GATE_STATE,		0,	"VI_GATE_ON",			VI_GATE_ON);
	LoadEnum (VI_GDT_PR_GATE_STATE,		1,	"VI_GATE_OFF_LOZ",		VI_GATE_OFF_LOZ);	

	// Load guard disconnect enum
	LoadEnum (VI_GDT_PR_GUARD_DISCONNECT_MODE,		0,	"VI_GUARD_FLOATING",			VI_GUARD_FLOATING);
	LoadEnum (VI_GDT_PR_GUARD_DISCONNECT_MODE,		1,	"VI_GUARD_GROUNDED",			VI_GUARD_GROUNDED);

	//	Load switch mode enum
	LoadEnum (VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);
	// LoadEnum (VI_GDT_PR_SWITCH_MODE,	1, "VI_SWITCH_HOT",	 VI_SWITCH_HOT);

	// Load measure types
	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_V", 			VI_MEASURE_V);
  	LoadEnum (VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_I", 			VI_MEASURE_I);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  2, "VI_MEASURE_VDIFF", 		VI_MEASURE_VDIFF);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  3, "VI_MEASURE_V_I", 		VI_MEASURE_V_I);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  4, "VI_MEASURE_MS_HS", 		VI_MEASURE_MS_HS);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  5, "VI_MEASURE_MS_LS", 		VI_MEASURE_MS_LS);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  6, "VI_MEASURE_MS_DIFF",		VI_MEASURE_MS_DIFF);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  7, "VI_MEASURE_GROUND", 		VI_MEASURE_GROUND);
    LoadEnum (VI_GDT_PR_MEASURE_TYPE,  8, "VI_MEASURE_THEVENIN", 	VI_MEASURE_THEVENIN);

	// Load measure method enum
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL);
	LoadEnum (VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",		MEASURE_SERIAL);

	// Load filter type enum
	LoadEnum (VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS);
	LoadEnum (VI_GDT_PR_MEASURE_FILTER_TYPE,	1,	"VI_FILTER_LOW_PASS",  	VI_FILTER_LOW_PASS);

	// Load compensation type enum
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	0, "VI_COMP_MIN_RISE_TIME",		VI_COMP_MIN_RISE_TIME);
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	1, "VI_COMP_MIN_SETTLING_TIME",	VI_COMP_MIN_SETTLING_TIME);
	LoadEnum (VI_GDT_PR_COMP_BW_TYPE,	2, "VI_COMP_MIN_OVERSHOOT",	 	VI_COMP_MIN_OVERSHOOT);
}



