#ifndef _FAPROC_USER_API_HEADER_INCLUDED_


class CuserApi {
public:
	virtual ~CuserApi() {}
	virtual bool load(const std::string& whichProgram, bool wait, bool display) { return false; }
	virtual bool getProgramPath(std::string& whichProgram) { return false; }
	virtual bool getStartTime(std::string& startTime) { return false; }
	virtual bool getDisplay(std::string& display) { return false; }
	virtual bool getNicLtxHome(std::string& nic) { return false; }
	virtual bool startMonitor(bool stateMonitor = true, bool evxioMonitor = true, bool stdinMonitor = false) { return false; }

};

#define _FAPROC_USER_API_HEADER_INCLUDED_
#endif // _FAPROC_USER_API_HEADER_INCLUDED_

