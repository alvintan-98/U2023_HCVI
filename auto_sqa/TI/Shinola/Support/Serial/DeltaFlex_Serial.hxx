//******************************************************************************
//
//  Module : DeltaFlex_Serial.hxx
//  Purpose: Header file for DeltaFlex_Serial
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DeltaFlex_Serial_HXX_)
#define _DeltaFlex_Serial_HXX_

// IMPORT LIBRARIES ************************************************************

#include <ExtIntfMid.hxx>
#include <evc_RunTime.hxx>
#include "P849_Serial.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class DeltaFlex_Serial : public evm_BaseExtIntfMethod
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
      DeltaFlex_Serial( void );
      ~DeltaFlex_Serial( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      //void*   Ticker(void *arg);
      void    Ticker(ProgramControl *program);
      boolean PollSites(ProgramControl *program);
      boolean EVXA_ChkError(ProgramControl *program, EVXAStatus status, const char* context);
      boolean EVXA_ChkError(ProgramControl *program, const char* context);

   private: 
      // Here are the 'parameters' to the ExternalInterface.  The ExternalInterface
      // programmer should use these.
      const int                       max_handler_site;
      P849_Serial 		              P849;
      boolean                         user_reset;
      int *                           full_sites;
      int *                           selected_sites;
      int *                           loaded_sites;
      int                             num_loaded_sites;
      boolean                         AutoStart;
      boolean                         Running;
      boolean                         StopPoll;
      boolean                         Error;
      long                            HandlerReadyTimeout;
      long                            PollingDelay;
      int                             DumpBin;
      int                             MaxBin;
      int                             ExceedBin;
//      pthread_t                       tid;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
}; // class DeltaFlex_Serial */

#endif // _DeltaFlex_Serial_HXX_
