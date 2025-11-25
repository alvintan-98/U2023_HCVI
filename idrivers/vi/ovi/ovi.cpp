//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ovi.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical ovi DC power (VI) instrument driver wrappers the CX libraries ovi instrumment driver.
// The strategy is to cache all properties and have one special execute property that uses the cached values.
// with CX (StiVi) APIs.
// 
// IMPLEMENTATION:
// OVI_IDRIVER in managed by the UTL driver managers and used by the generic VI driver.
// Properties that implement generic property IDs.
// Execute property OVI_PR_EXECUTE_M1.
// 
// 2008-12-15 krl performance changes
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "Ovi/Ovi.h"

#include "InitTester.h"
#include "UnisonDriver.h"
#include "ovi.h"
#include <cmath>
#undef min
#undef max
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLConnectionManager.h"
#include "target_name.h"
#include "UTLVIParallelMeasureSupport.h"

#include "StepBusIo.h" // SPR 161669

using namespace std;
namespace {
#define UTL_OVI_MAX_CHANNELS 640
#define UTL_OVI_MAX_SAMPLES 4096

#define OVI_INIT_IRANGE  0.0005

  OVI_DRIVER                  *OVIDriver                = NULL;
  UTL_PROPERTY_MANAGER    *oviPropertyManager   = NULL;
  UTL_DELAY_MANAGER       *DelayManager             = UTL_DELAY_MANAGER::GetDelayManager();
  int                             HWTypeOVI             = UTL_INVALID_HARDWARE_TYPE;
  unsigned              OVIConnID             = 0;

  double const getForceLsb(double const &actualRange) {
    static double const lsbFactor(2.0 / 65535.0);
    return actualRange * lsbFactor;
  }
}
int                             OVI_DRIVER::HWTypeOVI = 0;

#define DEBUG_FLAG false

// Properties.

// instantiation and Initializaiton 
OVI_DRIVER::OVI_DRIVER() 
: UTL_DRIVER(OVI_NAME, OVI_GENERIC_NAME, OVI_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
    {
    // register all supported hardware types
    HWTypeOVI   = RegisterHardwareType("OVI");
    }

// SPR 161669 begin

class OVI_CHANNEL_STATE_CACHE_UPDATE : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the slot, pin, and channel state.
  	OVI_CHANNEL_STATE_CACHE_UPDATE (int slot, int pin) :
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_PER_CHANNEL), Slot(slot), Pin(pin)
    {
  		StiViBoard* testHeadBoard = (StiViBoard*)GetTestHeadBoard(slot, TH_SLOT_OVI);
  		const StiViShadow& shadow = testHeadBoard->GetShadow();
  		ChannelState = shadow.GetChannel(pin);
    }

    /// Check if the cache update is redundant to another by comparing the slot and the pin.
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      const OVI_CHANNEL_STATE_CACHE_UPDATE *oviCacheUpdate(dynamic_cast<const OVI_CHANNEL_STATE_CACHE_UPDATE *>(&cache_update));
      if(oviCacheUpdate == NULL)
        return false;

      // return false if different slot
      if (oviCacheUpdate->Slot != Slot)
        return false;

      // return false if different pin
      return (oviCacheUpdate->Pin == Pin);
    }

    /// Executes the cache update by calling SetCache() of the property and passing the stored cache value.
    virtual void Execute ()
    {
  		StiViBoard* testHeadBoard = (StiViBoard*)GetTestHeadBoard(Slot, TH_SLOT_OVI);
  		StiViShadow& shadow = testHeadBoard->ModShadow();
  		ViChannelState* chs = shadow.GetChannelPtr(Pin);
  		*chs = ChannelState;
    }

  private:

    /// Board slot
    int Slot;

    /// Board pin
    int Pin;

    /// Copy of the channel state
    ViChannelState ChannelState;
};


/// This function saves the original state of the StepTech shadow during sequence recording
void OVIStoreOriginalChannelState(int slot, int pin)
{
    UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
    UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
    if (type != UTL_STORED_STATE_UNKNOWN)
    {
        ssm->RegisterCacheOriginal(new OVI_CHANNEL_STATE_CACHE_UPDATE(slot, pin));
    }

}

/// This function saves the new state of the StepTech shadow during sequence recording
void OVIStoreChannelStateUpdate(int slot, int pin)
{
    UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
    UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
    if (type != UTL_STORED_STATE_UNKNOWN && type != UTL_STORED_STATE_ORIGINAL)
    {
        ssm->RegisterCacheUpdate(new OVI_CHANNEL_STATE_CACHE_UPDATE(slot, pin));
    }
}
// SPR 161669 end

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class OVI_GDT_Instrument : public UTL_VI_GDT_Instrument
{
    
public:
    
    OVI_GDT_Instrument( int hw_type )  : UTL_VI_GDT_Instrument( hw_type )
        { 
        //	printf( "\n *****     Created OVI_GDT_Instrument : hardware type %d\n", hw_type );
        }
    
    ~OVI_GDT_Instrument()
        {}
    
    virtual void    InitializeSpecific( void );
    
};


void OVI_GDT_Instrument::InitializeSpecific( void )
    {
    const   char    *xmlFile1 = "OVI.xml" ;
    //	const   char    *xmlFile2 = "OVI_Extended.xml" ;
    
    //  register the first GDT panel for the hardware type
    //
    RegisterPanel( OVI_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_OVI_Link1", xmlFile1, "OVI", GetHardwareType() ) ); 
    
    //  register the second GDT panel for the hardware type
    //
    //	RegisterPanel( OVI_NAME, VI_GDT_PANEL_SECONDARY, new UTL_GDT_PANEL( "GDT_OVI_Link2", xmlFile2, "OVI_Extended", GetHardwareType() ) ); 
    
    //
    //	register the all possible enum values for this physical GDT instrument
    //
    //	force types
    //
    StringS1D   forceTypes( 2 ) ;
    forceTypes[ 0 ] = "VI_FORCE_V";
    forceTypes[ 1 ] = "VI_FORCE_I";
    //	LoadEnums( VI_GDT_PR_FORCE_TYPE, forceTypes );
    
    LoadEnum( VI_GDT_PR_FORCE_TYPE,     0,  forceTypes[ 0 ],        VI_FORCE_V );										//	0 FORCE VOLTAGE
    LoadEnum( VI_GDT_PR_FORCE_TYPE,     1,  forceTypes[ 1 ],        VI_FORCE_I );										//	1 FORCE CURRENT
    
    //	connect paths enums
    //
    LoadEnum( VI_GDT_PR_CONNECT_PATH,   0,  "VI_TO_DUT",            VI_TO_DUT );										//	0 DUT
    LoadEnum( VI_GDT_PR_CONNECT_PATH,   1,  "VI_TO_ABUS",           VI_TO_ABUS );										//	1 ABUS
    LoadEnum( VI_GDT_PR_CONNECT_PATH,   2,  "VI_DISCONNECTED",      UTL::VI_DISCONNECTED );							//	3 DISCONNECTED
    
    //	connect mode HS enums
    //
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",        VI_MODE_LOCAL );								//	0 LOCAL
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",       VI_MODE_REMOTE );								//	1 REMOTE
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_REMOTE_HIZ",       VI_MODE_REMOTE_HIZ );								//	2 REMOTE HIZ
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 3, "VI_MODE_VM",           VI_MODE_VM );										//	3 VM
    
    //	connect LS mode enums
    //
    LoadEnum( VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",        VI_MODE_LOCAL );								//	0 LOCAL
    LoadEnum( VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE",       VI_MODE_REMOTE );								//	1 REMOTE
    
    //
    //	measure types	-	just the first four for OVI
    //
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 0, measureTypes[ VI_MEASURE_UNDEFINED ],  VI_MEASURE_UNDEFINED );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 1, measureTypes[ VI_MEASURE_I ],          VI_MEASURE_I );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE, 2, measureTypes[ VI_MEASURE_V ],          VI_MEASURE_V );
    //	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 3, measureTypes[ VI_MEASURE_VDIFF ], 		VI_MEASURE_VDIFF );		//	not in GDT due to RefPins
    
    //	measure method enums
    //
    LoadEnum( VI_GDT_PR_MEASURE_METHOD, 0,  "MEASURE_PARALLEL",     MEASURE_PARALLEL );					//	0 PARALLEL
    LoadEnum( VI_GDT_PR_MEASURE_METHOD, 1,  "MEASURE_SERIAL",   MEASURE_SERIAL );						//	1 SERIAL
    
    //	filter type enums
    //
    LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,    0,  "VI_FILTER_BYPASS",     VI_FILTER_BYPASS );			//	0 BYPASS
    
    //	ripple path enums
    //
    LoadEnum( VI_GDT_PR_RIPPLE_PATH,    0,  "VI_RIPPLE_TO_ABUS_DIFF",   VI_RIPPLE_TO_ABUS_DIFF );		//	3 ABUS DIFF
    LoadEnum( VI_GDT_PR_RIPPLE_PATH,    1,  "VI_RIPPLE_DISCONNECTED",   VI_RIPPLE_DISCONNECTED );		//	5 DISCONNECT
    
    //	gate state enums
    //
    LoadEnum( VI_GDT_PR_GATE_STATE,     0,  "VI_GATE_ON",           VI_GATE_ON );										//	0 ON 
    LoadEnum( VI_GDT_PR_GATE_STATE,     1,  "VI_GATE_OFF_LOZ",      VI_GATE_OFF_LOZ );							//	1 OFF_LOZ
    
    //	gate mode enums
    //
    /*
      LoadEnum( VI_GDT_PR_GATE_MODE,		0,	"VI_GATE_AUTO_OFF",		VI_GATE_AUTO_OFF );				//	0 AUTO OFF 
      LoadEnum( VI_GDT_PR_GATE_MODE,		1,	"VI_GATE_NO_AUTO_OFF",	VI_GATE_NO_AUTO_OFF );			//	1 NO AUTO OFF
      LoadEnum( VI_GDT_PR_GATE_MODE,		2,	"VI_GATE_TRIGGERED",	VI_GATE_TRIGGERED );			//	2 TRIGGERED
    */
    
    //	switch mode enums
    //
    LoadEnum( VI_GDT_PR_SWITCH_MODE,    0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO );											//	0 AUTO 
    LoadEnum( VI_GDT_PR_SWITCH_MODE,    1, "VI_SWITCH_HOT",  VI_SWITCH_HOT );												//	1 HOT
    
    //	compensation type enums
    //
    LoadEnum( VI_GDT_PR_COMP_BW_TYPE,   0, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME );//	1 MIN SETTLING TIME 
    LoadEnum( VI_GDT_PR_COMP_BW_TYPE,   1, "VI_COMP_MIN_OVERSHOOT",     VI_COMP_MIN_OVERSHOOT );		//	2 MIN OVERSHOOT
    }


//settling time calculation
/*
  lookup table
  Bandwidth      Vi   Vf       A            B         C
  ---------------------------------------------------------------
  LC             0     1       0          0.0008      0
  LC             1     9       0          0.00117     0
  LC             9     32      0.0345     0.00117     9
  SC             0     9       0          0.000092    0
  SC             9     32      0          0.000092    9
  LC = largecap
  SC = smallcap
  
  A     = slew rate
  B     = settling time based on bandwidth
  C     = Change in vlotage
  Vstep = |Vi - Vf|
  
  t(us) = 1/A * ( Vstep - C) + B
  
  B(new) = B(old) - C/A 
  
*/
//indexed by bandwisth and Vi Vf
double settlingTime[3][5] = {  
    0,          0.0008,     0,
    0,          0.00117,    0,
    0.0345,     0.00117,    9,
    0,          0.000092,   0,
    0,          0.000092,   9,
};

/*
  if(OVIPRCompensationVType->GetCache(instance) == VI_COMP_MIN_OVERSHOOT)
  bandwidth = VI_LOBAND;  == smallcap
  if(OVIPRCompensationVType->GetCache(instance) == VI_COMP_MIN_SETTLING_TIME)
  bandwidth = VI_HIBAND;  == largecap
*/
double CalculateSettlingTime( VI_COMPENSATION_TYPE bandwidth , ::VI_RANGES irange_enum,  double Vi, double Vf)	//value is in us
    {
    
    double settlingTime = 0.0;
    double A_value = 0.0;
    double B_value = 0.0;
    double C_value = 0.0;
    double delta_V = abs(Vf - Vi);
    if ( bandwidth == VI_COMP_MIN_OVERSHOOT )	 //VI_HIBAND = largecap
        {
        if ( delta_V <= 1.0 )
            {
            settlingTime = 884 * 1e-6;
            //      cout << "settlingTime = " << settlingTime  <<  "  delta_V = " << delta_V << endl;
            } else if ( delta_V > 1.0 && delta_V < 9.0 )
            {
            settlingTime = 1170 * 1e-6;
            //     cout << "settlingTime = " << settlingTime  <<  "   delta_V = " << delta_V << endl;
            } else //(delta_V => 9.0)
            {
            A_value = 0.0345;			// V/us
            B_value = 1170 ;
            C_value = 9.;					// V
            settlingTime = (( ((1/A_value)* fabs((fabs(Vi - Vf) - C_value))) + B_value) * 1e-6 );   //+ 500e-6 ;
            //      cout << "settlingTime = " << settlingTime << "  ==  (1/" <<A_value << ") * (" << fabs(Vi - Vf) <<" - "<< C_value << ") + "<< B_value << ")" << endl;
            
            }
#if 0
			printf( "    Calc for VI_COMP_MIN_SETTLING_TIME :  Vi %.4f  Vf %.4f :: diff %.4f  st %.4f \n", 
					Vi, Vf, Vf - Vi, settlingTime * 1e6 );
#endif
        
        } else //bandwidth == VI_COMP_MIN_SETTLING_TIME // VI_LOBAND  = smallcap
        {
        if ( delta_V < 9.0 )
            {
            settlingTime = (92 * 1e-6);
            //            cout << "settlingTime = " << settlingTime  <<  "   delta_V = " << delta_V << endl;
            } else	//(delta_V > 9.0 && delta_V <= 32.0)
            {
            A_value = 0.4;				// V/us
            B_value = 92 ; 
            C_value = 9.;				// V
            settlingTime = (( ((1/A_value)* fabs((fabs(Vi - Vf) - C_value))) + B_value) * 1e-6 );
            //      cout << "settlingTime = " << settlingTime << "  ==  (1/" <<A_value << ") * (" << fabs(Vi - Vf) <<" - "<< C_value << ") + "<< B_value << ")" << endl;
            
            }
#if 0
			printf( "    Calc for VI_COMP_MIN_OVERSHOOT :  Vi %.4f  Vf %.4f :: diff %.4f  st %.4f \n", 
					Vi, Vf, Vf - Vi, settlingTime * 1e6 );
#endif
        }
    
    // if( A_value > 0.0  ) settlingTime = (1/A_value)* (fabs(Vi - Vf) - C_value) + B_value;
    // else settlingTime = (fabs(Vi - Vf) - C_value) + B_value;
    
    if ( 0 )//DEBUG_FLAG)
        {
        printf("settlingTime = (1/A_value)* (fabs(Vi - Vf) - C_value) + B_value; \n");
        printf("     1/%7.7f V/us * (|%7.7f V -  %7.7f V| -  %7.7f V) + %7.7f us \n", A_value, Vi, Vf, C_value, B_value  );
        printf("settlingTime = %7.7f  \n", settlingTime);
        }
    //  if ( abs(Vf) > 10 ) settlingTime += 700e-6 ;  // fudge factor for higher voltages
    //   cout << "settlingTime = " << settlingTime + 300e-6 << endl;
    return settlingTime;  // fudge factor 
    }

//---------------------------------------------------------

// These are the properties to be used in the setup_structures
// If its a enummeration type then AddConstraint will be used instead of getconstraints (UTL_PROPERTY_ENUM_PM1D)

// Force
class OVI_PR_VFORCE: public UTL_PROPERTY_FLOAT_PM1D
// If the property constraints are not a function of the setup (e.g. 
// range) the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in
// the property description and the new type of GetConstraints
// method should be implemented. In this scenario the base class
// Validate functions for HW types and pins will pick up the 
// constraints and don't need to be implemented in this class.
//UTL_PROPERTY_CONSTANT_CONSTRAINTS  is default now you specify when there are not constant constraints
{
public:
    OVI_PR_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  0.0) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
};


class OVI_PR_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   0.0) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_CURRENT; max = OVI_MAX_CURRENT;}
};

//  OVI_PR_VFORCE_RANGE which is passed in as a float we store float number that corresponds to the  range enum
//   in the OVI driver.  i.e. if the user passes 10.6V  we up it to 16V  then the driver picks VI_RANGE_16V                
class OVI_PR_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  OVI_MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
    void Read     (const utl_IPinML& pins,       IntM1D& value);
};        


class OVI_PR_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  0.0005) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_CURRENT; max = OVI_MAX_CURRENT;}
};         


class OVI_PR_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
    // The current clamps depend on the measure range in two ways:
    // - Can't be bigger than it, but the desired behavior is that we are silent
    // about it and restore the clamps when the range allows that. 
    // - Can't be closer to zero than 4% of the measure range.
public:
    OVI_PR_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, OVI_MIN_INIT ) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_CURRENT; max = 0;}
};


class OVI_PR_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
    // The current clamps depend on the measure range in two ways:
    // - Can't be bigger than it, but the desired behavior is that we are silent
    // about it and restore the clamps when the range allows that. 
    // - Can't be closer to zero than 4% of the measure range.
public:
    OVI_PR_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  OVI_MAX_INIT) {}
    void GetConstraints (double& min, double& max) const { min = 0; max = OVI_MAX_CURRENT;}
};


class OVI_PR_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, OVI_MIN_VOLTAGE ) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
};


class OVI_PR_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  OVI_MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
};


class OVI_PR_FORCE_TYPE: public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
{
public:
    OVI_PR_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  VI_FORCE_V) 
        {
        AddConstraint(VI_FORCE_V); 
        AddConstraint(VI_FORCE_I);             
        }
};


//------------------Bandwidth
// If its a enummeration type then AddConstraint will be used instead of getconstraints (UTL_PROPERTY_ENUM_PM1D)
class OVI_PR_COMPENSATIONV_TYPE: public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
    OVI_PR_COMPENSATIONV_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,  VI_COMP_MIN_OVERSHOOT) 
        {
        AddConstraint(VI_COMP_MIN_RISE_TIME);  
        AddConstraint(VI_COMP_MIN_SETTLING_TIME);  
        AddConstraint(VI_COMP_MIN_OVERSHOOT);                    
        }
};

class OVI_PR_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
{	 //not supported by ovi .....  no fault will be set
public:
    OVI_PR_COMPENSATIONV_CLOAD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   0.0) {}
    
    void GetConstraints (double& min, double& max) const { min = 0; max = DBL_MAX;}
    void Write (const utl_IPinML& pins, const  FloatM1D& dontCare) 
        {
        //this is intentionally left blank the ovi doesnt care about it
        }// write
};


//-------------------Ripple
class OVI_PR_RIPPLE_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>
{
public:
    OVI_PR_RIPPLE_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_RIPPLE_DISCONNECTED) 
        {
        //AddConstraint(VI_RIPPLE_TO_DUT); //ppvi hvvi and dps only
        AddConstraint(VI_RIPPLE_TO_ABUS_DIFF);
        AddConstraint(VI_RIPPLE_DISCONNECTED);
        }   
};


class OVI_PR_RIPPLE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>
{
public:
    OVI_PR_RIPPLE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_RIPPLE_NONINVERTED) 
        {
        AddConstraint(VI_RIPPLE_NONINVERTED);
        AddConstraint(VI_RIPPLE_INVERTED);
        }  
};

class OVI_PR_RIPPLE_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_RIPPLE_GAIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   1.6) {}
    void GetConstraints (double& min, double& max) const { min = 1.6; max = 1.6;}
    //no write this is always 1.6
    
};


//-------------------Config  no cache


class OVI_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
public:
    OVI_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId, usageFlags, UTL_OVI_MAX_CHANNELS, VI_CONFIG_CONTINUOUS ) 
        {
        AddConstraint( VI_CONFIG_PULSED);
        AddConstraint( VI_CONFIG_CONTINUOUS);
        } 
    
    void Read (const utl_IPinML& pins, VIConfigModeM1D& invalue  ) 
        {
        utl_IPinMLIter piter;
        for ( piter = pins.Begin() ; !piter.End() ; piter++ )
            {
            utl_IRWEnumM1DIter      inValueIter     (invalue, piter);
            
            *inValueIter = VI_CONFIG_CONTINUOUS;
            }
        }
    
};


class OVI_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, UTL_OVI_MAX_CHANNELS, OVI_MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
    void Read (const utl_IPinML& pins, FloatM1D& value) 
        {
        utl_IPinMLIter      piter;
        utl_IRWFloatM1DIter viter (value, piter);          
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            *viter = OVI_MAX_VOLTAGE;
        }
    
};


class OVI_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, UTL_OVI_MAX_CHANNELS, OVI_MAX_CURRENT) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_CURRENT; max = OVI_MAX_CURRENT;}
    
};



//-------------------Connect


class OVI_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
public:
    OVI_PR_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, UTL::VI_DISCONNECTED) 
        {
        AddConstraint(VI_TO_DUT);
        } 
    
};

class OVI_PR_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    OVI_PR_HS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_MODE_LOCAL) 
        {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        AddConstraint(VI_MODE_REMOTE_HIZ);
        AddConstraint(VI_MODE_VM);
        }   
};

class OVI_PR_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
public:
    OVI_PR_LS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_MODE_LOCAL) 
        {
        AddConstraint(VI_MODE_LOCAL);
        AddConstraint(VI_MODE_REMOTE);
        }   
};

class OVI_PR_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
public:
    OVI_PR_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_SWITCH_AUTO) 
        {
        AddConstraint(VI_SWITCH_AUTO);
        AddConstraint(VI_SWITCH_HOT);
        }   
    //this is used in CONNECT_PATH where we write to harware
};




//-----------------------------------------------------------------------------------------------------
//---------------------------               Gate                       ---------------------------
//-----------------------------------------------------------------------------------------------------


class OVI_PR_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_GATE_TIME (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, OVI_MIN_INIT ) {}
    bool Validate (const utl_IPinML& pins, const FloatM1D& time) const     {
    
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (OVI_PR_GATE_TIME)", 
                    NO_SITES,
                    UTL_VOID,
                    __FILE__, __LINE__);
    return false; 
    }
    
    bool Validate (int hw_type, int pin_index,  const FloatM1D& time) const    {
    
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (OVI_PR_GATE_TIME)", 
                    NO_SITES,
                    UTL_VOID,
                    __FILE__, __LINE__);
    return false; 
    }
    void Write (const utl_IPinML& pins, const VIGateModeM1D& value) 
        {
        //not valid for the OVI
        }// write
};

//-----------------------------------------------------------------------------------------------------
//---------------------------               Trigger Syncref                      ---------------------------
//-----------------------------------------------------------------------------------------------------

class OVI_PR_MEASURE_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    OVI_PR_MEASURE_TRIGGER_STATUS_START(): 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> ( VI_PR_MEASURE_TRIGGER_STATUS_START,
                                                UTL_PROPERTY_CACHE_ONLY, 
                                                UTL_OVI_MAX_CHANNELS, 
                                                CONNECT_OFF )
        {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
        }   
} *OVIPRMeasureTrigStatusStart;


class OVI_PR_MEASURE_TRIGGER_SYNCREF_START: public UTL_PROPERTY_STRING_PM1D
{
public:
    OVI_PR_MEASURE_TRIGGER_SYNCREF_START(): 
        UTL_PROPERTY_STRING_PM1D ( VI_PR_MEASURE_TRIGGER_SYNCREF_START,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), 
                                   UTL_OVI_MAX_CHANNELS, 
                                   "") 
        {
        }
    
} *OVIPRMeasureTrigSyncRefStart;


class OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START: public UTL_PROPERTY_INT_PM1D
{
public:
    OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START(): 
        UTL_PROPERTY_INT_PM1D ( VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), 
                                UTL_OVI_MAX_CHANNELS, 
                                -1) 
        {
        }   
    
} *OVIPRMeasureTrigSyncRefLineStart;


class OVI_PR_MEASURE_TRIGGER_STATUS_STEP: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    OVI_PR_MEASURE_TRIGGER_STATUS_STEP(): 
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> ( VI_PR_MEASURE_TRIGGER_STATUS_STEP,
                                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), 
                                                UTL_OVI_MAX_CHANNELS, 
                                                CONNECT_OFF)
        {
        AddConstraint (CONNECT_ON);
        AddConstraint (CONNECT_OFF);
        }   
} *OVIPRMeasureTrigStatusStep;


class OVI_PR_MEASURE_TRIGGER_SYNCREF_STEP: public UTL_PROPERTY_STRING_PM1D
{
public:
    OVI_PR_MEASURE_TRIGGER_SYNCREF_STEP(): 
        UTL_PROPERTY_STRING_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
                                  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), 
                                  UTL_OVI_MAX_CHANNELS, 
                                  "") 
        {
        }   
    
} *OVIPRMeasureTrigSyncRefStep;


class OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP: public UTL_PROPERTY_INT_PM1D
{
public:
    OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP(): 
        UTL_PROPERTY_INT_PM1D (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,
                               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), 
                               UTL_OVI_MAX_CHANNELS, 
                               -1) 
        {
        }   
    
} *OVIPRMeasureTrigSyncRefLineStep;


//-----------------------------------------------------------------------------------------------------
//---------------------------                   OVI_PR_WAIT_FOR_CHARGE    ----------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    OVI_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags,UTL_OVI_MAX_CHANNELS, false ) {}
    
    
    void Read (const utl_IPinML& pins, BoolM1D& value)
        {
        utl_IPinMLIter piter;
        utl_IRWBoolM1DIter viter (value, piter);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            *viter = false;
        }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                   OVI_PR_DUTY_CYCLE_CREDIT  ----------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   1) {}
    
    void Read(const utl_IPinML& pins, FloatM1D& value)
        {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter (value, piter);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            *viter = 1;
        }
};


//-----------------------------------------------------------------------------------------------------
//---------------------------                   OVI_PR_ACCURACY  ---------------------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>
{
public:
    OVI_PR_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): 
        UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(propertyId, usageFlags, UTL_OVI_MAX_CHANNELS, VI_ACCURACY_HIGH) {}
    
    void Write (const utl_IPinML& pins, const  VIAccuracyM1D& dontCare) 
        { 
        // This is intentionally left blank to prevent the user from updating
        // the cache.
        }
};
//-----------------------------------------------------------------------------------------------------
//---------------------------                   Timeout                    ----------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    OVI_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags,  1.0) {}
    void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0;}
    
};

class OVI_PR_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   OVI_MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = 0; max = OVI_MAX_VOLTAGE;}
};

class OVI_PR_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   OVI_MIN_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = 0;}
};


//-------------Measure
class OVI_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
{
public:
    OVI_PR_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId , usageFlags, UTL_OVI_MAX_CHANNELS, UTL::VI_MEASURE_V) 
        {
        AddConstraint(VI_MEASURE_I);
        AddConstraint(VI_MEASURE_V);
        AddConstraint(VI_MEASURE_VDIFF);
        }   
};

class OVI_PR_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_MEASURE_VRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   OVI_MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE;}
};


class OVI_PR_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   OVI_MAX_INIT) {}
    void GetConstraints (double& min, double& max) const { min = OVI_MIN_CURRENT; max = OVI_MAX_CURRENT;}
};


class OVI_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
public:
    OVI_PR_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, UTL::VI_MEASURE_AVERAGE)	 //bozo check this default!!!
        {
        AddConstraint(VI_MEASURE_AVERAGE);
        AddConstraint(VI_MEASURE_SAMPLES);
        }   
};

class OVI_PR_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
{
public:
    OVI_PR_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, UTL_OVI_MAX_CHANNELS, UTL::VI_FILTER_BYPASS)  
        {
        //AddConstraint(VI_FILTER_BYPASS);
        //AddConstraint(VI_FILTER_LOW_PASS);
        }  
    void Write (const utl_IPinML& pins, const  FloatM1D& dontCare) 
        {
        //this is intentionally left blank the ovi doesnt care about it
        }// write
    
};

class OVI_PR_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, 100e3)  {}
    //  void GetConstraints (double& min, double& max) const { min = OVI_MIN_VOLTAGE; max = OVI_MAX_VOLTAGE; }  
    void Write (const utl_IPinML& pins, const  VIFilterTypeM1D& dontCare) 
        { 
        //this is intentionally left blank the ovi doesnt care about it
        }// write
};


class OVI_PR_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
{
public:
    OVI_PR_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId , usageFlags , UTL::MEASURE_PARALLEL)   
        {
        AddConstraint(MEASURE_PARALLEL);
        AddConstraint(MEASURE_SERIAL);
        }   
};

class OVI_PR_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    OVI_PR_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   SAMPLE_PERIOD_MINIMUM) {}
    void GetConstraints (double& min, double& max) const { min = SAMPLE_PERIOD_MINIMUM/*0.00000012 * 42*/; max = SAMPLE_PERIOD_MAXIMUM/*0.00000012 * 65535*/;}
};


class OVI_PR_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    OVI_PR_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS,   1) {}
    void GetConstraints (unsigned int & min, unsigned int& max) const { min = 1; max = UTL_OVI_MAX_SAMPLES;}
};



class OVI_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    OVI_PR_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    void StartMeasure           (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure     (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartMeasureDiff       (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasureDiff (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    
    // The following attributes carry setup information to the Read properties that
    // execute or finish the last mesurement.
    static bool             LastMeasureStarted;
    static VI_CHANNEL_MODE  LastMeasureType;  
    
};

bool            OVI_PR_MEASURE_SETUP::LastMeasureStarted = false;
VI_CHANNEL_MODE OVI_PR_MEASURE_SETUP::LastMeasureType    = VI_MODE_VOLTAGE;

//-----------------------------------------------------------------------------------------------------
//---------------------------                   TRIGGER SYNCREF                    --------------------
//-----------------------------------------------------------------------------------------------------
/*
  static ::SYNCBUS_LINE TranslateSyncRef (UINT resource, const char* syncRef)
  {
  ::SYNCBUS_LINE line = SYNCBUS_LINE_1;
  if (strlen (syncRef) > 0)
  line = (SYNCBUS_LINE) (evm_get_syncref_destination_line (syncRef, resource) - 1);
  //printf("  inside TranslateSyncRef  resource = %d  syncRef= %s line = %d \n", resource, syncRef, line);
  return line;
  }
*/

//-----------------------------------------------------------------------------------------------------
//---------------------------            Invalid Measure Value                    ---------------------
//-----------------------------------------------------------------------------------------------------

class OVI_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
    OVI_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags ,UTL_OVI_MAX_CHANNELS, UTL_FAIL_VALUE) {}	 //<-- Bozo whats this number
    void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX;}
};


//-----------------------------------------------------------------------------------------------------
//---------------------------            global pointers                          ---------------------
//-----------------------------------------------------------------------------------------------------
// global pointers to the properties. This is needed to access from VFORCE_SETUP.

// force
static OVI_PR_VFORCE*                   OVIPRVForce             = NULL;
static OVI_PR_VFORCE_RANGE*             OVIPRVRange             = NULL;
static OVI_PR_ICLAMP_MIN*               OVIPRIClampMin          = NULL;
static OVI_PR_ICLAMP_MAX*               OVIPRIClampMax          = NULL;

static OVI_PR_IFORCE*                   OVIPRIForce             = NULL;
static OVI_PR_IFORCE_RANGE*             OVIPRIRange             = NULL;
static OVI_PR_VCLAMP_MIN*               OVIPRVClampMin          = NULL;
static OVI_PR_VCLAMP_MAX*               OVIPRVClampMax          = NULL;

static OVI_PR_FORCE_TYPE*               OVIPRForceType          = NULL;

// bandwidth
static OVI_PR_COMPENSATIONV_CLOAD*      OVIPRCompensationVCLoad = NULL;
static OVI_PR_COMPENSATIONV_TYPE*       OVIPRCompensationVType  = NULL;

// ripple
static OVI_PR_RIPPLE_CONNECT_PATH*      OVIPRRipplePath         = NULL;
static OVI_PR_RIPPLE_MODE*              OVIPRRippleMode         = NULL;

// connect
static OVI_PR_CONFIG_V*                 OVIPRConfigV            = NULL;
static OVI_PR_CONFIG_I*                 OVIPRConfigI            = NULL;
static OVI_PR_CONFIG_MODE*              OVIPRConfigMode         = NULL;
static OVI_PR_CONNECT_PATH*             OVIPRConnectPath        = NULL;
static OVI_PR_HS_CONNECT_MODE*          OVIPRHSConnectMode      = NULL;  
static OVI_PR_LS_CONNECT_MODE*          OVIPRLSConnectMode      = NULL;  
static OVI_PR_SWITCH_MODE*              OVIPRSwitchMode         = NULL;

//misc
static OVI_PR_TIMEOUT*                  OVIPRTimeout            = NULL;
static OVI_PR_VRAIL_MAX*                OviPRRailMax            = NULL;  
static OVI_PR_VRAIL_MIN*                OviPRRailMin            = NULL; 

// Measure 
static OVI_PR_MEASURE_TYPE*             OVIPRMeasureType        = NULL;  
static OVI_PR_MEASURE_VRANGE*           OVIPRMeasureVRange      = NULL; 
static OVI_PR_MEASURE_IRANGE*           OVIPRMeasureIRange      = NULL;
static OVI_PR_MEASURE_MODE*             OVIPRMeasureMode        = NULL; 
static OVI_PR_MEASURE_SAMPLES*          OVIPRMeasureSamples     = NULL; 
static OVI_PR_MEASURE_DELAY*            OVIPRMeasureDelay       = NULL;  
static OVI_PR_MEASURE_METHOD*           OVIPRMeasureMethod      = NULL;
static OVI_PR_MEASURE_FILTER_TYPE*      OVIPRMeasureFilterType  = NULL;
static OVI_PR_MEASURE_FILTER_FREQUENCY* OVIPRMeasureFilterFreq  = NULL;
static OVI_PR_INVALID_MEASURE_VALUE*    OVIPRInvalidMeasureValue= NULL; 



//-----------------------------------------------------------------------------------------------------
//---------------------------               Gate State                      ---------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
public:
    OVI_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , UTL_OVI_MAX_CHANNELS, VI_GATE_OFF_LOZ) 
        {
        AddConstraint(VI_GATE_ON);
        AddConstraint(VI_GATE_OFF_LOZ);
        //AddConstraint(VI_GATE_OFF_HIZ); Not valid for OVI
        }   
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        bool redundant = true;
        double settling_time =0.0; 
        utl_IPinMLIter   piter;
        //needs a data iteratr for value
        utl_IREnumM1DIter       gateStateiter   (value, piter);
        
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            int instance = (*piter).GetInstance();
            VI_GATE_STATE   gate_state  = (VI_GATE_STATE)*gateStateiter;
            if ( !IsRedundant (instance, gate_state) )
                {
                
                UINT channel = (*piter).GetBoardChannel();
                UINT slot = (*piter).GetBoardSlot();
                if ( *gateStateiter == VI_GATE_ON )
                    {
                    ovi->GateOn (slot, channel);
                    
                    } else ovi->GateOff	(slot, channel);          
                SetCache (instance, *gateStateiter);
                
                // Calculate the settling time in FV mode:
                if ( OVIPRForceType->GetCache (instance) == VI_FORCE_V )
                    settling_time = CalculateSettlingTime( OVIPRCompensationVType->GetCache(instance), 
                                                           ovi->GetCurrentRange (slot, OVIPRMeasureIRange->GetCache(instance)), 0.0 , OVIPRVForce->GetCache(instance));
                }
            }// for
        // Queue a settling delay:
        if ( settling_time != 0 )
            {
            DelayManager->QueueSystemDelay (settling_time ); 
            // cout << "QueueSystemDelay = " << settling_time * 1e-6 << endl;      
            }
        // cout << "Gate State Delay = " << settling_time  << endl;
        }// write
};
static OVI_PR_GATE_STATE*               OVIPRGateState          = NULL;


enum OVI_CONNECTION_TYPE
{
    OVI_CONNECTION_FORCE_SENSE,
    OVI_CONNECTION_ABUS
};  
void get_connect_settling_time (CONNECT_STATE state, OVI_CONNECTION_TYPE type, double& accumulated_time) 
    // This function returns the connection settling time in us.
    {
    double settling_time = 0;
    
    if ( state == CONNECT_ON ) // ON times
        switch ( type )
            {
            case OVI_CONNECTION_FORCE_SENSE:
                settling_time = 400;
                break;
            case OVI_CONNECTION_ABUS:
                settling_time = 300;
                break;
            }
    else		// OFF times
        switch ( type )
            {
            case OVI_CONNECTION_FORCE_SENSE:
                settling_time = 200;
                break;
            case OVI_CONNECTION_ABUS:
                settling_time = 50;
                break;
            }
    
    if ( settling_time > accumulated_time )
        accumulated_time = settling_time;
    }       

//set-up structures 

//-----------------------------------------------------------------------------------------------------
//---------------------------               Trigger Connect                 ---------------------------
//-----------------------------------------------------------------------------------------------------
//UTL_VI_TRIGGER_CONNECT_STRUCT
class OVI_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    OVI_PR_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool OVI_PR_TRIGGER_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
            {
            //const StringM1D syncRefM1D(pins.GetNumPins(), static_cast<char const *>(st.SyncRef)); // only scalar value
            const StringM1D syncRefM1D(pins.GetNumPins(), st.SyncRef); // only scalar value
            if ( type != VI_TRIGGER_START && type != VI_TRIGGER_STEP )
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Unsupported API (OVI_PR_TRIGGER_CONNECT_TYPE)", 
                                NO_SITES,
                                UTL_VOID,
                                __FILE__, __LINE__);    
                return false;
                }
            if ( type == VI_TRIGGER_START )
                {
                if ( !oviPropertyManager->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pins, syncRefM1D) ||
                     !oviPropertyManager->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, st.SyncRefLine) )
                    return false;
                } else
                {
                if ( !oviPropertyManager->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D) ||
                     !oviPropertyManager->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, pins, st.SyncRefLine) )
                    return false;
                }
            break;
            }
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            if ( type != VI_TRIGGER_START && type != VI_TRIGGER_STEP )
                return false;
            break;
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            return true;
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (OVI_PR_TRIGGER_CONNECT)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false;
        }
    return true;
    }

bool OVI_PR_TRIGGER_CONNECT::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value from structure
    const StringS& syncRef(st.SyncRef);	// only scalar value from structure
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
            if ( type != VI_TRIGGER_START && type != VI_TRIGGER_STEP )
                {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Unsupported API (OVI_PR_TRIGGER_CONNECT_TYPE)", 
                                NO_SITES,
                                UTL_VOID,
                                __FILE__, __LINE__);            
                return false;
                }
            if ( type == VI_TRIGGER_START )
                {
                if ( !OVIPRMeasureTrigSyncRefStart->Validate(hw_type, syncRef) ||
                     !OVIPRMeasureTrigSyncRefLineStart->Validate(hw_type, st.SyncRefLine[pin_index]) )
                    return false;
                } else
                {
                if ( !OVIPRMeasureTrigSyncRefStep->Validate(hw_type, syncRef) ||
                     !OVIPRMeasureTrigSyncRefLineStep->Validate(hw_type, st.SyncRefLine[pin_index]) )
                    return false;
                }
            break;
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            if ( type != VI_TRIGGER_START && type != VI_TRIGGER_STEP )
                return false;
            break;
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            return true;
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (OVI_PR_TRIGGER_CONNECT)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false; 
        }
    return true;
    }

void OVI_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value from the structure
    const StringS& syncRef(st.SyncRef);	// only scalar value from the structure
    const StringS emptyStr("");
    utl_IPinMLIter   piter;
    
    
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
            {
            utl_IRIntM1DIter syncLineIter (st.SyncRefLine, piter);
            if ( type == VI_TRIGGER_START )
                {
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    int instance = (*piter).GetInstance();
                    // TBD: set hardware to connect measure trigger here for the start
                    // update the cache
                    OVIPRMeasureTrigStatusStart->SetCache(instance, CONNECT_ON);
                    OVIPRMeasureTrigStatusStep->SetCache(instance, CONNECT_OFF);
                    OVIPRMeasureTrigSyncRefStart->SetCache(instance, syncRef);
                    OVIPRMeasureTrigSyncRefStep->SetCache(instance, emptyStr);
                    OVIPRMeasureTrigSyncRefLineStart->SetCache(instance, *syncLineIter);
                    OVIPRMeasureTrigSyncRefLineStep->SetCache(instance, -1);
                    }
                } else
                {
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    int instance = (*piter).GetInstance();
                    // TBD: set hardware to connect measure trigger here for the step
                    // update the cache
                    OVIPRMeasureTrigStatusStart->SetCache(instance, CONNECT_OFF);
                    OVIPRMeasureTrigStatusStep->SetCache(instance, CONNECT_ON);
                    OVIPRMeasureTrigSyncRefStart->SetCache(instance, emptyStr);
                    OVIPRMeasureTrigSyncRefStep->SetCache(instance, syncRef);
                    OVIPRMeasureTrigSyncRefLineStart->SetCache(instance, -1);
                    OVIPRMeasureTrigSyncRefLineStep->SetCache(instance, *syncLineIter);
                    }
                }
            
            break;
            }
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            if ( type == VI_TRIGGER_START )
                {
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    int instance = (*piter).GetInstance();
                    // update the cache
                    OVIPRMeasureTrigStatusStart->SetCache(instance, CONNECT_OFF);
                    OVIPRMeasureTrigSyncRefStart->SetCache(instance, emptyStr);
                    OVIPRMeasureTrigSyncRefLineStart->SetCache(instance, -1);
                    
                    }
                } else
                {
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    int instance = (*piter).GetInstance();
                    // TBD: set hardware to disconnect measure trigger here for the step
                    
                    // update the cache
                    OVIPRMeasureTrigStatusStep->SetCache(instance, CONNECT_OFF);
                    OVIPRMeasureTrigSyncRefStep->SetCache(instance, emptyStr);
                    OVIPRMeasureTrigSyncRefLineStep->SetCache(instance, -1);
                    }
                }
            break;
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
        default: // this should not happen
            break;
        }
    }

void TrimClamps (double& clamp_max, double& clamp_min, 
                 double irange)
    // Trims the current clamp values to not exceed the current range and to
    // not get closer to zero than 4% of the range.
    {
    double clamp_separation = irange * 0.04;
    
    if ( clamp_min < -irange )						clamp_min = -irange;
    if ( clamp_min > -clamp_separation )	clamp_min = -clamp_separation;
    if ( clamp_max > irange )							clamp_max = irange;
    if ( clamp_max < clamp_separation )		clamp_max = clamp_separation;
    }

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force V                    ---------------------------
//-----------------------------------------------------------------------------------------------------
//UTL_VI_FORCEV_SETUP_STRUCT
class OVI_PR_FORCEV_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup
{
private:
    //The current clamps are tied to the measure current range. If a value outside of that
    //range is passed, the corresponding clamp will be set to the maximum possible absolute
    //value for the range and if a higher range that can accommodate the clamp setting is
    //selected later on, the correct clamp value will be set automatically. In other words, the
    //driver will always try to accommodate the clamp setting while clamps, ranges and modes
    //are being changed, and if it can not, it will use the maximum possible absolute value for the
    //current range.
    
    bool ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st)const
        {
        // The clamp validation should check to see that the separation as a percentage of the measure range does not exceed 4%
        
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        // I took out the validation for scaler values since i need to compare the clamp values with the measure range wich will not be scalar
        
        
        utl_IPinMLIter      piter;
        utl_IRFloatM1DIter  maxiter (st.Iclampmax, piter),
            miniter (st.Iclampmin, piter);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            int instance = (*piter).GetInstance();
            UINT slot       = (*piter).GetBoardSlot();
            double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
            ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, storedMeasureRange);  
            double maxmeasureIrange = ovi->RangeMaximum (measureCurrentRange); //convert to a number that i can compare to the clamp values
            
            if ( *miniter < OVI_MIN_CURRENT || *miniter > 0 )
                {
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                 "Low current clamp out of range.", 
                                 *piter,          
                                 "Value", FloatS(*miniter),
                                 "Min constraint",   FloatS(OVI_MIN_CURRENT),
                                 "Max constraint",   FloatS(0),
                                 __FILE__, __LINE__);
                return false;
                }
            
            if ( *maxiter  > OVI_MAX_CURRENT || *maxiter < 0 )
                {
                UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                 "High current clamp out of range.", 
                                 *piter,          
                                 "Value", FloatS(*maxiter ),
                                 "Min constraint",   FloatS(0),
                                 "Max constraint",   FloatS(OVI_MAX_CURRENT),
                                 __FILE__, __LINE__);
                return false;
                }
            
            }	//  piniter
        
        return true;
        }//ValidateIClamps
    bool ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st)const
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        if ( st.Vrange.GetDataConfig() == SV_SCALAR_S && 
             st.Vforce.GetDataConfig() == SV_SCALAR_S )
            {
            utl_IPinMLIter      piter;
            piter = pins.Begin();
            
            double range = st.Vrange.GetScalarValue();
            UINT slot       = (*piter).GetBoardSlot();	//this needs a piter
            ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, range);
            double actual_range = ovi->RangeMaximum (voltageRange);	 //convert st.Vrange.GetScalarValue() to an actual range here;
            double vforce = st.Vforce.GetScalarValue();
            // note that for some instruments the range may be asymmetrical
            if (vforce < -actual_range || vforce > actual_range)
                {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Force voltage value out of range",
                                *oviPropertyManager->GetCurrentPins(), NO_SITES,
                                oviPropertyManager->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                                oviPropertyManager->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                                "Min constraint", FloatS(-actual_range),
                                "Max constraint", FloatS(actual_range),
                                __FILE__, __LINE__);
                return false;
                }
            range = fabs(range);
            if (fabs(vforce) - range > getForceLsb(actual_range)) { // validate against user constraints
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Force voltage value out of constrained range",
                                *oviPropertyManager->GetCurrentPins(), NO_SITES,
                                oviPropertyManager->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                                oviPropertyManager->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                                "Min constraint", FloatS(-range),
                                "Max constraint", FloatS(range),
                                __FILE__, __LINE__);
                return false;
                }
            }//if scalar
        else
            {
            // The range/force values are not single valued, we have to iterate:
            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  vfiter (st.Vforce, piter),
                vriter (st.Vrange, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                UINT slot       = (*piter).GetBoardSlot();
                ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, (*vriter));
                double actual_range = ovi->RangeMaximum (voltageRange);	 //convert *vriter to an actual range here;
                
                if ( *vfiter < -actual_range || *vfiter > actual_range )
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force voltage value out of range",
                                    *piter,					 // pin/site info
                                    oviPropertyManager->GetPropertyName(VI_PR_VFORCE), FloatS(*vfiter),
                                    oviPropertyManager->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
                                    "Min constraint", FloatS(-actual_range),
                                    "Max constraint", FloatS(actual_range),
                                    __FILE__, __LINE__);
                    return false; 
                    }//if
                double range(fabs(*vriter));
                if (fabs(*vfiter) - range > getForceLsb(actual_range)) { // validate against user constraints
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force voltage value out of constrained range",
                                    *piter, // pin/site info
                                    oviPropertyManager->GetPropertyName(VI_PR_VFORCE), FloatS(*vfiter),
                                    oviPropertyManager->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
                                    "Min constraint", FloatS(-range),
                                    "Max constraint", FloatS(range),
                                    __FILE__, __LINE__);
                    return false; 
                    }//if
                }//piter
            }//else
        
        return true;
        }// ValidateVForceAnddRange
    
public:    
    OVI_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    // The structure-based properties have no cache unless the developer implements one.
    // The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
    // features a bus sequencer (X-series) and for  some reason this particular instrument does 
    // not support it (X-series digital) or this  property does read-modify-write.
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
    static void SetIRange  (UINT slot, UINT channel, int instance, double user_range);
};
// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool OVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    // The current clamps are tied to the measure current range. If a value outside of that
    // range is passed, the corresponding clamp will be set to the maximum possible absolute
    // value for the range and if a higher range that can accommodate the clamp setting is
    // selected later on, the correct clamp value will be set automatically. In other words, the
    // driver will always try to accommodate the clamp setting while clamps, ranges and modes
    // are being changed, and if it can not, it will use the maximum possible absolute value for the
    // current range.
    // 
    const UTL_VI_FORCEV_SETUP_STRUCT& st =(const UTL_VI_FORCEV_SETUP_STRUCT&) value;
    bool sts = false;
    // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
    // can save the values into the property cache in the  event of data entry when the Write method will not be called.      
    switch ( st.Task )
        {
        case UTL_VI_FORCEV_TASK:
            //printf("inside OVI_PR_FORCEV_SETUP validate \n" );
            if ( !OVIPRVForce->Validate (pins, st.Vforce) || !OVIPRVRange->Validate (pins, st.Vrange) )
                return false;
            else
                return true;
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
            if ( !OVIPRVForce->Validate (pins, st.Vforce) || !OVIPRVRange->Validate (pins, st.Vrange) )
                return false;
            else
                return ValidateVForceAndRange(pins, st);
            break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
            if ( !OVIPRVForce->Validate (pins, st.Vforce) || !OVIPRVRange->Validate (pins, st.Vrange) )
                return false;
            sts = ValidateVForceAndRange(pins, st);
            if ( !OVIPRIClampMin->Validate (pins, st.Iclampmin) || !OVIPRIClampMax->Validate (pins, st.Iclampmax) )
                return false;
            if ( sts ) sts = ValidateIClamps(pins, st);
            return sts;
            break;
        case UTL_VI_SET_ICLAMPS_TASK:
            if ( !OVIPRIClampMin->Validate (pins, st.Iclampmin) || !OVIPRIClampMax->Validate (pins, st.Iclampmax) )
                return false;
            else
                return ValidateIClamps(pins, st);  
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (FORCEV_SETUP)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false; 
            break;
            
        }//switch stmt
    return false;	//The task is invalid:  the cases above will return true if valid.
    }//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const


// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.    
bool OVI_PR_FORCEV_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
    //printf("inside UTL_VI_FORCEV_SETUP_STRUCT Validate  hw_type \n");
    // Call the validate methods of the atomic properties, for which 
    // there have to be global references:
    // 
    // The current clamps are tied to the measure current range. If a value outside of that
    // range is passed, the corresponding clamp will be set to the maximum possible absolute
    // value for the range and if a higher range that can accommodate the clamp setting is
    // selected later on, the correct clamp value will be set automatically. In other words, the
    // driver will always try to accommodate the clamp setting while clamps, ranges and modes
    // are being changed, and if it can not, it will use the maximum possible absolute value for the
    // current range.
    // 
    SiteIter siter;
    switch ( st.Task )
        {
        case UTL_VI_FORCEV_TASK:
            if ( !OVIPRVForce->Validate(hw_type, st.Vforce[pin_index]) )
                return false;
            else
                return true;
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
            if ( !OVIPRVForce->Validate(hw_type, st.Vforce[pin_index]) || !OVIPRVRange->Validate(hw_type, st.Vrange[pin_index]) )
                return false;
            else
                return true;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
            if ( !OVIPRVForce->Validate(hw_type, st.Vforce[pin_index]) || !OVIPRVRange->Validate(hw_type, st.Vrange[pin_index]) )
                return false;
            if ( !OVIPRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) || !OVIPRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]) )
                return false;
            // Let's say we have interdependent clamps. Don't bother to do the single-valued approach since the HW type 
            // validation is not mission-critical.
            
            for ( siter = ActiveSites.Begin(); !siter.End(); ++siter )
                {
                if ( st.Iclampmax[*siter][pin_index] <= st.Iclampmin[*siter][pin_index] )
                    {
                    
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                                    "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.", 
                                    hw_type,						// harddware type
                                    oviPropertyManager->GetPropertyName(VI_PR_ICLAMP_MIN),
                                    FloatS(st.Iclampmin[*siter][pin_index]),
                                    oviPropertyManager->GetPropertyName(VI_PR_ICLAMP_MAX),
                                    FloatS(st.Iclampmax[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(OVI_MIN_INIT),
                                    __FILE__, __LINE__);
                    
                    return false;
                    }//if (st.Iclampmax[*siter][pin_index] - st.Iclampmin[*siter][pin_index] < OVI_MIN_INIT)
                }//for (SiteIterator siter = ActiveSites.Begin(); !siter.End(); siter++)
            return true;
        case UTL_VI_SET_ICLAMPS_TASK:
            if ( !OVIPRIClampMin->Validate(hw_type, st.Iclampmin[pin_index]) || !OVIPRIClampMax->Validate(hw_type, st.Iclampmax[pin_index]) )
                return false;
            // Let's say we have interdependent clamps. Don't bother to do the single-valued approach since the HW type 
            // validation is not mission-critical.
            for ( siter = ActiveSites.Begin(); !siter.End(); ++siter )
                {
                if ( st.Iclampmax[*siter][pin_index] <= st.Iclampmin[*siter][pin_index] )
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                                    "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.", 
                                    hw_type,						// harddware type
                                    oviPropertyManager->GetPropertyName(VI_PR_ICLAMP_MIN),
                                    FloatS(st.Iclampmin[*siter][pin_index]),
                                    oviPropertyManager->GetPropertyName(VI_PR_ICLAMP_MAX),
                                    FloatS(st.Iclampmax[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(OVI_MIN_INIT),
                                    __FILE__, __LINE__);
                    
                    return false;
                    }//if (st.Iclampmax[*siter][pin_index] - st.Iclampmin[*siter][pin_index] < OVI_MIN_INIT)
                
                }//for (SiteIterator siter = ActiveSites.Begin(); !siter.End(); siter++)
            return true;
            
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (FORCEV_SETUP)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false; 
            
        }//switch
    return false;	//st->Task == ??   //default case return false
    }//bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const

// This is the Do-It! method. This function may end up very long so please implement the separate 
// tasks (if too many or too long) in separate functions.
void OVI_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
    bool redundant = true;
    utl_IPinMLIter   piter;
    
    double maxsettlingtime = 10e-5;		//	this is really minimum settling time
    double settlingtime = 10e-5;
    bool gatedon = false;
    
    switch ( st.Task )
        {
        case  UTL_VI_FORCEV_TASK:
        case  UTL_VI_FORCEV_WITH_RANGE_TASK:
            {
            utl_IRFloatM1DIter vforceiter (st.Vforce, piter);
            utl_IRFloatM1DIter vrangeiter (st.Vrange, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                //printf("  inside OVI_PR_FORCEV_SETUP  Write\n" );
                int instance = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, (*vrangeiter));	 //figures out the range to pass into SetVoltage
                double maxvrange = ovi->RangeMaximum (voltageRange); //figures out the range to set in the cache 
                
                if ( !OVIPRVForce->IsRedundant (instance, *vforceiter) || !OVIPRVRange->IsRedundant (instance, maxvrange) || OVIPRForceType->GetCache(instance)  != VI_FORCE_V )
                    {
                    // We have the slot, channel and the data through  (*piter).GetBoardSlot(),
                    // (*piter).GetBoardChannel(), *vforceiter, *vrangeiter and we can write to HW.
                    // Compensation Type ----------> VI_CONTROL_MODE
                    // Min Rise Time     ----------> VI Band Default
                    // Min Settling Time ----------> VI HIBAND
                    // Min Overshoot     ----------> VI LOBAND
                    // Min Resistance    ----------> VI Band Default
                    
                    // Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = OVIPRCompensationVType->GetCache(instance);
                    VI_CONTROL_MODE bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;
                    
                    double clampMin = OVIPRIClampMin->GetCache(instance);
                    double clampMax = OVIPRIClampMax->GetCache(instance);
                    
                    double vforce = (*vforceiter);
                    
                    if ( DEBUG_FLAG )	printf("Before call to ovi cx driver: clampMin = %7.7f clampMax = %7.7f  \n", clampMin,clampMax );
                    
                    // We willl use the measure I range property to send to the legacy driver
                    double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
                    ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, storedMeasureRange);  
                    double maxmeasureIrange = ovi->RangeMaximum (measureCurrentRange); //convert to a number that i can compare to the clamp values
                    TrimClamps (clampMax, clampMin, maxmeasureIrange);
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                    ovi->SetVoltage (slot, channel, vforce, clampMax, clampMin, measureCurrentRange, voltageRange, bandwidth);

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                    
                    //the above value should be the value that corresponds to the enum in the OVI driver not the value passed in 
                    // but it needs to  be the same type (FloatM1D) that is passed in.
                    
                    ////CalculateSettlingTime( VI_COMPENSATION_TYPE bandwidth , int Vi, int Vf)
                    settlingtime = CalculateSettlingTime( comp_type , measureCurrentRange, OVIPRVForce->GetCache(instance) , *vforceiter) ;
                    if ( settlingtime > maxsettlingtime )
                        maxsettlingtime = settlingtime;
                    
                    // Need to update the cache AFTER a successful 
                    // write to the hardware:
                    OVIPRVForce->SetCache (instance, *vforceiter);
                    OVIPRForceType->SetCache(instance, VI_FORCE_V);
                    OVIPRVRange->SetCache (instance, maxvrange);
                    
                    if ( OVIPRGateState->GetCache (instance)  == VI_GATE_ON ) gatedon = true;
                    
                    redundant = false;
                    }//is redundant
                }//for loop
            }//case stmt
            break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:    
            {
            utl_IRFloatM1DIter vforceiter (st.Vforce, piter);
            utl_IRFloatM1DIter vrangeiter (st.Vrange, piter);
            utl_IRFloatM1DIter iclampminiter (st.Iclampmin, piter);
            utl_IRFloatM1DIter iclampmaxiter (st.Iclampmax, piter);
            // This is similar to the above, just adding the clamp processing.
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                
                ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, (*vrangeiter));	 //figures out the range to pass into SetVoltage
                double maxvrange = ovi->RangeMaximum (voltageRange); //figures out the range to set in the cache 
                
                if ( !OVIPRVForce->IsRedundant (instance, *vforceiter) || !OVIPRVRange->IsRedundant (instance, maxvrange) ||
                     !OVIPRIClampMin->IsRedundant (instance, *iclampminiter) || !OVIPRIClampMax->IsRedundant (instance, *iclampmaxiter) || OVIPRForceType->GetCache(instance)  != VI_FORCE_V )
                    {
                    
                    // Compensation Type ----------> VI_CONTROL_MODE
                    // Min Rise Time     ----------> VI Band Default
                    // Min Settling Time ----------> VI HIBAND
                    // Min Overshoot     ----------> VI LOBAND
                    // Min Resistance    ----------> VI Band Default
                    
                    // Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = OVIPRCompensationVType->GetCache(instance);
                    VI_CONTROL_MODE bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;
                    
                    //add clamp processing here: 
                    double clampMin = (*iclampminiter);
                    double clampMax = (*iclampmaxiter);                                                       
                    double vforce = (*vforceiter);
                    
                    //measure voltage range needs to come from OVIPRMeasureVRange 
                    double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
                    ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, storedMeasureRange);	 //figures out the range to set clamps to
                    double maxmeasureIrange = ovi->RangeMaximum (measureCurrentRange); //convert to a number that i can compare to the clamp values
                    
                    
                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    OVIPRIClampMin->SetCache(instance, clampMin);
                    OVIPRIClampMax->SetCache(instance, clampMax);
                    
                    TrimClamps (clampMax, clampMin, maxmeasureIrange);
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                    // We willl use the measure I range property to send to the legacy driver
                    ovi->SetVoltage (slot, channel, vforce, clampMax, clampMin, measureCurrentRange, voltageRange, bandwidth);

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                    
                    ////CalculateSettlingTime( VI_COMPENSATION_TYPE bandwidth , int Vi, int Vf)
                    settlingtime = CalculateSettlingTime( comp_type , measureCurrentRange, OVIPRVForce->GetCache(instance) , *vforceiter) ;
                    if ( settlingtime > maxsettlingtime )
                        maxsettlingtime = settlingtime;
                    
                    // Need to update the cache AFTER a successful  write to the hardware:
                    OVIPRVForce->SetCache (instance, *vforceiter);
                    OVIPRVRange->SetCache (instance, maxvrange);
                    
                    OVIPRForceType->SetCache(instance, VI_FORCE_V);
                    //the above value should be the value that corresponds to the enum in the OVI driver not the value passed in 
                    // but it needs to  be the same type (FloatM1D) that is passed in.
                    
                    if ( OVIPRGateState->GetCache (instance)  == VI_GATE_ON ) gatedon = true;
                    
                    redundant = false;
                    }
                }
            }//case stmt
            break;
        case UTL_VI_SET_ICLAMPS_TASK:
            {
            utl_IRFloatM1DIter iclampminiter (st.Iclampmin, piter);
            utl_IRFloatM1DIter iclampmaxiter (st.Iclampmax, piter);
            if ( DEBUG_FLAG )	printf("  UTL_VI_SET_ICLAMPS_TASK \n");
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                double clampMin = (*iclampminiter);
                double clampMax = (*iclampmaxiter);
                
                // If in FI mode we just store the clamp values
                if ( OVIPRForceType->GetCache(instance) != VI_FORCE_V )
                    {
                    OVIPRIClampMin->SetCache(instance, clampMin);
                    OVIPRIClampMax->SetCache(instance, clampMax);
                    } else if ( !OVIPRIClampMin->IsRedundant (instance, *iclampminiter) || !OVIPRIClampMax->IsRedundant (instance, *iclampmaxiter) )
                    {
                    if ( DEBUG_FLAG )	printf(" clampMin = %7.7f, clampMax = %7.7f  \n",clampMin,  clampMax);
                    //measure voltage range needs to come from OVIPRMeasureVRange
                    // verify that the clamp setting is within the measure voltage range before storing them
                    // if they are outside set the clamps to max range value
                    //measure voltage range needs to come from OVIPRMeasureVRange 
                    double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
                    ::VI_RANGES measureRange = ovi->GetCurrentRange(slot, storedMeasureRange);	//figures out the range to set clamps to
                    double maxmeasureIrange = ovi->RangeMaximum (measureRange);	//convert to a number that i can compare to the clamp values
                    
                    //if the clamp settings are outside the measure voltage range setting then set it to the measure voltage range
                    // Trim the clamps if necessary, but save the originals
                    // in the cache.
                    OVIPRIClampMin->SetCache(instance, clampMin);
                    OVIPRIClampMax->SetCache(instance, clampMax);
                    
                    TrimClamps (clampMax, clampMin, maxmeasureIrange);
                    
                    if ( DEBUG_FLAG )	printf("after check clampMin = %7.7f, clampMax = %7.7f maxmeasureIrange = %7.7f \n",clampMin,  clampMax, maxmeasureIrange);
                    double vforce = OVIPRVForce->GetCache(instance);
                    double vrange = OVIPRVRange->GetCache(instance);
                    
                    ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, vrange);	//figures out the range to pass into SetVoltage
                    
                    // Get and convert the compensation settings:
                    VI_COMPENSATION_TYPE comp_type = OVIPRCompensationVType->GetCache(instance);
                    VI_CONTROL_MODE bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                    ovi->SetVoltage (slot, channel, vforce, clampMax, clampMin, measureRange, voltageRange, bandwidth);

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                    
                    redundant = false;
                    
                    if ( DEBUG_FLAG )	printf(" setting returnclamps to true: \n");
                    }
                }
            }//case etmt
            break;              
        }//switch;
    
    // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.). 
    // The Delay Manager can be obtained from the driver base class and stored globally.
    if ( ! redundant )
        {
        if ( DEBUG_FLAG )	 printf(" maxsettlingtime = %.4g\n", maxsettlingtime );
        DelayManager->QueueSystemDelay( settlingtime);	//maxsettlingtime is in us and QueueSystemDelay takes the value in seconds
        //cout << "QueueSystemDelay = " << maxsettlingtime * 1e-6 << endl;
        }
	//	TIME.StartTimer();
    if (gatedon)
        {
        if ( DEBUG_FLAG )	 printf(" if (gatedon)  \n");
        DelayManager->WaitForSystem();
        }
	//	printf( "     ######   After Timer Wait = %.4g\n", (double)(TIME.GetTimer()) * 1e6 );
    
    }//write

void OVI_PR_FORCEV_SETUP::SetIRange (UINT slot, UINT channel, 
                                     int instance, double user_range)
    // This function sets the current range. It's isolated because we need it
    // for the stand-alone measure task and for the start-measure task.
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Convert the current range:
    ::VI_RANGES irange_enum = ovi->GetCurrentRange (slot, user_range);
    double irange = ovi->RangeMaximum (irange_enum);
    
    // Ignore the range in FI mode and update it in FV mode if not
    // redundant:
    if ( OVIPRForceType->GetCache (instance) == VI_FORCE_V && 
         !OVIPRMeasureIRange->IsRedundant (instance, irange) )
        {
        // Get the force voltage and range:                 
        ::VI_RANGES vrange_enum = ovi->GetVoltageRange (slot, 
                                                        OVIPRVRange->GetCache(instance));  
        double vforce = OVIPRVForce->GetCache(instance);
        
        // Get and convert the compensation settings:
        VI_COMPENSATION_TYPE comp_type = OVIPRCompensationVType->GetCache(instance);
        VI_CONTROL_MODE bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;
        
        // Get the clamps:                
        double clamp_min = OVIPRIClampMin->GetCache(instance);
        double clamp_max = OVIPRIClampMax->GetCache(instance);
        
        // Trim the clamps if necessary:
        TrimClamps (clamp_max, clamp_min, irange);
        
        OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

        // Program the HW:
        ovi->SetVoltage (slot, channel, vforce, 
                         clamp_max, clamp_min, irange_enum, 
                         vrange_enum, bandwidth);

        OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
        
        // Update the cache.
        // The force and measure current ranges are the same.
        OVIPRMeasureIRange->SetCache (instance, irange);
        OVIPRIRange->SetCache (instance, irange);
        
        // No need to wait for settling because the range switches
        // are fast.
        }
    }

#define OVI_VCLAMP_SEPARATION	(16 * 0.04)
//-----------------------------------------------------------------------------------------------------
//---------------------------                    Force I                    ---------------------------
//-----------------------------------------------------------------------------------------------------

//struct UTL_VI_FORCEI_SETUP_STRUCT
class OVI_PR_FORCEI_SETUP: public UTL_PROPERTY_STRUCT_PINML
// This property implements the force voltage setup
{
    
private:
    //The voltage clamps are tied to the measure voltage range. If a value outside of that
    //range is passed, the corresponding clamp will be set to the maximum possible absolute
    //value for the range and if a higher range that can accommodate the clamp setting is
    //selected later on, the correct clamp value will be set automatically. In other words, the
    //driver will always try to accommodate the clamp setting while clamps, ranges and modes
    // are being changed, and if it can not, it will use the maximum possible absolute value for the
    //voltage range.
    //For these instruments the voltage clamps are enabled in force current mode only.
    
    bool ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st)const
        {
        if ( DEBUG_FLAG )	printf("inside ValidateVClamps \n");
        // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
        if ( st.Vclampmin.GetDataConfig() == SV_SCALAR_S && st.Vclampmax. GetDataConfig() == SV_SCALAR_S )
            {
            //printf("inside ValidateVClamps  SV_SCALAR_S \n");
            
            if ( (st.Vclampmax.GetScalarValue() - st.Vclampmin.GetScalarValue()) < OVI_VCLAMP_SEPARATION )
                {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                                "Voltage Clamp separation  out of range.", 
                                UTL_VOID,						// no pin
                                NO_SITES,						// no sites
                                oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MIN),
                                st.Vclampmin,
                                oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MAX),
                                st.Vclampmax,
                                "Min constraint",
                                FloatS(OVI_VCLAMP_SEPARATION),
                                __FILE__, __LINE__);
                return false;                   
                }//if (st->Vclampmax.GetScalarVal  
            }//if (st->Vclampmin.GetDataConfig()
        else
            {		// The clamps are not single valued, we have to iterate:
            //printf("inside ValidateVClamps  else  \n");
            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  maxiter (st.Vclampmax, piter),
                miniter (st.Vclampmin, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                
                if ( *miniter  < OVI_MIN_VOLTAGE )
                    {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Low voltage clamp out of range.", 
                                     *piter,          
                                     "Value", FloatS(*miniter),
                                     "Min constraint",   FloatS(OVI_MIN_VOLTAGE),
                                     __FILE__, __LINE__);
                    return false;
                    }
                
                if ( *maxiter > OVI_MAX_VOLTAGE )
                    {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "High voltage clamp out of range.", 
                                     *piter,          
                                     "Value", FloatS(*maxiter ),
                                     "Max constraint",   FloatS(OVI_MAX_VOLTAGE),
                                     __FILE__, __LINE__);
                    return false;
                    }
                
                if ( (*maxiter - *miniter) < OVI_VCLAMP_SEPARATION )
                    {
                    UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,                                                         
                                     "Voltage clamp separation too small.", 
                                     *piter,         
                                     "Value",        FloatS(fabs(*maxiter - *miniter)),
                                     "Constraint",   FloatS(OVI_VCLAMP_SEPARATION),
                                     __FILE__, __LINE__);
                    return false;
                    }		 //if *maxiter - *miniter   
                }
            
            }//else
        return true;
        }//ValidateVClamps
    bool ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st)const
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        if ( st.Irange.GetDataConfig() == SV_SCALAR_S && 
             st.Iforce.GetDataConfig() == SV_SCALAR_S )
            {
                double range = st.Irange.GetScalarValue();
                UINT slot       = (*(pins.Begin())).GetBoardSlot();	//this needs a piter
                ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, range);
                double actual_range = ovi->RangeMaximum (measureCurrentRange);	//convert st.Vrange.GetScalarValue() to an actual range here;
                // 
                double iforce = st.Iforce.GetScalarValue();
                // note that for some instruments the range may be asymmetrical
                if (iforce < -actual_range || iforce > actual_range)
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force current  value out of range",
                                    *oviPropertyManager->GetCurrentPins(), NO_SITES,
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                                    "Min constraint", FloatS(-actual_range),
                                    "Max constraint", FloatS(actual_range),
                                    __FILE__, __LINE__);
                    return false;
                    }
                range = fabs(range);
                if (fabs(iforce) - range > getForceLsb(actual_range) > range) { // validate against user constraints
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force current value out of constrained range",
                                    *oviPropertyManager->GetCurrentPins(), NO_SITES,
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                                    "Min constraint", FloatS(-range),
                                    "Max constraint", FloatS(range),
                                    __FILE__, __LINE__);
                    return false;
                    }
            }//if scalar
        else
            {
            // The range/force values are not single valued, we have to iterate:
            utl_IPinMLIter      piter;
            utl_IRFloatM1DIter  ifiter (st.Iforce, piter),
                iriter (st.Irange, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                UINT slot       = (*piter).GetBoardSlot();
                //              printf(" iriter =  ");
                //              st.Irange.Print();
                //              printf("\n");
                ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, (*iriter));
                //printf(" measureCurrentRange = %d\n ", measureCurrentRange);
                double actual_range = ovi->RangeMaximum (measureCurrentRange);	//convert *vriter to an actual range here;
                //printf(" before check against actual range actual_range = %7.7f\n ", actual_range);
                if ( *ifiter < -actual_range || *ifiter > actual_range )
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force current value out of range",
                                    *piter,					 // pin/site info
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE), FloatS(*ifiter),
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*iriter),
                                    "Min constraint", FloatS(-actual_range),
                                    "Max constraint", FloatS(actual_range),
                                    __FILE__, __LINE__);
                    return false; 
                    }//if
                double range(fabs(*iriter));
                if (fabs(*ifiter) - range > getForceLsb(actual_range)) { // validate against user constraints
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Force current value out of constrained range",
                                    *piter, // pin/site info
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE), FloatS(*ifiter),
                                    oviPropertyManager->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*iriter),
                                    "Min constraint", FloatS(-range),
                                    "Max constraint", FloatS(range),
                                    __FILE__, __LINE__);
                    return false; 
                    }//if
                }//piter
            }//else
        
        return true;
        }// ValidateIForceAnddRange
public: 
    
    OVI_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
    
};
bool OVI_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_FORCEI_SETUP_STRUCT& st =(const UTL_VI_FORCEI_SETUP_STRUCT&) value;
    bool sts = true;
    // Call the validate methods of the atomic properties. Note that this should be done through the Property Manager so that it
    // can save the values into the property cache in the  event of data entry when the Write method will not be called.      
    switch ( st.Task )
        {
        case UTL_VI_FORCEI_TASK:
            if ( !OVIPRIForce->Validate (pins, st.Iforce) || !OVIPRIRange->Validate (pins, st.Irange) )
                return false;
            else
                return true;
            break;
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
            if ( !OVIPRIForce->Validate (pins, st.Iforce) || !OVIPRIRange->Validate (pins, st.Irange) )
                return false;
            else
                return ValidateIForceAndRange(pins, st);
            break;
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
            if ( DEBUG_FLAG )
                printf( "Inside st.Task == UTL_VI_FORCEI_WITH_CLAMPS_TASK \n"   );
            if ( !OVIPRIForce->Validate (pins, st.Iforce) || !OVIPRIRange->Validate (pins, st.Irange) )
                return false;
            sts = ValidateIForceAndRange(pins, st);
            if ( !OVIPRVClampMin->Validate (pins, st.Vclampmin) || !OVIPRVClampMax->Validate (pins, st.Vclampmax) )
                return false;
            if ( sts )
                sts = ValidateVClamps(pins, st);
            return sts;
            break;
        case UTL_VI_SET_VCLAMPS_TASK:
            if ( DEBUG_FLAG )	printf( " #### inside UTL_VI_SET_VCLAMPS_TASK before call to ValidateProperty \n"   );
            if ( !OVIPRVClampMin->Validate (pins, st.Vclampmin) || !OVIPRVClampMax->Validate (pins, st.Vclampmax) ) {
                if ( DEBUG_FLAG )
                    printf( " #### inside UTL_VI_SET_VCLAMPS_TASK valid == false \n"   );
                return false;
            } else {
                return ValidateVClamps(pins, st);
            }
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (FORCEI_SETUP)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false; 
        }//switch
    
    return false;	 //  st.Task == ??  
    }//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const


bool OVI_PR_FORCEI_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    SiteIter siter;
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
    //printf("inside UTL_VI_FORCEV_SETUP_STRUCT Validate  hw_type \n");
    // Call the validate methods of the atomic properties, for which 
    // there have to be global references:
    switch ( st.Task )
        {
        case UTL_VI_FORCEI_TASK:
            if ( !OVIPRIForce->Validate(hw_type, st.Iforce[pin_index]) || !OVIPRIRange->Validate(hw_type, st.Irange[pin_index]) )
                //we never pass the cx driver a call without a range
                //here we are passing the current so it will auto range
                return false;
            return true;
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
            if ( DEBUG_FLAG )
                printf(" inside st.Task == UTL_VI_FORCEI_WITH_RANGE_TASK \n");
            if ( !OVIPRIForce->Validate(hw_type, st.Iforce[pin_index]) || !OVIPRIRange->Validate(hw_type, st.Irange[pin_index]) )
                return false;
            else
                return true;
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
            if ( !OVIPRIForce->Validate(hw_type, st.Iforce[pin_index]) || !OVIPRIRange->Validate(hw_type, st.Irange[pin_index]) )
                return false;
            
            if ( !OVIPRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) || !OVIPRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]) )
                return false;
            
            // Let's say we have interdependent clamps. Don't bother to do the single-valued approach since the HW type 
            // validation is not mission-critical.
            for ( siter = ActiveSites.Begin(); !siter.End(); ++siter )
                {
                if ( st.Vclampmax[*siter][pin_index] <= st.Vclampmin[*siter][pin_index] )
                    {
                    
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                                    "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.", 
                                    hw_type,						// harddware type
                                    oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MIN),
                                    FloatS(st.Vclampmin[*siter][pin_index]),
                                    oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MAX),
                                    FloatS(st.Vclampmax[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(OVI_MIN_INIT),
                                    __FILE__, __LINE__);
                    
                    return false;
                    }//if (st.Vclampmax[*siter][pin_index] - st.Vclampmin[*siter][pin_index] < OVI_MIN_INIT)
                }//for (SiteIterator siter = ActiveSites.Begin(); !siter.End(); siter++)
            return true;
        case UTL_VI_SET_VCLAMPS_TASK:
            
            if ( !OVIPRVClampMin->Validate(hw_type, st.Vclampmin[pin_index]) || !OVIPRVClampMax->Validate(hw_type, st.Vclampmax[pin_index]) )
                return false;
            
            // Let's say we have interdependent clamps. Don't bother to do the single-valued approach since the HW type 
            // validation is not mission-critical.
            for ( siter = ActiveSites.Begin(); !siter.End(); ++siter )
                {
                if ( st.Vclampmax[*siter][pin_index] - st.Vclampmin[*siter][pin_index] < OVI_MIN_INIT )
                    {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,                             
                                    "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.", 
                                    hw_type,						// harddware type
                                    oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MIN),
                                    FloatS(st.Vclampmin[*siter][pin_index]),
                                    oviPropertyManager->GetPropertyName(VI_PR_VCLAMP_MAX),
                                    FloatS(st.Vclampmax[*siter][pin_index]),
                                    "Min constraint",
                                    FloatS(OVI_MIN_INIT),
                                    __FILE__, __LINE__);
                    
                    return false;
                    }//if (st.Iclampmax[*siter][pin_index] - st.Iclampmin[*siter][pin_index] < OVI_MIN_INIT)
                }//for (SiteIterator siter = ActiveSites.Begin(); !siter.End(); siter++)
            return true;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (FORCEI_SETUP)", 
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false; 
        }//switch
    
    return false;
    }//bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const

void OVI_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
    bool redundant = true;
    utl_IPinMLIter   piter;
    
    switch ( st.Task )
        {
        case  UTL_VI_FORCEI_TASK:
        case  UTL_VI_FORCEI_WITH_RANGE_TASK: 
            {
            utl_IRFloatM1DIter iforceiter (st.Iforce, piter);
            utl_IRFloatM1DIter irangeiter (st.Irange, piter);       
            if ( DEBUG_FLAG )
                printf(" inside OVI_PR_FORCEI_SETUP::Write  st.Task == UTL_VI_FORCEI_WITH_RANGE_TASK   \n");
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance    = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                ::VI_RANGES currentRange = ovi->GetCurrentRange(slot, (*irangeiter));	 //figures out the range to pass into Set
                
                if ( DEBUG_FLAG )	printf(" currentRange =  %d \n ", currentRange);
                double maxirange = ovi->RangeMaximum (currentRange); //figures out the range to set in the cache  
                if ( DEBUG_FLAG )	printf("  maxirange = %7.7f \n ", maxirange);
                if ( !OVIPRIForce->IsRedundant (instance, *iforceiter) || !OVIPRIRange->IsRedundant (instance, maxirange) || OVIPRForceType->GetCache(instance)  != VI_FORCE_I )
                    {
                    // We have the slot, channel and the data through  (*piter).GetBoardSlot(),
                    // (*piter).GetBoardChannel(), *vforceiter, *vrangeiter and we can write to HW.
                    double clampMin = OVIPRVClampMin->GetCache(instance);
                    double clampMax = OVIPRVClampMax->GetCache(instance);
                    if ( DEBUG_FLAG )	printf("  clampMin  = %7.7f,  clampMax = %7.7f \n", clampMin, clampMax);
                    
                    
                    double iforce = (*iforceiter);
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                    ovi->SetCurrent (slot, channel, iforce, clampMax, clampMin, currentRange, VI_RANGE_16V, VI_BAND_DEFAULT);

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669

                    // Need to update the cache AFTER a successful 
                    // write to the hardware:
                    OVIPRIForce->SetCache (instance, *iforceiter);
                    //printf("maxirange = %7.7f \n ",maxirange );
                    OVIPRIRange->SetCache (instance, maxirange);
                    OVIPRMeasureIRange->SetCache (instance, maxirange ); // +++
                    OVIPRForceType->SetCache(instance, VI_FORCE_I);
                    
                    redundant = false;
                    }
                }
            }
            break;
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
            {
            
            // This is similar to the above, just adding the clamp processing.
            utl_IRFloatM1DIter vclampminiter (st.Vclampmin, piter);
            utl_IRFloatM1DIter vclampmaxiter (st.Vclampmax, piter);
            utl_IRFloatM1DIter iforceiter (st.Iforce, piter);
            utl_IRFloatM1DIter irangeiter (st.Irange, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance    = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                //bozo //what is the corresponding function to find the current range?                                                      
                ::VI_RANGES currentRange = ovi->GetCurrentRange(slot, (*irangeiter));	 //figures out the range to pass into Set
                double maxirange = ovi->RangeMaximum (currentRange); //figures out the range to set in the cache
                
                if ( !OVIPRIForce->IsRedundant (instance, *iforceiter) || !OVIPRIRange->IsRedundant (instance, maxirange) ||
                     !OVIPRVClampMin->IsRedundant (instance, *vclampminiter) || !OVIPRVClampMax->IsRedundant (instance, *vclampmaxiter)|| OVIPRForceType->GetCache(instance)  != VI_FORCE_I )
                    {
                    
                    double clampMin = (*vclampminiter);
                    double clampMax = (*vclampmaxiter);                                                       
                    double iforce = (*iforceiter);
                    //printf("iforce = %7.3f clampMin = %7.3f  clampMax = %7.3f\n", iforce, clampMax, clampMin);
                    
                    //measure voltage range needs to come from OVIPRMeasureVRange
                    // verify that the clamp setting is within the measure voltage range before storing them
                    // if they are outside set the clamps to max range value
                    //measure voltage range needs to come from OVIPRMeasureVRange 
                    double storedMeasureRange = OVIPRMeasureVRange->GetCache(instance);
                    ::VI_RANGES measureCurrentRange = ovi->GetMeasureVoltageRange(slot, storedMeasureRange);	//figures out the range to set clamps to
                    double maxmeasureVrange = ovi->MVRangeMaximum (measureCurrentRange); //convert to a number that i can compar to the clamp values
                    
                    //if the clamp settings are outside the measure voltage range setting then set it to the measure voltage range
                    if ( clampMin < -maxmeasureVrange )
                        {
                        clampMin = -maxmeasureVrange;
                        }
                    if ( clampMax > maxmeasureVrange )
                        {
                        clampMax =  maxmeasureVrange;
                        }
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                    ovi->SetCurrent  (slot, channel, iforce, clampMax, clampMin, currentRange, VI_RANGE_16V, VI_BAND_DEFAULT);
                    if ( DEBUG_FLAG )	printf("  ovi->SetCurrent  (slot, channel, iforce %7.7f, clampMax %7.7f , clampMin %7.7f, currentRange %d, VI_RANGE_16V, VI_BAND_DEFAULT);   \n",iforce,  clampMax, clampMin, currentRange ); //SPR 161389

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                    
                    // Need to update the cache AFTER a successful  write to the hardware:
                    OVIPRVClampMin->SetCache (instance, *vclampminiter);                        
                    OVIPRVClampMax->SetCache (instance, *vclampmaxiter);
                    OVIPRIForce->SetCache    (instance, *iforceiter);
                    OVIPRIRange->SetCache    (instance, maxirange);  
                    OVIPRForceType->SetCache(instance, VI_FORCE_I);
                    //the above value should be the value that corresponds to the enum in the OVI driver not the value passed in 
                    // but it needs to  be the same type (FloatM1D) that is passed in.
                    redundant = false;
                    
                    }
                }
            }
            break;
        case UTL_VI_SET_VCLAMPS_TASK:
            {
            
            utl_IRFloatM1DIter vclampminiter (st.Vclampmin, piter);
            utl_IRFloatM1DIter vclampmaxiter (st.Vclampmax, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance = (*piter).GetInstance();
                UINT channel    = (*piter).GetBoardChannel();
                UINT slot       = (*piter).GetBoardSlot();
                
                
                double clampMin = (*vclampminiter);
                double clampMax = (*vclampmaxiter);      
                if ( DEBUG_FLAG )	printf(" clampMin = %7.7f, clampMax = %7.7f  \n",clampMin,  clampMax);
                //measure voltage range needs to come from OVIPRMeasureVRange
                // verify that the clamp setting is within the measure voltage range before storing them
                // if they are outside set the clamps to max range value
                //measure voltage range needs to come from OVIPRMeasureVRange 
                
                // If in FV mode we just store the clamp values
                if ( OVIPRForceType->GetCache(instance) != VI_FORCE_I )
                    {
                    OVIPRVClampMin->SetCache(instance, clampMin);
                    OVIPRVClampMax->SetCache(instance, clampMax);
                    } else if ( !OVIPRVClampMin->IsRedundant (instance, *vclampminiter) || !OVIPRVClampMax->IsRedundant (instance, *vclampmaxiter) )
                    {
                    double storedMeasureRange = OVIPRMeasureVRange->GetCache(instance);
                    ::VI_RANGES measureRange = ovi->GetMeasureVoltageRange(slot, storedMeasureRange);	 //figures out the range to set clamps to
                    double maxmeasureVrange = ovi->MVRangeMaximum (measureRange);	//convert to a number that i can compar to the clamp values
                    
                    //if the clamp settings are outside the measure voltage range setting then set it to the measure voltage range
                    if ( clampMin < -maxmeasureVrange )	clampMin = -maxmeasureVrange;
                    if ( clampMax > maxmeasureVrange ) clampMax =  maxmeasureVrange;
                    
                    
                    if ( DEBUG_FLAG )	printf("after check clampMin = %7.7f, clampMax = %7.7f maxmeasureVrange = %7.7f \n",clampMin,  clampMax, maxmeasureVrange);
                    double iforce = OVIPRIForce->GetCache(instance);
                    double irange = OVIPRIRange->GetCache(instance);
                    
                    ::VI_RANGES currentRange = ovi->GetCurrentRange(slot, irange);	//figures out the range to pass into SetVoltage
                    
                    OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669
                    
                    ovi->SetCurrent  (slot, channel, iforce, clampMax, clampMin, currentRange, VI_RANGE_16V, VI_BAND_DEFAULT);

                    OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                    
                    //set the clamps to the value passed in so when/if we change the measure range then we can change the clamps
                    OVIPRVClampMin->SetCache (instance, clampMin);	 //cannot be the iterator value because it may change                       
                    OVIPRVClampMax->SetCache (instance, clampMax);		//cannot be the iterator value because it may change 
                    redundant = false;
                    
                    if ( DEBUG_FLAG )	printf(" setting returnclamps to true: \n");
                    }	//else
                
                }
            }
            break;              
        }//switch;
    }//write




//-----------------------------------------------------------------------------------------------------
//-----------------------------                    Config                  ----------------------------
//-----------------------------------------------------------------------------------------------------
//This is a unique structure no cache 

class OVI_PR_CONFIG_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
    
public:    
    OVI_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
};

bool OVI_PR_CONFIG_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    if ( DEBUG_FLAG )
        printf(" UTL_VI_CONFIG_SETUP Validate \n ");
    const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    switch ( st.Task )
        {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            {
            
            break;
            }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
            {
            
            FloatM1D        maxV  ( pins.GetNumPins(), st.MaxV );
            FloatM1D        maxI  ( pins.GetNumPins(), st.MaxI );
            
            if ( ! oviPropertyManager->ValidateProperty( VI_PR_CONFIG_V,   pins, maxV   )
                 || ! oviPropertyManager->ValidateProperty( VI_PR_CONFIG_I,   pins, maxI   ) )
                {
                return false;
                }
            break;
            }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            {
            FloatM1D        maxV  ( pins.GetNumPins(), st.MaxV );
            FloatM1D        maxI  ( pins.GetNumPins(), st.MaxI );
            VIConfigModeM1D config( pins.GetNumPins(), st.Config );
            
            if ( ! oviPropertyManager->ValidateProperty( VI_PR_CONFIG_MODE, pins, config )
                 || ! oviPropertyManager->ValidateProperty( VI_PR_CONFIG_V,   pins, maxV   )
                 || ! oviPropertyManager->ValidateProperty( VI_PR_CONFIG_I,   pins, maxI   ) )
                {
                return false;
                }
            break;
            }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI.SetConfig)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            
        }
    return true;
    }

bool OVI_PR_CONFIG_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    if ( DEBUG_FLAG )	printf(" UTL_VI_CONFIG_SETUP Validate hwtype \n ");
    const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    switch ( st.Task )
        {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            {
            
            break;
            }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK:
            {
            if ( !OVIPRConfigV->Validate (hw_type, st.MaxV) ||
                 !OVIPRConfigI->Validate (hw_type, st.MaxI) )
                return false;
            break;
            }
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
            {
            if ( !OVIPRConfigMode->Validate (hw_type, st.Config) )
                return false;
            break;
            }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI.SetConfig)", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    return true;
    }



//-----------------------------------------------------------------------------------------------------
//----------------------------                    Rails                  -----------------------------
//-----------------------------------------------------------------------------------------------------

//not supported by ovi but no fault will be set
class OVI_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    OVI_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    // void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};


bool OVI_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;
    bool isValid = true;
    if ( st.Task == UTL_RAILSV_TASK )
        {
        if ( !oviPropertyManager->ValidateProperty(VI_PR_VRAIL_MAX, pins, st.RailMax) || !oviPropertyManager->ValidateProperty(VI_PR_VRAIL_MIN, pins, st.RailMin) )
            isValid = false;
        else return true;        
        } else
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API (OVI_PR_RAILSV_SETUP)", 
                        NO_SITES,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false; 
        }
    
    return isValid;
    }

bool OVI_PR_RAILSV_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    if ( DEBUG_FLAG )	printf("OVI_PR_RAILSV_SETUP Validate hdw type \n ");
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;
    
    bool isValid = true;
    if ( st.Task == UTL_RAILSV_TASK )
        {
        if ( !OviPRRailMax->Validate(hw_type, st.RailMax[pin_index]) )
            isValid =  false;
        
        if ( !OviPRRailMin->Validate(hw_type, st.RailMin[pin_index]) )
            isValid =  false;
        } else
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API (OVI_PR_RAILSV_SETUP)", 
                        NO_SITES,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false; 
        }
    
    return isValid;
    }





//-----------------------------------------------------------------------------------------------------
//----------------------------                    Ripple                  ----------------------------
//-----------------------------------------------------------------------------------------------------
static ::OVI_MODULATION oviModulationModes [2] =
{		// indexed by UTL::VI_RIPPLE_MODE
    ::OVI_NORMAL,
    ::OVI_INVERTED
};

class OVI_PR_CONNECT_RIPPLE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:   
    OVI_PR_CONNECT_RIPPLE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void  Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool OVI_PR_CONNECT_RIPPLE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
    if ( DEBUG_FLAG )	printf("OVI_PR_CONNECT_RIPPLE_SETUP Validate  \n ");
    bool isValid = true;
    if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )//nothing is passed in so there is nothing to validate
        {
        if ( DEBUG_FLAG )
            printf("OVI_PR_CONNECT_RIPPLE_SETUP inside validate st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK \n");
        
        
        } else if ( st.Task == UTL_VI_CONNECT_RIPPLE_TASK )
        {
        
        
        if ( DEBUG_FLAG )
            {
            printf("  inside OVI_PR_CONNECT_RIPPLE_SETUP \n");
            st.Path.Print();
            st.Mode.Print();
            
            if ( DEBUG_FLAG )
                printf("OVI_PR_CONNECT_RIPPLE_SETUP inside validate st.Task == UTL_VI_CONNECT_RIPPLE_TASK \n");
            printf("  inside OVI_PR_CONNECT_RIPPLE_SETUP validate \n");
            st.Path.Print();
            st.Mode.Print();
            }
        
        if ( !oviPropertyManager->ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH, pins, st.Path) )
            {
            if ( DEBUG_FLAG )	printf("  ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH) failed  \n");
            return false;
            }
        if ( !oviPropertyManager->ValidateProperty(VI_PR_RIPPLE_MODE, pins, st.Mode) )
            {
            return false;
            }
        } else
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API (OVI_PR_CONNECT_RIPPLE_SETUP)", 
                        NO_SITES,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false; 
        }
    return isValid;
    }

bool OVI_PR_CONNECT_RIPPLE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    if ( DEBUG_FLAG )	printf("OVI_PR_CONNECT_RIPPLE_SETUP Validate hdw type \n ");
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
    bool isValid = true;
    if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )	//nothing is passed in so there is nothing to validate
        {
        if ( DEBUG_FLAG )
            printf(" OVI_PR_CONNECT_RIPPLE_SETUP inside validate HW_TYPE st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK \n");
        } else if ( st.Task == UTL_VI_CONNECT_RIPPLE_TASK )
        {
        const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
        if ( DEBUG_FLAG )	printf("OVI_PR_CONNECT_RIPPLE_SETUP inside validate HW_TYPE st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK \n");
        if ( !OVIPRRipplePath->Validate(hw_type, st.Path[pin_index]) )
            isValid =  false;
        
        
        if ( !OVIPRRippleMode->Validate(hw_type, st.Mode[pin_index]) )
            isValid =  false;
        } else
        {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API (OVI_PR_CONNECT_RIPPLE_SETUP)", 
                        NO_SITES,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false; 
        }
    
    return isValid;
    }
void  OVI_PR_CONNECT_RIPPLE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    if ( st.Task == UTL_VI_CONNECT_RIPPLE_TASK || st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )
        {
        if ( DEBUG_FLAG )printf("inside OVI_PR_CONNECT_RIPPLE_SETUP::Write \n");
        utl_IPinMLIter piter;
        utl_IREnumM1DIter viterPathM1D (st.Path, piter);
        utl_IREnumM1DIter viterModeM1D (st.Mode , piter);
        for ( piter = pins.Begin() ; !piter.End() ; piter++ )
            {
            OVI_MODULATION connectMode;
            UINT slot       = (*piter).GetBoardSlot();
            UINT channel    = (*piter).GetBoardChannel();
            int instance = (*piter).GetInstance();
            
            if ( st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK )
                {
                if ( DEBUG_FLAG )
                    printf("inside if == UTL::VI_RIPPLE_DISCONNECTED || st.Task == UTL_VI_DISCONNECT_RIPPLE_TASK \n");
                connectMode = ::OVI_NONE;
                } else
                {
                
                if ( DEBUG_FLAG )printf("inside else viterPathM1D \n");
                connectMode = oviModulationModes [(*viterModeM1D)];
                }
            
            if ( DEBUG_FLAG )
                {
                printf(" OVI_PR_CONNECT_RIPPLE_SETUP path and mode =    viterModeM1D = %d " ,*viterModeM1D );
                st.Path.Print();
                st.Mode.Print();
                printf("\n");
                if ( connectMode == ::OVI_NONE )
                    printf("ovi->DisconnectModulation (%d, %d);\n", slot, channel);
                else
                    printf("ovi->ConnectModulation (%d, %d, %d);\n", slot, channel, *viterModeM1D);
                }
            
            if ( connectMode ==    ::OVI_NONE )
                {
                if ( DEBUG_FLAG )printf("before DisconnectModulation \n");
                ovi->DisconnectModulation (slot, channel);
                OVIPRRippleMode->SetCache(instance,VI_RIPPLE_NONINVERTED );
                OVIPRRipplePath->SetCache(instance, VI_RIPPLE_DISCONNECTED);
                } else
                {
                
                ovi->ConnectModulation (slot, channel, connectMode);
                OVIPRRippleMode->SetCache(instance, *viterModeM1D);
                OVIPRRipplePath->SetCache(instance, *viterPathM1D);
                
                }//if ovi
            
            }//piter
        
        }//if connect or disconnect
    //oviPropertyManager->ReadProperty(VI_PR_CONNECT_MODE_HS_PM1D, pins, (IntM1D&) modeM1D);  //why was ken doing this?
    }//connect setup








//-----------------------------------------------------------------------------------------------------
//---------------------------                   Read                    -------------------------------
//-----------------------------------------------------------------------------------------------------
#define UTL_OVI_MAX_SLOTS 80
#define TESTSORT 0
#define UTL_OVI_MAX_PARALLEL_MEASUREMENTS 8
//this is  for the Measure Statements that perform the start and read such as 
// MeasureVAverage, MeasureVSamples, MeasureVdiffAverage, MeasureVdiffSamples, MeasureIAverage, MeasureISamples 

/*
  we can do a max of 8 Parallel measurements  
  
*/

struct OviPinObj
{
    UINT mySlot[8];
    SITE mySite[8];
    UINT myChan[8];
    UINT myPinIdx[8];   
    int myInstance[8];
    UINT myRefChan[8];
};

struct LUT
{
    int maxloops;
    int pinsPerLoop[UTL_OVI_MAX_CHANNELS];
    OviPinObj   myParallelObj[UTL_OVI_MAX_CHANNELS];    
};


VI_CHANNEL_MODE parallelMeasureType = VI_MODE_VOLTAGE;


class OVI_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D   
{
public:
    OVI_PR_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, UTL_OVI_MAX_CHANNELS, 0.0 )  {} 
    
    void Read                           (const utl_IPinML& pins, FloatM1D& value);
    void ReadStartedMeasurement         (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM1D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM1D& value);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM1D& value);
} *OVIPRReadMeasureAverage;   

//static OVI_PR_READ_MEASURE_AVERAGE*     OVIPRReadMeasureAverage = NULL;

void OVI_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
    // This function covers the following cases:
    // 1. A parallel measurement has been started. In this case it needs
    // to wait and read the results. 
    // 2. An immediate measurement in serial mode has been acknowledged. In 
    // this case it needs to arm/wait/read one channel at a time.
    // 3. An immediate measurement in parallel mode has been acknowledged. In 
    // this case it needs to separate the channels in parallel groups and 
    // arm/wait/read the groups one at a time.
    {
    if ( OVI_PR_MEASURE_SETUP::LastMeasureStarted )
        ReadStartedMeasurement (pins, value);
    else if ( OVIPRMeasureMethod->GetCache() == MEASURE_SERIAL )
        {
        if ( OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL )
            MeasureDifferentialSerial (pins, value);
        else
            MeasureNonDifferentialSerial (pins, value);
        } else // parallel
        {
        if ( OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL )
            MeasureDifferentialParallel (pins, value);
        else
            MeasureNonDifferentialParallel (pins, value);
        }        
    }

void OVI_PR_READ_MEASURE_AVERAGE::ReadStartedMeasurement (const utl_IPinML& pins, FloatM1D& value)
    // There is one measurement per board that has been started. We
    // need to wait for it and read the result.
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    
    double timeout = OVIPRTimeout->GetCache();
    
    for ( piter = pins.Begin() ; !piter.End() ; piter++ )
        {
        int instance = (*piter).GetInstance();
        UINT slot    = (*piter).GetBoardSlot();
        UINT channel = (*piter).GetBoardChannel();
        
        UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
        double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
        // Wait for the measurement to finish. This will not work well
        // if the user makes a new measurement before the results of
        // the previous one have been read or cleared. It's a minor hole
        // and it's not worth the effort to plug it.
        STISTATUS status = ovi->WaitForFifoCount (slot, samples, timeout);
        
        // Read the result:
        int fifo_count = ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            (fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
            ovi->ReadMeasuredAverage (slot, read_count): invalid_value;
        
        // Check for unlikely fallout because of bad HW:   
        if ( result == INVALID_FLOAT ) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
        }
    }

void OVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialSerial (
    const utl_IPinML& pins, FloatM1D& value)
    // Non-triggered differential measurement in serial mode
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = OVIPRTimeout->GetCache();
    
    // Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
    
    for ( piter = pins.Begin(), rpiter = ref_pins.Begin(); 
          !piter.End(); piter++, rpiter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        UINT ref_channel  = (*rpiter).GetBoardChannel();
        UINT ref_slot     = (*rpiter).GetBoardSlot();
        
        // Check if both channels belong to the same slot:
        if ( slot != ref_slot )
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
        UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
        double delay         = OVIPRMeasureDelay->GetCache(instance);
        double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
        ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, 
                                                              OVIPRMeasureVRange->GetCache(instance)); 
        
        // Start the measure:
        ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
        ovi->MeasureSetup (slot, channel, ref_channel, 
                           VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
        
        // Wait for the measurement to finish:
        STISTATUS status = ovi->WaitForMeasure (slot, timeout);
        
        // Read the result:
        int fifo_count = ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            (fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
            ovi->ReadMeasuredAverage (slot, read_count): invalid_value;
        
        // Check for unlikely fallout because of bad HW:   
        if ( result == INVALID_FLOAT ) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
        }    
    }

void OVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialSerial (
    const utl_IPinML& pins, FloatM1D& value)
    // Non-triggered non-differential measurement in serial mode
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (value, piter);          
    double timeout = OVIPRTimeout->GetCache();
    
    for ( piter = pins.Begin(); !piter.End(); piter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        
        // Get settings:   
        UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
        double delay         = OVIPRMeasureDelay->GetCache(instance);
        double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
        ::VI_RANGES range_enum = 
              (OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
              ovi->GetCurrentRange (slot, 
                                    OVIPRMeasureIRange->GetCache (instance)): 
        ovi->GetMeasureVoltageRange (slot,
                                     OVIPRMeasureVRange->GetCache (instance)); 
        
        // Start the measure:
        ovi->SetMeasure (slot, channel, OVI_PR_MEASURE_SETUP::LastMeasureType,
                         range_enum);
        ovi->MeasureSetup (slot, channel, 
                           OVI_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,  
                           samples, delay, SYNCBUS_LINE_1, TRUE);
        
        // Wait for the measurement to finish:
        STISTATUS status = ovi->WaitForMeasure (slot, timeout);
        
        // Read the result:
        int fifo_count = ovi->GetFIFOCount (slot, channel);
        int read_count = (samples <= fifo_count) ? samples:
            (fifo_count > 0) ? fifo_count: 0;
        double result = (status == STISTATUS_OK && read_count > 0) ? 
            ovi->ReadMeasuredAverage (slot, read_count): invalid_value;
        
        // Check for unlikely fallout because of bad HW:   
        if ( result == INVALID_FLOAT ) result = invalid_value;
        
        // Save it in the destination and the cache for GDT:
        *viter = result;    
        SetCache (instance, result);
        }
    }        

void OVI_PR_READ_MEASURE_AVERAGE::MeasureDifferentialParallel (const utl_IPinML& pins, FloatM1D& value)
    // Non-triggered differential measurement in parallel mode
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, 
                                             UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), slot_array, value);
    
    // Check if there are pairs of channels that belong to different slots:
    if ( slot_count < 0 )
        {
        UTL_ReportError (UTL_ERR_INVALID_PIN,
                         "The reference and measure channels must belong to the same slot.", 
                         HWTypeOVI, UTL_VOID, __FILE__, __LINE__);
        return;
        }
    
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = OVIPRTimeout->GetCache();
    for ( group_index = 0; remaining_slot_count > 0; group_index++ )
        {
        // Start the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                UINT ref_channel    = channel_data_ptr->RefChannel;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double delay         = OVIPRMeasureDelay->GetCache(instance);
                ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, 
                                                                      OVIPRMeasureVRange->GetCache(instance)); 
                
                // Start the measure:
                ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
                ovi->MeasureSetup (slot, channel, ref_channel, 
                                   VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
                }
        
        // Finish the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = ovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int fifo_count = ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                    (fifo_count > 0) ? fifo_count: 0;
                double result = (status == STISTATUS_OK && read_count > 0) ? 
                    ovi->ReadMeasuredAverage (slot, read_count): invalid_value;
                
                // Check for unlikely fallout because of bad HW:   
                if ( result == INVALID_FLOAT ) result = invalid_value;
                
                // Save it in the destination and the cache for GDT:
                *(channel_data_ptr->ResultPtr) = result;    
                SetCache (instance, result);
                } 
                else if (group_index == slot_array[slot_index]->SerialChannelsCount)
                remaining_slot_count--;	// This slot is done
        }    
    }

void OVI_PR_READ_MEASURE_AVERAGE::MeasureNonDifferentialParallel (
    const utl_IPinML& pins, FloatM1D& value)
    // Non-triggered non-differential measurement in parallel mode
    {
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, slot_array, value);
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI); 
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = OVIPRTimeout->GetCache();
    for ( group_index = 0; remaining_slot_count > 0; group_index++ )
        {
        // Start the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double delay         = OVIPRMeasureDelay->GetCache(instance);
                ::VI_RANGES range_enum = 
                      (OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
                      ovi->GetCurrentRange (slot, 
                                            OVIPRMeasureIRange->GetCache (instance)): 
                ovi->GetMeasureVoltageRange (slot,
                                             OVIPRMeasureVRange->GetCache (instance)); 
                
                // Start the measure:
                ovi->SetMeasure (slot, channel, OVI_PR_MEASURE_SETUP::LastMeasureType,
                                 range_enum);
                ovi->MeasureSetup (slot, channel,  
                                   OVI_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,
                                   samples, delay, SYNCBUS_LINE_1, TRUE);
                }
        
        // Finish the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = ovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int fifo_count = ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                    (fifo_count > 0) ? fifo_count: 0;
                double result = (status == STISTATUS_OK && read_count > 0) ? 
                    ovi->ReadMeasuredAverage (slot, read_count): invalid_value;
                
                // Check for unlikely fallout because of bad HW:   
                if ( result == INVALID_FLOAT ) result = invalid_value;
                
                // Save it in the destination and the cache for GDT:
                *(channel_data_ptr->ResultPtr) = result;    
                SetCache (instance, result);
                } 
                else if (group_index == slot_array[slot_index]->SerialChannelsCount)
                remaining_slot_count--;	// This slot is done
        }
    }    





class OVI_PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D   
{
public:
    OVI_PR_READ_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): 
        UTL_PROPERTY_FLOAT_PM2D (VI_PR_READ_MEASURE_SAMPLES, UTL_PROPERTY_READ_ONLY) {} 
    
    void Read                           (const utl_IPinML& pins, FloatM2D& value);
    void ReadStartedMeasure             (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialSerial      (const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialSerial   (const utl_IPinML& pins, FloatM2D& value);
    void MeasureDifferentialParallel    (const utl_IPinML& pins, FloatM2D& value);
    void MeasureNonDifferentialParallel (const utl_IPinML& pins, FloatM2D& value);
};    

void OVI_PR_READ_MEASURE_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& value)
    // This function covers the following cases:
    // 1. A parallel triggered measurement has been armed. In this case it needs
    // to wait and read the results. 
    // 2. An immediate measurement in serial mode has been acknowledged. In 
    // this case it needs to arm/wait/read one channel at a time.
    // 3. An immediate measurement in parallel mode has been acknowledged. In 
    // this case it needs to separate the channels in parallel groups and 
    // arm/wait/read the groups one at a time.
    {
    if ( OVI_PR_MEASURE_SETUP::LastMeasureStarted )
        ReadStartedMeasure (pins, value);
    else if ( OVIPRMeasureMethod->GetCache() == MEASURE_SERIAL )
        {
        if ( OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL )
            MeasureDifferentialSerial (pins, value);
        else
            MeasureNonDifferentialSerial (pins, value);
        } else // parallel
        {
        if ( OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_DIFFERENTIAL )
            MeasureDifferentialParallel (pins, value);
        else
            MeasureNonDifferentialParallel (pins, value);
        }        
    }

void OVI_PR_READ_MEASURE_SAMPLES::ReadStartedMeasure (const utl_IPinML& pins, FloatM2D& value)
    // There is one measurement per board that has been started. We
    // need to wait for it and read the result.
    {
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    double timeout = OVIPRTimeout->GetCache();
    
    for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);
        
        // Read the channels for the current site:
        for ( piter = pins.Begin(*siter); !piter.End(); piter++ )
            {
            int     instance = (*piter).GetInstance();
            UINT    slot     = (*piter).GetBoardSlot();
            int     channel  = (*piter).GetBoardChannel();
            double  *dest    = stptr + value_dim * (*piter).GetPinIndex();
            
            UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
            double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
            
            // Wait for the measurement to finish. This will not work well
            // if the user makes a new measurement before the results of
            // the previous one have been read or cleared. It's a minor hole
            // and it's not worth the effort to plug it.
            ovi->WaitForFifoCount (slot, samples, timeout);
            
            // Read the result:
            int fifo_count = ovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) ? samples:
                (fifo_count > 0) ? fifo_count: 0;
            if ( read_count > value_dim )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *piter,          
                                 "Array size",           FloatS(value_dim),
                                 "Collected samples",    FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
                }
            if ( read_count > 0 )
                ovi->ReadMeasured (slot, dest, read_count);
            
            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while ( ptr < endptr )
                *ptr++ = invalid_value;
            }
        }    
    }

void OVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialSerial (
    const utl_IPinML& pins, FloatM2D& value)
    // Non-triggered differential measurement in serial mode
    {
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = OVIPRTimeout->GetCache();
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins());
    
    for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);
        
        // Measure the channels for the current site:
        for ( piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
              !piter.End(); piter++, rpiter++ )
            {
            int     instance    = (*piter).GetInstance();
            UINT    channel     = (*piter).GetBoardChannel();
            UINT    slot        = (*piter).GetBoardSlot();
            UINT    ref_channel = (*rpiter).GetBoardChannel();
            UINT    ref_slot    = (*rpiter).GetBoardSlot();
            double  *dest       = stptr + value_dim * (*piter).GetPinIndex();
            
            // Check if both channels belong to the same slot:
            if ( slot != ref_slot )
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
            UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
            double delay         = OVIPRMeasureDelay->GetCache(instance);
            double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
            ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, 
                                                                  OVIPRMeasureVRange->GetCache(instance)); 
            
            // Start the measure:
            ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
            ovi->MeasureSetup (slot, channel, ref_channel, 
                               VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
            
            // Wait for the measurement to finish:
            STISTATUS status = ovi->WaitForMeasure (slot, timeout);
            
            // Read the result:
            int fifo_count = ovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) ? samples:
                (fifo_count > 0) ? fifo_count: 0;
            if ( read_count > value_dim )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *piter,          
                                 "Array size",           FloatS(value_dim),
                                 "Collected samples",    FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
                }
            if ( read_count > 0 )
                ovi->ReadMeasured (slot, dest, read_count);
            
            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while ( ptr < endptr )
                *ptr++ = invalid_value;
            }    
        }    
    }   

void OVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialSerial (
    const utl_IPinML& pins, FloatM2D& value)
    // Non-triggered non-differential measurement in serial mode
    {
    utl_IPinMLIter piter;
    double *stptr, *spptr;
    int value_dim = value.GetSize(1);
    double timeout = OVIPRTimeout->GetCache();
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);          
    for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
        // Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = value[*siter];
        data_ref.GetPointers(stptr, spptr);
        
        // Read the channels for the current site:
        for ( piter = pins.Begin(*siter); !piter.End(); piter++ )
            {
            int     instance = (*piter).GetInstance();
            UINT    channel  = (*piter).GetBoardChannel();
            UINT    slot     = (*piter).GetBoardSlot();
            double  *dest    = stptr + value_dim * (*piter).GetPinIndex();
            
            // Get settings:   
            UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
            double delay         = OVIPRMeasureDelay->GetCache(instance);
            double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
            ::VI_RANGES range_enum = 
                  (OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
                  ovi->GetCurrentRange (slot, 
                                        OVIPRMeasureIRange->GetCache (instance)): 
            ovi->GetMeasureVoltageRange (slot,
                                         OVIPRMeasureVRange->GetCache (instance)); 
            
            // Start the measure:
            ovi->SetMeasure (slot, channel, OVI_PR_MEASURE_SETUP::LastMeasureType,
                             range_enum);
            ovi->MeasureSetup (slot, channel, 
                               OVI_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,  
                               samples, delay, SYNCBUS_LINE_1, TRUE);
            
            // Wait for the measurement to finish:
            STISTATUS status = ovi->WaitForMeasure (slot, timeout);
            
            // Read the result:
            int fifo_count = ovi->GetFIFOCount (slot, channel);
            int read_count = (samples <= fifo_count) ? samples:
                (fifo_count > 0) ? fifo_count: 0;
            if ( read_count > value_dim )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "The array size is insufficient to store the collected samples.", 
                                 *piter,          
                                 "Array size",           FloatS(value_dim),
                                 "Collected samples",    FloatS(read_count),
                                 __FILE__, __LINE__);
                return;
                }
            if ( read_count > 0 )
                ovi->ReadMeasured (slot, dest, read_count);
            
            // Pad the destination with the invalid value:
            double *ptr = dest + read_count;
            double *endptr = dest + value_dim;
            while ( ptr < endptr )
                *ptr++ = invalid_value;
            }
        }    
    }        

void OVI_PR_READ_MEASURE_SAMPLES::MeasureDifferentialParallel (
    const utl_IPinML& pins, FloatM2D& value)
    // Non-triggered differential measurement in parallel mode
    {
    int value_dim = value.GetSize(1);
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, 
                                             UTL_GetInternalPinML (UTL_VI::GetCurrentRefPins()), slot_array, value);
    
    // Check if there are pairs of channels that belong to different slots:
    if ( slot_count < 0 )
        {
        UTL_ReportError (UTL_ERR_INVALID_PIN,
                         "The reference and measure channels must belong to the same slot.", 
                         HWTypeOVI, UTL_VOID, __FILE__, __LINE__);
        return;
        }
    
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = OVIPRTimeout->GetCache();
    for ( group_index = 0; remaining_slot_count > 0; group_index++ )
        {
        // Start the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                UINT ref_channel    = channel_data_ptr->RefChannel;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double delay         = OVIPRMeasureDelay->GetCache(instance);
                ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, 
                                                                      OVIPRMeasureVRange->GetCache(instance)); 
                
                // Start the measure:
                ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
                ovi->MeasureSetup (slot, channel, ref_channel, 
                                   VI_INTERNAL, samples, delay, SYNCBUS_LINE_1, TRUE);
                }
        
        // Finish the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int     instance    = channel_data_ptr->Instance;
                UINT    channel     = channel_data_ptr->Channel;
                UINT    slot        = slot_array[slot_index]->Slot;
                double  *dest       = channel_data_ptr->ResultPtr;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = ovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int fifo_count = ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                    (fifo_count > 0) ? fifo_count: 0;
                if ( read_count > value_dim )
                    {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                     "The array size is insufficient to store the collected samples.", 
                                     HWTypeOVI,          
                                     "Array size",           FloatS(value_dim),
                                     "Collected samples",    FloatS(read_count),
                                     __FILE__, __LINE__);
                    return;
                    }
                if ( read_count > 0 )
                    ovi->ReadMeasured (slot, dest, read_count);
                
                // Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while ( ptr < endptr )
                    *ptr++ = invalid_value;
                } 
                else if (group_index == slot_array[slot_index]->SerialChannelsCount)
                remaining_slot_count--;	// This slot is done
        }    
    }

void OVI_PR_READ_MEASURE_SAMPLES::MeasureNonDifferentialParallel (
    const utl_IPinML& pins, FloatM2D& value)
    // Non-triggered non-differential measurement in parallel mode
    {
    int value_dim = value.GetSize(1);
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Group the channels by slot:
    UTL_VIPMS_SLOT_DATA** slot_array;
    int slot_count = UTL_VIPMSGroupChannels (pins, slot_array, value);
    
    // Go through the slots as many times as neccessacy and keep track in
    // remaining_slot_count of how many slots have groups to measure:
    int remaining_slot_count = slot_count;
    int slot_index, group_index;
    double timeout = OVIPRTimeout->GetCache();
    for ( group_index = 0; remaining_slot_count > 0; group_index++ )
        {
        // Start the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int  instance       = channel_data_ptr->Instance;
                UINT channel        = channel_data_ptr->Channel;
                UINT slot           = slot_array[slot_index]->Slot;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double delay         = OVIPRMeasureDelay->GetCache(instance);
                ::VI_RANGES range_enum = 
                      (OVI_PR_MEASURE_SETUP::LastMeasureType == VI_MODE_CURRENT) ?
                      ovi->GetCurrentRange (slot, 
                                            OVIPRMeasureIRange->GetCache (instance)): 
                ovi->GetMeasureVoltageRange (slot,
                                             OVIPRMeasureVRange->GetCache (instance)); 
                
                // Start the measure:
                ovi->SetMeasure (slot, channel, OVI_PR_MEASURE_SETUP::LastMeasureType,
                                 range_enum);
                ovi->MeasureSetup (slot, channel,  
                                   OVI_PR_MEASURE_SETUP::LastMeasureType, VI_INTERNAL,
                                   samples, delay, SYNCBUS_LINE_1, TRUE);
                }
        
        // Finish the measurements for the current group on the participating slots:
        for ( slot_index = 0; slot_index < slot_count; slot_index++ )
            if ( group_index < slot_array[slot_index]->SerialChannelsCount )
                {
                UTL_VIPMS_CHANNEL_DATA *channel_data_ptr = 
                    &(slot_array[slot_index]->SerialChannels[group_index]);
                int     instance    = channel_data_ptr->Instance;
                UINT    channel     = channel_data_ptr->Channel;
                UINT    slot        = slot_array[slot_index]->Slot;
                double  *dest       = channel_data_ptr->ResultPtr;
                
                // Get settings:   
                UINT   samples       = OVIPRMeasureSamples->GetCache(instance);
                double invalid_value = OVIPRInvalidMeasureValue->GetCache (instance);
                
                // Wait for the measurement to finish:
                STISTATUS status = ovi->WaitForMeasure (slot, timeout);
                
                // Read the result:
                int fifo_count = ovi->GetFIFOCount (slot, channel);
                int read_count = (samples <= fifo_count) ? samples:
                    (fifo_count > 0) ? fifo_count: 0;
                if ( read_count > value_dim )
                    {
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                     "The array size is insufficient to store the collected samples.", 
                                     HWTypeOVI,          
                                     "Array size",           FloatS(value_dim),
                                     "Collected samples",    FloatS(read_count),
                                     __FILE__, __LINE__);
                    return;
                    }
                if ( read_count > 0 )
                    ovi->ReadMeasured (slot, dest, read_count);
                
                // Pad the destination with the invalid value:
                double *ptr = dest + read_count;
                double *endptr = dest + value_dim;
                while ( ptr < endptr )
                    *ptr++ = invalid_value;
                } 
                else if (group_index == slot_array[slot_index]->SerialChannelsCount)
                remaining_slot_count--;	// This slot is done
        }
    }   

class OVI_PR_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    OVI_PR_READ_MEASURE_COUNT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags, UTL_OVI_MAX_CHANNELS, 0 )  {}
    
    void Read (const utl_IPinML& pins,  UnsignedM1D& value)
        {
        if ( DEBUG_FLAG )	printf("OVI_PR_READ_MEASURE_COUNT I AM INSIDE THE Read  \n ");
        
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter viter (value, piter);
        for ( piter = pins.Begin() ; !piter.End() ; piter++ )
            {
            UINT channel = (*piter).GetBoardChannel();
            UINT slot    = (*piter).GetBoardSlot();
            (*viter)     = ovi->GetFIFOCount(slot, channel);
            if ( DEBUG_FLAG )
                printf("%d = ovi->GetFIFOCount (%d, %d);\n", (*viter), slot, channel);
            
            }
        }
    
};



//-----------------------------------------------------------------------------------------------------
//---------------------------                    Bandwidth                  ---------------------------
//-----------------------------------------------------------------------------------------------------

class OVI_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    OVI_PR_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
        bool isValid = true;
        if ( st.Task == UTL_VI_BANDWIDTHV_TASK )
            {
            if ( !OVIPRCompensationVType->Validate (pins, st.CompensationType) )
                return false;
            return true;    
            } else
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported compensation API", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
        
        if ( st.Task == UTL_VI_BANDWIDTH_FACTORS_TASK )
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "OVI does not support SetBandwidthFactors", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            isValid = false;
            }
        
        return isValid;
        }
    
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
        {
        if ( DEBUG_FLAG )	printf("VI_PR_BANDWIDTHV_SETUP Validate hdw type \n ");
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
        
        bool isValid = true;
        if ( st.Task == UTL_VI_BANDWIDTHV_TASK )
            {
            if ( !OVIPRCompensationVType->Validate(hw_type, st.CompensationType[pin_index]) )
                isValid =  false;
            
            if ( !OVIPRCompensationVCLoad->Validate(hw_type, st.Load[pin_index]) )
                isValid =  false;
            }
        
        if ( st.Task == UTL_VI_BANDWIDTH_FACTORS_TASK )
            {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "OVI does not support SetBandwidthFactors", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            isValid = false;
            }
        return isValid;
        }
    
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
        {
        if ( DEBUG_FLAG )	printf("VI_PR_BANDWIDTHV_SETUP Write  \n ");
        const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
        
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        utl_IPinMLIter   piter;
        utl_IREnumM1DIter compiter (st.CompensationType, piter);
        utl_IRFloatM1DIter loadviter (st.Load, piter);
        
        switch ( st.Task )
            {
            case  UTL_VI_BANDWIDTHV_TASK:
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    int instance = (*piter).GetInstance();
                    UINT channel = (*piter).GetBoardChannel();
                    UINT slot = (*piter).GetBoardSlot();
                    
                    // Replace the comp type we don't support:
                    VI_COMPENSATION_TYPE comp_type = (VI_COMPENSATION_TYPE)*compiter;
                    if ( comp_type == VI_COMP_MIN_RISE_TIME )
                        comp_type = VI_COMP_MIN_SETTLING_TIME;
                    
                    if ( !OVIPRCompensationVType->IsRedundant(instance, *compiter) && OVIPRForceType->GetCache (instance) == VI_FORCE_V )
                        {
                        // Get and convert the compensation settings:
                        VI_COMPENSATION_TYPE comp_type = OVIPRCompensationVType->GetCache(instance);
                        VI_CONTROL_MODE bandwidth = (comp_type == VI_COMP_MIN_OVERSHOOT) ? VI_LOBAND: VI_HIBAND;
                        /*
                          if(comp_type == VI_COMP_MIN_OVERSHOOT) 
                          cout << " VI_COMP_MIN_OVERSHOOT = VI_LOBAND";
                          else cout << "VI_COMP_MIN_RISE_TIME = VI_HIBAND" ;
                          cout << endl;
                        */
                        double clampMin = OVIPRIClampMin->GetCache(instance);
                        double clampMax = OVIPRIClampMax->GetCache(instance);
                        double vforce = OVIPRVForce->GetCache(instance);
                        double vrange = OVIPRVRange->GetCache(instance);
                        ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, vrange);	//figures out the range to pass into SetVoltage
                        
                        if ( DEBUG_FLAG )
                            printf("Before call to ovi cx driver: clampMin = %7.7f clampMax = %7.7f  \n", clampMin,clampMax );
                        
                        // We willl use the measure I range property to send to the legacy driver
                        double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
                        ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, storedMeasureRange);  
                        double maxmeasureIrange = ovi->RangeMaximum (measureCurrentRange); //convert to a number that i can compare to the clamp values
                        TrimClamps (clampMax, clampMin, maxmeasureIrange);
                        
                        OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                        ovi->SetVoltage (slot, channel, vforce, clampMax, clampMin, measureCurrentRange, voltageRange, bandwidth);

                        OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                        
                        }	//not redundant
                    // Update the cache. Allow update in FI mode.
                    OVIPRCompensationVType->SetCache(instance, comp_type);
                    OVIPRCompensationVCLoad->SetCache(instance, *loadviter); 
                    
                    }//piter
            }//switch
        //the bandwidth is used in the force V  statements.
        }
    
};




//-----------------------------------------------------------------------------------------------------
//----------------------------                    Connect                  ----------------------------
//-----------------------------------------------------------------------------------------------------
// indexed by UTL::VI_CONNECT_MODE
static VI_CONNECTION_MODE oviConnectModes[4] = {VI_LOCAL, VI_REMOTE, VI_REMOTE_HIZ, VI_VM/*, (VI_CONNECTION_MODE)VI_DISCONNECTED*/}; 
// indexed by UTL::VI_SWITCH_MODE
static VI_RELAY_COMMAND oviGroundSenseModes[5] = {VI_RELAY_CLOSE, VI_RELAY_OPEN, VI_RELAY_OPEN, VI_RELAY_OPEN, VI_RELAY_OPEN};

class OVI_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    OVI_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};
bool OVI_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    bool redundant = true;
    if ( DEBUG_FLAG )	printf("Inside Validate OVI_PR_CONNECT_SETUP  \n");
    
    switch ( st.Task )
        {
        case UTL_VI_DISCONNECT_TASK:
            // no param so nothing to validate
            if ( DEBUG_FLAG )	printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_DISCONNECT_TASK\n");
            break;
        case UTL_VI_CONNECT_TASK:
            if ( !oviPropertyManager->ValidateProperty(VI_PR_CONNECT_PATH, pins, (st.Path)) )
                {
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP (INVALID PROPERTY) \n");
                
                return false;
                } else
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP  st.Task == UTL_VI_CONNECT_TASK \n");
            
            if ( !oviPropertyManager->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode) )
                {
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_CONNECT_TASK (HS NOT VALID)\n");
                return false;
                } else
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_CONNECT_TASK 1");
            break;
        case UTL_VI_CONNECT_DZ_TASK:
            if ( !oviPropertyManager->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode) )
                {
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_CONNECT_TASK (LS NOT VALID)\n");
                return false;
                } else
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_CONNECT_TASK 2");
            break;
        default:
            return false;
        }
    
    return true;
    }


bool OVI_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    bool redundant = true;
    if ( DEBUG_FLAG )	printf("Inside Validate HW_TYPE OVI_PR_CONNECT_SETUP  \n");
    
    switch ( st.Task )
        {
        case UTL_VI_DISCONNECT_TASK:
            // no param so nothing to validate
            if ( DEBUG_FLAG )	printf("Inside Validate OVI_PR_CONNECT_SETUP st.Task == UTL_VI_DISCONNECT_TASK\n");
            break;
        case UTL_VI_CONNECT_TASK:
            if ( !OVIPRConnectPath->Validate(hw_type,	/*pin_index,*/ st.Path[pin_index]) ||
                 !OVIPRHSConnectMode->Validate(hw_type, st.HSMode[pin_index]) )
                {
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP (INVALID PROPERTY) \n");
                return false;
                } else
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP  st.Task == UTL_VI_CONNECT_TASK \n");
            break;
        case UTL_VI_CONNECT_DZ_TASK:
            if ( !OVIPRLSConnectMode->Validate(hw_type, st.LSMode[pin_index]) )
                {
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP (INVALID PROPERTY) \n");
                return false;
                } else
                if ( DEBUG_FLAG )
                    printf("Inside Validate OVI_PR_CONNECT_SETUP  st.Task == UTL_VI_CONNECT_TASK \n");
            break;
        default:
            return false;
        }
    
    return true;
    }


void OVI_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    if ( DEBUG_FLAG )
        printf( " Write OVI_PR_CONNECT_SETUP\n " );
    
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
    bool redundant = true;
    utl_IPinMLIter   piter;
    int ary_idx = 0;
    bool disconnect = false;
    bool connectDut = false;
    bool connectAnalog = false;
    bool isScalar = false;
    UINT pin_ary[UTL_OVI_MAX_CHANNELS];
    UINT slot_ary[UTL_OVI_MAX_CHANNELS];
    
    int instance;
    bool gateSwitchMode = true;
    VI_CONNECTION_MODE connectMode;
    VI_CONNECT_PATH path;
    double settling_time = 0;
    
    switch ( st.Task )
        {
        case  UTL_VI_DISCONNECT_TASK:
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                if ( DEBUG_FLAG )
                    printf("inside caseUTL_VI_DISCONNECT_TASK  \n" );
                instance = (*piter).GetInstance();
                UINT channel = (*piter).GetBoardChannel();
                UINT slot = (*piter).GetBoardSlot();
                if ( !OVIPRConnectPath->IsRedundant(instance, UTL::VI_DISCONNECTED) )
                    {
                    OVIPRConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
                    OVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
                    
                    pin_ary[ary_idx]  = (UINT)channel;
                    slot_ary[ary_idx] = (UINT)slot;
                    ary_idx++;
                    // Accumulate the settling time:
                    get_connect_settling_time (CONNECT_OFF, OVI_CONNECTION_FORCE_SENSE, settling_time);
                    }
                
                }
            // REVIEWME: need to make sure that the Disconnect doesn't touch the low sense
            // there was a reason this Connect was used instead of disconnect, but why?  Maybe because it was touching the low sense relay
            if ( ary_idx ) ovi->Disconnect(slot_ary, pin_ary, ary_idx);
            //ovi->Connect (slot_ary, pin_ary, ary_idx, ::VI_DISCONNECTED, VI_GATE_SWITCH);
            
            break;//UTL_VI_DISCONNECT_TASK
            
        case  UTL_VI_CONNECT_TASK:
            {
            VI_CONNECTION_MODE  legacy_hs_mode;
            ::VI_SWITCH_MODE    legacy_switch_mode;
            VI_CONNECT_MODE     hs_mode;
            UTL::VI_SWITCH_MODE switch_mode;
            VISwitchModeM1D     switch_mode_m1d;
            
            // Check to see if the connect mode and switch mode are scalar values.
            // In that case we can use the parallel legacy API.
            if ( OVIPRSwitchMode->GetScalar (pins, switch_mode_m1d) &&  st.HSMode.GetDataConfig() == SV_SCALAR_S )
                {
                // Convert the connect mode:
                hs_mode = st.HSMode.GetScalarValue();
                if ( hs_mode == VI_MODE_REMOTE )
                    legacy_hs_mode = OVI_REMOTE;
                else if ( hs_mode == VI_MODE_VM )
                    legacy_hs_mode = OVI_VM;
                else
                    legacy_hs_mode = OVI_LOCAL;
                
                // Convert the switch mode:    
                switch_mode = switch_mode_m1d.GetScalarValue();
                if ( switch_mode == VI_SWITCH_HOT )
                    legacy_switch_mode = VI_HOT_SWITCH;
                else
                    legacy_switch_mode = VI_GATE_SWITCH;
                
                // Build the channel&slot arrays and update the cache: 
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    instance = (*piter).GetInstance();
                    if ( !OVIPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                         !OVIPRConnectPath->IsRedundant (instance, VI_TO_DUT) )
                        {
                        OVIPRHSConnectMode->SetCache (instance, hs_mode);
                        OVIPRConnectPath->SetCache (instance, VI_TO_DUT);
                        
                        pin_ary[ary_idx] = (UINT)(*piter).GetBoardChannel();
                        slot_ary[ary_idx] = (UINT)(*piter).GetBoardSlot();
                        ary_idx++;
                        
                        // Accumulate the settling time:
                        get_connect_settling_time (CONNECT_ON, OVI_CONNECTION_FORCE_SENSE, settling_time);                                                
                        }
                    }
                
                // Update the HW:    
                if ( ary_idx )
                    ovi->Connect (slot_ary, pin_ary, ary_idx, legacy_hs_mode, legacy_switch_mode);
                } else // non-scalar
                {
                utl_IREnumM1DIter hsmiter (st.HSMode, piter);
                utl_IREnumM1DIter smiter  (switch_mode_m1d, piter);
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    {
                    instance = (*piter).GetInstance();
                    VI_CONNECT_MODE hs_mode = (VI_CONNECT_MODE)*hsmiter;
                    if ( !OVIPRHSConnectMode->IsRedundant (instance, hs_mode) ||
                         !OVIPRConnectPath->IsRedundant (instance, VI_TO_DUT) )
                        {
                        // Convert the connect mode:
                        if ( hs_mode == VI_MODE_REMOTE )
                            legacy_hs_mode = OVI_REMOTE;
                        else if ( hs_mode == VI_MODE_VM )
                            legacy_hs_mode = OVI_VM;
                        else
                            legacy_hs_mode = OVI_LOCAL;
                        
                        // Convert the switch mode:    
                        switch_mode = (UTL::VI_SWITCH_MODE)*smiter;
                        if ( switch_mode == VI_SWITCH_HOT )
                            legacy_switch_mode = VI_HOT_SWITCH;
                        else
                            legacy_switch_mode = VI_GATE_SWITCH;
                        
                        // Update the HW:
                        ovi->Connect ((*piter).GetBoardSlot(), (*piter).GetBoardChannel(), 
                                      legacy_hs_mode, legacy_switch_mode);  
                        
                        // Update the cache:              
                        OVIPRHSConnectMode->SetCache (instance, hs_mode);
                        OVIPRConnectPath->SetCache (instance, VI_TO_DUT);
                        
                        // Accumulate the settling time:
                        get_connect_settling_time (CONNECT_ON, OVI_CONNECTION_FORCE_SENSE, settling_time);                                              
                        }
                    }
                }	// end non-scalar
            
            break;
            }
        case  UTL_VI_CONNECT_DZ_TASK:
            if ( DEBUG_FLAG )
                printf( " In Write, UTL_VI_CONNECT_TASK \n" );
            
            utl_IREnumM1DIter lsmodeiter (st.LSMode, piter);
            
            if ( st.LSMode.GetDataConfig() == SV_SCALAR_S )
                isScalar = true;
            
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                instance = (*piter).GetInstance();
                UINT channel = (*piter).GetBoardChannel();
                UINT slot = (*piter).GetBoardSlot();
                
                VI_CONNECT_MODE const lsMode((VI_CONNECT_MODE) *lsmodeiter);
                
                if ( !OVIPRLSConnectMode->IsRedundant(instance, lsMode) )
                    {
                    if ( DEBUG_FLAG )
                        printf( " inside !redundant \n" );
                    
                    OVI_RELAY_COMMAND localGroundSense(lsMode == VI_MODE_LOCAL ? OVI_RELAY_CLOSE : OVI_RELAY_OPEN);
                    ovi->ConnectLocalGroundSense (slot, localGroundSense);	//no pin version for this api so we have to do it in the loop
                    //OVIPRLSConnectMode->SetCache (instance, lsMode); 
                    // Set the cache for all channels in that slot, because the
                    // feature is per slot:
                    int last_instance = (instance | 0x7) + 1;
                    
#if 0
            printf("  (1) instance =   %4d   slot = %4d  chan = %4d  :: last_instance = %4d \n", instance, slot, channel, last_instance);
#endif
                    
                    // cout << "Connect DZ  is slot based so set the cache for all channels in that slot.  Slot =  "<< slot << endl;
                    // cout << "instance = ";
                    for ( int i = (instance & 0xfff8); i < last_instance; i++ )
                        {
                        OVIPRLSConnectMode->SetCache (i, lsMode);
                        // cout<< " " <<  i ;
                        } 
                    // cout  << endl;
                    
                    // Accumulate the settling time:
                    get_connect_settling_time ((lsMode == VI_MODE_LOCAL) ? CONNECT_ON: CONNECT_OFF, OVI_CONNECTION_FORCE_SENSE, settling_time);
                    }//end if !redundant
                else
                    {
                    if ( DEBUG_FLAG )
                        printf("is redundant \n");
                    }
                }//end for piter
            break;//UTL_VI_CONNECT_DZ_TASK:
        }//end switch
    // Queue a settling delay:
    if ( settling_time != 0 )
        DelayManager->QueueSystemDelay (settling_time * 1e-6);
    // cout << "QueueSystemDelay = " << settling_time * 1e-6 << endl;
    }//end Write



enum OVI_ABUS_CONNECTION_ID
{
    OVI_ABUS_CONNECTION_ABUS_LOCAL,
    OVI_ABUS_CONNECTION_ABUS_REMOTE,
    OVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,
    OVI_ABUS_CONNECTION_ABUS_VM,
    OVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,
    OVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF,
    OVI_ABUS_CONNECTION_RIPPLE_DIFF
};

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_QUERY
////////////////////////////////////////////////////////////////////////////////

class OVI_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    OVI_PR_ABUS_CONNECT_QUERY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
        {}
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};

void dump_connect_query(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, const char* note)
    {
    printf ("Connect query struct: %s\n", note);
    printf ("Path: , Mode: \n");
    int s = qs.ConnectionNum.GetSize();
    
    for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
        for ( int c = 0; c < s; c++ )
            {
            int s2 = qs.ConnectionPoints.GetSize(2);
            printf ("ConnectionNum[Site %d][%d] = %d\n",int(*siter), c, qs.ConnectionNum[*siter][c]);
            for ( int c2 = 0; c2 < s2; c2++ )
                {
                printf ("\tConnectionID[Site %d][%d][%d] = %d   ",int(*siter), c, c2,
                        qs.ConnectionID[*siter][c][c2]);
                printf ("ConnectionPoints[Site %d][%d][%d] = 0X%0X\n",int(*siter), c, c2,
                        qs.ConnectionPoints[*siter][c][c2]);
                
                }
            }
        }
    }


void OVI_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
    {
    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;
    
    // Validate the path. We will do the validation here since this is a
    // Read property and the Validate method is not called. 
    if ((query.Path != SYS_PATH_INSTRUMENT) && ( query.Path != SYS_PATH_RIPPLE ))
    {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",  
                        *(oviPropertyManager->GetCurrentPins()), NO_SITES, 
                        "Path", query.Path, __FILE__, __LINE__); 
        return;
        }
    
    // The instrument supports 3 connections (ABUS, CALBUS LF, and CALBUS).
    utl_IPinMLIter piter;
    for ( piter = pins.Begin(); !piter.End(); piter++ )
        {
        int      instance  = (*piter).GetInstance();
        UINT     slot      = (*piter).GetBoardSlot();
        int      channel   = (*piter).GetBoardChannel();
        int  	 pin_index = (*piter).GetPinIndex();
        SITE 	 site = (*piter).GetSite();
        
        if ( query.Path == SYS_PATH_INSTRUMENT )
            {
            
            // Since Abus - Abus is preferred.  Abus connections listed first.
            if ((channel == 1) || (channel == 2))
                {
                switch (query.Mode)
                    {
                    case SYS_VI_MODE_LOCAL:
                        {
                        query.ConnectionNum[site][pin_index] = 3;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_1: UTL_ABUS_3;
                        query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_ABUS_LOCAL;
                        query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pin_index][1] 		= OVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pin_index][2] 	= UTL_CALBUS_HF;
                        query.ConnectionID[site][pin_index][2] 		= OVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        }
                        break;
                        
                    case SYS_VI_MODE_REMOTE:
                        {
                        query.ConnectionNum[site][pin_index] = 1;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
                        query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_ABUS_REMOTE;
                        }
                        break;
                        
                    case SYS_VI_MODE_REMOTE_HIZ:
                        {
                        query.ConnectionNum[site][pin_index] = 1;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_12: UTL_ABUS_34;
                        query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ;
                        }
                        break;
                        
                    case SYS_VI_MODE_VM:
                        {
                        query.ConnectionNum[site][pin_index] = 1;
                        query.ConnectionPoints[site][pin_index][0] 	= (channel == 1) ? UTL_ABUS_2: UTL_ABUS_4;
                        query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_ABUS_VM;
                        }
                        break;
                        
                    default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                        "Invalid connect mode specified",  
                                        *(oviPropertyManager->GetCurrentPins()), NO_SITES, 
                                        "Mode", query.Mode, __FILE__, __LINE__); 
                    }
                }        
            // Channels other than 1 or 2 can only use cal bus and support only local
            else 
                {
                switch (query.Mode)
                    {
                    case SYS_VI_MODE_LOCAL:
                        {
                        query.ConnectionNum[site][pin_index] = 2;
                        query.ConnectionPoints[site][pin_index][0] 	= UTL_CALBUS_HF | UTL_CALBUS_LF;
                        query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
                        query.ConnectionPoints[site][pin_index][1] 	= UTL_CALBUS_HF;
                        query.ConnectionID[site][pin_index][1] 		= OVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
                        }
                        break;
                        
                    default:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                        "Invalid connect mode; only valid in channels 1 and 2",  
                                        *(oviPropertyManager->GetCurrentPins()), NO_SITES, 
                                        "Mode", query.Mode, __FILE__, __LINE__); 
                    }
                }        
            }
        else  // query.Path = SYS_PATH_RIPPLE  (Validated above)
            {
            switch (query.Mode)
                {
                case SYS_VI_MODE_DIFF:
                    {
                    query.ConnectionNum[site][pin_index] = 1;
                    query.ConnectionPoints[site][pin_index][0] 	= UTL_ABUS_3 | UTL_ABUS_4;
                    query.ConnectionID[site][pin_index][0] 		= OVI_ABUS_CONNECTION_RIPPLE_DIFF;
                    break;
                    } 
                default:
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                                    "Invalid ripple mode. Only SYS_VI_MODE_DIFF is supported.",  
                                    *(oviPropertyManager->GetCurrentPins()), NO_SITES, 
                                    "Mode", query.Mode, __FILE__, __LINE__); 
                }
            }
        }
    }





////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class OVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    OVI_PR_ABUS_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML (propertyId, usageFlags)
        {}
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};


void OVI_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    double settling_time = 0;
    int num_pins = pins.GetNumPins();
    switch ( setup.Task )
        {
        case UTL_ABUS_CONNECT_TASK:
            {
            utl_IPinMLIter          piter;
            utl_IRUnsignedM1DIter   iditer (setup.ConnectionID, piter);
            
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int     instance = (*piter).GetInstance();
                UINT    slot     = (*piter).GetBoardSlot();
                int     channel  = (*piter).GetBoardChannel();
                
                // Convert the switch mode:    
                ::VI_SWITCH_MODE    legacy_switch_mode;
                UTL::VI_SWITCH_MODE switch_mode =
                    OVIPRSwitchMode->GetCache(instance);
                if ( switch_mode == VI_SWITCH_HOT )
                    legacy_switch_mode = VI_HOT_SWITCH;
                else
                    legacy_switch_mode = VI_GATE_SWITCH;
                
                // Call the legacy to connect and update the cache:
                switch ( *iditer )
                    {
                    case OVI_ABUS_CONNECTION_ABUS_LOCAL:
                        {
                        ovi->ConnectAnalog (slot, channel, VI_LOCAL, legacy_switch_mode);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
		                OVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
                        break;
                        }
                    case OVI_ABUS_CONNECTION_ABUS_REMOTE:
                        {
                        ovi->ConnectAnalog (slot, channel, VI_REMOTE, legacy_switch_mode);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_REMOTE);
		                OVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
                        break;
                        }
                    case OVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ:
                        {
                        ovi->ConnectAnalog (slot, channel, VI_REMOTE_HIZ, legacy_switch_mode);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_REMOTE_HIZ);
		                OVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
                        break;
                        }
                    case OVI_ABUS_CONNECTION_ABUS_VM:
                        {
                        ovi->ConnectAnalog (slot, channel, VI_VM, legacy_switch_mode);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_VM);
                        break;
                        }
                    case OVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                        {
                        // Switch DZ to local and connect to CALLF path:
                        ovi->ConnectLocalGroundSense (slot, OVI_RELAY_CLOSE); 
                        
                        // Set the cache for all channels in that slot, because the
                        // feature is per slot:
                        int last_instance = (instance | 0xf) + 1;

#if 0
            printf("  (2) instance =   %4d   slot = %4d  chan = %4d  :: last_instance = %4d \n", instance, slot, channel, last_instance);
#endif

                        for ( int i = (instance & 0xfff0); i < last_instance; i++ )
                            OVIPRLSConnectMode->SetCache (i, VI_MODE_LOCAL); 
                        
                        // Accumulate the settling time:
                        // get_connect_settling_time (CONNECT_STATE state, OVI_CONNECTION_TYPE type, double& accumulated_time)
                        get_connect_settling_time (CONNECT_ON, OVI_CONNECTION_FORCE_SENSE,  settling_time);                                             
                        
                        // Connect to CAL HF path:
                        ovi->SetRelays (slot, channel, OVI_RELAY_CLOSE,
                                        OVI_RELAY_CALIBRATION);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
		                OVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
                        break;
                        }    
                    case OVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                        {
                        ovi->SetRelays (slot, channel, OVI_RELAY_CLOSE,
                                        OVI_RELAY_CALIBRATION);
                        OVIPRHSConnectMode->SetCache (instance, VI_MODE_LOCAL);
		                OVIPRConnectPath->SetCache (instance, VI_TO_ABUS);
                        break;
                        }
                    case OVI_ABUS_CONNECTION_RIPPLE_DIFF:
                        {
                        if (OVIPRRippleMode->GetCache(instance) == VI_RIPPLE_INVERTED)
                            ovi->ConnectModulation(slot, channel, OVI_INVERTED);
                        else 
                            ovi->ConnectModulation(slot, channel, OVI_NORMAL);

                        OVIPRRipplePath->SetCache (instance, VI_RIPPLE_TO_ABUS_DIFF );
                        break;
                        }
                   }
                
                // Accumulate the settling time:
                // get_connect_settling_time (CONNECT_STATE state, OVI_CONNECTION_TYPE type, double& accumulated_time)	
                get_connect_settling_time ( CONNECT_ON, OVI_CONNECTION_ABUS, settling_time);                                                
                }   
            break;    
            }
        case UTL_ABUS_DISCONNECT_TASK:
            {
            // Call the disconnect property:
            VIConnectPathM1D pathM1D (num_pins, UTL::VI_DISCONNECTED);
            VIConnectModeM1D modeM1D (num_pins, VI_MODE_LOCAL);
            oviPropertyManager->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                                              UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, 
                                                                     pathM1D, modeM1D, UTL_VOID));
            
            // Disconnect from cal bus and switch the DZ if necessary:
            utl_IPinMLIter          piter;
            utl_IRUnsignedM1DIter   iditer (setup.ConnectionID, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int     instance = (*piter).GetInstance();
                UINT    slot     = (*piter).GetBoardSlot();
                int     channel  = (*piter).GetBoardChannel();
                
                switch ( *iditer )
                    {
                    case OVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
                        {
                        // Switch DZ to remote:
                        ovi->ConnectLocalGroundSense (slot, OVI_RELAY_OPEN); 
                        
                        // Set the cache for all channels in that slot, because the
                        // feature is per slot:
                        int last_instance = (instance | 0xf) + 1;

#if 0
            printf("  (3) instance =   %4d   slot = %4d  chan = %4d  :: last_instance = %4d \n", instance, slot, channel, last_instance);
#endif

                        for ( int i = (instance & 0xfff0); i < last_instance; i++ )
                            OVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE); 
                        
                        // Accumulate the settling time:
                        // get_connect_settling_time (CONNECT_STATE state, OVI_CONNECTION_TYPE type, double& accumulated_time)	
                        get_connect_settling_time (CONNECT_OFF, OVI_CONNECTION_FORCE_SENSE,  settling_time);                                                
                        
                        // Disconnect the CAL HF path. The HSmode and path cache were
                        // updated by the disconnect property above.
                        ovi->SetRelays (slot, channel, OVI_RELAY_OPEN,
                                        OVI_RELAY_CALIBRATION);
                        
                        // Accumulate the settling time:
                        
                        get_connect_settling_time (CONNECT_OFF, OVI_CONNECTION_ABUS, settling_time);                                                
                        break;
                        }    
                    case OVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
                        {
                        // Disconnect for CAL HF. The HSmode and path cache were
                        // updated by the disconnect property above.
                        ovi->SetRelays (slot, channel, OVI_RELAY_OPEN,
                                        OVI_RELAY_CALIBRATION);
                        
                        // Accumulate the settling time:
                        get_connect_settling_time (CONNECT_OFF, OVI_CONNECTION_ABUS, settling_time);                                                
                        break;
                        }
                    case OVI_ABUS_CONNECTION_RIPPLE_DIFF:
                        {
                        ovi->DisconnectModulation(slot, channel);
                        OVIPRRipplePath->SetCache (instance, VI_RIPPLE_DISCONNECTED );

                        // Accumulate the settling time:
                        get_connect_settling_time (CONNECT_OFF, OVI_CONNECTION_ABUS, settling_time);  
                        break;
                        }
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
    if ( settling_time != 0 )
        DelayManager->QueueSystemDelay (settling_time * 1e-6); //us -> s
    
    }

//-----------------------------------------------------------------------------------------------------
//---------------------------                    Default Bandwidth                 --------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
{
public:   
    OVI_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    
    void Write (const utl_IPinML& pins, const int& value) 
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        bool redundant = true;
        utl_IPinMLIter   piter;
        
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            int instance = (*piter).GetInstance();
            UINT channel = (*piter).GetBoardChannel();
            UINT slot = (*piter).GetBoardSlot();
            if ( !OVIPRCompensationVType->IsRedundant(instance, VI_COMP_MIN_OVERSHOOT) && OVIPRForceType->GetCache (instance) == VI_FORCE_V )
                {
                VI_CONTROL_MODE bandwidth = VI_LOBAND;
                
                double clampMin = OVIPRIClampMin->GetCache(instance);
                double clampMax = OVIPRIClampMax->GetCache(instance);
                double vforce = OVIPRVForce->GetCache(instance);
                double vrange = OVIPRVRange->GetCache(instance);
                ::VI_RANGES voltageRange = ovi->GetVoltageRange(slot, vrange);	//figures out the range to pass into SetVoltage
                
                if ( DEBUG_FLAG )
                    printf("inside OVI_PR_DEFAULT_BANDWIDTH Write Before call to ovi cx driver: clampMin = %7.7f clampMax = %7.7f  \n", clampMin,clampMax );
                // We will use the measure I range property to send to the legacy driver
                double storedMeasureRange = OVIPRMeasureIRange->GetCache(instance);
                ::VI_RANGES measureCurrentRange = ovi->GetCurrentRange(slot, storedMeasureRange);  
                
                OVIStoreOriginalChannelState(slot, channel-1); // SPR 161669

                ovi->SetVoltage (slot, channel, vforce, clampMax, clampMin, measureCurrentRange, voltageRange, bandwidth);

                OVIStoreChannelStateUpdate(slot, channel-1); // SPR 161669
                
                }	//not redundant
            OVIPRCompensationVType->SetCache(instance, VI_COMP_MIN_OVERSHOOT );
            OVIPRCompensationVCLoad->SetCache (instance, 0);
            }//piter
        
        }
};

bool OVI_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, 
                                     const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    utl_IPinMLIter piter;
    
    utl_IRFloatM1DIter  rangeiter    (st.Range, piter);
    
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_START_TASK:
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if ( !oviPropertyManager->GetProgramRunning() )
                {
                utl_IPinMLIter piter;
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    OVIPRMeasureType->SetCache (
                        (*piter).GetInstance(), meas_type);
                }
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty ((meas_type == VI_MEASURE_V) ? 
                                                        VI_PR_MEASURE_VRANGE: VI_PR_MEASURE_IRANGE, pins, st.Range) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay) )
                return false;
            
            return true;
            }
            
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if ( !oviPropertyManager->GetProgramRunning() )
                {
                utl_IPinMLIter piter;
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    OVIPRMeasureType->SetCache (
                        (*piter).GetInstance(), meas_type);
                }
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode) )
                return false;
            
            return true;    
            }
            
        case UTL_VI_MEASURE_START_DIFF_TASK:
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_VDIFF )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if ( !oviPropertyManager->GetProgramRunning() )
                {
                utl_IPinMLIter piter;
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    OVIPRMeasureType->SetCache (
                        (*piter).GetInstance(), meas_type);
                }
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples) )
                return false;
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay) )
                return false;
            
            return true;
            }
            
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
            {
            if ( pins.GetNumPins() != st.RefPins.GetNumPins() )
                {
                UTL_ReportError (UTL_ERR_INVALID_PIN, 
                                 "The reference pin group must be of the same length as the measure pin group.", 
                                 st.RefPins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
                }
            
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_VDIFF )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 HWTypeOVI, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            // Save the value in data-entry mode because we are not calling 
            // the prop man to validate this parameter:
            if ( !oviPropertyManager->GetProgramRunning() )
                {
                utl_IPinMLIter piter;
                for ( piter = pins.Begin(); !piter.End(); piter++ )
                    OVIPRMeasureType->SetCache (
                        (*piter).GetInstance(), meas_type);
                }
            
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_MODE, pins, st.MeasMode) )
                return false;
            
            return true;    
            }
            
        case UTL_VI_MEASURE_VRANGE_TASK:
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_VRANGE, pins, st.Range) )
                return false;
            return true;
            
        case UTL_VI_MEASURE_IRANGE_TASK:
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_IRANGE, pins, st.Range) )
                return false;
            return true;
        case UTL_VI_MEASURE_SAMPLES_TASK:
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_SAMPLES, pins, st.Samples) )
                return false;
            return true;
            
        case UTL_VI_MEASURE_DELAY_TASK:
            if ( !oviPropertyManager->ValidateProperty (VI_PR_MEASURE_DELAY, pins, st.Delay) )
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

bool OVI_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, 
                                     const UTL_GENERIC_STRUCT& value) const
    {
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_START_TASK:
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 hw_type, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            
            if ( !OVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]) )
                return false;
            
            if ( meas_type == VI_MEASURE_I )
                {
                if ( !OVIPRMeasureIRange->Validate (hw_type, st.Range[pin_index]) )
                    return false;
                } else
                if ( !OVIPRMeasureVRange->Validate (hw_type, st.Range[pin_index]) )
                    return false;
            
            if ( !OVIPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]) )
                return false;
            
            if ( !OVIPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]) )
                return false;
            
            return true;
            }
            
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 hw_type, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            
            if ( !OVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]) )
                return false;
            
            return true;
            }
            
        case UTL_VI_MEASURE_START_DIFF_TASK:  
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_VDIFF )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 hw_type, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            
            if ( !OVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]) )
                return false;
            
            if ( !OVIPRMeasureVRange->Validate (hw_type, st.Range[pin_index]) )
                return false;
            
            if ( !OVIPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]) )
                return false;
            
            if ( !OVIPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]) )
                return false;
            
            return true;
            }
            
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:  
            {
            const VI_MEASURE_TYPE meas_type = st.MeasType;
            if ( meas_type != VI_MEASURE_VDIFF )
                {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                                 "Invalid measurement type", 
                                 hw_type, "Value", st.MeasType,
                                 __FILE__, __LINE__);
                return false;
                }
            
            if ( !OVIPRMeasureMode->Validate (hw_type, st.MeasMode[pin_index]) )
                return false;
            
            return true;
            }
            
        case UTL_VI_MEASURE_VRANGE_TASK:
            if ( !OVIPRMeasureVRange->Validate (hw_type, st.Range[pin_index]) )
                return false;
            return true;    
            
        case UTL_VI_MEASURE_IRANGE_TASK:
            if ( !OVIPRMeasureIRange->Validate (hw_type, st.Range[pin_index]) )
                return false;
            return true;    
            
        case UTL_VI_MEASURE_SAMPLES_TASK:
            if ( !OVIPRMeasureSamples->Validate (hw_type, st.Samples[pin_index]) )
                return false;
            return true;    
            
        case UTL_VI_MEASURE_DELAY_TASK:
            if ( !OVIPRMeasureDelay->Validate (hw_type, st.Delay[pin_index]) )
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


void OVI_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, 
                                         const UTL_VI_MEASURE_SETUP_STRUCT& st)
    // The start-measure task is isolated here for readability.                                          
    {
    utl_IPinMLIter piter;
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));
    
    utl_IRUnsignedM1DIter   smiter (st.Samples,  piter);
    utl_IRFloatM1DIter      diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
    VI_MEASURE_TYPE         meas_type = st.MeasType;
    VI_CHANNEL_MODE         meas_type_enum;	// legacy enum
    ::VI_MEASURE_MODE       trigger_mode;		// legacy enum
    int                     trigger_line;
    
    for ( piter = pins.Begin(); !piter.End(); piter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        
        // Check if there is a measurement for the slot already:
        if ( slot_in_use[slot] )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Attempt to start more than one measurement per board", 
                             (*piter), UTL_VOID, __FILE__, __LINE__);
            return;           
            }
        
        unsigned samples = *smiter;
        double   delay   = *diter;
        
        // Check if there is enough space in the FIFO:
        if ( ovi->GetSetupSampleCount(slot) + samples > UTL_OVI_MAX_SAMPLES )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*piter), 
                             "Available memory", IntS(UTL_OVI_MAX_SAMPLES - ovi->GetSetupSampleCount(slot)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
            }
        
        // Update the measure range:
        if ( meas_type == VI_MEASURE_I )
            {
            // Update the HW and cache:
            OVI_PR_FORCEV_SETUP::SetIRange (slot, channel, instance, *riter);
            
            // Legacy measure type:
            meas_type_enum = VI_MODE_CURRENT;
            
            ::VI_RANGES range_enum = ovi->GetCurrentRange (slot, 
                                                           OVIPRMeasureIRange->GetCache (instance)); 
            
            // Update the shadow:
            ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
            } else
            {
            ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, *riter); 
            double range = ovi->MVRangeMaximum (range_enum); 
            
            // Legacy measure type:
            meas_type_enum = VI_MODE_VOLTAGE;
            
            // Update the shadow:
            ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
            
            // Update the cache:
            OVIPRMeasureVRange->SetCache (instance, range);  
            }
        
        // Determine the trigger mode and line:
        if ( OVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = OVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
            } else if ( OVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_SYNC;
            trigger_line = OVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
            } else
            {
            trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
            }
        
        // Start the measurement:
        ovi->MeasureSetup (slot, channel, meas_type_enum, trigger_mode, samples, 
                           delay, (SYNCBUS_LINE)trigger_line, false);
        
        // Mark the slot as used:
        slot_in_use[slot] = true;    
        
        // Update the cache:
        OVIPRMeasureSamples->SetCache (instance, samples);
        OVIPRMeasureDelay->SetCache (instance, delay);
        OVIPRMeasureMode->SetCache (instance, *mditer);
        OVIPRMeasureType->SetCache (instance, meas_type);
        }
    
    // Save these for the read:
    LastMeasureType = meas_type_enum;
    LastMeasureStarted = true;
    }                                          

void OVI_PR_MEASURE_SETUP::StartMeasureDiff (const utl_IPinML& pins, 
                                             const UTL_VI_MEASURE_SETUP_STRUCT& st)
    // The start-measure-diff task is isolated here for readability.                                          
    {
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter   smiter (st.Samples,  piter);
    utl_IRFloatM1DIter      diter  (st.Delay,    piter);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    utl_IRFloatM1DIter      riter  (st.Range, piter);
    ::VI_MEASURE_MODE       trigger_mode;		// legacy enum
    int                     trigger_line;
    
    // Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);
    
    for ( piter = pins.Begin(), rpiter = ref_pins.Begin(); 
          !piter.End(); piter++, rpiter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        UINT ref_channel  = (*rpiter).GetBoardChannel();
        UINT ref_slot     = (*rpiter).GetBoardSlot();
        
        // Check if both channels belong to the same slot:
        if ( slot != ref_slot )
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
        if ( slot_in_use[slot] )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Attempt to start more than one measurement per board", 
                             (*piter), UTL_VOID, __FILE__, __LINE__);
            return;           
            }
        
        unsigned samples = *smiter;
        double   delay   = *diter;
        
        // Check if there is enough space in the FIFO:
        if ( ovi->GetSetupSampleCount(slot) + samples > UTL_OVI_MAX_SAMPLES )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*piter), 
                             "Available memory", IntS(UTL_OVI_MAX_SAMPLES - ovi->GetSetupSampleCount(slot)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
            }
        
        // Update the measure range:
        ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, *riter); 
        double range = ovi->MVRangeMaximum (range_enum); 
        ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
        
        // Determine the trigger mode and line:
        if ( OVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = OVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
            } else if ( OVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_SYNC;
            trigger_line = OVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
            } else
            {
            trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
            }
        
        // Start the measurement:
        ovi->MeasureSetup (slot, channel, ref_channel, trigger_mode, samples, 
                           delay, (SYNCBUS_LINE)trigger_line, false);
        
        // Mark the slot as used:
        slot_in_use[slot] = true;    
        
        // Update the cache:
        OVIPRMeasureVRange->SetCache (instance, range);  
        OVIPRMeasureSamples->SetCache (instance, samples);
        OVIPRMeasureDelay->SetCache (instance, delay);
        OVIPRMeasureMode->SetCache (instance, *mditer);
        OVIPRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
        }
    
    // Save these for the read:
    LastMeasureType = VI_MODE_DIFFERENTIAL;
    LastMeasureStarted = true;
    }                                          

void OVI_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, 
                                               const UTL_VI_MEASURE_SETUP_STRUCT& st)
    // The start-atomic-measure task is isolated here for readability.                                          
    {
    utl_IPinMLIter piter;
    
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    utl_IREnumM1DIter       mditer (st.MeasMode, piter);
    VI_MEASURE_TYPE         meas_type = st.MeasType;
    VI_CHANNEL_MODE         meas_type_enum;	// legacy enum
    ::VI_MEASURE_MODE       trigger_mode;		// legacy enum
    int                     trigger_line;
    
    for ( piter = pins.Begin(); !piter.End(); piter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        
        // Check if there is a measurement for the slot already:
        if ( slot_in_use[slot] )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Attempt to start more than one measurement per board", 
                             (*piter), UTL_VOID, __FILE__, __LINE__);
            return;           
            }
        
        unsigned  samples = OVIPRMeasureSamples->GetCache (instance);
        double    delay   = OVIPRMeasureDelay->GetCache (instance);
        
        // Check if there is enough space in the FIFO:
        if ( ovi->GetSetupSampleCount(slot) + samples > UTL_OVI_MAX_SAMPLES )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*piter), 
                             "Available memory", IntS(UTL_OVI_MAX_SAMPLES - ovi->GetSetupSampleCount(slot)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
            }
        
        // Update the measure range if it's MV. MI is updated by its
        // own task.
        if ( meas_type == VI_MEASURE_I )
            {
            // Legacy measure type:
            meas_type_enum = VI_MODE_CURRENT;
            
            ::VI_RANGES range_enum = ovi->GetCurrentRange (slot, 
                                                           OVIPRMeasureIRange->GetCache (instance)); 
            
            // Update the shadow:
            ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
            } else
            {
            ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot,
                                                                  OVIPRMeasureVRange->GetCache (instance)); 
            
            // Legacy measure type:
            meas_type_enum = VI_MODE_VOLTAGE;
            
            // Update the shadow:
            ovi->SetMeasure (slot, channel, meas_type_enum, range_enum);
            }
        
        // Determine the trigger mode and line:
        if ( OVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = OVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
            } else if ( OVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_SYNC;
            trigger_line = OVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
            } else
            {
            trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
            }
        
        // Start the measurement:
        ovi->MeasureSetup (slot, channel, meas_type_enum, trigger_mode, samples,
                           delay, (SYNCBUS_LINE)trigger_line, false);
        
        // Mark the slot as armed:
        slot_in_use[slot] = true;    
        
        // Update the cache:
        OVIPRMeasureMode->SetCache (instance, *mditer);
        OVIPRMeasureType->SetCache (instance, meas_type);
        }
    
    // Save these for the read:
    LastMeasureType = meas_type_enum;
    LastMeasureStarted = true;
    }                                          

void OVI_PR_MEASURE_SETUP::StartAtomicMeasureDiff (const utl_IPinML& pins, 
                                                   const UTL_VI_MEASURE_SETUP_STRUCT& st)
    // The start-atomic-measure-diff task is isolated here for readability.                                          
    {
    // Will store here an indication if we have 
    // started a measurement on a given slot in order to
    // prevent the user from starting multiple channels 
    // per board.
    bool slot_in_use [OEM_TOTAL_SLOTS];
    bzero (slot_in_use, sizeof(slot_in_use));
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    utl_IPinMLIter piter;
    utl_IREnumM1DIter mditer (st.MeasMode, piter);
    ::VI_MEASURE_MODE trigger_mode;		// legacy enum
    int               trigger_line;
    
    // Ref pins and iterator:
    utl_IPinMLIter rpiter;
    utl_IPinML ref_pins = UTL_GetInternalPinML (st.RefPins);
    
    for ( piter = pins.Begin(), rpiter = ref_pins.Begin(); 
          !piter.End(); piter++, rpiter++ )
        {
        int  instance = (*piter).GetInstance();
        UINT channel  = (*piter).GetBoardChannel();
        UINT slot     = (*piter).GetBoardSlot();
        UINT ref_channel  = (*rpiter).GetBoardChannel();
        UINT ref_slot     = (*rpiter).GetBoardSlot();
        
        // Check if both channels belong to the same slot:
        if ( slot != ref_slot )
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
        if ( slot_in_use[slot] )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Attempt to start more than one measurement per board", 
                             (*piter), UTL_VOID, __FILE__, __LINE__);
            return;           
            }
        
        unsigned  samples = OVIPRMeasureSamples->GetCache (instance);
        double    delay   = OVIPRMeasureDelay->GetCache (instance);
        
        // Check if there is enough space in the FIFO:
        if ( ovi->GetSetupSampleCount(slot) + samples > UTL_OVI_MAX_SAMPLES )
            {
            UTL_ReportError (UTL_ERR_INVALID_PIN, 
                             "Insufficient measure memory (shared per board)", 
                             (*piter), 
                             "Available memory", IntS(UTL_OVI_MAX_SAMPLES - ovi->GetSetupSampleCount(slot)),
                             "Requested samples", IntS(samples), 
                             __FILE__, __LINE__);
            return;           
            }
        
        // Update the measure range:
        ::VI_RANGES range_enum = ovi->GetMeasureVoltageRange (slot, 
                                                              OVIPRMeasureVRange->GetCache (instance)); 
        ovi->SetMeasure (slot, channel, VI_MODE_DIFFERENTIAL, range_enum);
        
        // Determine the trigger mode and line:
        if ( OVIPRMeasureTrigStatusStart->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_ASYNC_TRIGGER;
            trigger_line = OVIPRMeasureTrigSyncRefLineStart->GetCache(instance);
            } else if ( OVIPRMeasureTrigStatusStep->GetCache(instance) == CONNECT_ON )
            {
            trigger_mode = VI_SYNC;
            trigger_line = OVIPRMeasureTrigSyncRefLineStep->GetCache(instance);
            } else
            {
            trigger_mode = VI_INTERNAL;
            trigger_line = SYNCBUS_LINE_1;
            }
        
        ovi->MeasureSetup (slot, channel, ref_channel, trigger_mode, samples, 
                           delay, (SYNCBUS_LINE)trigger_line, false);
        
        // Mark the slot as armed:
        slot_in_use[slot] = true;    
        
        // Update the cache:
        OVIPRMeasureMode->SetCache (instance, *mditer);
        OVIPRMeasureType->SetCache (instance, VI_MEASURE_VDIFF);
        }
    
    // Save these for the read:
    LastMeasureType = VI_MODE_DIFFERENTIAL;
    LastMeasureStarted = true;
    }                                          

void OVI_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, 
                                  const UTL_GENERIC_STRUCT& value) 
    {
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
    StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
    switch ( st.Task )
        {
        case UTL_VI_MEASURE_VRANGE_TASK:
            {
            // Convert the range ans save it in the cache:
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter riter (st.Range, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                int instance    = (*piter).GetInstance();
                UINT slot       = (*piter).GetBoardSlot();
                double range    = ovi->MVRangeMaximum (
                    ovi->GetMeasureVoltageRange (slot, (*riter))); 
                OVIPRMeasureVRange->SetCache (instance, range);
                }
            break;
            }
        case UTL_VI_MEASURE_IRANGE_TASK:
            {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter riter (st.Range, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                OVI_PR_FORCEV_SETUP::SetIRange (
                    (*piter).GetBoardSlot(), 
                    (*piter).GetBoardChannel(), 
                    (*piter).GetInstance(), *riter);
            
            break;
            }
        case UTL_VI_MEASURE_SAMPLES_TASK:
            {
            utl_IPinMLIter piter;
            utl_IRUnsignedM1DIter smiter (st.Samples, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                OVIPRMeasureSamples->SetCache ((*piter).GetInstance(), *smiter);
            break;
            }
        case UTL_VI_MEASURE_DELAY_TASK:
            {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter diter (st.Delay, piter);
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                OVIPRMeasureDelay->SetCache ((*piter).GetInstance(), *diter);
            break;
            }
        case UTL_VI_MEASURE_VAVERAGE_TASK:
            {
            // Just save the mode and the measure type. 
            // The actual measurement will be done by the read property.
            utl_IPinMLIter piter;
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_V);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_AVERAGE);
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
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_V);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_SAMPLES);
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
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_VDIFF);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_AVERAGE);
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
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_VDIFF);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_SAMPLES);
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
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_I);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_AVERAGE);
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
            for ( piter = pins.Begin(); !piter.End(); piter++ )
                {
                OVIPRMeasureType->SetCache ((*piter).GetInstance(), VI_MEASURE_I);
                OVIPRMeasureMode->SetCache ((*piter).GetInstance(), VI_MEASURE_SAMPLES);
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


//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Init                    ----------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    OVI_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
    
    void Write (const utl_IPinML& pins, const int& value) 
        {
        utl_IPinMLIter   piter;
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            int instance = (*piter).GetInstance();
            UINT channel = (*piter).GetBoardChannel();
            UINT slot = (*piter).GetBoardSlot();
            
            OVIPRMeasureVRange->SetCache (instance, OVI_MAX_VOLTAGE );
            
            // // Update the measure range and the cache:  ***************************
            OVI_PR_FORCEV_SETUP::SetIRange(slot, channel, instance, OVI_MAX_CURRENT);
            OVIPRMeasureIRange->SetCache (instance, OVI_MAX_CURRENT );
            OVIPRMeasureSamples->SetCache (instance, 1 );
            OVIPRMeasureDelay->SetCache (instance, SAMPLE_PERIOD_MINIMUM );	 //minimum constraint
            OVIPRInvalidMeasureValue->SetCache (instance, UTL_FAIL_VALUE );
            //Filter type is ignored by the ovi so it will always be set to VI_FILTER_LOW_PASS
            //OVIPRMeasureFilterMode->SetCache (instance, UTL::VI_MEASURE_FILTER_OFF);
            }
        if ( DEBUG_FLAG )
            printf("measure init  \n ");
        }
    
};



//-----------------------------------------------------------------------------------------------------
//---------------------------                    OVI WAIT                   ---------------------------
//-----------------------------------------------------------------------------------------------------

class OVI_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:   
    OVI_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags,UTL_OVI_MAX_CHANNELS, false ) {}
    
    void Read (const utl_IPinML& pins, BoolM1D& value) 
        {
        BOOL fifoWaitedFor [OEM_TOTAL_SLOTS];
        memset (fifoWaitedFor, 0, sizeof (fifoWaitedFor));
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        utl_IPinMLIter piter;
        STISTATUS status = STISTATUS_ERROR;         
        double timeout (OVIPRTimeout->GetCache());   
        
        utl_IRWBoolM1DIter viter (value, piter);
        
        for ( piter = pins.Begin() ; !piter.End() ; piter++ )
            {
            UINT slot       = (*piter).GetBoardSlot();
            int  instance   = (*piter).GetInstance();
            UINT samples    = OVIPRMeasureSamples->GetCache(instance);
            
            if ( !fifoWaitedFor [slot] )
                {
                
                status = ovi->WaitForFifoCount (slot, samples, timeout);
                fifoWaitedFor[slot] = TRUE;
                
                if ( DEBUG_FLAG )	printf("%d = ovi->WaitForFifoCount (%d, %d, %lf);\n", status, slot, samples, timeout);
                }
            (*viter) = (status == STISTATUS_ERROR);
            }
        }
};

//-----------------------------------------------------------------------------------------scgux
//------------
//-------------------------                  OVI READ ALARMS                 ---------------------------
//-----------------------------------------------------------------------------------------------------


class OVI_PR_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
public:   
    OVI_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): 
    	UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}
    
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        bool slot_read [OEM_TOTAL_SLOTS];
        bzero (slot_read, sizeof(slot_read));
        
        UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
        int alarmToClear = st.AlarmsToClear;
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (st.Alarms, piter);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            UINT channel    = (*piter).GetBoardChannel();
            UINT slot       = (*piter).GetBoardSlot();
            int  alarms     = 0;
            VI_ALARM_STATE clamp_state = ovi->ClampAlarms(slot, channel);
            if ( clamp_state & VI_ALARM_POSITIVE )
                alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
            if ( clamp_state & VI_ALARM_NEGATIVE )
                alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;
            if ( ovi->TemperatureAlarms(slot, channel) )
                alarms |= VI_ALARM_TEMP;
            *viter = alarms;
            slot_read[slot] = true;
            }
        
        // Clear the alarms. Note that this is on a per slot basis 
        // and may wipe out alarms that have not been read.
        for ( int i = 0; i < OEM_TOTAL_SLOTS; i++ )
            if ( slot_read[i] )
                {
            	if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
                    ovi->ClearClampAlarms(i);
            	if (alarmToClear & VI_ALARM_TEMP)
                    ovi->ClearTemperatureAlarms(i);
                }
        }
};


//-----------------------------------------------------------------------------------------------------
//---------------------------                    Measure Clear                    ---------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:   
    OVI_PR_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}
    
    void Write (const utl_IPinML& pins, const int& value) 
        {
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        utl_IPinMLIter piter;
        
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            UINT slot = (*piter).GetBoardSlot();
            int instance = (*piter).GetInstance();
            ovi->ClearFifo(slot);   
            }
        }
};

//-----------------------------------------------------------------------------------------------------
//---------------------------                   OVI Initialize                    ---------------------------
//-----------------------------------------------------------------------------------------------------
class OVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:   
    OVI_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    
    
    void Write (const utl_IPinML& pins, const int& value) 
        {
        utl_IPinMLIter   piter;
        StiVi* ovi = (StiVi*) GetIDriverPointer (TH_SLOT_OVI);
        for ( piter = pins.Begin(); !piter.End(); piter++ )
            {
            int instance = (*piter).GetInstance();
            UINT channel = (*piter).GetBoardChannel();
            UINT slot = (*piter).GetBoardSlot();
            int last_instance = (instance | 0x7) + 1;
            
#if 0
            printf("  (4) instance =   %4d   slot = %4d  chan = %4d  :: last_instance = %4d \n", instance, slot, channel, last_instance);
#endif
            
            for ( int i = (instance & 0xfff0); i < last_instance; i++ )
                {
                OVIPRConnectPath->SetCache (i, UTL::VI_DISCONNECTED);
                OVIPRSwitchMode->SetCache (i, VI_SWITCH_AUTO);
                OVIPRMeasureTrigStatusStart->SetCache (i, CONNECT_OFF);
                OVIPRMeasureTrigStatusStep->SetCache (i, CONNECT_OFF);
                OVIPRMeasureTrigSyncRefStart->SetCache (i, "" );
                OVIPRMeasureTrigSyncRefStep->SetCache (i, "" );
                OVIPRVForce->SetCache (i, 0.0 );
                OVIPRIForce->SetCache (i, OVI_INIT_IRANGE);
                OVIPRVRange->SetCache (i, OVI_MAX_VOLTAGE );
                OVIPRIRange->SetCache (i, OVI_INIT_IRANGE );
                OVIPRIClampMin->SetCache (i, OVI_MIN_INIT );	//VI_RANGE_500UA what the board init sets hardware to
                OVIPRIClampMax->SetCache (i, OVI_MAX_INIT );	//VI_RANGE_500UA what the board init sets hardware to
                OVIPRVClampMin->SetCache (i, OVI_MIN_VOLTAGE );
                OVIPRVClampMax->SetCache (instance, OVI_MAX_VOLTAGE );
                
                OVIPRRipplePath->SetCache (i, VI_RIPPLE_DISCONNECTED );
                OVIPRRippleMode->SetCache (i, VI_RIPPLE_NONINVERTED );
                OVIPRMeasureVRange->SetCache (i, OVI_MAX_VOLTAGE );
                OVIPRMeasureIRange->SetCache (i, OVI_INIT_IRANGE );
                OVIPRMeasureSamples->SetCache (i, 1 );
                OVIPRMeasureDelay->SetCache (i, SAMPLE_PERIOD_MINIMUM );	//minimum constraint
                OVIPRInvalidMeasureValue->SetCache (i, UTL_FAIL_VALUE );
                
                OVIPRGateState->SetCache (i, VI_GATE_OFF_LOZ );
                OVIPRSwitchMode->SetCache (i, VI_SWITCH_AUTO );
                
                OVIPRHSConnectMode->SetCache (i, VI_MODE_LOCAL);
                OVIPRLSConnectMode->SetCache (i, VI_MODE_REMOTE);
                
                OVIPRForceType->SetCache (i, VI_FORCE_V);
                OVIPRCompensationVType->SetCache (i, VI_COMP_MIN_OVERSHOOT);
                OVIPRCompensationVCLoad->SetCache (i, 0);
                OVIPRMeasureType->SetCache (i, VI_MEASURE_UNDEFINED); 
                OVIPRMeasureMode->SetCache (i, VI_MEASURE_AVERAGE);
                OVIPRReadMeasureAverage->SetCache (i, 0);
                }
            
            ovi->BoardInit (slot);
            }   
        //ClearMeasurements (pins);
        }
};


//-----------------------------------------------------------------------------------------------------
//---------------------------                   Non-property stuff          ---------------------------
//-----------------------------------------------------------------------------------------------------
// this is called by the driver manager
// need to set OkayToUnload to false in the case of OVI boards
// the input value for OkayToUnload is true
void OVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "OCTAL_VI");
}

//-----------------------------------------------------------------------------------------------------
//---------------------------                   Initialize                  ---------------------------
//-----------------------------------------------------------------------------------------------------

void OVI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
    {
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
        {
        UTL_RESOURCE_DESCRIPTOR *OVI_RESOURCE(new UTL_RESOURCE_DESCRIPTOR("OVI", 8, 1, 1, EVc_AnalogPin, PINTYPE_VI_PIN ));

		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType 	= HWTypeOVI;
		boardInfo.BoardName 	= "OCTAL_VI";
		boardInfo.PartNumber 	= "974-0122";
		boardInfo.Revision   	= "";
		boardInfo.MinVariation  = 0;
		boardInfo.MaxVariation  = 255;
        OVI_RESOURCE->AddHardwareType( HWTypeOVI, boardInfo );

		vector< std::string >	oviPrefixes;
		oviPrefixes.push_back( "VI" );
		OVI_RESOURCE->SetPrefixes( oviPrefixes );

		vector< std::string >	oviSuffixes;
		OVI_RESOURCE->SetSuffixes( oviSuffixes );
        RegisterResource(OVI_RESOURCE);
        }
    
    //new properties for the performance fixes
    //new structures 
    RegisterProperty (                    new OVI_PR_FORCEV_SETUP           (VI_PR_FORCEV_SETUP,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_FORCEI_SETUP           (VI_PR_FORCEI_SETUP,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_CONNECT_SETUP          (VI_PR_CONNECT_SETUP,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_CONFIG_SETUP           (VI_PR_CONFIG_SETUP,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE)) );
    RegisterProperty (                    new OVI_PR_TRIGGER_CONNECT        (VI_PR_TRIGGER_CONNECT,             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_CONNECT_RIPPLE_SETUP   (VI_PR_CONNECT_RIPPLE_SETUP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_RAILSV_SETUP           (VI_PR_RAILSV_SETUP,            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE)));
    RegisterProperty (                    new OVI_PR_MEASURE_SETUP          (VI_PR_MEASURE_SETUP,           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (                    new OVI_PR_BANDWIDTHV_SETUP       (VI_PR_BANDWIDTHV_SETUP,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))); 
    
    
    //---------Force
    RegisterProperty ( OVIPRVForce      = new OVI_PR_VFORCE             (VI_PR_VFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( OVIPRIForce      = new OVI_PR_IFORCE             (VI_PR_IFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty ( OVIPRVRange      = new OVI_PR_VFORCE_RANGE       (VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRIRange      = new OVI_PR_IFORCE_RANGE       (VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRIClampMin   = new OVI_PR_ICLAMP_MIN         (VI_PR_ICLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRIClampMax   = new OVI_PR_ICLAMP_MAX         (VI_PR_ICLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRVClampMin   = new OVI_PR_VCLAMP_MIN         (VI_PR_VCLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRVClampMax   = new OVI_PR_VCLAMP_MAX         (VI_PR_VCLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRForceType   = new OVI_PR_FORCE_TYPE         (VI_PR_FORCE_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    
    //---------Ripple
    RegisterProperty ( OVIPRRipplePath  = new OVI_PR_RIPPLE_CONNECT_PATH (VI_PR_RIPPLE_CONNECT_PATH,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRRippleMode  = new OVI_PR_RIPPLE_MODE         (VI_PR_RIPPLE_MODE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty (                    new OVI_PR_RIPPLE_GAIN         (VI_PR_RIPPLE_GAIN,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));
    
    //--------Bandwith
    RegisterProperty (                            new OVI_PR_DEFAULT_BANDWIDTH   (VI_PR_DEFAULT_BANDWIDTH,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( OVIPRCompensationVCLoad  = new OVI_PR_COMPENSATIONV_CLOAD (VI_PR_COMPENSATIONV_CLOAD, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( OVIPRCompensationVType   = new OVI_PR_COMPENSATIONV_TYPE  (VI_PR_COMPENSATIONV_TYPE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    
    //--------Config/ Connect
    RegisterProperty ( OVIPRConfigV         = new OVI_PR_CONFIG_V           (VI_PR_CONFIG_V,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE))); 
    RegisterProperty ( OVIPRConfigI         = new OVI_PR_CONFIG_I           (VI_PR_CONFIG_I,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRConfigMode      = new OVI_PR_CONFIG_MODE        (VI_PR_CONFIG_MODE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)) );
    RegisterProperty ( OVIPRConnectPath     = new OVI_PR_CONNECT_PATH       (VI_PR_CONNECT_PATH,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));//(UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS + UTL_PROPERTY_WRITE_ONLY)));  //no constant constraints
    RegisterProperty ( OVIPRHSConnectMode   = new OVI_PR_HS_CONNECT_MODE    (VI_PR_HS_CONNECT_MODE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRLSConnectMode   = new OVI_PR_LS_CONNECT_MODE    (VI_PR_LS_CONNECT_MODE,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    
    RegisterProperty ( OVIPRSwitchMode      = new OVI_PR_SWITCH_MODE        (VI_PR_SWITCH_MODE,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));	//UTL_PROPERTY_WRITE_ONLY
    RegisterProperty ( OVIPRGateState       = new OVI_PR_GATE_STATE         (VI_PR_GATE_STATE,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));  
    /*
    //    RegisterProperty ( OVIPRGateTime        = new OVI_PR_GATE_TIME          (VI_PR_GATE_TIME,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigStatusStart  = new OVI_PR_MEASURE_TRIGGER_STATUS_START   (VI_PR_MEASURE_TRIGGER_STATUS_START,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigStatusStep   = new OVI_PR_MEASURE_TRIGGER_STATUS_STEP    (VI_PR_MEASURE_TRIGGER_STATUS_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigSyncRefStart = new OVI_PR_MEASURE_TRIGGER_SYNCREF_START  (VI_PR_MEASURE_TRIGGER_SYNCREF_START,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigSyncRefStep  = new OVI_PR_MEASURE_TRIGGER_SYNCREF_STEP   (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigSyncRefLineStart = new OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureTrigSyncRefLineStep  = new OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP  (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    */
    RegisterProperty ( OVIPRMeasureTrigStatusStart  = new OVI_PR_MEASURE_TRIGGER_STATUS_START   ( ));
    RegisterProperty ( OVIPRMeasureTrigStatusStep   = new OVI_PR_MEASURE_TRIGGER_STATUS_STEP    ( ));
    RegisterProperty ( OVIPRMeasureTrigSyncRefStart = new OVI_PR_MEASURE_TRIGGER_SYNCREF_START  ( ));
    RegisterProperty ( OVIPRMeasureTrigSyncRefStep  = new OVI_PR_MEASURE_TRIGGER_SYNCREF_STEP   ( ));
    RegisterProperty ( OVIPRMeasureTrigSyncRefLineStart = new OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START ( ));
    RegisterProperty ( OVIPRMeasureTrigSyncRefLineStep  = new OVI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP  ( ));
    
    
    // 
    //------------Misc
    RegisterProperty ( OVIPRTimeout         = new OVI_PR_TIMEOUT            (VI_PR_TIMEOUT,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
    RegisterProperty (                        new OVI_PR_WAIT               (VI_PR_WAIT,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty ( /*OVIPRAlarmStatus = */new OVI_PR_ALARM_STATUS       (VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));  
    RegisterProperty ( OviPRRailMax         = new OVI_PR_VRAIL_MAX          (VI_PR_VRAIL_MAX,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OviPRRailMin         = new OVI_PR_VRAIL_MIN          (VI_PR_VRAIL_MIN,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty (                        new OVI_PR_INITIALIZE             (VI_PR_INITIALIZE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
    
    //------------Measure
    RegisterProperty (                        new OVI_PR_MEASURE_INITIALIZE     (VI_PR_MEASURE_INITIALIZE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (                        new OVI_PR_MEASURE_CLEAR          (VI_PR_MEASURE_CLEAR,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( OVIPRInvalidMeasureValue  = new OVI_PR_INVALID_MEASURE_VALUE  (VI_PR_INVALID_MEASURE_VALUE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    
    RegisterProperty ( OVIPRMeasureType     = new OVI_PR_MEASURE_TYPE       (VI_PR_MEASURE_TYPE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureVRange   = new OVI_PR_MEASURE_VRANGE     (VI_PR_MEASURE_VRANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureIRange   = new OVI_PR_MEASURE_IRANGE     (VI_PR_MEASURE_IRANGE,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureMode     = new OVI_PR_MEASURE_MODE       (VI_PR_MEASURE_MODE,        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureSamples  = new OVI_PR_MEASURE_SAMPLES    (VI_PR_MEASURE_SAMPLES,     (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty ( OVIPRMeasureDelay    = new OVI_PR_MEASURE_DELAY      (VI_PR_MEASURE_DELAY,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
    
    
    RegisterProperty ( OVIPRMeasureFilterType  = new OVI_PR_MEASURE_FILTER_TYPE      (VI_PR_MEASURE_FILTER_TYPE,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( OVIPRMeasureFilterFreq  = new OVI_PR_MEASURE_FILTER_FREQUENCY     (VI_PR_MEASURE_FILTER_FREQUENCY,    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty ( OVIPRMeasureMethod      = new OVI_PR_MEASURE_METHOD             (VI_PR_MEASURE_METHOD,      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));  
    RegisterProperty ( OVIPRReadMeasureAverage = new OVI_PR_READ_MEASURE_AVERAGE       (VI_PR_READ_MEASURE_AVERAGE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));  
    RegisterProperty (                        new OVI_PR_READ_MEASURE_SAMPLES       (VI_PR_READ_MEASURE_SAMPLES,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));	 //cannot have cache
    RegisterProperty (                        new OVI_PR_READ_MEASURE_COUNT         (VI_PR_READ_MEASURE_COUNT,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY)));  
    RegisterProperty (                        new OVI_PR_ACCURACY                   (VI_PR_ACCURACY,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE)));
    
    
    RegisterProperty (                        new OVI_PR_ABUS_CONNECT_QUERY         (VI_PR_ABUS_CONNECT_QUERY,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (                        new OVI_PR_ABUS_CONNECT_SETUP         (VI_PR_ABUS_CONNECT_SETUP,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
    
    RegisterProperty (                        new OVI_PR_WAIT_FOR_CHARGE            (VI_PR_WAIT_FOR_CHARGE,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty (                        new OVI_PR_DUTY_CYCLE_CREDIT          (VI_PR_DUTY_CYCLE_CREDIT,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
    
    
    // Levels object support
    RegisterProperty (new VI_LEVELS_INTERPRETER     (this, HWTypeOVI));
    RegisterProperty (new VI_PIN_TYPE_INTERPRETER   (this, HWTypeOVI));
    RegisterProperty (new VI_MCL_EXECUTIVE          (this, HWTypeOVI));
    
    oviPropertyManager = ::OVIDriver->GetPropertyManager();
    
    //
    //  register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument( new OVI_GDT_Instrument( HWTypeOVI ) );
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// OVI_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void OVI_DRIVER::InitializeEntirePropertyCache ()
    {
    for ( int i = 0 ; i < GetPropertiesNum() ; i++ )
        if ( GetProperty (i) )
            GetProperty (i)->InitializeCache();
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// OVI_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void OVI_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
    {
    StiVi* ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
    int pin_idx = 0;
    int slot_idx = 0;
    switch ( driver_event )
        {
        
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:             
        case UTL_DRIVER_EVENT_POWER_CYCLED:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            InitializeEntirePropertyCache ();
            ovi->AllBoardInit();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: 
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;  
        case UTL_DRIVER_EVENT_END_OF_TEST:
            {
            // A decision was made to not disconnect stuff upon the end of test and let the 
            // user do that in the OnPowerDown flow.    
            //             int firstResource = OVI_RESOURCE->GetFirstResource();
            //             int maxResource = firstResource + OVI_RESOURCE->GetResourceNum();
            //             int numpins = maxResource - firstResource;
            //             int slot, chan;
            //             UINT pin_ary[numpins];
            //             UINT slot_ary[numpins];
            //         
            //             for (int resource = firstResource; resource < maxResource; resource++) {
            //             //  print("resource = %d ", resource);
            //                 //create pin list instead of calling gate and disconnect every time
#if 0
            //                     if ( OVI_RESOURCE->IsResourceInstalled( resource ) ) {
#else
#endif
            //                         OVI_RESOURCE->GetSlotAndChannel(resource, slot, chan);  
            // 
            //                         if(!OVIPRGateState->IsRedundant (chan, VI_GATE_OFF_LOZ ) && !OVIPRConnectPath->IsRedundant (chan, UTL::VI_DISCONNECTED ) ) {
            //                             OVIPRGateState->SetCache (chan, VI_GATE_OFF_LOZ);
            //                             OVIPRConnectPath->SetCache (chan, UTL::VI_DISCONNECTED);
            //                             OVIPRHSConnectMode->SetCache (chan, VI_MODE_LOCAL);
            //                             OVIPRLSConnectMode->SetCache (chan, VI_MODE_REMOTE);
            //                             ovi->GateOff (slot, chan);  //no api for pin list wo we gateoff inside the loop
            //                             pin_ary[pin_idx] = (UINT)chan;
            //                             slot_ary[pin_idx] = (UINT)slot;
            //                             pin_idx++;
            //                             slot_idx++;
            //                         }
            //                     
            //                 }
            //             }
            //             //to prevent exessive delays we call the disconnect once
            //             if(pin_idx >0){
            //                 ovi->Disconnect(slot_ary,  pin_ary, (UINT)pin_idx);
            //             }
            //             OVIConnID = 0;  // Used in abus connection manager.
            //             ovi->AllBoardInit();
            //             InitializeEntirePropertyCache ();
            
            break;
            }           
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;
            
        default:
            break;
        }
    }

extern "C" UTL_DRIVER* get_ovi_driver_instance()
    {
    if ( !OVIDriver )
        OVIDriver = new OVI_DRIVER();
    //memset (ClearMeasurementsBySlots, 0, sizeof (ClearMeasurementsBySlots));
    return OVIDriver;
    }

