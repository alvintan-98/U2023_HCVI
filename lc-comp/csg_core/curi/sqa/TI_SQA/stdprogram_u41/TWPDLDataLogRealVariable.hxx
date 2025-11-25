 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogRealVariable.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 03/06/02 16:16:16
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogRealVariable.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogRealVariable.hxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     03/06/02    Add units argument                   ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogRealVariable.hxx
//  Purpose: Header file for TWPDLDataLogRealVariable
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGREALVARIABLE_HXX_)
#define _TWPDLDATALOGREALVARIABLE_HXX_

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

class TWPDLDataLogRealVariable : public evm_BaseUFMethod
{
   public: 
      enum TWDataType { TWMinimumData = 0,
                        TWNominalData = 1,
                        TWExtendedData = 2,
                        TWExhaustiveData = 3
      }; // enum TWDataType

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TWPDLDataLogRealVariable( void );
      ~TWPDLDataLogRealVariable( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           name;
      char*                           units;
      EV_Float                        value;
      TWDataType                      TWdatatype;
}; // class TWPDLDataLogRealVariable */

#endif // _TWPDLDATALOGREALVARIABLE_HXX_
