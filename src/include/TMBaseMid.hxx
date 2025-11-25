#ifndef TMBASEMID_HXX
#define TMBASEMID_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: TMBaseMid.hxx - Header file for the Base Mid for TMMid, MFMid, etc.

        Created: Shelley Jeng  July 12, 1993 - basically broke out from the
		previous TMMid.hxx.

 ***************************************************************************/


#include <Mid.hxx>

/*****************************************************************************************************
				evm_BaseTMMethod
 *****************************************************************************************************/
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_BaseTMMethod : public evm_BaseMethod
#else
class evm_BaseTMMethod
#endif
{
  public:
    
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    evm_BaseTMMethod(ev_MethodType type, int version) ;
      virtual ~evm_BaseTMMethod( void );
    
    /* The following virtual functions must be defined by Method Tool (reside in the Mid) */
    virtual void		DebugDump(FILE *fout=stderr,int indent=0);
    
    void			SetReturnValue(const evm_ReturnValue& rv)	{ ReturnValue = rv; };
    const evm_ReturnValue&	GetReturnValue()				{ return ReturnValue; };
  private:
    evm_ReturnValue	ReturnValue;
    
#endif
}; /* class evm_BaseTMMethod */

/***********************************************************************************************
				evmTMBaseMidData
 ***********************************************************************************************/

enum EVM_FocusCal {
        EVM_FOCUS_CAL,
        EVM_FOCUS_CAL_AS_DEFAULT,
        EVM_STANDARD_CAL,
        EVM_USE_FOCUS_CAL_TABLE,
        EVM_USE_DEFAULT_FOCUS_CAL
};
const char* Name(EVM_FocusCal);



#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_TMBaseMidData : public evm_BaseMidData
{
  public:
    evm_TMBaseMidData(	ev_MethodType method_type,
			int		rev,
			const char*     name,
			const char*	file,
			const char*	date,
			const char*	descr,
			ExprFundementalType fund_type,
			const char*	type,
			EV_Enum*	elist,
			int		elist_size,
			EV_MidParam*	plist,
			int		plist_size,
			const char*	icon_file,
			EVM_FocusCal,
			const char*	filter	   = NULL ,
			method_siteType ms_type	   = SINGLE_SITE_METHOD,
                        const char*     build_info = ev_GetBuildId(),
                        TM_Condition the_tm_cond = ARG_SWITCH,
                        int numPhases = 0 );
      // test method condition defaults to the original which has argument
      // switch,  instead of enhanced which allow condition visibility, so that
      // we don't need to update all the original test method.  The new test
      // method will always have this argument as VISIBILITY.

    const char*	GetIconFile()			{ return IconFile; };
    EVM_FocusCal	GetFocusCal()		{ return FocusCal; };
  
//    evm_BaseTMMethod* GetMethodPtr()		{ return (evm_BaseTMMethod*) evm_BaseMidData::GetMethodPtr(); };
    
    virtual void DebugDump(FILE *fout=stderr, int indent=0);
    
  private:
    const char*			IconFile;
    EVM_FocusCal		FocusCal;
};
#endif

//
// I am stubbing out this routine for now, but hopefully this whole thing can
// be removed at some point.  All color-related code is handled by the GUI
// tools, not by the methods. - JHJ, 2001-07-29
//
inline void EVT_SetResultColor(const char*) {}

#endif
