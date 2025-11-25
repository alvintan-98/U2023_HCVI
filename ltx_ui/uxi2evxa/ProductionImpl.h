#pragma once

#include "uxi/idl/UxiIf.h"
#include "evxa/ProgramControl.hxx"

class ProductionImpl : public LTXC::Uxi::ProductionServant
{
public:
    ProductionImpl();
    virtual ~ProductionImpl();

    virtual std::vector<LTXC::Uxi::BinInfo>         GetBinInfo() override;
    virtual std::string                             GetLotInformation(LTXC::Uxi::LotInfoType Type) override;
    virtual void                                    SetLotInformation(LTXC::Uxi::LotInfoType Type, std::string&& Information) override;
    virtual void                                    SetLotSummaryType(LTXC::Uxi::LotSummaryType Type) override;
    virtual LTXC::Uxi::LotSummaryType               GetLotSummaryType() override;
    virtual void                                    StartOfLot(std::string&& LotId) override;
    virtual void                                    EndOfLot(bool DoFinalSummary, bool Wait) override;
    virtual void                                    StartOfWafer(std::string&& WaferId) override;
    virtual void                                    EndOfWafer(bool Wait) override;
    virtual void                                    EnableSummary(LTXC::Uxi::SummaryType Type, bool Enabled) override;
    virtual bool                                    IsSummaryEnabled(LTXC::Uxi::SummaryType Type) override;
    virtual void                                    OutputFinalSummary(bool Wait) override;
    virtual void                                    OutputPartialSummary(bool Wait) override;
    virtual void                                    ClearPartialSummary(bool Wait) override;
    virtual void                                    ClearFinalSummary(bool Wait) override;
    virtual LTXC::Uxi::WaferDescriptor              GetWaferDescriptor() override;
    virtual void                                    SetWaferCoordinates(std::vector<LTXC::Uxi::WaferCoordinate>&& Coordinates) override;
    virtual std::vector<LTXC::Uxi::WaferCoordinate> GetWaferCoordinates() override;
    virtual void                                    SetWaferInformation(LTXC::Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, double Orientation, uint32_t NumberOfDies) override;
    virtual void                                    SetSubstrateInformation(std::string&& /* SubstrateType*/, LTXC::Uxi::LengthUnit /* Unit*/, double /* WaferSize*/, double /* DieHeight*/, double /* DieWidth*/, uint32_t /* NumberOfXDies*/, uint32_t /* NumberOfYDies*/, double /* Orientation*/, uint32_t /* NumberOfDies*/, LTXC::Uxi::SubstrateOrigin /* Origin*/) override;
    virtual void                                    SetWaferCenterDie(int32_t X, int32_t Y) override;
    virtual void                                    SetWaferCoordDirection(bool Left, bool Up) override;
    virtual void                                    SetWaferFirstDie(int32_t X, int32_t Y) override;
    virtual void                                    SetWaferReferenceDie(int32_t X, int32_t Y) override;
    virtual void                                    SetSummaryType(LTXC::Uxi::SummaryQAProd Type) override;
    virtual void                                    SetQAMode(LTXC::Uxi::QAMode Mode) override;
    virtual LTXC::Uxi::QAMode                       GetQAMode() override;
    virtual void                                    SetQARetestCount(uint32_t RetestCount) override;
    virtual uint32_t                                GetQARetestCount() override;
    virtual void                                    EnableSampling(bool Enable) override;
    virtual bool                                    IsSamplingEnabled() override;
    virtual void                                    EnableTestSampling(int32_t TestNumber, bool Enable) override;
    virtual bool                                    IsTestSamplingEnabled(int32_t TestNumber) override;
    virtual int32_t                                 GetSamplingStartAfter(int32_t TestNumber) override;
    virtual void                                    SetSamplingStartAfter(int32_t TestNumber, int32_t Interval) override;
    virtual int32_t                                 GetSamplingInterval(int32_t TestNumber) override;
    virtual void                                    SetSamplingInterval(int32_t TestNumber, int32_t Interval) override;
    virtual void                                    EnableSkipping(bool Enable) override;
    virtual bool                                    IsSkippingEnabled() override;
    virtual void                                    EnableTestSkipping(int32_t TestNumber, bool Enable) override;
    virtual bool                                    IsTestSkippingEnabled(int32_t TestNumber) override;
    virtual std::vector<int32_t>                    GetTestNumbers() override;
    virtual void                                    SetLotRetest(bool /* lotRetest*/) override;
    virtual bool                                    GetLotRetest() override;
    virtual void                                    SetLotRetestBins(std::vector<int32_t>&& /* bins*/) override;
    virtual void                                    SetLotRetestBinNames(std::vector<std::string>&& /* bins*/) override;
    virtual std::vector<int32_t>                    GetLotRetestBinNumbers() override;
    virtual std::vector<std::string>                GetLotRetestBinNames() override;
};
