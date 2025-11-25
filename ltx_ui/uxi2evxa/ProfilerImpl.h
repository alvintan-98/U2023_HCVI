#pragma once

#include "uxi/idl/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the Profiler servant.
//
//-----------------------------------------------------------------------------

class ProfilerImpl : public LTXC::Uxi::ProfilerServant
{
public:
    ProfilerImpl();
    virtual ~ProfilerImpl();

    virtual void                    Start() override;
    virtual void                    Stop() override;
    virtual void                    Transfer(std::string&& ProfileName) override;
    virtual void                    Reset() override;
    virtual void                    SetMode(LTXC::Uxi::ProfilerMode Mode) override;
    virtual LTXC::Uxi::ProfilerMode GetMode() override;
    virtual void                    SetName(std::string&& Name) override;
    virtual std::string             GetName() override;
    virtual void                    SetPath(std::string&& Name) override;
    virtual std::string             GetPath() override;
    virtual void                    EnableAsciiWaveform(bool Enable) override;
    virtual bool                    IsAsciWaveformEnabled() override;
    virtual void                    EnableCsv(bool Enable) override;
    virtual bool                    IsCsvEnabled() override;
    virtual void                    EnableWaveformObjectGeneration(bool Enable) override;
    virtual bool                    IsWaveformObjectGenerationEnabled() override;
    virtual void                    EnableHtmlSummary(bool Enable) override;
    virtual bool                    IsHtmlSummaryEnabled() override;
    virtual void                    EnableStats(bool Enable) override;
    virtual bool                    IsStatsEnabled() override;
    virtual void                    SetSampleSize(int32_t Size) override;
    virtual int32_t                 GetSampleSize() override;
    virtual void                    SetPresentation(uint32_t presentation) override;
    virtual uint32_t                GetPresentation() override;
};
