#include <sys/types.h>
#include <sys/stat.h>
#include <assert.h>
#include <sys/timeb.h>
#include <stdio.h>

#ifdef USE_NI_DDK
#include <compatNI.h>
#else
#include <NIDAQmx.h>
#endif

#if (defined(WIN32) || defined(_WINDOWS))
	#include <windows.h>
	#include <time.h>

	CRITICAL_SECTION		m_readLock;

	#define _SLEEP_SEC_(a) Sleep(a*1000)
	#define _SLEEP_MSEC_(a) Sleep(a)

#else
	#include <mutex>
	std::mutex m_readLock;
	#define _SLEEP_SEC_(a) sleep(a)
	#define _SLEEP_MSEC_(a) usleep(a*1000)

#endif


void SetNonDAQError(const char* szErrorMsgPrefixFormat, const char* arg1 = 0, const char* arg2 = 0);
bool ProcessDAQ(int result, const char* szErrorMsgPrefixFormat, const char* arg1 = 0, const char* arg2 = 0);
const char* GetLastDAQmxError();
void OutputError();

const TaskHandle  INVALID_TASK = (TaskHandle)(-1);

struct SInputData
{
//	uInt8  mask;
	uInt8  value;
	bool   bSet;

	SInputData() : value(0), bSet(false) {}
	SInputData(uInt8 val) : bSet(true) { value = val; }
	~SInputData() {}

	void Clear() { value = 0; bSet = false; }
	void Set(uInt8 val) { value = val; bSet = true; }
	bool IsSet() { return bSet; }
//	void SetMask(uInt32 new_mask) { mask = new_mask; }
};


class TTLHandler
{
public:

	enum STATES
	{
		IDLE = 0,
		SHIFTED,
		TESTING,
		RETESTING,
		QARETESTING
	};

	TTLHandler();
	virtual ~TTLHandler() { Clear(); }

	bool Init();
	bool CreateTasks();
	void Clear();

	int Start();

protected:
	uInt32 GetNextSignalFromTester(int timeout = 0);
	bool GetAnswer(uInt32* pValue);
	//bool SendShift(bool bRepeatUntillAnswered = false);
	bool SendSOT(uInt32 sites);
	//bool SendQAretest(uInt32 sites);

	//bool SendShiftPulse();
	bool SendSOTPulse(uInt32 sites);
	//bool SendQAretestPulse(uInt32 sites);

	bool SendSOTPulse2(uInt32 groupOne, uInt32 groupTwo, uInt32 groupThree, uInt32 groupFour);
	bool SendSOT2(uInt32 groupOne, uInt32 groupTwo, uInt32 groupThree, uInt32 groupFour);

	int WaitForAllBins(int timeoutTimes);


	static int32 CVICALLBACK onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData);

	void PutRunningString();
	void DelayAsyncSignals();

protected:

	const char*				m_strEOT_ShACK_channels;

	TaskHandle              m_inpBIN_1;
//	TaskHandle              m_inpBIN_2;
	TaskHandle              m_inpBIN_3;

	TaskHandle              m_outpALL;

	// Non-sync signal emulation
	TaskHandle              m_outpStation1;
	TaskHandle              m_outpStation2;

	SInputData				m_bin1;
	SInputData				m_bin2;
	SInputData				m_bin3;
	SInputData				m_bin4;

        TaskHandle   m_outSOT1;
        TaskHandle   m_outSOT2;
        TaskHandle   m_outSOT3;
        TaskHandle   m_outSOT4;

        TaskHandle   m_inEOTs;


	// 'm_asynchPulseSendOrder' controls how the pulses from different stations are being sent
	// 0 - no asynch signal  (pulses of both stations are triggered at the same time)
	// 1 - Station #1 sends pulse first, 
	// 2 or other value - Station #2 sends the pulse first
	int						m_asynchPulseSendOrder; 

	int 					m_pulseWidth;
	STATES					m_currState;
	unsigned int            m_maskSitesTesting;

	uInt16                  m_maskInput;

	uInt16					m_valRing[12];
	int						m_curRingPos;

	int                     m_shiftTimeout;
	int                     m_SOTtimeout;
	int						m_testCount;
	int						m_maxTests;

	char*					m_conioBuffer;
	bool                    m_printToConsol;
	int						m_numSites;
	int						m_pulseWidth_ms;
};


TTLHandler::TTLHandler()
	: m_inpBIN_1(INVALID_TASK)
	, m_inpBIN_3(INVALID_TASK)
	, m_outpALL(INVALID_TASK)
	, m_outpStation1(INVALID_TASK)
	, m_outpStation2(INVALID_TASK)
	, m_asynchPulseSendOrder(0)
	, m_pulseWidth(5)
	, m_currState(TTLHandler::IDLE)
	, m_maskSitesTesting(0)
	, m_maskInput(0x050f)
	, m_testCount(1)
	, m_maxTests(1000000)
	, m_conioBuffer(NULL)
	, m_pulseWidth_ms(4)
{
//	Init();
	int n = 12;
#if (defined(WIN32) || defined(_WINDOWS))
	InitializeCriticalSection(&m_readLock);
	EnterCriticalSection(&m_readLock);
#else
	m_readLock.lock();
#endif
	while(n--)
	{
		m_valRing[n] = 0;
	}
	m_curRingPos = 0;
#if (defined(WIN32) || defined(_WINDOWS))
	LeaveCriticalSection(&m_readLock);
#else
	m_readLock.unlock();
#endif

	// TODO: Make 'bNoTimeout' value configurable from command line argument
	bool bNoTimeout = false;

	if(bNoTimeout)
	{
		m_shiftTimeout = 0;
		m_SOTtimeout = 0;
	}
	else
	{
		// in ms
		m_shiftTimeout = 1000;
		m_SOTtimeout = 6000;
	}

	// TODO: make 'm_asynchPulseSendOrder' be configurable from command line argument
	//m_asynchPulseSendOrder = 1;
	m_asynchPulseSendOrder = 0;
	// TODO: make configurable too
	m_printToConsol = true;
}


bool TTLHandler::Init ()
{
	// If console output (TODO: Make configurable from command line argumentss)
	// m_conioBuffer = new char[80];

	if(!CreateTasks())
		return false;
	return true;
}


bool TTLHandler::CreateTasks()
{
   // SOT signals
    if (m_asynchPulseSendOrder == 1)
	{
		int tempSites = m_numSites;
		if (tempSites <= 0) return true;
		if(!(ProcessDAQ(DAQmxCreateTask("SOT_1", &m_outSOT1), "Creating SOT_1 task failed")
				&&  ProcessDAQ(DAQmxCreateDOChan(m_outSOT1, "Dev1/port2/line0", "OUTPUT SOT 1", DAQmx_Val_ChanForAllLines), "Creating channels for SOT_1 task failed")))
		{
				DAQmxClearTask(m_outSOT1);
				m_outSOT1 = INVALID_TASK;
 
				OutputError();
				return false;
		}
		if (--tempSites <= 0) return true;
	   if(!(ProcessDAQ(DAQmxCreateTask("SOT_2", &m_outSOT2), "Creating SOT_1 task failed")
				&&  ProcessDAQ(DAQmxCreateDOChan(m_outSOT2, "Dev1/port2/line1", "OUTPUT SOT 2", DAQmx_Val_ChanForAllLines), "Creating channels for SOT_2 task failed")))
		{
				DAQmxClearTask(m_outSOT2);
				m_outSOT2 = INVALID_TASK;

				OutputError();
				return false;
		}
	   if (--tempSites <= 0) return true;
	   if(!(ProcessDAQ(DAQmxCreateTask("SOT_3", &m_outSOT3), "Creating SOT_3 task failed")
				&&  ProcessDAQ(DAQmxCreateDOChan(m_outSOT3, "Dev1/port2/line2", "OUTPUT SOT 3", DAQmx_Val_ChanForAllLines), "Creating channels for SOT_3 task failed")))
		{
				DAQmxClearTask(m_outSOT3);
				m_outSOT3 = INVALID_TASK;

				OutputError();
				return false;
		}
	   if (--tempSites <= 0) return true;
	   if(!(ProcessDAQ(DAQmxCreateTask("SOT_4", &m_outSOT4), "Creating SOT_4 task failed")
				&&  ProcessDAQ(DAQmxCreateDOChan(m_outSOT4, "Dev1/port2/line3", "OUTPUT SOT 4", DAQmx_Val_ChanForAllLines), "Creating channels for SOT_4 task failed")))
		{
				DAQmxClearTask(m_outSOT4);
				m_outSOT4 = INVALID_TASK;

				OutputError();
				return false;
		}
	    m_outpALL = INVALID_TASK;
	}
	else
	{
		if(!(ProcessDAQ(DAQmxCreateTask("SOT_1-4", &m_outpALL), "Creating SOT_1-4 task failed")
				&&  ProcessDAQ(DAQmxCreateDOChan(m_outpALL, "Dev1/port2/line0:3", "OUTPUT SOT 1-4", DAQmx_Val_ChanForAllLines), "Creating channels for SOT_1-4 task failed")))
		{
				DAQmxClearTask(m_outpALL);
				m_outpALL = INVALID_TASK;

				OutputError();
				return false;
		}
		m_outSOT1 = INVALID_TASK;
		m_outSOT2 = INVALID_TASK;
		m_outSOT3 = INVALID_TASK;
		m_outSOT4 = INVALID_TASK;
	}

	// EOT Signals
	if(!(ProcessDAQ(DAQmxCreateTask("EOT_1-4", &m_inEOTs), "Creating input task EOT_1-4 failed")
		&&  ProcessDAQ(DAQmxCreateDIChan(m_inEOTs, "Dev1/port0/line0:3", "INPUT EOT 1,2,3,4", DAQmx_Val_ChanForAllLines), "Creating channels for EOT_1-4 task failed")))
	{
		DAQmxClearTask(m_inEOTs);
		m_inEOTs = INVALID_TASK;
		OutputError();
		return false;
	}

   // Register edge detection

   //DAQmxSetBufInputBufSize(m_inpEOT_SHIFT_ACK, 3);
   //double pulseWidth = 2e-6;
   double pulseWidth = 10.240000e-6;

   if(!ProcessDAQ(DAQmxSetDIDigFltrMinPulseWidth(m_inEOTs, "", pulseWidth), "Can not set EOT1-4 pulse width"))
   {
      OutputError();
      return false;
   }
   if(!ProcessDAQ(DAQmxSetDIDigFltrEnable(m_inEOTs, "", 1), "Can not enable EOT1-4 filters"))
   {
      OutputError();
      return false;
   }

   // Setup Change detection

   if(!(ProcessDAQ(DAQmxSetSampTimingType(m_inEOTs, DAQmx_Val_ChangeDetection), "Timing setting error EOT1-4")
           && ProcessDAQ(DAQmxCfgChangeDetectionTiming(m_inEOTs, "Dev1/port0/line0:3", "Dev1/port0/line0:3", DAQmx_Val_ContSamps, 1), "Config error for mask EOT1-4")
           && ProcessDAQ(DAQmxRegisterSignalEvent(m_inEOTs, DAQmx_Val_ChangeDetectionEvent, 0, TTLHandler::onChangeDetection, this), "Error registering EOT1-4")))
   {
           DAQmxClearTask(m_inEOTs);
           m_inEOTs = INVALID_TASK;

           OutputError();
           return false;
   }

	// Start Tasks

	if (!(ProcessDAQ(DAQmxStartTask(m_inEOTs), "Failed starting \"inEOTs\"")
             && (
				 (
				  (m_asynchPulseSendOrder == 1)
				  && ProcessDAQ(DAQmxStartTask(m_outSOT1), "Failed starting \"outSOT1\"")
				  && ProcessDAQ(DAQmxStartTask(m_outSOT2), "Failed starting \"outSOT2\"")
				  && ProcessDAQ(DAQmxStartTask(m_outSOT3), "Failed starting \"outSOT3\"")
				  && ProcessDAQ(DAQmxStartTask(m_outSOT4), "Failed starting \"outSOT4\"")
				 )
				 || (
				     (m_asynchPulseSendOrder == 0)
					 && ProcessDAQ(DAQmxStartTask(m_outpALL), "Failed starting \"outpALL\"")
					)
				)
		)
	   )
	{
		DAQmxClearTask(m_inEOTs);
        
		if (m_asynchPulseSendOrder == 0)
			DAQmxClearTask(m_outpALL);
		else
		{
			DAQmxClearTask(m_outSOT1);
			DAQmxClearTask(m_outSOT2);
			DAQmxClearTask(m_outSOT3);
			DAQmxClearTask(m_outSOT4);
		}
        m_inEOTs = INVALID_TASK;

		DAQmxRegisterSignalEvent(m_inEOTs, DAQmx_Val_ChangeDetectionEvent, 0, NULL, NULL);

		OutputError();
		return false;
	}

	return true;
}


void TTLHandler::Clear()
{
   if(m_inEOTs != INVALID_TASK)
   {
      if(!(ProcessDAQ(DAQmxStopTask(m_inEOTs), "Can not stop INPUT task EOT1-4")
		   &&  ProcessDAQ(DAQmxRegisterSignalEvent(m_inEOTs, DAQmx_Val_ChangeDetectionEvent, 0, NULL, NULL), "Can not unregister edge detection EOT1-4")
           &&  ProcessDAQ(DAQmxClearTask(m_inEOTs), "Can not close INPUT task EOT1-4")))
      {
                  OutputError();
      }
      m_inEOTs = INVALID_TASK;
   }

   if(m_outSOT1 != INVALID_TASK)
   {
      if(!(ProcessDAQ(DAQmxStopTask(m_outSOT1), "Can not stop SOT1 task")
           &&  ProcessDAQ(DAQmxClearTask(m_outSOT1), "Can not close SOT1 task")))
      {
         OutputError();
      }
      m_outSOT1 = INVALID_TASK;
   }
   if(m_outSOT2 != INVALID_TASK)
   {
      if(!(ProcessDAQ(DAQmxStopTask(m_outSOT2), "Can not stop SOT2 task")
           &&  ProcessDAQ(DAQmxClearTask(m_outSOT2), "Can not close SOT2 task")))
      {
         OutputError();
      }
      m_outSOT2 = INVALID_TASK;
   }
   if(m_outSOT3 != INVALID_TASK)
   {
      if(!(ProcessDAQ(DAQmxStopTask(m_outSOT3), "Can not stop SOT3 task")
           &&  ProcessDAQ(DAQmxClearTask(m_outSOT3), "Can not close SOT3 task")))
      {
         OutputError();
      }
      m_outSOT3 = INVALID_TASK;
   }
   if(m_outSOT4 != INVALID_TASK)
   {
      if(!(ProcessDAQ(DAQmxStopTask(m_outSOT4), "Can not stop SOT4 task")
           &&  ProcessDAQ(DAQmxClearTask(m_outSOT4), "Can not close SOT4 task")))
      {
         OutputError();
      }
      m_outSOT4 = INVALID_TASK;
   }
   if(m_outpALL != INVALID_TASK)
   {
	   if(!(ProcessDAQ(DAQmxStopTask(m_outpALL), "Can not stop SOT4 task")
           &&  ProcessDAQ(DAQmxClearTask(m_outpALL), "Can not close SOT4 task")))
      {
         OutputError();
      }
      m_outpALL = INVALID_TASK;
   
   }

   delete[] m_conioBuffer;
}


bool TTLHandler::GetAnswer(uInt32* pValue)
{
	//fprintf(stderr, "entrering GetAnswer\n");
#if (defined(WIN32) || defined(_WINDOWS))
	EnterCriticalSection(&m_readLock);
#else
	m_readLock.lock();
#endif
	int pos = m_curRingPos + 1;
	if(pos >= 12)
		pos = 0;

	
	// find first 'empty' place after m_curRingPos
	while(0 != m_valRing[pos]  &&  pos != m_curRingPos)
	{
		if(++pos >= 12)
			pos = 0;
	}

	if(pos == m_curRingPos)
	{
#if (defined(WIN32) || defined(_WINDOWS))
		LeaveCriticalSection(&m_readLock);
#else
		m_readLock.unlock();
#endif
		//fprintf(stderr, "in GetAnswer pos is m_curRingPos\n");
		return false; // Should not get here!!!
	}

	// now find first non-empty place
	bool last = false;
	while(0 == m_valRing[pos]  &&  !last)
	{
		if(pos == m_curRingPos)
			last = true;

		if(++pos >= 12)
			pos = 0;
	}

	if(0 == m_valRing[pos])
	{
		*pValue = 0;
#if (defined(WIN32) || defined(_WINDOWS))
		LeaveCriticalSection(&m_readLock);
#else
		m_readLock.unlock();
#endif
		//fprintf(stderr, "in GetAnswer m_valRing[%d] is 0\n", pos);
		return false; // no data found
	}

	// combine data
	while(0 != m_valRing[pos])
	{
		*pValue |= m_valRing[pos];

		m_valRing[pos] = 0;

		if(++pos >= 12)
			pos = 0;
	}
	//fprintf(stderr, "at end of GetAnswer pValue is: %x\n", *pValue);
#if (defined(WIN32) || defined(_WINDOWS))
	LeaveCriticalSection(&m_readLock);
#else
	m_readLock.unlock();
#endif

	return true;
}

/*
bool TTLHandler::SendShiftPulse()
{
	uInt32 val = 0x050000;
	int32 numRead = 0;


	if(0 == m_asynchPulseSendOrder)
	{
		val = 0x050000;
		val = ~val;
		fprintf(stderr, "in SendShiftPulse\n");
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not send SHIFT signal"))
		{
			OutputError();
			return false;
		}
		fprintf(stderr, "after writing SendShiftPulse\n");
		m_currState = TTLHandler::SHIFTED;
		_SLEEP_MSEC_(5);

		val = 0;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Ending SHIFT pulse failed."))
		{
			OutputError();
			return false;
		}
	}
	else if(1 == m_asynchPulseSendOrder)
	{
		// Start pulse 
		val = 0x010000;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SHIFT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}

		DelayAsyncSignals();

		val = 0x040000;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SHIFT pulse (STATION 2)"))
		{
			OutputError();
			return false;
		}

		m_currState = TTLHandler::SHIFTED;
		_SLEEP_MSEC_(5);

		// End pulse
		val = 0;
		val = ~val;

		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SHIFT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}

		DelayAsyncSignals();

		val = 0;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SHIFT pulse (STATION 2)"))
		{
			OutputError();
			return false;
		}
	}
	else
	{
		// Start pulse 
		val = 0x040000;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SHIFT pulse (STATION 2)"))
		{
			OutputError();
			return false;
		}

		DelayAsyncSignals();

		val = 0x010000;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SHIFT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}

		m_currState = TTLHandler::SHIFTED;
		_SLEEP_MSEC_(5);

		// End pulse
		val = 0;
		val = ~val;

		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SHIFT pulse (STATION 2)"))
		{
			OutputError();
			return false;
		}

		DelayAsyncSignals();

		val = 0;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SHIFT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}
	}

	return true;
}


bool TTLHandler::SendShift(bool bRepeatUntillAnswered)
{
	m_bin1.Clear();
	m_bin3.Clear();

	do
	{
		fprintf(stderr, "stuck in SendShift\n");
		if(!SendShiftPulse())
			return false;
		fprintf(stderr, "sent a shift pulse\n");
		_SLEEP_MSEC_(3);
		uInt32 inputSignal = GetNextSignalFromTester(m_shiftTimeout);
		if(inputSignal == 0)
		{
			if(!bRepeatUntillAnswered)
			{
				// No shift signal reported
				fprintf(stderr, "\nATTENTION! Shift acknowledge receiving timeout.\n");
				return false;
			}

			continue;
		}

		if(inputSignal != 0x0500)
			fprintf(stderr, "\nATTENTION! Ivalid signal received (0x%x) while expecting shift acknowledge (0x0500).\n", (int)inputSignal);
		return true;
	}
	while(bRepeatUntillAnswered);

	return false;
}*/


bool TTLHandler::SendSOTPulse(uInt32 sites)
{
	uInt32 val = ~sites;
	int32 numRead = 0;

	/*if(0 == m_asynchPulseSendOrder)
	{
		// Start pulse
		val = ~sites;
		fprintf(stderr, "about to send %x to start pulse in SendSOTPulse\n", val);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse"))
		{
			OutputError();
			return false;
		}

		// Wait...
		m_currState = (m_currState == TTLHandler::SHIFTED)  ?  TTLHandler::TESTING : TTLHandler::RETESTING;
		_SLEEP_MSEC_(4);

		// End pulse
		val = 0;
		val = ~val;
		fprintf(stderr, "about to send %x to end pulse in SendSOTPulse\n", val);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Ending SOT pulse failed."))
		{
			OutputError();
			return false;
		}
	}
	else */if(0 == m_asynchPulseSendOrder)
	{
		// Start pulse 

		if(sites & 0x01)
		{
			val = 0x000001;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			if(sites & ~0x01)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}
		}

		if(sites & 0x02)
		{
			val = 0x000002;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			/*if(sites > 0x02)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}*/
		}

		if(sites & 0x04)
		{
			val = 0x000004;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites > 0x04)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}
		}

		if(sites & 0x08)
		{
			val = 0x000008;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();

		}

		// Wait...
		m_currState = (m_currState == TTLHandler::SHIFTED)  ?  TTLHandler::TESTING : TTLHandler::RETESTING;
		_SLEEP_MSEC_(8);
		val = ~sites;

		// End pulse
		if(sites & 0x01)
		{
			val |= 0x01;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			if(sites > 0x01)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}
		}

		if(sites & 0x02)
		{
			val |= 0x02;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			/*if(sites > 0x02)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}*/
		}

		if(sites & 0x04)
		{
			val |= 0x04;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x08)
			{
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
				DelayAsyncSignals();
			}
		}

		if(sites & 0x08)
		{
			val |= 0x08;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
			DelayAsyncSignals();
		}
	}
	/*else
	{
		// Start pulse 
		if(sites & 0x04)
		{
			val = 0x000004;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x01)
				DelayAsyncSignals();
		}

		if(sites & 0x01)
		{
			val = 0x000001;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}

		// Wait...
		m_currState = (m_currState == TTLHandler::SHIFTED)  ?  TTLHandler::TESTING : TTLHandler::RETESTING;
		_SLEEP_MSEC_(5);

		// End pulse
		if(sites & 0x04)
		{
			val = 0;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x01)
				DelayAsyncSignals();
		}

		if(sites & 0x01)
		{
			val = 0;
			val = ~val;
			fprintf(stderr, "\nabout to write %x\n", val);
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}
	}*/

	return true;
}

bool TTLHandler::SendSOTPulse2(uInt32 groupOne, uInt32 groupTwo, uInt32 groupThree, uInt32 groupFour)
{
	// This function is what creates the pulses.
	// The pulse widths are 2ms caused by 1 call to DelayAsyncSignals.
	// Each group is offset by 2ms (group 1 is offset from group2 by 2ms etc).

	uInt32 valOne = ~groupOne, valTwo = ~groupTwo, valThree = ~groupThree, valFour = ~groupFour, savedVal = 0;
	int32 numRead = 0;

	bool hasOne = false, hasTwo = false, hasThree = false, hasFour = false;
	if (groupOne & 0x0f) hasOne = true;
	if (groupTwo & 0x0f) hasTwo = true;
	if (groupThree & 0x0f) hasThree = true;
	if (groupFour & 0x0f) hasFour = true;

	if (!hasOne && !hasTwo && !hasThree && !hasFour) return false; // no valid groups to test

	// group Four
	// Each group has 1 start and each start is offset 
	if (hasFour)
	{
		fprintf(stderr, "Write Group 4\n");
		// write start of pulse 1
		savedVal = valOne;
		fprintf(stderr, "about to write start group 1: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();

		// write end pulse 1 and start of pulse 2
		savedVal |= groupOne;
		savedVal = ~(~savedVal | ~valTwo);
		fprintf(stderr, "about to write end group 1 and start group 2: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();
	
		// write end pulse group 2 and start of pulse 3
		savedVal |= groupTwo;
		savedVal = ~(~savedVal | ~valThree);
		fprintf(stderr, "about to write end group 2 and start group 3: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();
		// write End of Pulse 3 and  start of pulse 4
		savedVal |= groupThree;
		savedVal = ~(~savedVal | ~valFour);
		fprintf(stderr, "about to write end group 3 and start group 4: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();

		// Write end of pulse 2
		savedVal |= groupFour;
		fprintf(stderr, "about to write end group 4: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		fprintf(stderr, "End Write Group 4\n");
	}

	// group Three
	// Each group has 1 start and each start is offset 
	else if (hasThree)
	{
		fprintf(stderr, "Write Group 3\n");
		// write start of pulse 1
		savedVal = valOne;
		fprintf(stderr, "about to write start group 1: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();

		// write end pulse 1 and start of pulse 2
		savedVal |= groupOne;
		savedVal = ~(~savedVal | ~valTwo);
		fprintf(stderr, "about to write end group 1 start group 2: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();
	
		// write end pulse 2 and start of pulse 3
		savedVal |= groupTwo;
		savedVal = ~(~savedVal | ~valThree);
		fprintf(stderr, "about to write end group 2 start group 3: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();
		// write End of Pulse 3 
		savedVal |= groupThree;
		fprintf(stderr, "about to write end group 3: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		fprintf(stderr, "End Write Group 3\n");
	}

	// group Two
	// Each group has 1 start and each start is offset 
	else if (hasTwo)
	{
		fprintf(stderr, "Write Group 2\n");
		// write start of pulse 1
		savedVal = valOne;
		fprintf(stderr, "about to write start group 1: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();

		// write end pulse 1 and start of pulse 2
		savedVal |= groupOne;
		savedVal = ~(~savedVal | ~valTwo);
		fprintf(stderr, "about to write end group 1 and  start group 2: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		DelayAsyncSignals();

		// write End of Pulse 2 
		savedVal |= groupTwo;
		fprintf(stderr, "about to write end group 1: %x\n", savedVal);
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	
		fprintf(stderr, "End Write Group 2\n");
	}

	// group one
	else if (hasOne)
	{
		fprintf(stderr, "Write Group 1\n");
		// Write Start of Pulse
		savedVal = valOne;
		fprintf(stderr, "about to write group one: %x\n", savedVal);
		
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}	

		// Generate a 6ms pulse
		DelayAsyncSignals();

		// Write End Pulse
		savedVal |= groupOne;
		fprintf(stderr, "about to write group one: %x\n", savedVal);
		
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &savedVal, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
		{
			OutputError();
			return false;
		}			
		fprintf(stderr, "End Write Group 1\n");
	}

	return true;
}


bool TTLHandler::SendSOT(uInt32 sites)
{
	_SLEEP_MSEC_(5);
	m_bin1.Clear();
	m_bin2.Clear();
	m_bin3.Clear();
	m_bin4.Clear();
	fprintf(stderr, "sending sots for: %x\n", sites);
	if(!SendSOTPulse(sites))
	{
		return false;
	}

	// Set sites mask to match EOT
	m_maskSitesTesting = (sites & 0x0f);
	//fprintf(stderr, "m_maskSitesTesting is: %x\n", m_maskSitesTesting);
	if(m_printToConsol)
	{
		if(NULL == m_conioBuffer)
		{
			;//printf("\n%d.  Send %s 0x%x :  ", m_testCount, (m_currState == TTLHandler::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
		}
		else
		{
			sprintf(m_conioBuffer, "\r%d.  Send %s 0x%x :  ", m_testCount, (m_currState == TTLHandler::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
			PutRunningString();
		}
	}
	
	return (0 >= WaitForAllBins(0)); // not problem
}

bool TTLHandler::SendSOT2(uInt32 groupOne, uInt32 groupTwo, uInt32 groupThree, uInt32 groupFour)
{
	_SLEEP_MSEC_(5);
	m_bin1.Clear();
	m_bin2.Clear();
	m_bin3.Clear();
	m_bin4.Clear();
	fprintf(stderr, "sending sots for group one : %x, two : %x, three : %x, four : %x\n", groupOne, groupTwo, groupThree, groupFour);
	if(!SendSOTPulse2(groupOne, groupTwo, groupThree, groupFour))
	{
		return false;
	}

	// Set sites mask to match EOT
	m_maskSitesTesting = (groupOne & 0x0f) | (groupTwo & 0x0f) | (groupThree & 0x0f) | (groupFour & 0x0f);
	//fprintf(stderr, "m_maskSitesTesting is: %x\n", m_maskSitesTesting);
	if(m_printToConsol)
	{
		if(NULL == m_conioBuffer)
		{
			;//printf("\n%d.  Send %s 0x%x :  ", m_testCount, (m_currState == TTLHandler::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
		}
		else
		{
			sprintf(m_conioBuffer, "\r%d.  Send %s 0x%x :  ", m_testCount, (m_currState == TTLHandler::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
			PutRunningString();
		}
	}
	
	return (0 >= WaitForAllBins(0)); // not problem
}

/*
bool TTLHandler::SendQAretestPulse(uInt32 sites)
{
	uInt32 valAll = sites | (sites << 8);
	int32 numRead = 0;
	uInt32 val = 0;

	if(0 == m_asynchPulseSendOrder)
	{
		// Start pulse
		val = ~valAll;

		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start QA Retest pulse"))
		{
			OutputError();
			return false;
		}

		// Wait...
		m_currState = TTLHandler::QARETESTING;
		_SLEEP_MSEC_(5);

		// End pulse
		val = 0;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Ending QA Retest pulse failed."))
		{
			OutputError();
			return false;
		}
	}
	else if(1 == m_asynchPulseSendOrder)
	{
		// Start pulse 

		if(sites & 0x01)
		{
			val = 0x000101;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start QA Retest pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x04)
				DelayAsyncSignals();
		}

		if(sites & 0x04)
		{
			val = 0x000404;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start QA Retest pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}
		}

		// Wait...
		m_currState = TTLHandler::QARETESTING;
		_SLEEP_MSEC_(5);

		// End pulse
		if(sites & 0x01)
		{
			val = 0;
			val = ~val;

			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end QA Retest pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x04)
				DelayAsyncSignals();
		}

		if(sites & 0x04)
		{
			val = 0;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end QA Retest pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}
		}
	}
	else
	{
		// Start pulse 
		if(sites & 0x04)
		{
			val = 0x000404;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start QA Retest pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x01)
				DelayAsyncSignals();
		}

		if(sites & 0x01)
		{
			val = 0x000101;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start QA Retest pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}

		// Wait...
		m_currState = TTLHandler::QARETESTING;
		_SLEEP_MSEC_(5);

		// End pulse
		if(sites & 0x04)
		{
			val = 0;
			val = ~val;

			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end QA Retest pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x01)
				DelayAsyncSignals();
		}

		if(sites & 0x01)
		{
			val = 0;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end QA Retest pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}
	}

	return true;
}


bool TTLHandler::SendQAretest(uInt32 sites)
{
	m_bin1.Clear();
	m_bin3.Clear();

	if(m_currState == TTLHandler::SHIFTED)
	{
		fprintf(stderr, "\nATTENTION! Running QA Retest after SHIFT without final test is incorrect!!!\n");
	}

	if(!SendQAretestPulse(sites))
		return false;

	// Set sites mask to match EOT
	m_maskSitesTesting = (sites & 0x05);

	if(m_printToConsol)
	{
		if(NULL == m_conioBuffer)
		{
			printf("\n%d.  Send QARETEST 0x%x :  ", m_testCount, (int)m_maskSitesTesting);
		}
		else
		{
			sprintf(m_conioBuffer, "\r%d.  Send QARETEST 0x%x :  ", m_testCount, (int)m_maskSitesTesting);
			PutRunningString();
		}
	}

	return (0 >= WaitForAllBins(0));
}*/


uInt32 TTLHandler::GetNextSignalFromTester(int timeout)
{
	//fprintf(stderr, "entering GetNextSignalFromTester\n");
	uInt32  val = 0;
	while(!GetAnswer(&val))
	{
		_SLEEP_MSEC_(1);

		if(timeout > 0)
		{
			if(--timeout == 0)
				return 0;
		}
	}

	//fprintf(stderr, "in GetNextSignalFromTester val is: %x\n", val);

	return val;
}


int TTLHandler::WaitForAllBins(int timeout)
{
	unsigned int maskBinsReceived = 0;

	_SLEEP_MSEC_(5);
	while((maskBinsReceived & 0x0f) != m_maskSitesTesting)
	{
		uInt32 inputSignal = GetNextSignalFromTester(m_SOTtimeout);
		fprintf(stderr, "inputSignal is : %x\n", inputSignal);
		if(inputSignal == 0)
		{
			if(timeout > 0   &&  --timeout == 0)
			{
				fprintf(stderr, "ATTENTION! Receiving information for all bins timed out.\n");
				return -1;
			}

			_SLEEP_MSEC_(5);

			continue;
		}

		//if(0 == (inputSignal & 0x07)   ||   0 != (inputSignal & 0xfffff8))
		//	fprintf(stderr, "\nATTENTION! Ivalid signal received (0x%x) while expecting EOT (0x0007 masked).\n", (int)inputSignal);

		maskBinsReceived |= inputSignal;
		//fprintf(stderr, "in wait for all bins maskBinsReceived is: %x\n", maskBinsReceived);
		if(inputSignal & 0x01)
		{
			if(!m_bin1.IsSet())
			{
				fprintf(stderr, "ATTENTION! EOT for BIN #1 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
				{
					fprintf(stderr, " EOT 1 - 0x%x,", (int)m_bin1.value);
				}
				else
				{
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin1 - 0x%x,", (int)m_bin1.value);
				}
			}
		}

		if(inputSignal & 0x02)
		{
			if(!m_bin2.IsSet())
			{
				fprintf(stderr, "ATTENTION! EOT for BIN #2 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
				{
					fprintf(stderr, " EOT 2 - 0x%x,", (int)m_bin2.value);
				}
				else
				{
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin2 - 0x%x,", (int)m_bin2.value);
				}
			}
		}

		if(inputSignal & 0x04)
		{
			if(!m_bin3.IsSet())
			{
				fprintf(stderr, "ATTENTION! EOT for BIN #3 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
					fprintf(stderr, " EOT 3 - 0x%x,", (int)m_bin3.value);
				else
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin3 - 0x%x,", (int)m_bin3.value);
			}
		}

		if(inputSignal & 0x08)
		{
			if(!m_bin4.IsSet())
			{
				fprintf(stderr, "ATTENTION! EOT for BIN #4 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
					fprintf(stderr, " EOT 4 - 0x%x,", (int)m_bin4.value);
				else
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin4 - 0x%x,", (int)m_bin4.value);
			}
		}

		if(m_printToConsol   &&  NULL != m_conioBuffer)
			PutRunningString();
	}
	fprintf(stderr, "\n\n");
	m_maskSitesTesting = 0;
	m_currState = TTLHandler::IDLE;
	++m_testCount;

	return 0;
}


int TTLHandler::Start()
{
	fprintf(stderr, "about to start in TTLHandler::Start\n");
	
	// Start loop with both stations containing devices
	//int QAretestNdx = 0;
	while(m_testCount < m_maxTests)
	{
// Either run with multiple offsets or run alternating sites.
#if 0
			if(!SendSOT2(0x03, 0x00, 0x00, 0x00))
				return -2;
#endif		
#if 0
		if ((m_testCount % 5) == 0) {
			// 4 sites 3 group offset start.
			if(!SendSOT2(0x01, 0x06, 0x08, 0x00))
				return -2;
		}

		else if ((m_testCount % 7) == 0) {
			// 4 sites 2 group offset start.
			if(!SendSOT2(0x05, 0x0A, 0x00, 0x00))
				return -2;
		}
		
		else  {
			// 4 sites 4 group offset start.
			if(!SendSOT2(0x01, 0x02, 0x04, 0x08))
				return -2;
		}

#endif
#if 1
		if ((m_testCount % 5) == 0) {
			if(!SendSOT2(0x03, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 7) == 0) {
			if(!SendSOT2(0x05, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 9) == 0) {
			if(!SendSOT2(0x07, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 11) == 0) {
			if(!SendSOT2(0x01, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 13) == 0) {
			if(!SendSOT2(0x02, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 17) == 0) {
			if(!SendSOT2(0x04, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 19) == 0) {
			if(!SendSOT2(0x08, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 23) == 0) {
			if(!SendSOT2(0x0E, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 29) == 0) {
			if(!SendSOT2(0x0D, 0x00, 0x00, 0x00))
				return -2;
		}
		else if ((m_testCount % 31) == 0) {
			if(!SendSOT2(0x0C, 0x00, 0x00, 0x00))
				return -2;
		}
		else  {
			if(!SendSOT2(0x0F, 0x00, 0x00, 0x00))
				return -2;
		}
#endif
	}
	return 1;
}


void TTLHandler::PutRunningString()
{
	if(NULL != m_conioBuffer)
	{
		int len = strlen(m_conioBuffer);
		int nSpacesToAdd = 75 - len;
		memset(m_conioBuffer + len, ' ', nSpacesToAdd);
		m_conioBuffer[75] = '\0';
		printf(m_conioBuffer);
		// Restore true end line
		m_conioBuffer[len] = '\0';
	}
}

int32 CVICALLBACK TTLHandler::onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData)
{
	TTLHandler* ptr = (TTLHandler*)callbackData;

	uInt16 value = 0;
	static uInt16 prevValue = ~value;
	int32 numRead;
	//fprintf(stderr, "onChangeDetection entered\n");
	//if(0 <= DAQmxReadDigitalU16(ptr->m_inpEOT_SHIFT_ACK, 1, 0.001, DAQmx_Val_GroupByChannel, &value, 1, &numRead, NULL))
	bool done = false;
	while (!done)
	{
		if(0 <= DAQmxReadDigitalU16(ptr->m_inEOTs, DAQmx_Val_Auto, 0.001, DAQmx_Val_GroupByChannel, &value, 1, &numRead, NULL))
		{
			if (numRead == 0)
			{
				done = true;
				continue;
			}
			
			if(value != prevValue)  // sometimes it was observed getting two events on a same single signal (if buffer size > 1). This is to handle that and ignore second call
			{
				fprintf(stderr, "***in onChangeDetection value is: %02x***\n", value);
				prevValue = value;

				value = ~value;

				value &= ptr->m_maskInput;

				if(value != 0) // if not closing edge of a pulse
				{
					// Check EOT

					// Bin1
					uInt8 binValue;
					if(value & 0x1)
					{
						//fprintf(stderr, "got bin1 eot\n");
						binValue = value & 0x1;
						//fprintf(stderr, "bit0 is set\n");
						/*if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_1, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
						{
							binValue = ~binValue;
							fprintf(stderr, "got eot for bin 1: %x\n", binValue);
							ptr->m_bin1.Set(binValue);
						}*/
						//fprintf(stderr, "got eot for bin 1: %x\n", binValue);
						ptr->m_bin1.Set(binValue);
					}

					if(value & 0x2)
					{
						//fprintf(stderr, "got bin2 eot\n");
						binValue = value & 0x2;
						//fprintf(stderr, "bit0 is set\n");
						/*if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_1, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
						{
							binValue = ~binValue;
							fprintf(stderr, "got eot for bin 1: %x\n", binValue);
							ptr->m_bin1.Set(binValue);
						}*/
						//fprintf(stderr, "got eot for bin 1: %x\n", binValue);
						ptr->m_bin2.Set(binValue);
					}

					// Bin3
					if(value & 0x4)
					{
						//fprintf(stderr, "got bin3 eot\n");
						binValue = value & 0x4;
						//fprintf(stderr, "bit3 is set\n");
						/*if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_3, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
						{
							binValue = ~binValue;
							fprintf(stderr, "got eot for bin 3: %x\n", binValue);
							ptr->m_bin3.Set(binValue);
						}*/
						//fprintf(stderr, "got eot for bin 3: %x\n", binValue);
						ptr->m_bin3.Set(binValue);
					}

					// Bin4
					if(value & 0x8)
					{
						//fprintf(stderr, "got bin4 eot\n");
						binValue = value & 0x8;
						//fprintf(stderr, "bit3 is set\n");
						/*if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_3, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
						{
							binValue = ~binValue;
							fprintf(stderr, "got eot for bin 3: %x\n", binValue);
							ptr->m_bin3.Set(binValue);
						}*/
						//fprintf(stderr, "got eot for bin 3: %x\n", binValue);
						ptr->m_bin4.Set(binValue);
					}


#if (defined(WIN32) || defined(_WINDOWS))
					EnterCriticalSection(&m_readLock);
#else
					m_readLock.unlock();
#endif

					if(++(ptr->m_curRingPos) >= 12)
						ptr->m_curRingPos = 0;

					//fprintf(stderr, "putting %x in m_valRing[%d] in onChangeDetection\n", value, ptr->m_curRingPos);
					ptr->m_valRing[ptr->m_curRingPos] = value;
	//				m_values.insert(m_values.begin(), value);
#if (defined(WIN32) || defined(_WINDOWS))
					LeaveCriticalSection(&m_readLock);
#else
					m_readLock.unlock();
#endif
				}
			}
		}
		else
			done = true;
		//}
	}


	return 0;
}


void TTLHandler::DelayAsyncSignals()
{
	// This should cause approx 2ms delay on mil-vgreene-cnt.
	// To test the time function has a resolution of 10ms. 
	// Put 10 of these calls back to back and see the time change by 10ms after the 5th call.

	static _timeb _t;
	_ftime(&_t);
	unsigned int start = (unsigned int)_t.millitm;

	// This makes almost 2 ms (empirically tested)
	double b = 0.001234;
	double c = 234.5678;
	for(int i = 0;  i < 100000;  ++i)
	{
		double d = b * c;
		b = d / c;
//		d = b * c;
//		c = d / c;
	}


	_ftime(&_t);
	unsigned int diff = (unsigned int)_t.millitm - start;
	fprintf(stderr, "Delay: %d %d\n", (unsigned int)_t.millitm, start);
}


int StartTTLHandler()
{
	TTLHandler handler;
	int res = 42;
	if(handler.Init()
		&& (res = handler.Start()))
	{
		handler.Clear();
		fprintf(stderr, "done clearing\n");
		return 0;
	}
	fprintf(stderr, "res was : %d\n", res);
	return -1;
}
