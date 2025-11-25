// *************************************************************************************
//  Module      : ReadOperatorInputs.h
//  Description : ReadOperatorInputs include file
//
// *************************************************************************************

#if !defined(_TI_INPUT_HXX_)
#define _TI_INPUT_HXX_


#include <Unison.h>
#include <TMFamily.h>
#include <std_globs.hxx>
#include <evxa/ProgramControl.hxx>
#include <evxa/TestheadConnection.hxx>
#include "TITypes.hxx"

using namespace UTL;

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class ReadOperatorInputs : public TMFamily
{
 
 public:
    ReadOperatorInputs();
    virtual ~ReadOperatorInputs() { }

    TM_RETURN DoAction(TM_ACTION action);

    virtual TM_RETURN Execute();

    virtual BoolM     ParamCheck();

    virtual BoolM     Initialize();
    
    StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);
    
    bool                 MakeStringEntry(FILE*, TestheadConnection*, char*, int, char*);
    bool                 MakeOrdinalEntry(FILE*, TestheadConnection*, char*, int, char*, char*);
    static int           GetSimulationMode(char* tname);
    void                 AddSingleQuotes(char* cnvtstr);
    static void          TesterProfile(int profiletype, const char* profilecmt);

 protected:
    // locally defined parameter variables
    IntS                             MinorID;

 private:
    BoolS Enable;
    // characterization support
    static ReadOperatorInputs *ParamPtr;
    void   SetParamPtr() { ParamPtr = this; }
    static TMResultM Callback();
};

TM_RETURN ReadOperatorInputs::DoAction(TM_ACTION action)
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

StringS ReadOperatorInputs::FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage,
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
