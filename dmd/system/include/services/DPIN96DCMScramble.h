#pragma once
#ifndef _CSC_DPIN96_DCM_SCRAMBLE_H_
#define _CSC_DPIN96_DCM_SCRAMBLE_H_

#include <fstream> // For printf, scanf definitions, many files are dependent on
#include "CInstrumentType.h"
#include <set>
#include <map>
#include <vector>

          
class CSCDPIN96DCMScramble{

public:
   
    CSCDPIN96DCMScramble(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 slot);

    ~CSCDPIN96DCMScramble();

    bool readDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 &data);
    bool writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 data );


    bool writeDCMScrambleMemory(int startIndex, int endIndex, csc::UINT32 *pData);

    
    bool writeDCM_SCRAM_PSB_ENABLE(csc::UINT32 value);


    bool writeDCM_Scram_Mode_Width(CSC::Services::DCMScramblWdth scrmblWdth);


    bool writeDCM_Scram_Source(csc::UINT32 mc_num);


    // control state
    bool DCM_Scram_Start();
    bool DCM_Scram_Abort();
    bool DCM_Scram_Reset();
    bool DCM_Scram_busy_wait();
    bool DCM_Xfer_busy_wait( int pollNum, double waitTime );


    bool clear();

    bool init();

private:
    CSCDPIN96DCMScramble( CSCDPIN96DCMScramble &src );

private:
    csc::UINT32     m_uiSlot;
    LTXC::Core::InstrumentInfo const *m_pInstInfo;
    LTXC::Core::RegisterBus & m_dmdBus;
};


#endif  // _CSC_DPIN96_DCM_SCRAMBLE_H

