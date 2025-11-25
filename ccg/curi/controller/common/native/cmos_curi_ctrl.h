#ifndef _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence

	
class invokeReturn {
private:
	InterfaceControlEvent m_evt;
	long m_tokenID;
	long m_site;
	std::string m_cmd;
	std::string m_cmdResponse;
	_TIMEVAL_ m_timeStamp;
	_TIMEVAL_ m_runTime;
	long m_referenceNumber;
	long m_referenceCounter;
	bool m_referenceBoolean;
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

	virtual ~invokeReturn() {}

	inline void setResponse(const std::string& res) { m_cmdResponse = res; }
	inline void setTokenID(long id) { m_tokenID = id; }
	inline void setSite(long s) { m_site = s; }
	inline void setTimeStamp(const _TIMEVAL_ &rt) { memcpy(&m_timeStamp, &rt, sizeof(_TIMEVAL_)); }
	inline void setRunTime(const _TIMEVAL_ &rt) { memcpy(&m_runTime, &rt, sizeof(_TIMEVAL_)); }
	inline void setEvent(InterfaceControlEvent evt) { m_evt = evt; }

	inline InterfaceControlEvent evt(void)          const { return m_evt; }
	inline long                  tokenID(void)      const { return m_tokenID; }
	inline long                  site(void)         const { return m_site; }
	inline const std::string&     cmd(void)          const { return m_cmd; }
	inline const std::string&    cmdResponse(void)  const { return m_cmdResponse; }
	inline const _TIMEVAL_ &     timeStamp(void)    const { return m_timeStamp; }
	inline const _TIMEVAL_ &     runTime(void)      const { return m_runTime; }

	inline long referenceNumber(void)    const { return m_referenceNumber;  }
	inline long referenceCounter(void)   const { return m_referenceCounter; }
	inline bool referenceBoolean(void)   const { return m_referenceBoolean; }
	inline long referenceNumber(long l)        { m_referenceNumber = l;  return m_referenceNumber;  }
	inline long referenceCounter(long l)       { m_referenceCounter = l; return m_referenceCounter; }
	inline bool referenceBoolean(bool b)       { m_referenceBoolean = b; return m_referenceBoolean; }
};
	
typedef std::vector<invokeReturn> commandSequence;


class CMOS_CURI_token { // Simple tokening system to allow early return for functions that operate in the background
private:
	long m_tokenID;
	long m_site;
	InterfaceEvents m_evts;
public:
	CMOS_CURI_token() { m_tokenID = -1; m_site = -1; }
	CMOS_CURI_token(long tok) { m_tokenID = tok; }
	CMOS_CURI_token(long tok, InterfaceControlEvent evt) { m_tokenID = tok; m_evts.push_back(evt); }
	CMOS_CURI_token(long tok, long site, InterfaceControlEvent evt) { m_tokenID = tok; m_site = site; m_evts.push_back(evt); }
	virtual ~CMOS_CURI_token() { m_evts.clear(); }
};

#define _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_CTRL_HEADER_INCLUDED_ // Picket fence
