/********************************************************** -*- C++ -*- **\
 * (c) Copyright 2003-2006 Credence Systems Corporation, unpublished work. *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence Systems Corp.  All use, disclosure, *
 *   and/or reproduction is prohibited unless authorized in writing by an  *
 *   officer of Credence Systems Corp.  All Rights Reserved.               *
\*************************************************************************/

/*! \file CalRobotTest.cpp
 */

#include <iostream>
#include <string>
#include <sstream>
#include <math.h>

#include "CErrorException.h"

#include "CalRobot.h"

using namespace CSC::Diag::CalRobot;
using namespace std;

const int MAX_FIX_PINS = 18;
const int MAX_SLOTS = 36;

class CalRobotTest
{
public:
    CalRobotTest();
    ~CalRobotTest(){};
    void doTest();
private:
    string stringToLower (string &s);
    string stringToUpper (string &s);
    void commandCalRobot();
    void doAutoTest();
    void doProbeContactTest();
    void moveToFixturePin (bool fixtureInverted=false);
    bool goZCalPoint();
    bool goZero();
    void calibrateThetaOffset();

    CalRobot *robot;

};

CalRobotTest::CalRobotTest()
{
    robot = CalRobot::instance();
}

//
// stringToLower -- Takes a string and returns a string in all
//		    lower case.
//
string CalRobotTest::stringToLower (string &s)
{
    string r = s;
    for (size_t i = 0; i < r.length (); ++i) {
        r[i] = tolower (r[i]);
    }
    return (r);
}

//
// stringToUpper -- Takes a string and returns a string in all
//		    upper case.
//
string CalRobotTest::stringToUpper (string &s)
{
    string r = s;
    for (size_t i = 0; i < r.length (); ++i) {
        r[i] = toupper (r[i]);
    }
    return (r);
}

//
// calibrateThetaOffset-- Measures theta offset
//
void CalRobotTest::calibrateThetaOffset()
{
    static const double padCenterOffset = 0.0354077;
    static const double maxThetaOffset = 0.200;

    double norminalTheta = 180.00;
    double minTheta = norminalTheta - 0.20;
    double thetaOffset = 0;
    double maxTheta = norminalTheta + 0.40;
    double delTheta = 0.04;
    double thetaMinus=0, thetaPlus=0, thetaCenter;

    robot->autoProbeMode();
    for (double theta=minTheta; theta<=maxTheta; theta+=delTheta){
        cout << "Theta = " << theta << endl;
        robot->moveToCoordinate (theta, 0);
        // 	engageProbe();
        cout << "Enter \"H\" for hit or \"M\" for missed: ";
        string hitMissed;
        cin >> hitMissed;
        if (hitMissed == "H" || hitMissed == "h"){
            if (theta < norminalTheta)
                thetaMinus = theta;
            else if (theta > norminalTheta){
                thetaPlus = theta;
                break;
            }
        }
    }

    if (thetaMinus == 0 || thetaPlus == 0){
        cerr << "Failed to calibrate the theta offset. Program aborted." << endl;
        exit (1);
    }

    thetaCenter = (thetaMinus+thetaPlus)/2;
    thetaOffset = thetaCenter - norminalTheta;
    thetaOffset += padCenterOffset;

    cout << "thetaMinus = " << thetaMinus
         << " thetaPlus = " << thetaPlus
         << " thetaOffset = " << thetaOffset << endl;

    if (fabs(thetaOffset) > maxThetaOffset){
        throw(
            "Theta offset is out of the acceptable range of +/- 0.2 degree.");
    }

    robot->setThetaOffset (thetaOffset);

    robot->disEngageProbe();
    robot->manualProbeMode();
}

bool CalRobotTest::goZero()
{
    return (robot->moveToCoordinate (0, 0));
}

bool CalRobotTest::goZCalPoint()
{
    return (robot->moveToCoordinate (0, 34.00));
}

//
// moveToFixPin-- Allows an user to enter the fixture pin for the
// calRobot to move to.
//
void CalRobotTest::moveToFixturePin (bool fixtureInverted)
{
    char inBuf[80];

    // Set auto probe engage mode
    robot->autoProbeMode();

    if (fixtureInverted)
        robot->fixtureInvertedMode();
    else
        robot->fixtureNormalMode();

    //robot.delaySeconds (T_COMMAND_INTERVAL);

    string channel;
    do{
        cout << "Enter a fixture pin (J16.A5, i.e.) or \"Q\" to quit: ";
        cin.getline (inBuf, 80);
        istringstream streamBuf (inBuf);
        streamBuf >> channel;

        channel = stringToUpper (channel);

        if (channel == "Q")
            break;

        robot->moveToFixturePin (channel);
    }while (channel != "Q");
}

//
// commandCalRobot-- Allows an user to enter the raw calRobot commands
//
void CalRobotTest::commandCalRobot()
{
    char inBuf[80];
    string command, response;
    do{
        cout << "Enter a calRobot command or \"Q\" to quit or \"H\" for command list: ";
        cin.getline (inBuf, 80);
        istringstream streamBuf (inBuf);
        streamBuf >> command;

        command = stringToUpper (command);
        if (command == "H"){
            robot->listCommands();
            cout << endl;
            continue;
        }
        else if (command == "Q")
            break;
        robot->sendCommand (command);
        robot->getStatus (response);
        cout << "Response = " << response << endl;
    }while (command != "Q");
}


//
// doAutoTest-- automatically moves calRobot to every fixture pin
//
void CalRobotTest::doAutoTest()
{
    //     robot->calibrateThetaOffset();

    // Set auto probe engage mode
    robot->autoProbeMode();
    //robot->delaySeconds (T_COMMAND_INTERVAL);

    string ports = "AB";
    int fixPins[] = {0, 5, 12, 17};
    int slots[] = {1, 67, 11, 57, 22, 45, 33};
    for (int test=0; test<1; ++test){
        for (int slot=0; slot<7; slot++){
            cout << "Testing slot " << slot << endl;
            for (int port = 0; port < 2; ++port){
                cout << "Port " << ports[port] << endl;
                for (int pin=0; pin<4; ++pin){
                    ostringstream fixPinString;
                    fixPinString << "J" << slots[slot]
                                 << "." << ports[port]
                                 << fixPins[pin];

                    cout << "FixPin " << fixPinString.str()
                         << " Test " << test << endl;
                    for (int attemps = 1; attemps < 4; ++attemps){
                        if (robot->moveToFixturePin (fixPinString.str()))
                            break;
                        else{
                            string status;
                            robot->getStatus (status);
                            cout << "Status " << status << endl;
                            cout << "Failed to move to the fixture pin. Retry "
                                 << attemps << endl;
                        }
                    }

                    //robot->delaySeconds (0.250);

                    // 		    cout << "Hit <Enter> to continue or \"Q\" to quit: " << endl;
                    // 		    string line;
                    // 		    getline (cin, line, '\n');
                    // 		    if (line == "Q" || line == "q")
                    // 			return;
                }
            }
        }
    }
}

//
// doProbeContactTest-- test the probe contact reliability
//
void CalRobotTest::doProbeContactTest()
{
    //     robot->calibrateThetaOffset();

    // Set auto probe engage mode
    robot->autoProbeMode();
    //robot->delaySeconds (T_COMMAND_INTERVAL);

    string ports = "AB";
    int fixPins[] = {0, 5, 9, 13, 17};
    int slots[] = {16};
    for (int test=0; test<3; ++test){
        for (int slot=0; slot<1; slot++){
            cout << "Testing slot " << slot << endl;
            for (int port = 0; port < 2; ++port){
                cout << "Port " << ports[port] << endl;
                for (int pin=0; pin<5; ++pin){
                    ostringstream fixPinString;
                    fixPinString << "J" << slots[slot];
                    fixPinString << "." << ports[port]
                                 << fixPins[pin];

                    cout << "FixPin " << fixPinString.str()
                         << " Test " << test << endl;
                    for (int attemps = 1; attemps < 4; ++attemps){
                        if (robot->moveToFixturePin (fixPinString.str()))
                            break;
                        else{
                            string status;
                            robot->getStatus (status);
                            cout << "Status " << status << endl;
                            cout << "Failed to move to the fixture pin. Retry "
                                 << attemps << endl;
                        }
                    }

                    //robot->delaySeconds (10.000);

                    // 		    cout << "Hit <Enter> to continue or \"Q\" to quit: " << endl;
                    // 		    string line;
                    // 		    getline (cin, line, '\n');
                    // 		    if (line == "Q" || line == "q")
                    // 			return;
                }
            }
        }
    }
}

void CalRobotTest::doTest()
{
    try{
        int option = 0;
        char inBuf[81];

        do{
            cout << endl << endl;
            cout << "Robot Control Utility" << endl << endl;

            cout << "Option #1: Use raw commands to command CalRobot" << endl;
            cout << "Option #2: Use fixture pin move command." << endl;
            cout << "Option #-2: Use TDR fixture pin move command." << endl;
            cout << "Option #3: Command CalRobot to move to park position." << endl;
            cout << "Option #4: Command CalRobot to move to Z-Axis calibration position." << endl;
            cout << "Option #5: Command CalRobot to move to zero position." << endl;
            cout << "Option #6: Engage probe." << endl;
            cout << "option #7: Disengage probe." << endl;
            cout << "Option #8: Perform theta offset calibration." << endl;
            cout << "Option #9: Terminate the utility program." << endl << endl;

            cout << "Enter an available option number: ";
            cin.getline (inBuf, 81);
            istringstream streamBuf (inBuf);
            streamBuf >> option;

            switch (option){
            case -1:
		doProbeContactTest();
		break;
            case 0:
		doAutoTest();
		break;
            case 1:
		commandCalRobot();
		break;
            case 2:
		moveToFixturePin();
		break;
            case -2:
		moveToFixturePin (true);
		break;
            case 3:
		robot->goHome();
		break;
            case 4:
		goZCalPoint();
		break;
            case 5:
		goZero();
		break;
            case 6:
		robot->engageProbe();
		break;
            case 7:
		robot->disEngageProbe();
		break;
            case 8:
		calibrateThetaOffset();
		break;
            case 9:
		cout << "Terminating CalRobot utility..." << endl;
		break;
            default:
		cout << "Bad option. Try again." << endl;
		break;
            }
        }while (option != 9);
    }
    catch (...){
        throw;
    }

}

int main()
{
    try{
        CalRobotTest test;
        test.doTest();
    }
    catch (CSCErrorException &err) {
        cout << err.getMessage() << endl;
    }
    catch (CSCException &err) {
        cout << err.getMessage() << endl;
    }
    catch (exception &err){
        cout << err.what() << endl;
    }
    catch (...){
        cout << "unknown exception" << endl;
    }

    return 1;
}
