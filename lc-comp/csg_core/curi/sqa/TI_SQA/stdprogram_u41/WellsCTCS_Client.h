
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : WellsCTCS_Client.h                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 11:16:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.WellsCTCS_Client.h
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  WellsCTCS_Client.h               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/21/12    First releae of Wells-CTCS_Client    ***/
/***                                                                 ***/
/***********************************************************************/

/*********************************************************************/
/*********************************************************************/
/***                                                               ***/
/***    Wells-CTI WellsCTCS_Client package                         ***/
/***                                                               ***/
/***    Copyright Wells-CTI                                        ***/
/***                                                               ***/
/***    FILE: WellsCTCS_Client.h                                   ***/
/***                                                               ***/
/***    Revision History:                                          ***/
/***      1.1    03/29/12  Initial Implementation                  ***/
/***                                                               ***/
/*********************************************************************/
/*********************************************************************/

#ifndef _WELLSCTCS_CLIENT_H
#define _WELLSCTCS_CLIENT_H

#include <string>
#include <vector>

typedef std::vector<std::string> CTCSSTRVEC;
typedef std::vector<float> CTCSFLOATVEC;

/*********************************************************/
/*********************************************************/
/*                                                       */
/*          General function prototypes.                 */
/*                                                       */
/*********************************************************/
/*********************************************************/

bool WellsCTCSOpen(std::string fName);
bool WellsCTCSClose(void);
bool WellsCTCSGetNumSites(int *numSites);

bool WellsCTCSRun(std::string cmdStr);
bool WellsCTCSRunScript(std::string scriptName);

/*********************************************************/
/*********************************************************/
/*                                                       */
/*        thermal control function prototypes.           */
/*                                                       */
/*********************************************************/
/*********************************************************/

bool WellsCTCSOn(std::string siteName);
bool WellsCTCSOff(std::string siteName);
bool WellsCTCSPurge(std::string siteName, float duration);

/*********************************************************/
/*********************************************************/
/*                                                       */
/*      register control function prototypes.            */
/*                                                       */
/*********************************************************/
/*********************************************************/

bool WellsCTCSSetReg(std::string siteName, std::string regName, float value);
bool WellsCTCSGetReg(std::string siteName, std::string regName, int *valueCount, CTCSFLOATVEC& value);
bool WellsCTCSSetPIDParams(std::string siteName, float PB_Param, float TI_Param, float TD_Param);
bool WellsCTCSGetPIDParams(std::string siteName, int *valueCount, CTCSFLOATVEC& PB_Param, CTCSFLOATVEC& TI_Param, CTCSFLOATVEC& TD_Param);

bool WellsCTCSRunAutoTune(std::string siteName);

/*********************************************************/
/*********************************************************/
/*                                                       */
/*       bools for working with stable temps/values  */
/*                                                       */
/*********************************************************/
/*********************************************************/

// The following four functions are not used with CTCS.
//bool WellsCTCSWaitForStableTemp(std::string regName, int timeOut, bool *ready);
//bool WellsCTCSAtStableTemp(std::string siteName, bool *ready);
//bool WellsCTCSSetReadyWindow(int readyTime, float readyTemp);
//bool WellsCTCSGetReadyWindow(int *readyTime, float *readyTemp);

bool WellsCTCSWaitForStableValue(std::string siteName, std::string regName, float activeTemp, float timeOut);
bool WellsCTCSAtStableValue(std::string siteName, std::string regName, float activeTemp);

bool WellsCTCSRead(std::string siteName, int *valueCount, CTCSFLOATVEC& currentTemp, CTCSFLOATVEC& minTemp, CTCSFLOATVEC& maxTemp);
bool WellsCTCSResetRange(std::string siteName);

bool WellsCTCSHoldTempRead(std::string siteName);
bool WellsCTCSResumeTempRead(std::string siteName);

/*********************************************************/
/*********************************************************/
/*                                                       */
/*       bools for working with alarm conditions     */
/*                                                       */
/*********************************************************/
/*********************************************************/
bool WellsCTCSCheckStatus(bool *status);
bool WellsCTCSSetErrorStatusFlag(void);
bool WellsCTCSClearErrorStatusFlag(void);

/*********************************************************/
/*********************************************************/
/*                                                       */
/*           bools for working with log files        */
/*                                                       */
/*********************************************************/
/*********************************************************/
bool WellsCTCSNewLog(int *logId, std::string fileName, int interval);
bool WellsCTCSLogAddRegister(const int logId, std::string regName);
bool WellsCTCSLogControl(const int logId, const int mode);
bool WellsCTCSLogEvent(const int logId, std::string eventStr);


#endif // _WELLSCTCS_CLIENT_H
