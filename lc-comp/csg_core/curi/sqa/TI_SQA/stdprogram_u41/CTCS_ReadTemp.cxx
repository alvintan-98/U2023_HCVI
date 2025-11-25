/***********************************************************************
                        SCCS    INFO

        MODULE          : CTCS_ReadTemp.cxx
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 10:57:34
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS_ReadTemp.cxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS_ReadTemp.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/18/12    First releae of CTCS_ReadTemp        ***/
/***                                                                 ***/
/***********************************************************************/



//******************************************************************************
//
//  Module : CTCS_ReadTemp.cxx
//  Purpose: Source file for CTCS_ReadTemp   
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CTCS_ReadTemp.hxx"
#include "CTCS_ReadTemp.mid"

#include "WellsCTCS_Client.h"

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
/*         */
/*                               Internal Functions/Procedures                                  */
/*         */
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
/*         */
/*        WellsCTCS_IF: Interface Functions/Procedures                          */
/*         */
/*        The functions defined in this section are callable from        */
/*        the stdprogram routines (or from itp routines). Each one      */
/*        is also defined in the WellsCTCS_IF.h header file.              */
/*         */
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
                                                // cout << "Read: " << dataString << endl;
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
        if (WellsCTCSStatusFlag != STARTED)
         { 
           OpenPipes();
           WellsCTCSStatusFlag = STARTED;
         }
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
        // cout << "Send: " << cmdStr.str().c_str() << endl;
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
                        cout << "Got Back: retStatus = true" << endl;
                        WellsCTCSProcessStringData(locFuncId);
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
 //       std::string cName = "/tmp/CTCS_config.txt";
//        strcpy(fName, cName);
        functionId = 10;

        if (WellsCTCSStatusFlag == NOTSTARTED)
        {
                if (! WellsCTCSStartExternalProgram())
                {
                        cout << "WellsCTCS_Client: Failed to start external server program." << endl;
                        return intRetStatus;
                }

                //dataString << functionId << ";1;" << "/tmp/CTCS_config.txt" << ";";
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
        OpenPipes();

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
        ClosePipes();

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
//        OpenPipes();

//        if (WellsCTCSNotStarted("WellsCTCSGetPIDParams"))
//                return intRetStatus;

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
//        ClosePipes();

        return intRetStatus;
} /* WellsCTCSGetPIDParams */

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
        OpenPipes();

//        if (WellsCTCSNotStarted("WellsCTCSRead"))
//                return intRetStatus;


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
        ClosePipes();

        return intRetStatus;
} /* WellsCTCSRead */


//------------------------------------------------------------------------------
boolean CTCS_ReadTemp::Execute( void )
{
CTCSFLOATVEC  Current_Temp;
CTCSFLOATVEC  Min_Temp;
CTCSFLOATVEC  Max_Temp;

std::string   strSite;
bool          CTCS_Ready;

	Count = 0;
	strSite = Site;
	CTCS_Ready = WellsCTCSRead(strSite, &Count, Current_Temp, Min_Temp, Max_Temp);
        CurrentTemp.SetNumPoints(Count);
	MinTemp.SetNumPoints(Count);
	MaxTemp.SetNumPoints(Count);
        for(int ii = 0; ii < Count ; ii++ ){
            CurrentTemp.SetFloatValue(Current_Temp[ii], ii );
	    MinTemp.SetFloatValue(Min_Temp[ii], ii );
	    MaxTemp.SetFloatValue(Max_Temp[ii], ii );
	 }
	
   return CTCS_Ready;
} // CTCS_ReadTemp::Execute */

//------------------------------------------------------------------------------
void CTCS_ReadTemp::StartUp( void )
{
} // CTCS_ReadTemp::StartUp */

//------------------------------------------------------------------------------
boolean CTCS_ReadTemp::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // CTCS_ReadTemp::ParamCheck */

//------------------------------------------------------------------------------
void CTCS_ReadTemp::Reset( void )
{
} // CTCS_ReadTemp::Reset */

//------------------------------------------------------------------------------
const char* CTCS_ReadTemp::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CTCS_ReadTemp::CompileDate */

