

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : AddEnums.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 07/02/02 14:22:25
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.AddEnums.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  AddEnums.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First releae of AddEnums             ***/
/***   dvo  1.1     07/02/02    Update with new LTX code so it can   ***/
/***                            run at ProcessStart                  ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : AddEnums.hxx
//  Purpose: Header file for AddEnums
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_ADDENUMS_HXX_)
#define _ADDENUMS_HXX_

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

class AddEnums : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      AddEnums( void );
      ~AddEnums( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           FileName;
      static boolean                  DebugMode;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
}; // class AddEnums */

#endif // _ADDENUMS_HXX_
