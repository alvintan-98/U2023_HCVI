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

//=============================== Include files ===============================
#include <iostream>
#include <fstream>
#include <sstream>

#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <math.h>

#include "Util.h"
#include "CalRobot.h"
#include "CErrorException.h"

using namespace CSC::Diag::CalRobot;

CalRobot *CalRobot::instance_ = 0;

PolarCoordinate::PolarCoordinate (int angle, int radius):
    theta (angle),
    deltaRadius (radius)
{}

//
// constructor
//
CalRobot::CalRobot():
    probeEngaged(false),
    autoProbe(false),
    thetaOffset(0),
    fixtureInverted(false),
    lookupTable(false)
{
    // Open log file
    rbcLog.open ("CalRobot.log", std::ios::out);
    if (rbcLog.fail()){
	throw CSCErrorException("Failed to open CalRobot.log file.  Program aborted.");
	exit (-1);
    }

    // Setup COM port for read/write operations.
    setupComPort();

    // Check for calRobot existance.
    checkCalRobot();

    // Reset the robot arm.
    goHome();

    // Get the current zcounts
    zcounts = getZcountsFromFlash();
    rbcLog << "Start zcounts = " << zcounts << std::endl;
    waitTimeout (T_COMMAND_INTERVAL);
}

//
// destructor
//
CalRobot::~CalRobot()
{
    // Update the zcounts into the flash.
    rbcLog << "Stop zcounts = " << zcounts << std::endl;
    setZcounts (zcounts);

    // Go to home position.
    goHome();

    // Close log file
    rbcLog.close();

    // Close the COM port
    close (fd);

    instance_ = 0;
}

//
// instance - Return the pointer to the calRobot object
CalRobot* CalRobot::instance()
{
    if (instance_ == 0)
	instance_ = new CalRobot();

    return instance_;
}

//
// buildCoordinates- build a coordinate table for calRobot
//
void CalRobot::buildCoordinates(std::string file)
{
    std::ifstream fpt (file.c_str(), std::ios::in);
    if (fpt.fail()){
        fpt.close();
        throw CSCErrorException("Failed to open file CalRobotDibXY.txt to read.");
    }
    char line[81];
    std::string pinName;
    double theta, deltaRadius;

    // clear the map.
    coordinateMap.clear();

    while (!fpt.eof()){
        fpt.getline(line, 80);

        std::istringstream buf (line);
        buf >> pinName >> theta >> deltaRadius;
        if (pinName[0] != 'J')
            continue;

        // Slightly round up/down the radial coordinate to correct
        // for errors accumulated through spreadsheet computations.
        if (deltaRadius < 0 && deltaRadius > -0.02)
            deltaRadius = 0;
        else if (deltaRadius > 34.00 && deltaRadius < 34.02)
            deltaRadius = 34.00;

        coordinateMap.insert (make_pair (pinName,
                                         PolarCoordinate(
                                             roundIt(theta),
                                             roundIt(deltaRadius))));
    };

    lookupTable = true;
    fpt.close();
}

//
// moveToFixturePin- Move calRobot probe to the requested pin pad. Return
// true if the move is completed succefully.
//
bool CalRobot::moveToFixturePin (std::string pin)
{
    if (!lookupTable)
        throw CSCErrorException("The lookup table does not exist. Use moveToCoordinate() instead.");

 //    waitTimeout (T_COMMAND_INTERVAL);
    if (!autoProbe && isProbeEngaged()){
	// Make sure the probe is disengaged before it is commanded to move
	if (!disEngageProbe()){
	    throw CSCErrorException("Failed to disengage probe before execute the requested move.");

// 	    std::cerr << "Failed to disengage probe before execute the"
// 		 << "requested move. Program aborted." << std::endl;
// 	    exit (1);
	}
	waitTimeout (3*T_COMMAND_INTERVAL);
    }

    // Search the coordinate map
    ChannelCoordinate::iterator p =
	coordinateMap.find (pin);
    if (p == coordinateMap.end()){
	std::ostringstream msg;
	msg << "The fixture coordinate system does not contain the requested pin "
	    << pin;
	throw CSCErrorException(msg.str());
    }

    int theta = (*p).second.theta;

    // If fixture is inverted for TDR measurements, then the
    // coordinate of a point needs to be transformed
    // accordingly. Because the radial values are symetrically around
    // the center, they don't need to be transformed, hopefully.
    if (fixtureInverted)
	theta = transformTheta (theta);

    // Correct for theta offset.
    theta += thetaOffset;

    rbcLog << (*p).first << " "
	 << theta << " "
	 << (*p).second.deltaRadius << std::endl;

    // Command the probe to move to the specified coordinate.
    return (moveToCoordinate (theta, (*p).second.deltaRadius));
}

//
// moveToCoordinate- moves the probe to the specified coordinate
//
bool CalRobot::moveToCoordinate (double theta, double radius)
{
    // Convert the degrees and mm into the calRobot units
    int angle = roundIt(theta);
    int r = roundIt(radius);

    if (angle < MIN_THETA || angle > MAX_THETA){
	throw CSCErrorException("The requested theta is out of range.");

// 	std::cerr << "The requested theta is out of range. Program aborted" << std::endl;
// 	exit (1);
    }
    else if (r < MIN_DISPLACEMENT || r > MAX_DISPLACEMENT){
	throw CSCErrorException("The requested displacement is out of range.");

// 	std::cerr << "The requested displacement is out of range. Program aborted" << std::endl;
// 	exit (1);
    }

    std::ostringstream move;
    move << "MV" << ((angle >= 0)?"+":"-");
    move.fill('0');
    move.width(5);
    move << abs(angle);

    move << ((r >= 0)?"+":"-");
    move.fill('0');
    move.width(4);
    move << abs(r);

    std::string command (move.str());
    if (writeToPort (command)){
// 	waitTimeout (0.050);
	if (readFromPort ("MC")){
	    rbcLog << "I am at the requested coordinate." << std::endl;
	    // increment zcounts if in auto Z mode
	    if (autoProbe)
		zcounts++;
	    return true;
	}
    }

    std::cerr << "I failed to move to the requested coordinate: "
	 << response << std::endl;
    return false;
}

//
// engageProbe - actuate the calRobot probe
//
bool CalRobot::engageProbe()
{
//     if (probeEngaged)
// 	return true;

    if (writeToPort ("SL1")){
	if (readFromPort ("S1")){
	    rbcLog << "I have the probe engaged." << std::endl;
	    probeEngaged = true;

	    // increment zcounts
	    zcounts++;

	    return true;
	}
    }

    std::cerr << "I failed to have the probe engaged. "
	 << response << std::endl;
    return false;
}

//
// disEngageProbe - retract the calRobot probe
//
bool CalRobot::disEngageProbe()
{
//     if (!probeEngaged)
// 	return true;

    if (writeToPort ("SL0")){
	if (readFromPort ("S0")){
	    rbcLog << "I have the probe disengaged." << std::endl;
	    probeEngaged = false;
	    return true;
	}
    }

    std::cerr << "I failed to have the probe disengaged. "
	 << response << std::endl;
    return false;
}

//
// isProbeEngaged- check to see if the probe is engaged
//
bool CalRobot::isProbeEngaged()
{
    probeEngaged = false;

    if (writeToPort ("ZQ")){
	if (readFromPort ("Z")){
	    if (response.find ("ZD"))
		probeEngaged = true;
	}
    }

    return probeEngaged;
}

//
// autoProbeMode- put the probe in automatical engagement mode.
//
bool CalRobot::autoProbeMode()
{
    if (autoProbe)
	return true;

    if (writeToPort ("AZ")){
	if (readFromPort ("ZA")){
	    rbcLog << "I put the probe in auto engagement mode." << std::endl;
	    autoProbe = true;
	    return true;
	}
    }

    std::cerr << "I failed to put the probe in auto engagement mode. "
	 << response << std::endl;
    return false;
}

//
// autoProbeMode- put the probe in automatical engagement mode.
//
bool CalRobot::manualProbeMode()
{
    if (!autoProbe)
	return true;

    if (writeToPort ("MZ")){
	if (readFromPort ("ZM")){
	    rbcLog << "I put the probe in manual engagement mode." << std::endl;
	    autoProbe = false;
	    return true;
	}
    }

    std::cerr << "I failed to put the probe in manual engagement mode. "
	 << response << std::endl;
    return false;
}

//
// getStatus- get the current status of the calRobot
//
void CalRobot::getStatus (std::string &status)
{
    int count = 0;
    int nBytes;
    if (writeToPort("QY")){
	do{
	    nBytes = read (fd, inBuf, sizeof(inBuf));
	    if (nBytes > 0)
		break;
	    count++;
	    waitTimeout (0.050);
	}while (count < 200);
	if (count < 200)
	    status = std::string(inBuf);
	else
	    status = "Failed to read status";
    }
    else
	status = "Failed to read status";

}

//
// setThetaOffset - set the offset angle for theta-axis
//
void CalRobot::setThetaOffset (double theta)
{
    thetaOffset = roundIt(theta);
}

//
// fixtureInverteMode - command the CalRobot to operate in fixture invert mode
//
void CalRobot::fixtureInvertedMode()
{
    fixtureInverted = true;
}

//
// fixtureNormalMode - command the CalRobot to operate in fixture normal mode
//
void CalRobot::fixtureNormalMode()
{
    fixtureInverted = false;
}

//
// goHome - command the CalRobot to go to its homing default reset position
//
bool CalRobot::goHome()
{
    rbcLog << "I am crawling home. Thus, be patient." << std::endl;

    // Send reset command
    if (writeToPort ("RS")){
	waitForReady (240);
	rbcLog << "I am home." << std::endl;
	return true;
    }

    std::cerr << "I failed to go home:  "
	 << response << std::endl;
    return false;
}

//
// waitTimeout -- Wait for the specified timeout value in seconds.
//
void CalRobot::waitTimeout (double seconds)
{
    CSCUtil::wait(seconds);

//     const ImsTimestamp start;
//     while (true) {

// 	// Check whether enough time has elapsed
// 	ImsTimestamp delta;
// 	delta -= start;
// 	if (delta.seconds () > timeout) {
// 	    // Short timeout is complete
// 	    return;
// 	}

// 	// We need to burn some time.  Give another thread an
// 	// opportunity to do something.
// 	sched_yield();
//     }
}


//
// sendCommand - send a command to the CalRobot
//
bool CalRobot::sendCommand(std::string command)
{
    return (writeToPort(command));
}

//
// listCommands - lists all the CalRobot raw commands
//
void CalRobot::listCommands()
{
    std::cout << std::endl << std::endl
         << "CalRobot Command List." << std::endl << std::endl
         << "\"QY\":	System query." << std::endl
         << "\"RS\": System reset and park." << std::endl
         << "\"RT+XXXXX\": Rotate to theta XXXXX (RT+18000: Rotate 180 degrees CW)." << std::endl
         << "\"LN+YYYY\": Extend radially to position YYYY (LN+0400: extends to 4mm)." << std::endl
         << "\"SL1\": Engage probe." << std::endl
         << "\"SL0\": Disengage probe." << std::endl
         << "\"R?\": Query the current theta position." << std::endl
         << "\"L?\": Query the current radial position." << std::endl
         << "\"ZQ\": Query the current probe position." << std::endl
         << "\"MV+XXXXX+YYYY\": Move to (XXXXX, YYYY) position." << std::endl
         << "\"AZ\": Select autoZ mode." << std::endl
         << "\"MZ\": Select manaualZ mode." << std::endl
         << "\"ZCNTUUUUUUUUU\": Set Z-Axis cycle counter to UUUUUUUUU counts." << std::endl
         << "\"ZCNT?\": Query Z-Axis cycle counts." << std::endl;
}

//***********************************************************************************//
// Private functions
//***********************************************************************************//

//
// calRobotExist- Indirectly check the calRobot existance
//
void CalRobot::checkCalRobot()
{
    if (writeToPort("QY")){
	if ((readFromPort ("RDY") == false) && noResponse){
            throw CSCErrorException("CalRobot does not respond. Check its existance or its connection.");
	}
    }
}

//
// roundIt-- round the value to 100*value
//
int CalRobot::roundIt (double value)
{
    value *= 100.0;
    double x = floor (value);
    int result = static_cast<int>(x);
    double diff = value - x;
    if (diff > 0.5)
	result += 1;
    else if ((diff == 0.5) && (result%2))
	result += 1;

    return result;
}

//
// writeToPort - send the specified command to the CalRobot
//

bool CalRobot::writeToPort (std::string command)
{
    command += "\r";
    int commandLength = command.size();
    int bytes = write (fd, command.c_str(), commandLength);
    if (bytes != commandLength){
	std::cerr << "Failed to write \"" << command.c_str()
	     << "\" to " << portName << " port: Bytes sent = " << bytes << std::endl;
	return false;
    }

    return true;

}

//
// readFromPort - read back the reponse from the CalRobot
//
bool CalRobot::readFromPort (std::string expect)
{
    int count = 0;
    for (int tries=0; tries<3; ++tries){
	int nBytes;
	do{
	    nBytes = read (fd, inBuf, sizeof(inBuf));
	    if (nBytes > 0)
		break;
// 	    std::cerr << "Count = " << ++count << std::endl;
	    count++;
	    waitTimeout (0.050);
	}while (count < 200);
	if (count < 200){
	    noResponse = false;
	    response = std::string(inBuf);
	    if (response.find (expect) < ((unsigned)nBytes))
		return true;
	}
	else{
	    noResponse = true;
	}
    }

    return false;
}

//
// setupComPort - set up the RS323 port II for PC<=>CalRobot communications
//
void CalRobot::setupComPort()
{
#ifdef linux
    portName = "/dev/ttyS1";
#else
    portName = "/dev/ttyb",
#endif

    fd = open (portName.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
	std::ostringstream msg;
	msg << "Failed to open the " << portName
	    << " port. Program aborted.";
	throw CSCErrorException(msg.str());
    } else {
	fcntl (fd, F_SETFL, 0);
	rbcLog << "Opened the " << portName << " port." << std::endl;
    }

    // lets std::set the baud rate (and a few other vars)
    struct termios serPortOptions;

    tcgetattr (fd, &serPortOptions);

    cfsetispeed (&serPortOptions, B115200);
    cfsetospeed (&serPortOptions, B115200);

    // set local mode control, enable rcvr to read
    serPortOptions.c_cflag |= (CLOCAL | CREAD);
    serPortOptions.c_cflag &= (~PARENB);
    serPortOptions.c_cflag &= (~CSTOPB);
    serPortOptions.c_cflag &= (~CSIZE);
    serPortOptions.c_cflag |= CS8;

    serPortOptions.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    serPortOptions.c_oflag &= ~OPOST;

    serPortOptions.c_cc[VMIN] = 0;
    serPortOptions.c_cc[VTIME] = 1;



    // std::set HW flow control (handshaking)
    //    serPortOptions.c_cflag |= CRTSCTS;

    // set the new options
    tcsetattr (fd, TCSANOW, &serPortOptions);

}

//
// transformTheta- Transform the theta to correct for the case that
// the fixture is up side down rotated arount 0-180 (X) axis.
//
int CalRobot::transformTheta (int theta)
{
    static bool first = true;
    static int zeroRefTheta = 97;

    // Find reference theta
    if (first == true){
        ChannelCoordinate::iterator p = coordinateMap.find ("J34.A00");
        int thetaA = (*p).second.theta;
        p = coordinateMap.find ("J34.B00");
        int thetaB = (*p).second.theta;
        zeroRefTheta = thetaB - thetaA;
        first = false;
    }

    if (theta <= 0)
        theta = 0;
    else
        theta = 36000-theta;

    theta += zeroRefTheta;
    if (theta >= 36000)
        theta -= 36000;

    return theta;
}

//
// rotate - command the CalRobot to rotate its theta-axis to the specified angle
//

bool CalRobot::rotate (int theta)
{
    if (theta < MIN_THETA || theta > MAX_THETA){
	throw CSCErrorException("The requested theta is out of range.");
    }
    std::ostringstream rotate;
    rotate << "RT" << ((theta>=0)?"+":"-");
    rotate.fill('0');
    rotate.width(5);
    rotate << abs(theta);

    std::string command (rotate.str());
    if (writeToPort (command)){
// 	waitTimeout (0.050);
	if (readFromPort ("IP1")){
	    int tries = 0;
	    do{
		waitTimeout (T_COMMAND_INTERVAL);
		int measuredTheta = currentTheta();
		if (abs(measuredTheta-theta) < THETA_RESOLUTION){
		    rbcLog << "I am at the requested theta." << std::endl;
		    return true;
		}
	    }while (tries++ < MAX_TRIES);
	}
    }

    std::cerr << "I failed to rotate to the requested theta: "
	 << response << std::endl;
    return false;
}

//
// displace - command the calRobot to displace its R-axis to the specified distance
//
bool CalRobot::displace (int distance)
{
    if (distance < MIN_DISPLACEMENT || distance > MAX_DISPLACEMENT){
	throw CSCErrorException("The requested displacement is out of range.");
    }
    std::ostringstream displace;
    displace << "LN" << ((distance>=0)?"+":"-");
    displace.fill('0');
    displace.width(4);
    displace << abs(distance);

    std::string command (displace.str());
    if (writeToPort (command)){
// 	waitTimeout (1.000);
	if (readFromPort ("IP2")){
	    int tries = 0;
	    do{
		waitTimeout (3*T_COMMAND_INTERVAL);
		int measuredDistance = currentDisplacement();
		if (abs(measuredDistance-distance) <
		    DISPLACEMENT_RESOLUTION){
		    rbcLog << "I am at the requested displacement." << std::endl;
		    return true;
		}
	    }while (tries++ < MAX_TRIES);
	}
    }

    std::cerr << "I failed to rotate to the requested displacement: "
	 << response << std::endl;
    return false;
}

//
// isReady - check the ready status of the CalRobot
//
bool CalRobot::isReady()
{
    if (writeToPort("QY")){
	if (readFromPort ("RDY")){
	    rbcLog << "I am ready." << std::endl;
	    return true;
	}
    }

    std::cerr << "I am not ready yet: " << response << std::endl;
    return false;
}

//
// currentTheta - return the current theta of the CalRobot
//
int CalRobot::currentTheta()
{
    int theta = BAD_THETA;

    if (writeToPort ("R?")){
	if (readFromPort ("RP")){
	    unsigned atIndex = response.find ("RP");
	    if (atIndex < response.size()){
	      std::string thetaStr = response.substr(atIndex+2);
		std::istringstream istr (thetaStr.c_str());
		istr >> theta;
// 		theta /= 100;
	    }
	}
    }

    return theta;
}

//
// currentDisplacement - return the R postion of the CalRobot
//
int CalRobot::currentDisplacement()
{
    int displacement = BAD_DISPLACEMENT;

    if (writeToPort ("L?")){
	if (readFromPort ("LP")){
	    unsigned atIndex = response.find ("LP");
	    if (atIndex < sizeof(inBuf)){
	      std::string displacementStr = response.substr(atIndex+2);
		std::istringstream istr (displacementStr.c_str());
		istr >> displacement;
// 		displacement /= 100;
	    }
	}
    }

    return displacement;
}

//
// waitForReady - wait until the CalRobot is in its ready state or
// the specified timeout reaches its limit.
//
void CalRobot::waitForReady (int timeout)
{
    do{
	if (isReady())
	    break;
	else{
	    // Wait for 1 second
	    waitTimeout (1.000);
	    timeout--;
	}

    }while (timeout > 0);

    if (timeout == 0){
	throw CSCErrorException("Robot arm is not ready to accept commands.");
    }
}

//
// setZcounts - program the Z count number to the Flash of the CalRobot controller.
//
bool CalRobot::setZcounts (int counts)
{
    if (counts < 0 || counts > MAX_ZCOUNTS){
	throw CSCErrorException("The requested counts is out of range.");
    }
    std::ostringstream streamBuf;
    streamBuf << "ZCNT";
    streamBuf.fill('0');
    streamBuf.width(9);
    streamBuf << counts;

    std::string command (streamBuf.str());
    if (writeToPort (command)){
	if (readFromPort (command.substr(1))){
	    rbcLog << "I successfully wrote the zcounter into the flash." << std::endl;
	    zcounts = counts;
	    return true;
	}
    }

    std::cerr << "I failed to write to the flash: "
	 << response << std::endl;
    return false;
}

//
// getZcountsFromFlash - return the Z-count number read back from the CalRobot
// Flash
//
int CalRobot::getZcountsFromFlash()
{
    int counts = BAD_ZCOUNTS;

    if (writeToPort ("ZCNT?")){
	if (readFromPort ("CNT")){
	    unsigned atIndex = response.find ("CNT");
	    if (atIndex < response.size()){
	      std::string countsStr = response.substr(atIndex+4);
		std::istringstream istr (countsStr.c_str());
		istr >> counts;
	    }
	}
    }

    return counts;
}
