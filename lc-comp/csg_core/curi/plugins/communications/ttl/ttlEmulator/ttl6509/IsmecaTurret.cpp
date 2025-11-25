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

	#define _SLEEP_SEC_(a) Sleep(a*1000)
	#define _SLEEP_MSEC_(a) Sleep(a)

#else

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


class IsmecaTurretEmulator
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

	IsmecaTurretEmulator();
	virtual ~IsmecaTurretEmulator() { Clear(); }

	bool Init();
	bool CreateTasks();
	void Clear();

	int Start();

protected:
	uInt32 GetNextSignalFromTester(int timeout = 0);
	bool GetAnswer(uInt32* pValue);
	bool SendShift(bool bRepeatUntillAnswered = false);
	bool SendSOT(uInt32 sites);
	bool SendQAretest(uInt32 sites);

	bool SendShiftPulse();
	bool SendSOTPulse(uInt32 sites);
	bool SendQAretestPulse(uInt32 sites);

	int WaitForAllBins(int timeoutTimes);


	static int32 CVICALLBACK onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData);

	void PutRunningString();
	void DelayAsyncSignals();

protected:

	TaskHandle              m_inpEOT_SHIFT_ACK;
	const char*				m_strEOT_ShACK_channels;

	TaskHandle              m_inpBIN_1;
//	TaskHandle              m_inpBIN_2;
	TaskHandle              m_inpBIN_3;

	TaskHandle              m_outpALL;

	// Non-sync signal emulation
	TaskHandle              m_outpStation1;
	TaskHandle              m_outpStation2;

	SInputData				m_bin1;
//	SInputData				m_bin2;
	SInputData				m_bin3;

	// 'm_asynchPulseSendOrder' controls how the pulses from different stations are being sent
	// 0 - no asynch signal  (pulses of both stations are triggered at the same time)
	// 1 - Station #1 sends pulse first, 
	// 2 or other value - Station #2 sends the pulse first
	int						m_asynchPulseSendOrder; 

	int32_t					m_pulseWidth;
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

};


IsmecaTurretEmulator::IsmecaTurretEmulator()
	: m_inpEOT_SHIFT_ACK(INVALID_TASK)
	, m_inpBIN_1(INVALID_TASK)
	, m_inpBIN_3(INVALID_TASK)
	, m_outpALL(INVALID_TASK)
	, m_outpStation1(INVALID_TASK)
	, m_outpStation2(INVALID_TASK)
	, m_asynchPulseSendOrder(0)
	, m_pulseWidth(5)
	, m_currState(IsmecaTurretEmulator::IDLE)
	, m_maskSitesTesting(0)
	, m_maskInput(0x0507)
	, m_testCount(1)
	, m_maxTests(1000000)
	, m_conioBuffer(NULL)
{
//	Init();
	int n = 12;
	while(n--)
	{
		m_valRing[n] = 0;
	}
	m_curRingPos = 0;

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
	m_asynchPulseSendOrder = 1;

	// TODO: make configurable too
	m_printToConsol = true;
}


bool IsmecaTurretEmulator::Init ()
{
	// If console output (TODO: Make configurable from command line argumentss)
	// m_conioBuffer = new char[80];

	if(!CreateTasks())
		return false;

	return true;
}


bool IsmecaTurretEmulator::CreateTasks()
{
	// Input: SHIFT_ACK and EOT
	m_strEOT_ShACK_channels = "Dev1/port0/line0:2,Dev1/port11/line0:2";
	if(!(ProcessDAQ(DAQmxCreateTask("Input", &m_inpEOT_SHIFT_ACK), "Creating input task failed")
		&&  ProcessDAQ(DAQmxCreateDIChan(m_inpEOT_SHIFT_ACK, m_strEOT_ShACK_channels, "ShACK_EOT", DAQmx_Val_ChanForAllLines), "Creating channels for INPUT task failed")))
	{
		OutputError();
		return false;
	}

	// Input: Bin1
	if(!(ProcessDAQ(DAQmxCreateTask("InputBIN1", &m_inpBIN_1), "Creating input task BIN1 failed")
		&&  ProcessDAQ(DAQmxCreateDIChan(m_inpBIN_1, "Dev1/port4", "BIN1", DAQmx_Val_ChanForAllLines), "Creating channels for BIN1 task failed")))
	{
		DAQmxClearTask(m_inpEOT_SHIFT_ACK);
		m_inpEOT_SHIFT_ACK = INVALID_TASK;

		OutputError();
		return false;
	}

	// Input: Bin3
	if(!(ProcessDAQ(DAQmxCreateTask("InputBIN3", &m_inpBIN_3), "Creating input task BIN3 failed")
		&&  ProcessDAQ(DAQmxCreateDIChan(m_inpBIN_3, "Dev1/port1", "BIN3", DAQmx_Val_ChanForAllLines), "Creating channels for BIN3 task failed")))
	{
		DAQmxClearTask(m_inpEOT_SHIFT_ACK);
		DAQmxClearTask(m_inpBIN_1);
		m_inpEOT_SHIFT_ACK = INVALID_TASK;
		m_inpBIN_1 = INVALID_TASK;

		OutputError();
		return false;
	}

	if(m_asynchPulseSendOrder)
	{
		if(!(ProcessDAQ(DAQmxCreateTask("STATION_1", &m_outpStation1), "Creating STATION_1 task failed")
			&&  ProcessDAQ(DAQmxCreateDOChan(m_outpStation1, "Dev1/port2/line0,Dev1/port9/line0,Dev1/port10/line0", "OUTPUT STATION 1", DAQmx_Val_ChanForAllLines), "Creating channels for SHIFT1 task failed")))
		{
			DAQmxClearTask(m_inpEOT_SHIFT_ACK);
			DAQmxClearTask(m_inpBIN_1);
			DAQmxClearTask(m_inpBIN_3);
			m_inpEOT_SHIFT_ACK = INVALID_TASK;
			m_inpBIN_1 = INVALID_TASK;
			m_inpBIN_3 = INVALID_TASK;

			OutputError();
			return false;
		}

		if(!(ProcessDAQ(DAQmxCreateTask("STATION_2", &m_outpStation2), "Creating STATION_2 task failed")
			&&  ProcessDAQ(DAQmxCreateDOChan(m_outpStation2, "Dev1/port2/line2,Dev1/port9/line2,Dev1/port10/line2", "OUTPUT STATION 2", DAQmx_Val_ChanForAllLines), "Creating channels for SHIFT1 task failed")))
		{
			DAQmxClearTask(m_inpEOT_SHIFT_ACK);
			DAQmxClearTask(m_inpBIN_1);
			DAQmxClearTask(m_inpBIN_3);
			DAQmxClearTask(m_outpStation1);
			m_inpEOT_SHIFT_ACK = INVALID_TASK;
			m_inpBIN_1 = INVALID_TASK;
			m_inpBIN_3 = INVALID_TASK;
			m_outpStation1 = INVALID_TASK;

			OutputError();
			return false;
		}
	}
	else
	{
		// Output: Shift, QAretest, Sites ready
		if(!(ProcessDAQ(DAQmxCreateTask("OutputAll", &m_outpALL), "Creating OUTPUT_ALL task failed")
			&&  ProcessDAQ(DAQmxCreateDOChan(m_outpALL, "Dev1/port2/line0:2,Dev1/port9/line0:2,Dev1/port10/line0:2", "OUTPUT RANGE", DAQmx_Val_ChanForAllLines), "Creating channels for OUTPUT_ALL task failed")))
	//		&&  ProcessDAQ(DAQmxCreateDOChan(m_outpALL, "Dev1/port10/line0,Dev1/port9/line0:2,Dev1/port2/line0:2", "OUTPUT RANGE", DAQmx_Val_ChanForAllLines), "Creating channels for OUTPUT_ALL task failed")))
		{
			DAQmxClearTask(m_inpEOT_SHIFT_ACK);
			DAQmxClearTask(m_inpBIN_1);
			DAQmxClearTask(m_inpBIN_3);
			m_inpEOT_SHIFT_ACK = INVALID_TASK;
			m_inpBIN_1 = INVALID_TASK;
			m_inpBIN_3 = INVALID_TASK;

			OutputError();
			return false;
		}
	}


	// Register edge detection

	DAQmxSetBufInputBufSize(m_inpEOT_SHIFT_ACK, 3);
	double pulseWidth = 2e-6;
    if(!ProcessDAQ(DAQmxSetDIDigFltrMinPulseWidth(m_inpEOT_SHIFT_ACK, "", pulseWidth), "Can not set pulse width"))
	{
		OutputError();
		return false;
	}
    if(!ProcessDAQ(DAQmxSetDIDigFltrEnable(m_inpEOT_SHIFT_ACK, "", 1), "Can not enable filters"))
	{
		OutputError();
		return false;
	}
    if(!ProcessDAQ(DAQmxSetDIDigFltrMinPulseWidth(m_inpBIN_1, "", pulseWidth), "Can not set pulse width"))
	{
		OutputError();
		return false;
	}
    if(!ProcessDAQ(DAQmxSetDIDigFltrEnable(m_inpBIN_1, "", 1), "Can not enable filters"))
	{
		OutputError();
		return false;
	}
    if(!ProcessDAQ(DAQmxSetDIDigFltrMinPulseWidth(m_inpBIN_3, "", pulseWidth), "Can not set pulse width"))
	{
		OutputError();
		return false;
	}
    if(!ProcessDAQ(DAQmxSetDIDigFltrEnable(m_inpBIN_1, "", 3), "Can not enable filters"))
	{
		OutputError();
		return false;
	}

	if(!(ProcessDAQ(DAQmxSetSampTimingType(m_inpEOT_SHIFT_ACK, DAQmx_Val_ChangeDetection), "Timing setting error")
		&& ProcessDAQ(DAQmxCfgChangeDetectionTiming(m_inpEOT_SHIFT_ACK, m_strEOT_ShACK_channels, m_strEOT_ShACK_channels, DAQmx_Val_ContSamps, 1), "Config error for mask \"%s\"", m_strEOT_ShACK_channels)
		&& ProcessDAQ(DAQmxRegisterSignalEvent(m_inpEOT_SHIFT_ACK, DAQmx_Val_ChangeDetectionEvent, 0, IsmecaTurretEmulator::onChangeDetection, this), "Error registering")))
	{
		DAQmxClearTask(m_inpEOT_SHIFT_ACK);
		DAQmxClearTask(m_inpBIN_1);
		DAQmxClearTask(m_inpBIN_3);
		if(m_asynchPulseSendOrder)
		{
			DAQmxClearTask(m_outpStation1);
			DAQmxClearTask(m_outpStation2);
		}
		else
			DAQmxClearTask(m_outpALL);
		m_inpEOT_SHIFT_ACK = INVALID_TASK;
		m_inpBIN_1 = INVALID_TASK;
		m_inpBIN_3 = INVALID_TASK;
		m_outpALL = INVALID_TASK;
		m_outpStation1 = INVALID_TASK;
		m_outpStation2 = INVALID_TASK;

		OutputError();
		return false;
	}

	// Start Tasks

	if(!(ProcessDAQ(DAQmxStartTask(m_inpEOT_SHIFT_ACK), "Failed starting \"inpEOT_SHIFT_ACK\"")
		 && ProcessDAQ(DAQmxStartTask(m_inpBIN_1), "Failed starting \"inpBIN_1\"")
		 && ProcessDAQ(DAQmxStartTask(m_inpBIN_3), "Failed starting \"inpBIN_3\"")
		 && ((m_asynchPulseSendOrder  &&  ProcessDAQ(DAQmxStartTask(m_outpStation1), "Failed starting \"outpSTATION_1\"")  &&  ProcessDAQ(DAQmxStartTask(m_outpStation2), "Failed starting \"outpSTATION_2\""))
		     ||  (!m_asynchPulseSendOrder  &&  ProcessDAQ(DAQmxStartTask(m_outpALL), "Failed starting \"inpEOT_SHIFT_ACK\""))) ))
	{
		DAQmxClearTask(m_inpEOT_SHIFT_ACK);
		DAQmxClearTask(m_inpBIN_1);
		DAQmxClearTask(m_inpBIN_3);
		if(m_asynchPulseSendOrder)
		{
			DAQmxClearTask(m_outpStation1);
			DAQmxClearTask(m_outpStation2);
		}
		else
		{
			DAQmxClearTask(m_outpALL);
		}
		m_inpEOT_SHIFT_ACK = INVALID_TASK;
		m_inpBIN_1 = INVALID_TASK;
		m_inpBIN_3 = INVALID_TASK;
		m_outpALL = INVALID_TASK;
		m_outpStation1 = INVALID_TASK;
		m_outpStation2 = INVALID_TASK;

		DAQmxRegisterSignalEvent(m_inpEOT_SHIFT_ACK, DAQmx_Val_ChangeDetectionEvent, 0, NULL, NULL);

		OutputError();
		return false;
	}

	return true;
}


void IsmecaTurretEmulator::Clear()
{
	if(m_inpEOT_SHIFT_ACK != INVALID_TASK)
	{
		if(!(ProcessDAQ(DAQmxRegisterSignalEvent(m_inpEOT_SHIFT_ACK, DAQmx_Val_ChangeDetectionEvent, 0, NULL, NULL), "Can not unregistere edge detection")
			&&  ProcessDAQ(DAQmxStopTask(m_inpEOT_SHIFT_ACK), "Can not stop INPUT task")
			&&  ProcessDAQ(DAQmxClearTask(m_inpEOT_SHIFT_ACK), "Can not close INPUT task")))
		{
			OutputError();
		}
		m_inpEOT_SHIFT_ACK = INVALID_TASK;
	}

	if(m_inpBIN_1 != INVALID_TASK)
	{
		if(!(ProcessDAQ(DAQmxStopTask(m_inpBIN_1), "Can not stop BIN1 task")
			&&  ProcessDAQ(DAQmxClearTask(m_inpBIN_1), "Can not close BIN1 task")))
		{
			OutputError();
		}
		m_inpBIN_1 = INVALID_TASK;
	}

	if(m_inpBIN_3 != INVALID_TASK)
	{
		if(!(ProcessDAQ(DAQmxStopTask(m_inpBIN_3), "Can not stop BIN3 task")
			&&  ProcessDAQ(DAQmxClearTask(m_inpBIN_3), "Can not close BIN3 task")))
		{
			OutputError();
		}
		m_inpBIN_3 = INVALID_TASK;
	}

	if(m_outpALL != INVALID_TASK)
	{
		if(!(ProcessDAQ(DAQmxStopTask(m_outpALL), "Can not stop OUTPUT_ALL task")
			&&  ProcessDAQ(DAQmxClearTask(m_outpALL), "Can not close OUTPUT_ALL task")))
		{
			OutputError();
		}
		m_outpALL = INVALID_TASK;
	}

	if(m_outpStation1 != INVALID_TASK)
	{
		if(!(ProcessDAQ(DAQmxStopTask(m_outpStation1), "Can not stop OUTPUT STATION 1 task")
			&&  ProcessDAQ(DAQmxClearTask(m_outpStation1), "Can not close OUTPUT_STATION 1 task")))
		{
			OutputError();
		}
		m_outpALL = INVALID_TASK;
	}

	delete[] m_conioBuffer;
}


bool IsmecaTurretEmulator::GetAnswer(uInt32* pValue)
{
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

	return true;
}


bool IsmecaTurretEmulator::SendShiftPulse()
{
	uInt32 val = 0x050000;
	int32 numRead = 0;


	if(0 == m_asynchPulseSendOrder)
	{
		val = 0x050000;
		val = ~val;

		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not send SHIFT signal"))
		{
			OutputError();
			return false;
		}

		m_currState = IsmecaTurretEmulator::SHIFTED;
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

		m_currState = IsmecaTurretEmulator::SHIFTED;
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

		m_currState = IsmecaTurretEmulator::SHIFTED;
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


bool IsmecaTurretEmulator::SendShift(bool bRepeatUntillAnswered)
{
	m_bin1.Clear();
	m_bin3.Clear();

	do
	{
		if(!SendShiftPulse())
			return false;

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
}


bool IsmecaTurretEmulator::SendSOTPulse(uInt32 sites)
{
	uInt32 val = ~sites;
	int32 numRead = 0;

	if(0 == m_asynchPulseSendOrder)
	{
		// Start pulse
		val = ~sites;

		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse"))
		{
			OutputError();
			return false;
		}

		// Wait...
		m_currState = (m_currState = IsmecaTurretEmulator::SHIFTED  ?  IsmecaTurretEmulator::TESTING : IsmecaTurretEmulator::RETESTING);
		_SLEEP_MSEC_(5);

		// End pulse
		val = 0;
		val = ~val;
		if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpALL, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Ending SOT pulse failed."))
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
			val = 0x000001;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}

			if(sites & 0x04)
				DelayAsyncSignals();
		}

		if(sites & 0x04)
		{
			val = 0x000004;
			val = ~val;
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 2)"))
			{
				OutputError();
				return false;
			}
		}

		// Wait...
		m_currState = (m_currState = IsmecaTurretEmulator::SHIFTED  ?  IsmecaTurretEmulator::TESTING : IsmecaTurretEmulator::RETESTING);
		_SLEEP_MSEC_(5);

		// End pulse
		if(sites & 0x01)
		{
			val = 0;
			val = ~val;

			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 1)"))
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
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 2)"))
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
			val = 0x000004;
			val = ~val;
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
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation1, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not start SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}

		// Wait...
		m_currState = (m_currState = IsmecaTurretEmulator::SHIFTED  ?  IsmecaTurretEmulator::TESTING : IsmecaTurretEmulator::RETESTING);
		_SLEEP_MSEC_(5);

		// End pulse
		if(sites & 0x04)
		{
			val = 0;
			val = ~val;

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
			if(!ProcessDAQ(DAQmxWriteDigitalU32(m_outpStation2, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &val, &numRead, NULL), "Can not end SOT pulse (STATION 1)"))
			{
				OutputError();
				return false;
			}
		}
	}

	return true;
}


bool IsmecaTurretEmulator::SendSOT(uInt32 sites)
{
	m_bin1.Clear();
	m_bin3.Clear();

	if(!SendSOTPulse(sites))
	{
		return false;
	}

	// Set sites mask to match EOT
	m_maskSitesTesting = (sites & 0x05);

	if(m_printToConsol)
	{
		if(NULL == m_conioBuffer)
		{
			printf("\n%d.  Send %s 0x%x :  ", m_testCount, (m_currState == IsmecaTurretEmulator::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
		}
		else
		{
			sprintf(m_conioBuffer, "\r%d.  Send %s 0x%x :  ", m_testCount, (m_currState == IsmecaTurretEmulator::TESTING ? "SOT" : "RETEST"), (int)m_maskSitesTesting);
			PutRunningString();
		}
	}

	return (0 >= WaitForAllBins(0));
}


bool IsmecaTurretEmulator::SendQAretestPulse(uInt32 sites)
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
		m_currState = IsmecaTurretEmulator::QARETESTING;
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
		m_currState = IsmecaTurretEmulator::QARETESTING;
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
		m_currState = IsmecaTurretEmulator::QARETESTING;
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


bool IsmecaTurretEmulator::SendQAretest(uInt32 sites)
{
	m_bin1.Clear();
	m_bin3.Clear();

	if(m_currState == IsmecaTurretEmulator::SHIFTED)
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
}


uInt32 IsmecaTurretEmulator::GetNextSignalFromTester(int timeout)
{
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

	return val;
}


int IsmecaTurretEmulator::WaitForAllBins(int timeout)
{
	unsigned int maskBinsReceived = 0;

	_SLEEP_MSEC_(5);
	while((maskBinsReceived & 0x05) != m_maskSitesTesting)
	{
		uInt32 inputSignal = GetNextSignalFromTester(m_SOTtimeout);

		if(inputSignal == 0)
		{
			if(timeout > 0   &&  --timeout == 0)
			{
				fprintf(stderr, "\nATTENTION! Receiving information for all bins timed out.\n");
				return -1;
			}

			_SLEEP_MSEC_(5);

			continue;
		}

		if(0 == (inputSignal & 0x07)   ||   0 != (inputSignal & 0xfffff8))
			fprintf(stderr, "\nATTENTION! Ivalid signal received (0x%x) while expecting EOT (0x0007 masked).\n", (int)inputSignal);

		maskBinsReceived |= inputSignal;

		if(inputSignal & 0x01)
		{
			if(!m_bin1.IsSet())
			{
				fprintf(stderr, "\nATTENTION! EOT for BIN #1 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
				{
					printf(" Bin1 - 0x%x,", (int)m_bin1.value);
				}
				else
				{
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin1 - 0x%x,", (int)m_bin1.value);
				}
			}
		}

		if(m_printToConsol   &&   (inputSignal & 0x02))
		{
			// Bin value for the site 2 is ignored (empty station)
			if(NULL == m_conioBuffer)
			{
				printf(" [Bin2],", (int)m_bin1.value);
			}
			else
			{
				sprintf(m_conioBuffer + strlen(m_conioBuffer), " [Bin2],", (int)m_bin1.value);
			}
		}

		if(inputSignal & 0x04)
		{
			if(!m_bin3.IsSet())
			{
				fprintf(stderr, "\nATTENTION! EOT for BIN #3 received, but the value is not!\n");
				return -1;
			}

			if(m_printToConsol)
			{
				if(NULL == m_conioBuffer)
					printf(" Bin3 - 0x%x,", (int)m_bin3.value);
				else
					sprintf(m_conioBuffer + strlen(m_conioBuffer), " Bin3 - 0x%x,", (int)m_bin3.value);
			}
		}

		if(m_printToConsol   &&  NULL != m_conioBuffer)
			PutRunningString();
	}

	m_maskSitesTesting = 0;
	m_currState = IsmecaTurretEmulator::IDLE;
	++m_testCount;

	return 0;
}


int IsmecaTurretEmulator::Start()
{
	// Start by sending Shift signals while we get the answer from a tester (curi).
	if(!SendShift(true))
		return -1;

	printf("\nTester detected. Starting...\n");

	// Send SOT for site 1
	if(!SendShift(false))
		return -1;
	if(!SendSOT(0x01))
		return -1;

	// Send another SOT for site 1 (first device is now at site 2 - empty position)
	if(!SendShift(false))
		return -1;
	if(!SendSOT(0x01))
		return -1;

	// Start loop with both stations containing devices
	int QAretestNdx = 0;
	while(m_testCount < m_maxTests)
	{
		if(!SendShift(false))
			return -1;
		if(!SendSOT(0x05))
			return -1;

		// QA retest handling
		if(0 < QAretestNdx)
		{
			// Track QA retesting the device started QA retest on station 1 (skip position 2 and continue QA retest on position 3)
			if(++QAretestNdx > 2)
			{
				QAretestNdx = 0;
				if(!SendQAretest(0x04))
					return -1;
			}
		}
		else if(0 == (m_testCount % 10))
		{
			// Start QA retest on a device on Staton 1
			QAretestNdx = 1;
			if(!SendQAretest(0x01))
				return -1;
		}

		// Retest every 55 test (just to test a retest feature)
		if(0 == (m_testCount % 55))
		{
			// Retest is done on last station only (because only it has access to all instruments)
			if(!SendSOT(0x04))
				return -1;
		}
	}

	// Ending sequence

	if(!SendShift(false))
		return -1;
	// Two devices left
	if(!SendSOT(0x04))
		return -1;

	if(!SendShift(false))
		return -1;
	// One (last) device left
	if(!SendSOT(0x04))
		return -1;

	if(!SendShift(false))
		return -1;
	// No device left

	if(!SendShift(false))
		return -1;

	if(!SendShift(false))
		return -1;

	return 0;
}


void IsmecaTurretEmulator::PutRunningString()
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

int32 CVICALLBACK IsmecaTurretEmulator::onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData)
{
	IsmecaTurretEmulator* ptr = (IsmecaTurretEmulator*)callbackData;

	uInt16 value = 0;
	static uInt16 prevValue = ~value;
	int32 numRead;

	if(0 <= DAQmxReadDigitalU16(ptr->m_inpEOT_SHIFT_ACK, 1, 0.001, DAQmx_Val_GroupByChannel, &value, 1, &numRead, NULL))
	{
		if(value != prevValue)  // sometimes it was observed getting two events on a same single signal (if buffer size > 1). This is to handle that and ignore second call
		{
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
					if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_1, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
					{
						binValue = ~binValue;
						
						ptr->m_bin1.Set(binValue);
					}
				}

				// Bin3
				if(value & 0x4)
				{
					if(0 <= DAQmxReadDigitalU8(ptr->m_inpBIN_3, 1, 0.001, DAQmx_Val_GroupByChannel, &binValue, 1, &numRead, NULL))
					{
						binValue = ~binValue;
						
						ptr->m_bin3.Set(binValue);
					}
				}

				if(++(ptr->m_curRingPos) >= 12)
					ptr->m_curRingPos = 0;

				ptr->m_valRing[ptr->m_curRingPos] = value;
//				m_values.insert(m_values.begin(), value);
			}
		}
	}


	return 0;
}


void IsmecaTurretEmulator::DelayAsyncSignals()
{
static _timeb _t;
_ftime(&_t);
unsigned int start = (unsigned int)_t.millitm;

	// This makes almost 1 ms (empirically tested)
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
diff += 1;
}


int StartIsmecaTurret()
{
	IsmecaTurretEmulator handler;
	if(handler.Init()
		&& handler.Start())
	{
		handler.Clear();
		return 0;
	}

	return -1;
}
