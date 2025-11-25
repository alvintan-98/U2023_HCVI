#ifndef _CSC_OIC_STATE_NOTIFICATION_H_
#define _CSC_OIC_STATE_NOTIFICATION_H_

#include <evxa/StateNotification.hxx>
#include <evxa/EvxioStreamsClient.hxx>

#include <vector>
#include "SiteStatusCache.h"

//---- State Notification Class --------------------------------
class BasicStateNotification : public StateNotification
{
public:
  BasicStateNotification(const TestheadConnection &thc);


  void programChange(const EVX_PROGRAM_STATE state, const char *text_msg);
  void testerReady(void);

  void testerDisconnect();
  void evtcDisconnected(void);
  void evtcConnected(void);
  void testerStateChange(const EVX_TESTER_STATE tester_state);
  void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
				int hw_bin[], int pass[], unsigned int dsp_status = 0);

  void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList);
  void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList);

  void selectedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleSelectedSitesList, int iModule);
  void loadedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleLoadedSitesList, int iModule);

  void testerMessage(const EVX_TESTER_MESSAGE_TYPE, const char *text_msg);

  void siteEnable(unsigned int siteNumber);
  void siteDisable(unsigned int siteNumber);

  void sitesReady(unsigned int numberOfSites, unsigned int* sites);

  void deviceStart(unsigned int siteNumber);
  void deviceEnd(const DmdDeviceResultRecord& deviceResult);

  void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
							 const signed int time_occurred, const char *description = NULL);

  void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);

  void gemControlModeChange(GemControlMode newMode);

  bool IsProgramReady(){return m_bProgramReady;}
  void SetLoaded(bool bOn = true){ m_bLoaded = bOn;}

  void UpdateThCount();

  bool isTesterBusy() { return m_bTesterBusy; }

  void datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim); 

protected:

	void handleLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
public:
	void handleEndLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
	void handleTesterReady();
private:
	void handleLoadFailedTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
	void handleEndUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);

	void handleUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);

	void handleStartTest(const EVX_PROGRAM_STATE state, const char *text_msg);
	void handleChangeState(const EVX_PROGRAM_STATE state, const char *text_msg);
	void handleProgWaferStartEnd(const EVX_PROGRAM_STATE state, const char *text_msg);

	void handleEndOfTest(const int array_size,int site[],int serial[],int swbin[],int hwbin[],int pass[]);

	void handleReset(const EVX_PROGRAM_STATE state, const char *text_msg);
	void handleEndOfReset(const EVX_PROGRAM_STATE state, const char *text_msg);

	void enableDisableSites(int iModule);
private:
	void EOT_Unison(const int array_size,int site[],int swbin[],int hwbin[],int pass[]);
private:
	bool m_bProgramReady; // true - if program not started, not running | ready
	bool m_bStartTestOn; //
	bool m_bLoaded;
	bool m_bAfterEOT;// is EVX_PROGRAM_READY came after EOT

	bool m_bTesterBusy;
	bool m_bProgUnloading;

	SiteStatusCache m_siteStatusCache;

	std::vector<int> m_sitesCountOnEOT;//thd number -> sites counts after eot
	//-1 - testhead already updated
	// 0 and up - count of  sites for which device end already comes

};

//---- evxio streams client class ------------------------------
class BasicEvxioStreamClient : public EvxioStreamsClient
{
public:
  BasicEvxioStreamClient(char *tester_name, int headNum);

  void EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg);

  void EvxioMessageWithType(int responseNeeded, int responseAquired, const char *evxio_msg, MsgDeviceType devType);

  void EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char *evxio_msg, MsgDeviceType devType, int moduleNum);

  void ErrorMessage(evx_err_msgrec errMsg);

  void ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum);

  void ErrorResponseMessage(evx_err_recv_rec reply);

  void ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum);

private:
	void notifyErrorMessage(const evx_err_msgrec& errMsg, int moduleNum);
	void notifyErrorMessageResponded(const evx_err_recv_rec& reply, int moduleNum);

	std::string m_notDisplayedMess;
};

#endif
