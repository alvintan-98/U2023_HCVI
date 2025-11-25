//=============================================================================
//
// Classes
//	TempBaseline
//
// Description
//	This class is to provide API to control Calibration Robot
//
// Copyright  Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu June 2008
//=============================================================================

//=============================== Include files===============================

#ifndef TempBaseline_h_
#define TempBaseline_h_

#include <time.h>

#include <string>

#include "CSCDynamicFormatLogic.h"
#include "map"


class TempBaselineCalStruct;

namespace CSC{
    namespace Diag{
        namespace TempBaseline{
            const static int NumVenusSensors = 48;
            const static int NumTincChannels = 96;
            const static int NumAvgs = 10;
            const static float HiTempLimit = 85.0;
            const static float LoTempLimit = 25.0;
            const static float HiTincLimit = 5.0e-9;
            const static float LoTincLimit = -15.0e-9;

            class CSCTempBaseline: public CSCDynamicFormatLogic
            {
            public:
                CSCTempBaseline();
                virtual ~CSCTempBaseline();
                int execute();
                void readTemperatures();
                void measureTDREdges();
            private:
                void debugMsg(const std::string &msg);
                void writeEEPROM(){};
                void readEEPROM(){};
                void readPCBSensors();
                void readVenusSensors();
                void calculateCRC(){};
                bool checkFlowControl(const teTaskResult &currentStatus);
                void saveCalResults();
                void writeCalDataToEEPROM();
                void readCalDataFromEEPROM();
                void calcChecksum();
                void showCalResults(const TempBaselineCalStruct &theData);
                void UpdateCharParams();
                void initCalData();
                virtual int runTask(void);
                virtual void registerTask(void);
            private:
                teTaskResult status;
                teTaskResult incidentStatus;
                bool simulation;
                bool bypassEEPROMSave;
                bool measureTref;
                bool debug;
                TempBaselineCalStruct calData;
                Slot2SlotCalStruct slot2SlotCalData;
            };
        }       // end of namespace TempBaseline
    }       // end of namespace Diag
}       // end of namespace CSC

#endif //TempBaseline_h_
