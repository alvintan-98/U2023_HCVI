// *************************************************************************************
//  Module      : AddEnums.h
//  Description : Add Enums header file 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#if !defined(_ADDENUMS_HXX_)
#define _ADDENUMS_HXX_

#include <Unison.h>
#include <TMFamily.h>

using namespace UTL;

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************


class AddEnums : public TMFamily
{
 
 public:
    AddEnums();
    virtual ~AddEnums() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();
	
	virtual void      ProcessStart();
    
    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);
    

 protected:
    // locally defined parameter variables
    IntS                            MinorID;
    char*                           FileName;
    static bool                     DebugMode;


 private:
    BoolS Enable;
    // characterization support
    static AddEnums *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();
};

TM_RETURN AddEnums::DoAction(TM_ACTION action)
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

StringS AddEnums::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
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

#endif // _TI_INPUT_HXX_
