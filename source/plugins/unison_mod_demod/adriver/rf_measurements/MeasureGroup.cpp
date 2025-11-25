// Copyright 2023 Cohu
#include "UTL_ModDemodMeasureGroup.h"

#include <memory>
#include "Internal_MeasureGroup.h"

namespace UTL
{
namespace APPS
{
    class MeasureGroup::MeasureGroupImpl {
        public:
        explicit MeasureGroupImpl(const StringS &groupIdString) :
        m_group(paGroupManager().GetObject<Internal_MeasureGroup>(std::string(groupIdString)))
        {};

        std::shared_ptr<Internal_MeasureGroup> m_group;
    };
    
    
    MeasureGroup::MeasureGroup(const StringS& groupIdString)
        : m_impl(std::unique_ptr<MeasureGroupImpl>(new MeasureGroupImpl(groupIdString))) 
    {
    }

    MeasureGroup::~MeasureGroup() = default;

    void MeasureGroup::AddMeasureSetup(const StringS& MeasureName)
    {
        m_impl->m_group->AddMeasureSetup(MeasureName);
    }

    void MeasureGroup::ClearMeasureSetups()
    {
        m_impl->m_group->ClearMeasureSetups();
    }

    void MeasureGroup::SetSourceSetup(const StringS& SourceName)
    {
        m_impl->m_group->SetSourceSetup(SourceName);
    }

    StringS MeasureGroup::GetCurrentSetup() const
    {
        return m_impl->m_group->GetCurrentSetup();
    }

    FloatS MeasureGroup::GetInitFrequency() const
    {
        return m_impl->m_group->GetInitFrequency();
    }

    UnsignedS MeasureGroup::GetSize() const
    {
        return m_impl->m_group->GetSize();
    }
    
    void MeasureGroup::MoveToNextSetup()
    {
        m_impl->m_group->MoveToNextSetup();
    }
    
    void MeasureGroup::Prepare()
    {
        m_impl->m_group->Prepare();
    }
    
    void MeasureGroup::StartBaseband()
    {
        m_impl->m_group->StartBaseband();
    }

    void MeasureGroup::StartMeasurement()
    {
        m_impl->m_group->StartMeasurement();
    }

    void MeasureGroup::StartProcessing()
    {
        m_impl->m_group->StartProcessing();
    }
    
    BoolM1D MeasureGroup::WaitForCapture()
    {
        return m_impl->m_group->WaitForCapture();
    }
    
    void MeasureGroup::SourceUpdateRF(const FloatM& level, const FloatS& frequency)
    {
        m_impl->m_group->SourceUpdateRF(level, frequency);
    }

    void MeasureGroup::SourceUpdateRF(const FloatM& level, const FloatS& frequency, const FloatS& maxLevel)
    {
        m_impl->m_group->SourceUpdateRF(level, frequency, maxLevel);
    }

    FloatM MeasureGroup::GetEnvelopePower(const PinM& Pin)
    {
        return m_impl->m_group->GetEnvelopePower(Pin);
    }

    void MeasureGroup::EnableSourceDynamicRangeEnhancement(const BoolS& enable)
    {
        m_impl->m_group->EnableSourceDynamicRangeEnhancement(enable);
    }
    
    void MeasureGroup::EnableMeasureDynamicRangeEnhancement(const BoolS& enable)
    {
        m_impl->m_group->EnableMeasureDynamicRangeEnhancement(enable);
    }

} // namespace APPS
} // namespace UTL