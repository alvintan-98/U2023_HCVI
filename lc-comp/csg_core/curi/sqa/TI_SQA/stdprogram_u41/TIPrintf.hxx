 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIPrintf.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 04/13/07 20:02:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIPrintf.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIPrintf.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TIPrintf            ***/
/***  dvo   1.2     04/13/07    Updates from LTX                     ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  MoDule : TIPrintf.hxx
  Purpose: include file for TIPrintf

 NOTE: This file HAS BEEN modified! Do not use the "Create" button in the Method Tool 
 with this module name or this file (and the .mid) will be overwritten.
 *****************************************************************************************/
#ifndef _TIPrintf_hxx_ 
#define _TIPrintf_hxx_ 

#include "std_globs.hxx"
#include <UFMid.hxx>
#include "ev_vsprintf.hxx"

// create the user enumerations
 
// create the UserFunction class definition
 
class TIPrintf : public evm_BaseUFMethod
{
	public:

		// The following functions are to be coded by the UserFunction programmer. 

		virtual evm_ReturnValue ExecuteWrapper(void) { return Execute(); } 
		int /*ev_multi_int32*/ Execute();
		static void ProgramLoad(); 
		static void ProgramUnLoad(); 
		static void ProcessStart(); 
		static void ProcessEnd(); 
		static void ResetRecover(); 

		// The following functions are coded by the MethodTool in the Mid. 

		TIPrintf(void);
		virtual void        DebugDump(FILE *fout=stderr,int indent=0);
		virtual void        LoadFields(expression_stack*);

		// The following functions are initially coded by the MethodTool in the cxx. 

		static const char* CompileDate();

		// data

	private:
		// Here are the 'parameters' to the UserFunction. The UserFunction programmer should use these. 
		const char*         Destination;
		const char*         FormatString;
		const char*         ArgumentList;

		// class variables
		enum
		{	MAX_ARGS = 40,
			PARSED_ARG_BUF_SIZE  = 8192
		};
		ev_vsprintf  		out;
		Expr				ExpressionArray[MAX_ARGS];
		size_t				ExprIndex;
		char				ParsedArgBuf[PARSED_ARG_BUF_SIZE];
		boolean             Error;
	    FILE*				pfOut;
		static boolean		UseJam;
		static boolean		LogErrorsToOutput;
		static SiteStatus_t SiteStatusChkNormMode;
		static SiteStatus_t SiteStatusChkEnabMode;

		// class functions
		static void			Init();
		void                ParseArgs();
		void				LogError(const char* fmt, ...);
}; // class TIPrintf 




#endif // end ifndef _TIPrintf_hxx_
