#ifndef _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence

	
class invokeReturn {
private:
	InterfaceControlEvent m_evt;
	int32_t m_tokenID;
	int32_t m_site;
	std::string m_cmd;
	std::string m_cmdResponse;
	_TIMEVAL_ m_timeStamp;
	_TIMEVAL_ m_runTime;
	int32_t m_referenceNumber;
	int32_t m_referenceCounter;
	bool m_referenceBoolean;
	std::vector <CURI_LONG> m_refLongs;
	std::vector <std::string> m_refStrs;
public:
	invokeReturn() {
		m_evt = NOT_SUPPORTED;
		m_tokenID = -1;
		m_cmd = "";
		m_cmdResponse = "";
		m_site = -1;
		memset(&m_timeStamp, 0, sizeof(_TIMEVAL_));
		memset(&m_runTime, 0, sizeof(_TIMEVAL_));
	}

	invokeReturn(const std::string& cmd) {
		m_evt = NOT_SUPPORTED;
		m_tokenID = -1;
		m_cmd = cmd;
		m_cmdResponse = "";
		m_site = -1;
		memset(&m_timeStamp, 0, sizeof(_TIMEVAL_));
		memset(&m_runTime, 0, sizeof(_TIMEVAL_));
	}

	virtual ~invokeReturn() {
	    if (m_refLongs.size() > 0) m_refLongs.clear();
	    if (m_refStrs.size() > 0) m_refStrs.clear();
	}

	inline void setResponse(const std::string& res) { m_cmdResponse = res; }
	inline void setTokenID(CURI_LONG id) { m_tokenID = id; }
	inline void setSite(CURI_LONG s) { m_site = s; }
	inline void setTimeStamp(const _TIMEVAL_ &rt) { memcpy(&m_timeStamp, &rt, sizeof(_TIMEVAL_)); }
	inline void setRunTime(const _TIMEVAL_ &rt) { memcpy(&m_runTime, &rt, sizeof(_TIMEVAL_)); }
	inline void setEvent(InterfaceControlEvent evt) { m_evt = evt; }

	inline InterfaceControlEvent evt(void)          const { return m_evt; }
	inline CURI_LONG             tokenID(void)      const { return m_tokenID; }
	inline CURI_LONG             site(void)         const { return m_site; }
	inline const std::string&     cmd(void)          const { return m_cmd; }
	inline const std::string&    cmdResponse(void)  const { return m_cmdResponse; }
	inline const _TIMEVAL_ &     timeStamp(void)    const { return m_timeStamp; }
	inline const _TIMEVAL_ &     runTime(void)      const { return m_runTime; }

	inline CURI_LONG referenceNumber(void)    const { return m_referenceNumber;  }
	inline CURI_LONG referenceCounter(void)   const { return m_referenceCounter; }
	inline bool referenceBoolean(void)   const { return m_referenceBoolean; }
	inline CURI_LONG referenceNumber(CURI_LONG l)        { m_referenceNumber = l;  return m_referenceNumber;  }
	inline CURI_LONG referenceCounter(CURI_LONG l)       { m_referenceCounter = l; return m_referenceCounter; }
	inline bool referenceBoolean(bool b)       { m_referenceBoolean = b; return m_referenceBoolean; }

	inline const std::string&     cmd(const std::string& cmd)          { m_cmd = cmd; return m_cmd; }

	void clearAll(void) {
		m_evt = NOT_SUPPORTED;
		m_tokenID = -1;
		m_cmd = "";
		m_cmdResponse = "";
		m_site = -1;
		memset(&m_timeStamp, 0, sizeof(_TIMEVAL_));
		memset(&m_runTime, 0, sizeof(_TIMEVAL_));
	        if (m_refLongs.size() > 0) m_refLongs.clear();
	        if (m_refStrs.size() > 0) m_refStrs.clear();
	}
	inline std::vector<CURI_LONG>& referenceLongVec(void)  { return m_refLongs; }
	inline std::vector<std::string>& referenceStrVec(void)  { return m_refStrs; }

};
	
typedef std::vector<invokeReturn> commandSequence;


class CMOS_CURI_token { // Simple tokening system to allow early return for functions that operate in the background
private:
	int32_t m_tokenID;
	int32_t m_site;
	InterfaceEvents m_evts;
public:
	CMOS_CURI_token() { m_tokenID = -1; m_site = -1; }
	CMOS_CURI_token(CURI_LONG tok) { m_tokenID = tok; }
	CMOS_CURI_token(CURI_LONG tok, InterfaceControlEvent evt) { m_tokenID = tok; m_evts.push_back(evt); }
	CMOS_CURI_token(CURI_LONG tok, CURI_LONG site, InterfaceControlEvent evt) { m_tokenID = tok; m_site = site; m_evts.push_back(evt); }
	virtual ~CMOS_CURI_token() { m_evts.clear(); }
};

#define _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence
