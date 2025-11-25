//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: VISWaveformMgr.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
//
// Date:	June 14, 2006
//
// Author: Raimund Baltin
//
// Description: VIS Waveform classes. Implementation of Sine, Ramp and
//              Arbitrary waveforms for VIS instruments.
//              These classes are propagated to rtom layer.
//
// Revision
//
//
//
//-------------------------------------------------------------------


#include <VISWaveformMgr.h>
#include <string>
#include <vector>

using namespace CSC::DMD;
using namespace std;

int VISWaveformMgr::s_visTypes = 0;
VISWaveformMgr* VISWaveformMgr::m_instance = 0;


VISWaveformMgr::VISWaveformMgr()
{
}


VISWaveformMgr::~VISWaveformMgr()
{
   deleteAll();
}


void VISWaveformMgr::addVISType()
{
   s_visTypes++;
   getInstance();
}


void VISWaveformMgr::removeVISType()
{
   s_visTypes--;
   if(s_visTypes <= 0) {
      s_visTypes = 0;
      delete m_instance;
      m_instance = 0;
   }
}


VISWaveformMgr* VISWaveformMgr::getInstance()
{
   if(m_instance == 0) {
      // do not create instance if no VIS type instruments are there
      if(s_visTypes > 0) {
         m_instance = new VISWaveformMgr();
      }
   }
   return m_instance;
}


CSC::DMD::VISWaveform* VISWaveformMgr::createSineWave(const std::string& name)
{
   CSC::DMD::VISWaveform* w = new VISSineWaveImpl(name);
   return w;
}


CSC::DMD::VISWaveform* VISWaveformMgr::createRampWave(const std::string& name)
{
  CSC::DMD::VISWaveform* w = new VISRampWaveImpl(name);
   return w;
}




CSC::DMD::VISWaveform* VISWaveformMgr::createArbitraryWave(const std::string& name)
{
   CSC::DMD::VISWaveform* w = new VISArbitraryWaveImpl(name);
   return w;
}



CSC::DMD::VISWaveform* VISWaveformMgr::getWaveform(const std::string& name)
{
   std::map<std::string, CSC::DMD::VISWaveform*>::iterator pos = m_waveforms.find(name);
   if(pos != m_waveforms.end()) {
      return (*pos).second;
   } else {
      CSCErrorVIS16UnknownWaveformException e("VISWaveformMgr::getWaveform() - unknown waveform");
            e.setFormattedMessage(e.getFormat(), name.c_str());
      return NULL;
   }
}

void VISWaveformMgr::deleteWaveform(const std::string& name)
{
   std::map<std::string, CSC::DMD::VISWaveform*>::iterator pos = m_waveforms.find(name);
   if(pos != m_waveforms.end()) {
      delete ((*pos).second);
      // the entry is erased from m_waveform automatically since logOff() is called on deletion.
   }
}

void VISWaveformMgr::logOn(CSC::DMD::VISWaveform* wf)
{
   deleteWaveform(wf->name());
   m_waveforms[wf->name()] = wf;
}


void VISWaveformMgr::logOff(CSC::DMD::VISWaveform* wf)
{
   if(wf != 0) {
      m_waveforms.erase(wf->name());
   }
}


void VISWaveformMgr::getNames(std::vector<std::string>& names)
{
   std::map<std::string, CSC::DMD::VISWaveform*>::iterator pos;
   names.clear();
   for(pos = m_waveforms.begin();pos != m_waveforms.end();++pos) {
      names.push_back((*pos).first);
   }
}


void VISWaveformMgr::deleteAll()
{
   std::vector<std::string> names;
   getNames(names);
   std::vector<std::string>::iterator pos;
   for(pos = names.begin();pos != names.end();++pos) {
      deleteWaveform(*pos);
   }
   m_waveforms.clear();
}


