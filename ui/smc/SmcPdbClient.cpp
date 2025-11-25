#include <errno.h>
#include <wx/dynarray.h>

#include "SmcPdbClient.h"
#include "SmcTesterConfig.h"
#include "SmcMainFrame.h"

#include <TestProg.hxx>

using namespace LTXC;
using namespace Cosmos;

using namespace std;

// Constructor implementation
SmcPdbClient::SmcPdbClient() : 
	pdbArea(Cosmos::CapArea::rootArea("utlrt.DCV.PDB"))
{
//cerr<<" Cap created: area = "<< pdbArea->getAreaName().c_str()<<endl;
//cerr<<" Help out:"<< pdbArea->help("*")<<endl;
}

// Destructor implementation
SmcPdbClient::~SmcPdbClient()
{
}

SmcPdbClient& SmcPdbClient::getInstance()
{
    static SmcPdbClient pInstance ;
	return pInstance;
}

void SmcPdbClient::loadPdb()
{
#ifdef DEBUG_SMC_PDB
	cerr << "SmcPdbClient::loadPdb()" << endl;
#endif //DEBUG_SMC_PDB
	wxArrayInt arrSlots;

	SmcTesterConfig::getInstance().getSlots(arrSlots);

	int slots = arrSlots.GetCount();

	Cosmos::ArrayOfInt loadSlots(slots+1);
	loadSlots[0] = -1;

	for(int i=0; i < slots; i++)
		loadSlots[i+1] = arrSlots[i];

	pdbArea->setIarray("SelectedSlots", 0, loadSlots);
	pdbArea->invoke("LoadPdb");

	for (int i = 0; true; i++) {
		bool bLoadDone=false;
		pdbArea->getB("LoadPdbDone", bLoadDone);
		if (bLoadDone) {
#ifdef DEBUG_SMC_PDB
			cerr << "PDB load done." << endl;
#endif //DEBUG_SMC_PDB
			break;
		} else {
#ifdef DEBUG_SMC_PDB
			cerr << "PDB loading..." << endl;
#endif //DEBUG_SMC_PDB
			usleep(500);
		}
	}
#ifdef DEBUG_SMC_PDB
	//printPdb();
#endif //DEBUG_SMC_PDB
}

void SmcPdbClient::savePdb()
{
#ifdef DEBUG_SMC_PDB
	cerr << "SmcPdbClient::savePdb()" << endl;
#endif //DEBUG_SMC_PDB

	try {
		pdbArea->invoke("SavePdb");

		for (int i = 0; true; i++) {
			bool bSaveDone=false;
			pdbArea->getB("SavePdbDone", bSaveDone);
			if (bSaveDone) {
#ifdef DEBUG_SMC_PDB
				cerr << "PDB save done." << endl;
#endif //DEBUG_SMC_PDB
				break;
			} else {
#ifdef DEBUG_SMC_PDB
				cerr << "PDB saving..." << endl;
#endif //DEBUG_SMC_PDB
				usleep(500);
			}
		}
	} catch (Cosmos::RuntimeError& err) {
		cerr << "PDB client Error:" << err.getErrorData().getDetail().c_str() << endl;
	} catch (...) {
		cerr << "Set/Get: Error: Unknown error detected" << endl;
	}
#ifdef DEBUG_SMC_PDB
	//printPdb();
#endif //DEBUG_SMC_PDB
}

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
bool SmcPdbClient::getTaskResultCollected(const string& strTask,
						int iSlot,
						time_t tTime,
						time_t& lastRun,
						string& strPassChnls,
						string& strFailChnls )
{
	SmcMainFrame * pMainFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);

	try
    {
		// To set the date/time for retrieving data on subsequent steps.
		pdbArea->setI("Time", tTime);
	
		// To set the task name for which the subsequent requests will be applied
		pdbArea->setS("TaskName", strTask);
	
		// an exception will be thrown by the PDB CAP
		// if strTask value is not a UDS TaskDesc internal name
		
		// To set the slot for which the subsequent requests will be applied
		// if not set default value (-1) will be used
		pdbArea->setI("SlotNum", iSlot);
	

		// an exception will be thrown by PDB CAP on the following calls if Task value is not set
	
		// To read results without timestamp
		pdbArea->invoke("ReadResults");

		// To get last run timestamp of strTask for iSlot
		pdbArea->getI("LastRunTime", (int&)lastRun);
	
		// To get pass channel numbers: 
		pdbArea->getS("PassChannels", strPassChnls);
	
		// To get fail channel numbers: 
        pdbArea->getS("FailChannels", strFailChnls);
	}
	catch (Cosmos::BaseException &err)
	{
		wxMessageBox(err.what(),"DCV.PDB CAP error:",wxOK | wxICON_ERROR,pMainFrame);
		// cerr << "DCV.PDB CAP error:" << endl;
		// cerr << err.what() << endl;
		::wxExit();
		return false;
	}
    catch (...)
    {
		wxMessageBox("Set/Get: Error: Unknown error detected","DCV.PDB CAP error:",wxOK | wxICON_ERROR,pMainFrame);
		// cerr << "DCV.PDB CAP error:" << endl;
		// cerr << "Set/Get: Error: Unknown error detected" << endl;
		::wxExit();
        return false;
    }
#ifdef DEBUG_SMC_PDB
	cerr << "getTaskResultCollected():" << endl;
	cerr << "	Slot: " << iSlot << endl;
	cerr << "	Task: " << strTask << endl;
	cerr << "	Time: " << tTime << endl;
	cerr << "		Last: " << lastRun << endl;
	cerr << "		Pass: " << strPassChnls << endl;
	cerr << "		Fail: " << strFailChnls << endl;
#endif //DEBUG_SMC_PDB
    return true;
}

#ifdef DEBUG_SMC_PDB
using namespace UDS;

void SmcPdbClient::printPdb(time_t time)
{
	int slot = 0;
	string strTask;
	string passChnls;
	string failChnls;
	string rdPassChnls;
	string rdFailChnls;
	time_t lastRun;

	wxArrayInt arrSlots;

	SmcTesterConfig::getInstance().getSlots(arrSlots);

	int slots = arrSlots.GetCount();

	SharedMemory::lock shmLock;

	int tasks = EV_CURTP->GetUDSGlobalTaskList()->GetNumberOfTaskDescs();
	for(int i=0; i < tasks; i++) {
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(i);
		if(!task){ 
			const char *taskTesterType = task->GetTesterType();
			if(SmcTesterConfig::getInstance().IsTesterTask(taskTesterType)){
				strTask = task->GetInternalName();
				for(int j=-1; j < slots; j++) {
					int slot = j==-1 ? -1 : arrSlots[j]; 
		
					getTaskResultCollected(strTask, slot, time, lastRun, rdPassChnls, rdFailChnls );
				}
			}
		}
	}
}
#endif //DEBUG_SMC_PDB

#ifdef SIMULATE_PDB_WRITE
using namespace UDS;

static int chSel = 3; 

#define THREAD_ERROR(x,y) ({std::cerr << (x) << "\n" << (y) << std::endl; exit(1);}) 

//Create a new thread. The new thread will run saveResilts the function.
void SmcPdbClient::createThread(void *(*start_routine)(void*), void* arg)
{
    char szError[1024];
	pthread_attr_t attr;
	int err = pthread_attr_init (&attr);
	if (err)
		THREAD_ERROR(("PersistentDb::createPthread(): pthread_attr_init:"), 
					strerror_r(errno, szError, 1024));

	err = pthread_attr_setdetachstate (&attr, PTHREAD_CREATE_JOINABLE);
	if (err)
		THREAD_ERROR(("PersistentDb::createPthread(): pthread_attr_setdetachstate:"), 
					 strerror_r(errno, szError, 1024));

	err = pthread_create (&SmcPdbClient::getInstance().m_wrThread, &attr, start_routine, arg);
	if (err)
		THREAD_ERROR(("PersistentDb::createPthread(): pthread_create:"), 
					 strerror_r(errno, szError, 1024));

	err = pthread_attr_destroy (&attr);
	if (err)
		THREAD_ERROR(("PersistentDb::createPthread(): pthread_attr_destroy:"), 
					 strerror_r(errno, szError, 1024));
}

//#define DEBUG_PDB_WRITE

void* SmcPdbClient::simulatePdbWr(void* arg)
{
#ifdef DEBUG_PDB_WRITE
	cerr << "--- Simulating PDB Write ---"<< endl;
#endif //DEBUG_PDB_WRITE
	string passChnls;
	string failChnls;
	int taskIndex = (int) arg;

	wxString taskIntName;
	wxString hwType;
	wxString attributes;
	{
		SharedMemory::lock shmLock;
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(taskIndex);
		taskIntName = task->GetInternalName();
		hwType = task->GetHardwareTypeStr();
		attributes = task->GetAttributes();
	}
	if(strcmp(attributes.c_str(), "Utility")==0) {
		passChnls="0";
		//failChnls="0";
		SmcPdbClient::getInstance().setTaskResult(taskIntName.c_str(), -1, passChnls, failChnls);
	}
	else
	{
#ifdef DEBUG_PDB_WRITE
		cerr << "taskIndex = "<<  taskIndex  << " InternalName: "<< taskIntName << endl;
#endif //DEBUG_PDB_WRITE
	
		wxArrayInt arrSlots;
		SmcTesterConfig::getInstance().getSlots(arrSlots);
	
	
		for (int i=0; i < arrSlots.GetCount(); i++) {
			SmcBoard* pSmcBoard=SmcTesterConfig::getInstance().getSlot(arrSlots[i]);
	
			if(!pSmcBoard->isInstrTask(hwType))
				continue;
	
			wxString strSlotPinGrp;
			wxArrayString arrSlotPins;
			wxString strSelPins;
			pSmcBoard->getSlotPins(strSlotPinGrp, arrSlotPins, strSelPins);
	
#ifdef DEBUG_PDB_WRITE
			cerr << "slot = "<<  arrSlots[i]  << " Instrument: "<< pSmcBoard->instrName() << endl;
#endif //DEBUG_PDB_WRITE
	
			int iChannels = arrSlotPins.GetCount();
#ifdef DEBUG_PDB_WRITE
			cerr << "iChannels = "<<  iChannels  << endl;
#endif //DEBUG_PDB_WRITE
			for (int  chnl=0; chnl < iChannels; chnl++) {
				char buf[16]={0};
				sprintf(buf,"%i",chnl);

				if (chnl%chSel)
				{
					failChnls = buf;
					passChnls.clear();
				}
				else
				{
					passChnls = buf;
					failChnls.clear();
				}
	
#ifdef DEBUG_PDB_WRITE
				cerr << "passChnls = "<<  passChnls << endl;
				cerr << "failChnls = "<<  failChnls << endl;
#endif //DEBUG_PDB_WRITE

				SmcPdbClient::getInstance().setTaskResult(taskIntName.c_str(), arrSlots[i], passChnls, failChnls);
			}
		}
	}
}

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
bool SmcPdbClient::setTaskResult(const string& strTask,
						int iSlot, 
						const string& strPassChnls,
						const string& strFailChnls
                      )
{
	SmcMainFrame * pMainFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
#ifdef DEBUG_PDB_WRITE
	cerr << ">>> setTaskResult():" << endl;
	cerr << " 		Task: " << strTask << endl;
	cerr << "		Slot: " << iSlot << endl;
	cerr << "		Pass: " << strPassChnls << endl;
	cerr << "		Fail: " << strFailChnls << endl;
#endif //DEBUG_PDB_WRITE

	try {
		// To get CAP area pointer
		CapArea::Pointer pdbArea = Cosmos::CapArea::rootArea("utlrt.DCV.PDB");

		// To set the executed task name for entring data on subsequent steps: 
		pdbArea->setS("TaskName", strTask);

		// an exception will be thrown by PDB CAP
		// if strTask value is not a TaskDesc internal name

		// To set slot number:
		pdbArea->setI("SlotNum", iSlot);

		// an exception will be thrown by PDB CAP
		// if no board is installed on iSlot (for iSlot >= 0) .

		// To set pass channel numbers:
		pdbArea->setS("PassChannels", strPassChnls);

		// To set fail channel numbers:
		pdbArea->setS("FailChannels", strFailChnls);

		// To write results
		pdbArea->invoke("WriteResults");

	} catch (Cosmos::BaseException &err) {
		wxMessageBox(err.what(),"DCV.PDB CAP error:",wxOK | wxICON_ERROR,pMainFrame);
		// cerr << "DCV.PDB CAP error:" << endl;
		// cerr << err.what() << endl;
		::wxExit();
		return false;
	}
	catch (...)
	{
		wxMessageBox("Set/Get: Error: Unknown error detected","DCV.PDB CAP error:",wxOK | wxICON_ERROR,pMainFrame);
		// cerr << "DCV.PDB CAP error:" << endl;
		// cerr << "Set/Get: Error: Unknown error detected" << endl;
		::wxExit();
		return false;
	}
	return true;
}
#endif //SIMULATE_PDB_WRITE

#ifdef SIMULATE_PDB_CHECK_CAL_EXPIRED

bool SmcPdbClient::checkCalExpired(const Cosmos::ArrayOfInt &slots)
{
	pdbArea->setIarray("SelectedSlots", 0, slots);
	pdbArea->invoke("CheckCalExpired");

    usleep(1000);

    bool bCalExpired = false;
    pdbArea->getB("CalExpiredStatus", bCalExpired);

    cerr << "Calibration expired status : " << (bCalExpired ? "FAILD" : "Pass")<< endl;
   
    return bCalExpired;
}

#endif //SIMULATE_PDB_CHECK_CAL_EXPIRED

