// *************************************************************************************
//  Module      : TILoadBoardCheck.h
//  Description : 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include <Unison.h>
#include <TMFamily.h>

using namespace UTL;

class TILoadBoardCheck : public TMFamily
{

 public:
    TILoadBoardCheck();
    virtual ~TILoadBoardCheck() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();

    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);

 protected:
    IntS                             MinorID;

    StringS Serial_Number_Spec;
    // Serial_Number (sting) checked against the value read from the EEPROM
    // if left blank, this check is not performed but the value is reported

    StringS Revision_Spec;
    // Revision (sting) checked against the value read from the EEPROM
    // if left blank, this check is not performed but the value is reported

    UnsignedS Part_Number_Spec;
    // Part_Number (word) checked against the value read from the EEPROM
    // if left blank, this check is not performed but the value is reported

    UnsignedS Variation_Spec;
    // Variation (word) checked against the value read from the EEPROM
    // if left blank, this check is not performed but the value is reported
     
    StringS Serial_Number;
    // Value of Serial_Number field read from the Load Board EEPROM

    StringS Revision;
    // Value of Revision field read from the Load Board EEPROM

    StringS Programmed_Date;
    // Value of date when EEPROM was last modified in DD-MM-YYYY format

    UnsignedS Part_Number;
    // Value of Part_Number field read from the Load Board EEPROM

    UnsignedS Variation;
    // Value of Variation field read from the Load Board EEPROM

    BoolS                            ShowAdditionalArgs;
    BoolS                            DisableDatalog;
    TMResultM                        SimulatedTestResult;
    
 private:
    BoolS Enable;
    // characterization support
    static TILoadBoardCheck *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();
};

TM_RETURN TILoadBoardCheck::DoAction(TM_ACTION action)
{
    switch (action) {
        case TM_EXECUTE:          { return Execute(); 
                                  }
        case TM_PARAMETER_CHANGE: { SetValue(ParamCheck()); 
                                    return TM_HAS_VALUE; 
                                  }
        case TM_INITIALIZE:       { SetValue(Initialize()); 
                                    return TM_HAS_VALUE; 
                                  }
        default:                  { SetValue(BoolM(false)); 
                                    return TM_HAS_VALUE; 
                                  }
    }
}

// ****************************
// family class service methods
// ****************************

StringS TILoadBoardCheck::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
                                               const StringS ExtraMessage, const TMResultM result_break)
{
    StringS finalMessage = "  "+TestName+" "+MethodMessage+": After "+ExtraMessage;
    StringS eventString = " test ";
    IntS Zero = 0;
  
    if ( EventName.Find("OnFail") == Zero )
        eventString = " fail ";
    else if ( EventName.Find("AfterSetup") == Zero )
        eventString = " setup ";
    else if ( EventName.Find("AfterPreset") == Zero )
        eventString = " preset ";

    finalMessage = finalMessage+eventString;
  
    if ( result_break != UTL_VOID )
        finalMessage = finalMessage+result_break;
    // For next line and extra information for test methods themselves.
    finalMessage = finalMessage+"\n"+"   ";

    return finalMessage;
}
