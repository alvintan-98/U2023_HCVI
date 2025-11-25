/*****************************************************************************************

  MoDule : CheckOverride.hxx
  Purpose: include file for CheckOverride

 NOTE: DO NOT MODIFY THIS FILE. THIS FILE IS MACHINE GENERATED AND WILL BE
AUTOMATICALLY
      RECREATED. ANY CHANGES MADE WILL BE LOST

*****************************************************************************************/
#ifndef _CheckOverride_hxx_
#define _CheckOverride_hxx_

#include <tm_globals.h>
#include <UFMid.hxx>

#ifndef __DATE__
#define __DATE__ "NoDate"
#endif
#ifndef __TIME__
#define __TIME__ "NoTime"
#endif

// create the user enumerations

// create the UserFunction class definition

class CheckOverride : public evm_BaseUFMethod
{
        public:

                // The following functions are to be coded by the UserFunction programmer.

                virtual evm_ReturnValue ExecuteWrapper(void) { return Execute(); }
                boolean Execute();
                                static void ProgramLoad (void);
                                static void ProgramUnLoad (void);
                                static void ProcessStart (void);
                                static void ProcessEnd (void);
                                static void ResetRecover(void);

                // The following functions are coded by the MethodTool in the Mid.

                CheckOverride(void);
                virtual void        DebugDump(FILE *fout=stderr,int indent=0);
                virtual void        LoadFields(expression_stack*);

                // The following functions are initially coded by the MethodTool in the cxx.

                static const char* CompileDate();
        private:
                // Here are the 'parameters' to the UserFunction. The UserFunction programmer should use these.

}; // class CheckOverride

#endif
