 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPatternSuite.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 05/16/04 20:06:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPatternSuite.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPatternSuite.hxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     03/06/02    First Release of PatternSuite support***/
/***  dvo   1.2     05/16/04    Make LogPatternSuiteDefinition bool  ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogPatternSuite.hxx
//  Purpose: Header file for TWPDLDataLogPatternSuite
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGPATTERNSUITE_HXX_)
#define _TWPDLDATALOGPATTERNSUITE_HXX_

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

class TWPDLDataLogPatternSuite : public evm_BaseUFMethod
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
      boolean                 LogPatternSuiteDefinition(evc_Log *dataptr, int nfails, int thsize, VIntArray &storage);
      void                    LogPatternSuiteSetup(evc_Log *dataptr);
      boolean                 LogPatternSuiteData(evc_Log *dataptr, int nfails, int thsize, VIntArray &storage);
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TWPDLDataLogPatternSuite( void );
      ~TWPDLDataLogPatternSuite( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           name;
      TWDataType                      TWdatatype;
}; // class TWPDLDataLogPatternSuite */

#endif // _TWPDLDATALOGPATTERNSUITE_HXX_
