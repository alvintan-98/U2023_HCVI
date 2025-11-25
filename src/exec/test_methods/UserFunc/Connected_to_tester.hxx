//******************************************************************************
//
//  Module : Connected_to_tester.hxx
//  Purpose: Header file for Connected_to_tester
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CONNECTED_TO_TESTER_HXX_)
#define _CONNECTED_TO_TESTER_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <UFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class Connected_to_tester : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );

      // The following functions are coded by the MethodTool in the mid file.
      Connected_to_tester( void );
      ~Connected_to_tester( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
}; // class Connected_to_tester */

#endif // _CONNECTED_TO_TESTER_HXX_
