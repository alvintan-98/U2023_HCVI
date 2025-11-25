#pragma once
#if !defined( _CSCSLOT2SLOT_TIMING_CAL_H )
#define _CSCSLOT2SLOT_TIMING_CAL_H

/**********************************************************************
 *
 * Module:  CSCSlot2SlotTimingCal.h
 *
 * Author:  Mark Dahl
 *       Copyright 2008, Credence Systems Corporation
 *
 * Purpose: This header file contains definitions for the class that
 *          implemements code for deskewing multiple DPIN96 instruments
 *          (slot to slot cal) using using the phase detector on the AC
 *          CAL load board.
 *
 * Notes:   Developed from code by Ovi Chitayat which he derived
 *          from the Drive Side Wide skew validation tool, an earlier
 *          work co-developed by Belayneh Z. and M Kanyi.
 *
 **********************************************************************/

#include <map>
#include <string>
#include <vector>
#include<iostream>
#include <sstream>
#include <set>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include "Dpin96TimingTestBaseClass.h"
#include "climits"
#include <stdarg.h>
#include <iostream>
#include <stdio.h>
#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iomanip>                      // stream manipulators
#include <fstream>                      // ofstream, ifsream
#include "CDP96DiagUtil.h"

namespace CSC {
   namespace Diag {
      namespace Dibu {

         class CSCSlot2SlotTimingCal :  public Dpin96TimingTestBaseClass {

            public:
               CSCSlot2SlotTimingCal(CTaskBase *DCInterface);
               ~CSCSlot2SlotTimingCal();
               void  Test();
               void  registerTask();
               int   runTask();
               int   slot2SlotCal(unsigned int z_slot);

            private:
               typedef std::map<int /*slot*/, CSCDPIN96CardImp *> DPIN96CardMap;
               DPIN96CardMap m_dPinCardImps;
               CTaskBase  *m_DCInterface;
               // teTaskResult m_status;
               int m_numTargets;
               STargetLocation* m_parrTargets;
               int  m_interActive;
               char m_hostName[20];
               bool m_simulationMode;
               bool m_debug;
               float m_calTemperatures[4];

               void  checkCalPrerequisites();
               void  connectRefEdge(unsigned int slot);
               void  connectCh0Edge(unsigned int slot);
//               void  debugMsg(const std::string &msg);
               void  disableLoadboard(int module);
//               void  displayEpromData(CSCDPIN96CardImp* dpin);
               void  enableLoadboard(int module);
               void  getSlotcalPathDeltas(float (*deltas)[10]);

               bool  isSlotCalLoadboard(int module);
               void  levels();
               double locateEdge
                   (const int id_inc, float low_end, float high_end,
                    STargetLocation &targLoc, bool &ok, unsigned int width);
               double locateClock
                   (CSCSDPIN96Nvm &nvm, STargetLocation &targ, bool &slotOk);
               // bool checkLimits
               //     (double lim1, double val, double lim2, teTaskResult &result,
               //         bool *again = NULL);
    	       void setOMNIforParallelStarts(CSCDPIN96CardImp &refImp, unsigned int period);
               void  utilSetTandF( unsigned int sigUtil);
               void  saveSlotCalData(CSCDPIN96CardImp* dpin,
                                     unsigned int slot,
                                     float val,
                                     bool valid,
				     Slot2SlotCalStruct& slotCalEepromData,
//				     float* incidentFloatValues,
					 bool acCalTypeLegacy );
               void  setTsetAll(unsigned int offset, unsigned int width);
               int   setUpUram(unsigned int pageData, unsigned int uramaddr);
	       inline void convertDoubleToFloat(int chans, double* incidentValues, float* eepromValues) {
                   for (int i = 0 ; i < chans ; i++ ) {
                      eepromValues[i] = (float) incidentValues[i];
                   }
               }
         };
      }
   }
}

#endif

