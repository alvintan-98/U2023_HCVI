#pragma once

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */

#include "cap/area/CapArea.h"

//#define SIMULATE_PDB_WRITE
#ifdef SIMULATE_PDB_WRITE
#include <pthread.h>
#include <errno.h>
#endif //SIMULATE_PDB_WRITE

//#define DEBUG_SMC_PDB

class SmcPdbClient 
{
public:

	static SmcPdbClient& getInstance();

	void loadPdb();

	void savePdb();

	// getTaskResultCollected() is an example which can be called from PDB CAP client to read data from PDB
	// input:
	// 		strTask   	- UDS task description internal name returned by UTL_UDSTaskDesc::GetInternalName()
	// 					  (e.g. "SDU_ck_TopLevel.SDU_Checker_Tasks.SDU_Register_Check")
	//
	// 		iSlot		- slot number for which the strTask has been executed.
	//                    If the iSlot is -1 it means that task is not slot related.
	//
	//		tTime		- time stamp (any result with time stamp >= 'tTime' will be returned)
	// 						if tTime is 0 it means anything collected since the database creation
	//
	// output:
	// 		lastRun   - last run timestamp	
	// 
	// 		strPassChnls - collected pass channel numbers (e.g "1,4,9,33-64") which timestamps >= tTime.
	// 
	// 		strFailChnls - collected fail channel numbers (e.g "2,3,5-8")  which timestamps >= tTime.
	// 
	//
	bool getTaskResultCollected(const std::string& strTask,
						int iSlot,
						time_t tTime,
						time_t& lastRun,
						std::string& strPassChnls,
						std::string& strFailChnls );

#ifdef DEBUG_SMC_PDB
	void printPdb(time_t time=0);
#endif //DEBUG_SMC_PDB

#ifdef SIMULATE_PDB_WRITE

	// setTaskResult() is an example which can be called from PDB CAP client to write data to PDB
	// input:
	// 		strTask   	- UDS task description internal name returned by UTL_UDSTaskDesc::GetInternalName()
	// 					  (e.g. "SDU_ck_TopLevel.SDU_Checker_Tasks.SDU_Register_Check")
	//
	// 		iSlot		- slot number for which the strTask has been executed.
	//                    If the iSlot is -1 it means that task is not slot related.
	//
	// 		tTime		- timestamp ( this is open question:
	// 					  		What timestamp is this?  For example, is it the beginning of the task,
	//					  		the end of the task, or the time the data was entered into the PDB? )	
	//
	// 		strPassChnls - pass channel numbers (e.g "1,4,9,33-64") of the iSlot.
	// 
	// 		strFailChnls - fail channel numbers (e.g "2,3,5-8") of the iSlot.
	// 
	bool setTaskResult(const std::string& strTask,
						int iSlot, 
						const std::string& strPassChnls,
						const std::string& strFailChnls
                      );
	static void* simulatePdbWr(void* arg);

	void createThread(void *(*start_routine)(void*), void* arg);

	// Write thread ID
   	pthread_t m_wrThread;

#endif //SIMULATE_PDB_WRITE

//#define SIMULATE_PDB_CHECK_CAL_EXPIRED
#ifdef SIMULATE_PDB_CHECK_CAL_EXPIRED
    bool checkCalExpired(const LTXC::Cosmos::ArrayOfInt &slots);
#endif //SIMULATE_PDB_CHECK_CAL_EXPIRED

private:
    LTXC::Cosmos::CapArea::Pointer pdbArea;

private:
	// Constructor
	SmcPdbClient();

	// Destructor
	virtual ~SmcPdbClient();

	// Copy constructor
	SmcPdbClient(const SmcPdbClient& src);
	// Assignment operator
	SmcPdbClient& operator=(const SmcPdbClient& src);
};


