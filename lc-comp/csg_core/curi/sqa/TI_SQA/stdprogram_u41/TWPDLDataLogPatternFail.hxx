 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPatternFail.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 08/09/06 22:51:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPatternFail.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPatternFail.hxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.0     04/21/05    First Release of PatternFail support ***/
/***  dvo   1.1     07/27/05    Release to SCCS at TI                ***/
/***  msh   1.2     080906      Correct PATTERNSUITE to PATTERNFAIL  ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogPatternFail.hxx
//  Purpose: Header file for TWPDLDataLogPatternFail
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGPATTERNFAIL_HXX_)
#define _TWPDLDATALOGPATTERNFAIL_HXX_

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

class TWPDLDataLogPatternFail : public evm_BaseUFMethod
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
      boolean                 LogPatternSuiteData(evc_Log *dataptr, int nfails, int thsize, VIntArray &storage);
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TWPDLDataLogPatternFail( void );
      ~TWPDLDataLogPatternFail( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           name;
      TWDataType                      TWdatatype;

      // internal use
	  boolean                 GeneratePMessages();
      ostream&                Error();
}; // class TWPDLDataLogPatternFail */

#endif // _TWPDLDATALOGPATTERNFAIL_HXX_
