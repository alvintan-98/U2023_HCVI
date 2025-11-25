//---------------------------------------------------------------------------------------------------------------------------------------------------
// extm_dsp_info.cxx
//---------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2005-10-18 jvf   SPR 104234 - created 
//---------------------------------------------------------------------------------------------------------------------------------------------------




//---------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------
#include "extm_common/extm_dsp_info.h"
#ifndef LINUX_TARGET
#include <math.h>
#include <values.h>
#else
#include "/usr/include/values.h"
#endif




//---------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------------------------------------
ExtmDSPInfo MSRInfo, SRCInfo;




//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// CLASS MEMBERS
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// ExtmDSPInfo
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
ExtmDSPInfo::ExtmDSPInfo()
{
  // init members
  m_info = NULL;
  m_info_current = m_info;
  m_display_site = 0;
  strcpy(m_switches, "");
}


//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// ~ExtmDSPInfo
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
ExtmDSPInfo::~ExtmDSPInfo()
{
  // delete all channels
  while (m_info)
  {
    // save next channel pointer
    t_info* next = m_info->next;

    // delete channel waves
    DeleteWaves(m_info->channel);

    // delete channel info
    delete m_info;

    // move to next channel
    m_info = next;
  }

  // init pointer
  m_info_current = m_info;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// AddInfo
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
void ExtmDSPInfo::AddInfo(short channel)
{
  // create new node
  m_info_current = new t_info;

  // link new node
  m_info_current->next = m_info;
  m_info = m_info_current;

  // init data
  m_info_current->channel = channel;
  strcpy(m_info_current->pin, "");
  m_info_current->show = false;
  m_info_current->connection = CONN_UNDEF;
  m_info_current->dc_output = MAXFLOAT;
  m_info_current->max_voltage = MAXFLOAT;
  m_info_current->attenuation = 1.0;
  m_info_current->offset = MAXFLOAT;
  m_info_current->wave = NULL;
  m_info_current->wave_current = m_info_current->wave;
  m_info_current->new_address = 0;
  m_info_current->wave_prepared = NULL;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// DeleteWaves
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
void ExtmDSPInfo::DeleteWaves(short channel)
{
  // set channel
  SetInfo(channel);

  // loop all wave
  while (m_info_current->wave)
  {
    // save next wave pointer
    t_wave* next = m_info_current->wave->next;

    // delete wave
    delete m_info_current->wave;

    // move to next wave
    m_info_current->wave = next;
  }

  // reset pointers
  m_info_current->wave_current = m_info_current->wave;
  m_info_current->wave_prepared = NULL;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------                    
// SetInfo
//---------------------------------------------------------------------------------------------------------------------------------------------------                    
void ExtmDSPInfo::SetInfo(short channel)
{
  // set as not found
  bool found = false;

  // check for null list
  if (m_info_current)
  {
    // check for wave_current already
    if (m_info_current->channel == channel)
      found = true;
    else
    {
      // look for channel
      m_info_current = m_info;
      while (m_info_current && !found)
        if (m_info_current->channel == channel)
          found = true;
        else
          m_info_current = m_info_current->next;
    }
  }

  // if not found add it
  if (!found)
    AddInfo(channel);
}

