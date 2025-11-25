/***********************************************************************
                        SCCS    INFO

        MODULE          : CTCS.hxx
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 10:57:03
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS.hxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS.hxx                         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/18/12    First releasea of CTCS               ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CTCS.hxx
//  Purpose: Header file for CTCS
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CTCS_HXX_)
#define _CTCS_HXX_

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

class CTCS : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );
      // The following functions are coded by the MethodTool in the mid file.
      CTCS( void );
      ~CTCS( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
typedef enum CTCS_Command
        {
          Start,
          Open, 
          Close, 
          Read, 
          ResetRange, 
          CheckStatus,
          SetErrorStatusFlag, 
          ClearErrorStatusFlag, 
          On, 
          Off, 
          Purge, 
          WaitForStableValue, 
          SetReg, 
          GetNumSites
        };


   private:
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      EV_String                           strval;
//    CTCS_Command                        CTCS_cmd;      
}; // class CTCS */

#endif // _CTCS_HXX_
