////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "Main.h"
#include "BuildPat.h"
#include "ev_signal.hxx"
#include "evx_commands.hxx"
#include <unistd.h>
#include <X11/Xlib.h>

#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK("Development");

// static member variables
Main::ExitType   Main::_exitRequest = Main::GoodExit;
int              Main::_exitSig     = 0;
EV_TESTPROGSTATE Main::_saveState   = EV_TP_READY;
bool             Main::_debug       = getenv("DEBUG_PATBLD") != 0;


//------------------------------------------------------------------------------
int cleanup(int ret, bool trCleanup = false)
{
  bool crash = Main::isCrash();

  // Try to lock - if we don't lock, that's OK
  // The behavior here appears to be that even if we saw a crash, if we can access shmem,
  // we notify 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!crash || tryShmLock) { // shared memory is viable
    // If we didn't crash, force a shm lock
    SharedMemory::lock shmLock;

    // notify end of compile
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_PATCOMPILED, "Build Completed");
    EV_CURTP->Notify(EV_TP_NT_ENDPATCOMPILE);

    // restore state
    EV_CURTP->NotifyState(Main::saveState());
  }

  if (crash) {
    ev_mtbfErrorLog(Main::exitSignal(), "crash", "patBuilder");
    tr_error_handler(CONTINUE, PATTERNBLD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                     "patBuilder terminated abnormally");
  }

  if (trCleanup)
    tr_cleanup();

  return ret;
}

//------------------------------------------------------------------------------
void exitPatBuilder(int sig, bool crash)
{
  static bool gotSignal = false;

  if (gotSignal)
    return;

  gotSignal = true;
  Main::setExitRequest((crash ? Main::CrashExit : Main::TermExit), sig);

  // kill sub processes if any
  killpg(getpid(), SIGTERM);

  // for SIGTERM, return to where it got the signal to control how it exits
  if (sig != SIGTERM)
    exit (cleanup(1, crash));
}

//------------------------------------------------------------------------------
void exitSigHandler(int sig)
{
   exitPatBuilder(sig, true);
}

//------------------------------------------------------------------------------
void intSigHandler(int sig)
{
   exitPatBuilder(sig, false);
}

//------------------------------------------------------------------------------
void setupSigHandlers()
{
  for (int sig = SIGHUP; sig <= SIGRTMAX; ++sig)
    switch (sig) {
      case SIGINT:
      case SIGTERM:
      case SIGQUIT:
      case SIGABRT:
        if (ev_signal(sig, (SIG_PF)intSigHandler) == SIG_ERR) {
          perror("intSigHandler");
          exit(1);
        }
        break;

      case SIGILL:
      case SIGBUS:
      case SIGSEGV:
      case SIGFPE:
        if (ev_signal(sig, (SIG_PF)exitSigHandler) == SIG_ERR) {
          perror("exitSigHandler");
          exit(1);
        }
        break;

      case SIGCHLD:
      case SIGKILL:
      case SIGSTOP: // cannot change signal handling for these
      default:
        break;
    }
}

int fatal_X11_errors ( Display *dP )
{
   char msg[132];
   sprintf ( msg, "Fatal X11 error on display %p", dP );
   tr_error_handler( FATAL, UI_SUPPORT, TR, "X11_FATAL", 0, __FILE__, __LINE__, dP );
   return 0;
}

#define MAX_EVOBJECTS 32000     
int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{
  char msg[256];
  memset(msg, 0, sizeof(msg));

  if (dP && x_error) 
  {
    XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
    if ( x_error->error_code == BadWindow )
    {
      if ( x_error->resourceid > 0 )
      {
        SharedMemory::lock shmLock;
        int matched = False; 

        matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists 

        TR_DEBUG2 ( SPEC_TOOL,BIT_1,0,
          "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg", 
                        x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

        if ( matched == FALSE )                 // it wasn't in the testprog
        {                                       // we'll have to search the symboltable
          BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
          int ii=0, num=0 ;
          memset(objects, 0, MAX_EVOBJECTS*sizeof(BaseSymbol*)); 

          // should probably scan it all just in case as it's registered with more than just patsetups
          num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
          TR_DEBUG1 ( SPEC_TOOL,BIT_1,0,
              "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
          for ( ii = 0; ii<num; ii++ )
          {
            if ( objects[ii] )
            { 
              if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
              {
                TR_DEBUG2 ( SPEC_TOOL,BIT_1,0,
                  "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...", 
                    x_error->resourceid, objects[ii]->GetFullName()  );
                objects[ii]->UnRegister( x_error->resourceid );
                matched = True;
              }
            }
          }
        }
        TR_DEBUG1 ( SPEC_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
      }         
      return ( 0 ); // we were may or may not have been successful in cleaning 
                    // up the bad window 
    }
    
    // we either didn't get a BadWindow or we weren't able to clean it up
    // all messages go to the tool's status bar.
    int msg_length = strlen(msg);
    const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";
    int format_length = strlen(msg_format) + 51; // leave plenty of room for the additional
    
    if (msg_length < int(sizeof(msg))-format_length) 
    {
      msg_length += sprintf( &msg[msg_length], msg_format,dP, 
                            x_error->resourceid, x_error->serial, 
                            x_error->request_code, x_error->minor_code );

      std::cout << msg << std::endl;
    }
    else 
    {
      std::cout << "Unknown non-fatal X error occurred." << std::endl;
    }
  }
  return 0;
}

//------------------------------------------------------------------------------
int tr_main(int argc, char **argv)
{
  // debug support
  if (getenv("PATBLD_WAIT_ON_START")) {
    bool waitOnStart = true;
    while (waitOnStart)
      sleep (1);
  }

  // create a process group so all sub processes can be killed
  setpgrp();

  // setup signal handler
  setupSigHandlers();

  XSetErrorHandler ( non_fatal_X11_errors );
  XSetIOErrorHandler ( fatal_X11_errors );

  // set build start state
  {
  SharedMemory::lock shmLock;
  Main::saveState(EV_CURTP->GetState());
  EV_CURTP->SetState(EV_TP_PATCOMPILING);
  EV_CURTP->Notify(EV_TP_NT_STARTPATCOMPILE);
  }

  // process arguments
  Arguments args(argc, argv);
  if (!args.validate())
    return cleanup(1);

  // find upc
  const char *upc = BuildPat::findUpc();
  if (!upc)
    return cleanup(1);

  // init build
  BuildPat build(*args.getPatSetup(), args.getRows(), args.isForce(), upc);
  if (Main::exitRequested())
    return cleanup(1, true);

  // compile and resync patterns
  build.buildPatterns();
  if (Main::exitRequested())
    return cleanup(1, true);

  return cleanup(0);
}
