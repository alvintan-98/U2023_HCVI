//
//*******************************************************************
//
//	$Workfile: DIBURegDef.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Aug 1, 2005
//
//
//             
//-------------------------------------------------------------------
//

#if !defined( __DIBU_REGDEF_H__ )
#define __DIBU_REGDEF_H__ 


namespace CSC {
    namespace Services {
	namespace Dibu {

	    // channel assignements
	    const unsigned int DIBU_FIRST_CBIT         =   0;
	    const unsigned int DIBU_LAST_CBIT          =  63;

	    const unsigned int DIBU_FIRST_POWER_SUPPLY = 128;

	    const unsigned int DIBU_POWER_SUPPLY_P5V   = DIBU_FIRST_POWER_SUPPLY;
	    const unsigned int DIBU_POWER_SUPPLY_N5V   = 129;
	    const unsigned int DIBU_POWER_SUPPLY_R5V   = 130;
	    const unsigned int DIBU_POWER_SUPPLY_P12V  = 131;
	    const unsigned int DIBU_POWER_SUPPLY_P24V  = 132;

	    const unsigned int DIBU_LAST_POWER_SUPPLY  = DIBU_POWER_SUPPLY_P24V;

	    const unsigned int DIBU_FIRST_DIB_SENSE    = 160;
	    const unsigned int DIBU_LAST_DIB_SENSE     = 160;

	    const unsigned int DIBU_FIRST_CAL_BUS      = 176;
	    const unsigned int DIBU_LAST_CAL_BUS       = 176;

	    const unsigned int DIBU_FIRST_GPIO         = 192;
	    const unsigned int DIBU_LAST_GPIO          = 199;

	    const unsigned int DIBU_FIRST_IDPROM_I2C   = 224;
	    const unsigned int DIBU_LAST_IDPROM_I2C    = 224;

	    const unsigned int DIBU_FIRST_USER_I2C     = 225;
	    const unsigned int DIBU_LAST_USER_I2C      = 225;

	    const unsigned int DIBU_FIRST_SPI          = 240;
	    const unsigned int DIBU_LAST_SPI           = 240;

	    // DPS read/write register default delay
	    const int defaultDelay = 1; // 1us                       

	    const unsigned int DibuBiJtagCsrAdrs       = 0x000090;
	    const unsigned int DibuIcJtagCsrAdrs       = 0x1C0100;

	    const unsigned int DibuBiAlarmAdrs         = 0x00098;
	    const unsigned int DibuBiAlarmBpN12v       = 1 << 0;
	    const unsigned int DibuBiAlarmBp1_8v       = 1 << 1;
	    const unsigned int DibuBiAlarmBp1_8I       = 1 << 2;
	    const unsigned int DibuBiAlarmN5v          = 1 << 3;
	    const unsigned int DibuBiAlarmBpP12v       = 1 << 4;
	    const unsigned int DibuBiAlarmBpP2_5v      = 1 << 5;
	    const unsigned int DibuBiAlarmBpP5v        = 1 << 6;
	    const unsigned int DibuBiAlarmBpP5I        = 1 << 7;
	    const unsigned int DibuBiAlarmBpP3_3I      = 1 << 8;
	    const unsigned int DibuBiAlarmBpP2_5I      = 1 << 9;
	    const unsigned int DibuBiAlarmP12v         = 1 << 10;
	    const unsigned int DibuBiAlarmP5v          = 1 << 11;
	    const unsigned int DibuBiAlarmR5v          = 1 << 12;
	    const unsigned int DibuBiAlarmEnableFault  = 1 << 13;
	    const unsigned int DibuBiAlarmGenerateFault= 1 << 14;

	    const unsigned int DibuBiModVerAdrs              = 0x000158;
	    const unsigned int DibuBiFpgaVerAdrs             = 0x000004;
	    const unsigned int DibuBiBackPlanePwrRLyCtrlAdrs = 0x0001AC;
	    const unsigned int BackPlaneRlyClose             = 0x0001;
	    const unsigned int BackPlaneRlyOpen              = 0x0000;

	    const unsigned int DibuBiI2cCtrlAdrs      = 0x000208;

	    const unsigned int DibuBiI2cCSRAdrs        = 0x000210;
	    const unsigned int DibuBiI2cTxRxAdrs       = 0x00020C;

	    const unsigned int DibuBiTrigArmAdrs       = 0x0000A0;
	    const unsigned int DibuBiUnconditionalArm  = 0x30;
	    const unsigned int DibuBiClearArm          = 0x40;
	    const unsigned int DibuBiArmOn             = 0x10;   // this has to be ored with the desired
	                                                         // trigger number

	    const unsigned int DibuBiArmedFlagMask     = 0x40; // bit to indecate if the dibu is armed
	    const unsigned int DibuBiArmMask           = 0x3F; // mask to look at the arm trigger

	    const unsigned int DibuBiTrigBackPlaneAdrs = 0x000148;
	    const unsigned int TrgBkplTristateOff      = 0x300; // allows the dibu to drive the trig lines
	    const unsigned int TrgBkplTristateOn       = 0x200; // forces the trig lines from the dibu to be tristated
	    const unsigned int DibuBiDisConnectTrigger = 0x20;
	    const unsigned int DibuBiConnectTrigger    = 0x30; // this has to be ored with the desired 
	                                                       // trigger number

	    const int DibuNotArmed                     = -2;
	    const int DibuArmOnAnyTrigger              = -1;
	    const int DibuMaxTriggerNumber             = 7;
	    const int DibuVer151maxTriggerNumber       = 9;
	    const int DibuMinTriggerNumber             = 0;

	    const unsigned int DibuIcVerAdrs           = 0x1C0000;

	    const unsigned int DibuRstdrs              = 0x1C0004;
	    const unsigned int DibuRst                 = 0x1;

	    const int          NUM_OF_LED              = 4;
	    const unsigned int DibuLedArs              = 0x1C0010;
	    const unsigned int DibuLedMask             = 0xF;

	    const unsigned int DibuDibPresentAdrs      = 0x1C0040;
	    const unsigned int DibuDibPresent          = 0x1;

	    const unsigned int DibuUtilPwrSupplyAdrs  = 0x1C0048;
	    const unsigned int DibuEnablePwrSuppP5V   = 0x003;
	    const unsigned int DibuEnablePwrSuppN5V   = 0x00C;
	    const unsigned int DibuEnablePwrSuppR5V   = 0x030;
	    const unsigned int DibuEnablePwrSupp12V   = 0xCC0;
	    const unsigned int DibuEnablePwrSupp24V   = 0x300;
	    const unsigned int DibuSetForceUtilPowerSupplyEnable = 0xC00;
	    const unsigned int DibuClearForceUtilPowerSupplyEnable = 0x800;

	    const unsigned int DibuDisablePwrSuppP5V   = 0x002;
	    const unsigned int DibuDisablePwrSuppN5V   = 0x008;
	    const unsigned int DibuDisablePwrSuppR5V   = 0x020;
	    const unsigned int DibuDisablePwrSupp12V   = 0x080;
	    const unsigned int DibuDisablePwrSupp24V   = 0x200;


	    const unsigned int DibuCalBusRlyAdrs       = 0x1C0058;
	    const unsigned int DibCalBusRlyStat        = 0x1;
	    const unsigned int DibCalBusRlyEnable      = 0x1;
	    const unsigned int DibCalBusRlyDisable     = 0x0;

	    const int          NUM_OF_STP              = 4;
	    const unsigned int DibuScopeTestPointAdrs  = 0x1C0060;
	    const unsigned int DibuStpEnable           = 0x550; // bits 10, 8, 6, 4
	    const unsigned int DibuStpDisable          = 0x000; // bits 10, 8, 6, 4
	    const unsigned int DibuStpDataMask         = 0xF;

	    const unsigned int DibuCbitCtrlAdrs        = 0x1C0080;
	    const unsigned int DibuCbitEnable          = 0x3;
	    const unsigned int DibuCbitDisable         = 0x0;

	    const int          NUM_OF_CBIT_REGS        = 4;
	    const unsigned int DibuHiHiCbitAdrs        = 0x1C0094;
	    const unsigned int DibuHiLoCbitAdrs        = 0x1C0090;
	    const unsigned int DibuLoHiCbitAdrs        = 0x1C008C;
	    const unsigned int DibuLoLoCbitAdrs        = 0x1C0088;
	    const unsigned int DibuCbitDataMask        = 0xFFFF;   // the data is only in the lower 16 bits
	    const unsigned int DibuCbitMaskOffset      = 16;       // the upper 16 bits are write enable bits

	    const unsigned int DibuHiCbitReadAdrs      = 0x1C009C;
	    const unsigned int DibuLoCbitReadAdrs      = 0x1C0098;

        const unsigned int DibuGpioAdrs            = 0x1C00A0;

	    const unsigned int DibuIcClock400StatAdrs  = 0x1C0008;
	    const unsigned int DibuIcClock400Present   = 0x1;

	    const unsigned int DibuRefClockStatAdrs    = 0x1C0070;
	    const unsigned int DibuIcClock10Present    = 0x800;



	    // back plane mezzanine registger addresses.
	    // each register is 8 bits wide.

	    // the version number registers.
	    const unsigned int BpmVersionInFoReg1Adrs  = 0x10; // the build number
	    const unsigned int BpmVersionInFoReg2Adrs  = 0x11; // the version number
	    const unsigned int BpmVersionInFoReg3Adrs  = 0x12; // the revision number

	    // the fail group registgers.
	    // There is 1 bit for each slot on the back plane.
	    // If the bit corresponding to a slot is set its sfail and pfail
	    // will be propogated to the global fail line. Else it will be 
	    // blocked. 
	    // The fail mask bit for slot 0 is bit 0 of mask1 register and
	    // The fail msak bit for slot 1 is bit 1 of mask1 register etc.
	    // ...
	    // The fail msak bit for slot 8 is bit 0 of mask2 register and
	    // The fail msak bit for slot 9 is bit 1 of mask2 register and
	    const unsigned int BpmFailMask1Adrs        = 0x13;
	    const unsigned int BpmFailMask2Adrs        = 0x14;

	    // the following set of registers, one per slot,
	    // allow the grouping of the fail lines on the back plane.
	    // There are 16 fail groups. Group 0 and group 15 are special groups.
	    // If the fail group of a solt is set to 0 then the fail signal
	    // that comes from the instrument in that slot will not be 
	    // propagated to the global fail line. The fail signals from 
	    // instrumens with the same fail group number are ored together for 
	    // a resulting global fail for that group.
	    const unsigned int BpmFailGroup0Adrs       = 0x15;
	    const unsigned int BpmFailGroup1Adrs       = 0x16;
	    const unsigned int BpmFailGroup2Adrs       = 0x17;
	    const unsigned int BpmFailGroup3Adrs       = 0x18;
	    const unsigned int BpmFailGroup4Adrs       = 0x19;
	    const unsigned int BpmFailGroup5Adrs       = 0x1A;
	    const unsigned int BpmFailGroup6Adrs       = 0x1B;
	    const unsigned int BpmFailGroup7Adrs       = 0x1C;
	    const unsigned int BpmFailGroup8Adrs       = 0x1D;
	    const unsigned int BpmFailGroup9Adrs       = 0x1E;

	    const unsigned int BpmFailTestPointAdrs    = 0x1F;

	    // registers to read the state of the fail 
	    // lines.
	    const unsigned int BpmPFail1ReadBackAdrs   = 0x20;
	    const unsigned int BpmPFail2ReadBackAdrs   = 0x21;
	    const unsigned int BpmSFail1ReadBackAdrs   = 0x22;
	    const unsigned int BpmSFail2ReadBackAdrs   = 0x23;

	    // Global Pfail and Sfail test registers.
	    // This set of registers in conjunction with 
	    // register BpmFailTestDiagAdrs are used to generate a high
	    // or a low on the global fail lines for testing purposes.
	    const unsigned int BpmPFail1TestDiagAdrs    = 0x25;
	    const unsigned int BpmPFail2TestDiagAdrs    = 0x25;
	    const unsigned int BpmSFail1TestDiagAdrs    = 0x26;
	    const unsigned int BpmSFail2TestDiagAdrs    = 0x26;

	    // If bit 0 of this register is set to 1 it will allow
	    // the bits in PFail and SFail diag register to propagte
	    // to the global fail lines.
	    const unsigned int BpmFailTestDiagAdrs      = 0x24;

	    const unsigned int BpmTriggerMaskAdrs       = 0x29;

	    // register to hold the module id 
	    const unsigned int BpmModuleIdAdrs          = 0x2A;

	    // I2C constants
	    const unsigned int DibuI2cEnable           = 0x80;
	    const unsigned int DibuI2cDisable          = 0x00;

	    const unsigned int I2C_WRITE_ADRS          = 0x00;
	    const unsigned int I2C_READ_ADRS           = 0x01;

	    // I2C command register values
	    const unsigned int I2C_CMD_START_TRANSACTION = 0x80;
	    const unsigned int I2C_CMD_STOP_TRANSACTION  = 0x40;
	    const unsigned int I2C_CMD_READ_FROM_SLAVE   = 0x20;
	    const unsigned int I2C_CMD_WRITE_TO_SLAVE    = 0x10;
	    const unsigned int I2C_CMD_ACK               = 0x01;
	    const unsigned int I2C_CMD_NACK              = 0x00;

	    // I2C status register values
	    const unsigned int I2C_STAT_ACK_MASK         = 0x80;
	    const unsigned int I2C_STAT_BUSY_MASK        = 0x40;
	    const unsigned int I2C_STAT_AL_MASK          = 0x20; // arbitration lost
	    const unsigned int I2C_STAT_TIP_MASK         = 0x02; // transfer in progress
	    const unsigned int I2C_STAT_IF_MASK          = 0x01; // interrupt flsg

	    const unsigned int I2C_STAT_ACK                      = 0x00;
	    const unsigned int I2C_STAT_NACK                     = 0x80;
	    const unsigned int I2C_STAT_ABITRATION_LOST_SET      = 0x20; // arbitration lost
	    const unsigned int I2C_STAT_TRANSFER_IN_PROGRESS_SET = 0x02; // transfer in progress
	    const unsigned int I2C_STAT_INTERRUPT_FLAG_SET       = 0x01; // transfer in progress

	    // register to check if we are in slot 9 in the new back plane
	    const unsigned int BpmInSlot9StatAdrs           = 0x01B0;
	    const unsigned int BPM_IN_SLOT_9_MASK           = 0x1;
	    const unsigned int BPM_IN_SLOT_9                = 0x1;

	    // spi register addresses 
	    const unsigned int c_BpmSpiRegAdrs                = 0x4000;
	    const unsigned int c_BpmSpiBucket_A_BaseAdrs      = 0x4000;
	    const unsigned int c_BpmSpiBucket_B_BaseAdrs      = 0x4800;
	    const unsigned int c_BpmSpiBucket_C_BaseAdrs      = 0x5000;
	    const unsigned int c_BpmSpiBucket_D_BaseAdrs      = 0x5800;

	    const unsigned int c_BpmSpiThmbBaseAdrs          = 0x6000;
	    const unsigned int c_BpmSpiDMCBaseAdrs           = 0x7000;   // master clock module
	    const unsigned int c_BpmSpiSysStatusBaseAdrs     = 0x6800;
	    
	    const unsigned int c_BpmBucketAMobuleNumber      = 0;
	    const unsigned int c_BpmBucketBMobuleNumber      = 1;
	    const unsigned int c_BpmBucketCMobuleNumber      = 2;
	    const unsigned int c_BpmBucketDMobuleNumber      = 3;
	    const unsigned int c_BpmThmbModuleNumber         = 4;
	    const unsigned int c_BpmClockModuleNumber        = 5;
	    const unsigned int c_BpmStatusModuleNumber       = 6;
	    const unsigned int c_BpmInvalidModuleNumber      = 9;
            

	    // SPI registers
	    const unsigned int DibuSpiChainLength           = 0x1C00C0;
	    const unsigned int DibuSpiCtrl                  = 0x1C00C4;
	    const unsigned int DibuSpiData                  = 0x1C4000;
        
	} // namespace Dibu
    } // namespace Services
} // namespace CSC

#endif  // __DIBU_REGDEF_H__
