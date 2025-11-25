#ifndef	TASK_MULTIWAVE_DC_DIAG_H
#define	TASK_MULTIWAVE_DC_DIAG_H

#include "CMultiWaveDiagTools.h"
#include "system/include/API/CSCMultiWaveSin.h"
#include "system/src/multiWaveEight/type/CSCMultiWaveTypeAlarm.h"

// dc lf awg baseline test

class MultiWaveDCLFAwgBaselineTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCLFAwgBaselineTest()
			{
			}
			
			~MultiWaveDCLFAwgBaselineTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
	private:
		int    m_breakEnablePar;
			
};

// dc hf awg baseline test

class MultiWaveDCHFAwgBaselineTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCHFAwgBaselineTest()
			{
			}
			
			~MultiWaveDCHFAwgBaselineTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
	private:
		int    m_breakEnablePar;
			
};

// dc lf awg test

class MultiWaveDCLFAwgTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCLFAwgTest()
			{
			}
			
			~MultiWaveDCLFAwgTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
	
	private:
	
			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int    m_breakEnablePar;
			
			
};

// dc hf awg test

class MultiWaveDCHFAwgTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCHFAwgTest()
			{
			}
			
			~MultiWaveDCHFAwgTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
			
	private:
	
			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int    m_breakEnablePar;
				
};

// dc lf adc test

class MultiWaveDCLFAdcTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCLFAdcTest()
			{
			}
			
			~MultiWaveDCLFAdcTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
	
	private:
	
			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int    m_breakEnablePar;
			
};

// dc hf adc test

class MultiWaveDCHFAdcTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCHFAdcTest()
			{
			}

			~MultiWaveDCHFAdcTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int    m_breakEnablePar;

};


class MultiWaveAC_HFTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_HFTest()
			{
			}

			~MultiWaveAC_HFTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_breakEnablePar;
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
};


class MultiWaveAC_LFTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_LFTest()
			{
			}

			~MultiWaveAC_LFTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_breakEnablePar;
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
};


class MultiWaveAC_LF_ArbTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_LF_ArbTest()
			{
			}

			~MultiWaveAC_LF_ArbTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_breakEnablePar;
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
};

class MultiWaveAC_HF_ArbTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_HF_ArbTest()
			{
			}

			~MultiWaveAC_HF_ArbTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_breakEnablePar;
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
};





class MultiWaveAC_LF_AWG_filterTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_LF_AWG_filterTest()
			{
				m_seed = 1;
			}

			~MultiWaveAC_LF_AWG_filterTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
			unsigned int m_seed;
};



class MultiWaveAC_HF_AWG_filterTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_HF_AWG_filterTest()
			{
				m_seed = 1;
			}

			~MultiWaveAC_HF_AWG_filterTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			CSC::DMD::CSCRunStatus wait4Digitizer( signed int signals );
			int m_extAcLoopBackPar;
			int m_storeWavesPar;
			unsigned int m_seed;
};




class MultiWaveDCHFAdcDriftTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCHFAdcDriftTest()
			{
			}

			~MultiWaveDCHFAdcDriftTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

	private:

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);

};

class MultiWaveDCLFAdcDriftTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCLFAdcDriftTest()
			{
			}

			~MultiWaveDCLFAdcDriftTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

	private:

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);

};


class MultiWaveDCHFAdcImpTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDCHFAdcImpTest()
			{
			}

			~MultiWaveDCHFAdcImpTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int    m_breakEnablePar;

};



class MultiWaveAC_HF_SquareTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveAC_HF_SquareTest()
			{
			}

			~MultiWaveAC_HF_SquareTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

	private:

			void setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			int m_extAcLoopBackPar;

};





#endif
