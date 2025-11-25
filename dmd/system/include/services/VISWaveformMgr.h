//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: VISWaveformImpl.h $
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
// Description: VIS Waveform classes. Definition of Sine, Ramp and
//              Arbitrary waveforms for VIS instruments.
//              These classes are propagated to rtom layer.
//
// Revision
//
//
//
//-------------------------------------------------------------------

#ifndef __VIS_WAVEFORM_MGR_H__
#define __VIS_WAVEFORM_MGR_H__


#include "VISWaveformImpl.h"

class VISWaveformMgr 
{
   protected:
      VISWaveformMgr();
      
   public:
      ~VISWaveformMgr();
      static void addVISType();
      static void removeVISType();
      static VISWaveformMgr* getInstance();
      CSC::DMD::VISWaveform* createSineWave(const std::string& name);
      CSC::DMD::VISWaveform* createRampWave(const std::string& name);
      CSC::DMD::VISWaveform* createArbitraryWave(const std::string& name);
      CSC::DMD::VISWaveform* getWaveform(const std::string& name);
      void deleteWaveform(const std::string& name);
      void logOn(CSC::DMD::VISWaveform* wf);
      void logOff(CSC::DMD::VISWaveform* wf);
      void getNames(std::vector<std::string>& names);
      void deleteAll();
      
   private:
      static int s_visTypes;
      static VISWaveformMgr* m_instance;
      std::map<std::string, CSC::DMD::VISWaveform*> m_waveforms;
};

#endif

