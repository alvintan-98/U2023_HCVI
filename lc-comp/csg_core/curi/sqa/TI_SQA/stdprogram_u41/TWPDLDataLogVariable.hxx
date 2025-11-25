
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogVariable.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 03/06/02 16:50:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogVariable.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogVariable.hxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     03/06/02    First release of TWPDLDataLogVariable***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogVariable.hxx
//  Purpose: Header file for TWPDLDataLogVariable
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGVARIABLE_HXX_)
#define _TWPDLDATALOGVARIABLE_HXX_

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

class TWPDLDataLogVariable : public evm_BaseUFMethod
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
      TWPDLDataLogVariable( void );
      ~TWPDLDataLogVariable( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           name;
      int                             value;
      TWDataType                      TWdatatype;
}; // class TWPDLDataLogVariable */

#endif // _TWPDLDATALOGVARIABLE_HXX_
