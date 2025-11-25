///////////////////////////////////////////////////////
//
//      HSIO-PPMU DRIVER
//
///////////////////////////////////////////////////////

#undef min
#undef max

#include <HsioCtrl.h>
#include "hsio_ppmu.h"
#include "dev/UTLLevelsDriverSupport.h"
//#include "phx_system/globals/UTLPHXResource.h" //for_PHYSICAL_SLOTS only  TODO remove once MAX_PHYSICAL_SLOTS cleaned up, also update Makefile
#include "xseries_hsio/HSIOGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include <limits>

using namespace std;

static HSIO_PPMU_DRIVER *HSIO_PPMUDriver = NULL;
static UTL_PROPERTY_MANAGER *hsioPpmuPM = NULL;
static UTL_DELAY_MANAGER *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

//int HSIO_PPMU_DRIVER::HWTypeHSIO   = 0;
int HSIO_PPMU_DRIVER::HWTypeHSIOTx = 0;
int HSIO_PPMU_DRIVER::HWTypeHSIORx = 0;

#if 0
const bool DEBUG_FLAG= true;
#else
const bool DEBUG_FLAG = false;
#endif

//#defineSHOW_WORK

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class HSIO_TX_PPMU_GDT_Instrument: public UTL_VI_GDT_Instrument
{

public:

    HSIO_TX_PPMU_GDT_Instrument(int hw_type) :
        UTL_VI_GDT_Instrument(hw_type)
    {
        //printf( "\n *****     Created HSIO_PPMU_GDT_Instrument : hardware type %d\n", hw_type );
    }

    ~HSIO_TX_PPMU_GDT_Instrument()
    {
    }

    virtual void InitializeSpecific(void);

};

class HSIO_RX_PPMU_GDT_Instrument: public UTL_VI_GDT_Instrument
{

public:

    HSIO_RX_PPMU_GDT_Instrument(int hw_type) :
        UTL_VI_GDT_Instrument(hw_type)
    {
        //printf( "\n *****     Created HSIO_PPMU_GDT_Instrument : hardware type %d\n", hw_type );
    }

    ~HSIO_RX_PPMU_GDT_Instrument()
    {
    }

    virtual void InitializeSpecific(void);

};

void HSIO_TX_PPMU_GDT_Instrument::InitializeSpecific(void)
{
    const char *xmlFileTx = "PPMU_HSIO_TX.xml";

    //printf( "\n *****     Initialize Specific HSIO_PPMU_GDT_Instrument\n" );

    //
    //register the GDT panel for the hardware type
    //
    //        GetHardwareType()));
    RegisterPanel("hsio_ppmu", 0, new UTL_GDT_PANEL("GDT_HSIO_PPMU_TX_Link", xmlFileTx, "HSIO_PPMU_TX", HSIO_PPMU_DRIVER::HWTypeHSIOTx));

    //
    //register the all possible enum values for this physical GDT instrument
    //
    //force types
    //
    StringS1D forceTypes(2);
    forceTypes[0] = "VI_FORCE_V";
    forceTypes[1] = "VI_FORCE_I";
    LoadEnums(VI_SERDES_GDT_PR_FORCE_TYPE, forceTypes);

    //connect paths enums
    //
    LoadEnum(VI_SERDES_GDT_PR_PPMU_CONNECT, 0, "VI_TO_DUT", VI_TO_DUT);//DUT
    LoadEnum(VI_SERDES_GDT_PR_PPMU_CONNECT, 1, "VI_DISCONNECTED", VI_DISCONNECTED);//DISCONNECTED

    //connect HS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);//LOCAL
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);//REMOTE
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_VM", VI_MODE_VM);//VM

    //connect LS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);//LOCAL only

    //
    //measure types-just these three for HSIO_PPMU
    //
    StringS1D measureTypes(3);
    measureTypes[0] = "VI_MEASURE_UNDEFINED";
    measureTypes[1] = "VI_MEASURE_I";
    measureTypes[2] = "VI_MEASURE_V";
    LoadEnums(VI_GDT_PR_MEASURE_TYPE, measureTypes);

    //measure method enums
    //
    StringS1D measureMethod(2);
    measureMethod[0] = "MEASURE_PARALLEL";
    measureMethod[1] = "MEASURE_SERIAL";
    LoadEnums(VI_GDT_PR_MEASURE_METHOD, measureMethod);

    //filter type enums
    //
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS", VI_FILTER_BYPASS);//BYPASS only

    //switch mode enums
    //
    LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_HOT", VI_SWITCH_HOT);//AUTO is noop
}

void HSIO_RX_PPMU_GDT_Instrument::InitializeSpecific(void)
{
    const char *xmlFileRx = "PPMU_HSIO_RX.xml";

    //printf( "\n *****     Initialize Specific HSIO_PPMU_GDT_Instrument\n" );

    //
    //register the GDT panel for the hardware type
    //
    //        GetHardwareType()));
    RegisterPanel("hsio_ppmu", 0, new UTL_GDT_PANEL("GDT_HSIO_PPMU_RX_Link", xmlFileRx, "HSIO_PPMU_RX", HSIO_PPMU_DRIVER::HWTypeHSIORx));

    //
    //register the all possible enum values for this physical GDT instrument
    //
    //force types
    //
    StringS1D forceTypes(2);
    forceTypes[0] = "VI_FORCE_V";
    forceTypes[1] = "VI_FORCE_I";
    LoadEnums(VI_SERDES_GDT_PR_FORCE_TYPE, forceTypes);

    //connect paths enums
    //
    LoadEnum(VI_SERDES_GDT_PR_PPMU_CONNECT, 0, "VI_TO_DUT", VI_TO_DUT);//DUT
    LoadEnum(VI_SERDES_GDT_PR_PPMU_CONNECT, 1, "VI_DISCONNECTED", VI_DISCONNECTED);//DISCONNECTED

    //connect HS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);//LOCAL
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);//REMOTE
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_VM", VI_MODE_VM);//VM

    //connect LS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);//LOCAL only

    //
    //measure types-just these three for HSIO_PPMU
    //
    StringS1D measureTypes(3);
    measureTypes[0] = "VI_MEASURE_UNDEFINED";
    measureTypes[1] = "VI_MEASURE_I";
    measureTypes[2] = "VI_MEASURE_V";
    LoadEnums(VI_GDT_PR_MEASURE_TYPE, measureTypes);

    //measure method enums
    //
    StringS1D measureMethod(2);
    measureMethod[0] = "MEASURE_PARALLEL";
    measureMethod[1] = "MEASURE_SERIAL";
    LoadEnums(VI_GDT_PR_MEASURE_METHOD, measureMethod);

    //filter type enums
    //
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS", VI_FILTER_BYPASS);//BYPASS only

    //switch mode enums
    //
    LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_HOT", VI_SWITCH_HOT);//AUTO is noop
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//config
//
//
//This is an unique structure no cache
//

class HSIO_PPMU_PR_CONFIG_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>
{
public:
    HSIO_PPMU_PR_CONFIG_MODE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_CONFIG_CONTINUOUS)
    {
    }

};

static HSIO_PPMU_PR_CONFIG_MODE*HsioPpmuConfigMode = NULL;

class HSIO_PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_CONFIG_V(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_VFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_VFORCE;
        max = HSIO_PPMU_MAX_VFORCE;
    }
};

static HSIO_PPMU_PR_CONFIG_V *HsioPpmuConfigV = NULL;

class HSIO_PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_CONFIG_I(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_IFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_IFORCE;
        max = HSIO_PPMU_MAX_IFORCE;
    }
};

static HSIO_PPMU_PR_CONFIG_I *HsioPpmuConfigI = NULL;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Time out and wait
//
class HSIO_PPMU_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    HSIO_PPMU_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, 1.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = 0.0;
        max = 120.0;
    }

};

static HSIO_PPMU_PR_TIMEOUT *HsioPpmuTimeout = NULL;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//Miscellaneous
//
class HSIO_PPMU_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
    HSIO_PPMU_PR_ACCURACY(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_ACCURACY_HIGH)
    {
        AddConstraint(VI_ACCURACY_HIGH);
        AddConstraint(VI_ACCURACY_LOW);
    }
    void Write(const utl_IPinML& pins, const VIAccuracyM1D& dontCare)
    {
        //    intentionally left blank :  hsio ppmu doesn't care about it
    } // Write
};

static HSIO_PPMU_PR_ACCURACY *HsioPpmuAccuracy = NULL;

class HSIO_PPMU_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:
    HSIO_PPMU_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }
};

static HSIO_PPMU_PR_DEFAULT_BANDWIDTH *HsioPpmuDefaultBandwidth = NULL;

class HSIO_PPMU_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_VRAIL_MAX(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_VFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MAX_VFORCE;
        max = HSIO_PPMU_MAX_VFORCE;
    }
};

static HSIO_PPMU_PR_VRAIL_MAX *HsioPpmuVrailMax = NULL;

class HSIO_PPMU_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_VRAIL_MIN(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MIN_VFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_VFORCE;
        max = HSIO_PPMU_MIN_VFORCE;
    }
};

static HSIO_PPMU_PR_VRAIL_MIN *HsioPpmuVrailMin = NULL;

//not supported by HSIO PPMU but no fault will be set
//
class HSIO_PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PPMU_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        return true;
    }
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        return true;
    }
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    }
};

static HSIO_PPMU_PR_RAILSV_SETUP *HsioPpmuRailsVsetup = NULL;

class HSIO_PPMU_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
    HSIO_PPMU_PR_WAIT(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, MaxResourcesPerModule, false)
    {
    }

    void Read(const utl_IPinML& pins, BoolM1D& value)
    {
        value = true;
    }
};

static HSIO_PPMU_PR_WAIT *HsioPpmuWait = NULL;

class HSIO_PPMU_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    HSIO_PPMU_PR_WAIT_FOR_CHARGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, MaxResourcesPerModule, false)
    {
    }

    void Read(const utl_IPinML& pins, BoolM1D& value)
    {
        value = true;
    }
};

static HSIO_PPMU_PR_WAIT_FOR_CHARGE *HsioPpmuWaitForCharge = NULL;

class HSIO_PPMU_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:
    HSIO_PPMU_PR_ALARM_STATUS(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
    	UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
		UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
		st.Alarms = VI_ALARM_NONE;
    }
};

static HSIO_PPMU_PR_ALARM_STATUS *HsioPpmuAlarmStatus = NULL;

class HSIO_PPMU_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_DUTY_CYCLE_CREDIT(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 1.0)
    {
    }
    void Read (const utl_IPinML& pins, FloatM1D& value)
    {
            utl_IPinMLIter piter;
            utl_IRWFloatM1DIter viter (value, piter);

            for (piter = pins.Begin() ; !piter.End() ; piter++)
                    (*viter) = 1.0;
    }
};

static HSIO_PPMU_PR_DUTY_CYCLE_CREDIT *HsioPpmuDutyCycleCredit = NULL;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    connect
//

class HSIO_PPMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>
{
public:
    HSIO_PPMU_PR_CONNECT_PATH(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> (propertyId, usageFlags, MaxResourcesPerModule, VI_DISCONNECTED)
    {
        AddConstraint(VI_TO_DUT);
        AddConstraint(VI_DISCONNECTED);
    }
};

static HSIO_PPMU_PR_CONNECT_PATH *HsioPpmuConnectPath = NULL;

class HSIO_PPMU_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    HSIO_PPMU_PR_HS_CONNECT_MODE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_MODE_LOCAL)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE); // VI_MODE_REMOTE will be the same as VI_MODE_LOCAL for SerdesPpmu
        AddConstraint(VI_MODE_VM);
    }
};

static HSIO_PPMU_PR_HS_CONNECT_MODE *HsioPpmuHSConnectMode = NULL;

class HSIO_PPMU_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    HSIO_PPMU_PR_LS_CONNECT_MODE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_MODE_LOCAL)
    {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE); 
    }
};

static HSIO_PPMU_PR_LS_CONNECT_MODE *HsioPpmuLSConnectMode = NULL;

class HSIO_PPMU_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>
{
public:
    HSIO_PPMU_PR_SWITCH_MODE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_SWITCH_HOT)
    {
        AddConstraint(VI_SWITCH_HOT);
        AddConstraint(VI_SWITCH_AUTO);
    }
};

static HSIO_PPMU_PR_SWITCH_MODE *HsioPpmuSwitchMode = NULL;

class HSIO_PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    HSIO_PPMU_PR_GATE_STATE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> (propertyId, usageFlags, MaxResourcesPerModule, VI_GATE_ON)
    {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ); // noop
    }
};

static HSIO_PPMU_PR_GATE_STATE *HsioPpmuGateState = NULL;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    force voltage and current
//

class HSIO_PPMU_PR_FORCE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
    HSIO_PPMU_PR_FORCE_TYPE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> (propertyId, usageFlags, MaxResourcesPerModule, VI_FORCE_V)
    {
        AddConstraint(VI_FORCE_V);
        AddConstraint(VI_FORCE_I);
    }
};

static HSIO_PPMU_PR_FORCE_TYPE *HsioPpmuForceType = NULL;

class HSIO_PPMU_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
// If the property constraints are not a function of the setup (e.g. range) the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in
// the property description and the new type of GetConstraints method should be implemented. In this scenario the base class
// validate functions for HW types and pins will pick up the constraints and don't need to be implemented in this class.
//UTL_PROPERTY_CONSTANT_CONSTRAINTS  is default now you specify when there are not constant constraints
{
public:
    HSIO_PPMU_PR_VFORCE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
       min = HSIO_PPMU_MIN_VFORCE;
       max = HSIO_PPMU_MAX_VFORCE;
    }
};

static HSIO_PPMU_PR_VFORCE *HsioPpmuVForce = NULL;

class HSIO_PPMU_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_IFORCE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_IFORCE;
        max = HSIO_PPMU_MAX_IFORCE;
    }
};

static HSIO_PPMU_PR_IFORCE *HsioPpmuIForce = NULL;

//  HSIO_PPMU_PR_VFORCE_RANGE which is passed in as a double we store double number that corresponds to the  range enum
//   in the HSIO_PPMU driver.
//
class HSIO_PPMU_PR_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_VRANGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_VFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = std::min(HSIO_PPMU_MIN_VFORCE, HSIO_PPMU_MIN_VCLAMP_LO);  // Use looser of VFORCE and VCLAMP min constraint
        max = std::max(HSIO_PPMU_MAX_VFORCE, HSIO_PPMU_MAX_VCLAMP_HI);  // Use looser of VFORCE and VCLAMP min constraint
    }

    //
    // SPR 140879: Used to perform runtime checking of the voltage range. This should be the
    // return the same limits as VFORCE during runtime checking. Not used to construct the
    // HW Pin Type constraints.
    //
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const {
        utl_IPinMLIter      piter;
        utl_IRWFloatM1DIter minIter(min, piter);
        utl_IRWFloatM1DIter maxIter(max, piter);

        for (piter = pins.Begin(); !piter.End(); piter++) {
            *minIter = HSIO_PPMU_MIN_VFORCE;
            *maxIter = HSIO_PPMU_MAX_VFORCE;
        }
    }

    //
    // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
    // to encompass both the VFORCE and VCLAMP ranges.
    //
    void GetConstraints (int hardware_type_id, double& min, double& max) const {
        min = std::min(HSIO_PPMU_MIN_VFORCE, HSIO_PPMU_MIN_VCLAMP_LO);  // Use looser of VFORCE and VCLAMP min constraint
        max = std::max(HSIO_PPMU_MAX_VFORCE, HSIO_PPMU_MAX_VCLAMP_HI);  // Use looser of VFORCE and VCLAMP min constraint
    }
    // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
    // should be legal, and will set the HW to the only VRANGE supported.
    //
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return(true);
    }

    //
    // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
    // should be legal, and will set the HW to the only VRANGE supported.
    //
    bool Validate(int hardware_type_id, const FloatM& value) const
    {
        return(true);
    }
};

static HSIO_PPMU_PR_VRANGE *HsioPpmuVRange = NULL;

class HSIO_PPMU_PR_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_IRANGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_IRANGE0)
    {
    }

    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_IRANGE;
        max = HSIO_PPMU_MAX_IRANGE;
    }

    // SPR 140879: The IRANGE value is used to best fix the range. Thus, any IRANGE value
    // should be legal, and will set the HW to the only IRANGE supported.
    //
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return(true);
    }

    //
    // SPR 140879: The IRANGE value is used to best fix the range. Thus, any IRANGE value
    // should be legal, and will set the HW to the only IRANGE supported.
    //
    bool Validate(int hardware_type_id, const FloatM& value) const
    {
        return(true);
    }
};

static HSIO_PPMU_PR_IRANGE *HsioPpmuIRange = NULL;

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//    clamps
//

class HSIO_PPMU_PR_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_VCLAMP_MIN(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MIN_VCLAMP_LO)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_VCLAMP_LO;
        max = HSIO_PPMU_MIN_VCLAMP_HI;
    }
};

static HSIO_PPMU_PR_VCLAMP_MIN *HsioPpmuVClampMin = NULL;

class HSIO_PPMU_PR_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_VCLAMP_MAX(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_VCLAMP_HI)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MAX_VCLAMP_LO;
        max = HSIO_PPMU_MAX_VCLAMP_HI;
    }
};

static HSIO_PPMU_PR_VCLAMP_MAX *HsioPpmuVClampMax = NULL;

class HSIO_PPMU_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_ICLAMP_MIN(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MIN_ICLAMP_LO)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_ICLAMP_LO;
        max = HSIO_PPMU_MIN_ICLAMP_HI;
    }
    void Write(const utl_IPinML& pins, const FloatM1D& dontCare)
    {
       // cache won't get updated 
    } 
};

static HSIO_PPMU_PR_ICLAMP_MIN *HsioPpmuIClampMin = NULL;

class HSIO_PPMU_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_ICLAMP_MAX(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_ICLAMP_HI)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MAX_ICLAMP_LO;
        max = HSIO_PPMU_MAX_ICLAMP_HI;
    }
    void Write(const utl_IPinML& pins, const FloatM1D& dontCare)
    {
       // cache won't get updated 
    } 
};

static HSIO_PPMU_PR_ICLAMP_MAX *HsioPpmuIClampMax = NULL;

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    measurements
//
//
//-----------------------------------------------------------------------------------------------------
//
//

class HSIO_PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_INVALID_MEASURE_VALUE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, UTL_FAIL_VALUE)
    {
    }

    void GetConstraints(double& min, double& max) const
    {
        min = -DBL_MAX;
        max = DBL_MAX;
    }
};

static HSIO_PPMU_PR_INVALID_MEASURE_VALUE *HsioPpmuInvMeasValue = NULL;

class HSIO_PPMU_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_MEASURE_VRANGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_VFORCE)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = HSIO_PPMU_MIN_VFORCE;
        max = HSIO_PPMU_MAX_VFORCE;
    }

    //
    // SPR 140879: Used to perform runtime checking of the voltage range. This should be the
    // return the same limits as VFORCE during runtime checking. Not used to construct the
    // HW Pin Type constraints.
    //
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return(true);
    }

    //
    // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
    // should be legal, and will set the HW to the only VRANGE supported.
    //
    bool Validate(int hardware_type_id, const FloatM& value) const
    {
        return(true);
    }
};

static HSIO_PPMU_PR_MEASURE_VRANGE *HsioPpmuMeasVRange = NULL;

class HSIO_PPMU_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_MEASURE_IRANGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, HSIO_PPMU_MAX_IFORCE)
    {
    }

    void GetConstraints(double& min, double& max) const
    {
        min = std::min(HSIO_PPMU_MIN_IRANGE, HSIO_PPMU_MIN_ICLAMP_LO); // Use looser of IFORCE and ICLAMP min constraint
        max = std::max(HSIO_PPMU_MAX_IRANGE, HSIO_PPMU_MAX_ICLAMP_HI); // Use looser of IFORCE and ICLAMP min constraint
    }

    //
    // SPR 140879: Used to perform runtime checking of the voltage range. This should be the
    // return the same limits as VFORCE during runtime checking. Not used to construct the
    // HW Pin Type constraints.
    //
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const {
        utl_IPinMLIter      piter;
        utl_IRWFloatM1DIter minIter(min, piter);
        utl_IRWFloatM1DIter maxIter(max, piter);

        for (piter = pins.Begin(); !piter.End(); piter++) {
            *minIter = HSIO_PPMU_MIN_IRANGE;
            *maxIter = HSIO_PPMU_MAX_IRANGE;
        }
    }

    //
    // SPR 140879: Used to construct the HW Pin Type Constraints. Set the VFORCE_RANGE min and max
    // to encompass both the VFORCE and VCLAMP ranges.
    //
    void GetConstraints (int hardware_type_id, double& min, double& max) const {
        min = std::min(HSIO_PPMU_MIN_IRANGE, HSIO_PPMU_MIN_ICLAMP_LO); // Use looser of IFORCE and ICLAMP min constraint
        max = std::max(HSIO_PPMU_MAX_IRANGE, HSIO_PPMU_MAX_ICLAMP_HI); // Use looser of IFORCE and ICLAMP min constraint
    }

    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return(true);
    }

    //
    // SPR 140879: The VRANGE value is used to best fix the range. Thus, any VRANGE value
    // should be legal, and will set the HW to the only VRANGE supported.
    //
    bool Validate(int hardware_type_id, const FloatM& value) const
    {
        return(true);
    }
};

static HSIO_PPMU_PR_MEASURE_IRANGE *HsioPpmuMeasIRange = NULL;

class HSIO_PPMU_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HSIO_PPMU_PR_MEASURE_SAMPLES(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 1)
    {
    }
    void GetConstraints(unsigned int & min, unsigned int& max) const
    {
        min = 1;
        max = 1 << 20;
    } //    no sampling mode so sample can only be 1
};

static HSIO_PPMU_PR_MEASURE_SAMPLES *HsioPpmuMeasSamples = NULL;

class HSIO_PPMU_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_MEASURE_DELAY(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = 0.00;
        max = 65536.0;
    }
};

static HSIO_PPMU_PR_MEASURE_DELAY *HsioPpmuMeasDelay = NULL;

class HSIO_PPMU_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    HSIO_PPMU_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (propertyId, usageFlags, MaxResourcesPerModule, VI_FILTER_BYPASS)
    {
        AddConstraint(VI_FILTER_BYPASS);
        AddConstraint(VI_FILTER_LOW_PASS);
    }
    void Write(const utl_IPinML &pins, const VIFilterTypeM1D &gateState)
    {
    }
};

static HSIO_PPMU_PR_MEASURE_FILTER_TYPE *HsioPpmuMeasFilterType = NULL;

class HSIO_PPMU_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_MEASURE_FILTER_FREQUENCY(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0.0)
    {
    }
    void GetConstraints(double& min, double& max) const
    {
        min = 0.0;
        max = 0.0;
    } //    no value gets set but no error sent back either
};

static HSIO_PPMU_PR_MEASURE_FILTER_FREQUENCY *HsioPpmuMeasFilterFreq = NULL;

class HSIO_PPMU_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    HSIO_PPMU_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_S<MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
        AddConstraint(MEASURE_SERIAL);
        AddConstraint(MEASURE_PARALLEL);
    }
};

static HSIO_PPMU_PR_MEASURE_METHOD *HsioPpmuMeasMethod = NULL;

class HSIO_PPMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    HSIO_PPMU_PR_MEASURE_TYPE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE> (propertyId, usageFlags, MaxResourcesPerModule, VI_MEASURE_UNDEFINED)
    {
        AddConstraint(VI_MEASURE_UNDEFINED);
        AddConstraint(VI_MEASURE_V);
        AddConstraint(VI_MEASURE_I);
    }
};

static HSIO_PPMU_PR_MEASURE_TYPE *HsioPpmuMeasType = NULL;

class HSIO_PPMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE>
{
public:
    HSIO_PPMU_PR_MEASURE_MODE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE> (propertyId, usageFlags, MaxResourcesPerModule, VI_MEASURE_AVERAGE)
    {
        AddConstraint(VI_MEASURE_AVERAGE);
    }
};

static HSIO_PPMU_PR_MEASURE_MODE *HsioPpmuMeasMode = NULL;

class HSIO_PPMU_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PPMU_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0.0)
    {
    }

    void Read(const utl_IPinML& pins, FloatM1D& retValue)
    {
        int numPins = pins.GetNumPins();
        double delay = 0.0;
        double range = 0.0;
        ev_RTLS_on_off state(OO_NC);
        ev_RTLS_meas_method measureMethod = PARALLEL;
        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        FloatM1D measValue(numPins, 0.0);

        //    parallel or serial
        //
        int measMethod = HsioPpmuMeasMethod->GetCache();
        if (measMethod == MEASURE_SERIAL) {
            measureMethod = SERIAL;
        }

        utl_IPinMLIter pIter;
        utl_IRWFloatM1DIter viterValue(measValue, pIter);

        //
        //    don't worry about mode because we can only average, not provide multiple samples
        //

        int numSamples = 1;
        double measRange = 0.0;
        int measType;
        for (pIter = pins.Begin(); !pIter.End(); pIter++) {
            int instance = (*pIter).GetInstance();
            measType = HsioPpmuMeasType->GetCache(instance); //    measure v or measure i only

            if (HsioPpmuMeasSamples->GetCache(instance) > numSamples) {
                numSamples = HsioPpmuMeasSamples->GetCache(instance);
            }
            if (HsioPpmuMeasDelay->GetCache(instance) > delay) {
                delay = HsioPpmuMeasDelay->GetCache(instance);
            }
            switch (measType) {
                case VI_MEASURE_V:
                    measRange = HsioPpmuMeasVRange->GetCache(instance);
                    break;
                case VI_MEASURE_I:
                    measRange = HsioPpmuMeasIRange->GetCache(instance);
                    break;
                default:
                    break;
            }
            *viterValue = HsioPpmuInvMeasValue->GetCache(instance);
        }

        FloatM1D measureValue(numPins);

        switch (measType) {
            case VI_MEASURE_V:
                HsioCtrl->serdesVoltagePpmu.MeasureVoltage(pins, -1, measureValue, measRange, numSamples, state, delay, measureMethod);
                //           testResult = measure_voltage_ppmu_multi( myPgid, measRange, numSamples, delay, state, &measureValue[ 0 ] );
                break;
            case VI_MEASURE_I:
                HsioCtrl->serdesCurrentPpmu.MeasureCurrent(pins, -1, measureValue, measRange, numSamples, state, delay,
                        measureMethod);
                //           testResult = measure_current_ppmu_multi( myPgid, measRange, numSamples, delay, state, measureMethod, &measureValue[ 0 ] );
                break;
            default:
                break;
        };

        /***???
         int index = 0;
         for ( pIter = pins.Begin(); !pIter.End(); pIter++, index++ )
         {
         SITE site = (*pIter).GetSite();
         int pIdx = (*pIter).GetPinIndex();
         //???            *viterValue = measureValue[ pIdx ][ site ];
         }
         ***/
        retValue = measureValue;
    }
};

class HSIO_PPMU_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HSIO_PPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, int MaxResourcesPerModule, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, MaxResourcesPerModule, 0)
    {
    }

    void Read(const utl_IPinML& pins, UnsignedM1D& value)
    {
        utl_IPinMLIter pIter;
        utl_IRWUnsignedM1DIter valueIter(value, pIter);

        for (pIter = pins.Begin(); !pIter.End(); pIter++) {
            int instance = (*pIter).GetInstance();

            *valueIter = HsioPpmuMeasSamples->GetCache(instance);
        }

    }
};

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//    config setup
//

class HSIO_PPMU_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PPMU_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }
/***
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
 ***/
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};
void HSIO_PPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {} // blank write
/***
bool HSIO_PPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tHSIO_PPMU_PR_CONFIG_SETUP::Validate called task\n");

    switch (st.Task) {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONFIG_SETUP::Validate for a Config Independent task\n");

            break;
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONFIG_NO_MODE_SETUP::Validate for a Config task\n");

            FloatM1D maxV(pins.GetNumPins(), st.MaxV);
            FloatM1D maxI(pins.GetNumPins(), st.MaxI);

            if (!hsioPpmuPM->ValidateProperty(VI_PR_CONFIG_V, pins, maxV) || !hsioPpmuPM->ValidateProperty(VI_PR_CONFIG_I, pins,
                    maxI)) {
                return false;
            }
            break;
        }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONFIG_WITH_MODE_SETUP::Validate for a Config task\n");

            FloatM1D maxV(pins.GetNumPins(), st.MaxV);
            FloatM1D maxI(pins.GetNumPins(), st.MaxI);
            VIConfigModeM1D config(pins.GetNumPins(), st.Config);

            if (!hsioPpmuPM->ValidateProperty(VI_PR_CONFIG_MODE, pins, config) || !hsioPpmuPM->ValidateProperty(VI_PR_CONFIG_V,
                    pins, maxV) || !hsioPpmuPM->ValidateProperty(VI_PR_CONFIG_I, pins, maxI)) {
                return false;
            }
            break;
        }
    }
    return true;
}

bool HSIO_PPMU_PR_CONFIG_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    if (DEBUG_FLAG)
        printf(" UTL_VI_CONFIG_SETUP Validate hwtype \n ");

    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    switch (st.Task) {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
            break;
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
            break;
        }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
            break;
        }

    }
    return true;
}

void HSIO_PPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf(" UTL_VI_CONFIG_SETUP Write  \n ");

    bool redundant = true;
    switch (st.Task) {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tUTL_VI_CONFIG_SETUP Write : UTL_VI_SET_CONFIG_INDEPENDENT_TASK  \n ");

#ifdef    SHOW_WORK
            printf( "\t\tHSIO_PPMU_PR_CONFIG_SETUP::Write for a Config Independent task\n" );
#endif
            break;
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tIn Write, UTL_VI_CONFIG_NO_MODE_TASK\n");

            FloatM1D maxV(pins.GetNumPins(), st.MaxV);
            FloatM1D maxI(pins.GetNumPins(), st.MaxI);

            utl_IPinMLIter pIter;
            utl_IRFloatM1DIter maxVIter(maxV, pIter);
            utl_IRFloatM1DIter maxIIter(maxI, pIter);

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuConfigV->IsRedundant(instance, *maxVIter) || !HsioPpmuConfigI->IsRedundant(instance, *maxIIter)) {
                    redundant = false;
                    break;
                }
            }
            if (redundant) {
                break;
            }
            if ((maxV.GetDataConfig() == SV_SCALAR_S) && (maxV.GetDataConfig() == SV_SCALAR_S)) {
#ifdef    SHOW_WORK
                printf( "\t\t################# In Write, UTL_VI_CONFIG_NO_MODE_TASK : uniform values found\n" );
#endif
                //
                //    place write here
                //

                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    int pinPgid = (*pIter).GetPgid();
                    int instance = (*pIter).GetInstance();
#ifdef    SHOW_WORK
                    printf( "\t\tIn Write, UTL_VI_CONFIG_NO_MODE_TASK : instance  %d\n", instance );
#endif
                    //
                    //    place writes here
                    //

                    // Need to update the cache AFTER a successful write to the hardware:
                    //
                    HsioPpmuConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);
                    HsioPpmuConfigV->SetCache(instance, *maxVIter);
                    HsioPpmuConfigI->SetCache(instance, *maxIIter);
                }
            } else {
                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    int pinPgid = (*pIter).GetPgid();
                    int instance = (*pIter).GetInstance();

#ifdef    SHOW_WORK
                    printf( "\t\tIn Write, UTL_VI_CONFIG_NO_MODE_TASK : instance  %d\n", instance );
#endif

                    //
                    //    place writes here
                    //

                    // Need to update the cache AFTER a successful write to the hardware:
                    //
                    HsioPpmuConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);
                    HsioPpmuConfigV->SetCache(instance, *maxVIter);
                    HsioPpmuConfigI->SetCache(instance, *maxIIter);

                }
            }
            break;
        }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tIn Write, UTL_VI_CONFIG_WITH_MODE_TASK\n");

            FloatM1D maxV(pins.GetNumPins(), st.MaxV);
            FloatM1D maxI(pins.GetNumPins(), st.MaxI);
            VIConfigModeM1D config(pins.GetNumPins(), st.Config);

            utl_IPinMLIter pIter;
            utl_IRFloatM1DIter maxVIter(maxV, pIter);
            utl_IRFloatM1DIter maxIIter(maxI, pIter);
            utl_IREnumM1DIter configIter(config, pIter);

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuConfigV->IsRedundant(instance, *maxVIter) || !HsioPpmuConfigI->IsRedundant(instance, *maxIIter)) {
                    redundant = false;
                    break;
                }
            }
            if (redundant) {
                break;
            }
            if ((maxV.GetDataConfig() == SV_SCALAR_S) && (maxV.GetDataConfig() == SV_SCALAR_S)) {
#ifdef    SHOW_WORK
                printf( "\t\t################# In Write, UTL_VI_CONFIG_WITH_MODE_TASK : uniform values found\n" );
#endif

                //
                //    place write here
                //

                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    int pinPgid = (*pIter).GetPgid();
                    int instance = (*pIter).GetInstance();
#ifdef    SHOW_WORK
                    printf( "\t\tIn Write, UTL_VI_CONFIG_WITH_MODE_TASK : instance  %d\n", instance );
#endif
                    //
                    //    place writes here
                    //

                    // Need to update the cache AFTER a successful write to the hardware:
                    //
                    HsioPpmuConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);
                    HsioPpmuConfigV->SetCache(instance, *maxVIter);
                    HsioPpmuConfigI->SetCache(instance, *maxIIter);
                }
            } else {
                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    int pinPgid = (*pIter).GetPgid();
                    int instance = (*pIter).GetInstance();
#ifdef    SHOW_WORK
                    printf( "\t\tIn Write, UTL_VI_CONFIG_WITH_MODE_TASK : instance  %d\n", instance );
#endif
                    //
                    //    place writes here
                    //

                    // Need to update the cache AFTER a successful write to the hardware:
                    //
                    HsioPpmuConfigMode->SetCache(instance, VI_CONFIG_CONTINUOUS);
                    HsioPpmuConfigV->SetCache(instance, *maxVIter);
                    HsioPpmuConfigI->SetCache(instance, *maxIIter);

                }
            }
            break;
        }
    }
}
***/

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//
//    connect setup
//

class HSIO_PPMU_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PPMU_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};

bool HSIO_PPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tHSIO_PPMU_PR_CONNECT_SETUP::Validate called task\n");

    bool isValid = true;
    switch (st.Task) {
        case UTL_VI_CONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_CONNECT_PATH, pins, st.Path)) {
                if (DEBUG_FLAG)
                    printf("Invalid connection path for HSIO PPMU\n");
                isValid = false;
            }
            if (!hsioPpmuPM->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode)) {
                if (DEBUG_FLAG)
                    printf("High sense mode for HSIO PPMU can only be set to VI_MODE_LOCAL or VI_MODE_VM\n");
                isValid = false;
            }
            break;
        }
        case UTL_VI_CONNECT_DZ_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode)) {
                if (DEBUG_FLAG)
                    printf("Low sense mode for HSIO PPMU can only be set to VI_MODE_LOCAL\n");
                isValid = false;
            }
            break;
        }
        case UTL_VI_DISCONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n");
            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (CONNECT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            isValid = false;
        }
    }

    if (DEBUG_FLAG)
        printf("\n");

    return isValid;
}

bool HSIO_PPMU_PR_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&) value;

    bool isValid = true;
    switch (st.Task) {
        case UTL_VI_CONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("    HSIO_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n");

            if (!HsioPpmuConnectPath->Validate(VI_PR_CONNECT_PATH, st.Path[pin_index])) {
                if (DEBUG_FLAG)
                    printf("Invalid connection path for HSIO PPMU\n");
                isValid = false;
            }
            if (!HsioPpmuHSConnectMode->Validate(VI_PR_HS_CONNECT_MODE, st.HSMode[pin_index])) {
                if (DEBUG_FLAG)
                    printf("Invalid connection mode for HSIO PPMU\n");
                isValid = false;
            }
            break;
        }
        case UTL_VI_CONNECT_DZ_TASK: {
            if (DEBUG_FLAG)
                printf("    HSIO_PPMU_PR_CONNECT_SETUP::Validate for a Connect task\n");

            if (!HsioPpmuLSConnectMode->Validate(VI_PR_LS_CONNECT_MODE, st.LSMode[pin_index])) {
                isValid = false;
            }
            break;
        }
        case UTL_VI_DISCONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("    HSIO_PPMU_PR_CONNECT_SETUP::Validate for a Disconnect task\n");
            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (CONNECT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            isValid = false;
        }
    }

    if (DEBUG_FLAG)
        printf("\n");

    return isValid;
}

void HSIO_PPMU_PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (DEBUG_FLAG)
        printf("\t\tWrite HSIO_PPMU_PR_CONNECT_SETUP\n ");

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&) value;

    ev_RTLS_serdes_relays relay_cntl;
    double delay = 0.0;

    utl_IPinMLIter pIter;
    utl_IREnumM1DIter pathIter(st.Path, pIter);
    utl_IREnumM1DIter modeIter(st.HSMode, pIter);

    bool redundant = true;
    switch (st.Task) {
        case UTL_VI_CONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tIn Write, UTL_VI_CONNECT_TASK\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuConnectPath->IsRedundant(instance, *pathIter) ||
                       !HsioPpmuHSConnectMode->IsRedundant(instance, *modeIter)) {
                        redundant = false;
                        break;
                }
            }
            if (redundant) {
                break; //    path already set correctly
            }

            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
                HsioCtrl->serdesConnect.GetConnect(pins, pinIndex, relay_cntl, delay);
                //                    get_connect_pins( pinPgid, relay_cntl, delay );
                switch (*pathIter) {
                    case VI_TO_DUT:
                       // VI_MODE_REMOTE is the same as VI_MODE_LOCAL for Hsio PPMU
                       if ((*modeIter == VI_MODE_LOCAL) || (*modeIter == VI_MODE_REMOTE)) {
                          relay_cntl = (ev_RTLS_serdes_relays) (relay_cntl | EV_SERDES_PPMU_LOCAL);
                       }
                       else if ( *modeIter == VI_MODE_VM ) { // VM mode use EV_SERDES_PPMU_REMOTE for sense line connection
                           relay_cntl = (ev_RTLS_serdes_relays) (relay_cntl | EV_SERDES_PPMU_REMOTE);
                       }
                       break;
                    default:
                       continue; //    go no farther
                }
                HsioCtrl->serdesConnect.ConnectPins(pins, pinIndex, relay_cntl, delay);
            } // for
            // Need to update the cache AFTER a successful write to the hardware:
            HsioPpmuConnectPath->SetCache(pins, st.Path);
            if (st.HSMode == VI_MODE_REMOTE) {
                HsioPpmuHSConnectMode->SetCache(pins, EnumM1D<UTL::VI_CONNECT_MODE>(pins.GetNumPins(), UTL::VI_MODE_LOCAL)); // User will see VI_MODE_LOCAL get programmed when reading cache or GDT
            }
            else {
                HsioPpmuHSConnectMode->SetCache(pins, st.HSMode);
            }
            break;
        }
        case UTL_VI_CONNECT_DZ_TASK: {
            // No-op: no need to do anything here
            break;
        }
        case UTL_VI_DISCONNECT_TASK: {
            if (DEBUG_FLAG)
                printf("\n\t\tIn Write, UTL_VI_DISCONNECT_TASK\n");
            // The redundant check is commented out because the measurement can be done without connect call(sense line is always
            // connected in HSIO for Voltage Meter mode), plus FI or FV call can enable the connection internally without issue
            // VI.Connect() call. However user may need to call Disconnect regardless of the cache state to disconnect
            // ppmu driver(tristate on X, openthe ForceLine relay on Phoenix)
            //            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
            //                int instance = (*pIter).GetInstance();
            //
            //                if (!HsioPpmuConnectPath->IsRedundant(instance, VI_DISCONNECTED)) {
            //                    redundant = false;
            //                    break;
            //                }
            //            }
            //            if (redundant) {
            //                break;
            //            }
            relay_cntl = (ev_RTLS_serdes_relays) (EV_SERDES_PPMU_LOCAL);
            HsioCtrl->serdesConnect.DisconnectPins(pins, -1, relay_cntl, delay);
            HsioPpmuConnectPath->SetCache(pins, st.Path);
            HsioPpmuHSConnectMode->SetCache(pins, EnumM1D<VI_CONNECT_MODE> (pins.GetNumPins(), VI_MODE_LOCAL));
            break; //    UTL_VI_DISCONNECT_TASK
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (CONNECT_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }

#undef    SHOW_WORK

    return;
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    force voltage setup
//

//UTL_VI_FORCEV_SETUP_STRUCT
class HSIO_PPMU_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML // This property implements the force voltage setup
{
public:

    HSIO_PPMU_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:

    bool ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
}; //    class VI_PR_FORCEV_SETUP

static HSIO_PPMU_PR_FORCEV_SETUP *HsioPpmuForceVSetup = NULL;

//     The structure-based properties have no cache unless the developer implements one.
//     The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
//     features a bus sequencer (X-series) and for some reason this particular instrument does
//     not support it (X-series digital) or this property does read-modify-write.
//


//
// Validate the VFORCE value against constraints and the Voltage Range value.
//
bool HSIO_PPMU_PR_FORCEV_SETUP::ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
        double Vforce;
        double Vrange;

        if(DEBUG_FLAG) printf("inside ValidateVForceAndRange(pins, st) \n");

        // First, validate Vforce and Vrange against their range constraints:

        
        if (!HsioPpmuVForce->Validate(pins, st.Vforce) || 
            !HsioPpmuVRange->Validate(pins, st.Vrange))
          return false;

        // Check if they are single-valued for improved performance:

        if ((st.Vforce.GetDataConfig() == SV_SCALAR_S) && (st.Vrange.GetDataConfig() == SV_SCALAR_S))
        {
                Vforce = st.Vforce.GetScalarValue();
                Vrange = st.Vrange.GetScalarValue();

                // Check the Vforce value against the Vrange value.

                if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
                {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Force voltage value out of range.",
                                UTL_VOID,                       // no pin
                                NO_SITES,                       // no sites
                                hsioPpmuPM->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
                                hsioPpmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                                __FILE__, __LINE__);
                        return false;
                }
        }
        else
        {   // The vforce and vrange values are per pin / per-site, so we have to iterate:
                utl_IPinMLIter      piter;
                utl_IRFloatM1DIter  vfiter (st.Vforce, piter),
                                    vriter (st.Vrange, piter);

                for (piter = pins.Begin() ; !piter.End() ; piter++)
                {
                        Vforce = *vfiter;
                        Vrange = *vriter;

                        // Check the Vforce value against the Vrange value.

                        if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
                        {
                                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                        "Force voltage value out of range.",
                                        *piter,                 // pin / site info
                                        hsioPpmuPM->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
                                        hsioPpmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                                        __FILE__, __LINE__);
                                        return false;
                                }
                }
        }

        return true;
}


//
// Validate the VFORCE value against constraints and the Voltage Range value.
//
bool HSIO_PPMU_PR_FORCEV_SETUP::ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
        SiteIter siter;
        double Vforce;
        double Vrange;

        if(DEBUG_FLAG) printf("inside ValidateVForceAndRange(hw_type, pin_index, st) \n");

        // First, check Vforce and Vrange against their range constraints.

        if (!HsioPpmuVForce->Validate(hw_type, st.Vforce[pin_index])
                        || !HsioPpmuVRange->Validate(hw_type, st.Vrange[pin_index]))
                return false;

        // The vforce and vrange values may vary per site, so we have to iterate:

        for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
                Vforce = st.Vforce[*siter][pin_index];
                Vrange = st.Vrange[*siter][pin_index];

                // The vforce and vrange values may vary per site, so we have to iterate:

                if (fabs(Vforce) > (fabs(Vrange) + std::numeric_limits<double>::epsilon()))
                {
                                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Force current  value out of range.",
                                hw_type,                        // hardware type
                                hsioPpmuPM->GetPropertyName(VI_PR_VFORCE), FloatS( Vforce ),
                                hsioPpmuPM->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(Vrange),
                                __FILE__, __LINE__);
                        return false;
                }
        }
        return true;
}


//
// Validate the IClamps against constraints
//
bool HSIO_PPMU_PR_FORCEV_SETUP::ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
        double maxIClamp;
        double minIClamp;

        if(DEBUG_FLAG) printf("inside ValidateIClamps(pins, st) \n");

        // Check whether the Iclamps have been properly disabled.

        if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID))
        {
                if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID))
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                                    UTL_VOID, NO_SITES,
                                    hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
                                    hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
                                    __FILE__, __LINE__);
                    return false;
                }

                return true;
        }

        // Check the IClamps against their ranges constraints.

        if (!HsioPpmuIClampMax->Validate(pins, st.Iclampmax) || 
            !HsioPpmuIClampMin->Validate(pins, st.Iclampmin))
          return false;

        // Check if single-valued IClamps for improved performance:

        if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S && st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
        {
                maxIClamp = std::max(std::min(st.Iclampmax.GetScalarValue(), HSIO_PPMU_MAX_ICLAMP_HI), HSIO_PPMU_MAX_ICLAMP_LO);
                minIClamp = std::max(std::min(st.Iclampmin.GetScalarValue(), HSIO_PPMU_MIN_ICLAMP_HI), HSIO_PPMU_MIN_ICLAMP_LO);

                // Check the IClamps against their minimum separation constraint.

                if ((maxIClamp - minIClamp) < HSIO_PPMU_ICLAMP_DIFF_MIN )
                {
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.",
                                                          UTL_VOID, NO_SITES,
                                                          hsioPpmuPM->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(maxIClamp),
                                                          hsioPpmuPM->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(minIClamp),
                                                          "Min separation constraint", FloatS( HSIO_PPMU_ICLAMP_DIFF_MIN ),
                                                          __FILE__, __LINE__);

                        return false;
                }
        }
        else
        {       // The clamps are not single valued, we have to iterate:
                utl_IPinMLIter      pIter;
                utl_IRFloatM1DIter  maxiter (st.Iclampmax, pIter);
                utl_IRFloatM1DIter  miniter (st.Iclampmin, pIter);

                for ( pIter = pins.Begin(); !pIter.End(); pIter++ )
                {
                        maxIClamp = std::max(std::min(*maxiter, HSIO_PPMU_MAX_ICLAMP_HI), HSIO_PPMU_MAX_ICLAMP_LO);
                        minIClamp = std::max(std::min(*miniter, HSIO_PPMU_MIN_ICLAMP_HI), HSIO_PPMU_MIN_ICLAMP_LO);

                        // Check the IClamps against their minimum separation constraint.

                        if ( (maxIClamp - minIClamp) < HSIO_PPMU_ICLAMP_DIFF_MIN )
                        {
                                  UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_MAX_ICLAMP - VI_MIN_ICLAMP difference out of range.", *pIter,
                                                                  hsioPpmuPM->GetPropertyName( VI_PR_ICLAMP_MIN ), FloatS(minIClamp),
                                                                  hsioPpmuPM->GetPropertyName( VI_PR_ICLAMP_MAX ), FloatS(maxIClamp),
                                                                  "Min constraint", FloatS( HSIO_PPMU_ICLAMP_DIFF_MIN ), __FILE__, __LINE__);
                                  return false;
                        }
                }
        }

        if ( DEBUG_FLAG ) printf( "\n" );

        return true;
}

//
// Validate the IClamps against constraints
//
bool HSIO_PPMU_PR_FORCEV_SETUP::ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
        double maxIClamp;
        double minIClamp;

        if(DEBUG_FLAG) printf("inside ValidateIClamps(hw_type, pin_index, st) \n");

        // Check whether the Iclamps have been properly disabled.

        if ((st.Iclampmin == UTL_VOID) || (st.Iclampmax == UTL_VOID)) {
                if ((st.Iclampmin != UTL_VOID) || (st.Iclampmax != UTL_VOID)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_ICLAMP_MIN and VI_ICLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                                    UTL_VOID, NO_SITES,
                                    hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
                                    hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax,
                                    __FILE__, __LINE__);
                    return false;
                }

                return true;
        }

        // Check the IClamps against their ranges constraints.

        if (!HsioPpmuIClampMax->Validate(hw_type, st.Iclampmax[pin_index]) || !HsioPpmuIClampMin->Validate(hw_type, st.Iclampmin[pin_index]))
              return false;

        // The IClamps may not be single valued for all sites, we have to iterate:

        SiteIter siter;

        for (siter = ActiveSites.Begin(); !siter.End(); ++siter) {
              maxIClamp = std::max(std::min(st.Iclampmax[*siter][pin_index], HSIO_PPMU_MAX_ICLAMP_HI), HSIO_PPMU_MAX_ICLAMP_LO);
              minIClamp = std::max(std::min(st.Iclampmin[*siter][pin_index], HSIO_PPMU_MIN_ICLAMP_HI), HSIO_PPMU_MIN_ICLAMP_LO);

              // Check the IClamps against their minimum separation constraint.

              if ((maxIClamp - minIClamp) < HSIO_PPMU_ICLAMP_DIFF_MIN )
              {
                  UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                  "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
                                  hw_type,                        // hardware type
                                  hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS(minIClamp),
                                  hsioPpmuPM->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS(maxIClamp),
                                  "Min separation constraint", FloatS( HSIO_PPMU_ICLAMP_DIFF_MIN ),
                                  __FILE__, __LINE__);

                  return false;
              }
        }

        if ( DEBUG_FLAG ) printf( "\n" );

        return true;
}


// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.

bool HSIO_PPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
  {
        const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
        bool sts = false;
   // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
   // can save the values into the property cache in the  event of data entry when the Write method will not be called.
        switch(st.Task)
        {
        case UTL_VI_FORCEV_TASK:
                        return HsioPpmuVForce->Validate(pins, st.Vforce);

        case UTL_VI_FORCEV_WITH_RANGE_TASK:
                        return ValidateVForceAndRange(pins, st);
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
                        if (!ValidateVForceAndRange(pins, st))
                                return false;
                        return ValidateIClamps(pins, st);
        case UTL_VI_SET_ICLAMPS_TASK:
                        return ValidateIClamps(pins, st);
        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Unsupported API (FORCEV_SETUP)",
                                NO_SITES,
                                UTL_VOID,
                        __FILE__, __LINE__);
          return false;

        }
        return false; //The task is invalid:  the cases above will return true if valid.
}


// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.

bool HSIO_PPMU_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
        const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
        //printf("inside UTL_VI_FORCEV_SETUP_STRUCT Validate  hw_type \n");
        // Call the validate methods of the atomic properties, for which
        // there have to be global references:
        switch(st.Task)
        {
        case UTL_VI_FORCEV_TASK:
                return HsioPpmuVForce->Validate(hw_type, st.Vforce[pin_index]);
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
                return ValidateVForceAndRange( hw_type, pin_index, st);
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
                if (!ValidateVForceAndRange( hw_type, pin_index, st))
                        return false;
                return ValidateIClamps( hw_type, pin_index, st);
        case UTL_VI_SET_ICLAMPS_TASK:
                return ValidateIClamps( hw_type, pin_index, st);
        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Unsupported API (FORCEV_SETUP)",
                                NO_SITES,
                                UTL_VOID,
                        __FILE__, __LINE__);
          return false;

        }
        return false; //st->Task == ??   //default case return false
}


// This is the Do-It! method. This function may end up very long so please implement the separate 
// tasks (if too many or too long) in separate functions.
//
void HSIO_PPMU_PR_FORCEV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : Task %d\n", st.Task);

    utl_IPinMLIter pIter;
    utl_IRFloatM1DIter vForceIter(st.Vforce, pIter);
    utl_IRFloatM1DIter vRangeIter(st.Vrange, pIter);

    //    double        f_value [ pins.GetNumPins() ];
    double null_val = TR_NO_FLOAT;

    double i_range = TR_NO_FLOAT;
    double v_range = TR_NO_FLOAT;
    double clamp_lo = TR_NO_FLOAT;
    double clamp_hi = TR_NO_FLOAT;
    double delay = TR_NO_FLOAT;

    const ev_RTLS_on_off state(APPLY);

    bool redundant = true;
    switch (st.Task) {
        case UTL_VI_FORCEV_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case UTL_VI_FORCEV_TASK \n");

            //
            //    grab all the force values and load them into the array
            //
            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();
                //SITE site = (*pIter).GetSite();
                if (!HsioPpmuForceType->IsRedundant(instance, VI_FORCE_V) || !HsioPpmuVForce->IsRedundant(instance, *vForceIter)) {
                    redundant = false;
                }
            }
            if (redundant) {
                break;
            }
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
                HsioCtrl->serdesVoltagePpmu.SetVoltage(pins, pinIndex, st.Vforce, v_range, i_range, clamp_lo, clamp_hi, state,
                        delay);
                //                    voltage_ppmu( pinPgid, f_value[ nextPin ], i_range, state, delay );
                int instance = (*pIter).GetInstance();
                //    Need to update the cache AFTER a successful
                //    write to the hardware:
                //
            }
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_V));
            HsioPpmuVForce->SetCache(pins, st.Vforce);
            break;
        }
        case UTL_VI_FORCEV_WITH_RANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case UTL_VI_FORCEV_WITH_RANGE_TASK \n");

            //
            //    search entire SVs since we are looking for range values not just redundacy
            //    need to make two passes - first to get the range;
            //    second to apply value against settings for redundancy check
            //
            v_range = -999.0;
            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                if (*vRangeIter > v_range) {
                    v_range = *vRangeIter; //    new max
                }
            }
            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();
                if (!HsioPpmuForceType->IsRedundant(instance, VI_FORCE_V) || !HsioPpmuVForce->IsRedundant(instance, *vForceIter)
                        || !HsioPpmuVRange->IsRedundant(instance, v_range)) {
                    redundant = false;
                    break;
                }
            }
            if (redundant) {
                break;
            }
            //
            //    do the deed a pin at a time and update the cache
            //
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
                HsioCtrl->serdesVoltagePpmu.SetVoltage(pins, pinIndex, st.Vforce, v_range, i_range, clamp_lo, clamp_hi, state,
                        delay);
                //                    voltage_ppmu( pinPgid, f_value[ nextPin ], i_range, state, delay );
            }
            //    Need to update the cache AFTER a successful
            //    write to the hardware:
            //
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_V));
            HsioPpmuVForce->SetCache(pins, st.Vforce);
            HsioPpmuVRange->SetCache(pins, FloatM1D(pins.GetNumPins(), v_range));
            break;
        }
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK: // This is similar to the above, just adding the clamp processing.
        {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case UTL_VI_FORCEV_WITH_CLAMPS_TASK \n");

            //
            // IClamps are not supported by the HsioCtrl - HW clamps are always left at looses values (maxClamp = 40mA, minClamp = -40mA.
            //
            v_range = -999.0;

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                if (*vRangeIter > v_range) {
                        v_range = *vRangeIter; //    new max
                }
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuForceType->IsRedundant(instance, VI_FORCE_V) || !HsioPpmuVForce->IsRedundant(instance, *vForceIter)
                        || !HsioPpmuVRange->IsRedundant(instance, v_range) ) {
                    redundant = false;
                    break;
                }
            }

            if (redundant) {
               break;
            }

            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
#ifdef    SHOW_WORK
                printf( "\t\tIn UTL_VI_FORCEV_WITH_CLAMPS_TASK : pinIndex %d : clamp_lo  %.5f  clamp_hi  %.5f  vforce  %.5f  vrange  %.5f\n",
                        pinIndex, clamp_lo, clamp_hi, state, v_range );
#endif
                HsioCtrl->serdesVoltagePpmu.SetVoltage(pins, pinIndex, st.Vforce, v_range, i_range, clamp_lo, clamp_hi, state,
                        delay);
            }

            //
            //    Need to update the cache AFTER a successful  write to the hardware:
            //
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_V));
            HsioPpmuVForce->SetCache(pins, st.Vforce);
            HsioPpmuVRange->SetCache(pins, FloatM1D(pins.GetNumPins(), v_range));
            break;
        }
        case UTL_VI_SET_ICLAMPS_TASK: {
            //
            // IClamps are not supported by the HsioCtrl - HW clamps are always left at looses values (maxClamp = 40mA, minClamp = -40mA.
            //
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEV_SETUP_STRUCT Write : case UTL_VI_FORCEV_WITH_CLAMPS_TASK \n");

            break;
        }
    }

    //    Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.).
    //    The Delay Manager can be obtained from the driver base class and stored globally.
    //
    if (!redundant)
        DelayManager->QueueSystemDelay(10e-5); // e.g. 10us

}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    force current setup
//

//struct UTL_VI_FORCEI_SETUP_STRUCT
class HSIO_PPMU_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML // This property implements the force voltage setup
{
public:

    HSIO_PPMU_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:

    bool ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
}; //    class VI_PR_FORCEI_SETUP

static HSIO_PPMU_PR_FORCEI_SETUP *HsioPpmuForceISetup = NULL;


//
// Validate the IFORCE value using the constraints and the current range value.
//
bool HSIO_PPMU_PR_FORCEI_SETUP::ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st)const
{
    double Iforce;
    double Irange;

    if(DEBUG_FLAG) printf("inside ValidateIForceAndRange(pins, st)\n");

    // First, validate Iforce and Irange against their range constraints

    
    if (!HsioPpmuIForce->Validate(pins, st.Iforce) || 
        !HsioPpmuIRange->Validate(pins, st.Irange))
      return false;

    // Check if they are single-valued for improved performance:

    if (st.Iforce.GetDataConfig() == SV_SCALAR_S && st.Irange.GetDataConfig() == SV_SCALAR_S)
    {
        Iforce = st.Iforce.GetScalarValue();
        Irange = st.Irange.GetScalarValue();

        // Check to make sure Iforce values lie within the Irange value.

        if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            hsioPpmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                            hsioPpmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                            __FILE__, __LINE__);
            return false;
        }
    }
    else
    {
        // The forces and ranges are not single valued, we have to iterate:
        utl_IPinMLIter      piter;
        utl_IRFloatM1DIter  ifiter (st.Iforce, piter),
                            iriter (st.Irange, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            Iforce = *ifiter;
            Irange = *iriter;

            // Check to make sure Iforce values lie within the Irange value.

            if (fabs(Iforce) > (fabs(Irange) + std::numeric_limits<double>::epsilon()))
            {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                                UTL_VOID,                       // no pin
                                NO_SITES,                       // no sites
                                hsioPpmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                                hsioPpmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                                __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}


//
// Validate the IFORCE value using the constraints and the current range value.
//
bool HSIO_PPMU_PR_FORCEI_SETUP::ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    SiteIter siter;
    double Iforce;
    double Irange;

    if (DEBUG_FLAG) printf("inside ValidateIForceAndRange(hw_type, pin_index, st)\n");

    // First, validate Iforce and Irange against their range constraints

    if (!HsioPpmuIForce->Validate(hw_type, st.Iforce[pin_index])
                    || !HsioPpmuIRange->Validate(hw_type, st.Irange[pin_index]))
        return false;

    // The forces and ranges may not have the same value for each site, we have to iterate:

    for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        Iforce = st.Iforce[*siter][pin_index];
        Irange = st.Irange[*siter][pin_index];

        // Check to make sure Iforce values lie within the Irange value.

        if (fabs(Iforce) > (fabs(Irange) + numeric_limits<double>::epsilon()))
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current is out of range.",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            hsioPpmuPM->GetPropertyName(VI_PR_IFORCE), FloatS(Iforce),
                            hsioPpmuPM->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(Irange),
                            __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}

//
// Validate the IFORCE value using the constraints and the current range value.
//
bool  HSIO_PPMU_PR_FORCEI_SETUP::ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    double maxVClamp;
    double minVClamp;

    if(DEBUG_FLAG) printf("inside ValidateVClamps \n");

    // First, check whether the Vclamps are disabled properly

    if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID))
    {
        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                            UTL_VOID, NO_SITES,
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
                            __FILE__, __LINE__);
            return false;
        }

        return true;
    }

    // Check the Max and Min Vclamps against their range constraints.

    if (!HsioPpmuVClampMax->Validate(pins, st.Vclampmax) || 
        !HsioPpmuVClampMin->Validate(pins, st.Vclampmin))
      return false;

    // Let's say we have interdependent clamps. Check if they are single-valued for improved performance:

    if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S && st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
    {
        maxVClamp = std::max(std::min(st.Vclampmax.GetScalarValue(), HSIO_PPMU_MAX_VCLAMP_HI), HSIO_PPMU_MAX_VCLAMP_LO);
        minVClamp = std::max(std::min(st.Vclampmin.GetScalarValue(), HSIO_PPMU_MIN_VCLAMP_HI), HSIO_PPMU_MIN_VCLAMP_LO);

        // Check whether the minumim separation constraint between Vclamps is satified

        if ((maxVClamp - minVClamp) < HSIO_PPMU_VCLAMP_DIFF_MIN)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
                            UTL_VOID,                       // no pin
                            NO_SITES,                       // no sites
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MIN),
                            FloatS(minVClamp),
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MAX),
                            FloatS(maxVClamp),
                            "Min separation constraint",
                            FloatS(HSIO_PPMU_VCLAMP_DIFF_MIN),
                            __FILE__, __LINE__);
            return false;
        }
    }
    else
    {
        // The clamps are not single valued, we have to iterate:

        utl_IPinMLIter      piter;
        utl_IRFloatM1DIter  maxiter (st.Vclampmax, piter),
                            miniter (st.Vclampmin, piter);

        for (piter = pins.Begin() ; !piter.End() ; piter++)
        {
            maxVClamp = std::max(std::min(*maxiter, HSIO_PPMU_MAX_VCLAMP_HI), HSIO_PPMU_MAX_VCLAMP_LO);
            minVClamp = std::max(std::min(*miniter, HSIO_PPMU_MIN_VCLAMP_HI), HSIO_PPMU_MIN_VCLAMP_LO);

            // Check whether the minumim separation constraint between Vclamps is satified

            if ((maxVClamp - minVClamp) < HSIO_PPMU_VCLAMP_DIFF_MIN)
            {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
                                *piter,                 // pin/site info
                                hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MIN),
                                FloatS(minVClamp),
                                hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MAX),
                                FloatS(maxVClamp),
                                "Min separation constraint",
                                FloatS(HSIO_PPMU_VCLAMP_DIFF_MIN),
                                __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

//
// Validate the IFORCE value using the constraints and the current range value.
//
bool HSIO_PPMU_PR_FORCEI_SETUP::ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    SiteIter siter;
    double maxVClamp;
    double minVClamp;

    if(DEBUG_FLAG) printf("inside ValidateVClamps HT\n");

    // First, check whether the Vclamps are disabled properly

    if ((st.Vclampmin == UTL_VOID) || (st.Vclampmax == UTL_VOID)) {
        if ((st.Vclampmin != UTL_VOID) || (st.Vclampmax != UTL_VOID)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VI_VCLAMP_MIN and VI_VCLAMP_MAX mismatch (both must set to either valid values or UTL_VOID).",
                            UTL_VOID, NO_SITES,
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax,
                            __FILE__, __LINE__);
            return false;
        }
        return true;
    }

    // Check the Max and Min Vclamps against their range constraints.

    if (!HsioPpmuVClampMin->Validate(hw_type, st.Vclampmin[pin_index])
                    || !HsioPpmuVClampMax->Validate(hw_type, st.Vclampmax[pin_index]))
        return false;

    // The clamps may not be single valued for all sites, we have to iterate:

    for (siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        maxVClamp = std::max(std::min(st.Vclampmax[*siter][pin_index], HSIO_PPMU_MAX_VCLAMP_HI), HSIO_PPMU_MAX_VCLAMP_LO);
        minVClamp = std::max(std::min(st.Vclampmin[*siter][pin_index], HSIO_PPMU_MIN_VCLAMP_HI), HSIO_PPMU_MIN_VCLAMP_LO);

        // Check that the minumim separation constraint between Vclamps is satified

        if ((maxVClamp - minVClamp) < HSIO_PPMU_VCLAMP_DIFF_MIN)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
                            hw_type,                        // harddware type
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MIN),
                            FloatS(minVClamp),
                            hsioPpmuPM->GetPropertyName(VI_PR_VCLAMP_MAX),
                            FloatS(maxVClamp),
                            "Min separation constraint",
                            FloatS(HSIO_PPMU_VCLAMP_DIFF_MIN),
                            __FILE__, __LINE__);
            return false;
        }
    }
                return true;
}


//
// Validate Force and Clamp Info
//
bool HSIO_PPMU_PR_FORCEI_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Validate : Task %d\n", st.Task);

    //    Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
    //    can save the values into the property cache in the  event of data entry when the Write method will not be called.
    //
    switch (st.Task) {
        case UTL_VI_FORCEI_TASK: {
            if (!HsioPpmuIForce->Validate(pins, st.Iforce))
              return false;
            return true;
        }
        case UTL_VI_FORCEI_WITH_RANGE_TASK: {
            if (!HsioPpmuIForce->Validate(pins, st.Iforce) || 
                !HsioPpmuIRange->Validate(pins, st.Irange))
              return false;
            return true;
        }
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
            //    set clamps uses forceV setup so this
            //    needs to be done inside the switch since set clamps doesnt have a range or voltage
            //
            if (!HsioPpmuIForce->Validate(pins, st.Iforce) || 
                !HsioPpmuIRange->Validate(pins, st.Irange))
              return false;

            return ValidateVClamps(pins, st);
        }
        case UTL_VI_SET_VCLAMPS_TASK: {
            return ValidateVClamps(pins, st);
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEI_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
    }
    return false;
}

//
// Validate Force and Clamp Info
//
bool HSIO_PPMU_PR_FORCEI_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Validate  hw_type : Task %d\n", st.Task);

    // Call the validate methods of the atomic properties, for which
    // there have to be global references:
    //
    switch (st.Task) {
        case UTL_VI_FORCEI_TASK: {
            if (!HsioPpmuIForce->Validate(hw_type, st.Iforce[pin_index]))
                return false;
            return true;
        }
        case UTL_VI_FORCEI_WITH_RANGE_TASK: {
            if (!HsioPpmuIForce->Validate(hw_type, st.Iforce[pin_index])
                    || !HsioPpmuIRange->Validate(hw_type, st.Irange[pin_index]))
                return false;
            return true;
        }
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
            if (!HsioPpmuIForce->Validate(hw_type, st.Iforce[pin_index])
                    || !HsioPpmuIRange->Validate(hw_type, st.Irange[pin_index]))
                return false;

            return ValidateVClamps(hw_type, pin_index, st);
        }
        case UTL_VI_SET_VCLAMPS_TASK: {

            if (!HsioPpmuVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) || !HsioPpmuVClampMax->Validate(hw_type,
                    st.Vclampmax[pin_index]))
                return false;

            return ValidateVClamps(hw_type, pin_index, st);
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (FORCEI_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
    }
    return false;
}



void HSIO_PPMU_PR_FORCEI_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

    if (DEBUG_FLAG)
        printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : Task %d\n", st.Task);

    utl_IPinMLIter pIter;
    utl_IRFloatM1DIter iForceIter(st.Iforce, pIter);
    utl_IRFloatM1DIter iRangeIter(st.Irange, pIter);

    bool redundant = true;
    double null_val = TR_NO_FLOAT;
    double i_range = TR_NO_FLOAT;
    double v_range = TR_NO_FLOAT;
    double clamp_lo = TR_NO_FLOAT;
    double clamp_hi = TR_NO_FLOAT;
    double delay = TR_NO_FLOAT;
    const ev_RTLS_on_off state(APPLY);

    switch (st.Task) {
        case UTL_VI_FORCEI_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case UTL_VI_FORCEI_TASK \n");

            //
            //    do the deed a pin at a time and update the cache
            //
            
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
#ifdef    SHOW_WORK
                printf( "\t\tIn UTL_VI_FORCEI_TASK : pinIndex %d : clamp_lo  %.5f  clamp_hi  %.5f  iforce  %.5f  irange  %.5f\n",
                        pinIndex, clamp_lo, clamp_hi, *iForceIter, i_range );
#endif
                HsioCtrl->serdesCurrentPpmu.SetCurrent(pins, pinIndex, st.Iforce, i_range, clamp_lo, clamp_hi, state,
                        delay);
                //                    current_ppmu( pinPgid, f_value[ nextPin ], i_range, clamp_lo, clamp_hi, state, delay );
            }

            //    Need to update the cache AFTER a successful
            //    write to the hardware:
            //
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_I));
            HsioPpmuIForce->SetCache(pins, st.Iforce);
            break;
        }
        case UTL_VI_FORCEI_WITH_RANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case UTL_VI_FORCEI_WITH_RANGE_TASK \n");

            //
            //    search entire SVs since we are looking for range values not just redundacy
            //    need to make two passes - first to get the range;
            //    second to apply value against settings for redundancy check
            //
            i_range = -999.0;
            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();
                if (*iRangeIter > i_range) {
                    i_range = *iRangeIter; //    new max
                }
            }

            //
            //    do the deed a pin at a time and update the cache
            //
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
#ifdef    SHOW_WORK
                printf( "\t\tIn UTL_VI_FORCEI_WITH_RANGE_TASK : pinIndex %d : clamp_lo  %.5f  clamp_hi  %.5f  iforce  %.5f  irange  %.5f\n",
                        pinIndex, clamp_lo, clamp_hi, *iForceIter, i_range );
#endif
                HsioCtrl->serdesCurrentPpmu.SetCurrent(pins, pinIndex, st.Iforce, i_range, clamp_lo, clamp_hi, state,
                        delay);
            }

            //    Need to update the cache AFTER a successful
            //    write to the hardware:
            //
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_I));
            HsioPpmuIForce->SetCache(pins, st.Iforce);
            HsioPpmuIRange->SetCache(pins, FloatM1D(pins.GetNumPins(), i_range));
            break;
        }
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK: // This is similar to the above, just adding the clamp processing.
        {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case UTL_VI_FORCEI_WITH_CLAMPS_TASK \n");

            //
            //    search entire SVs since we are looking for range, min and max clamp values, not just redundacy
            //    need to make two passes - first to get the range, min & max clamp;
            //    second to apply values against settings for redundancy check
            //
            if (st.Vclampmax.Valid() && st.Vclampmin.Valid()) {
                clamp_lo = 999.0;
                clamp_hi = -999.0;
                i_range = -999.0;

                utl_IRFloatM1DIter vClampMaxIter(st.Vclampmax, pIter);
                utl_IRFloatM1DIter vClampMinIter(st.Vclampmin, pIter);

                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    double vClampMin = std::max(std::min(*vClampMinIter, HSIO_PPMU_MIN_VCLAMP_HI), HSIO_PPMU_MIN_VCLAMP_LO);
                    double vClampMax = std::max(std::min(*vClampMaxIter, HSIO_PPMU_MAX_VCLAMP_HI), HSIO_PPMU_MAX_VCLAMP_LO);

                    if (vClampMin < clamp_lo) {
                        clamp_lo = vClampMin; //    new min
                    }

                    if (vClampMax > clamp_hi) {
                        clamp_hi = vClampMax; //    new max
                    }
                    if (*iRangeIter > i_range) {
                        i_range = *iRangeIter; //    new max
                    }
                }
            }
            else {
                // HsioCtrl does not support disable clamp. Open up clamps as loose as possible.

                clamp_hi = HSIO_PPMU_MAX_VCLAMP_HI;
                clamp_lo = HSIO_PPMU_MIN_VCLAMP_LO;
                i_range = -999.0;

                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    if (*iRangeIter > i_range) {
                        i_range = *iRangeIter; //    new max
                    }
                }
            }

            //
            //    do the deed a pin at a time and update the cache
            //
            
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
#ifdef    SHOW_WORK
                printf( "\t\tIn UTL_VI_FORCEI_WITH_CLAMPS_TASK : pinIndex %d : clamp_lo  %.5f  clamp_hi  %.5f  iforce  %.5f  irange  %.5f\n",
                        pinIndex, clamp_lo, clamp_hi, *iForceIter, i_range );
#endif
                HsioCtrl->serdesCurrentPpmu.SetCurrent(pins, pinIndex, st.Iforce, i_range, clamp_lo, clamp_hi, state,
                        delay);
            }

            //    Need to update the cache AFTER a successful
            //    write to the hardware:
            //
            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_I));
            HsioPpmuIForce->SetCache(pins, st.Iforce);
            HsioPpmuIRange->SetCache(pins, FloatM1D(pins.GetNumPins(), i_range));
            HsioPpmuVClampMin->SetCache(pins, FloatM1D(pins.GetNumPins(), clamp_lo));
            HsioPpmuVClampMax->SetCache(pins, FloatM1D(pins.GetNumPins(), clamp_hi));
            break;
        }
        case UTL_VI_SET_VCLAMPS_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tinside UTL_VI_FORCEI_SETUP_STRUCT Write : case UTL_VI_SET_VCLAMPS_TASK \n");

            //
            //    search entire SVs since we are looking for min and max clamp values, not just redundacy
            //    need to make two passes - first to get the min & max clamp,
            //    second to apply values against settings for redundancy check
            //
            if (st.Vclampmax.Valid() && st.Vclampmin.Valid()) {
                clamp_lo = 999.0;
                clamp_hi = -999.0;

                utl_IRFloatM1DIter vClampMaxIter(st.Vclampmax, pIter);
                utl_IRFloatM1DIter vClampMinIter(st.Vclampmin, pIter);

                for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                    double vClampMin = std::max(std::min(*vClampMinIter, HSIO_PPMU_MIN_VCLAMP_HI), HSIO_PPMU_MIN_VCLAMP_LO);
                    double vClampMax = std::max(std::min(*vClampMaxIter, HSIO_PPMU_MAX_VCLAMP_HI), HSIO_PPMU_MAX_VCLAMP_LO);

                    if (vClampMin < clamp_lo) {
                        clamp_lo = vClampMin; //    new min
                    }

                    if (vClampMax > clamp_hi) {
                        clamp_hi = vClampMax; //    new max
                    }
                }
            }
            else {
                // HsioCtrl does not support disable clamp. Open up clamps as loose as possible.

                clamp_hi = HSIO_PPMU_MAX_VCLAMP_HI;
                clamp_lo = HSIO_PPMU_MIN_VCLAMP_LO;
            }

            //
            //    do the deed a pin at a time and update the cache
            //
            for (pIter = pins.Begin(NO_SITES); !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
#ifdef    SHOW_WORK
                printf( "\t\tIn UTL_VI_SET_VCLAMPS_TASK : pinIndex %d : clamp_lo  %.5f  clamp_hi  %.5f\n",
                        pinIndex, clamp_lo, clamp_hi);
#endif
                //                    current_ppmu( pinPgid, null_val, i_range, clamp_lo, clamp_hi, state, delay );
                HsioCtrl->serdesCurrentPpmu.SetCurrent(pins, pinIndex, st.Iforce, i_range, clamp_lo, clamp_hi, state,
                        delay);
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance    = (*pIter).GetInstance();
                HsioPpmuVClampMin->SetCache(instance, clamp_lo);
                HsioPpmuVClampMax->SetCache(instance, clamp_hi);
            }

            HsioPpmuForceType->SetCache(pins, EnumM1D<UTL::VI_FORCE_TYPE> (pins.GetNumPins(), VI_FORCE_I));
            break;
        }
    }

#undef    SHOW_WORK

    //    Queue a settling delay. Note that this might depend on the setup (e.g. range, etc.).
    //    The Delay Manager can be obtained from the driver base class and stored globally.
    //
    DelayManager->QueueSystemDelay(10e-5); // e.g. 10us

}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Measurement
//

class HSIO_PPMU_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    HSIO_PPMU_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }

    void Write(const utl_IPinML& pins, const int& value);

};

void HSIO_PPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
    /*
     "    Number of samples - 1
     "    Inter-sample delay - 0s
     "    Measure filter mode - VI_MEASURE_FILTER_OFF
     "    Measure range - maximum open
     "    Invalid measure value - UTL_FAIL_VALUE

     SetMeasureSamples       (pins, 1);
     SetMeasureDelay         (pins, 0.0);
     SetMeasureFilterType    (pins, VI_FILTER_BYPASS);
     SetMeasureVRange        (pins, HSIO_PPMU_MAX_VFORCE);
     SetMeasureIRange        (pins, HSIO_PPMU_MAX_IFORCE);
     SetInvalidMeasureValue  (pins, 0.0);
     */

    if (DEBUG_FLAG)
        printf("\t\tMeasure Init  \n ");

    int lastPgid = -1;
    int nextPin = 0;
    int instance;
    utl_IPinMLIter pIter;
    for (pIter = pins.Begin(); !pIter.End(); pIter++) {
        int pinPgid = (*pIter).GetPgid();
        if (lastPgid != pinPgid) {
            lastPgid = pinPgid;
            nextPin++;
        }
        instance = (*pIter).GetInstance();
#ifdef    SHOW_WORK
        printf( "\t\tIn Write, UTL_VI_PR_MEASURE_INITIALIZE : instance  %d : pgid  %d\n", instance, pinPgid );
#endif

        HsioPpmuMeasType->SetCache(instance, VI_MEASURE_UNDEFINED);
        HsioPpmuMeasVRange->SetCache(instance, HSIO_PPMU_MAX_VFORCE);
        HsioPpmuMeasIRange->SetCache(instance, HSIO_PPMU_MAX_IFORCE);
        HsioPpmuMeasMode->SetCache(instance, VI_MEASURE_AVERAGE);
        HsioPpmuInvMeasValue->SetCache(instance, UTL_FAIL_VALUE);

        HsioPpmuMeasFilterType->SetCache(instance, VI_FILTER_BYPASS);

        HsioPpmuMeasSamples->SetCache(instance, 1);
        HsioPpmuMeasDelay->SetCache(instance, 0.0);
    }
}

class HSIO_PPMU_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:
    HSIO_PPMU_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }

    void Write(const utl_IPinML& pins, const int& value)
    {
        if (DEBUG_FLAG)
            printf("\t\tMeasure Clear  \n ");

        int instance;
        utl_IPinMLIter pIter;
        for (pIter = pins.Begin(); !pIter.End(); pIter++) {
            instance = (*pIter).GetInstance();
#ifdef    SHOW_WORK
            printf( "\t\tIn Write, UTL_VI_PR_MEASURE_CLEAR : instance  %d\n", instance );
#endif
        }
    }
};

class HSIO_PPMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

};

bool HSIO_PPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (DEBUG_FLAG)
        printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate called\n");

    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&) value;

    utl_IPinMLIter pIter;

    utl_IREnumM1DIter measModeIter(st.MeasMode, pIter);
    utl_IRFloatM1DIter rangeIter(st.Range, pIter);
    utl_IRUnsignedM1DIter samplesIter(st.Samples, pIter);
    utl_IRFloatM1DIter delayIter(st.Delay, pIter);
    utl_IRFloatM1DIter filterFreqIter(st.FilterFrequency, pIter);

    //    utl_IPinMLIter        refPinsIter       ( st.RefPins,        pIter );
    //    utl_IREnumM1DIter    filterTypeIter    ( st.FilterType,    pIter );
    //    utl_IREnumM1DIter    measTypeIter    ( st.MeasType,         pIter );

    bool isValid = true;
    switch (st.Task) {
        case UTL_VI_MEASURE_START_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Start task\n");

#ifdef    SHOW_WORK
            printf( "\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Start task\n" );
#endif

            VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType) || !hsioPpmuPM->ValidateProperty(
                    VI_PR_MEASURE_MODE, pins, st.MeasMode) //    samples or average
                    || !hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples) || !hsioPpmuPM->ValidateProperty(
                    VI_PR_MEASURE_DELAY, pins, st.Delay)) {
                isValid = false;
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                switch (st.MeasType) {
                    case VI_MEASURE_I: // Measure current.
                    {
                        if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range)) {
                            isValid = false;
                        }
                        break;
                    }
                    case VI_MEASURE_V: // Measure voltage.
                    {
                        if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range)) {
                            isValid = false;
                        }
                        break;
                    }
                    case VI_MEASURE_VDIFF: // Measure diffential voltage.
                    case VI_MEASURE_V_I: // Measure voltage and current.
                    case VI_MEASURE_RAIL_MAX: // Measure high rail voltage.
                    case VI_MEASURE_RAIL_MIN: // Measure high low voltage.
                    case VI_MEASURE_MS_HS: // Measure MS-HS difference.
                    case VI_MEASURE_MS_LS: // Measure MS-LS difference.
                    case VI_MEASURE_VCHARGE: // Measure charge voltage.
                    default: {
                        isValid = false;
                        break;
                    }
                }
            }
            break;
        }
        case UTL_VI_ATOMIC_MEASURE_START_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Atomic Start task\n");

#ifdef    SHOW_WORK
            printf( "\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Atomic Start task\n" );
#endif

            VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType) || !hsioPpmuPM->ValidateProperty(
                    VI_PR_MEASURE_MODE, pins, st.MeasMode)) //    samples or average
            {
                isValid = false;
            }

            break;
        }
        case UTL_VI_MEASURE_VRANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for VRange task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range)) {
                isValid = false;
            }
            break;
        }
        case UTL_VI_MEASURE_IRANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for IRange task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range)) {
                isValid = false;
            }
            break;
        }
        case UTL_VI_MEASURE_SAMPLES_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Samples task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples)) {
                isValid = false;
            }
            break;
        }
        case UTL_VI_MEASURE_DELAY_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Delay task\n");

            if (!hsioPpmuPM->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay)) {
                isValid = false;
            }
            break;
        }
        case UTL_VI_MEASURE_VAVERAGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for VAverage task\n");

#if 0
            if ( ! hsioPpmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples ) )
            {
                isValid = false;
            }
#endif
            break;
        }
        case UTL_VI_MEASURE_IAVERAGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for IAverage task\n");

#if 0
            if ( ! hsioPpmuPM->ValidateProperty( VI_PR_MEASURE_SAMPLES, pins, st.Samples ) )
            {
                isValid = false;
            }
#endif
            break;
        }
        case UTL_VI_MEASURE_FILTER_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Filter task\n");

#ifdef    SHOW_WORK
            printf( "\t\tHSIO_PPMU_PR_MEASURE_SETUP::Validate for Filter task\n" );
#endif

#if 0
            VIFilterTypeM1D filterType( pins.GetNumPins(), VIFilterTypeM(st.FilterType) );

            if ( ! hsioPpmuPM->ValidateProperty( VI_PR_MEASURE_FILTER_TYPE, pins, filterType )
                    || ! hsioPpmuPM->ValidateProperty( VI_PR_MEASURE_FILTER_FREQUENCY, pins, st.FilterFrequency ) )
            {
                isValid = false;
            }
#endif
            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (MEASURE_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            isValid = false;
        }
    }

    if (DEBUG_FLAG)
        printf("\n");
    return isValid;
}

bool HSIO_PPMU_PR_MEASURE_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    if (DEBUG_FLAG)
        printf("OVI_PR_MEASURE_SETUP Validate hdw type \n ");

    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&) value;

    switch (st.Task) {
        case UTL_VI_MEASURE_START_TASK: {
            // st.MeasType can only be VI_MEASURE_I or VI_MEASURE_V
            if (st.MeasType != VI_MEASURE_I && st.MeasType != VI_MEASURE_V)
                return false;

            if (!HsioPpmuMeasType->Validate(hw_type, VIMeasureTypeM(st.MeasType)))
                return false;
            if (!HsioPpmuMeasMode->Validate(hw_type, st.MeasMode[pin_index]))
                return false;
            if (st.MeasType == VI_MEASURE_I) {
                if (!HsioPpmuMeasIRange->Validate(hw_type, st.Range[pin_index]))
                    return false;
            } else {
                if (!HsioPpmuMeasVRange->Validate(hw_type, st.Range[pin_index]))
                    return false;
            }
            if (!HsioPpmuMeasSamples->Validate(hw_type, st.Samples[pin_index]))
                return false;
            if (!HsioPpmuMeasDelay->Validate(hw_type, st.Delay[pin_index]))
                return false;

            break;
        }
        case UTL_VI_ATOMIC_MEASURE_START_TASK: {
            // st.MeasType can only be VI_MEASURE_I or VI_MEASURE_V
            if (st.MeasType != VI_MEASURE_I && st.MeasType != VI_MEASURE_V)
                return false;

            if (!HsioPpmuMeasType->Validate(hw_type, VIMeasureTypeM(st.MeasType)))
                return false;
            if (!HsioPpmuMeasMode->Validate(hw_type, st.MeasMode[pin_index]))
                return false;

            break;
        }
        case UTL_VI_MEASURE_VRANGE_TASK: {
            if (!HsioPpmuMeasVRange->Validate(hw_type, st.Range[pin_index]))
                return false;
            break;
        }
        case UTL_VI_MEASURE_IRANGE_TASK: {
            if (!HsioPpmuMeasIRange->Validate(hw_type, st.Range[pin_index]))
                return false;
            break;
        }
        case UTL_VI_MEASURE_SAMPLES_TASK: {
            if (!HsioPpmuMeasSamples->Validate(hw_type, st.Samples[pin_index]))
                return false;
            break;
        }
        case UTL_VI_MEASURE_DELAY_TASK: {
            if (!HsioPpmuMeasDelay->Validate(hw_type, st.Delay[pin_index]))
                return false;
            break;
        }
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK: {
            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (OVI_PR_MEASURE_SETUP)", NO_SITES, UTL_VOID, __FILE__,
                    __LINE__);
            return false;
        }

    }

    if (DEBUG_FLAG)
        printf("\n");

    return true;
}

void HSIO_PPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (DEBUG_FLAG)
        printf("\t\tWrite HSIO_PPMU_PR_MEASURE_SETUP\n ");

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&) value;

    utl_IPinMLIter pIter;

    utl_IREnumM1DIter measModeIter(st.MeasMode, pIter);
    utl_IRFloatM1DIter rangeIter(st.Range, pIter);
    utl_IRUnsignedM1DIter samplesIter(st.Samples, pIter);
    utl_IRFloatM1DIter delayIter(st.Delay, pIter);
    utl_IRFloatM1DIter filterFreqIter(st.FilterFrequency, pIter);

    //    utl_IREnumM1DIter        measTypeIter    ( st.MeasType,             pIter );
    //    utl_IRFloatM1DIter        refPinsIter       ( st.RefPins,        pIter );
    //    utl_IRFloatM1DIter        filterTypeIter    ( st.FilterType,        pIter );

    bool redundant = true;
    switch (st.Task) {
        case UTL_VI_MEASURE_START_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tIn Write, UTL_VI_MEASURE_START_TASK\n");

            VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
            utl_IREnumM1DIter measTypeIter(measType, pIter);

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuMeasType->IsRedundant(instance, *measTypeIter) || !HsioPpmuMeasMode->IsRedundant(instance,
                        *measModeIter) || !HsioPpmuMeasDelay->IsRedundant(instance, *delayIter)
                        || !HsioPpmuMeasSamples->IsRedundant(instance, *samplesIter)) {
                    redundant = false;
                    break;
                }
                if ((st.MeasType == VI_MEASURE_I) && !HsioPpmuMeasIRange->IsRedundant(instance, *rangeIter)) {
                    redundant = false;
                    break;
                } else if ((st.MeasType == VI_MEASURE_V) && !HsioPpmuMeasVRange->IsRedundant(instance, *rangeIter)) {
                    redundant = false;
                    break;
                }
            }
            if (redundant) {
                return;
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int pinPgid = (*pIter).GetPgid();
                int instance = (*pIter).GetInstance();

                if (DEBUG_FLAG)
                    printf("\t\tIn Write, UTL_VI_MEASURE_START_TASK : instance  %d\n", instance);

                VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE) (st.MeasType);
                VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) (*measModeIter);
                unsigned int samples = *samplesIter;
                double delay = *delayIter;
                double range = *rangeIter;

                //    Need to update the cache AFTER a successful  write to the hardware:
                //
                HsioPpmuMeasType->SetCache(instance, *measTypeIter);
                HsioPpmuMeasMode->SetCache(instance, *measModeIter);
                HsioPpmuMeasSamples->SetCache(instance, *samplesIter);
                HsioPpmuMeasDelay->SetCache(instance, *delayIter);
                if (measType == VI_MEASURE_I) {
                    HsioPpmuMeasIRange->SetCache(instance, *rangeIter);
                } else {
                    HsioPpmuMeasVRange->SetCache(instance, *rangeIter);
                }
            }

            break; //    UTL_VI_MEASURE_START_TASK
        }
        case UTL_VI_ATOMIC_MEASURE_START_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tIn Write, UTL_VI_ATOMIC_MEASURE_START_TASK\n");

            VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
            utl_IREnumM1DIter measTypeIter(measType, pIter);

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                if (!HsioPpmuMeasType->IsRedundant(instance, *measTypeIter) || !HsioPpmuMeasMode->IsRedundant(instance,
                        *measModeIter)) {
                    redundant = false;
                    break;
                }
            }
            if (redundant) {
                return;
            }

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int pinPgid = (*pIter).GetPgid();
                int instance = (*pIter).GetInstance();

                if (DEBUG_FLAG)
                    printf("\t\tIn Write, UTL_VI_MEASURE_START_TASK : instance  %d\n", instance);

                VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE) (st.MeasType);
                VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) (*measModeIter);

                //
                //    Need to update the cache AFTER a successful  write to the hardware:
                //
                HsioPpmuMeasType->SetCache(instance, *measTypeIter);
                HsioPpmuMeasMode->SetCache(instance, *measModeIter);
            }

            break; //    UTL_VI_ATOMIC_MEASURE_START_TASK
        }
        case UTL_VI_MEASURE_VRANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for VRange task\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                HsioPpmuMeasVRange->SetCache(instance, *rangeIter);
            }
            break; //    UTL_VI_MEASURE_VRANGE_TASK
        }
        case UTL_VI_MEASURE_IRANGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for IRange task\n");
            double i_range = -999.0;
            double delay = 0.0;
            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();
                if (*rangeIter > i_range) {
                    i_range = *rangeIter; //    new max
                }
            }
            HsioCtrl->serdesVoltagePpmu.SetIRange(pins, -1, FloatM1D(pins.GetNumPins(),TR_NO_FLOAT), i_range, delay);

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();
                HsioPpmuMeasIRange->SetCache(instance, *rangeIter);
                
            }
            break; //    UTL_VI_MEASURE_IRANGE_TASK
        }
        case UTL_VI_MEASURE_SAMPLES_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for Samples Diff task\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                HsioPpmuMeasSamples->SetCache(instance, *samplesIter);
            }
            break; //    UTL_VI_MEASURE_SAMPLES_TASK
        }
        case UTL_VI_MEASURE_DELAY_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for Delay Diff task\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                HsioPpmuMeasDelay->SetCache(instance, *delayIter);
            }
            break; //    UTL_VI_MEASURE_DELAY_TASK
        }
        case UTL_VI_MEASURE_VAVERAGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for VAverage Diff task\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                HsioPpmuMeasType->SetCache(instance, VI_MEASURE_V);
            }
            break;
        }
        case UTL_VI_MEASURE_IAVERAGE_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for IAverage Diff task\n");

            for (pIter = pins.Begin(); !pIter.End(); pIter++) {
                int instance = (*pIter).GetInstance();

                HsioPpmuMeasType->SetCache(instance, VI_MEASURE_I);
            }
            break;
        }
        case UTL_VI_MEASURE_FILTER_TASK: {
            if (DEBUG_FLAG)
                printf("\t\tHSIO_PPMU_PR_MEASURE_SETUP::Write for Filter task\n");

            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (MEASURE_SETUP)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }
    return;
}

class HSIO_PPMU_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PPMU_PR_TRIGGER_CONNECT():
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
                    "Triggers are not supported by HSIO PPMU.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
        }
    }
};

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Initialization of Instrument for Unison
//

class HSIO_PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    HSIO_PPMU_PR_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {
    }

    void Write(const utl_IPinML& pins, const int& value);

};

void HSIO_PPMU_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
    if (DEBUG_FLAG)
        printf("\t\tInitialize  \n ");

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    int32 tch = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_1, -1);
    while ((tch = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int instance = HsioChanIter.GetInstance();
        HsioPpmuConnectPath->SetCache(instance, VI_DISCONNECTED);
        HsioPpmuConfigMode->SetCache (instance, VI_CONFIG_CONTINUOUS);
        HsioPpmuSwitchMode->SetCache (instance, VI_SWITCH_HOT);
        HsioPpmuGateState->SetCache  (instance, VI_GATE_ON);

        //
        // if in vcom mode which using ppmu forceV, don't init forceV
        //
        if ( ! HsioCtrl->StateMachine.GetHSIOVComFlag(instance)) {
            // disconnect ppmu
            HsioCtrl->HsioWrite(BPMUDRVCFG, tch, (unsigned int) 0x4800, "w BPMUDRVCFG.%d(t) 0x%08x");
            // force 0v
            HsioCtrl->HsioWrite(BPMUVF, tch, (unsigned int) 0, "w BPMUVF.%d(t) 0x%08x");
            HsioPpmuVForce->SetCache(instance, 0.0);
            // set to forceV
            HsioCtrl->HsioWrite(BPMUCFG, tch, (unsigned int) 0x2, "w BPMUCFG.%d(t) 0x%08x");
            HsioPpmuForceType->SetCache(instance, VI_FORCE_V);
            // set initial PMU voltage range
            HsioCtrl->HsioWrite(BPMUVRANGE, tch, (unsigned int) 0xD28, "w BPMUVRANGE.%d(t) 0x%08x"); // only one range
            HsioPpmuVRange->SetCache(instance, HSIO_PPMU_MAX_VFORCE);
        }

        // API document only requires 0 VForce only when instrument has no IForce capability.
        // set here anyway regardless of Vcom mode or not to keep ppmu forceV cache clean
        HsioPpmuVForce->SetCache(instance, 0.0);

        // set iclamp range to 8mA
        HsioCtrl->HsioWrite(BPMUIRANGE, tch, (unsigned int) 0x140, "w BPMUIRANGE.%d(t) 0x%08x");
        HsioPpmuIRange->SetCache(instance, HSIO_PPMU_IRANGE0);
        
        // force 0 current
        HsioCtrl->HsioWrite(BPMUIF, tch, (unsigned int) 0, "w BPMUIF.%d(t) 0x%08x"); // 0 current for IF
        HsioPpmuIForce->SetCache(instance, 0.0);

        // disable I & V clamps and enable tightloop
        HsioCtrl->HsioWrite(BPMUCFG, tch, (unsigned int) 0x8830, "w BPMUCFG.%d(t) 0x%08x");

//        HsioCtrl->HsioWrite(BPMUICH, tch, (unsigned int) 0x3555, "w BPMUICH.%d(t) 0x%08x");   // PMU current clamp hi value (10ma): From hsio_system_reset.cpp.  This number can be 3 times higher.
        HsioCtrl->HsioWrite(BPMUICH, tch, (double) 0.01, "w BPMUICH.%d(t) %f");   // PMU current clamp hi value (10ma): From hsio_system_reset.cpp.  This number can be 3 times higher.
//        HsioCtrl->HsioWrite(BPMUICL, tch, (unsigned int) 0xCAAB, "w BPMUICL.%d(t) 0x%08x");   // PMU current clamp lo value (-10ma)
        HsioCtrl->HsioWrite(BPMUICL, tch, (double) -0.01, "w BPMUICL.%d(t) 0x%f");   // PMU current clamp lo value (-10ma)
        // changing iclamp values is not supported by cal data at this phase. So, no cache update.

//        HsioCtrl->HsioWrite(BPMUVCH, tch, (unsigned int) 0x2AAA, "w BPMUVCH.%f(t) 0x%08x"); // PMU voltage clamp hi value (2v): Not matching with cache init value
        HsioCtrl->HsioWrite(BPMUVCH, tch, (double) 2.0, "w BPMUVCH.%d(t) %f"); // PMU voltage clamp hi value (2v): Not matching with cache init value

        HsioPpmuVClampMax->SetCache(instance, HSIO_PPMU_MAX_VCLAMP_HI);
//        HsioCtrl->HsioWrite(BPMUVCL, tch, (unsigned int) 0xF555, "w BPMUVCL.%d(t) 0x%08x"); // PMU voltage clamp lo value (-0.5v)
        HsioCtrl->HsioWrite(BPMUVCL, tch, (double) -0.5, "w BPMUVCL.%f(t) %f"); // PMU voltage clamp lo value (-0.5v)
        HsioPpmuVClampMin->SetCache(instance, HSIO_PPMU_MIN_VCLAMP_LO);

        // clear Lodi over voltage fault alarm
        HsioCtrl->HsioWrite(BFAULT, tch, (unsigned int) 0xFF, "w BFAULT.%d(t) 0x%08x" );

        HsioPpmuMeasType->SetCache  (instance, VI_MEASURE_UNDEFINED);
        HsioPpmuMeasVRange->SetCache(instance, HSIO_PPMU_MAX_VFORCE);
        HsioPpmuMeasIRange->SetCache(instance, HSIO_PPMU_IRANGE0);

        HsioPpmuMeasMode->SetCache(instance, VI_MEASURE_AVERAGE);
        HsioPpmuInvMeasValue->SetCache(instance, UTL_FAIL_VALUE);

        HsioPpmuMeasFilterType->SetCache(instance, VI_FILTER_BYPASS);
        HsioPpmuMeasFilterFreq->SetCache(instance, 0.0);

        HsioPpmuMeasSamples->SetCache(instance, 1);
        HsioPpmuMeasDelay->SetCache(instance, 0.0);
    }

#ifdef    SHOW_WORK
    printf( "\n\n" );
#endif
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// constructor
//

// constructor creates single object 
HSIO_PPMU_DRIVER::HSIO_PPMU_DRIVER() :
    UTL_DRIVER(HSIO_PPMU_NAME, HSIO_PPMU_GENERIC_NAME, HSIO_PPMU_VERSION, UTL_DRIVER_TYPE_PHYSICAL, UTL_DRIVER_NOT_SELF_SUFFICIENT)
//  : UTL_DRIVER( HSIO_PPMU_NAME, HSIO_PPMU_GENERIC_NAME,
//                  HSIO_PPMU_VERSION, UTL_DRIVER_TYPE_PHYSICAL, UTL_DRIVER_NOT_SELF_SUFFICIENT)
// add this constructor instead when the cross library idriver dependency is resolved
{
    HWTypeHSIOTx = RegisterHardwareType(LTXC::UTL_HWTYPE_HSIO_TX);
    HWTypeHSIORx = RegisterHardwareType(LTXC::UTL_HWTYPE_HSIO_RX);
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//    Initialize driver
//

void HSIO_PPMU_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    }

    int MaxResourcesPerModule = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_MODULE");

    RegisterProperty(new HSIO_PPMU_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE+UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(new HSIO_PPMU_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(HsioPpmuConfigV = new HSIO_PPMU_PR_CONFIG_V(VI_PR_CONFIG_V, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuConfigI = new HSIO_PPMU_PR_CONFIG_I(VI_PR_CONFIG_I, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuConfigMode = new HSIO_PPMU_PR_CONFIG_MODE(VI_PR_CONFIG_MODE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE
                    + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuConnectPath = new HSIO_PPMU_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuHSConnectMode = new HSIO_PPMU_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuLSConnectMode = new HSIO_PPMU_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuSwitchMode = new HSIO_PPMU_PR_SWITCH_MODE(VI_PR_SWITCH_MODE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE
                    + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuGateState = new HSIO_PPMU_PR_GATE_STATE(VI_PR_GATE_STATE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_CACHE)));

    //
    //            Force
    //
    RegisterProperty(HsioPpmuForceVSetup = new HSIO_PPMU_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP,
             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    //RegisterProperty( new HSIO_PPMU_PR_FORCEV_SETUP      (VI_PR_FORCEV_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE)) );

    //RegisterProperty( new HSIO_PPMU_PR_FORCEV_SETUP      (VI_PR_FORCEV_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE)) );
    //RegisterProperty( new HSIO_PPMU_PR_FORCEV_SETUP_HW      (VI_PR_FORCEV_SETUP_HW,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE)) );

    RegisterProperty(HsioPpmuForceISetup = new HSIO_PPMU_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(HsioPpmuForceType = new HSIO_PPMU_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty(HsioPpmuVForce = new HSIO_PPMU_PR_VFORCE(VI_PR_VFORCE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuVRange = new HSIO_PPMU_PR_VRANGE(VI_PR_VFORCE_RANGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuVClampMin = new HSIO_PPMU_PR_VCLAMP_MIN(VI_PR_VCLAMP_MIN, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuVClampMax = new HSIO_PPMU_PR_VCLAMP_MAX(VI_PR_VCLAMP_MAX, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    RegisterProperty(HsioPpmuIForce = new HSIO_PPMU_PR_IFORCE(VI_PR_IFORCE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuIRange = new HSIO_PPMU_PR_IRANGE(VI_PR_IFORCE_RANGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuIClampMin = new HSIO_PPMU_PR_ICLAMP_MIN(VI_PR_ICLAMP_MIN, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuIClampMax = new HSIO_PPMU_PR_ICLAMP_MAX(VI_PR_ICLAMP_MAX, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

    //
    //            Measure
    //
    RegisterProperty(new HSIO_PPMU_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(new HSIO_PPMU_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(new HSIO_PPMU_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(new HSIO_PPMU_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    RegisterProperty(new HSIO_PPMU_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    //    RegisterProperty ( new HSIO_PPMU_PR_READ_MEASURE_SAMPLES (VI_PR_READ_MEASURE_SAMPLES,(UTL_PROPERTY_DESCRIPTION)     (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));  //cannot have cache

    RegisterProperty(HsioPpmuInvMeasValue = new HSIO_PPMU_PR_INVALID_MEASURE_VALUE(VI_PR_INVALID_MEASURE_VALUE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuMeasMethod = new HSIO_PPMU_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuMeasType = new HSIO_PPMU_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuMeasMode = new HSIO_PPMU_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE
                    + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuMeasVRange = new HSIO_PPMU_PR_MEASURE_VRANGE(VI_PR_MEASURE_VRANGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuMeasIRange = new HSIO_PPMU_PR_MEASURE_IRANGE(VI_PR_MEASURE_IRANGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuMeasSamples = new HSIO_PPMU_PR_MEASURE_SAMPLES(VI_PR_MEASURE_SAMPLES, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuMeasDelay = new HSIO_PPMU_PR_MEASURE_DELAY(VI_PR_MEASURE_DELAY, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuMeasFilterType = new HSIO_PPMU_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuMeasFilterFreq = new HSIO_PPMU_PR_MEASURE_FILTER_FREQUENCY(VI_PR_MEASURE_FILTER_FREQUENCY, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE
                    + UTL_PROPERTY_WITHOUT_CACHE)));

    RegisterProperty(new HSIO_PPMU_PR_INITIALIZE(VI_PR_INITIALIZE,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuTimeout = new HSIO_PPMU_PR_TIMEOUT(VI_PR_TIMEOUT,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuAccuracy = new HSIO_PPMU_PR_ACCURACY(VI_PR_ACCURACY, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE
                    + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuDefaultBandwidth = new HSIO_PPMU_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuWait = new HSIO_PPMU_PR_WAIT(VI_PR_WAIT, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuWaitForCharge = new HSIO_PPMU_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuRailsVsetup = new HSIO_PPMU_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(HsioPpmuVrailMax = new HSIO_PPMU_PR_VRAIL_MAX(VI_PR_VRAIL_MAX, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuVrailMin = new HSIO_PPMU_PR_VRAIL_MIN(VI_PR_VRAIL_MIN, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(HsioPpmuAlarmStatus = new HSIO_PPMU_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(HsioPpmuDutyCycleCredit = new HSIO_PPMU_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT, MaxResourcesPerModule,
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));

    RegisterProperty(new HSIO_PPMU_PR_TRIGGER_CONNECT());

    // Levels object and pin type support. Note that the MCL Executive
    // property is registered in the global_vi driver, because it works by 
    // calling the driver it belongs to.
    RegisterProperty(new VI_LEVELS_INTERPRETER(this, HWTypeHSIOTx));   // Submit either Tx or Rx hardware type
    RegisterProperty(new VI_PIN_TYPE_INTERPRETER(this, HWTypeHSIOTx)); // Submit either Tx or Rx hardware type
    RegisterProperty(new VI_MCL_EXECUTIVE(this, HWTypeHSIOTx));        // Submit either Tx or Rx hardware type

    hsioPpmuPM = ::HSIO_PPMUDriver->GetPropertyManager();

    //
    //    register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument(new HSIO_TX_PPMU_GDT_Instrument(HWTypeHSIOTx));
    RegisterGDTInstrument(new HSIO_RX_PPMU_GDT_Instrument(HWTypeHSIORx));
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Time out and wait
//

// This is called by the driver manager to set OkayToUnload to false
// in the case of HSIO boards; the input value for OkayToUnload is true
void HSIO_PPMU_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (boardName.empty ()) {
        return; // no tester type found (when no user_config)
    } // if (boardName.empty ())
    if (!boardName.compare("PHX"))
        boardName += '_'; // PHX tester
    else if (!boardName.compare("Xseries"))
        boardName.clear(); // legacy tester
    else
        return; // not supported system
    boardName += LTXC::UTL_HWTYPE_HSIO;
    UTL_DRIVER::SetBoardIDs (crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
} // HSIO_PPMU_DRIVER::SetBoardIDs ()

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// process events
//

void HSIO_PPMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
#if 0
    const PinML *myPins = hsioPpmuPM->GetCurrentPins();

    cout << "    ProcessEvent pins : " << *myPins << " : event : " << driver_event << std::endl;
#endif

    //    This routine will be called by system software to communicate system and
    //    program events.
    //
    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED: {
            //    Doing a complete initialization before program load is important
            //    to insure the hardware is in a proper initial state especially
            //    if the previous test session has terminated abnormally.
            //
            //    Doing a complete initialization after program unload is important
            //    for leaving the hardware in a safe state in which it may end up
            //    staying for a long time.
            //
            //    This type of initialization includes opening of relays, resetting
            //    levels, freeing pattern and waveform memories, stopping running
            //    patterns and waveforms, etc.

            //    Initialize hardware here:

            //    VI.Initialize( *myPins );

            //    Initialize the property cache to match the hardware here:
            //
            for (int idx = 0; idx < GetPropertiesNum(); idx++) {
                if (GetProperty(idx)) {
                    GetProperty(idx)->InitializeCache();
                }
            }

            break;
        }
        case UTL_DRIVER_EVENT_END_OF_TEST: {
            //    We get this at the end of the program execution, which may be in the
            //    case of a normal program termination, a fault, or hitting the
            //    Reset button of the OpToolor.
            //    In these cases the instrument driver must put the instrument in a
            //    condition that will insure the safety of the DUT. This requires some
            //    selective initialization including stopping of patterns and
            //    waveforms and removing power from the DUT by disconnecting and
            //    resetting the output levels if necessary.
            //    Note that this reset is part of the test time and only the minimum
            //    necessary actions should be taken here.

            //    A selective initialization of the hardware goes here:

            //    hsio is also Digital and TMU; full init done elsewhere

            //    Selectively initialize the property cache to match the hardware
            //    here:
            //

             GetProperty( VI_PR_CONNECT_PATH     )->InitializeCache();
             GetProperty( VI_PR_HS_CONNECT_MODE     )->InitializeCache();
             GetProperty( VI_PR_LS_CONNECT_MODE     )->InitializeCache();

             GetProperty( VI_PR_FORCE_TYPE         )->InitializeCache();
             GetProperty( VI_PR_VFORCE             )->InitializeCache();
             GetProperty( VI_PR_VFORCE_RANGE     )->InitializeCache();
             GetProperty( VI_PR_VCLAMP_MIN        )->InitializeCache();
             GetProperty( VI_PR_VCLAMP_MAX        )->InitializeCache();

             GetProperty( VI_PR_IFORCE             )->InitializeCache();
             GetProperty( VI_PR_IFORCE_RANGE     )->InitializeCache();
             GetProperty( VI_PR_ICLAMP_MIN        )->InitializeCache();
             GetProperty( VI_PR_ICLAMP_MAX        )->InitializeCache();

             GetProperty( VI_PR_MEASURE_VRANGE     )->InitializeCache();
             GetProperty( VI_PR_MEASURE_IRANGE     )->InitializeCache();
             GetProperty( VI_PR_MEASURE_SAMPLES     )->InitializeCache();
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD: {
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_START: {
            break;
        }
    }
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//     instance
//

extern "C" UTL_DRIVER* get_hsio_ppmu_driver_instance()
{
    if (HSIO_PPMUDriver == NULL) {
        HSIO_PPMUDriver = new HSIO_PPMU_DRIVER();
    }

    return HSIO_PPMUDriver;
}

