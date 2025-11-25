#pragma once
#ifndef	TASK_MULTIWAVE_CALIBRATION_DIAG_H
#define	TASK_MULTIWAVE_CALIBRATION_DIAG_H

#include "CMultiWaveDiagTools.h"
#include "system/src/multiWaveEight/type/CSCMultiWaveTypeAlarm.h"

class MultiWaveDoPmu : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveDoPmu()
			{
			}
			~MultiWaveDoPmu()
			{
			}

			// Overrided:
			bool doTest(bool);
			int    m_extAcLoopBackPar;

	private:

			double adjustPmuFIoffset(signed int loopSignal, double iRange, double resValue  );
			double adjustPmuFIgain(signed int loopSignal, double iRange, double resValue  );

};

class MultiWaveCalPmu : public MultiWaveDoPmu
{
	public:	MultiWaveCalPmu()
			{
			}

			~MultiWaveCalPmu()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

};

class MultiWaveTestPmu : public MultiWaveDoPmu
{
	public:	MultiWaveTestPmu()
			{
			}

			~MultiWaveTestPmu()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();

};

// lf awg

class MultiWaveDoLfAwg : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveDoLfAwg()
			{
			}
			~MultiWaveDoLfAwg()
			{
			}

			bool doTest(bool);

	private:
	                 double measVoltage(signed int loopSignal, double wTime);
			 double adjustLfAwgBasePoffset(signed int loopSignal, double initValue);
			 double adjustLfAwgBaseNoffset(signed int loopSignal, double initValue);
			 double adjustLfAwgGain(signed int loopSignal, double range , CSCMultiWaveArbitraryWave  *sinAwgWave, double initValue);
			 void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			 void updateLfAwgOutput(signed int loopSignal, CSCMultiWaveArbitraryWave  *arbAwgWave);
};

class MultiWaveCalLfAwg : public MultiWaveDoLfAwg
{
	public:
			// Construction/destruction
			MultiWaveCalLfAwg()
			{
			}

			~MultiWaveCalLfAwg()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

class MultiWaveTestLfAwg : public MultiWaveDoLfAwg
{
	public:
			// Construction/destruction
			MultiWaveTestLfAwg()
			{
			}

			~MultiWaveTestLfAwg()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

// hf awg

class MultiWaveDoHfAwg : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveDoHfAwg()
			{
			}
			~MultiWaveDoHfAwg()
			{
			}

			bool doTest(bool);

	private:
		         double measVoltage(signed int loopSignal, double wTime);
			 double adjustHfAwgBasePoffset(signed int loopSignal, double initValue );
			 double adjustHfAwgBaseNoffset(signed int loopSignal, double initValue);
			 double adjustHfAwgGain(signed int loopSignal, double range , CSCMultiWaveArbitraryWave  *sinAwgWave, double initValue);
			 void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			 void updateHfAwgOutput(signed int loopSignal, CSCMultiWaveArbitraryWave  *arbAwgWave);

};

class MultiWaveCalHfAwg : public MultiWaveDoHfAwg
{
	public:
			// Construction/destruction
			MultiWaveCalHfAwg()
			{
			}

			~MultiWaveCalHfAwg()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

class MultiWaveTestHfAwg : public MultiWaveDoHfAwg
{
	public:
			// Construction/destruction
			MultiWaveTestHfAwg()
			{
			}

			~MultiWaveTestHfAwg()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

class MultiWaveCalAdcDac : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveCalAdcDac()
			{
			}

			~MultiWaveCalAdcDac()
			{
			}

			void registerTask();
			bool test();

	private:
			bool memCalDacAdcOSI(int slot, int memType);

};

// lf adc

class MultiWaveDoLfAdc : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveDoLfAdc()
			{
			}

			~MultiWaveDoLfAdc()
			{
			}

			bool doTest(bool calibrate);

	private:
                        double sampleLF_DC( signed int loopSignal , CSCMultiWaveArbitraryWave  *acpWave  );
			double adjustLFADCoffset( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target );
			double adjustLFADCgain( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target );

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			void DumpReg();
};

class MultiWaveCalLfAdc : public MultiWaveDoLfAdc
{
	public:
			// Construction/destruction
			MultiWaveCalLfAdc()
			{
			}

			~MultiWaveCalLfAdc()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

class MultiWaveTestLfAdc : public MultiWaveDoLfAdc
{
	public:
			// Construction/destruction
			MultiWaveTestLfAdc()
			{
			}

			~MultiWaveTestLfAdc()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

// hf adc

class MultiWaveDoHfAdc : public CSCMultiWaveTaskBase
{
	public:	MultiWaveDoHfAdc()
			{
			}

			~MultiWaveDoHfAdc()
			{
			}

			bool doTest(bool calibrate);

	private:

			void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);
			double sampleHF_DC( signed int loopSignal , CSCMultiWaveArbitraryWave  *acpWave  );
			double adjustHFADCoffset( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target );
			double adjustHFADCgain( signed int loopSignal, double range ,CSCMultiWaveArbitraryWave  *acpWave, double target );
};

class MultiWaveCalHfAdc : public MultiWaveDoHfAdc
{
	public:
			// Construction/destruction
			MultiWaveCalHfAdc()
			{
			}

			~MultiWaveCalHfAdc()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

class MultiWaveTestHfAdc : public MultiWaveDoHfAdc
{
	public:
			// Construction/destruction
			MultiWaveTestHfAdc()
			{
			}

			~MultiWaveTestHfAdc()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

// resistor calibration

class MultiWaveResistorCal : public CSCMultiWaveTaskBase
{
	public:	MultiWaveResistorCal()
			{
			}

			~MultiWaveResistorCal()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};

// eeprom test

class MultiWaveClearCalData : public CSCMultiWaveTaskBase
{
	public:	MultiWaveClearCalData()
			{
			}

			~MultiWaveClearCalData()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};



class MultiWaveMeasAgnd : public CSCMultiWaveTaskBase
{
	public:	MultiWaveMeasAgnd()
			{
			}

			~MultiWaveMeasAgnd()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};





#endif
