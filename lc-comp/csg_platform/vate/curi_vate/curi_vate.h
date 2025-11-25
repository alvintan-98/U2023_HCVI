/////////////////////////////////////////////////////////////////////////////
//                                                                         //
//    IMPORTANT!                                                           //
//    This header file is used exclusively in the "curi_vate" project!     //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////

#if !defined(CURI_VATE_H_INCLUDED)
#pragma once

#define	MAX_WAFER_NUMBER 25
#define _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.


/////////////////////////////////////////////////////////////////////////////
// curi_vate.h

class CVateRobots : public isg_interface
{
public:
	BOOL	m_bEndAutoTest;
	BOOL	m_bIsIntelligent;
	BOOL	m_bIsWafer;
	BOOL	m_bNeedLotEnd;
	BOOL	m_bIsAlarm;
	BOOL	m_bIsSystemGenerated;

	char	zsLOT[256];
	char	zsWafer[256];
	char	zsWaferID[256]; // cat with NumWafer

	robots_param*	m_pCuri_Robots;

	CVateRobots();
	~CVateRobots();
	inline BOOL endAutoTest(void)   { return m_bEndAutoTest; }
	inline BOOL endAutoTest(BOOL status) { m_bEndAutoTest = status; return m_bEndAutoTest; }

	virtual bool equipmentStatusChange(const std::string&, bool, bool, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool lotStart(std::string&, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool mapStart(std::string&, long&, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool mapEnd(const std::string&, const long, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool lotEnd(const std::string&, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool datalogUpdate(const long, const std::string&, const std::string&, bool);
	virtual bool subLotStart(std::string&, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool subLotEnd(const std::string&, const _TIMEVAL_&, const _TIMEVAL_&);
	virtual bool onAlarm(bool system_alarm,	bool critical_alarm, const std::string alarmReference,
				const std::string& alarmStr,	long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	virtual bool clearAlarm(const std::string& alarmReference);
	virtual bool onRobotCondition(const std::string& condition);
	virtual bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);

//	virtual bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
//	virtual bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	virtual bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

	BOOL invoke(PCSTR token, bool background = FALSE);
	BOOL invoke_site(PCSTR token, long site, bool background = FALSE);
	BOOL invoke_param(PCSTR token, PCSTR param, bool background = FALSE );
	BOOL invoke_param_site(PCSTR token, PCSTR param, long site, bool background = FALSE);

	BOOL set_val(PCSTR token, long value);
	BOOL set_val_site(PCSTR token, long value, long site);
	BOOL set_param(PCSTR token, PCSTR value);
	BOOL set_param_site(PCSTR token, PCSTR value, long site);

	const std::string & get_param(PCSTR token);
	const std::string & get_param_site(PCSTR token, long site);

private:
	void showRuntime( const _TIMEVAL_& runTime);
//	void show_time    (LPCSTR, const _TIMEVAL_&) const;
//	void show_duration(LPCSTR, const _TIMEVAL_&) const;
};

/////////////////////////////////////////////////////////////////////////////
#define CURI_VATE_H_INCLUDED
#endif // !defined(CURI_VATE_H_INCLUDED)
