#ifndef ___BOOTPROM_HXX
#define ___BOOTPROM_HXX "@(#) 1/4/94 8.4 BootProm.hxx LTX"

typedef struct GCSR_Register {
	unsigned int GCSRID;		/* 100 */
	unsigned int GCSRControl;	/* 102 */
	unsigned int GPControl0;	/* 104 */
	unsigned int GPControl1;	/* 106 */
	unsigned int GPControl2;	/* 108 */
	unsigned int GPControl3;	/* 10A */
	unsigned int GPControl4;	/* 10C */
	unsigned int GPControl5;	/* 10E */
} GCSR_Register;


typedef struct {
	unsigned long Slave1;	 	/* 00 */
	unsigned long Slave2;		/* 04 */
	unsigned long SlaveTrans1;	/* 08 */
	unsigned long SlaveTrans2;	/* 0C */
	unsigned long SlaveControl;	/* 10 */
	unsigned long Master1;
	unsigned long Master2;
	unsigned long Master3;
	unsigned long Master4;		/* 20 */
	unsigned long MasterTrans4;
	unsigned long MasterControl;
	unsigned long Control;
	unsigned long Control2;		/* 30 */
	unsigned long DMACControl;
	unsigned long DMALocalAddress;
	unsigned long DMAVMEAddress;
	unsigned long DMAByteCnt;	/* 40 */
	unsigned long DMATableAddr;	/* 44 */
	unsigned long MiscControl; /* interrupter */
	unsigned long DMATimeControl; 	/* 4C */
	unsigned long Timer1Compare;	/* 50 */
	unsigned long Timer1Counter;
	unsigned long Timer2Compare;
	unsigned long Timer2Counter;
	unsigned long BoardControl;	/* 60 */
	unsigned long PreScaler;
	unsigned long LocalInterStatus;
	unsigned long LocalInterEnable;
	unsigned long SoftwareInterSet;	/* 70 */
	unsigned long InterClear;
	unsigned long InterLevel1;
	unsigned long InterLevel2;
	unsigned long InterLevel3;	/* 80 */
	unsigned long InterLevel4;	/* 84 */
	unsigned long IOControl;	/* 88 */
	unsigned long Filler;		/* 8C */
	unsigned long FillerA0;		/* A0 */
	unsigned long FillerA4;		/* A4 */
	unsigned long FillerA8;		/* A8 */
	unsigned long FillerAC;		/* AC */
	unsigned long FillerB0;		/* B0 */
	unsigned long FillerB4;		/* B4 */
	unsigned long FillerB8;		/* B8 */
	unsigned long FillerBC;		/* BC */
	unsigned long FillerC0;		/* C0 */
	unsigned long FillerC4;		/* C4 */
	unsigned long FillerC8;		/* C8 */
	unsigned long FillerCC;		/* CC */
	unsigned long FillerD0;		/* D0 */
	unsigned long FillerD4;		/* D4 */
	unsigned long FillerD8;		/* D8 */
	unsigned long FillerDC;		/* DC */
	unsigned long FillerE0;		/* E0 */
	unsigned long FillerE4;		/* E4 */
	unsigned long FillerE8;		/* E8 */
	unsigned long FillerEC;		/* EC */
	unsigned long FillerF0;		/* F0 */
	unsigned long FillerF4;		/* F4 */
	unsigned long FillerF8;		/* F8 */
	unsigned long FillerFC;		/* FC */
	GCSR_Register GCSR;		/* 100 */
} VMEChip2Register;
	

typedef struct {
	unsigned long Control;		/* 00 */
	unsigned long Compare1;		/* 04 */
	unsigned long Counter1;		/* 08 */
	unsigned long Compare2;		/* 0C */
	unsigned long Counter2;		/* 10 */
	unsigned long CounterControl;	/* 14 */
	unsigned long IntControl;	/* 18 */
	unsigned char SCCstatus;	/* 1C */
	unsigned char SCCmodem;		/* 1D */
	unsigned char SCCtrans;		/* 1E */
	unsigned char SCCreceive;	/* 1F */
	unsigned char Fill1;		/* 20 */
	unsigned char Fill2;		/* 21 */
	unsigned char Fill3;		/* 22 */
	unsigned char ModemIACK;	/* 23 */
	unsigned char Fill4;		/* 24 */
	unsigned char TransIACK;	/* 25 */
	unsigned char Fill5;		/* 26 */
	unsigned char RecIACK;		/* 27 */
	
} PCCchip2Register;


typedef struct {
	unsigned long Control;		/* 00 */
	unsigned long InterruptControl;	/* 04 */
	unsigned long InterruptLevel;	/* 08 */
	unsigned long Filler;		/* 0C */
	unsigned long RequestControl;	/* 10 */
	unsigned long TimerControl;	/* 14 */
	unsigned long Slave1;		/* 18 */
	unsigned long Slave1Control;	/* 1C */
	unsigned long Slave2;		/* 20 */
	unsigned long Slave2Control;	/* 24 */
	unsigned long Slave3; 		/* 28 */
	unsigned long Slave3Control;	/* 2C */
	unsigned long Slave4;		/* 30 */
	unsigned long Slave4Control;	/* 34 */
} VSBchip2Register;

typedef struct {
	unsigned long EVSB_Attention;	/* 00 */
	unsigned long TAS;		/* 04 */
	unsigned long GPR1;		/* 08 */
	unsigned long GPR2;		/* 0C */
	unsigned long VSBError;		/* 10 */
	unsigned long VSBInter;		/* 14 */
	unsigned long Slave1;		/* 18 */
	unsigned long Slave1Control;	/* 1C */
	unsigned long Slave2;		/* 20 */
	unsigned long Slave2Control;	/* 24 */
	unsigned long Filler;		/* 28 */
	unsigned long ErrorAddress;	/* 2C */
} VSBchip2BCSRRegister;

typedef struct { /* keep this in a 4 byte fill */
	unsigned char ConfigData[2048];	/* used for tpa_server configuration data */
	unsigned long NumberOfBootProm;	/* number of times the bootprom have been reprogrammed into Flash */
	unsigned char LastDate[8];	/* last date the BootProm been programmed */
	unsigned char ErrorIndex;	/* keep track of number of errors */
	unsigned long ErrorDate[16];	/* dates of the error */
	unsigned char ErrorCode[16];	/* error codes *
	unsigned long LastState[24];	/* state of the last Error message */
} SRAM_ConfMemory;

typedef struct {
	unsigned char Version[12];	/* Version number of the BootProm */
	SRAM_ConfMemory ConfMemory;
	unsigned long CheckSum;
} SRAM_Memory;
	

extern PCCchip2Register *PCCchip2Ptr;	/* resource pointers -- see Configuration.cxx */
extern VMEChip2Register *VMEChip2Ptr;
extern VSBchip2Register *VSBchip2Ptr;
extern SRAM_Memory	*SRAM_MemoryPtr;
extern SRAM_ConfMemory 	*SRAM_ConfMemoryPtr;


extern volatile int 		TimerTickFlag; 	/* Set if usleep is running */
extern volatile int		CLK1_Flag;	/* Set to 1 if the delay timer is up */
extern volatile unsigned long	SYSTEM_count;  	/* System timer counter number of 100ms  */
extern volatile int		BusErrorFlag;	/* Set to 1, if during memory_peek, a bus error occured */
extern volatile int		control_c_flag;
extern volatile unsigned long	go_address;
extern char			BootBanner[];
extern unsigned long		bad_server_vector;
extern unsigned long		boot_routine_addr;
extern const char		BootPromRelease[];

#define SRAM_CHECKSUM (CheckSum((unsigned long *) SRAM_ConfMemoryPtr, ((sizeof(SRAM_ConfMemory))/4)))


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

void SetupCache(int flag);
int  GotInterrupt();
int HaveINCHRW();
unsigned int sleep(unsigned int sec);
void usleep(unsigned int usec);
void ConfigBoard(int slot);
void unConfigBoard();
void DisplayConfig();

void ConfigVMEChip2(int slot);
void unConfigVMEChip2();

void ConfigPCCchip2();
void unConfigPCCchip2();

void ConfigVSBchip2();
void unConfigVSBchip2();

int GetVMESlot();
unsigned long CheckSum( unsigned long *ptr, int count);
unsigned long CheckSRAM();
void top_of_screen();
int memory_peek(void *ptr);
void reset_mux();
void boot_reset();
void SetBusErrorInterrupt();
void ResetBusErrorInterrupt();
void boot_reset();
void do_control_c();
void do_call(unsigned long addr);
void SetupBoot();
void YellowLED_Off();
void YellowLED_On();
void BlinkYellowLED();
void GreenLED_Off();
void GreenLED_On();
void BlinkGreenLED();
void DumpString(char *str);

#ifdef __cplusplus
};
#endif /* __cplusplus */
#include  <stdlib.h>

#define VMEChip2Ptr ( (VMEChip2Register *)    0xFFF40000ul )
#define PCCchip2Ptr ( (PCCchip2Register *)    0xFFF42000ul )
#define SRAM_MemoryPtr   ( (SRAM_Memory *)         0xFFFC0000ul )
#define SRAM_ConfMemoryPtr   ( (SRAM_ConfMemory *)         &(SRAM_MemoryPtr->ConfMemory))
#define VSBchip2Ptr  ( (VSBchip2Register *)    0xFFF41000ul )
#define VSBchip2BCSRPtr  ( (VSBchip2BCSRRegister *) 0xFFF41100ul )


#endif /* ___BOOTPROM_HXX */
