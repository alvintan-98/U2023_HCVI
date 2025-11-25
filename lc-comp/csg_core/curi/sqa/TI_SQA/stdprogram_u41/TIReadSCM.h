// *************************************************************************************
//  Module      : TIReadSCM.h
//  Description : 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include <Unison.h>
#include <TMFamily.h>

using namespace UTL;

class TIReadSCM : public TMFamily
{

 public:
    TIReadSCM();
    virtual ~TIReadSCM() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();

    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);

 protected:
    IntS                             MinorID;

    StringS FirstSCM;
    StringS SecondSCM;
    StringS ThirdSCM;
    BoolS   Inclusive;

    StringS Board_Type;
    //   Five choices here, DSCM, RFSCM, MSRFSCM, HCSCM or Error out on Unkown
    //   DSCM
    //   MSRFSCM
    //   RFSCM
    //   HCSCM
    //   unknown Board Type not supported by this method

    StringS Part_Number;
    //   Four choices here, DSCM, MSRFSCM, RFSCM or HCSCM
    //   print part number for DSCM
    //   print part number for MSRFSCM
    //   print part number for RFSCM
    //   print part number for HCSCM

    StringS SCM_PartNumber;
    StringS SCM_Variation;
    StringS SCM_Revision;
    StringS SCM_SerialNumber;

    BoolS                            ShowAdditionalArgs;
    BoolS                            DisableDatalog;
    TMResultM                        SimulatedTestResult;
    
 private:
    BoolS Enable;
    // characterization support
    static TIReadSCM *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();
};

TM_RETURN TIReadSCM::DoAction(TM_ACTION action)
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

StringS TIReadSCM::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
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
