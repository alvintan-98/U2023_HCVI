/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogC035DieID.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 04/01/03 13:53:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogC035DieID.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogC035DieID.cxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho  1.1     04/01/03    First release of TWPDLDataLogC035DieID **/ 
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogC035DieID.hxx
//  Purpose: Header file for TWPDLDataLogC035DieID
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGC035DIEID_HXX_)
#define _TWPDLDATALOGC035DIEID_HXX_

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

class TWPDLDataLogC035DieID : public evm_BaseUFMethod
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
      TWPDLDataLogC035DieID( void );
      ~TWPDLDataLogC035DieID( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                       LOT;
      int                         WAFER;
      int                         X;
      int                         Y;
      char*                       MISC;
      char*                       Checkbits;
      char*                       Register;
      char*                       FABID;
      char*                       WAFERID;
      char*                       DesRev;
      char*                       TestCode;
      char*                       MemRepair;
      char*                       Reserved;
      char*                       EFuseSuccess;
      TWDataType                  TWdatatype;
}; // class TWPDLDataLogC035DieID */

#endif // _TWPDLDATALOGC035DIEID_HXX_
