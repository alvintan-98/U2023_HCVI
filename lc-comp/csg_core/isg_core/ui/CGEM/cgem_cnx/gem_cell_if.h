// gem_cell_IF.h: interface for the cgem classes.
//
//////////////////////////////////////////////////////////////////////

#ifndef __GEM_CELL_IF_HEADER_INCLUDED__

#include <HostAPI.h>
#include "cgem_cell_config.h"

class gem_cell_IF;

class cnx_signalBack {
public:
//	cnx_signalBack(void) {};
//	~cnx_signalBack(void) {};

public:
	virtual bool OnAddToLog(const std::string &logText)       { return false; }
	virtual bool OnUpdateInfo(void)                           { return false; }
	virtual bool OnUpdatePPList(void)                         { return false; }
	virtual bool OnNotifyProductUpdate(bool success)          { return false; }
	virtual bool NotifyEquipConstantInfo(void)                { return false; }
	virtual bool EventReportUpdate(const std::string& evt, const StrPairVector& reportData) { return false; }
};



class gem_cellConn : public fah::HDrv {
private:
	gem_cell_IF &cgem_cell;

	cnx_signalBack *m_cnx_signal;

	bool m_commState;
	bool m_first;
	std::string m_terminalText;
	std::string m_ErrorText;

	unsigned char m_terminalTextID;

	uInt2uIntVec		m_ReportLists;
	uInt2uInt           m_activeReportLists;

	static int          m_internalID;
	simpleMutex			m_processEvent;

	// Use this function to tell cnx_connected function of status change.
	// Just putting into bool now.
	bool sms_status(const fah::eSMStat& testStatus);
	void onCommState(bool bIsConnected) throw (fah::FAHErr);
	void onError(const std::string & sErrorMsg) {} // Will add to error log later

	bool onSECSMsg(fah::ASMsg& msgRecv, fah::ASMsg& msgSend) throw (fah::FAHErr);

	static void doThreadPurgeAndRptSetup(PVOID pvParam);
	static void doThreadProcessEvent(PVOID);
	bool doProcessEvent(unsigned int ceID, CDataItem *di, bool isAnnotated);

	bool doUpdateReportEvents(void);
	bool doUpdateReport(unsigned int ceID, CDataItem *di, bool isAnnotated);



public:
	gem_cellConn(gem_cell_IF& thisCell, cnx_signalBack *sb, const uInt2uIntVec& reportLists, const fah::HostCfgItem* hCfg, const fah::HDrv::RepStat &rep);
	~gem_cellConn();

	inline bool isConnected(void) const { return m_commState; }

	bool updateReportEvents(const uInt2uIntVec& reportLists) { return false; } // add later

	bool updateStateInfo(void);
	bool updateProcessStateInfo(void);
	bool updateControlStateInfo(void);
	bool updatePPExecNameInfo(void);
	bool updateGemEquipmentMonitorVariables(void);


	bool remoteCommand(const std::string &cmd, const StrVector& cmdOptions = StrVector());
	bool selectHandler(const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites);
	bool DownloadPP(const std::string & PPID, const std::string & pBody);
	bool cmdPPSelect(const std::string & product);
	bool setLotInfo(const std::string & lID, const std::string & wID);
	bool setEquipmentConstant(const std::string & eF, const std::string & eV);
	bool requestProductList(StrVector& productList);


};



class gem_cell_IF : public c_cell_config {
private:
	fah::HostCfgItem   *m_hCfg;
	fah::HDrv::RepStat  m_ReportStatus;
	gem_cellConn	   *m_Equipment;


private:
	void        common_init(void);

public:
    gem_cell_IF(void);

    virtual ~gem_cell_IF();

	// Class Functions
	static bool AddToLog(const std::string & logStr);

	bool        makeConnection(cnx_signalBack *sb);
	bool        breakConnection(void);



public:

	// The following are all redirect functions pointing to m_Equipment
	inline bool isActive(void) { return (m_Equipment == NULL ? false : true); }
	inline bool isConnected(void) { return (m_Equipment == NULL ? false : m_Equipment->isConnected()); }

	inline bool DownloadPP(const std::string & PPID, const std::string & pBody) {return (m_Equipment == NULL ? false : m_Equipment->DownloadPP(PPID, pBody)); }
	inline bool cmdPPSelect(const std::string & product)  {return (m_Equipment == NULL ? false : m_Equipment->cmdPPSelect(product)); }

	inline bool start(void)     { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("START")));      }
	inline bool pause(void)     { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("PAUSE")));      }
	inline bool resume(void)    { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("RESUME")));     }
	inline bool stop(void)      { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("STOP")));       }
	inline bool StartExec(void) { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("START-EXEC"))); }
	inline bool stopExec(void)  { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string("STOP-EXEC")));  } // CGEM is sending wrong sequence on ASL

	inline bool selectHandler(const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites) {
		return (m_Equipment == NULL ? false : m_Equipment->selectHandler(handlerName, numSites, equipSetsLot, activeSites));
	}


	inline bool remote(bool ctrl) { return (m_Equipment == NULL ? false : m_Equipment->remoteCommand(std::string((ctrl ? "REMOTE" : "LOCAL")))); }
 // REMOTE command is not updating the control state, so getting states for the moment, looks like remote hanging CGEM
//		{
//			if (m_Equipment == NULL) return false;
//		bool bRet = m_Equipment->remoteCommand(std::string((ctrl ? "REMOTE" : "LOCAL")));
//		if (bRet) bRet = m_Equipment->updateStateInfo();
//		return bRet;
//		}

	inline bool setLotInfo(const std::string & lID, const std::string & wID) {return (m_Equipment == NULL ? false : m_Equipment->setLotInfo(lID, wID)); }


	inline bool setEquipmentConstant(const std::string & eF, const std::string & eV)  {return (m_Equipment == NULL ? false : m_Equipment->setEquipmentConstant(eF, eV)); }
	inline bool requestProductList(StrVector& productList)  {return (m_Equipment == NULL ? false : m_Equipment->requestProductList(productList)); }
	bool set_report_data(const std::string &  CEID_report, const StrVector & reportData, bool normalReport) { return false; }
};

#define __GEM_CELL_IF_HEADER_INCLUDED__
#endif // __GEM_CELL_IF_HEADER_INCLUDED__