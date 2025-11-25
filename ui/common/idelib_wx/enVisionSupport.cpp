
#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

const char *getTestProgPathname()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    return NULL;
  }
  return GetTestProgFile();
}


wxString DeciperNTProgMessage(int message)
{
  switch(message)
  {
    case EV_TP_NT_LOADBOARD:
      return wxT("EV_TP_NT_LOADBOARD");
    case EV_TP_NT_FLOW:
      return wxT("EV_TP_NT_FLOW");
    case EV_TP_NT_TRIG:
      return wxT("EV_TP_NT_TRIG");
    case EV_TP_NT_QDIAG:
      return wxT("EV_TP_NT_QDIAG");
    case EV_TP_NT_PATLOAD:
      return wxT("EV_TP_NT_PATLOAD");
    case EV_TP_NT_ENDPATLOAD:
      return wxT("EV_TP_NT_ENDPATLOAD");
    case EV_TP_NT_BREAK:
      return wxT("EV_TP_NT_BREAK");
    case EV_TP_NT_COUNTER:
      return wxT("EV_TP_NT_COUNTER");
    case EV_TP_NT_DEBUG_UPDATE:
      return wxT("EV_TP_NT_DEBUG_UPDATE");
    case EV_TP_NT_STARTCAL:
      return wxT("EV_TP_NT_STARTCAL");
    case EV_TP_NT_ENDCAL:
      return wxT("EV_TP_NT_ENDCAL");
    case EV_TP_NT_RESET:
      return wxT("EV_TP_NT_RESET");
    case EV_TP_NT_START:
      return wxT("EV_TP_NT_START");
    case EV_TP_NT_STARTRESOLVE:
      return wxT("EV_TP_NT_STARTRESOLVE");
    case EV_TP_NT_ENDRESOLVE:
      return wxT("EV_TP_NT_ENDRESOLVE");
    case EV_TP_NT_STOP:
      return wxT("EV_TP_NT_STOP");
    case EV_TP_NT_SHOW_STATE:
      return wxT("EV_TP_NT_SHOW_STATE");
    case EV_TP_NT_TESTID:
      return wxT("EV_TP_NT_TESTID");
    case EV_TP_NT_START_CT_LINK:
      return wxT("EV_TP_NT_START_CT_LINK");
    case EV_TP_NT_END_CT_LINK:
      return wxT("EV_TP_NT_END_CT_LINK");
    case EV_TP_NT_CONFIG:
      return wxT("EV_TP_NT_CONFIG");
    case EV_TP_NT_SERIAL:
      return wxT("EV_TP_NT_SERIAL");
    case EV_TP_NT_WAFERMAP:
      return wxT("EV_TP_NT_WAFERMAP");
    case EV_TP_NT_BINMAP:
      return wxT("EV_TP_NT_BINMAP");
    case EV_TP_NT_PROFILER:
      return wxT("EV_TP_NT_PROFILER");
    case EV_TP_NT_PATTERNMAP:
      return wxT("EV_TP_NT_PATTERNMAP");
    case EV_TP_NT_LIMITTABLE:
      return wxT("EV_TP_NT_LIMITTABLE");
  }

  return EV_Name_ev_action(message);
}
