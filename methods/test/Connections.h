// *************************************************************************************
//  Module      : Connections.h
//  Description : Connections test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

/** @file
@brief Defines @ref ConnectionsMethod "Connections" Test Method */

/** @defgroup ConnectionsMethod Connections Method
@ingroup Methods */

namespace LTXC
{
    /** @brief %Test method used for tester connections to the DUT */
    class Connections : public LTXC::CoreFamily
    {
     public:
        /** @addtogroup ConnectionsMethod
        @ingroup Methods 
        @{ */
        /** Connections test method action enum */
        enum CONNECTION_ENUM { 
            NO_ACTION,              ///< No action taken
            CONNECT_TO_DUT,         ///< Connect pin, PS, or VI to DUT
            DISCONNECT_FROM_DUT,    ///< Disconnect pin, PS, or VI from DUT
            ENABLE_HIGH,            ///< Open control relay driver
            ENABLE_LOW,             ///< Close control relay driver
            ENABLE_DUT_POWER,       ///< Enables DUT board power supplies, see @ref SYSTEM_DUT_Power
            DISABLE_DUT_POWER       ///< Disables DUT board power supplies
        };
        /** @} */
        
        Connections();
        virtual ~Connections() { }
    
        // method entry points
        /** @defgroup ConnectionsMethod Connections Method
        @{
        @ingroup Methods

        The Connections test method is used to control connections of
        tester resources to the device. 

        This method can control the connections for pins designated as
        #PINTYPE_DIGITAL_PIN, #PINTYPE_VI_PIN, #PINTYPE_CBIT_PIN,
        #PINTYPE_SERDES_PIN and #PINTYPE_RESOURCE_PIN in the Adapterboard PinType.
        However, the PinTypes cannot be a mix of types in a single call.
        */
        /** @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
    
     protected:
        // locally defined parameter variables
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        PinControl - #CONNECTION_ENUM expression selects pin action.
        
        Available actions are:
        @starttable
          @startrow
             @header{ Value }
             @header{ Description }
             @header{ Allowed Pin Types }
          @endrow
          @startrow
             @cell{ #NO_ACTION }
             @cell{ No action taken }
             @cell{ All }
          @endrow
          @startrow
             @cell{ #CONNECT_TO_DUT }
             @cell{ Connect pin to DUT }
             @cell{ DigitalPin\, VIPin\, SerdesPin }
          @endrow
          @startrow
             @cell{ #DISCONNECT_FROM_DUT }
             @cell{ Disconnect pin from DUT }
             @cell{ DigitalPin\, VIPin\, SerdesPin }
          @endrow
          @startrow
             @cell{ #ENABLE_HIGH }
             @cell{ Open control relay driver }
             @cell{ CBIT }
          @endrow
          @startrow
             @cell{ #ENABLE_LOW }
             @cell{ Close control relay driver }
             @cell{ CBIT }
          @endrow
          @startrow
             @cell{ #ENABLE_DUT_POWER }
             @cell{ Enables DUT board power supplies }
             @cell{ Resource, see @ref SYSTEM_DUT_Power }
          @endrow
          @startrow
             @cell{ #DISABLE_DUT_POWER }
             @cell{ Disables DUT board power supplies }
             @cell{ Resource }
          @endrow
        @endtable

        The default value for this parameter is #NO_ACTION.
        */
        EnumS<CONNECTION_ENUM>           PinControl;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */
    };
} // namespace LTXC
