#ifndef INCLUDE_EXEUTIL_CmdStopCtrl_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_EXEUTIL_CmdStopCtrl_H_HEADER_INCLUDED_C0009D2C

class CSCCmdStopCtrl
{
 public:


	void setStopCtrl(bool flag) {
		m_stopCtrl = flag;
	}
	bool getStopCtrl() const {
		return m_stopCtrl;
	}
 private:
	CSCCmdStopCtrl()
	  : m_stopCtrl(false) {}
	~CSCCmdStopCtrl() {}
	CSCCmdStopCtrl(CSCCmdStopCtrl &data);
	static CSCCmdStopCtrl *m_instance;
    bool m_stopCtrl;
};

#endif /* INCLUDE_EXEUTIL_CmdStopCtrl_H_HEADER_INCLUDED_C0009D2C */
