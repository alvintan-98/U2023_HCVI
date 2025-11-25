//******************************************************************************
//
//  Module : SetDatalogMode.hxx
//  Purpose: Header file for SetDatalogMode
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_SETDATALOGMODE_HXX_)
#define _SETDATALOGMODE_HXX_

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

class SetDatalogMode : public evm_BaseUFMethod
{
   public: 
      enum DLModes { dlOff = 0,
                     dlOn = 1,
                     dlFailAll = 2,
                     dlTrigger = 3
      }; // enum DLModes

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      SetDatalogMode( void );
      ~SetDatalogMode( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      boolean                         Enable;
      DLModes                         DL_Mode;
}; // class SetDatalogMode */

#endif // _SETDATALOGMODE_HXX_
