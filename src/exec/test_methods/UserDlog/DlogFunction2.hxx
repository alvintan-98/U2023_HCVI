//******************************************************************************
//
//  Module : DlogFunction2.hxx
//  Purpose: Header file for DlogFunction2
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DLOGFUNCTION2_HXX_)
#define _DLOGFUNCTION2_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <DLMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class DlogFunction2 : public evm_BaseDlogMethod
{
   public: 

      // The following functions are to be coded by the DatalogFormat programmer.
      virtual void Setup( EV_SetupDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      static  void ProgramLoad( void );
      static  void ProgramUnLoad( void );
      static  void ProcessStart( void );
      static  void ProcessEnd( void );
      static void ResetRecover( void );
      virtual void DefaultFmt(EV_DlogType,EV_DlogBase &,FILE *,boolean,void*ptr=NULL);
      virtual void GenericEvent(EV_DlogType,EV_DlogBase &,FILE *,boolean);

      // The following functions are coded by the MethodTool in the mid file.
      DlogFunction2( void );
      ~DlogFunction2( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
}; // class DlogFunction2 */

#endif // _DLOGFUNCTION2_HXX_
