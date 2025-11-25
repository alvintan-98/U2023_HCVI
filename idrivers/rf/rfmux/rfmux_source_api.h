/*
 * @file rfmux_source_api.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          01/08/2023           Created skeleton Idriver based on HMM.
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
#include "rfmux_config.h"

// #include "rf/support/idriver/rfFixtureCal/RfFixtureCalMgr.h"
// #include "rfNet/FrequencyList.h"
// #include "udc_autocal.h"

typedef std::map<std::pair<int, int>, std::vector<bool>> SPLIT_CONNECT_STATE;
typedef std::map<std::pair<int, int>, std::vector<int>> SPLIT_PORT_STATE;
typedef std::map<std::pair<int, int>, int> SPLIT_REF_PORTS;

namespace RFMUX
{
    class RFMUX_SOURCE_SUPPORT
    {
        double m_user_level[(RFMUX_MAX_PORTS / 2)][2]; //keep track of user levels
        std::vector<double> m_port_dsa_split[RFMUX_PORT_MODULES];
        SPLIT_CONNECT_STATE m_ports_connected_split;
        SPLIT_PORT_STATE m_port_list_split;
        SPLIT_REF_PORTS m_ref_port_map;
        
    public:
        static RFMUX_SOURCE_SUPPORT &Get(); 
        
        double GetUserLevel(int port, int tone);    
        void SetUserLevel(int port, int tone, double value);
        double GetSourceCalFactorDelta(int portNum, double freq, double userLevel, bool linearity, bool nominal, bool isSplitMode, double userDSA, int sourcePath, unsigned genOpt);
        double GetSourceCalFactors(const int portNumber, const bool splitMode, const unsigned int sourcePath, const int genOpt, const bool adjOn, const double frequency);
        double GetNominalCalFactors(const unsigned int portNum, const double frequency, const bool splitMode, bool refModeOnly);
        double GetSourceDsaCalfactorSplit(const unsigned portNum, const double frequency, const double dsaComp, const bool isSplitMode);
        double GetSourceDsaCalfactorMux(const unsigned portNum, const double frequency, const int dsaStep, const bool splitMode);       
        int GetSourceSplitRefPort (int anyPortInSection);
        void SetSourceSplitRefPort (int refPort);
        
        //std::vector<int>& GetPortListSplit(const unsigned int moduleNum);
        std::vector<double>& GetPortDsaListSplit(const unsigned int moduleNum);
        SPLIT_CONNECT_STATE& GetPortsConnectedSplit()
        {
            return m_ports_connected_split;
        }
        
        SPLIT_PORT_STATE& GetPortListSplit()
        {
            return m_port_list_split;
        }        
        void SetSplitModeConnectionState(const unsigned int moduleNum, const unsigned int moduleSection, const unsigned int moduleOutputLeg);
        void SetPortListSplit(const unsigned int moduleNum, const unsigned int moduleSection, const unsigned int portNum);
        
        void ClearSplitModeCache();
        void ClearUserLevelCache();   
        
        RF_PERFORMANCE m_perfMode;
        
    };
    
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Called via RF.SetSource(pinml, ...)
    //   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_SOURCE
    class UTL_RFMUX_PR_SOURCE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_SOURCE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
        bool SetSourcePath(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value, FloatM1D& updatedLevels);
        bool SetSourcePathSplit();
    };
    
    class UTL_RFMUX_PR_FREQUENCY_TONE_1 : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_RFMUX_PR_FREQUENCY_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            void GetConstraints(double& mini, double& maxi) const;
    };
    
    class UTL_RFMUX_PR_FREQUENCY_TONE_2 : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_RFMUX_PR_FREQUENCY_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            void GetConstraints(double& mini, double& maxi) const;
    };    
    
    class UTL_RFMUX_PR_LEVEL_TONE_1 : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_RFMUX_PR_LEVEL_TONE_1(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            void GetConstraints(double& mini, double& maxi) const;
            void Get(const utl_IPinML& pins, FloatM1D& value) override;
    };
    
    class UTL_RFMUX_PR_LEVEL_TONE_2 : public Xfer_PROPERTY_FLOAT_PM1D {
        public:
            UTL_RFMUX_PR_LEVEL_TONE_2(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
            void GetConstraints(double& mini, double& maxi) const;
            void Get(const utl_IPinML& pins, FloatM1D& value) override;
            
    };    

	class UTL_RFMUX_PR_LEVEL_CONSTRAINTS : public Xfer_PROPERTY_STRUCT_PINML
    {
    public:
        UTL_RFMUX_PR_LEVEL_CONSTRAINTS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) :
                Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr)
        {
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    };

}
    
