#include "Main.h"
#include "Arguments.h"
#include "BuildGroup.h"
#include "ev_signal.hxx"
#include "evx_commands.hxx"
#include "TestProg.hxx"
#include <X11/X.h>
#include <X11/Xlib.h>
#include "encryption/EncryptionInterface.h"

Display * DisplayP = NULL;

// static member variables
Main::ExitType   Main::_exitRequest = Main::GoodExit;
int              Main::_exitSig     = 0;
EV_TESTPROGSTATE Main::_saveState   = EV_TP_READY;
bool             Main::_debug       = getenv("DEBUG_APPLIBBLD") != 0;


//------------------------------------------------------------------------------
int cleanup(int ret, bool trCleanup = false)
{
  stgcore::Encryption::DisallowPgid(getpgid(getpid()));

  bool crash = Main::isCrash();

  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
  XFlush(DisplayP);   

  // Try to lock - if we don't lock, that's OK
  // The behavior here appears to be that even if we saw a crash, if we can access shmem,
  // we notify 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!crash || tryShmLock) { // shared memory is viable
    // If we didn't crash, force a shm lock
    SharedMemory::lock shmLock;

    // notify end of compile
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_LIBCOMPILED, "Build Completed");
    EV_CURTP->Notify(EV_TP_NT_ENDLIBCOMPILE);

    // restore state
    EV_CURTP->NotifyState(Main::saveState());
  }

  if (crash) {
    ev_mtbfErrorLog(Main::exitSignal(), "crash", "appLibBuilder");
    tr_error_handler(CONTINUE, EV_APPLIBBLD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                     "appLibBuilder terminated abnormally");
  }

  if (trCleanup)
    tr_cleanup();

  return ret;
}

//------------------------------------------------------------------------------
void exitAppLibBuilder(int sig, bool crash)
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

  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
  XFlush(DisplayP);   
}

//------------------------------------------------------------------------------
void exitSigHandler(int sig, siginfo_t *, void *)
{
   exitAppLibBuilder(sig, true);
}

//------------------------------------------------------------------------------
void intSigHandler(int sig, siginfo_t *, void *)
{
   exitAppLibBuilder(sig, false);
}

//------------------------------------------------------------------------------
void setupSigHandlers()
{
  struct sigaction processAction, threadAction;

  processAction.sa_sigaction = intSigHandler;
  sigemptyset(&processAction.sa_mask);
  // use sa_sigaction
  processAction.sa_flags = SA_SIGINFO;
  sigaction(SIGINT, &processAction, NULL);
  sigaction(SIGHUP, &processAction, NULL);
  sigaction(SIGQUIT, &processAction, NULL);
  sigaction(SIGABRT, &processAction, NULL);
  sigaction(SIGTERM, &processAction, NULL);

  threadAction.sa_sigaction = exitSigHandler;
  sigemptyset(&threadAction.sa_mask);
  // use sa_sigaction
  threadAction.sa_flags = SA_SIGINFO | SA_NODEFER;
  sigaction(SIGBUS, &threadAction, NULL);
  sigaction(SIGILL, &threadAction, NULL);
  sigaction(SIGFPE, &threadAction, NULL);
  sigaction(SIGSEGV, &threadAction, NULL);
}

//------------------------------------------------------------------------------
int tr_main(int argc, char **argv)
{
  // debug support
  if (getenv("APPLIBBLD_WAIT_ON_START")) {
    bool waitOnStart = true;
    while (waitOnStart)
      sleep (1);
  }

  // So we can do XFlush stuff;
  DisplayP = XOpenDisplay(NULL);

  // create a process group so all sub processes can be killed
  setpgrp();

  std::string mountPoint; // alternate mount point for test program. This will be set only in protected programs

  stgcore::Encryption::StartClient();
  if (stgcore::Encryption::IsProtectedProgram())
  {
      mountPoint = stgcore::Encryption::GetMountPoint();
      if (!mountPoint.empty())
      {
          mountPoint += "/build";
          stgcore::Encryption::AllowPgid(getpgid(getpid()));
      }
  }
  // setup signal handler
  setupSigHandlers();

  // set build start state
  {
  SharedMemory::lock shmLock;
  Main::saveState(EV_CURTP->GetState());
  EV_CURTP->SetState(EV_TP_LIBCOMPILING);
  EV_CURTP->Notify(EV_TP_NT_STARTLIBCOMPILE);

  EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// 146032 04-15-2013 MEM warn there are a bunch of messages coming
  EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
  XFlush(DisplayP);            // now flush that message out quickly

  }

  // process arguments
  Arguments args(argc, argv);
  if (!args.validateAppLibNames())
    return cleanup(1);

  // create build groups
  BuildGroup buildManager(args.getAppLibs(), args.isReloadOnly());
  if (Main::exitRequested())
    return cleanup(1, true);

  // compile given libraries in the right order
  if (!args.isReloadOnly()) {
    buildManager.compileLibraries(args.getCFlags(), args.isForce(), mountPoint);
    if (Main::exitRequested())
      return cleanup(1, true);
  }

  // unload/load by group if all libraries in the group compiled successfully
  buildManager.reloadLibraries();
  if (Main::exitRequested())
    return cleanup(1, true);

  return cleanup(0);
}
