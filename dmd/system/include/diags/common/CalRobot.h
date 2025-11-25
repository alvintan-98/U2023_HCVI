//=============================================================================
//
// Classes
//	CalRobot
//
// Description
//	This class is to provide API to control Calibration Robot
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu April 2008
//=============================================================================

//=============================== Include files===============================

#ifndef CalRobot_h_
#define CalRobot_h_

#include <string>
#include <map>
#include <fstream>
namespace CSC{
    namespace Diag{
        namespace CalRobot{
            const int MIN_THETA = 0;
            const int MAX_THETA = 36000;		// 360.00 degrees
            const int MIN_DISPLACEMENT = 0;	// 0 mili-meter
            const int MAX_DISPLACEMENT = 3400;	// 34.00 mili-meter
            const int BAD_THETA = -1;
            const int BAD_ZCOUNTS = -1;
            const int BAD_DISPLACEMENT = -1;
            const double T_COMMAND_INTERVAL = 0.005;	// Minimum required
            // time between two commands.
            const int DISPLACEMENT_RESOLUTION = 13;	// 0.13mm
            const int THETA_RESOLUTION = 4;		// 0.04 degrees

            const int MAX_TRIES = 10;		// Max number of tries allowed
            const int MAX_ZCOUNTS = 999999999;

            class PolarCoordinate
            {
            public:
                PolarCoordinate (int angle, int radius);
                int theta;
                int deltaRadius;
            };

            typedef std::map< std::string, PolarCoordinate,
                              std::less<std::string> > ChannelCoordinate;

            class CalRobot
            {
            protected:
                CalRobot();

            private:
                CalRobot (const CalRobot& rhs);
                // Copy constructor: disallowed.

                CalRobot& operator= (const CalRobot& rhs);
                // Assignment operator: disallowed.

            public:
                ~CalRobot();

                // public member functions.
                static CalRobot *instance();
                void buildCoordinates(std::string file);
                bool moveToFixturePin (std::string pin);
                bool moveToCoordinate (double theta, double radius);
                bool engageProbe();
                bool disEngageProbe();
                bool isProbeEngaged();
                bool autoProbeMode();
                bool manualProbeMode();
                bool isAutoProbeMode() {return autoProbe;}
                void getStatus (std::string &status);
                void setThetaOffset (double theta);
                void fixtureInvertedMode();
                void fixtureNormalMode();
                bool goHome();
                int getZcounts(){return zcounts;};
                void waitTimeout (double timeout);
                bool sendCommand(std::string command);
                void listCommands();

            private:
                // Private member functions.
                void checkCalRobot();
                int roundIt (double value);
                bool writeToPort (std::string command);
                bool readFromPort (std::string expect);
                void setupComPort();
                int transformTheta (int theta);
                bool rotate (int theta);
                bool displace (int distance);
                bool isReady();
                int currentTheta();
                int currentDisplacement();
                void waitForReady (int timeout);
                bool setZcounts (int counts);
                int getZcountsFromFlash();

            private:
                // Private member data
                ChannelCoordinate coordinateMap;
                std::string channelString;
                int fd;	// File descriptor associated with the COM port
                char inBuf[64];
                std::string response;
                bool probeEngaged;
                bool autoProbe;
                std::ofstream rbcLog;
                static CalRobot *instance_;
                std::string portName;
                int zcounts;
                int thetaOffset;
                bool noResponse;
                bool fixtureInverted;
                bool lookupTable;
            };
        }       // end of namespace CalRobot
    }       // end of namespace Diag
}       // end of namespace CSC

#endif //CalRobot_h_
