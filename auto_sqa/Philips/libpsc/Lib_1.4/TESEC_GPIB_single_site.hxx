//******************************************************************************
//
//  Module : TESEC_GPIB_single_site.hxx
//  Purpose: Header file for TESEC_GPIB_single_site
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TESEC_GPIB_single_site_HXX_)
#define _TESEC_GPIB_single_site_HXX_

// IMPORT LIBRARIES ************************************************************

#include <ExtIntfMid.hxx>
#include <evc_RunTime.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TESEC_GPIB_single_site : public evm_BaseExtIntfMethod
{
   public: 

      // The following functions are to be coded by the ExternalInterface programmer.
      virtual void ExtIntfInit( ProgramControl *program, const int head );
      virtual void ExtIntfInput( ProgramControl *program, int head, int hwid, int event );
      virtual void ExtIntfExit( ProgramControl *program, boolean last );
      virtual void StartTest( ProgramControl *program, const char *text_msg );
      virtual void EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);
      virtual void Resetting( ProgramControl *program,const char *text_msg );
      virtual void EndOfReset( ProgramControl *program,const char *text_msg );
      virtual void LoadTestProg( ProgramControl *program, const char *text_msg );
      virtual void EndLoadTestProg( ProgramControl *program,const char *text_msg );

      // The following functions are coded by the MethodTool in the mid file.
      TESEC_GPIB_single_site( void );
      ~TESEC_GPIB_single_site( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the ExternalInterface.  The ExternalInterface
      // programmer should use these.
      const int                       max_handler_site;
      eVt_gpib *                      gpib_port;
      boolean                         user_reset;
      boolean                         EOT_flag;
      char *                          tesec_loaded_sites;
      int *                           full_sites;
      int *                           selected_sites;
      int *                           loaded_sites;
      int                             num_loaded_sites;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
      void            use_talk(char *message);
}; // class TESEC_GPIB_single_site */

#endif // _TESEC_GPIB_single_site_HXX_
