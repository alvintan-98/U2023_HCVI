/*****************************************************************************************

  MoDule : Printf.hxx
  Purpose: include file for Printf

 NOTE: This file HAS BEEN modified! Do not use the "Create" button in the Method Tool 
 with this module name or this file (and the .mid) will be overwritten.
 *****************************************************************************************/
#ifndef _Printf_hxx_ 
#define _Printf_hxx_ 

#include <tm_globals.hxx>
#include <UFMid.hxx>
#include "ev_vsprintf.hxx"

EV_SCCS_STRINGS( SCCS_Printf_HXX, "%Z% %G% %I% %M% LTX") 

#ifndef __DATE__
#define __DATE__ "NoDate"
#endif
#ifndef __TIME__
#define __TIME__ "NoTime"
#endif

// create the user enumerations
 
// create the UserFunction class definition
 
class Printf : public evm_BaseUFMethod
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

		Printf(void);
		virtual void        DebugDump(FILE *fout=stderr,int indent=0);
		virtual void        LoadFields(expression_stack*);

		// The following functions are initially coded by the MethodTool in the cxx. 

		static const char* CompileDate();

		// data

	private:
		// Here are the 'parameters' to the UserFunction. The UserFunction programmer should use these. 
		char*               Destination;
		char*               FormatString;
		char*               ArgumentList;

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
}; // class Printf 




#endif // end ifndef _Printf_hxx_
