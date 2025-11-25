//=============================================================================
//
// Classes
//	FixtureCal
//
// Description
//	This class is to provide the methods to measure fixture/dib path delays
//
// Copyright � Credence Systems Corporation, 2008,(2009).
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

#ifndef FixtureCal_h_
#define FixtureCal_h_

#include <time.h>

#include <string>

#include "CSCDynamicFormatLogic.h"
#include "xercesc/dom/DOM.hpp"
#include "map"


namespace CSC{
    namespace Diag{
        namespace FixtureCal{
            const static int NumChannels = 96;
            const static int NumPCBSensors = 4;
            const static int NumAvgs = 3;
            const static float HiTempLimit = 78.0;
            const static float LoTempLimit = 20.0;
            const static float HiTfixLimit = 15.0e-9;
            const static float LoTfixLimit = -10.0e-9;

            class CSCFixtureCal: public XMLSerializer, public CSCDynamicFormatLogic
            {
            public:
                CSCFixtureCal();
                virtual ~CSCFixtureCal();
                int execute();
				void UpdateCharParameter();
            private:
//                void debugMsg(const std::string &msg);
                void readPCBSensors();
                teDcState checkFlowControl(const teTaskResult &currentStatus);
                void measurePathDelays(bool interconnectCal);
//                 void saveCalResults();
                void createDocument(const std::string &dataName);

//                void putResultsToDOM();
                void saveDOMToFile(const std::string &calFileName);

                void saveInterconnectCalResults();
                void saveFixtureCalResults();

                void getTimeStamp(std::string &timeStamp);
                void getFileTimeStamp(std::string &timeStamp);
//                void parseUserPathDelayLimits();
                void fillSelectedChannels(csc::UINT32 *channels);
                virtual int runTask(void);
                virtual void registerTask(void);
                void verifyTDR();
                teDcAnswer promptForDIB(bool interconnectCal);
            private:
                teTaskResult status;
                bool simulation;
                bool debug;
                bool calVerify;
                bool interconnectCalNeeded;
                const char* fixtureCalFileName;
                const char* fixtureSerialNumber;
                const char* interconnectCalFileName;
                const char* interconnectSerialNumber;
                int m_target;
                int m_numTargets;
                STargetLocation* m_parrTargets;
                std::string hostName;
                std::map<int, vector<double> > calTemperatures;
                std::map<int, vector<double> > tInterconnect;
                std::map<int, vector<double> > tFixture;
                double highTfixLimit;
                double lowTfixLimit;
                DOMElement *docRoot;
                DOMElement *lbRoot;
                DOMElement *item;
				bool m_fixtureSerialNumberStatus;
				bool m_fixtureCalFileNameStatus;
				bool m_interconnectSerialNumberStatus;
				bool m_interconnectCalFileNameStatus;
				bool m_highTfixLimitStatus;
				bool m_lowTfixLimitStatus;
				bool m_calVerifyStatus;
            };
        }       // end of namespace FixtureCal
    }       // end of namespace Diag
}       // end of namespace CSC

#endif //FixtureCal_h_
