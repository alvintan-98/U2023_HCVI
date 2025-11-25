//=============================================================================
//
// Classes
//	DPIN96TempSensors
//
// Description
//	This class is to provide APIs to read/write DPIN96 temperature sensors
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu October 2008
//=============================================================================

//=============================== Include files===============================

#ifndef DPIN96TempSensors_h_
#define DPIN96TempSensors_h_

#include <iostream>
#include <string>
#include <map>
#include <fstream>

#include "DPIN96CardImp.h"
#include <set>
#include <vector>


namespace CSC
{
    namespace Services
    {
        namespace DPIN96
        {
            class DPIN96TempSensors
            {
            public:
                DPIN96TempSensors(CSCDPIN96CardImp *dpin96);
                ~DPIN96TempSensors();
                void readVenusSensor(int channel, int numAvgs,
                                     double &temperature,
                                     bool setup);
                void readPCBSensor(int sensor, int numAvgs,
                                   double &temperature);
            private:
                void disableMonitorAllChan();
                void selectAdcMonitor();
                void closePMUGroupRelay(int channel);
                void connectTestNCalToMonitor(int channel);
            private:
                CSCDPIN96CardImp *dpin;

            }; // class DPIN96TempSensors
        } // namespace DPIN96
    } // namespace Services
} // namespace CSC

#endif // DPIN96TempSensors_h_
