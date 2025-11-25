// Copyright 2023 Cohu

#include <algorithm>

#include "Internal_MeasureGroup.h"
#include "Internal_RFSource.h"
#include "Internal_BaseMeasure.h"

#include "UnisonDriver.h"

namespace UTL
{
namespace APPS
{
    constexpr bool GROUP_DEBUG_TAGS = false;

    UTL_PROPERTY_MANAGER* GroupDSPPropertyManager = nullptr;
    UTL_RF_SETUP_MANAGER* GroupRFSetupManager = nullptr;

    AccessManager<Internal_MeasureGroup>& paGroupManager() 
    {
        static bool connect_drivers = [](){
            GroupDSPPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
            GroupRFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();
            return true;
        }();
        static AccessManager<Internal_MeasureGroup> groupLib;
        return groupLib;
    }

    Internal_MeasureGroup::Internal_MeasureGroup(const std::string& groupIdString)
     : m_id(groupIdString.c_str()),
        m_setupLocations(),
        m_userSetups(),
        m_paIter(),
        m_currentSetup(),
        m_srcPtrHandle(),
        m_initFrequency(0.0)
        {}

    void Internal_MeasureGroup::SetSourceSetup(const StringS& SourceName)
    {
        m_srcPtrHandle = sourceManager().RequestObject(std::string(SourceName));
        auto srcPtr = m_srcPtrHandle.lock();
        if(GROUP_DEBUG_TAGS) { std::cout << "Setting init frequency = "<< GetInitFrequency() << std::endl; }
        if(!srcPtr)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "MeasureGroup::AddSetup::Source setup does not exist", UTL_VOID, NO_SITES, m_id, __FILE__, __LINE__);
            return;
        }
        SetInitFrequency( srcPtr->GetFrequency() ); // set the initial frequency to the source setup frequency to be used when loading the waveform. 
    }


    void Internal_MeasureGroup::AddMeasureSetup(const StringS& MeasureName)
    {
        std::string msrName = std::string(MeasureName);
        std::weak_ptr<Internal_BaseMeasure> tempMsrPtr = measManager().RequestObject(msrName);
        auto msrPtr = tempMsrPtr.lock();
        if(!msrPtr)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "MeasureGroup::AddSetup::Measure setup does not exist", UTL_VOID, NO_SITES, m_id, __FILE__, __LINE__);
            return;
        }

        paMeasureSetup newSetup{ 
            .measureName=MeasureName,
            .frequency=0.0, // default frequency, will be set later
            .level=0.0, // default level, will be set later 
            .msrPtrHandle=tempMsrPtr
        };

        if(GROUP_DEBUG_TAGS) { std::cout << "Adding group Measure = "<< MeasureName << std::endl; }

        const auto setupIter = m_setupLocations.find(msrName);
        if(setupIter == m_setupLocations.end())
        {
            m_userSetups.push_back(newSetup);
            m_setupLocations[msrName] = m_userSetups.size()-1;
            return;
        }
        
        const auto loc = m_setupLocations[msrName];
        m_userSetups[loc] = newSetup;

    }

    void Internal_MeasureGroup::UpdateMeasureSetup(paMeasureSetup& currentSetup, const FloatS& frequency, const FloatM& level)
    {
        if (frequency <= 0.0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Frequency must be greater than 0", UTL_VOID, NO_SITES, currentSetup.measureName, __FILE__, __LINE__);
            return;
        }
        currentSetup.frequency = frequency;
        currentSetup.level = level;

        if(GROUP_DEBUG_TAGS) { std::cout << "Updating group Measure = "<< currentSetup.measureName << " with frequency: " << frequency << " and level: " << level << std::endl; }
    } 

    void Internal_MeasureGroup::ClearMeasureSetups()
    {
        m_userSetups.clear();
        m_setupLocations.clear();
    }

    StringS Internal_MeasureGroup::GetCurrentSetup() const
    {
        return m_currentSetup.measureName;
    }

    void Internal_MeasureGroup::StartProcessing()
    {
        // first we start the processing on the previous measure that just completed
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
            return;

        msrPtr->StartProcessing();
    }

    void Internal_MeasureGroup::MoveToNextSetup()
    {
         if(GROUP_DEBUG_TAGS) 
         { 
             std::cout << "------------------> MoveToNextSetup: Current Measure setup: " << m_currentSetup.measureName << std::endl; 
         }
        if(m_paIter == m_setups.end())
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Move Setup: Already past the last setup" << std::endl; }
            return;
        }

        // now we advance to the next setup
        paMeasureSetup prevSetup = *m_paIter;
        std::advance(m_paIter, 1);
        if (GROUP_DEBUG_TAGS) 
        { 
            std::cout<< "Previous Measure setup measure Name: "<< prevSetup.measureName << std::endl;
            std::cout<< "The moved to Measure setup measure Name: "<< m_paIter->measureName << std::endl;
        }
        
        if(m_paIter == m_setups.end())
        {
            if(GROUP_DEBUG_TAGS) 
                { 
                    std::cout << "Move Setups: Moved to last setup." << std::endl;  
                }
            m_currentSetup = paMeasureSetup{};
            return;
        }
        
        // if we still have a setup we set the new current setup and update the pointers
        if(GROUP_DEBUG_TAGS) { std::cout << "Move Setups: Moved to next setup." << std::endl;  }
        m_currentSetup = *m_paIter;
        
        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
            return; //someone deleted the source setup
        
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Move Setups: Measure " << m_currentSetup.measureName << " not found." << std::endl; }
            return; // someone deleted the measure setup
        }

        // std::cout << "Running Prepare for source " << std::endl;
        // srcPtr->Prepare();

        if (GROUP_DEBUG_TAGS){ std::cout << "-----------> Running Prepare for measure " << m_currentSetup.measureName << std::endl;  }  
        msrPtr->Prepare();
    }

    void Internal_MeasureGroup::LoadUserSetups()
    {
        m_setups = m_userSetups;
    }
    
    // This function should be called only once if we run with one IqCal per whole set of frequencies. 
    void Internal_MeasureGroup::Prepare()
    {
        if(!ValidateMeasure(m_userSetups))
        {
            return;
        }

        LoadUserSetups();

        if(m_setups.size() < 1)
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Prepare: No setups in group " << std::endl; }
            return;
        }

        m_currentSetup = *m_setups.begin();
        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Source : not found." << std::endl; }
            return; //someone deleted the source setup
        }
        if(GROUP_DEBUG_TAGS) 
        {   std::cout << "Preparing Source: " << srcPtr->GetName() << std::endl; 
            std::cout << "Preparing source with freq: " << srcPtr->GetFrequency() << std::endl; 
            std::cout << "Initial frequency: " << GetInitFrequency() << std::endl;
        }        
        if (srcPtr->GetFrequency() != GetInitFrequency())
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Source frequency does not match initial frequency, setting it to: " << GetInitFrequency() << std::endl; }
            srcPtr->SetFrequency(GetInitFrequency());
        }
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "Measure :" << m_currentSetup.measureName << " not found." << std::endl; }
            return; // someone deleted the measure setup
        }

        if(GROUP_DEBUG_TAGS) { std::cout << "Preparing Source and Measure " << std::endl; }
        m_paIter = m_setups.begin();
        if (GROUP_DEBUG_TAGS) 
        {   
            std::cout<< "Preparing Source: " << srcPtr->GetName() << std::endl;
            std::cout<< "Preparing Measure: " << msrPtr->GetName() << std::endl;
            std::cout<< "Current Measure setup: " << m_currentSetup.measureName << std::endl;
            std::cout<< "My current pointer: " << m_paIter->measureName << std::endl;
            std::cout<< "My current frequency: " << srcPtr->GetFrequency() << std::endl;
        }

        srcPtr->Prepare();
        msrPtr->Prepare();
    }

    void Internal_MeasureGroup::StartBaseband()
    {
        if(m_paIter == m_setups.end())
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "No setups left to start source/measure " << std::endl; }
            return;
        }

        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
            return; //source might not exist

        srcPtr->StartBasebandSource();
    }

    void Internal_MeasureGroup::StartMeasurement()
    {
        if(m_paIter == m_setups.end())
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "No setups left to start source/measure " << std::endl; }
            return;
        }

        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
            return; // measure might not exist

        
        msrPtr->StartMeasurement();
    }
    
    BoolM1D Internal_MeasureGroup::WaitForCapture()
    {
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
            return BoolM1D{}; 
        return msrPtr->WaitForCapture();
    }

    void Internal_MeasureGroup::SourceUpdateRF(const FloatM& level, const FloatS& frequency)
    {
        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
            return; //source might not exist

        if (srcPtr->GetIQCalEnabled())
        {
            // if the source is using IQ Cal, we need to check the range for which the calibration is valid: +-200MHz from the initial frequency
            if (std::abs(frequency - GetInitFrequency()) > 200e6)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "MeasureGroup::SourceUpdateRF::Error::Frequency is out of range for IQ Cal. Frequency should be within +-200MHz from the initial frequency or disable IQ Cal.", UTL_VOID, NO_SITES, m_id, __FILE__, __LINE__);
                return;
            }else
            {
                if(GROUP_DEBUG_TAGS) { std::cout << "SourceUpdateRF: Setting level and frequency with IQ Cal" << std::endl; }
                UpdateMeasureSetup(m_currentSetup, frequency, level);
                srcPtr->SetLevel(level);
                srcPtr->SetFrequency(frequency);
                srcPtr->UpdateRF();
            }
        }
        else
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "SourceUpdateRF: Setting level and frequency without IQ Cal" << std::endl; }
            UpdateMeasureSetup(m_currentSetup, frequency, level);
            srcPtr->SetLevel(level);
            srcPtr->SetFrequency(frequency);
            srcPtr->UpdateRF();
        }

    }

    void Internal_MeasureGroup::SourceUpdateRF(const FloatM& level, const FloatS& frequency, const FloatS& maxLevel)
    {
        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
            return; //source might not exist
        if (srcPtr->GetIQCalEnabled())
        {
            // if the source is using IQ Cal, we need to check the range for which the calibration is valid: +-200MHz from the initial frequency
            if (std::abs(frequency - GetInitFrequency()) > 200e6)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "MeasureGroup::SourceUpdateRF::Error::Frequency is out of range for IQ Cal. Frequency should be within +-200MHz from the initial frequency or disable IQ Cal.", UTL_VOID, NO_SITES, m_id, __FILE__, __LINE__);
                return;
            }else
            {
                if(GROUP_DEBUG_TAGS) { std::cout << "SourceUpdateRF: Setting level, frequency and max level with IQ Cal" << std::endl; }
                UpdateMeasureSetup(m_currentSetup, frequency, level);
                srcPtr->SetLevel(level, maxLevel);
                srcPtr->SetFrequency(frequency);
                srcPtr->UpdateRF();
            }
        }else
        {
            if(GROUP_DEBUG_TAGS) { std::cout << "SourceUpdateRF: Setting level, frequency and max level without IQ Cal" << std::endl; }
            UpdateMeasureSetup(m_currentSetup, frequency, level);
            srcPtr->SetLevel(level, maxLevel);
            srcPtr->SetFrequency(frequency);
            srcPtr->UpdateRF();
        }

        
    }

    FloatM Internal_MeasureGroup::GetEnvelopePower(const PinM& Pin)
    {
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
            return -999; // TODO(lzakrajs) set default

        FloatM result = msrPtr->GetEnvelopePower(Pin); 
        return result;
    }

    void Internal_MeasureGroup::EnableSourceDynamicRangeEnhancement(const BoolS& enable)
    {

        auto srcPtr = m_srcPtrHandle.lock();
        if(!srcPtr)
            return; //source might not exist

        if (GroupRFSetupManager->SelectPin (srcPtr->GetPins(), RF_SETUP_SOURCE, true))
        {
            PinML awgPins = GroupRFSetupManager->GetAWGPins(RF_MODULATION_I_Q, RF_TONE_1);
            auto loops = enable ? srcPtr->GetNumLoops() : UnsignedS(1);

            auto num_pins = awgPins.GetNumPins();
            UnsignedM1D loopsM(num_pins, UnsignedM(loops));
            GroupDSPPropertyManager->WriteProperty(UTL_DSP_PR_LOOP_COUNT, awgPins, loopsM);
        }
    }

    void Internal_MeasureGroup::EnableMeasureDynamicRangeEnhancement(const BoolS& enable)
    {
        auto msrPtr = m_currentSetup.msrPtrHandle.lock();
        if(!msrPtr)
            return;
            
        if(GroupRFSetupManager->SelectPin(msrPtr->GetPins(), RF_SETUP_MEASURE, true))
        {
            PinML digPins = GroupRFSetupManager->GetDIGPins();
            UnsignedS usrUtp = msrPtr->GetDynamicRangeEnhancement();
            UnsignedS utp = enable ? usrUtp : UnsignedS(1);
            auto num_pins = digPins.GetNumPins();
            UnsignedM1D avg(num_pins, UnsignedM(utp));
            
            GroupDSPPropertyManager->WriteProperty(UTL_DSP_PR_UTP_AVERAGES, digPins, avg);
        }
    }

    // check the params that are required to be the same for all source setups in group
    bool CanBeGrouped(const Internal_RFSource* lhs, const Internal_RFSource* rhs)
    {
        if(lhs->getClassType() != rhs->getClassType() )
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because they are not all the same type.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetPins() != rhs->GetPins())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because they have different pins.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetSplitModeEnabled() != rhs->GetSplitModeEnabled())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because the split mode configuration is different.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetBasebandSource() != rhs->GetBasebandSource())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because the baseband source is different.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetSourceTriggerMode() != rhs->GetSourceTriggerMode())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because the the trigger modes are different.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetSourceMode() != rhs->GetSourceMode())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because the source modes are different.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false; 
        }
        if(lhs->GetSourceTriggerMode() == SourceTriggerMode::TRIGGER_BUS)
        {
            if(lhs->GetSyncRef() != rhs->GetSyncRef())
            {
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because they use different sync refs.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
                return false;
            }
            if(lhs->GetTriggerEdge() != rhs->GetTriggerEdge())
            {
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Source setups cannot be grouped together because the trigger edge types are not all the same.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
                return false;
            }
        }

        return true;
    }


    bool CanBeGrouped(Internal_BaseMeasure* lhs, Internal_BaseMeasure* rhs)
    {
        if(lhs->getObjectType() != rhs->getObjectType())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Measure setups cannot be grouped together because they are not all the same type.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetTriggerMode() != rhs->GetTriggerMode())
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "MeasureGroup::ValidateSetup::Error::Measure setups cannot be grouped together because they have different trigger modes.", UTL_VOID, NO_SITES, lhs->GetName(), rhs->GetName(), __FILE__, __LINE__);
            return false;
        }
        if(lhs->GetTriggerMode() == MeasureTriggerMode::TRIGGER_BUS)
        {
            // TODO (lzakrajs) need access to sync ref name and trigger edge settings
        }
        return true;
    }

    bool Internal_MeasureGroup::ValidateMeasure(std::vector<paMeasureSetup>& setups)
    {
        if(setups.size() == 0)
        {
            return false;
        }

        // compare each measure setup to the first setup in the list
        auto refMsrPtr = setups.begin()->msrPtrHandle.lock();
        if(!refMsrPtr)
            return false;

        for(auto& setup : setups)
        {
            auto msrPtr = setup.msrPtrHandle.lock();
            if(!msrPtr)
                return false;

            if(CanBeGrouped(refMsrPtr.get(), msrPtr.get()) == false)
                return false;
        }

        return true;
    }

    void    Internal_MeasureGroup::SetInitFrequency(const FloatS& initFrequency) 
    { 
        m_initFrequency = initFrequency; 
    }

    FloatS  Internal_MeasureGroup::GetInitFrequency() const 
    { 
        return m_initFrequency; 
    }

} // namespace APPS
} // namespace UTL