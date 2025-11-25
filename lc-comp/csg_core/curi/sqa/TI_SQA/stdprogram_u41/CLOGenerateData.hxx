 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : CLOGenerateData.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 06/17/10 11:40:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CLOGenerateData.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CLOGenerateData.hxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     07/11/08    First release of CorrelationLockout  ***/
/***  dvo   1.2     06/17/10    Add CLOFunctionType enum for control ***/
/***                            of Cadence CorrelationLockout fns    ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CLOGenerateData.hxx
//  Purpose: Header file for CLOGenerateData
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CLOGENERATEDATA_HXX_)
#define _CLOGENERATEDATA_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <UFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class CLOGenerateData : public evm_BaseUFMethod
{
   public: 
      enum CLOFunctionType { CLO_NONE = 0,
                             CLO_GENERATE = 1,
                             CLO_VERIFY = 2
      }; // enum CLOFunctionType

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      CLOGenerateData( void );
      ~CLOGenerateData( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      EV_String                           TestName;
      EV_String                           FileName;
      EV_Float                            MeasValue;
      EV_Float                            LowLimit;
      EV_Float                            HighLimit;
}; // class CLOGenerateData */

#endif // _CLOGENERATEDATA_HXX_
