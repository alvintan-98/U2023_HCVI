

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : CTCS.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 04/09/12 08:15:29
        PREVIOUS DELTA  : 11/17/04 13:55:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS.cxx                         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/27/02    First releae of CTCS                 ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CTCS.cxx
//  Purpose: Source file for CTCS
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CTCS.hxx"
#include "CTCS.mid"

#include <WellsCTCS_Client.h>
#include <EVXASupport.hxx>
#include "TIStdglobal.hxx"

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/select.h>
#include <math.h>

using namespace std;

typedef enum {NOTSTARTED, INITIALIZED, STARTED, STOPPED} WellsCTCSStatus;

/*********************/
/* GLobal Vars     */
/*********************/
static WellsCTCSStatus WellsCTCSStatusFlag;


/* File Descriptors for the pipes. The client's nameing is correct. The
 * client should read on rdFD and write on wtFD. The server side will
 * swap the meaning of these */
static int rdFD = 0;
static int wtFD = 0;

/********************************************************************/
/*                                                                                                                                */
/*                               Internal Functions/Procedures                                  */
/*                                                                                                                                */
/********************************************************************/
static bool CTCSToInt(std::string sValue, int *pIntVal)
{
        std::string intNumbers = "-0123456789";
        bool retVal = false;

    if (sValue.find_first_not_of(intNumbers) == string::npos)
    {
        istringstream is1(sValue);
        is1 >> *pIntVal;
                retVal = true;
    }

        return retVal;
}

static bool CTCSToFloat(std::string sValue, float *pFloatVal)
{
    std::string floatNumbers = "0123456789.-efEF";
        bool retVal = false;

    if (sValue.find_first_not_of(floatNumbers) == string::npos)
    {
        istringstream is1(sValue);
        is1 >> *pFloatVal;
        retVal = true;
    }

        return retVal;
}


static bool CTCSFileExists(std::string fileName)
{
        struct stat sb;

        return ((stat(fileName.c_str(), &sb) == 0) && S_ISREG(sb.st_mode));
}

static bool WellsCTCSNotStarted(std::string funcCall)
{
        bool retStatus = false;

        if (WellsCTCSStatusFlag == STARTED)
        {
                retStatus = false;
        } else
        {
                cout << "WellsCTCS_Client: Interface not started in "  << funcCall << endl;
                retStatus = true;
        }

        return retStatus;
}

/********************************************************************/
/*                                                                                                                                */
/*        WellsCTCS_IF: Interface Functions/Procedures                          */
/*                                                                                                                                */
/*        The functions defined in this section are callable from        */
/*        the stdprogram routines (or from itp routines). Each one      */
/*        is also defined in the WellsCTCS_IF.h header file.              */
/*                                                                                                                                */
/********************************************************************/
#define READPIPE_NAME "/tmp/CTCSReadPipe"
#define WRITEPIPE_NAME "/tmp/CTCSWritePipe"
#define EXTERNALFILENAME "/u/TI_apps/enVision/WellsCTCS/bin/WellsCTCS_IF"

#define SETUP_FILENAME "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/CTCS_cfg.txt"
//#define SETUP_FILENAME "/tmp/CTCS_cfg.txt"

static void OpenPipes(void)
{
        // Open pipes. The order these are opened must stay this way or
        // application will hang.
    rdFD = open(READPIPE_NAME, O_RDONLY);
    wtFD = open(WRITEPIPE_NAME, O_WRONLY);
}

static void ClosePipes(void)
{
        close(rdFD);
        close(wtFD);
}

typedef enum {PIPE_CLOSED, PIPE_TIMEOUT, PIPE_READ_OK} PIPE_STATUS;
static void ParsePipeData(const std::string temp, int *functionId, int *errCode, CTCSSTRVEC& vPipeData)
{
        std::string tempData = temp;
        std::string token;
        int tokenCnt = 0;
        int argCnt = 0;

        while (tempData.find(";", 0) != std::string::npos)
        {
                size_t pos = tempData.find(";", 0);
                token = tempData.substr(0, pos);
                tempData.erase(0, pos+1);
                istringstream is1(token);

                switch (tokenCnt)
                {
                        case 0:
                                // This is the functionId.
                                is1 >> *functionId;
                                tokenCnt++;
                                break;
                        case 1:
                                // This is the argument count.
                                is1 >> *errCode;
                                tokenCnt++;
                                break;
                        default:
                                vPipeData.push_back(token);
                                break;
                }
        }
}

#define MAX_RETRIES 3

PIPE_STATUS ProcessPipeData(int *functionId, int *errCode, CTCSSTRVEC& vPipeData)
{
        fd_set set;
        struct timeval timeout;
        int rv;
        PIPE_STATUS retStatus = PIPE_TIMEOUT;
        int num;
        char inChar;
        bool done = false;
        std::string dataString;
        int retries = 0;

        while ((!done) && (retries < MAX_RETRIES))
        {
                FD_ZERO(&set);
                FD_SET(rdFD, &set);
                timeout.tv_sec = 2;
                timeout.tv_usec = 0;

                rv = select(rdFD + 1, &set, NULL, NULL, &timeout);
                if (rv == -1)
                {
			if (errno != EINTR)
			{
				perror("Select()");
                        	retStatus = PIPE_CLOSED;
                        	done = true;
			} else
			{
				retries++;
			}
                } else if (rv == 0)
                {
                        if (dataString.length() > 0)
                        {
                                retries++;
                        }
                } else
                {
                        num = read(rdFD, &inChar, 1);
                        if (num > 0)
                        {
                                if (inChar != (char) 0)
                                {
                                        dataString += inChar;
					retries = 0;
					const char* c_str();

                                        if (dataString.find("EOD") != std::string::npos)
                                        {
                                                cout << "Read: " << dataString << endl;
                                                ParsePipeData(dataString, functionId, errCode, vPipeData);
                                                done = true;
                                                retStatus = PIPE_READ_OK;
                                        }
                                }
                        } else
                        {
                                retStatus = PIPE_CLOSED;
                                done = true;
                        }
                }
        }
        return retStatus;
}
/****************
        Function: WellsCTCSStartExternalProgram

        This CTCSStartExternalProgramunction is called from the WellsCTCSOpen routine.
        it verifies that the external c++ program has been started.

        true returned on success, false otherwise.

****************/
static bool StartExternalProgram(void)
{
        pid_t pid;
        bool retVal = false;

        pid = fork();

        if (pid == -1)
        {
                std::cout << "Unable to fork process" << endl;
                retVal = false; // fork failed.
        }  else if (pid == 0)
        {
                // child
                if (execl(EXTERNALFILENAME, EXTERNALFILENAME, READPIPE_NAME, WRITEPIPE_NAME, "logs", NULL) == -1)
                {
                        std::cout << "Unable to exec child process" << endl;
                        retVal = false; // exec child failed.
                }
        } else
        {
                // parent process
                sleep(2);
               retVal = true;
        }

        return retVal;
}


static bool WellsCTCSStartExternalProgram(void)
{
        bool intRetStatus = false;

        if (WellsCTCSStatusFlag == NOTSTARTED)
        {
                if (StartExternalProgram())
                {
                        OpenPipes();

                        WellsCTCSStatusFlag = INITIALIZED;
                        intRetStatus = true;
                }
        } else
        {
                std::cout << "WellsCTCS_Client: WellsCTCS externnal program already started" << endl;
        }

        return intRetStatus;
}

static bool WellsCTCSWriteData(std::string dataString)
{
        int num;
        bool retStatus = false;

        num = write(wtFD, dataString.c_str(), dataString.length()+1);

        if (num > 0)
        {
                retStatus = true;
        }

        return retStatus;
}


static bool WellsCTCSExecuteExternal(int functionId, std::string dataString, bool& errorCode, CTCSSTRVEC& returnData)
{
        ostringstream cmdStr;
        std::string outStr;
        int locFuncId = 0;
        int num;
        int locErrCode = 0;
        PIPE_STATUS rdStatus;

        errorCode = false; // Assume it doesn't work.

        cmdStr << dataString << "EOD";
	const char* c_str();
	cout << "Send: " << cmdStr.str().c_str() << endl;
        WellsCTCSWriteData(cmdStr.str());

        rdStatus = ProcessPipeData(&locFuncId, &locErrCode, returnData);

        if (rdStatus == PIPE_READ_OK)
        {
                if ((locErrCode == 0) || (locErrCode == 1))
                        errorCode = true;

        } else if (rdStatus == PIPE_TIMEOUT)
        {
                cout << "Error: ReadPipe timed out" << endl;
                errorCode = false;
        } else if (rdStatus == PIPE_CLOSED)
        {
                cout << "Error: ReadPipe closed" << endl;
                errorCode = false;
        }

        return errorCode;
}
static bool WellsCTCSProcessStringData(int functionID)
{
        bool retStatus;
        CTCSSTRVEC retArray;
        bool intRetStatus = false;
        ostringstream dataString;
        int locFuncId = 150;
        bool done = false;

        if (WellsCTCSNotStarted("WellsProcessStringData"))
                return intRetStatus;

        while (! done)
        {
                dataString << locFuncId << ";0;";

                WellsCTCSExecuteExternal(locFuncId, dataString.str(), retStatus, retArray);

                if (retStatus == true)
                {
                        if ((retArray.size() > 0) && (retArray[0] == "1"))
                        {
                                // first element in return array is number of items.
                                for (int ii = 1; ii < retArray.size(); ii++)
                                {
                                        cout << retArray[ii] << endl;
                                }
                        } else
                        {
                                done = true;
                        }
                        retArray.clear();
                        intRetStatus = true;
                } else
                {
                        cout << "Got Back: retStatus = False" << endl;
                        done = true;
//                        WellsCTCSProcessStringData(locFuncId);
                }
        }

        return intRetStatus;
}
/****************
        Function: WellsCTCSOpen

        This is the first function that needs to be called when using the CTCS system.
        This takes in a path to an external file that is read by the external program
        at startup.
        
        true returned on success, false otherwise.

****************/
bool WellsCTCSOpen(std::string fName)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 10;

        if (WellsCTCSStatusFlag == NOTSTARTED)
        {
                if (! WellsCTCSStartExternalProgram())
                {
                        cout << "WellsCTCS_Client: Failed to start external server program." << endl;
                        return intRetStatus;
                }
                
                dataString << functionId << ";1;" << fName << ";";
		
                WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

                if( retStatus == true)
                {
                        intRetStatus = true;
                        WellsCTCSStatusFlag = STARTED;
                } else
                {
                        //WellsCTCSStatusFlag = STARTED;
                        WellsCTCSProcessStringData(functionId);
                }
        } else
        {
                if (WellsCTCSStatusFlag == INITIALIZED)
                        cout << "WellsCTCS_Client: External program started outside of WellsCTCSOpen function" << endl;

                if (WellsCTCSStatusFlag == STARTED)
                        cout << "WellsCTCS_Client: Interface already started" << endl;

                if (WellsCTCSStatusFlag == STOPPED)
                        cout << "WellsCTCS_Client: Interface already stopped, cannot restart" << endl;
        }

        return intRetStatus;
} /* WellsCTCSOpen */
/****************
        Function: WellsCTCSThermalCtrl, WellsCTCSThermalOn, WellsCTCSThermalOff, WellsCTCSPurge

        Tell the WellsCTCS 'C' routine that we will be changing the thermal
        on/off state of one or more controllers.

        true returned on success, false otherwise.

****************/
static bool WellsCTCSThermalCtrl(int funcId, std::string siteName)
{
        bool retStatus;
        CTCSSTRVEC retArray;
        bool intRetStatus = false;
        ostringstream dataString;

        if (WellsCTCSNotStarted("WellsCTCSThermalCtrl"))
                return intRetStatus;

        dataString << funcId << ";1;" << siteName << ";";
        WellsCTCSExecuteExternal(funcId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(funcId);
        }

        return intRetStatus;
} /* WellsCTCSThermalCtrl */
bool WellsCTCSOn(std::string siteName)
{
        /* Function id: 30 */

        return WellsCTCSThermalCtrl(30, siteName);
} /* WellsCTCSThermalOn */

bool WellsCTCSOff(std::string siteName)
{
        /* Function id: 31 */

        return WellsCTCSThermalCtrl(31, siteName);
} /* WellsCTCSThermalOff */

bool WellsCTCSPurge(std::string siteName, float duration)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        if (WellsCTCSNotStarted("WellsCTCSPurge"))
                return intRetStatus;

        functionId = 32;

        dataString << functionId << ";2;" << siteName << ";" << duration << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSPurge */
/****************
        Function: WellsCTCSGetNumSites

        Get the number of Sites that will be returned when we get values
        for "all" sites.

        true returned on success, false otherwise.

****************/
bool  WellsCTCSGetNumSites(int *numSites)
{
        bool retStatus;
        bool intRetStatus = false;
        int functionId;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 40;

        if (WellsCTCSNotStarted("WellsCTCSGetNumSites"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (retArray.size() == 2)
                {
                        if (CTCSToInt(retArray[1], numSites))
                        {
                                intRetStatus = true;
                        }
                }
        } else
        {
                WellsCTCSProcessStringData(functionId);
                *numSites = -1;
        }

        return intRetStatus;
} /* WellsCTCSGetNumSites */

/****************
	Function: WellsCTCSSetOffsetTemp
	Set the offsetTemp register value in WellsCTCS controller. 
	true returned on success, false otherwise.
****************/
bool WellsCTCSSetOffsetTemp(std::string siteName, float value)
{
	int functionId;
	bool retStatus;
	bool intRetStatus = false;
	CTCSSTRVEC retArray;
	ostringstream dataString;

	functionId = 33;

	if ( WellsCTCSNotStarted("WellsCTCSSetOffsetTemp"))
		return intRetStatus;
	
	dataString << functionId << ";2;" << siteName << ";" << value << ";";
	WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

	if (retStatus == true)
	{
		intRetStatus = true;
	} else
	{
		WellsCTCSProcessStringData(functionId);
	}

	return intRetStatus;
}

/****************
	Function: WellsCTCSSetSPT
	Set the SPT register value in WellsCTCS controller. 
	true returned on success, false otherwise.
****************/
bool WellsCTCSSetSPT(std::string siteName, float value)
{
	int functionId;
	bool retStatus;
	bool intRetStatus = false;
	CTCSSTRVEC retArray;
	ostringstream dataString;

	functionId = 34;

	if ( WellsCTCSNotStarted("WellsCTCSSetSPT"))
		return intRetStatus;
	
	dataString << functionId << ";2;" << siteName << ";" << value << ";";
	WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

	if (retStatus == true)
	{
		intRetStatus = true;
	} else
	{
		WellsCTCSProcessStringData(functionId);
	}

	return intRetStatus;
}

/****************
        Function: WellsCTCSSetReg

        Set a register value in WellsCTCS controller. 

        true returned on success, false otherwise.

****************/
bool WellsCTCSSetReg(std::string siteName, std::string regName, float value)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 41;

        if ( WellsCTCSNotStarted("WellsCTCSSetReg"))
                return intRetStatus;

        dataString << functionId << ";3;" << siteName << ";" << regName << ";" << value << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;

} /* WellsCTCSSetReg */

/****************
        Function: WellsCTCSGetReg

        Get a register value in WellsCTCS controller. 
        if siteName is not "all", then value[1] contains the value, otherwise
        value will contain all of the values. The MSRealArray is the size of the
        maximum number of devices, so should be large enough to hold the number
        of values returned. The valueCount value is the actual number of values
        loaded into the array.

        true returned on success, false otherwise.

****************/
bool WellsCTCSGetReg(std::string siteName, std::string regName, int *valueCount, CTCSFLOATVEC& value)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;
        float tmpVal = 0.0F;

        functionId = 42;

        if (WellsCTCSNotStarted("WellsCTCSGetReg"))
                return intRetStatus;

        dataString << functionId << ";2;" << siteName << ";" << regName << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (retArray.size() > 0)
                {
                        intRetStatus = true;
                        CTCSToInt(retArray[0], valueCount);

                        for (int ii = 0; ii < *valueCount; ii++)
                        {
                                if (CTCSToFloat(retArray[ii+1], &tmpVal))
                                {
                                        value.push_back(tmpVal);
                                } else
                                {
                                        value.push_back(1e38);
                                }
                        }
                }
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSGetReg */

bool GetLocalRegValue(std::string siteName, std::string regName)
{
    int numVals = 0;
    bool retVal = false;
    CTCSFLOATVEC regValue;

    if (WellsCTCSGetReg(siteName, regName, &numVals, regValue))
    {
       for (int ii = 0; ii < numVals; ii++)
       {
          cout << "Site = S" << (ii + 1) << " " << regName << " = " << regValue[ii] << endl;
       }
       retVal = true;
    } else
    {
       cout << "Unable to get register " << regName << " values." << endl;
    }

    return retVal;
}

/****************
        Function: WellsCTCSSetPIDParams

        Set a register value in WellsCTCS controller. 

        true returned on success, false otherwise.

****************/
bool WellsCTCSSetPIDParams(std::string siteName, float PB_Param, float TI_Param, float TD_Param)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 43;

        if (WellsCTCSNotStarted("WellsCTCSSetPIDParams"))
                return intRetStatus;

        dataString << functionId << ";4;" << siteName << ";" << PB_Param << ";" << TI_Param << ";" << TD_Param << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSSetPIDParams */

bool WellsCTCSGetPIDParams(std::string siteName,  int *valueCount, CTCSFLOATVEC& PB_Param,
                                        CTCSFLOATVEC& TI_Param, CTCSFLOATVEC& TD_Param)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;
        int numVals = 0;

        functionId = 44;

        if (WellsCTCSNotStarted("WellsCTCSGetPIDParams"))
                return intRetStatus;

        dataString << functionId << ";1;" << siteName << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (CTCSToInt(retArray[0], &numVals))
                {
                        int cnt = 1;
                        float tmpVal;

                        *valueCount = numVals / 3;

                        for (int ii = 0; ii < *valueCount; ii++)
                        {

                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        PB_Param.push_back(tmpVal);

                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        TI_Param.push_back(tmpVal);

                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        TD_Param.push_back(tmpVal);
                        }
                } else
                {
                        *valueCount = 0;
                }
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSGetPIDParams */

bool  GetLocalPIDParameters(std::string siteName)
{
    int numVals = 0;
    bool retVal = false;
    CTCSFLOATVEC PB_Param;
    CTCSFLOATVEC TI_Param;
    CTCSFLOATVEC TD_Param;

    if (WellsCTCSGetPIDParams(siteName, &numVals, PB_Param, TI_Param, TD_Param))
    {
       for (int ii = 0; ii < numVals; ii++)
       {
          cout << "Site = S" << (ii + 1);
          cout << " PB= " << PB_Param[ii];
          cout << " TI= " << TI_Param[ii];
          cout << " TD= " << TD_Param[ii] << endl;
       }
       retVal = true;
    } else
    {
       cout << "Unable to get PID Parameters" << endl;
    }

    return retVal;
}

/****************
        Function: WellsCTCSRun

        This function will run any valid command that can be executed in the CTCS_IF
        standalone program. All output is routed back to the console display.

        true returned on success, false otherwise.

****************/
bool WellsCTCSRun(std::string cmdStr)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 60;

        if (WellsCTCSNotStarted("WellsCTCSRun"))
                return intRetStatus;

        dataString << functionId << ";1;" << cmdStr << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        /* Either way we want to output all of the strings to the screen */
        WellsCTCSProcessStringData(functionId);
        intRetStatus = retStatus;

        return intRetStatus;
} /* WellsCTCSRun */

/****************
        Function: WellsCTCSRunScript

        This function will run a script file from the local machine. 

        Note: Any commands that use file names need to remember that the file names
                  will be local to the local host. TODO: Check where files are found.

        true returned on success, false otherwise.

****************/
bool  WellsCTCSRunScript(std::string scriptName)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 61;

        if (WellsCTCSNotStarted("WellsCTCSRunScript"))
                return intRetStatus;

        if (CTCSFileExists(scriptName))
        {
                dataString << functionId << ";1;" << scriptName << ";" ;
                WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

                /* Either way we want to output any strings to the screen */
                WellsCTCSProcessStringData(functionId);
                intRetStatus = retStatus;
        } else
        {
                cout << "WellsCTCSRunScript: File not found: " << scriptName << endl;
        }

        return intRetStatus;
} /* WellsCTCSRunScript */

/****************
        Function: WellsCTCSClose

        Tell the WellsCTCS 'C' routine that we will be closing down it will do
        any cleanup that may be required.

        true returned on success, false otherwise.

****************/
bool  WellsCTCSClose(void)
{
        bool retStatus;
        bool intRetStatus = false;
        int functionId;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 70;

        if (WellsCTCSNotStarted("WellsCTCSClose"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                /* Had error stopping, try to get status strings */
                WellsCTCSProcessStringData(functionId);
        }

 //       WellsCTCSStatusFlag = STOPPED;
	WellsCTCSStatusFlag = NOTSTARTED;

        return intRetStatus;

} /* WellsCTCSClose */


/****************
        Function: WellsCTCSRead

        This function gets the current, min, max temps for the specified sites.

        true returned on success, false otherwise.

****************/
bool WellsCTCSRead(std::string siteName, int *valueCount, CTCSFLOATVEC& currentTemp,
                        CTCSFLOATVEC& minTemp, CTCSFLOATVEC& maxTemp)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;
        int numVals = -1;

        functionId = 45;

        if (WellsCTCSNotStarted("WellsCTCSRead"))
                return intRetStatus;

        dataString << functionId << ";1;" << siteName << ";" ;
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (CTCSToInt(retArray[0], &numVals))
                {
                        int cnt = 1;
                        float tmpVal;

                        *valueCount = numVals / 3;

                        for (int ii = 0; ii < *valueCount; ii++)
                        {
                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        currentTemp.push_back(tmpVal);

                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        minTemp.push_back(tmpVal);

                                if (CTCSToFloat(retArray[cnt++], &tmpVal))
                                        maxTemp.push_back(tmpVal);
                        }
                } else
                {
                        *valueCount = 0;
                }
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSRead */

bool  GetLocalCTCSRead(std::string siteName)
{
    int numVals = 0;
    bool retVal = false;
    CTCSFLOATVEC curTemp;
    CTCSFLOATVEC minTemp;
    CTCSFLOATVEC maxTemp;

    if (WellsCTCSRead(siteName, &numVals, curTemp, minTemp, maxTemp))
    {
       for (int ii = 0; ii < numVals; ii++)
       {
          cout << "Site = S" << (ii + 1);
          cout << " cur= " << curTemp[ii];
          cout << " min= " << minTemp[ii];
          cout << " max= " << maxTemp[ii] << endl;
       }
       retVal = true;
    } else
    {
       cout << "Unable to get temperature values" << endl;
    }

    return retVal;
}

bool WellsCTCSResetRange(std::string siteName)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 46;

        if (WellsCTCSNotStarted("WellsCTCSResetRange"))
                return intRetStatus;

        dataString << functionId << ";1;" << siteName << ";" ;
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSResetRange */

bool WellsCTCSRunAutoTune(std::string siteName, float autoTuneTemp)
{
	CTCSFLOATVEC PB_Param;
	CTCSFLOATVEC TI_Param;
	CTCSFLOATVEC TD_Param;
	int *valueCount;
	int numVals = 0;

        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 47;

        if (WellsCTCSNotStarted("WellsCTCSRunAutoTune"))
                return intRetStatus;

        dataString << functionId << ";2;" << siteName << ";" << autoTuneTemp << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
            intRetStatus = true;
        } else
        {
            WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
}

bool WellsCTCSHoldTempRead(std::string siteName)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 48;

        if (WellsCTCSNotStarted("WellsCTCSHoldTempRead"))
                return intRetStatus;

        dataString << functionId << ";1;" << siteName << ";" ;
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
}

bool WellsCTCSResumeTempRead(std::string siteName)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 49;

        if (WellsCTCSNotStarted("WellsCTCSResumeTempRead"))
                return intRetStatus;

        dataString << functionId << ";1;" << siteName << ";" ;
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
}

/****************
        Function: WellsCTCSWaitForStableValue

        This function will wait for the 'regName' register to reach a stable
        value for all of the sites on the board. The function will also return
        if we reach the timeOut point. Set timeout to -1.0 for infinite wait.

        Stable is within +/- 3 degrees.

        true: all sites at stable value
        false: Error, or timedOut. Sites not at stable value.

****************/
bool WellsCTCSWaitForStableValue(std::string siteName, std::string regName, float activeTemp, float timeOut)
{
        bool atTemp;
        bool intRetStatus = false;
        bool loopComplete;
        int stableTries;
        float accTime;
        CTCSFLOATVEC fValues;
        int nSites;
        bool locRet;
        int tmpCnt;
        int dotCnt;
        float ckTemp;

        if (WellsCTCSNotStarted("WellsCTCSWaitForStableValue"))
                return intRetStatus;

        loopComplete = false;
        stableTries = 0;
        accTime = 0.0;
        tmpCnt = 0;
        dotCnt = 0;

        cout << "WellsCTCS: Waiting for temp: " << activeTemp << endl;

        while (loopComplete == false)
        {
                sleep(1);
                accTime += 1.0;

                locRet = WellsCTCSGetReg(siteName, regName, &nSites, fValues);
                atTemp = true;
                for( int ii = 0; ii < nSites; ii++)
                {
                        ckTemp = fabs(activeTemp - fValues[ii]);
                        if (ckTemp > 3.0)
                        {
                                atTemp = false;
                        }
                }

                if (atTemp == true)
                {
                        if (stableTries == 20)
                        {
                                loopComplete = true;
                                intRetStatus = true;
                        } else
                        {
                                stableTries++;
                        }
                } else if ((timeOut >= 0.0) && (timeOut <= accTime))
                {
                        cout << "- timed out" << endl;
                        loopComplete = true;
                } else if (atTemp == false)
                {
                        stableTries = 0;
                }
                if (tmpCnt == 2)
                {
                        tmpCnt = 0;
                        if (dotCnt == 50)
                        {
                                cout << endl;
                                dotCnt = 0;
                        } else
                        {
                                dotCnt++;
                        }

                        if (stableTries > 0)
                        {
                                cout << "*";
                                cout.flush();
                        } else
                        {
                                cout << ".";
                                cout.flush();
                        }
                } else
                {
                        tmpCnt++;
                }
        }

       if (atTemp == true)
        {
                cout << endl;
        }

        return intRetStatus;
} /* WellsCTCSWaitForStableValue */

/****************
        Function: WellsCTCSAtStableValue

        This function will check for the 'regName' register to be at a stable value.
        Stable is within +/- 3 degrees.

        true: all sites at stable value
        false: Error, or sites not at stable value.

****************/
bool WellsCTCSAtStableValue(std::string siteName, std::string regName, float activeTemp)
{
        bool intRetStatus = false;
        bool atTemp;
        bool loopComplete;
        int stableTries;
        CTCSFLOATVEC fValues;
        int nSites;
        bool locRet;
        float ckTemp;

        if (WellsCTCSNotStarted("WellsCTCSAtStableValue"))
                return intRetStatus;

        loopComplete = false;
        stableTries = 0;

        while (loopComplete == false)
        {
                sleep(1);

                locRet = WellsCTCSGetReg(siteName, regName, &nSites, fValues);
                atTemp = true;

                for(int ii = 0; ii < nSites; ii++)
                {
                        ckTemp = fabs(activeTemp - fValues[ii]);
                        if (ckTemp > 3.0)
                                atTemp = false;
                }

                if (atTemp == true)
                {
                        if (stableTries == 4)
                        {
                                loopComplete = true;
                                intRetStatus = true;
                        } else
                        {
                                stableTries++;
                        }
                } else
                {
                        loopComplete = true;
                }
        }

        return intRetStatus;
} /* WellsCTCSAtStableValue */

#if 0
// Following four functions not used.
/****************
        Functions: WellsCTCSWaitForStableTemp
                           WellsCTCSAtStableTemp
                           WellsCTCSSetReadyWindow
                                 WellsCTCSGetReadyWindow
        
        true returned on success, false otherwise.

****************/
bool WellsCTCSWaitForStableTemp(std::string siteName, int timeOut, bool *ready)
{
        int functionId;
        bool retStatus;
        bool intRetStatus = false;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 120;

        if (WellsCTCSNotStarted("WellsCTCSWaitForStableTemp"))
                return intRetStatus;

        cout << "WellsCTCS_Client: Use CTCSWaitForStableValue with 'PV' as regName." << endl;
        return intRetStatus;


#if 0
        dataString << functionId << ";2;" << siteName << ";" << timeOut << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);
 
        if (retStatus == true)
        {
                cout << "RetArray size = " << retArray.size() << endl;
                cout << "[0] = " << retArray[0] << endl;
                cout << "[1] = " << retArray[1] << endl;
                /* TODO: Get ready value (T/F) from string data */
                ready = false;
                intRetStatus = true;
        } else
        {
                ready = false;
                WellsCTCSProcessStringData(functionId);
        }
#endif

        return intRetStatus;
} /* WellsCTCSWaitForStableTemp */


bool WellsCTCSSetReadyWindow(int readyTime, float readyTemp)
{
        int functionId;
        bool intRetStatus = false;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 121;

        if (WellsCTCSNotStarted("WellsCTCSReadyWindow"))
                return intRetStatus;

        dataString << functionId << ";2;" << readyTime << ";" << readyTemp << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(retStatus);
        }

        return intRetStatus;
} /* WellsCTCSGetReadyWindow */

bool WellsCTCSGetReadyWindow(int *readyTime, float *readyTemp)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 122;

        if (WellsCTCSNotStarted("WellsCTCSGetReadyWindow"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (retArray.size() == 3)
                {
                        if (CTCSToInt(retArray[1], readyTime) && CTCSToFloat(retArray[2], readyTemp))
                        {
                                intRetStatus = true;
                        }
                }
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSGetReadyWindow */

bool WellsCTCSAtStableTemp(std::string siteName, bool *ready)
{
        bool intRetStatus = false;
        bool tmpStatus;
        int oldReadyTime;
        float oldReadyTemp;

        /* Set up for no waiting on ready window. */
        tmpStatus = WellsCTCSGetReadyWindow(&oldReadyTime, &oldReadyTemp);
        tmpStatus = WellsCTCSSetReadyWindow(0, oldReadyTemp);

        intRetStatus = WellsCTCSWaitForStableTemp("all", 0, ready);

        tmpStatus = WellsCTCSSetReadyWindow(oldReadyTime, oldReadyTemp);

        return intRetStatus;

} /* WellsCTCSAtStableTemp */
#endif

bool WellsCTCSCheckStatus(bool *status)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 50;

        if (WellsCTCSNotStarted("WellsCTCSCheckStatus"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (retArray[1] == "T")
                        *status = true;
                else
                        *status = false;
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
                *status = false;
        }

        return intRetStatus;
} /* WellsCTCSCheckStatus */

bool WellsCTCSSetErrorStatusFlag(void)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 51;

        if (WellsCTCSNotStarted("WellsCTCSSetErrorStatus"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSSetErrorStatusFlag */

bool WellsCTCSClearErrorStatusFlag(void)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 52;

        if (WellsCTCSNotStarted("WellsCTCSClearErrorStatus"))
                return intRetStatus;

        dataString << functionId << ";0;";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                /* TODO Retrieve current, min and max temps from string data */
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSClearErrorStatusFlag */

/****************
        Function: WellsCTCSNewLog

        true returned on success, false otherwise.

****************/
  
bool WellsCTCSNewLog(int *logId, std::string fileName, int interval)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 90;

        if (WellsCTCSNotStarted("WellsCTCSNewLog"))
                return intRetStatus;

        dataString << functionId << ";2;" << fileName << ";" << interval << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                if (retArray.size() == 2)
                {
                        if (CTCSToInt(retArray[1], logId))
                        {
                                intRetStatus = true;
                        }
                        else
                                *logId = -1;
                }
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSNewLog */


/****************
        Function: WellsCTCSLogAddRegister

        This function allows you to add a register that a log file will use to gather
        data for logging. Once a log has started you cannot add more register names.

        logId     : Id returned from WellsCTCSNewLog function call.
        regName : register name to add/remove.

        true returned on success, false otherwise.

****************/
bool WellsCTCSLogAddRegister(const int logId, std::string regName)
{
        int functionId;
        bool intRetStatus = false;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 93;

        if (WellsCTCSNotStarted("WellsCTCSLogAddRegister"))
                return intRetStatus;

        dataString << functionId << ";2;" << logId << ";" << regName << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(retStatus);
        }

        return intRetStatus;
} /* WellsCTCSLogAddRegister */

/****************
        Function: WellsCTCSLogControl

        This function controls the starting/stopping of the data logging. This is called after
        you have selected your slots and register names.

        logId : Id returned from WellsCTCSNewLog function call.
        mode  : Specifies if you should start/stop ...
                        1 - start; start the log file, overwrite if file exists.
                        2 - restart; start the log file appending to existing file
                        3 - stop; stop the current logging, file is closed
                        4 - pause; pause the current logging file
                        5 - resume; resume the current logging file
                        6 - close - stop logging, close file, and discard logId,
        true returned on success, false otherwise.

****************/
bool WellsCTCSLogControl(const int logId, const int mode)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 95;

        if (WellsCTCSNotStarted("WellsCTCSLogControl"))
                return intRetStatus;

        if ((mode >= 1) && (mode <= 6))
        {
                dataString << functionId << ";2;" << logId << ";" << mode << ";";
                WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

                if (retStatus == true)
                {
                        intRetStatus = true;
                } else
                {
                        WellsCTCSProcessStringData(functionId);
                }
        } else
        {
                cout << "WellsCTCS_Client: Mode must be between 1 and 6" << endl;
        }

        return intRetStatus;
} /* WellsCTCSLogControl */


/****************
        Function: WellsCTCSLogEvent

        This function allows you to add a textual eventStr into the log file. This will
        be written the next time the data log is written, if this is called more than
        once between log file writes, the eventStr is separated by a colon.

        logId   : Id returned from WellsCTCSnewLog function call.
        eventStr : string to add to log file.

        true returned on success, false otherwise.

****************/
bool WellsCTCSLogEvent(const int logId, std::string eventStr)
{
        bool intRetStatus = false;
        int functionId;
        bool retStatus;
        CTCSSTRVEC retArray;
        ostringstream dataString;

        functionId = 96;

        if (WellsCTCSNotStarted("WellsCTCSLogEvent"))
                return intRetStatus;

        dataString << functionId << ";2;" << logId << ";" << eventStr << ";";
        WellsCTCSExecuteExternal(functionId, dataString.str(), retStatus, retArray);

        if (retStatus == true)
        {
                intRetStatus = true;
        } else
        {
                WellsCTCSProcessStringData(functionId);
        }

        return intRetStatus;
} /* WellsCTCSLogEvent */

//------------------------------------------------------------------------------
boolean CTCS::Execute( void )
{
 static int  localLogId;
 int         parm_cnt  = 1;
 const int   num_opvar = 8;
 const int   len_opvar = 25;
 const int   num_cmds  = 26;
 const int   len_cmd   = 20; 
 int         Sites = 0;
 int         Site_Max = 1;  
 int         Test_Sites = 0;
 int         Site = 0;
 int         cmd_index = num_cmds;
 int         tokenSize = 0;
 int         logControl, logInterval;
 float       reg_val, TimeOut;
 float       Temp_val, ExpectedTemp, Offset_Temp;
 float       PB_value,TI_value,TD_value;
 float       AutoTuneTemp;
 boolean     CTCS_Ready = FALSE;
 bool        Convert_Status = FALSE;
 bool        status;    
 char *      Command;
 char *      Options;
 char        Opt[num_opvar][len_opvar];
 char        Cmd_str[1024]; 
 char        Cmd[len_cmd]; 
 std::string FilePath;
 const char *  CommandOpts[] = {"Open", "Close", "ThermalOn", "ThermalOff", "Purge",
                                "GetNumSites", "SetReg", "HoldTempRead", "ResumeTempRead",
                                "WaitForStableValue", "ResetRange", "CheckStatus",
                                "SetErrorStatusFlag", "SetPIDParams", "AutoTune",
                                "SetOffsetTemp", "SetSPT", "GetPIDParams", "GetReg",
                                "NewLog", "AddLogRegister", "LogControl", "LogEvent",
                                "AtStableValue", "ReadTemp", "Reset"  };


   if (strval != NULL) 
    {   
      strcpy (Cmd_str,  strval); 
      Command = strtok(Cmd_str," ,");
      for (int i = 1; i < num_opvar; i++) 
       {
         Options = strtok(NULL," ,");
         if (Options == NULL) break;  

         tokenSize = strlen(Options);

         memset(Opt[i], 0, len_opvar);
         if (tokenSize <= (len_opvar - 1))
         {
           strncpy(Opt[i],Options,tokenSize);
         } else
         {
           strncpy(Opt[i],Options, (len_opvar - 1));
         }
	 parm_cnt = i;
       }  

      strncpy(Cmd,Command,sizeof(Cmd)-1);

      for ( int ii = 0; ii < num_cmds; ii++)
         {
           if (strcmp(Cmd,CommandOpts[ii]) == 0)
            {
             cmd_index = ii;
             break;
            }  
         } 

     switch ( cmd_index )
      {

//  CommandOpts[] = {"Open", "Close", "ThermalOn", "ThermalOff", "Purge",
//                              "GetNumSites", "SetReg", "HoldTempRead", "ResumeTempRead",
//                              "WaitForStableValue", "ResetRange", "CheckStatus",
//                              "SetErrorStatusFlag", "SetPIDParams", "AutoTune",
//                              "SetOffsetTemp", "SetSPT", "GetPIDParams", "GetReg",
//                              "NewLog", "AddLogRegister", "LogControl", "LogEvent",
//                              "AtStableValue", "ReadTemp", "Reset"  };

        case 0:                     // Open 
 
                if (parm_cnt == 1) 
		{
                  cout << "Checking for Orphan Process and Deleting" << endl;
                  system("/u/TI_apps/enVision/WellsCTCS/cleanup.pl");
//                  Site_Max = TesterObjects.Program ->getNumberOfLoadedSites()-1;
                  cout << "Test program Max Site Value:" << Site_Max << endl;
                  switch (Site_Max)
                    {
                      case 1:
                           FilePath = "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/ctcs_1site.txt";
                           break;
                      case 2:
                           FilePath = "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/ctcs_2site.txt";
                           break;
                      case 4:
                           FilePath = "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/ctcs_4site.txt";
                           break;
                      case 8:
                           FilePath = "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/ctcs_8site.txt";
                           break;
                      default:
                           FilePath = "/u/TI_apps/enVision/WellsCTCS/Configs-TI-enVision/ctcs_1site.txt";

                    }

                  CTCS_Ready = WellsCTCSOpen(FilePath);
		}
		else
		  cout << "Error:: CTCS:Open requires a path to the setup file" << endl; 
                break; 

        case 1:                     // Close 

                CTCS_Ready = WellsCTCSClose();
                break; 

        case 2:                     // ThermalOn 

                if (parm_cnt == 1) 
		{
                  CTCS_Ready = WellsCTCSOn(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:ThermalOn requires a site parameter" << endl;
		break; 

        case 3:                     // ThermalOff

                if (parm_cnt == 1) 
		{
                  CTCS_Ready = WellsCTCSOff(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:ThermalOff requires a site parameter" << endl; 		 
                break; 

        case 4:                     // Purge    

                if (parm_cnt == 2) 
		{
                  if (CTCSToFloat(Opt[2],&reg_val))
                   CTCS_Ready = WellsCTCSPurge(Opt[1],reg_val);
		}
		else
		  cout << "Error:: CTCS:Purge requires site and time parameters" << endl; 		 
                break; 

        case 5:                     // GetNumSites
 
                if (parm_cnt == 1) 
		{
                if (WellsCTCSGetNumSites(&Sites))
                 {
                   Convert_Status = CTCSToInt(Opt[1],&Test_Sites);   
                   if (Sites == Test_Sites)   
                    {
                     CTCS_Ready = TRUE;
                    }
                   else CTCS_Ready = FALSE;
 
                 }
		}
		else
		  cout << "Error:: CTCS:GetNumSites requires a site parameter of 1 - 8" << endl; 		 		 
                break; 

        case 6:                     // SetReg    

                if (parm_cnt == 3) 
		{
                if (CTCSToFloat(Opt[3],&reg_val))
                  {
                    CTCS_Ready = WellsCTCSSetReg(Opt[1], Opt[2],reg_val);
                  } 
                else CTCS_Ready = FALSE;
		}
		else
		  cout << "Error:: CTCS:SetReg requires site, register and temp parameters" << endl; 		 		
                break; 

        case 7:                     // HoldTempRead

                if (parm_cnt == 1) 
		{
                CTCS_Ready = WellsCTCSHoldTempRead(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:HoldTempRead requires a site parameter" << endl; 		 		
                break; 

        case 8:                     // ResumeTempRead
  
                if (parm_cnt == 1) 
		{
                CTCS_Ready = WellsCTCSResumeTempRead(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:ResumeTempRead requires a site parameter" << endl; 		 		
                break; 

        case 9:                     // WaitForStableValue

                if (parm_cnt == 4) 
		{
                Convert_Status = CTCSToFloat(Opt[3],&ExpectedTemp);
                Convert_Status = CTCSToFloat(Opt[4],&TimeOut);
                CTCS_Ready = WellsCTCSWaitForStableValue(Opt[1], Opt[2], ExpectedTemp, TimeOut);
		}
		else
		  cout << "Error:: CTCS:WaitForStableValue requires site, register, temp and time out parameters" << endl; 		 		  
                break; 

        case 10:                    // ResetRange

                if (parm_cnt == 1) 
		{
                  CTCS_Ready = WellsCTCSResetRange(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:ResetRange requires a site parameter" << endl; 		 		
                break; 

        case 11:                    // CheckStatus


                CTCS_Ready = WellsCTCSCheckStatus( &status );
                if (CTCS_Ready) CTCS_Ready = status;
                else CTCS_Ready = TRUE;
	 
                break; 

        case 12:                    // SetErrorStatusFlag


                CTCS_Ready = WellsCTCSSetErrorStatusFlag();

                break; 

        case 13:                    // SetPIDParams        

                if (parm_cnt == 4) 
		{
                  Convert_Status = CTCSToFloat(Opt[2],&PB_value);
                  Convert_Status = CTCSToFloat(Opt[3],&TI_value);
                  Convert_Status = CTCSToFloat(Opt[4],&TD_value);
                  CTCS_Ready =  WellsCTCSSetPIDParams(Opt[1],PB_value,TI_value,TD_value);
		}
		else
		  cout << "Error:: CTCS:SetPIDParams requires site, PB, TI and TD parameters" << endl; 		 		
                break;
 
	case 14:                   // AutoTune    

                if (parm_cnt == 2) 
		{
                  if (CTCSToFloat(Opt[2],&AutoTuneTemp))
                    {
                      CTCS_Ready = WellsCTCSRunAutoTune(Opt[1], AutoTuneTemp);

                      if (CTCS_Ready)
                      {
                         CTCS_Ready = GetLocalPIDParameters(Opt[1]);
                      }
                    }
                  else CTCS_Ready = FALSE;
		}
		else
		  cout << "Error:: CTCS:AutoTune requires site and temp parameters" << endl; 		 		
                break;

        case 15:                    // SetOffsetTemp 

                if (parm_cnt == 2) 
		{
                  if (CTCSToFloat(Opt[2],&Offset_Temp))
                    {
                      CTCS_Ready = WellsCTCSSetOffsetTemp(Opt[1],Offset_Temp);
                    } 
                  else CTCS_Ready = FALSE;
		}
		else
		  cout << "Error:: CTCS:SetOffsetTemp requires site and offset parameters" << endl; 		 		
                break; 

        case 16:                    // SetSPT

                if (parm_cnt == 2) 
		{
                  if (CTCSToFloat(Opt[2],&Temp_val))
                    {
                      CTCS_Ready = WellsCTCSSetSPT(Opt[1],Temp_val);
                    } 
                  else CTCS_Ready = FALSE;
		}
		else
		  cout << "Error:: CTCS:SetSPT requires site and temp paramters" << endl; 		 		
                break; 

	case 17:                   // GetPIDParams

                if (parm_cnt == 1) 
		{
                CTCS_Ready = GetLocalPIDParameters(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:GetLocalPIDParamters requires a site parameter" << endl; 		 		
                break;

	case 18:                   // GetReg

                if (parm_cnt == 2) 
		{
                CTCS_Ready = GetLocalRegValue(Opt[1], Opt[2]);
		}
		else
		  cout << "Error:: CTCS:LocalGetReg requires site and register parameters" << endl; 		 		
                break;

        case 19:		// NewLog

                if (parm_cnt == 2) 
		{
                if (CTCSToInt(Opt[2], &logInterval))
                {
		    CTCS_Ready = WellsCTCSNewLog(&localLogId, Opt[1], logInterval);
                } else
                {
                    CTCS_Ready = FALSE;
                }
		}
		else
		  cout << "Error:: CTCS:NewLog requires a filename and interval" << endl; 		 		
                break;
        case 20:		// AddLogRegister

                if (parm_cnt == 1) 
		{
                CTCS_Ready = WellsCTCSLogAddRegister(localLogId, Opt[1]);
		}
		else
		  cout << "Error:: CTCS:LogAddRegister requires a register name" << endl; 		 		
                break;
        case 21:		// LogControl

                if (parm_cnt == 1) 
		{
                if (CTCSToInt(Opt[1], &logControl))
                {
		    CTCS_Ready = WellsCTCSLogControl(localLogId, logControl);
                } else
                {
                    CTCS_Ready = FALSE;
                }
		}
		else
		  cout << "Error:: CTCS:LogControl requires a key value parameter" << endl; 		 		
                break;
        case 22:		// LogEvent

                if (parm_cnt == 1) 
		{
		CTCS_Ready = WellsCTCSLogEvent(localLogId, Opt[1]);
		}
		else
		  cout << "Error:: CTCS:LogEvent requires an event name" << endl; 		 		
                break;

        case 23:               // AtStableValue

                if (parm_cnt == 2) 
		{
                Convert_Status = CTCSToFloat(Opt[3],&ExpectedTemp);
                CTCS_Ready = WellsCTCSAtStableValue(Opt[1], Opt[2], ExpectedTemp);
		}
		else
		  cout << "Error:: CTCS:AtStableValue requires three parameters, site, register, temp" << endl; 		 		  
                break; 
	case 24:                   // ReadTemp


                if (parm_cnt == 1) 
		{
                CTCS_Ready = GetLocalCTCSRead(Opt[1]);
		}
		else
		  cout << "Error:: CTCS:Read requires a site parameter" << endl; 		 		
                break;	
        case 25:                  // Reset

	        WellsCTCSStatusFlag = NOTSTARTED;
                break;
     		
        default:
	       cout << "Unrecognized CTCS Command " << endl; 
               break;
      }
    return CTCS_Ready;
    }
   else { return CTCS_Ready; };
} // CTCS::Execute */

//------------------------------------------------------------------------------
void CTCS::ProgramLoad( void )
{
 boolean     CTCS_Ready = FALSE;

  cout << "Checking for Orphan Process and Deleting" << endl;
  system("/u/TI_apps/enVision/WellsCTCS/cleanup.pl");
  cout << "Starting up CTCS processes" << endl;
  CTCS_Ready = WellsCTCSOpen(SETUP_FILENAME); 
} // CTCS::ProgramLoad */

//------------------------------------------------------------------------------
void CTCS::ProgramUnLoad( void )
{
 boolean     CTCS_Ready = FALSE;
    cout << "Stoping CTCS processes" << endl;
  CTCS_Ready = WellsCTCSClose();
 
} // CTCS::ProgramUnLoad */

//------------------------------------------------------------------------------
void CTCS::ProcessStart( void )
{
} // CTCS::ProcessStart */

//------------------------------------------------------------------------------
void CTCS::ProcessEnd( void )
{
} // CTCS::ProcessEnd */

//------------------------------------------------------------------------------
void CTCS::ResetRecover( void )
{
} // CTCS::ResetRecover */

//------------------------------------------------------------------------------
const char* CTCS::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CTCS::CompileDate */

