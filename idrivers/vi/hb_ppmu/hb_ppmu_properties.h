//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_properties.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>

// hb ppmu
#include "hb_ppmu_constants.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ACCURACY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
	public:

		UTL_HB_PPMU_PR_ACCURACY(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (property_id, description, resources, VI_ACCURACY_HIGH) 
		{
			AddConstraint(VI_ACCURACY_HIGH);
			AddConstraint(VI_ACCURACY_LOW);
		}

		void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) 
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ALARM_STATUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		UTL_HB_PPMU_PR_ALARM_STATUS (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description)
		{
		}

		void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_I
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_CONFIG_I (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, resources, HB_PPMU_MAX_CURRENT) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
{
	public:

		UTL_HB_PPMU_PR_CONFIG_MODE (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (property_id , description , resources, VI_CONFIG_CONTINUOUS) 
		{
			AddConstraint(VI_CONFIG_PULSED);
			AddConstraint(VI_CONFIG_CONTINUOUS);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		UTL_HB_PPMU_PR_CONFIG_SETUP (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description) {}

		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_CONFIG_V (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id , description, resources, HB_PPMU_MAX_VOLTAGE) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONNECT_PATH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
{
	public:

		UTL_HB_PPMU_PR_CONNECT_PATH(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (property_id, description, resources, VI_DISCONNECTED) 
		{
			AddConstraint(VI_TO_DUT);
			AddConstraint(VI_LOOPBACK);
			AddConstraint(VI_DISCONNECTED);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		UTL_HB_PPMU_PR_CONNECT_SETUP(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description)
		{
		}

		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_DEFAULT_BANDWIDTH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
{
	public:   

		UTL_HB_PPMU_PR_DEFAULT_BANDWIDTH (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_INT_PINML(property_id, description) 
		{
		}

		void Write(const utl_IPinML& pins, const int& value) 
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_DUTY_CYCLE_CREDIT) {}

		void Read(const utl_IPinML& pins, FloatM1D& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCE_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
{
	public:

		UTL_HB_PPMU_PR_FORCE_TYPE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (property_id, description, resources, VI_FORCE_V) 
		{
			AddConstraint(VI_FORCE_V);
			AddConstraint(VI_FORCE_I);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEI_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		UTL_HB_PPMU_PR_FORCEI_SETUP (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

	private:

		bool validateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
		bool validateVClamps(int hwType, int pinIndex, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
		bool validateIForceAgainstIRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
		bool validateIForceAgainstIRange(int hwType, int pinIndex, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:    

		UTL_HB_PPMU_PR_FORCEV_SETUP (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

	private:

		bool validateVForce(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
		bool validateVForceAndVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
		bool validateVForceAgainstVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
		bool validateVForceAgainstVRange(int hwType, int pinIndex, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_GATE_STATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
{
	public:

		UTL_HB_PPMU_PR_GATE_STATE (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (property_id , description , resources, VI_GATE_ON) 
		{
			AddConstraint(VI_GATE_ON);
			AddConstraint(VI_GATE_OFF_LOZ);
		} 

		// no-op
		void Write (const utl_IPinML& pins, const VIGateStateM1D& value) 
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_HS_CONNECT_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
	public:

		UTL_HB_PPMU_PR_HS_CONNECT_MODE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (property_id, description, resources, VI_MODE_LOCAL) 
		{
			AddConstraint(VI_MODE_LOCAL);
			AddConstraint(VI_MODE_REMOTE);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ICLAMP_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_ICLAMP_MAX(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_ICLAMP) {}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ICLAMP_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_ICLAMP_MIN(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, -HB_PPMU_DEFAULT_ICLAMP) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_IFORCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_IFORCE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_CURRENT) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_IFORCE_RANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_IFORCE_RANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id , description , resources,  HB_PPMU_DEFAULT_IRANGE) 
		{
		}

		void GetConstraints(double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
	public:   

		UTL_HB_PPMU_PR_INITIALIZE (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_INT_PINML(property_id, description) 
		{
		}

		void Write (const utl_IPinML& pins, const int& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_INVALID_MEASURE_VALUE) 
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_LS_CONNECT_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
{
	public:

		UTL_HB_PPMU_PR_LS_CONNECT_MODE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (property_id, description, resources, VI_MODE_LOCAL) 
		{
			AddConstraint(VI_MODE_LOCAL);
			AddConstraint(VI_MODE_REMOTE);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_CLEAR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
{
	public:   

		UTL_HB_PPMU_PR_MEASURE_CLEAR(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_INT_PINML(property_id, description ) 
		{
		}

		void Write (const utl_IPinML& pins, const int& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_DELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_MEASURE_DELAY(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_MEASURE_DELAY) 
		{
		}

		void GetConstraints(double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
		UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id , description , resources, HB_PPMU_DEFAULT_FILTER_FREQUENCY)  
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
{
	public:
		UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (property_id, description, resources, VI_FILTER_BYPASS)  
		{
			AddConstraint(VI_FILTER_BYPASS);
			AddConstraint(VI_FILTER_LOW_PASS);
		}   
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
	public:   

		UTL_HB_PPMU_PR_MEASURE_INITIALIZE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_INT_PINML(property_id, description ) 
		{
		}

		void Write(const utl_IPinML& pins, const int& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_IRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_MEASURE_IRANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_MAX_IRANGE) 
		{
		}

		void GetConstraints(double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_METHOD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
{
	public:

		UTL_HB_PPMU_PR_MEASURE_METHOD(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (property_id, description, MEASURE_PARALLEL)
		{
			AddConstraint(MEASURE_PARALLEL);
			AddConstraint(MEASURE_SERIAL);
		}   
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
{
	public:

		UTL_HB_PPMU_PR_MEASURE_MODE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (property_id, description, resources, VI_MEASURE_AVERAGE)
		{
			AddConstraint(VI_MEASURE_AVERAGE);
			AddConstraint(VI_MEASURE_SAMPLES);
		}   
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:

		UTL_HB_PPMU_PR_MEASURE_SAMPLES(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_UNSIGNED_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_MEASURE_SAMPLES) 
		{
		}

		void GetConstraints(unsigned int & min, unsigned int& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		UTL_HB_PPMU_PR_MEASURE_SETUP(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

		void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

	private:

		void startMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
		void startAtomicMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
		void setMeasureRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
		void setMeasureSamples(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
		void measureAvgSamples(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
		void checkCache(int inst,VI_MEASURE_TYPE measType,VI_MEASURE_MODE measMode,unsigned int & measFieldModified);
		void checkCache(int inst,VI_MEASURE_TYPE measType,VI_MEASURE_MODE measMode,double const & actualMeasRange,unsigned int measSamples,unsigned int & measFieldModified);
		void updateCache(int inst,VI_MEASURE_TYPE measType,VI_MEASURE_MODE measMode,double const & actualMeasRange,unsigned int measSamples,unsigned int measFieldModified);
		void updateCache(int inst,VI_MEASURE_TYPE measType,VI_MEASURE_MODE measMode,unsigned int measFieldModified);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
{
	public:

		UTL_HB_PPMU_PR_MEASURE_TYPE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (property_id, description, resources, VI_MEASURE_I) 
		{
			AddConstraint(VI_MEASURE_I);
			AddConstraint(VI_MEASURE_V);
		}   
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_VRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_MEASURE_VRANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_MAX_VRANGE) 
		{
		}

		void GetConstraints(double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_RAILSV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
	public:   

		UTL_HB_PPMU_PR_RAILSV_SETUP (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT_PINML(property_id, description) 
		{
		}

		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; 
		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, 0.0)  
		{
		}

		void Read (const utl_IPinML& pins, FloatM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_COUNT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
	public:
		UTL_HB_PPMU_PR_READ_MEASURE_COUNT(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) :
		UTL_PROPERTY_UNSIGNED_PM1D(property_id, description, resources, 0)  
		{
		}

		void Read(const utl_IPinML& pins, UnsignedM1D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
{
	public:

		UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_FLOAT_PM2D(property_id, description) 
		{
		}

		void Read(const utl_IPinML& pins, FloatM2D& results);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_SWITCH_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
{
	public:

		UTL_HB_PPMU_PR_SWITCH_MODE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (property_id, description, resources, VI_SWITCH_HOT) 
		{
			AddConstraint(VI_SWITCH_AUTO);
			AddConstraint(VI_SWITCH_HOT);
		}

		// no-op
		void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) 
		{
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_TIMEOUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
	public:

		UTL_HB_PPMU_PR_TIMEOUT (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_FLOAT_S (property_id, description, HB_PPMU_DEFAULT_TIMEOUT) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VCLAMP_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_VCLAMP_MAX(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_VCLAMP_POS) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VCLAMP_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_VCLAMP_MIN(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_VCLAMP_NEG) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VFORCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_VFORCE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_VOLTAGE) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VFORCE_RANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		UTL_HB_PPMU_PR_VFORCE_RANGE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D(property_id, description, resources, HB_PPMU_DEFAULT_VRANGE) 
		{
		}

		void GetConstraints(double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VRAIL_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:

		UTL_HB_PPMU_PR_VRAIL_MAX (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, resources, HB_PPMU_MAX_VRANGE) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};
 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VRAIL_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D 
{
	public:

		UTL_HB_PPMU_PR_VRAIL_MIN (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, resources, HB_PPMU_MIN_VRANGE) 
		{
		}

		void GetConstraints (double& min, double& max) const;
		void GetConstraints(int hwtype, double& min, double& max) const;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
	public:   
		UTL_HB_PPMU_PR_WAIT (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) : 
		UTL_PROPERTY_BOOL_PM1D(property_id, description, resources, false) 
		{
		}

		void Read (const utl_IPinML& pins, BoolM1D& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_WAIT_FOR_CHARGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HB_PPMU_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
{
	public:   

		UTL_HB_PPMU_PR_WAIT_FOR_CHARGE (VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int resources) 
			: UTL_PROPERTY_BOOL_PM1D(property_id, description, resources, false) {}

		void Read (const utl_IPinML& pins, BoolM1D& value); 
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY POINTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_HB_PPMU_PR_CONFIG_V*									HBPPMUConfigV;
extern UTL_HB_PPMU_PR_CONFIG_I*									HBPPMUConfigI;
extern UTL_HB_PPMU_PR_CONFIG_MODE*							HBPPMUConfigMode;
extern UTL_HB_PPMU_PR_CONNECT_PATH*							HBPPMUConnectPath;
extern UTL_HB_PPMU_PR_HS_CONNECT_MODE*					HBPPMUHsConnectMode;
extern UTL_HB_PPMU_PR_LS_CONNECT_MODE*					HBPPMULsConnectMode;
extern UTL_HB_PPMU_PR_SWITCH_MODE*							HBPPMUSwitchMode;
extern UTL_HB_PPMU_PR_GATE_STATE*								HBPPMUGateState;
extern UTL_HB_PPMU_PR_ICLAMP_MIN*								HBPPMUIClampMin;
extern UTL_HB_PPMU_PR_ICLAMP_MAX*								HBPPMUIClampMax;
extern UTL_HB_PPMU_PR_VCLAMP_MIN*								HBPPMUVClampMin;
extern UTL_HB_PPMU_PR_VCLAMP_MAX*								HBPPMUVClampMax;
extern UTL_HB_PPMU_PR_VFORCE*										HBPPMUVForce;
extern UTL_HB_PPMU_PR_VFORCE_RANGE*							HBPPMUVForceRange;
extern UTL_HB_PPMU_PR_IFORCE*										HBPPMUIForce;
extern UTL_HB_PPMU_PR_IFORCE_RANGE*							HBPPMUIForceRange;
extern UTL_HB_PPMU_PR_FORCE_TYPE*								HBPPMUForceType;
extern UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE* 		HBPPMUMeasureInvalid; 
extern UTL_HB_PPMU_PR_MEASURE_TYPE*							HBPPMUMeasureType;  
extern UTL_HB_PPMU_PR_MEASURE_VRANGE*						HBPPMUMeasureVRange; 
extern UTL_HB_PPMU_PR_MEASURE_IRANGE*						HBPPMUMeasureIRange;
extern UTL_HB_PPMU_PR_MEASURE_MODE*							HBPPMUMeasureMode; 
extern UTL_HB_PPMU_PR_MEASURE_SAMPLES*					HBPPMUMeasureSamples;
extern UTL_HB_PPMU_PR_MEASURE_DELAY*						HBPPMUMeasureDelay;  
extern UTL_HB_PPMU_PR_MEASURE_METHOD*						HBPPMUMeasureMethod;
extern UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE*			HBPPMUMeasureFilterType;
extern UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY*	HBPPMUMeasureFilterFrequency;
extern UTL_HB_PPMU_PR_TIMEOUT*									HBPPMUTimeout;
extern UTL_HB_PPMU_PR_VRAIL_MAX*								HBPPMURailMax;  
extern UTL_HB_PPMU_PR_VRAIL_MIN*								HBPPMURailMin; 
extern UTL_HB_PPMU_PR_ACCURACY*									HBPPMUAccuracy;

