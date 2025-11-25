#pragma once
//
//------------------------------------------------------------------------------
//
// 
// 
//
//------------------------------------------------------------------------------
//

#if !defined ( __DPIN96_AC_CAL_NVM_CONTAINER_H__ )
#define __DPIN96_AC_CAL_NVM_CONTAINER_H__

#include <vector>
#include <map>
#include <time.h>

#include "VenusType.h"
#include "CSCBasicTypes.h"

#ifndef NANO_TAPS
#define NANO_TAPS        32
#define ALL_PICO_COMB   32
#endif

typedef std::vector< std::vector<unsigned int> >            VectorOfUnsignedIntVector;
typedef std::map <std::string , VectorOfUnsignedIntVector > AllTgEdgeTypesCalValues;
typedef struct DelayStruct{
    csc::UINT32 m_picoData[ALL_PICO_COMB];
    csc::UINT32 m_nanoData[NANO_TAPS];
    DelayStruct () {
	init ();
    }

    int i;
    void init ( ) {
	for (i = 0; i < ALL_PICO_COMB; i++)  m_picoData[i] = 0;
	for (i = 0; i < NANO_TAPS; i++) m_nanoData[i] = 0;
    }
    void setPicoData ( csc::UINT32* picoData );


}DelayStruct;

struct Dpin96AcCalNvmContainer {
    Dpin96AcCalNvmContainer(int slot);
    bool                    m_tgCalibrated;
    time_t                  m_calDate;
    CSC::DMD::teVenusType   m_venusType;
    double                  m_timeScale;
    AllTgEdgeTypesCalValues m_allTgEdgeTypesCal;

    float                   m_interSlotCal;
    bool                    m_interSlotCalValid;

    unsigned int            m_majorRev;
    unsigned int            m_minorRev;
    int                     m_slot;

    bool                    m_slot2SlotCalSet;
    float                   m_slot2SlotCalValue;
};

#endif // __DPIN96_AC_CAL_NVM_CONTAINER_H__

