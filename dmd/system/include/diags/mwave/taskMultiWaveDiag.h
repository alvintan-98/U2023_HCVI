#ifndef	TASK_MULTIWAVE_DIAG_H
#define	TASK_MULTIWAVE_DIAG_H

#include "CMultiWaveDiagTools.h"
#include "system/include/API/CSCMultiWaveSin.h"
#include "system/src/multiWaveEight/type/CSCMultiWaveTypeAlarm.h"
 
class MultiWaveTestVersion : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveTestVersion()
			{
			}
			~MultiWaveTestVersion()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
};

class MultiWaveTestBlockXfer : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
		MultiWaveTestBlockXfer()
		{
		}
		~MultiWaveTestBlockXfer()
		{
		}
	
			// Overrided:
		virtual void registerTask();
		virtual bool test();
};

class MultiWaveTestSupply : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveTestSupply()
			{
			}
			~MultiWaveTestSupply()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
};

class MultiWaveTestFaultSupply : public CSCMultiWaveTaskBase
{
	public:
			// Construction/destruction
			MultiWaveTestFaultSupply()
			{
			}
			~MultiWaveTestFaultSupply()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
};

// sram test

class MultiWaveSRAMTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveSRAMTest()
			{
			}
			
			~MultiWaveSRAMTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
};

// sram test

class MultiWaveTempSensor : public CSCMultiWaveTaskBase
{
	public:	MultiWaveTempSensor()
			{
			}
			
			~MultiWaveTempSensor()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			
};

// eeprom test

class MultiWaveEEPROMTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveEEPROMTest()
			{
				m_seed = 1;
			}
			
			~MultiWaveEEPROMTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			
			unsigned int m_seed;
			
};

// eeprom test

class MultiWaveClockLockingTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveClockLockingTest()
			{
			}
			
			~MultiWaveClockLockingTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			
};

// eeprom test

class MultiWavePMUNormalTest : public CSCMultiWaveTaskBase
{
	public:	MultiWavePMUNormalTest()
			{
			}
			
			~MultiWavePMUNormalTest()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			virtual void UpdateCharParams();
	private:
		int    m_breakEnablePar;
			
};

class MultiWaveReadKGrade : public CSCMultiWaveTaskBase
{
	public:	MultiWaveReadKGrade()
			{
			}
			
			~MultiWaveReadKGrade()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			
};

class MultiWaveSetKGrade : public CSCMultiWaveTaskBase
{
	public:	MultiWaveSetKGrade()
			{
			}
			
			~MultiWaveSetKGrade()
			{
			}
	
			// Overrided:
			virtual void registerTask();
			virtual bool test();
			
};

class MultiWaveClearKGrade : public CSCMultiWaveTaskBase
{
	public:	MultiWaveClearKGrade()
			{
			}

			~MultiWaveClearKGrade()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();

};


class MultiWaveLF_AWG_triggerTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveLF_AWG_triggerTest()
			{
			}

			~MultiWaveLF_AWG_triggerTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
	private :
	   		void setLineDriver( signed int line ,bool mode);
			void enableLineDriver( signed int line ,bool mode);
   			void linePulse( signed int line , double pw , bool logic);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);



};


class MultiWaveHF_AWG_triggerTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveHF_AWG_triggerTest()
			{
			}

			~MultiWaveHF_AWG_triggerTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
	private :
	   		void setLineDriver( signed int line ,bool mode);
			void enableLineDriver( signed int line ,bool mode);
   			void linePulse( signed int line , double pw , bool logic);
			void setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);

};


class MultiWaveLF_ADC_triggerTest : public CSCMultiWaveTaskBase
{
	public:	MultiWaveLF_ADC_triggerTest()
			{
			}

			~MultiWaveLF_ADC_triggerTest()
			{
			}

			// Overrided:
			virtual void registerTask();
			virtual bool test();
	private :
	   		void setLineDriver( signed int line ,bool mode);
			void enableLineDriver( signed int line ,bool mode);
   			void linePulse( signed int line , double pw , bool logic);
                        void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff);


};


class MultiWaveTestDutIO : public CSCMultiWaveTaskBase
{
  public:
   // Construction/destruction
   MultiWaveTestDutIO()
   {
   }

   ~MultiWaveTestDutIO()
   {
   }

   virtual void registerTask();
   virtual bool test();
};

class MultiWaveCleanUp : public CSCMultiWaveTaskBase
{
  public:
   // Construction/destruction
   MultiWaveCleanUp()
   {
   }

   ~MultiWaveCleanUp()
   {
   }

   virtual void registerTask();
   virtual bool test();
};

class MultiWaveCalEEPromResetToZero : public CSCMultiWaveTaskBase
{
  public:
   // Construction/destruction
   MultiWaveCalEEPromResetToZero()
   {
   }

   ~MultiWaveCalEEPromResetToZero()
   {
   }

   virtual void registerTask();
   virtual bool test();
};


class MultiWaveCalEEPRomStoreWrapper :  public CSCMultiWaveTaskBase
{
 public:

   // Construction/destruction
   MultiWaveCalEEPRomStoreWrapper()  
   {
   }

   ~MultiWaveCalEEPRomStoreWrapper()
   {
   }

   virtual void registerTask();
   virtual bool test();
   
};

class MultiWaveCalEEPRomRestoreWrapper :  public CSCMultiWaveTaskBase
{

 public:

   // Construction/destruction
   MultiWaveCalEEPRomRestoreWrapper ()
	 {
	 }

   ~MultiWaveCalEEPRomRestoreWrapper()
   {
   }

   virtual void registerTask();
   virtual  bool test();
	 

};

#endif
