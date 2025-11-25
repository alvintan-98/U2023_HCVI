#pragma once
///////////////////////////////////////////////////////
// DMM3458 Properties for DMM driver
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
#include "support_lib/dmm_support/DMMDiagEnum.h"
#include "UTLPropertyPM1D.h"
#include "UTLDmmSupport.h"

using namespace DMM_Enum;

//-------------------------------------------------------------------------------------------------
// Start of DMM apps API
//-------------------------------------------------------------------------------------------------

//UTL_DMM::Initialize
class DMM_PR_INITIALIZE_DMM3458A : public UTL_PROPERTY_INT_PINML
{
	public:
		DMM_PR_INITIALIZE_DMM3458A() :
			UTL_PROPERTY_INT_PINML(DMM_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)),
			m_gpibTimeOut(11) //T1s
			{
			}
		~DMM_PR_INITIALIZE_DMM3458A();

		void Write(utl_IPinML const &pins, int const &value);

	public:
		// TODO:  need to support multiple DMMs, therefore need one m_device per
		// installed slot.  One timeout per slot, too.
		int m_gpibTimeOut;
		int m_slot;
};

//UTL_DMM::Measure
class DMM_PR_MEASURE_SETUP_DMM3458A : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_MEASURE_SETUP_DMM3458A() :
			UTL_PROPERTY_STRUCT_PINML(DMM_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY)
		{}
		bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
		bool Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const;
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
};

//UTL_DMM::Measure
class DMM_PR_READ_MEASURE_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_READ_MEASURE_DMM3458A(int maxChannels) :
			UTL_PROPERTY_FLOAT_PM1D(DMM_PR_READ_MEASURE,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0.0)
		{}
		void Read(utl_IPinML const &pins, FloatM1D &value);
};

//UTL_DMM::Set/GetMeasureRange
class DMM_PR_MEASURE_RANGE_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_MEASURE_RANGE_DMM3458A(int maxChannels, double range=1000.0) :
			UTL_PROPERTY_FLOAT_PM1D(DMM_PR_MEASURE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, range) {}
		~DMM_PR_MEASURE_RANGE_DMM3458A()
		{}
		void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const;
		void Read(utl_IPinML const &pins, FloatM1D &value);
		void Write(utl_IPinML const &pins, FloatM1D const &value);

	private:
		void getConstraintPerMode(DMM_MEASURE_MODE mode, double& min, double& max) const;
};

//UTL_DMM::GetMeasureResolution
class DMM_PR_MEASURE_RESOLUTION_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_MEASURE_RESOLUTION_DMM3458A(int maxChannels, double res=0.01) :
			UTL_PROPERTY_FLOAT_PM1D(DMM_PR_MEASURE_RESOLUTION,UTL_PROPERTY_CACHE_ONLY, maxChannels, res)
		{}
		~DMM_PR_MEASURE_RESOLUTION_DMM3458A()
		{}
		void GetConstraints(double &mini, double &maxi) const {
			mini = -10.0;  // to allow for "special case" values in the meter language
			maxi = 1000.0;
		}
};


//UTL_DMM::Set/GetMeasureMode
class DMM_PR_MEASURE_MODE_DMM3458A : public UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_MODE>
{
	public:
		DMM_PR_MEASURE_MODE_DMM3458A(int maxChannels, DMM_MEASURE_MODE mode = DMM_DISCONNECTED) :
			UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_MODE>(DMM_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxChannels, mode) {
				AddConstraint(DMM_MODE_MEASURE_V);
				AddConstraint(DMM_MODE_MEASURE_I);
				AddConstraint(DMM_MODE_MEASURE_R2W);
				AddConstraint(DMM_MODE_MEASURE_R4W);
				AddConstraint(DMM_DISCONNECTED);
			}
		~DMM_PR_MEASURE_MODE_DMM3458A()
		{}
};


class DMM_PR_MEASURE_FREQUENCY_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:
		DMM_PR_MEASURE_FREQUENCY_DMM3458A(int maxChannels)
			: UTL_PROPERTY_FLOAT_PM1D(DMM_PR_MEASURE_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, maxChannels, 1e6)
			{
				// Add Constraints for the range if any
			}
};

class DMM_PR_MEASURE_LEVEL_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:
		DMM_PR_MEASURE_LEVEL_DMM3458A(int maxChannels)
			: UTL_PROPERTY_FLOAT_PM1D(DMM_PR_MEASURE_LEVEL, 
					(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), 
					maxChannels,
					0.0) 
			{
				// Add Constraints for the range if any
			}
};

//UTL_DMM::Set/GetMeasureSamples
class DMM_PR_MEASURE_SAMPLES_DMM3458A : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:
		DMM_PR_MEASURE_SAMPLES_DMM3458A(int maxChannels) :
			UTL_PROPERTY_UNSIGNED_PM1D(DMM_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxChannels, 1) {}
		~DMM_PR_MEASURE_SAMPLES_DMM3458A()
		{}
		void GetConstraints(unsigned int &mini, unsigned int &maxi) const {
			mini = 1;
			maxi = 1024; // MaxSample
		}
};

class DMM_PR_CONNECT_STATE_DMM3458A : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
	public:
		DMM_PR_CONNECT_STATE_DMM3458A(int maxChannels, CONNECT_STATE state = CONNECT_OFF) :
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(DMM_PR_CONNECT_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY), maxChannels, state) {
				AddConstraint(CONNECT_ON);
				AddConstraint(CONNECT_OFF);
			}
		~DMM_PR_CONNECT_STATE_DMM3458A() {}
};
//-------------------------------------------------------------------------------------------------
// End of DMM apps API
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
// Start of DMM diag API
//-------------------------------------------------------------------------------------------------

//UTL_DMM::SetMeasureRate

class DMM_PR_MEASURE_RATE_DMM3458A : public UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_RATE>
{
	public:
		DMM_PR_MEASURE_RATE_DMM3458A(int maxChannels, DMM_MEASURE_RATE rate = DMM_RATE_FAST) :
			UTL_PROPERTY_ENUM_PM1D<DMM_MEASURE_RATE>(DMM_PR_MEASURE_RATE, UTL_PROPERTY_CACHE_ONLY, maxChannels, rate)
			{
				AddConstraint(DMM_RATE_FAST);
				AddConstraint(DMM_RATE_SLOW);
			}
		~DMM_PR_MEASURE_RATE_DMM3458A() {}
};



// UTL::SetAutoZero
class DMM_PR_AUTO_ZERO_DMM3458A : public UTL_PROPERTY_ENUM_PM1D<DMM_AUTO_ZERO>
{
	public:
		DMM_PR_AUTO_ZERO_DMM3458A(int maxChannels, DMM_AUTO_ZERO aZero = DMM_AUTO_ZERO_OFF):
			UTL_PROPERTY_ENUM_PM1D<DMM_AUTO_ZERO>(DMM_PR_AUTO_ZERO, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), maxChannels, aZero)
			{
				AddConstraint(DMM_AUTO_ZERO_ON);
				AddConstraint(DMM_AUTO_ZERO_ONCE);
				AddConstraint(DMM_AUTO_ZERO_OFF);
			}
		void Write(utl_IPinML const &pins, const DMMAutoZeroM1D &value);
};

//UTL_DMM::Set/GetImpedance
class DMM_PR_INPUT_IMPEDANCE_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_INPUT_IMPEDANCE_DMM3458A(int maxChannels) :
			UTL_PROPERTY_FLOAT_PM1D(DMM_PR_INPUT_IMPEDANCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
		{}
		~DMM_PR_INPUT_IMPEDANCE_DMM3458A()
		{}
		void Write(utl_IPinML const &pins, FloatM1D const &value);
		void Read(utl_IPinML const &pins, FloatM1D &value);
};

//UTL_DMM::UsingRearTerminal
class DMM_PR_REAR_DMM3458A : public UTL_PROPERTY_BOOL_PM1D
{
	public:
		DMM_PR_REAR_DMM3458A(int maxChannels) :
			UTL_PROPERTY_BOOL_PM1D(DMM_PR_REAR, UTL_PROPERTY_READ_ONLY, maxChannels, false)
		{}
		void Read(utl_IPinML const  &pins, BoolM1D &value);
};

//UTL_DMM::DisplayOff
class DMM_PR_DISPLAY_DMM3458A : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_DISPLAY_DMM3458A() :
			UTL_PROPERTY_STRUCT_PINML(DMM_PR_DISPLAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ))
			{}
		~DMM_PR_DISPLAY_DMM3458A()
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
};


// UTL_DMM::Write/ReadString()
class DMM_PR_STRING_DMM3458A : public UTL_PROPERTY_STRING_PM1D
{
	public:
		DMM_PR_STRING_DMM3458A(int maxChannels) :
			UTL_PROPERTY_STRING_PM1D(DMM_PR_STRING, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_LOCAL_SS),
					maxChannels, "")
		{}
		void Write(utl_IPinML const &pins,const StringM1D &strCmd);
		void Read(utl_IPinML const &pins, StringM1D &strCmd);
		enum pollType {
			pollRead,
			pollWrite
		};

	public:
		int readStatus;
		int writeStatus;
};

class DMM_PR_NPLC_DMM3458A : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_NPLC_DMM3458A() :
			UTL_PROPERTY_STRUCT_PINML(DMM_PR_NPLC, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value );
		void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

class DMM_PR_SERIAL_DMM3458A : public UTL_PROPERTY_STRING_PM1D
{
	public:
		DMM_PR_SERIAL_DMM3458A(int maxChannels) :
			UTL_PROPERTY_STRING_PM1D(DMM_PR_SERIAL_NUM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
					maxChannels, "")
		{}
		void Read(utl_IPinML const &pins, StringM1D &serial);
};

class DMM_PR_CONFIG_DMM3458A : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		DMM_PR_CONFIG_DMM3458A() :
			UTL_PROPERTY_STRUCT_PINML(DMM_PR_CONFIG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ))
		{}
		void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value );
};

class DMM_PR_TIMEOUT_DMM3458A : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		DMM_PR_TIMEOUT_DMM3458A(int maxChannels) :
			UTL_PROPERTY_FLOAT_PM1D(DMM_PR_TIMEOUT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
		{}
		~DMM_PR_TIMEOUT_DMM3458A()
		{}
		void Write(utl_IPinML const &pins, FloatM1D const &value);
		void Read(utl_IPinML const &pins, FloatM1D &value);
};
//-----------------------------------------------------------------------------
//	GDT CLASS
//-----------------------------------------------------------------------------
class DMM3458A_GDT_Instrument: public DMM_GDT_Instrument
{
	public:
		DMM3458A_GDT_Instrument(int hwType) : DMM_GDT_Instrument(hwType) {}
		~DMM3458A_GDT_Instrument() {}

		virtual void InitializeSpecific();
};
