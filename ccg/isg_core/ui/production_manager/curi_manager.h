#ifndef _CURI_MANAGER_HEADER_INCLUDED_


//#include <cmos_curi_platform.h>
//#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>
// #include "lock.h"
#include <iostream> // Debugging at the moment

#include "production_manager.h"
//class production_manager_interface;
class production_manager;

class curi_manager : public isg_interface {
private:
	production_manager_interface& m_pmi;
	production_manager& m_pmgr;
	bool m_threadExitOK;
	long m_errorHardBin;
	long m_errorSoftBin;
	long m_nextDevNum;
	long m_skipSoftBin;
	long m_skipHardBin;
	std::vector<production_manager_interface::sitesReady> m_srl;
	// std::map<long, production_manager_interface::sitesReady> m_srm; // put this in later.
	std::map<long, unsigned> m_srm; // put this in later.

	HANDLE m_autoTestMutex;
	bool   m_haveAutoTestMutex;

	HANDLE m_waitStartTest;
	bool   m_haveWaitStartTest;
	bool   m_needRelease;

	HANDLE& m_autoTestThreadHdl;


	cmos_PrecisionTimer m_badTimer;
	std::map<long, cmos_PrecisionTimer> m_dutTimers;


public:
	bool m_callEndLot;

	curi_manager(production_manager_interface& pmi, production_manager& pMgr, HANDLE& threadAutoTest) : m_pmi(pmi), m_pmgr(pMgr), m_autoTestThreadHdl(threadAutoTest) 
		{m_threadExitOK = false;  m_errorHardBin = 0; m_errorSoftBin = 0; 
	     m_skipSoftBin = 0; m_skipHardBin = 0; m_srl.clear(); m_nextDevNum = 1;
		 char buf[256]; sprintf(buf, "INTERNAL_CURI_AUTO_TEST_MUTEX_CTRL_%d", (unsigned int) time(NULL));
		 m_haveAutoTestMutex = ((m_autoTestMutex = CreateMutex(NULL, FALSE, buf)) != NULL);
		 m_needRelease = false;
		 sprintf(buf, "INTERNAL_CURI_WAIT_START_TEST_MUTEX_CTRL_%d", (unsigned int) time(NULL));
		 m_haveWaitStartTest = ((m_waitStartTest = CreateMutex(NULL, FALSE, buf)) != NULL);
		 m_callEndLot = false;
		}
		~curi_manager() { 
			if (m_haveAutoTestMutex) {CloseHandle(m_autoTestMutex); m_haveAutoTestMutex = false;}
			if (m_haveWaitStartTest) {CloseHandle(m_waitStartTest); m_haveWaitStartTest = false;}
		};

public:
	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);
	virtual bool onRobotCondition(const std::string& condition);

//	inline LockObject& curiLock(void) { return m_curiLock; }
	inline bool tie(const std::string& curiReference, const std::string& testerReference) {
		std::string tieRef("["); tieRef += curiReference; tieRef += std::string("] ["); 
		tieRef += testerReference; tieRef += std::string("]");
		return invoke("tie", tieRef, false);
	}

	inline long skipTestSoftBin(void) { return m_skipSoftBin; }
	inline long skipTestHardBin(void) { return m_skipHardBin; }


	bool rcStartTest(long site);
	bool rcEndTest(long site, long status, long sBin, long hBin, bool retest, const std::string &sBinID, const std::string &hBinID);

	inline void setErrorBins(long hBin, long sBin) { m_errorHardBin = hBin; m_errorSoftBin = sBin; }
	inline long errorHardBin(void) const { return m_errorHardBin; }
	inline long errorSoftBin(void) const { return m_errorSoftBin; }
	bool autoTestFunc(const std::string& dutFlow, std::string& status, long& statusCode);
	bool autoTestExitCondition(void) { return m_threadExitOK; }
	static unsigned __stdcall autoTest(void *curiPtr);

	inline void accessAutoTest(void) {WaitForSingleObject(m_autoTestMutex, INFINITE);}
	inline void releaseAutoTest(void) {ReleaseMutex(m_autoTestMutex);}

private:
	inline void startWaitSequence(void) { if (!m_needRelease) { WaitForSingleObject(m_autoTestMutex, INFINITE); m_needRelease = true;}}
	inline void doWaitSequence(void) { WaitForSingleObject(m_autoTestMutex, INFINITE); ReleaseMutex(m_autoTestMutex);}
	inline void endWaitSequence(void) { if (m_needRelease) {  m_needRelease = false; ReleaseMutex(m_autoTestMutex);}}

};

#define _CURI_MANAGER_HEADER_INCLUDED_
#endif // _CURI_MANAGER_HEADER_INCLUDED_
