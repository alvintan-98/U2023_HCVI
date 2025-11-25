#include "ProfilerImpl.h"
#include "mtplib/enVaccessLib_Client.hxx"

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
    STS sts;
    EAL_profiler_start(1, 1, sts);
}


void ProfilerImpl::Stop()
{
    STS sts;
    EAL_profiler_stop(sts);
}


void ProfilerImpl::Transfer(string&& ProfileName)
{
    STS sts;
    EAL_profiler_transfer(ProfileName.c_str(), sts);
}


void ProfilerImpl::Reset()
{
    STS sts;
    EAL_profiler_reset(sts);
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

    STS sts;
    EAL_set_profiler_mode(evxaMode, sts);
}


LTXC::Uxi::ProfilerMode ProfilerImpl::GetMode()
{
    STS               sts;
    EVX_PROFILER_MODE evxaMode = EAL_get_profiler_mode(sts);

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
    STS sts;
    EAL_set_profiler_name(Name.c_str(), sts);
}


string ProfilerImpl::GetName()
{
    STS sts;
    return EAL_get_profiler_name(sts);
}


void ProfilerImpl::SetPath(string&& Path)
{
    STS sts;
    EAL_set_profiler_path(Path.c_str(), sts);
}


string ProfilerImpl::GetPath()
{
    STS sts;
    return EAL_get_profiler_path(sts);
}


void ProfilerImpl::EnableAsciiWaveform(bool Enable)
{
    STS sts;
    EAL_set_profiler_level(Enable, sts);
}


bool ProfilerImpl::IsAsciWaveformEnabled()
{
    STS sts;
    return EAL_get_profiler_level(sts);
}


void ProfilerImpl::EnableCsv(bool Enable)
{
    STS sts;
    EAL_set_profiler_makecsv(Enable, sts);
}


bool ProfilerImpl::IsCsvEnabled()
{
    STS sts;
    return EAL_get_profiler_makecsv(sts);
}


void ProfilerImpl::EnableWaveformObjectGeneration(bool Enable)
{
    STS sts;
    EAL_set_profiler_wfc(Enable, sts);
}


bool ProfilerImpl::IsWaveformObjectGenerationEnabled()
{
    STS sts;
    return EAL_get_profiler_wfc(sts);
}


void ProfilerImpl::EnableHtmlSummary(bool Enable)
{
    STS sts;
    EAL_set_profiler_html(Enable, sts);
}


bool ProfilerImpl::IsHtmlSummaryEnabled()
{
    STS sts;
    return EAL_get_profiler_html(sts);
}


void ProfilerImpl::EnableStats(bool Enable)
{
    STS sts;
    EAL_set_profiler_enable_stats(Enable, sts);
}


bool ProfilerImpl::IsStatsEnabled()
{
    STS sts;
    return EAL_get_profiler_enable_stats(sts);
}


void ProfilerImpl::SetSampleSize(int32_t Size)
{
    STS sts;
    EAL_set_profiler_sample_size(Size, sts);
}


int32_t ProfilerImpl::GetSampleSize()
{
    STS sts;
    return EAL_get_profiler_sample_size(sts);
}

void ProfilerImpl::SetPresentation(uint32_t presentation)
{
    STS sts;
    EAL_set_profiler_presentation(presentation, sts);
}

uint32_t ProfilerImpl::GetPresentation()
{
    STS sts;
    return EAL_get_profiler_presentation(sts);
}
