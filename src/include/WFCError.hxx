#ifndef WFCERROR_HXX
#define WFCERROR_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: WFCError.hxx

        Created: Scott Slocum - Apr 15, 1993

        Bugs: 

        Limitations & Side effects:

        Coding and Maintenance Information:
 ***************************************************************************/

#ifndef WFTID_HXX
#include <WFTid.hxx>
#endif
    
#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif
    
#define MAXWFCERRTXT 256
#define EVW_INVALID_ERROR -1


/***************************************************************************

  WFCompiler Error Enumeration

 ***************************************************************************/
enum  WFCErrorKey {
    WFC_NoWFTsDefined,
    WFC_UndefinedAlias,
    WFC_LSSyncMergeFail,
    WFC_MissingTiming,
    WFC_NotEnoughEdges,
    WFC_TimingBadEdge,
    WFC_FormatEdges,
    WFC_TSFormatError,
    WFC_TIFormatError,
    WFC_MissingFormat,
    WFC_FwdLSResolve,
    WFC_LoSpeedMergeFail,
    WFC_ResolveFail,
    WFC_LSResolveFail,
    WFC_PerResolveFail,
    WFC_ReduceFail,
    WFC_NoGroupsDefined,
    WFC_MaxDriveTSFail,
    WFC_MaxCompareTSFail,
    WFC_MaxPeriodTSFail,
    WFC_KAPExcessEdges,
    WFC_HFM_ForwardFail,
    WFC_HFM_Data45,
    WFC_NoWFTGlobalPeriod,
    WFC_DiffNotSuported,
    WFC_DSPSendNotSupport,
    WFC_SyncContNotSuported,
    WFC_HFM_SyncNotSuported,
    WFC_HFM_MuxNotSuported
};

	
/***************************************************************************/
enum 
   WFCErrorAction {
  WFCERROR_SIMPLE_PRINT,
  WFCERROR_TS_ERROR,
  WFCERROR_LAST_ACTION
  };

/***************************************************************************/
enum 
   WFCSection  {
  WFCERROR_RESOLVE,
  WFCERROR_REDUCE,
  WFCERROR_LOAD,
  WFCERROR_LAST_WFCSECTION
  };

/************************************************/
/*         Forward References                   */
/************************************************/
class EVW_WFCGroup;
class EVW_CCell2dArray;

/***************************************************************************/

class EVW_WFCError
{
  private:
    Severity   severity;
    char       error_text[MAXWFCERRTXT];
    char       parent_name[MAXWFCERRTXT];
    
  public:
    EVW_WFCError ();
    ~EVW_WFCError ();
    void  DebugDump (FILE* fout = stderr) const;
    void  PostError (WFCErrorKey key, ...);
    void  ProcessError (Severity, statement_id, err_type, const char *err_string,
		       int err,  const char *file, int line, ...);
    char  GetAlias(EV_WFTNameId, EV_PSIndex);
    void  SetParent(const char *);
    char *GetCellName(EVW_CCell2dArray*, int pin, int slot, char *alias = NULL);
    const char *GetPinName(int pin);
    const char *GetWftName(EV_WFTNameId);
};

class TS_Attr;
extern const char *WFC_FormatAttr (TS_Attr & attr);

#endif
