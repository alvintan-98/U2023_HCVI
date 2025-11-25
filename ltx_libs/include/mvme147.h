/* The VMEchip has two groups of registers: the Local Control and
 * Status Registers (LCSR); and the Global Control and Status
 * Registers (GCSR).
 */

struct LocalControlAndStausRegisters
	{
		WORD SystemControllerConfig;
		WORD VMEbusRequesterConfig;
		WORD MasterConfig;
		WORD SlaveConfig;
		WORD TimerConfig;
		WORD SlaveAddressModifier;
		WORD MasterAddressModifier;
		WORD InterruptHandlerMask;
		WORD UtilityInterruptMask;
		WORD UtilityInteruptVector;
		WORD InterruptRequest;
		WORD VMEbusStatusID;
		WORD BussErrorStatus;
		WORD GCSRBaseAddressConfig;
	};

#define LCSR ((struct LocalControlAndStausRegisters * volatile)(0XFFFE2000))

struct GlobalControlAndStatusRegisters
	{
		WORD GlobalRegister0;
		WORD GlobalRegister1;
		WORD BoardID;
		WORD GeneralPurpose0;
		WORD GeneralPurpose1;
		WORD GeneralPurpose2;
		WORD GeneralPurpose3;
		WORD GeneralPurpose4;
	};

#define GCSR ((struct GlobalControlAndStatusRegisters * volatile)(0XFFFE2020))



