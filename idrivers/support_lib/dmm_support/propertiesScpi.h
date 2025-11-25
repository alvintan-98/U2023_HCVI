#pragma once
///////////////////////////////////////////////////////
// DMMSCPI Properties for DMM driver
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
#include <string>
#include <termios.h>
#include <vector>
#include "DMMDiagEnum.h"
#include "UTLPropertyPM1D.h"
#include "UTLDmmSupport.h"

using namespace DMM_Enum;
//-------------------------------------------------------------------------------------------------
// Start of DMM apps API
//-------------------------------------------------------------------------------------------------
// UTL_DMM::Write/ReadString()
class DMM_PR_STRING_DMMSCPI : public UTL_PROPERTY_STRING_PM1D
{
	// InputStack is a "helper" class for the meter read/write property class.
	class InputStack {
	public:
		bool hasData() { return m_inputStrings.size (); }
		void push(char *inputString);
		int   pop(char *inputString);
		void flushInputStack()  { m_inputStrings.clear ( ); }
	private:
		std::vector<std::string>   m_inputStrings;
	};

	public:
		DMM_PR_STRING_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
		void Write(utl_IPinML const &pins,const StringM1D &strCmd);
		void Read(utl_IPinML const &pins, StringM1D &strReponse);
		void useInputStack(bool b);
		void setupMathFunc(utl_IPinML const &pins, int sample);
		int getDoubleValueFromMeter(utl_IPinML const &pins, const char *cmd, double &value);
	public:
		int readStatus;
    InputStack  m_inputStack;
    int m_timeOut;
    int m_gpibTimeOut;

	private:
		bool m_useInputStack;
		bool m_onOutputWaitForEndOfCmd;
		int  readPort(utl_IPinML const &pins, char *strResponse, int iMax);
		char* appendOPCtoCmd ( const char *strCmd,char *newCmd );
};

//UTL_DMM::Set/GetMeasureMode
class DMM_PR_MEASURE_MODE_DMMSCPI : public UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_MODE>
{
	public:
		DMM_PR_MEASURE_MODE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,int maxChannels, DMM_MEASURE_MODE mode = DMM_DISCONNECTED) :
      UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_MODE>(propertyId, usageFlags, maxChannels, mode) {
				AddConstraint(DMM_MODE_MEASURE_V);
				AddConstraint(DMM_MODE_MEASURE_I);
				AddConstraint(DMM_MODE_MEASURE_R2W);
				AddConstraint(DMM_MODE_MEASURE_R4W);
				AddConstraint(DMM_DISCONNECTED);
			}
		~DMM_PR_MEASURE_MODE_DMMSCPI()
		{}			
};

//UTL_DMM::Set/GetMeasureRange
class DMM_PR_MEASURE_RANGE_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
  DMM_PR_MEASURE_RANGE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL_PROPERTY_MANAGER* propMgrTmp, DMM_PR_MEASURE_MODE_DMMSCPI* dmmMeasureModeTmp, DMM_PR_STRING_DMMSCPI* dmmStringTmp, int maxChannels, double range=1000.0) :
    UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, range),
    propMgr(propMgrTmp), dmmMeasureMode(dmmMeasureModeTmp), dmmString(dmmStringTmp){}
		~DMM_PR_MEASURE_RANGE_DMMSCPI()
		{}
		void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const;
		void Read(utl_IPinML const &pins, FloatM1D &value);
		void Write(utl_IPinML const &pins, FloatM1D const &value);

	private:
		void getConstraintPerMode(DMM_MEASURE_MODE mode, double& min, double& max) const;
		UTL_PROPERTY_MANAGER* propMgr;
		DMM_PR_MEASURE_MODE_DMMSCPI* dmmMeasureMode;
		DMM_PR_STRING_DMMSCPI*             dmmString;
};


//UTL_DMM::GetMeasureResolution
class DMM_PR_MEASURE_RESOLUTION_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
  DMM_PR_MEASURE_RESOLUTION_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, double res=0.01) :
			UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, res)
		{}
		~DMM_PR_MEASURE_RESOLUTION_DMMSCPI()
		{}
		void GetConstraints(double &mini, double &maxi) const {
			mini = -10.0;  // to allow for "special case" values in the meter language
			maxi = 1000.0;
		}
};

//UTL_DMM::Measure
class DMM_PR_MEASURE_SETUP_DMMSCPI : public UTL_PROPERTY_STRUCT_PINML
{
	public:
  DMM_PR_MEASURE_SETUP_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL_PROPERTY_MANAGER* propMgrTmp, DMM_PR_STRING_DMMSCPI* dmmStringTmp, DMM_PR_MEASURE_RANGE_DMMSCPI* dmmMeasureRangeTmp, DMM_PR_MEASURE_RESOLUTION_DMMSCPI* dmmMeasureResolutionTmp) :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), propMgr(propMgrTmp), dmmString(dmmStringTmp), dmmMeasureRange(dmmMeasureRangeTmp), dmmMeasureResolution(dmmMeasureResolutionTmp)
		{}
		bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
		bool Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
		void confIRng(utl_IPinML const &pins, eIrng Irng, int sample = 1);
		void confVoltRng(utl_IPinML const &pins, eVrng Vrng,int sample = 1);
		void confResRng(utl_IPinML const &pins, eRrng Rrng,int sample = 1);
		void setWireMode(utl_IPinML const &pins, eWire wire);

	private:
		UTL_PROPERTY_MANAGER* propMgr;
		DMM_PR_STRING_DMMSCPI* dmmString;
		DMM_PR_MEASURE_RANGE_DMMSCPI* dmmMeasureRange;
		DMM_PR_MEASURE_RESOLUTION_DMMSCPI* dmmMeasureResolution;
};

//UTL_DMM::Measure
class DMM_PR_READ_MEASURE_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_READ_MEASURE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, UTL_PROPERTY_MANAGER* propMgrTmp, DMM_PR_STRING_DMMSCPI* dmmStringTmp) :
			UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0), propMgr(propMgrTmp), dmmString(dmmStringTmp)
		{}
		void Read(utl_IPinML const &pins, FloatM1D &value);

	private:
		UTL_PROPERTY_MANAGER* propMgr;
		DMM_PR_STRING_DMMSCPI* dmmString;
};

class DMM_PR_MEASURE_FREQUENCY_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:
		DMM_PR_MEASURE_FREQUENCY_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
			: UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 1e6)
			{
				// Add Constraints for the range if any
			}
};

class DMM_PR_MEASURE_LEVEL_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:
		DMM_PR_MEASURE_LEVEL_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
			: UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags,
					maxChannels,
					0.0) 
			{
				// Add Constraints for the range if any
			}
};

//UTL_DMM::Set/GetMeasureSamples
class DMM_PR_MEASURE_SAMPLES_DMMSCPI : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:
		DMM_PR_MEASURE_SAMPLES_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
			UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 1) {}
		~DMM_PR_MEASURE_SAMPLES_DMMSCPI()
		{}
		void GetConstraints(unsigned int &mini, unsigned int &maxi) const {
			mini = 1;
			maxi = 1024; // MaxSample
		}
};

class DMM_PR_CONNECT_STATE_DMMSCPI : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
		DMM_PR_CONNECT_STATE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, CONNECT_STATE state = CONNECT_OFF) :
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(propertyId, usageFlags, maxChannels, state) {
				AddConstraint(CONNECT_ON);
				AddConstraint(CONNECT_OFF);
			}
		~DMM_PR_CONNECT_STATE_DMMSCPI() {}
};
//-------------------------------------------------------------------------------------------------
// End of DMM apps API
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Start of DMM diag API
//-------------------------------------------------------------------------------------------------

class DMM_PR_MEASURE_RATE_DMMSCPI : public UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_RATE>
{
	public:
		DMM_PR_MEASURE_RATE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, DMM_MEASURE_RATE rate = DMM_RATE_FAST) :
			UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_RATE>(propertyId, usageFlags, maxChannels, rate)
			{
				AddConstraint(DMM_RATE_FAST);
				AddConstraint(DMM_RATE_SLOW);
			}
		~DMM_PR_MEASURE_RATE_DMMSCPI() {}
};


//UTL_DMM::ReadStatistics TODO
class DMM_PR_STATISTICS_DMMSCPI : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_STATISTICS_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
			UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
			{}
		//void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
};

// UTL::SetAutoZero
class DMM_PR_AUTO_ZERO_DMMSCPI : public UTL_PROPERTY_ENUM_PM1D<DMM_AUTO_ZERO>
{
	public:
  DMM_PR_AUTO_ZERO_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp, int maxChannels, DMM_AUTO_ZERO aZero = DMM_AUTO_ZERO_OFF):
			UTL_PROPERTY_ENUM_PM1D<DMM_AUTO_ZERO>(propertyId, usageFlags, maxChannels, aZero), dmmString(dmmStringTmp)
			{
				AddConstraint(DMM_AUTO_ZERO_ON);
				AddConstraint(DMM_AUTO_ZERO_ONCE);
				AddConstraint(DMM_AUTO_ZERO_OFF);
			}
		void Write(utl_IPinML const &pins, const DMMAutoZeroM1D &value);
	private:
		DMM_PR_STRING_DMMSCPI* dmmString;
};

//UTL_DMM::Set/GetImpedance
class DMM_PR_INPUT_IMPEDANCE_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_INPUT_IMPEDANCE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp, int maxChannels) :
			UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0), dmmString(dmmStringTmp)
		{}
		~DMM_PR_INPUT_IMPEDANCE_DMMSCPI()
		{}
		void Write(utl_IPinML const &pins, FloatM1D const &value);
		void Read(utl_IPinML const &pins, FloatM1D &value);
	private:
		DMM_PR_STRING_DMMSCPI* dmmString;
};

//UTL_DMM::UsingRearTerminal
class DMM_PR_REAR_DMMSCPI : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		DMM_PR_REAR_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp, int maxChannels) :
			UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false), dmmString(dmmStringTmp)
		{}
		void Read(utl_IPinML const &pins, BoolM1D &value);
	private:
		DMM_PR_STRING_DMMSCPI* dmmString;
};

//UTL_DMM::DisplayOff TODO
class DMM_PR_DISPLAY_DMMSCPI : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_DISPLAY_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp) :
			UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), dmmString(dmmStringTmp)
			{}
		~DMM_PR_DISPLAY_DMMSCPI()
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
	private:
		DMM_PR_STRING_DMMSCPI* dmmString;
};

//UTL_DMM::LockFrontPanel TODO
class DMM_PR_FRONT_PANEL_DMMSCPI : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		DMM_PR_FRONT_PANEL_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
			UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false)
			{}
		~DMM_PR_FRONT_PANEL_DMMSCPI()
		{}
		void Write(utl_IPinML const &pins, BoolM1D const &value);
};



class DMM_PR_NPLC_DMMSCPI : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_NPLC_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), dmmString( dmmStringTmp)
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value );
		void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);

	private:
		DMM_PR_STRING_DMMSCPI*             dmmString;

};

class DMM_PR_SERIAL_DMMSCPI : public UTL_PROPERTY_STRING_PM1D
{
	public:
		DMM_PR_SERIAL_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
			UTL_PROPERTY_STRING_PM1D(propertyId, usageFlags, maxChannels, "")
		{}
		void Read(utl_IPinML const &pins, StringM1D &serial);
};

class DMM_PR_CONFIG_DMMSCPI : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_CONFIG_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), dmmString( dmmStringTmp)
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value );

	private:
		DMM_PR_STRING_DMMSCPI*             dmmString;

};

//UTL_DMM::Initialize
namespace LTXC{namespace ExtItf{class BusAccess;}};
class DMM_PR_INITIALIZE_DMMSCPI : public UTL_PROPERTY_INT_PINML
{
	public:
  DMM_PR_INITIALIZE_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_NPLC_DMMSCPI* dmmNplcTmp, DMM_PR_MEASURE_SAMPLES_DMMSCPI* dmmMeasureSamplesTmp, DMM_PR_STRING_DMMSCPI* dmmStringTmp) :
    UTL_PROPERTY_INT_PINML(propertyId, usageFlags),	m_suppressTimeOutMsg(true), dmmNplc(dmmNplcTmp), dmmMeasureSamples(dmmMeasureSamplesTmp),dmmString(dmmStringTmp)
  {}
		~DMM_PR_INITIALIZE_DMMSCPI();

		void Write(utl_IPinML const &pins, int const &value);
		void configGpibBus(int tmo, LTXC::ExtItf::BusAccess &busAccess);

	public:
		bool m_suppressTimeOutMsg;
		struct termios tmp_termios;
	private:
		void configBus(LTXC::ExtItf::BusAccess &busAccess);
		DMM_PR_NPLC_DMMSCPI*               dmmNplc;
		DMM_PR_MEASURE_SAMPLES_DMMSCPI*    dmmMeasureSamples;
		DMM_PR_STRING_DMMSCPI*             dmmString;
};

class DMM_PR_TIMEOUT_DMMSCPI : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_TIMEOUT_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, DMM_PR_STRING_DMMSCPI* dmmStringTmp, int maxChannels) :
			UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0), dmmString(dmmStringTmp)
 		{}
		~DMM_PR_TIMEOUT_DMMSCPI()
		{}
		void Write(utl_IPinML const &pins, FloatM1D const &value);
		void Read(utl_IPinML const &pins, FloatM1D &value);

	private:
		DMM_PR_STRING_DMMSCPI*             dmmString;

};
