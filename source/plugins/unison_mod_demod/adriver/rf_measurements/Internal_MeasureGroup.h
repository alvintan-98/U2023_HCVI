// Copyright Cohu 2023
#pragma once 

#include <unordered_map>
#include <string>
#include <vector>
#include <memory>

#include <Unison.h>
#include "Internal_RFSource.h"
#include "Internal_BaseMeasure.h"

namespace UTL
{
namespace APPS
{
    struct paMeasureSetup
    {
        StringS measureName;
        FloatS frequency;
        FloatM level;

        // these pointers do not prevent setups from being destroyed like a shared pointer
        // meaning the measure group will not hold ownership, just access
        // this also means we need to convert to shared_ptr and check that object still exists each time we use
        
        std::weak_ptr<Internal_BaseMeasure> msrPtrHandle;

    };

    
    
    enum class InternalGroupType { Generic };

    class Internal_MeasureGroup
    {
        public:
        explicit Internal_MeasureGroup(const std::string& groupIdString);
        InternalGroupType getObjectType() { return InternalGroupType::Generic; }
        static  InternalGroupType getClassType()  { return InternalGroupType::Generic; }
        void AddMeasureSetup(const StringS& MeasureName);
        void ClearMeasureSetups();
        void SetSourceSetup(const StringS& SourceName);

        StringS GetCurrentSetup() const;
        UnsignedS GetSize() const { return m_userSetups.size(); }
        void MoveToNextSetup();
        void Prepare();
        void StartBaseband();
        void StartMeasurement();
        void StartProcessing();
        BoolM1D WaitForCapture();
        void SourceUpdateRF(const FloatM& level, const FloatS& frequency);
        void SourceUpdateRF(const FloatM& level, const FloatS& frequency, const FloatS& maxLevel);

        FloatM  GetEnvelopePower(const PinM& Pin);
        void    SetInitFrequency(const FloatS& initFrequency);
        FloatS  GetInitFrequency() const;

        void EnableSourceDynamicRangeEnhancement(const BoolS& enable);
        void EnableMeasureDynamicRangeEnhancement(const BoolS& enable);

        private:
        StringS m_id;
        // This is the initial source setup frequency that will be used for all measures in this group when loading the waveform and the correction IQ Cal factors.
        FloatS m_initFrequency;

        // this will hold location of each setup in the vector for faster
        // insertion and access without duplicates
        std::unordered_map<std::string, int> m_setupLocations;

        // we need to hold an internal copy of the setups that will
        // be copied over on prepare so we can be sure we don't invalid
        // any iterators because of the user adding or deleting setups
        std::vector<paMeasureSetup> m_userSetups;
        std::vector<paMeasureSetup> m_setups;
        std::vector<paMeasureSetup>::iterator m_paIter;

        paMeasureSetup m_currentSetup;

        bool ValidateMeasure(std::vector<paMeasureSetup>& setups);
        void LoadUserSetups();
        void UpdateMeasureSetup(paMeasureSetup& currentSetup, const FloatS& frequency, const FloatM& level);

        std::weak_ptr<Internal_RFSource> m_srcPtrHandle;
        
    };

    AccessManager<Internal_MeasureGroup>& paGroupManager();
} // namespace APPS
} // namespace UTL