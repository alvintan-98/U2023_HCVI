///////////////////////////////////////////////////////////////////
//Name:          ModDemod.h
//Purpose:       Unison VSA Class
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 21, 2011   Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_X_H_
#define _MOD_DEMOD_X_H_

#include "Unison.h"
 
#include "ModDemodDot11.h"
#include "ModDemodLte.h"
#include "ModDemodWcdma.h"
#include "ModDemodMath.h"
#include "ModDemodNsd.h"
#include "ModDemodZigbee.h"
#include "ModDemodHardware.h"
#include "ModDemodEdge.h"
#include "ModDemodSpectrum.h"
#include "ModDemodPlotter.h"
#include "ModDemodBQpsk.h"
#include "ModDemodPowerSpectrum.h"
#include "ModDemodEnvelope.h"
#include "ModDemodWaveform.h"
#include "ModDemodBluetooth.h"
#include "ModDemodCdma2k.h"
#include "ModDemodTrigger.h"
#include "ModDemodGsm.h"
#include "ModDemodIQCal.h"
#include "ModDemodChannelizer.h"

#include "InterpS1D.h"

 
class VSigAnalyzer
{ 
 public: 

    VSigAnalyzer();
   ~VSigAnalyzer();

    ModDemodDot11   DOT11;
    ModDemodEdge    EDGE;
    ModDemodLte     LTE;
    ModDemodWcdma   WCDMA;
    ModDemodZigbee  ZIGBEE;
    ModDemodBluetooth BT;
    ModDemodCdma2k  CDMA2K;
    ModDemodGsm     GSM;
   

    ModDemodLib     Library;
    ModDemodMath    Math;
    
    RfWaveform      WAVE;
    
    
    ModDemodHw      HW;     
    
    
    ModDemodSpectrum Spectrum;
    
    ///\brief Returns the date on which the library was built
    StringS GetLibraryBuildDate();
    ///\brief Returns the time of day when the library was built
    StringS GetLibraryBuildTime();
    
 
    

 
    
};
extern VSigAnalyzer VSA;

#endif
