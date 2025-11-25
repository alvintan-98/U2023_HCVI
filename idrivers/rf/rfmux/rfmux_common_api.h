/*
 * @file rfmux_common_api.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/23/2023           Created, Only add common API's into this file.
 *
 */

#pragma once
#include "rfmux_driver.h" // first include to assure can build standalone
#include "UTLPropertyPM1D.h"
#include "UTLPropertyPM2D.h"
#include "UTLPropertyS.h"
#include "UTLRFSupport.h" // requires include UTLWaveformManager.h first
#include "UTLXferProperty.h"

namespace RFMUX
{
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // PROPERTY CLASSES
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Called via RF.ResolveSetup("setupName")
    //   RFSetupManager->ResolveSetup called just prior to this property.
    //   This is a "Do nothing" class, setup is resolved by Xfer mechanism
    class UTL_RFMUX_PR_SETUP : public UTL_PROPERTY_STRING_S
    {
    public:
        UTL_RFMUX_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S(property_id, description, "") {}
        void Write(const StringS &value);
    private:
        bool CheckPortModuleConstraint(UTL_RF_SETUP *curSetup);
        void GetRefPortandAllSecPortsStringSFromPort (int port, StringS& refPortStringS, StringS& allSecPortsStringS);
    };
    
    // called via SelectSetup() or indirectly via ResolveSetup()
    class UTL_RFMUX_PR_SETUP_INIT : public UTL_PROPERTY_STRING_S
    {
    public:
        UTL_RFMUX_PR_SETUP_INIT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRING_S(property_id, description, "") {}
        void Write(const StringS &setupName);
    };
    
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Called via RF.Initialize()
	class UTL_RFMUX_PR_INITIALIZE : public UTL_PROPERTY_INT
	{
		public:
			UTL_RFMUX_PR_INITIALIZE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT (property_id, description) {}
			void Write(const int& value);
	};

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Called via RF.Prepare()
    //   RFSetupManager contains Setup to prepare.
    class UTL_RFMUX_PR_PREPARE : public UTL_PROPERTY_INT
    {
    public:
        UTL_RFMUX_PR_PREPARE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_INT(property_id, description) {}
        void Write(const int &value);
    };
 	
    class UTL_RFMUX_PR_TERMINATION : public Xfer_PROPERTY_INT_PINML
	{
		public:
			UTL_RFMUX_PR_TERMINATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_INT_PINML(property_id, description, xfrHlpr) {}
			void Write (const utl_IPinML& pins, const int& value);
	};
	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// user DSA, controlled by RF.SetAttenUser()  
    class UTL_RFMUX_PR_ATTEN_USER_DSA : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
      
            // constructor
             UTL_RFMUX_PR_ATTEN_USER_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
             UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0), _lastActiveSetupId(-1)
             {
             }

             bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
             void Write (const utl_IPinML& pins, const FloatM1D& value);
             int GetLastActiveSetupId() { return _lastActiveSetupId; };
             bool IsBeingUsed() { return _lastActiveSetupId != -1; };
             void ClearDSACache();
             double GetUserAtten(int pinNum);
        private:
            int _lastActiveSetupId;
            std::map <int, double> _pinToUserAttenMap;
    };
    
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // UTL_RFMUX_PR_START
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class UTL_RFMUX_PR_START : public Xfer_PROPERTY_INT_PINML
    {
    public:
	  UTL_RFMUX_PR_START(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_INT_PINML(property_id, description, xfrHlpr) {}
      void Write(const utl_IPinML& pins, const int& value);
    };
  
}