// *************************************************************************************
//  Module      : BoardIDTest.h
//  Description : Board ID test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

/** @file
@brief Defines @ref BoardIDTestMethod "BoardIDTest" Test Method */
/** @defgroup BoardIDTestMethod BoardIDTest Test Method
@ingroup Methods

The BoardIDTest Test Method is used to read the EEPROM data from the DUT
board hardware, so that user applications can check the correct hardware
is present. The method can check one DUT board EEPROM at a time. 

Each board EEPROM can be checked for part number (including part number
prefix), variation, revision, and serial number. LTX-Credence hardware
is normally identified using these fields:

    @starttable
      @startrow
         @header{ Data Field }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Part Number Prefix }
         @cell{ 3-digit number }
      @endrow
      @startrow
         @cell{ Part Number }
         @cell{ 4-digit number }
      @endrow
      @startrow
         @cell{ Variation }
         @cell{ 2-digit number }
      @endrow
      @startrow
         @cell{ Revision }
         @cell{ 2-character alphabetic }
      @endrow
      @startrow
         @cell{ Serial }
         @cell{ Alpha-numeric\, up to 8 characters }
      @endrow
    @endtable


For each EEPROM data field (part number, variation, revision, and serial
number) the method includes an enable. If the enable is true, the method
will compare the value found in the hardware against the user's limits
(these are optional). If the enable is false, the EEPROM data field is
ignored.

The PartNumberEnable controls testing of both the part number and part
number prefix.

Measurement output arguments containing the EEPROM values found are
provided for all enabled fields, and can be seen by setting
ShowAdditionalArgs to true.
 
@note The Measurement values are only valid after the block execution
has completed. They cannot be used as inputs to a CallAtEnd FunctionCall
for the same instance of  the method.

Datalog is provided for each enabled field. Since the Revision and
Serial fields return String values, and because the datalog does not
support comparison and datalog of Strings, a comparison to the limit
strings is performed within the method. A passing comparison datalogs a
zero, non-zero for failure. The string values are not reported in the
datalog. Users wishing to datalog the string values can do so, for
example, by referencing the Measurement value in a call to DLOG.Text(),
from a later test block.

LimitStructs are supported for datalog, for the Part Number Prefix,
Part Number, and Variation fields only.

SimulatedMeasurement parameters are provided for all fields. These are ignored 
unless running on a simulator, and values have been filled in for all enabled 
fields.
*/

namespace LTXC
{
    /** @brief %Test method used for checking the presence of the correct DUT loadboard */
    class BoardIDTest : public LTXC::CoreFamily
    {
     public:
        BoardIDTest();
        virtual ~BoardIDTest() { }

        /** @addtogroup BoardIDTestMethod
        @{
        @ingroup Methods */
        enum BOARD_ID_PARAMETER_ENUM { PREFIX, PART_NUMBER, VARIATION, REVISION, SERIAL_NUMBER };

        /** @par BoardIDTest Description

        The BoardIDTest Test Method Execute entry point performs the 
        following steps:
        - If @ref MethodLevelsSetup is defined and valid, it is executed
        - If @ref MethodCallAfterSetup is defined and valid, it is executed
        - The DUT board information is read from the EEPROM using 
          @ref UTL_SYSTEM::ReadDUTBoardInfo() "SYS.ReadDUTBoardInfo()"
        - The enabled fields are compared against the limits and datalogged
        - If @ref MethodCallAtEnd is defined and valid, it is executed
        - The test results are returned. The field values found are available from
          the PartPrefixMeasurement, PartNumberMeasurement, SerialMeasurement, RevisionMeasurement, and 
          VariationMeasurement output arguments
        
        No breakpoints are included in this method.        
        */
        TM_RETURN        Execute();
        /**  
        In ParamCheck the BoardIDTest method gets the data from the DUT board,
        allowing any driver errors to be checked.
        */
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodDisableDatalog */
        BoolS                            DisableDatalog;
        /** @copydetails MethodExecuteSitesSerially
        
        The BoardIDTest method always only runs the board ID checks on
        the first active site. The pass or fail results are applied to
        all active sites. ExecuteSitesSerially only changes the way the
        CallAfterSetup and CallAtEnd FunctionCall objects, if any, are
        executed.
        */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** @copydetails MethodTestLimitSource
        #USE_LIMIT_STRUCT is not supported for the Revision nor Serial Number fields.
        */
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        /** @copydetails MethodMinorID 
        If more than one field is datalogged, the MinorID is autoincremented 
        after the first field is datalogged.
        
        The MinorID does not apply if #USE_LIMIT_STRUCT is selected, unless
        the Revision or Serial fields are enabled.
        */
        IntS                             MinorID;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /**
        IDSelect chooses which DUT hardware EEPROM to interrogate, one of 
        #DUT_BOARD_IDPROM.
        */
        DUTBoardIDPromS                  IDSelect;
        /** @copydetails MethodSimulatedTestResult 
        
        In the simulator, if all enabled fields have a SimulatedMeasurement
        supplied, the SimulatedMeasurements will be tested against the limits, and
        the result will contribute to the method simulation pass or
        fail result. If any enabled fields have no SimulatedMeasurement supplied, the
        SimulatedTestResult becomes the method result.
        */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */
        
    private:
        struct perField {
            BoolS Enable;
            UnsignedS HighLimit;
            UnsignedS Found;
            UnsignedS LowLimit;
            UnsignedS SimValue;
            StringS HighLimitStr;
            StringS FoundStr;
            StringS LowLimitStr;
            StringS SimValueStr;
            IntS DlogStrLowLimit;
            IntS DlogStrHighLimit;
            LimitStruct LimitStructure;
        };
        perField Fields[5];              //sizeof(BOARD_ID_PARAMETER_ENUM)];

        EnumS1D<BOARD_ID_PARAMETER_ENUM> BoardIDFields;
        StringS1D FieldNames, DUTBoardNames;
        BoolS GotValidSimMeas;
    };
} // namespace LTXC
