/*
 * @file rfmux_measure_api.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/30/2023           Added UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF support.
 *@author Venkat Kandasamy          05/23/2023           Moved from rfmux_props.cpp, Only add measure specific API's into this file.
 *
 */

#pragma once
#include "rfmux_driver.h" // first include to assure can build standalone
#include "UTLPropertyPM1D.h"
#include "UTLPropertyPM2D.h"
#include "UTLPropertyS.h"
#include "UTLWaveformManager.h"
#include "UTLRFSupport.h" // requires include UTLWaveformManager.h first
#include "UTLXferProperty.h"
#include "rf/diag/RFDiag.h"

// #include "rf/support/idriver/rfFixtureCal/RfFixtureCalMgr.h"
// #include "rfNet/FrequencyList.h"
// #include "udc_autocal.h"

namespace RFMUX
{
    class RFMUX_MEASURE_SUPPORT
    {
    public:
        static RFMUX_MEASURE_SUPPORT &get();     

        std::vector<int> GetRFMUXResourceNums();
        std::map<int, int> resourceToModuleSectMap;    // resource number to module section (1-8) (1 + 2 = sections of module1, 3 + 4 = sections of module2, etc)
        std::map<int, int> activeResourceInModuleSect; // current active resource for module section
        std::map<int, double> msrPathCalfactor; // store latest calfactor per resource for use in RFMUXInsertionLossLookup
        bool SetMeasurePath(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value, bool isUserMeasure);
        double GetMeasureDSACalfactor(int pinNumber, double freq, int dsaStep);
        void GetBasePinML(const PinML& overlayPins, unsigned short setupType, PinML& basePins);
        double GetNominalCalFactors(const unsigned int portNum, const double frequency);
        
    };

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Called via RF.SetMeasure(pinml, ...)
    //   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
    class UTL_RFMUX_PR_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    };

    class UTL_RFMUX_PR_AVERAGE_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>
    {
    public:
        UTL_RFMUX_PR_AVERAGE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>(property_id, description, xfrHlpr, max_chans, RF_AVERAGE_UTP)
        {
            AddConstraint(RF_AVERAGE_UTP);
            AddConstraint(RF_AVERAGE_POWER);
        }
    };

    class UTL_RFMUX_PR_ENVELOPE_POWER : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_ENVELOPE_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    };

    class UTL_RFMUX_PR_DIG_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_DIG_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    };

    class UTL_RFMUX_PR_USER_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    };

    class UTL_RFMUX_PR_MEASURE_START : public Xfer_PROPERTY_INT_PINML
    {
    public:
        UTL_RFMUX_PR_MEASURE_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_INT_PINML(property_id, description, xfrHlpr), m_task(UTL_RF_MEASURE_TASK_NUM) {}
        void Write(utl_IPinML const &pins, int const &value);
        void SetTask(UTL_RF_MEASURE_TASK_ENUM task) { m_task = task; }
        UTL_RF_MEASURE_TASK_ENUM GetTask() { return m_task; }

    private:
        UTL_RF_MEASURE_TASK_ENUM m_task;
    };

   class UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ : public Xfer_PROPERTY_FLOAT_PM2D {
        public:
            UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
            //FloatM2D m_td_data;
            //FloatM1D m_fd_data_m1d[4];
    };
    
    class UTL_RFMUX_PR_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
        UTL_RFMUX_PR_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans) {}
        void Read (const utl_IPinML& pins, FloatM1D& value);
        FloatM2D m_td_data;
    };
    
    class UTL_RFMUX_PR_TIME_DOMAIN_READ : public Xfer_PROPERTY_FLOAT_PM2D {
        public:
            UTL_RFMUX_PR_TIME_DOMAIN_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
            void Read (const utl_IPinML& pins, FloatM2D& value);
	};
	
	class UTL_RFMUX_PR_MEASURE_FREQUENCY : public Xfer_PROPERTY_FLOAT_PM1D {
    public:
        UTL_RFMUX_PR_MEASURE_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
        bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
        void GetConstraints(double& mini, double& maxi) const;
    };
    
    class UTL_RFMUX_PR_MEASURE_MODE : public Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>
	{
		public:
 			UTL_RFMUX_PR_MEASURE_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr,int max_chans) : Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE> (property_id, description, xfrHlpr, max_chans, RF_SCALAR) 
			{
				AddConstraint(RF_SCALAR);
				AddConstraint(RF_INCIDENT);
				AddConstraint(RF_REFLECTED);
			}
	};

    class UTL_RFMUX_PR_LO_FREQUENCY : public Xfer_PROPERTY_FLOAT_PM1D {
	public:
	    UTL_RFMUX_PR_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans) {}
	    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	    void GetConstraints(double& mini, double& maxi) const;
	};

    class UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF : public Xfer_PROPERTY_STRUCT_PINML
	{
	public:
        UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    };
    
    class UTL_RFMUX_PR_RF_CALFACTOR : public Xfer_PROPERTY_FLOAT_PM1D
    {
	public:
	    UTL_RFMUX_PR_RF_CALFACTOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans) {}
	    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
	    void GetConstraints(double& mini, double& maxi) const;
	};
	
	class UTL_RFMUX_PR_READ_RF_CALFACTORS : public Xfer_PROPERTY_FLOAT_PM1D
	{
		public:		
		    UTL_RFMUX_PR_READ_RF_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D(property_id, description, xfrHlpr, max_chans) {}
			void Read(const utl_IPinML& pins, FloatM1D& results);
	};
	
	class UTL_RFMUX_PR_READ_CALFACTORS : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_READ_CALFACTORS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    };


}
