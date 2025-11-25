//******************************************************************************
//
//  Module : curiMethod.cxx
//  Purpose: Source file for curiMethod
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "curiMethod.hxx"
#include "curiMethod.mid"
#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>

#define _USE_MY_TRIGGER_FUNCTIONS_

class testInterface : public isg_interface {
private:
	bool m_endAutoTest;
	bool m_loopCounter;
	uint32_t m_cnt;
        uint32_t m_testerSites;
        ProgramControl *m_programCtrl;
public:
    testInterface() { m_endAutoTest = false; m_loopCounter = false; m_cnt = 0; m_testerSites = 1; m_programCtrl = NULL; }
	~testInterface() {};

    bool setProgramControl(ProgramControl *p) { return ((m_programCtrl = p) == NULL ? false : true); }
    void clearProgramControl(void) { m_programCtrl = NULL; }

    CURI_ULONG testerSites(void) { return m_testerSites; }
    CURI_ULONG testerSites(CURI_ULONG ul) { 
	m_testerSites = ul-1; 
	setNumTesterSites(m_testerSites); 
	return m_testerSites;
    }
	CURI_ULONG loopCount(CURI_ULONG ul) { m_cnt = ul; m_loopCounter = true; return m_cnt;}
	inline bool endAutoTest(void)   { if (m_loopCounter) {
			if (!m_cnt)	m_endAutoTest = true;
			else m_cnt--;
		}return m_endAutoTest;}
	inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;}

#ifdef _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
public:
	void showRuntime( const _TIMEVAL_& runTime)
	{
		int hrs = runTime.tv_sec / 3600;
		int mins = ((runTime.tv_sec % 3600) / 60);
		int secs = runTime.tv_sec %60;

		int msec = runTime.tv_usec / 1000;

		int usec = runTime.tv_usec % 1000;

		cout << "\t\tRan For : ";
		if (hrs) cout << hrs << " hours ";
		if (mins) cout << mins << " minutes ";
		if (secs) cout << secs << " seconds ";
		if (msec) cout << msec << " ms ";
		if (usec) cout << usec << " us ";
		cout << endl;
	}


	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		return true;
	}


	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
                if (NULL != m_programCtrl) {
                    m_programCtrl->clearStatus();
                     const char *sysLotName = NULL;
                    if (get("Equipment Sets Lot ID").compare("true") != 0) {
                        // Get the lot ID from the tester and pass back to
                        // CURI.
                        sysLotName = m_programCtrl->getLotInformation(EVX_LotLotID);
                        if (sysLotName != NULL) lotID = sysLotName;
                        else lotID = "(None)";
                    }
                    else sysLotName = lotID.c_str();
                    if (m_programCtrl->setStartOfLot(sysLotName) != EVXA::OK) {
                    fprintf(stderr, "Error CURI setStartOfLot: %s\n", m_programCtrl->getStatusBuffer());
                    m_programCtrl->clearStatus();
                  }
                }

		return true;
	}

	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
                if (NULL != m_programCtrl) {
                    m_programCtrl->clearStatus();
                     const char *sysSubLotName = NULL;
                    if (get("Equipment Sets SubLot ID").compare("true") != 0) {
                        // Get the sublot ID from the tester and pass back to
                        // CURI.
                        sysSubLotName = m_programCtrl->getLotInformation(EVX_LotSublotID);
                        if (sysSubLotName != NULL) subLotID = sysSubLotName;
                        else subLotID = "(None)";
                    }
                    else sysSubLotName = subLotID.c_str();
                    if (sysSubLotName != NULL) {
                        if (m_programCtrl->setLotInformation(EVX_LotSublotID, sysSubLotName) != EVXA::OK) {
                            fprintf(stderr, "Error CURI subLotStart: %s\n", m_programCtrl->getStatusBuffer());
                            m_programCtrl->clearStatus();
                       }
                    }
                }
		return true;
	}

	virtual bool mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];

                if (NULL != m_programCtrl) {
                    m_programCtrl->clearStatus();
                     const char *sysMapName = NULL;
                    if (get("Equipment Sets Map ID").compare("true") != 0) {
                        // Get the map ID from the tester and pass back to
                        // CURI.
                        sysMapName = m_programCtrl->getLotInformation(EVX_LotWaferID);
                        if (sysMapName != NULL) mapID = sysMapName;
                        else mapID = "(None)";
                    }
                    else sysMapName = mapID.c_str();
                    if (m_programCtrl->setStartOfWafer(sysMapName) != EVXA::OK) {
                    fprintf(stderr, "Error CURI mapStart: %s\n", m_programCtrl->getStatusBuffer());
                    m_programCtrl->clearStatus();
                  }
                }

		return true;
	}

	virtual bool mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

                if (NULL != m_programCtrl) {
                    m_programCtrl->clearStatus();
                    if (m_programCtrl->setEndOfWafer() != EVXA::OK) {
                    fprintf(stderr, "Error CURI mapEnd: %s\n", m_programCtrl->getStatusBuffer());
                    m_programCtrl->clearStatus();
                  }
                }

		return true;
	}

	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
		return true;
	}

	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

		if (isMappingEquipment()) m_endAutoTest = true;


                if (NULL != m_programCtrl) {
                    m_programCtrl->clearStatus();
                    if (m_programCtrl->setEndOfLot() != EVXA::OK) {
                    fprintf(stderr, "Error CURI setEndOfLot: %s\n", m_programCtrl->getStatusBuffer());
                    m_programCtrl->clearStatus();
                  }
                }

		return true;
	}

	virtual bool datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken) {
		if (site < 0) cout << "Global data : ";
		else		  cout << "Site " << site << " data : ";
		cout << endl;

		cout << "\t\tToken : " << token << endl;
		cout << "\t\tValue : " << value;

		if (newToken) cout << " : New Token";

		cout << endl;
		return true;
	}

	virtual bool onAlarm(   bool system_alarm, bool critical_alarm,
							const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID,
							std::string& alarmReply, const _TIMEVAL_ &alarmTime)
	{
		std::cout << (system_alarm ? "System Alarm: " : "Equipment Alarm: ") << (critical_alarm ? "[Critical] " : "");
		std::cout << "Reference: [" << alarmReference << "] " << "Alarm: [" << alarmStr << "]:" << alarmID << " ";

		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&alarmTime.tv_sec));

		std::cout << "At: [" << tBuf << "]" << std::endl;

		// Let's put the time and alarm token into the reply. The reply is passed to the equipment onAlarm() function.

		alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");
		return true;
	}

	virtual bool clearAlarm(const std::string& alarmReference)
	{
		std::cout << "Clearing Alarm: [" << alarmReference << "]" << std::endl;
		return true;
	}

#endif // _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
};

testInterface curiIF;

void readyToTest (ProgramControl *program)
{
    curiIF.setProgramControl(program);
    const i2iMap& sa = curiIF.getSitesReady();
    if (sa.size() > 0) {

        // std::cout << "Sites Ready: " << sa.size() << std::endl;
        curiIF.testingSites(sa);
        i2iMap::const_iterator sa_iter;
        int sites[curiIF.testerSites()+1];
        memset(sites, 0, sizeof(sites));
	// std::cout << "Testing sites: ";
        for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
	    sites[sa_iter->second+1] = 1;
	    // std::cout << sa_iter->second+1 << " ";
        }
	// std::cout << std::endl;
        if (curiIF.isMappingEquipment()) {
            int xCoOrd[curiIF.testerSites()+1];
            int yCoOrd[curiIF.testerSites()+1];
            memset(xCoOrd, 0, sizeof(xCoOrd));
            memset(yCoOrd, 0, sizeof(yCoOrd));
            const mapInfoArray& mapData = curiIF.getMapCoOrdinates(sa);
            for (size_t mIdx = 0; mIdx < mapData.size(); mIdx++) {
                mapInfo curMap;
                if (getVecElement(mapData, mIdx, curMap)) {
			xCoOrd[curMap.siteNumber+1] = curMap.x;
			yCoOrd[curMap.siteNumber+1] = curMap.y;
		}
            }
            program->clearStatus();
	    if(program->setWaferCoords(curiIF.testerSites()+1, sites, xCoOrd, yCoOrd) != EVXA::OK) {
		fprintf(stderr, "Error CURI setWaferCoords: %s\n", program->getStatusBuffer());
		program->clearStatus();
	    }      

        } else { // Handler mode
	    program->clearStatus();
            if (program->setSelectedSites(curiIF.testerSites()+1, sites) != EVXA::OK) {
	        fprintf(stderr, "ERROR: %s\n", program->getStatusBuffer());
	        program->clearStatus();
	    }
        }
      if(program->start(EVXA::NO_WAIT) != EVXA::OK) {
	fprintf(stderr, "Error CURI readyToTest start: %s\n", program->getStatusBuffer());
	program->clearStatus();
      }
    }
    curiIF.clearProgramControl();

}	

//------------------------------------------------------------------------------
void curiMethod::ExtIntfInit( ProgramControl *program, const int head )
{
    // create timer for 1ms periodic

    int32_t time_sec = 0;
    int32_t time_nsec = 1000000;
    // long time_nsec = 0;
    curiStartTime = ev_GetTime();
    CreateTimer(TIMER_1, 1, time_sec, time_nsec, TRUE);

    curiIF.testerSites(program->getNumberOfLoadedSites());
    curiIF.invoke("start");

} // curiMethod::ExtIntfInit */

//------------------------------------------------------------------------------
void curiMethod::ExtIntfInput( ProgramControl *program, int head, int hwid, int event )
{
} // curiMethod::ExtIntfInput */

//------------------------------------------------------------------------------
void curiMethod::ExtIntfExit( ProgramControl *program, boolean last )
{
} // curiMethod::ExtIntfExit */

//------------------------------------------------------------------------------
void curiMethod::StartTest( ProgramControl *program, const char *text_msg )
{

} // curiMethod::StartTest */

//------------------------------------------------------------------------------
void curiMethod::EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[])
{
    program;
    pass;

    //        std::cout << "End Test : " << array_size << std::endl;
    for (int idx = 1; idx < array_size; idx++) {
	//	std::cout << "    Site[" << idx-1 << "] : " << site[idx] << std::endl;
	//std::cout << "    Pass   : " << pass[idx] << std::endl;
	//std::cout << "    Serial : " << serial[idx] << std::endl;
	//std::cout << "    swbin  : " << swbin[idx] << std::endl;
	//std::cout << "    hwbin  : " << hwbin[idx] << std::endl;
    	curiIF.setEndTest(idx-1, (pass[idx] == TRUE ? TEST_PASS : TEST_FAIL), swbin[idx], hwbin[idx], false, "", "");
    }
    //    InTest = FALSE;
    // std::cout << " ---" << std::endl;

} // curiMethod::EndOfTest */

//------------------------------------------------------------------------------
void curiMethod::ExtIntfTimerExpire( ProgramControl *program, const int timerId )
{
    double endTime = ev_GetTime();
    if (curiIF.getSitesTesting().size() > 0)
    	return;

    if (timerId == TIMER_1) {
	readyToTest (program);
    }
	
} // curiMethod::ExtIntfTimerExpire */

//------------------------------------------------------------------------------
const char* curiMethod::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // curiMethod::CompileDate */

//------------------------------------------------------------------------------
void curiMethod::init_local_member_data( void )
{
      // This is to be implemented for local member data.
} // curiMethod::init_local_member_data */

//------------------------------------------------------------------------------
void curiMethod::free_local_member_data( void )
{
      // This is to be implemented for local member data.
} // curiMethod::free_local_member_data */

