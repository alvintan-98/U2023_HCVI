#include "ProfilerImpl.h"
#include "evxa/ProgramControl.hxx"
#include "evxa/MutexSupport.hxx"
#include "common.h"

extern TestheadConnection* testheadConnection;
extern ProgramControl*     programControl;


using namespace std;
using namespace LTXC;


ProfilerImpl::ProfilerImpl()
{
}

ProfilerImpl::~ProfilerImpl()
{
}


void ProfilerImpl::Start()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->profilerStart(1, 1);
    throwIfStatusNotOk(programControl);
}


void ProfilerImpl::Stop()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->profilerStop();
    throwIfStatusNotOk(programControl);
}


void ProfilerImpl::Transfer(string&& ProfileName)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->profilerTransfer(ProfileName.c_str());
    throwIfStatusNotOk(programControl);
}


void ProfilerImpl::Reset()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->profilerReset();
    throwIfStatusNotOk(programControl);
}


void ProfilerImpl::SetMode(LTXC::Uxi::ProfilerMode Mode)
{
    EVX_PROFILER_MODE evxaMode = EVX_PROFILER_OFF;

    // We do not want a default case in this switch statement so that we will
    // explictly get compile errors if new enums have been added.

    switch (Mode)
    {
    case Uxi::ProfilerMode::ProfilerOff:
        evxaMode = EVX_PROFILER_OFF;
        break;
    case Uxi::ProfilerMode::ProfilerAutomatic:
        evxaMode = EVX_PROFILER_AUTOMATIC;
        break;
    case Uxi::ProfilerMode::ProfilerManual:
        evxaMode = EVX_PROFILER_MANUAL;
        break;
    case Uxi::ProfilerMode::ProfilerTest:
        evxaMode = EVX_PROFILER_TEST;
        break;
    case Uxi::ProfilerMode::ProfilerProgram:
        evxaMode = EVX_PROFILER_PROGRAM;
        break;
    }

    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerMode(evxaMode);
    throwIfStatusNotOk(programControl);
}


LTXC::Uxi::ProfilerMode ProfilerImpl::GetMode()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_PROFILER_MODE evxaMode = programControl->getProfilerMode();
    throwIfStatusNotOk(programControl);

    switch (evxaMode)
    {
    case EVX_PROFILER_OFF:
        return Uxi::ProfilerMode::ProfilerOff;
    case EVX_PROFILER_AUTOMATIC:
        return Uxi::ProfilerMode::ProfilerAutomatic;
    case EVX_PROFILER_MANUAL:
        return Uxi::ProfilerMode::ProfilerManual;
    case EVX_PROFILER_TEST:
        return Uxi::ProfilerMode::ProfilerTest;
    case EVX_PROFILER_PROGRAM:
        return Uxi::ProfilerMode::ProfilerProgram;
    case EVX_PROFILER_LAST:
        break;
    }

    throw runtime_error("Unknown return value");
}


void ProfilerImpl::SetName(string&& Name)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerName(Name.c_str());
    throwIfStatusNotOk(programControl);
}


string ProfilerImpl::GetName()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string name = programControl->getProfilerName();
    throwIfStatusNotOk(programControl);

    return name;
}


void ProfilerImpl::SetPath(string&& Path)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerPath(Path.c_str());
    throwIfStatusNotOk(programControl);
}


string ProfilerImpl::GetPath()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string path = programControl->getProfilerPath();
    throwIfStatusNotOk(programControl);

    return path;
}


void ProfilerImpl::EnableAsciiWaveform(bool Enable)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerLevel(Enable);
    throwIfStatusNotOk(programControl);
}


bool ProfilerImpl::IsAsciWaveformEnabled()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getProfilerLevel();
    throwIfStatusNotOk(programControl);

    return enabled;
}


void ProfilerImpl::EnableCsv(bool Enable)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerMakecsv(Enable);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


bool ProfilerImpl::IsCsvEnabled()
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getProfilerMakecsv();
    throwIfStatusNotOk(programControl);

    return enabled;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ProfilerImpl::EnableWaveformObjectGeneration(bool Enable)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerWFC(Enable);
    throwIfStatusNotOk(programControl);
}


bool ProfilerImpl::IsWaveformObjectGenerationEnabled()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getProfilerWFC();
    throwIfStatusNotOk(programControl);

    return enabled;
}


void ProfilerImpl::EnableHtmlSummary(bool Enable)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerHTML(Enable);
    throwIfStatusNotOk(programControl);
}


bool ProfilerImpl::IsHtmlSummaryEnabled()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getProfilerHTML();
    throwIfStatusNotOk(programControl);

    return enabled;
}


void ProfilerImpl::EnableStats(bool Enable)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerEnableStats(Enable);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


bool ProfilerImpl::IsStatsEnabled()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enabled = programControl->getProfilerEnableStats();
    throwIfStatusNotOk(programControl);

    return enabled;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ProfilerImpl::SetSampleSize(int32_t Size)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerSampleSize(Size);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


int32_t ProfilerImpl::GetSampleSize()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int32_t size = programControl->getProfilerSampleSize();
    throwIfStatusNotOk(programControl);

    return size;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProfilerImpl::SetPresentation(uint32_t presentation)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setProfilerPresentation(presentation);
    throwIfStatusNotOk(programControl);
}

uint32_t ProfilerImpl::GetPresentation()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int32_t presentation = programControl->getProfilerPresentation();
    throwIfStatusNotOk(programControl);

    return presentation;
}
