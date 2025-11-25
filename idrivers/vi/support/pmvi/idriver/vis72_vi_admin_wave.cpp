/* 
 * File:   VIS72_VI_ADMIN_WAVE.cpp
 * Author: salland
 * 
 * Created on December 3, 2014, 2:23 PM
 */

#include "UnisonDriver.h"
#include "vis72_vi_admin_wave.h"
#include "support_lib/include/vis72/vis72.h"

VIS72_VI_ADMIN_WAVE::VIS72_VI_ADMIN_WAVE() 
{
    unsigned int maxResources = (unsigned)(VIS72::MAX_CHANNELS_PER_IMA * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
    channelAdmin.resize(maxResources);

    for (int i=0; i<maxResources; i++)
    {
        channelAdmin[i].m_WaveformMemManager = new wfmemManagement(VIS72::VI::MAX_WAVEFORM_SIZE);
    }
}

VIS72_VI_ADMIN_WAVE::~VIS72_VI_ADMIN_WAVE() 
{
    for (auto it = channelAdmin.begin(); it != channelAdmin.end(); ++it)
        delete it->m_WaveformMemManager;

    channelToWaveform.clear();
}

void VIS72_VI_ADMIN_WAVE::ClearWaveformTable()
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 

    channelToWaveform.clear();
}

VIS72_VI_ADMIN_WAVE::wfmemManagement* VIS72_VI_ADMIN_WAVE::GetWaveformMemManager(
    const utl_PinSRec & pin)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    return channelAdmin[pin.GetInstance()].m_WaveformMemManager;
}

void VIS72_VI_ADMIN_WAVE::RegisterWaveform(int instance, std::string waveformName)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    channelToWaveform[instance] = waveformName;
}

bool VIS72_VI_ADMIN_WAVE::GetWaveformName(int instance, std::string& returnWaveformName)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result = false;
    ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveform.find(instance));
    if (chanToWaveformItr != channelToWaveform.end()) 
    {
        returnWaveformName = chanToWaveformItr->second;
        result = true;
    }
    return result;
}

void VIS72_VI_ADMIN_WAVE::RemoveWaveform(int instance, std::string waveformName)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveform.find(instance));
    if (chanToWaveformItr != channelToWaveform.end())
    {
        std::string const preparedWaveformName((chanToWaveformItr->second).c_str());
        if (preparedWaveformName.compare(waveformName)==0)
        {
            channelToWaveform.erase(chanToWaveformItr);
        }
    }
}

void VIS72_VI_ADMIN_WAVE::RemoveWaveform(int instance)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveform.find(instance));
    channelToWaveform.erase(chanToWaveformItr);
}
