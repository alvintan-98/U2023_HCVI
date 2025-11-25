#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//  This file defines the hmm property classes.
//   There are no global parameters defined here.
#include "include/dev/UTLPropertyPM1D.h"
#include "include/dev/UTLPropertyPM2D.h"
#include "include/dev/UTLPropertyS.h"
#include "include/dev/UTLWaveformManager.h"
#include "include/dev/UTLRFSupport.h"
#include "include/dev/UTLXferProperty.h"
#include "hmm_driver.h"
#include "rf/diag/RFDiag.h"
#include <string>
#include "include/dev/UTLRFSetupManager.h"
#include "support_lib/rf/rf_lb_main.h"

namespace mmWave_HMM
{
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// PROPERTY CLASSES
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.ResolveSetup("setupName") 
	//   RFSetupManager->ResolveSetup called just prior to this property.
	class UTL_HMM_PR_SETUP : public UTL_PROPERTY_STRING_S {
	public:
	    UTL_HMM_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S (property_id, description, "") {}
            void Write(const StringS& value);
        private:
            bool CheckPortModuleConstraint(UTL_RF_SETUP *curSetup);
            bool ResolveMeasure(UTL_RF_SETUP *curSetup);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.Initialize() 
	//   RFSetupManager contains Setup to prepare.
	class UTL_HMM_PR_INITIALIZE : public UTL_PROPERTY_INT {
	public:
	    UTL_HMM_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
            void Write(const int& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.Prepare() 
	//   RFSetupManager contains Setup to prepare.
	class UTL_HMM_PR_PREPARE : public UTL_PROPERTY_INT {
	public:
	    UTL_HMM_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
            void Write(const int& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.SetDigitizer(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_HMM_PR_DIG_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML {
	public:
	    UTL_HMM_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML (property_id, description, xfrHlpr) {}
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

            unsigned int m_averages;
            UTL_RF_DIG_MEASURE_COPY_STRUCT m_st;
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.StartMeasure(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_HMM_PR_MEASURE_START : public Xfer_PROPERTY_INT_PINML {
	public:
	    UTL_HMM_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_INT_PINML(property_id, description, xfrHlpr), m_task(UTL_RF_MEASURE_TASK_NUM) {}
            void Write (utl_IPinML const &pins, int const &value);
            void StartScalar(utl_IPinML const &pins);
            void SetTask(UTL_RF_MEASURE_TASK_ENUM task) { m_task = task; }
            UTL_RF_MEASURE_TASK_ENUM GetTask() { return m_task; }
        private:
            FloatM2D m_td_data;
            UTL_RF_MEASURE_TASK_ENUM m_task;
	};

	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.ReadTimeDomain(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_HMM_PR_TIME_DOMAIN_READ_DATA : public Xfer_PROPERTY_STRUCT_PINML {
	public:
	    UTL_HMM_PR_TIME_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            UnsignedM offset;
            unsigned int samples;
            RF_DATA_MODE dataMode;
	};

	class UTL_HMM_PR_TIME_DOMAIN_READ : public Xfer_PROPERTY_FLOAT_PM2D {
	public:
	    UTL_HMM_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
            // read data using multithreading
            void ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, FloatM2D& data, const short pinIndex = -1, const bool enableFir = false);
            double Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high);
            void TimeDomainFilter (double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high);
            void BuildFIRFilter (const utl_IPinMLIter i_pin, const double rate);
            // temporary storage
            FloatM2D firFilter;
            FloatM2D timeDomainData;
	};

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Called via RF.ReadFrequencyDomain(pinml, ...) 
        class UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA : public Xfer_PROPERTY_STRUCT_PINML {
        public:
            UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) :  Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) 
            {
                m_fft_type = RF_LOG_DBM;
                m_data_mode = RF_DATA_RAW;
            }
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

            // storage for data types
            RF_FREQUENCY_DOMAIN_MODE m_fft_type;
            RF_DATA_MODE m_data_mode;
        };

	class UTL_HMM_PR_FREQUENCY_DOMAIN_READ : public Xfer_PROPERTY_FLOAT_PM2D
        {
        public:
            UTL_HMM_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
            FloatM2D m_td_data;
            FloatM1D m_fd_data_m1d[4];
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM1D
        {
        public:
            UTL_HMM_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans, -200.0) {}
            void Read (const utl_IPinML& pins, FloatM1D& value);
            FloatM2D m_td_data;
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_USER_MEASURE_READ_DATA : public Xfer_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_USER_MEASURE_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

            // temporary storage
            FloatS1D m_bandwidths;
            FloatS1D m_frequencies;
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_USER_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM2D
        {
        public:
            UTL_HMM_PR_USER_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
            FloatM2D m_td_data;
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_ENVELOPE_POWER : public Xfer_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_ENVELOPE_POWER_READ : public Xfer_PROPERTY_FLOAT_PM1D
        {
        public:
            UTL_HMM_PR_ENVELOPE_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans, -200.0) {}
            void Read (const utl_IPinML& pins, FloatM1D& value);
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_SET_USERCAL : public Xfer_PROPERTY_STRUCT
        {
        public:
            UTL_HMM_PR_SET_USERCAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT (property_id, description, xfrHlpr), userCal(NULL) {}
            void Write (const UTL_GENERIC_STRUCT& value);
            RFUserCal* getUserCal() { return (userCal ? (userCal->isOn() ? userCal : NULL) : NULL); }
        private:
            RFUserCal* userCal;
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_MEASURE_LO_FREQUENCY : public Xfer_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_MEASURE_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML (property_id, description, xfrHlpr) {}
            bool Validate ( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
            void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_LO_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_LO_FREQUENCY : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_HMM_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            void GetConstraints(double& mini, double& maxi) const;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_MEASURE_FREQUENCY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_MEASURE_FREQUENCY : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_HMM_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
            void GetConstraints(double& mini, double& maxi) const;
	};

	//--------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AVERAGE_MODE
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_AVERAGE_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> {
        public:
            UTL_HMM_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) :
                Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE> (property_id, description, xfrHlpr, max_chans, RF_AVERAGE_UTP)
            {
                AddConstraint(RF_AVERAGE_UTP);
                AddConstraint(RF_AVERAGE_POWER);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_FILTER_TYPE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// stores the measure filter type
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_FILTER_TYPE : public Xfer_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> {
        public:
            UTL_HMM_PR_FILTER_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE> (property_id, description, xfrHlpr, max_chans, RF_FILTER_LOW_PASS)
            {
                AddConstraint(RF_FILTER_NONE);
                AddConstraint(RF_FILTER_LOW_PASS);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_IF_OUTPUT
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_IF_OUTPUT : public Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE> {
        public:
            UTL_HMM_PR_IF_OUTPUT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, xfrHlpr, max_chans, CONNECT_OFF) 
            {
                AddConstraint(CONNECT_OFF);
                AddConstraint(CONNECT_ON);
            }
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_IF_OUTPUT_PATH
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//typedef	enum
	//{
	//	IF_OUTPUT_OFF	= 0,
	//	DIGITIZER_CONN	= 1,
	//	EXTERNAL_CONN	= 2,
	//	MONITOR_CONN	= 4

	//}  LocalIFOutput;

	class UTL_HMM_PR_IF_OUTPUT_PATH : public Xfer_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT> {
        public:
            UTL_HMM_PR_IF_OUTPUT_PATH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT> (property_id, description, xfrHlpr, max_chans, RF_IF_TO_ANALOG_MONITOR) 
            {
                AddConstraint(RF_IF_TO_ANALOG_MONITOR);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_MEASURE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_MEASURE_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> {
        public:
            UTL_HMM_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, xfrHlpr, max_chans, RF_SCALAR) 
            {
                AddConstraint(RF_SCALAR);
                AddConstraint(RF_REFLECTED);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_MEASURE_PERFORMANCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_MEASURE_PERFORMANCE : public Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE> {
        public:
            UTL_HMM_PR_MEASURE_PERFORMANCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : 
                Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE> (property_id, description, xfrHlpr, RF_PERFORMANCE_HIGH_LINEARITY) 
            {
                AddConstraint(RF_PERFORMANCE_HIGH_LINEARITY);
                AddConstraint(RF_PERFORMANCE_HIGH_SNR);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_PATH_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_PATH_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> {
        public:
            UTL_HMM_PR_PATH_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (property_id, description, xfrHlpr, max_chans, RF_PATH_NORMAL)
            {
                AddConstraint(RF_PATH_NORMAL);
                AddConstraint(RF_PATH_LOCKED);
            }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_PRECISION
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_PRECISION : public Xfer_PROPERTY_ENUM_PM1D<RF_PRECISION> {
        public:
                UTL_HMM_PR_PRECISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                    Xfer_PROPERTY_ENUM_PM1D<RF_PRECISION> (property_id, description, xfrHlpr, max_chans, RF_LOW_PRECISION)
                {
                    AddConstraint(RF_HIGH_PRECISION);
                    AddConstraint(RF_LOW_PRECISION);
                }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_SEQUENCE_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_SEQUENCE_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> {
        public:
            UTL_HMM_PR_SEQUENCE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : 
                Xfer_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE> (property_id, description, xfrHlpr, max_chans, RF_SEQUENCE_INTERNAL)
            {
                AddConstraint(RF_SEQUENCE_INTERNAL);
                AddConstraint(RF_SEQUENCE_USER);
            }
	};

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_SYNC_MODE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_SYNC_MODE : public Xfer_PROPERTY_ENUM_S<RF_SYNC_MODE> {
        public:
            UTL_HMM_PR_SYNC_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : 
                Xfer_PROPERTY_ENUM_S<RF_SYNC_MODE> (property_id, description, xfrHlpr, RF_SYNC_MODE_SYNCHRONOUS) 
            {
                AddConstraint(RF_SYNC_MODE_SYNCHRONOUS);
                AddConstraint(RF_SYNC_MODE_ASYNCHRONOUS);
            }
	};

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AUTOCAL_CONNECT 
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_AUTOCAL_CONNECT : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_AUTOCAL_CONNECT( UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
                UTL_PROPERTY_STRUCT_PINML(property_id, description)
            {}

            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AUTOCAL_CONNECT_MODE 
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // stores the autocal loadboard type
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_AUTOCAL_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE>
        {
          public:
            UTL_HMM_PR_AUTOCAL_CONNECT_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) :
                UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE> (property_id, description, max_chans, RF_AUTOCAL_EXTERNAL_SOURCE)
            {
              AddConstraint(RF_AUTOCAL_EXTERNAL_SOURCE); // HMM autocal hard-wired for external source, cannot disconnect, just turn on/off
            }
        };

        //--------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AUTOCAL_FACTORS_READ 
        //--------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_AUTOCAL_FACTORS_READ : public UTL_PROPERTY_FLOAT_PM2D
        {
        public:
            UTL_HMM_PR_AUTOCAL_FACTORS_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
                UTL_PROPERTY_FLOAT_PM2D(property_id, description)
            {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
        };

        //--------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA 
        //--------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA (UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
                UTL_PROPERTY_STRUCT_PINML(property_id, description)
            {}
            bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

        //--------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_AUTOCAL_FILEINFO 
        //--------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_AUTOCAL_FILEINFO : public UTL_PROPERTY_BOOL_S
        {
          public:
            UTL_HMM_PR_AUTOCAL_FILEINFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
                UTL_PROPERTY_BOOL_S(property_id, description, true)
            {}
        };
        
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // UTL_HMM_PR_TERMINATION
        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        class UTL_HMM_PR_TERMINATION : public Xfer_PROPERTY_INT_PINML
        {
            public:
                UTL_HMM_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_INT_PINML(property_id, description, xfrHlpr) {}
                void Write (const utl_IPinML& pins, const int& value);
        };

        class UTL_HMM_PR_OVERLAY_CONTROL : public Xfer_PROPERTY_STRUCT_PINML
        {
            public:
                UTL_HMM_PR_OVERLAY_CONTROL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML (property_id, description, xfrHlpr) {}
                void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_READ_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_READ_CALFACTORS : public Xfer_PROPERTY_STRUCT_PINML
	{
		public:
			UTL_HMM_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr);
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			
			double* ReadIFFrequency(const int instance, const int port, const double frequency, int* num_factors = NULL);
			FACTOR_TYPE* Get(const RF_CALIBRATION_COEFFICIENT_TYPE factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency, const bool interpolate = true, FACTOR_TYPE* offset = NULL, const bool error = true, int* num_factors = NULL);
			double m_frequency;
			RF_NOISE_CALFACTOR_TYPE m_noiseFactorType;
			PinML m_vector2ndPort;
			FloatM1D m_if_frequencies;
			FloatM1D m_bandwidths;
	};
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_HMM_PR_READ_IF_CALFACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_HMM_PR_READ_IF_CALFACTORS : public Xfer_PROPERTY_FLOAT_PM1D 
	{
		public:
			UTL_HMM_PR_READ_IF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans, 0.0) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};
}
