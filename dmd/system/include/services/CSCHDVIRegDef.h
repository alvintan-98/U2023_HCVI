
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVICardImpl.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
// Date:    $12/05/06
// Author:  $N.Colijn
//
// Description:  This is the common base class of HDVI Instrument CardImp.
//               
//

#ifndef __CSCHDVIREGDEF_H__
#define __CSCHDVIREGDEF_H__

#include <cmath>

#define HDVI_FORCE_HARDWARE_READBACK true

namespace CSCHDVI
{
    const unsigned long HDVI_NUMBEROFCHANNELS     = 72;
    const unsigned long HDVI_NUMBEROFLOGICCHANNELS= 135;
    const unsigned long HDVI_NUMBEROFSITES        = 1024;
    const unsigned long HDVI_ANYSITE              = (HDVI_NUMBEROFSITES-1);
    
    // Signal Group defines for Signal groups in ScratchPad
    const unsigned long IC_SYS_StartGrp           = 0;
    const unsigned long IC_SYS_EndGrp             = 4095;
    
    const unsigned long IC_SG_SYS_DEF_SIG_Start   = 0;
        const unsigned long IC_SG_SYS_ALL             = 0;
        const unsigned long IC_SG_SYS_NONE            = 1;
        const unsigned long IC_SG_SYS_ODD             = 2;
        const unsigned long IC_SG_SYS_EVEN            = 3;
    const unsigned long IC_SG_SYS_DEF_SIG_End     = 3;
    const unsigned long IC_SG_SYS_Num             = 4;
    
    const unsigned long IC_SG_JOB_DEF_SIG_Start   = 4;
        const unsigned long IC_SG_JOB_ALL             = 4;
        const unsigned long IC_SG_JOB_ODD             = 5;
        const unsigned long IC_SG_JOB_EVEN            = 6;
        const unsigned long IC_SG_JOB_ALLWITHOUTSHARED= 7;
        const unsigned long IC_SG_JOB_NOTUSED         = 8;
    const unsigned long IC_SG_JOB_DEF_SIG_End     = 8;
    const unsigned long IC_SG_JOB_DEF_SIG_Num     = 5;
    
    const unsigned long IC_SG_SYS_BRD_DEF_Start   = 9;
        const unsigned long IC_SG_SYS_BRD_ALL         = 9;
        const unsigned long IC_SG_SYS_BRD_NONE        = 10;
        const unsigned long IC_SG_SYS_BRD_ODD         = 11;
        const unsigned long IC_SG_SYS_BRD_EVEN        = 12;
    const unsigned long IC_SG_SYS_BRD_DEF_End     = 12;
    const unsigned long IC_SG_SYS_BRD_DEF_Num     = 4;
    
    const unsigned long IC_SG_SYS_CH_DEF_Start   = 13;
    const unsigned long IC_SG_SYS_CH_DEF_End     = 84;
    const unsigned long IC_SG_SYS_CH_DEF_Num     = 72;
    
    const unsigned long IC_SG_SYS_GANG_Start      = 85;
    const unsigned long IC_SG_SYS_GANG_End        = 4095;
    const unsigned long IC_SG_SYS_GANG_Num        = 4011;
    
    const unsigned long IC_SG_User_StartGrp       = 4096;
    const unsigned long IC_SG_User_EndGrp         = 8191;
    const unsigned long IC_SG_User_Num            = 4096;
    
    const unsigned long IC_SG_GRP_MAX             = 8191;
    
    // ADC Reference voltage
    const double ADC_REFERENCE                    = 2.5;
    
    // VIS VOLTAGE RANGES
    const double VIS_VRANGE_7V                    = 7.0;
    const double VIS_VRANGE_3V6                   = 3.6;
    const double VIS_VRANGE_1V8                   = 1.8;
    
    // VIS CURRENT RANGES
    const double VIS_IRANGE_1024mA                = 1.024;            // only for use with the IClamps
    //const double VIS_IRANGE_200mA                 = 0.200;
    const double VIS_IRANGE_256mA                 = 0.256;
    //const double VIS_IRANGE_200mA                 = 0.200;
    const double VIS_IRANGE_128mA                 = 0.128;
    const double VIS_IRANGE_8mA                   = 0.008;
    const double VIS_IRANGE_1mA                   = 0.001;
    const double VIS_IRANGE_125uA                 = 0.000125;
    const double VIS_IRANGE_15uA                  = 0.000015625;    // not used
    
    // PAS VOLTAGE RANGES
    const double PAS_VRANGE_6V                    = 6.0;
	const double PAS_VRANGE_6V_MAX                = PAS_VRANGE_6V;
	const double PAS_VRANGE_6V_MIN                = -0.020;
    const double PAS_VRANGE_3V                    = 3.0;
	const double PAS_VRANGE_3V_MAX                = PAS_VRANGE_3V;
	const double PAS_VRANGE_3V_MIN                = -0.010;
    
    // CLAMP Defaults
    const double DEFAULT_SYS_VCLAMP_VALUE_HI          = 7.5;
    const double DEFAULT_SYS_VCLAMP_VALUE_LO          = -DEFAULT_SYS_VCLAMP_VALUE_HI;
    const double DEFAULT_SYS_ICLAMP_VALUE_SRC         = 0.306;
    const double DEFAULT_SYS_ICLAMP_VALUE_SINK        = DEFAULT_SYS_ICLAMP_VALUE_SRC;
    const double DEFAULT_USR_VCLAMP_VALUE_HI          = 7.5;
    const double DEFAULT_USR_VCLAMP_VALUE_LO          = -DEFAULT_USR_VCLAMP_VALUE_HI;
    const double DEFAULT_USR_ICLAMP_VALUE_SRC         = 0.200;
    const double DEFAULT_USR_ICLAMP_VALUE_SINK        = DEFAULT_USR_ICLAMP_VALUE_SRC;
    
    const unsigned long MAX_AVG_COUNT               = 32768;
    
    //waveform and buffer constants
    const unsigned long VIS_MEASBUFF_BASE           = 0x20000;
    const unsigned long VIS_CAPTURE_SIZE            = 1024;
    const unsigned long VIS_WAVEFORM_SIZE           = 0x1000;
    const unsigned long VIS_WAVEFORM_TOTALSIZE      = 0x48000;
    const unsigned long PAS_WAVEFORM_SIZE           = 0x20000 - 1;
    const double PAS_SAMPLECLOCK_BASE               = 50.0E+06;
    const double PAS_SAMPLECLOCK_RESOLUTION         = PAS_SAMPLECLOCK_BASE / ( 0x3FFFFFFF );  // 50MHz over 30 bits
    const double PAS_MAX_FREQUENCY                  = 100.0E+03; //Hz
    const double PAS_MIN_FREQUENCY                  = 1; //Hz
    
    #define SHOW_POWERCONSUMPTION 0
    const double MAX_POWER_CONSUMPTION              = 14.5; //A
    const double PAS_POWER_CONSUMPTION              = 0.020; //A
    
    const unsigned long VIS_DACCR_AVG_COUNTER       = 0x2;
    
    //address space
    const unsigned long HDVI_ADDRESS_SPACE          = 0xABFFFC;
        
    enum resetOptions
    {
        RESET_SETTINGS = 1,
        RESET_CONNECTIONS = 2,
        RESET_ALL = \
                    RESET_SETTINGS | \
                    RESET_CONNECTIONS                   
    };
    
    enum busyFlags
    {
        BUSY_FLASH          = 0x1,      // when writing to flash or SRAM
        BUSY_PAS            = 0x2,      // when either on of the PAS is busy
        BUSY_VIS            = 0x4,      // when 1 or more jupiter is busy
        BUSY_LOADRELAY      = 0x8,      // when the cal load relays are switched
        BUSY_GANGRELAY      = 0x10,     // when the ganging relays are switched
        BUSY_FIFO           = 0x80,     // when more then half of the fifo is full
        BUSY_ALL            = \
                        BUSY_FLASH      | \
                        BUSY_PAS        | \
                        BUSY_VIS        | \
                        BUSY_LOADRELAY  | \
                        BUSY_GANGRELAY  | \
                        BUSY_FIFO
                        
    };
    
    enum calRelayOptions
    {
        CALRELAY_NONE   = 0,
        CALRELAY_FORCE  = 1,
        CALRELAY_SENSE  = 2,
        CALRELAY_GUARD  = 4,
        CALRELAY_ALL    = \
                        CALRELAY_FORCE | \
                        CALRELAY_SENSE | \
                        CALRELAY_GUARD                      
    };
    
    enum calLoadOptions
    {
        CALLOAD_NONE        = 0x000000,
        CALLOAD_VIHiS       = 0x000001,
        CALLOAD_VIHiF       = 0x000002,
        CALLOAD_PASHiS      = 0x000004,
        CALLOAD_PASHiF      = 0x000008,
        CALLOAD_AD_Hi       = 0x000040,
        CALLOAD_62k_Ohm     = 0x000100,
        CALLOAD_7k5_Ohm     = 0x000200,
        CALLOAD_1k_Ohm      = 0x000400,
        CALLOAD_120_Ohm     = 0x000800,
        CALLOAD_6E8_Ohm     = 0x001000,
        CALLOAD_4_Ohm       = 0x002000,
        CALLOAD_880_Ohm     = 0x000300,
        CALLOAD_107_Ohm     = 0x000C00,
        CALLOAD_2E5_Ohm     = 0x003000,
        CALLOAD_CAP_1nF     = 0x004000,
//        CALLOAD_10_Ohm_F    = 0x040000,
//        CALLOAD_10_Ohm_G    = 0x080000,
//        CALLOAD_10_Ohm_H    = 0x100000,
        CALLOAD_SHORT       = 0x200000,
        CALLOAD_Ch0_F       = 0x400000,
        CALLOAD_Ch0_S       = 0x800000,
/*        CALLOAD_GANG2       = \
//                                CALLOAD_10_Ohm_A | \
//                                CALLOAD_10_Ohm_B,
//        CALLOAD_GANG4       = \
//                                CALLOAD_10_Ohm_A | \
//                                CALLOAD_10_Ohm_B | \
//                                CALLOAD_10_Ohm_C | \
//                                CALLOAD_10_Ohm_D,
//        CALLOAD_GANG8       = \
//                                CALLOAD_10_Ohm_A | \
//                                CALLOAD_10_Ohm_B | \
//                                CALLOAD_10_Ohm_C | \
//                                CALLOAD_10_Ohm_D | \
//                                CALLOAD_10_Ohm_E | \
//                                CALLOAD_10_Ohm_F | \
//                                CALLOAD_10_Ohm_G | \
//                                CALLOAD_10_Ohm_H,
*/
    };
    
    enum hardwareID {
        HDVI_BOARD_REV_1 = 1,
        HDVI_BOARD_REV_2 = 2,
        HDVI_BOARD_REV_3 = 3,
        HDVI_BOARD_REV_4 = 4,
		HDVI_BOARD_REV_5 = 5,
		HDVI_BOARD_REV_6 = 6,
		HDVI_BOARD_REV_7 = 7,
		HDVI_BOARD_REV_8 = 8,
		HDVI_BOARD_REV_9 = 9,
		HDVI_BOARD_REV_A = 10,
		HDVI_BOARD_REV_B = 11,
		HDVI_BOARD_REV_C = 12,
		HDVI_BOARD_REV_D = 13,
		HDVI_BOARD_REV_E = 14,
		HDVI_BOARD_REV_F = 15,
        HDVI_BOARD_OFFLINE = 0xFFFFFFFF
    };
    
    enum HDVICompCaps {
        HDVIComp_CapA = 0x08,
        HDVIComp_CapB = 0x10,
        HDVIComp_Cmin = 0x40,
    };
    
    enum HDVISlewCaps {
        HDVISlew_Cint = 0x08,
        HDVISlew_Cext = 0x10,
    };
    
    namespace REGDEF
    {
        /***************************************
         * HDVI Address Space
         **************************************/

        #define CSCHDVIBase_BI       0x000000 
        #define CSCHDVIBase_IC       0x800000
        #define CSCHDVIBase_VIS      0x801000
        #define CSCHDVIBase_PAS      0x802000
        #define CSCHDVIBase_IC_GROUP 0x840000
        #define CSCHDVIBase_IC_FLASH 0xA00000  
        #define CSCHDVIBase_SW_SHADOWS 0x10000000   // memory outsite the memory space. These numbers are for SW regs only!
                

        /***************************************
         * BI Register definitions
         **************************************/

        const unsigned long CSCHDVI_BI_FPGARevision      = CSCHDVIBase_BI | 0x00;
        const unsigned long CSCHDVI_BI_FWRevision        = CSCHDVIBase_BI | 0x04;
        const unsigned long CSCHDVI_BI_Reset             = CSCHDVIBase_BI | 0x08;
        const unsigned long CSCHDVI_BI_Page              = CSCHDVIBase_BI | 0x10;
        const unsigned long CSCHDVI_BI_TAlarmValue       = CSCHDVIBase_BI | 0x18;
        const unsigned long CSCHDVI_BI_TriggerEnable     = CSCHDVIBase_BI | 0x20;
        const unsigned long CSCHDVI_BI_LBUSClk           = CSCHDVIBase_BI | 0x38;
        const unsigned long CSCHDVI_BI_alarmlatch        = CSCHDVIBase_BI | 0x40;
        const unsigned long CSCHDVI_BI_mmhostbaseaddr    = CSCHDVIBase_BI | 0x58;
        const unsigned long CSCHDVI_BI_mmhostdatasize    = CSCHDVIBase_BI | 0x60;
        const unsigned long CSCHDVI_BI_mmhostmsgbse      = CSCHDVIBase_BI | 0x68;
        const unsigned long CSCHDVI_BI_mmmodecntl        = CSCHDVIBase_BI | 0x78;
        const unsigned long CSCHDVI_BI_mstrstates        = CSCHDVIBase_BI | 0x80;
        const unsigned long CSCHDVI_BI_alarm             = CSCHDVIBase_BI | 0x98;
        const unsigned long CSCHDVI_BI_rTrig0            = CSCHDVIBase_BI | 0xA0;
        const unsigned long CSCHDVI_BI_rTrig1            = CSCHDVIBase_BI | 0xA4;
        const unsigned long CSCHDVI_BI_rTrig2            = CSCHDVIBase_BI | 0xA8;
        const unsigned long CSCHDVI_BI_rTrig3            = CSCHDVIBase_BI | 0xAC;
        const unsigned long CSCHDVI_BI_rTrig4            = CSCHDVIBase_BI | 0xB0;
        const unsigned long CSCHDVI_BI_rTrig5            = CSCHDVIBase_BI | 0xB4;
        const unsigned long CSCHDVI_BI_rTrig6            = CSCHDVIBase_BI | 0xB8;
        const unsigned long CSCHDVI_BI_rTrig7            = CSCHDVIBase_BI | 0xBC;
        const unsigned long CSCHDVI_BI_trgwrdly          = CSCHDVIBase_BI | 0xE0;
        const unsigned long CSCHDVI_BI_trgrddly          = CSCHDVIBase_BI | 0xE8;
        const unsigned long CSCHDVI_BI_trigdly           = CSCHDVIBase_BI | 0xF0;
        const unsigned long CSCHDVI_BI_triginstrrate     = CSCHDVIBase_BI | 0xF8;
        const unsigned long CSCHDVI_BI_fifodepth         = CSCHDVIBase_BI | 0x100;
        const unsigned long CSCHDVI_BI_burststart        = CSCHDVIBase_BI | 0x108;
        const unsigned long CSCHDVI_BI_burstcountrequest = CSCHDVIBase_BI | 0x110;
        const unsigned long CSCHDVI_BI_burstcountend     = CSCHDVIBase_BI | 0x118;
        const unsigned long CSCHDVI_BI_burstrdmod        = CSCHDVIBase_BI | 0x120;
        const unsigned long CSCHDVI_BI_pecntrrd          = CSCHDVIBase_BI | 0x128;
        const unsigned long CSCHDVI_BI_calbusrly         = CSCHDVIBase_BI | 0x130;
        const unsigned long CSCHDVI_BI_scopemuxa         = CSCHDVIBase_BI | 0x138;
        const unsigned long CSCHDVI_BI_scopemuxb         = CSCHDVIBase_BI | 0x140;
        const unsigned long CSCHDVI_BI_trigoutselgen     = CSCHDVIBase_BI | 0x148;
        const unsigned long CSCHDVI_BI_xxxxxxxx          = CSCHDVIBase_BI | 0x150;
        const unsigned long CSCHDVI_BI_modrevision       = CSCHDVIBase_BI | 0x158;
        const unsigned long CSCHDVI_BI_instfdta          = CSCHDVIBase_BI | 0x160;
        const unsigned long CSCHDVI_BI_instfcnt          = CSCHDVIBase_BI | 0x168;
        const unsigned long CSCHDVI_BI_instfccc          = CSCHDVIBase_BI | 0x170;
        const unsigned long CSCHDVI_BI_mmstadd           = CSCHDVIBase_BI | 0x178;
        const unsigned long CSCHDVI_BI_mmspadd           = CSCHDVIBase_BI | 0x180;
        const unsigned long CSCHDVI_BI_mmid              = CSCHDVIBase_BI | 0x188;
        const unsigned long CSCHDVI_BI_dpin96id          = CSCHDVIBase_BI | 0x190;
        const unsigned long CSCHDVI_BI_failstat          = CSCHDVIBase_BI | 0x198;
        const unsigned long CSCHDVI_BI_nullvec           = CSCHDVIBase_BI | 0x1A0;
        const unsigned long CSCHDVI_BI_timer1            = CSCHDVIBase_BI | 0x1A4;
        const unsigned long CSCHDVI_BI_timer2            = CSCHDVIBase_BI | 0x1A8;
        const unsigned long CSCHDVI_BI_masterphysaddr    = CSCHDVIBase_BI | 0x1C0;
        const unsigned long CSCHDVI_BI_mastercurraddr    = CSCHDVIBase_BI | 0x1C4;
        const unsigned long CSCHDVI_BI_mastermodecsr0    = CSCHDVIBase_BI | 0x1C8;
        const unsigned long CSCHDVI_BI_mastermodecrc32   = CSCHDVIBase_BI | 0x1CC;
        const unsigned long CSCHDVI_BI_jtagcsr           = CSCHDVIBase_BI | 0x1E0;
        const unsigned long CSCHDVI_BI_ic2biint          = CSCHDVIBase_BI | 0x1E4;
        const unsigned long CSCHDVI_BI_bistat            = CSCHDVIBase_BI | 0x1E8;
        const unsigned long CSCHDVI_BI_dmacount          = CSCHDVIBase_BI | 0x1F0;

        /***************************************
         * IC Common Register Definitions
         **************************************/

        const unsigned long CSCHDVI_IC_FPGARevision         = CSCHDVIBase_IC | 0x00;   
        const unsigned long CSCHDVI_IC_FPGABuildDate        = CSCHDVIBase_IC | 0x04;   
        const unsigned long CSCHDVI_IC_MemoryBankSelect     = CSCHDVIBase_IC | 0x08;
        const unsigned long CSCHDVI_IC_ICStatus             = CSCHDVIBase_IC | 0x10;
        const unsigned long CSCHDVI_IC_ICStatus2            = CSCHDVIBase_IC | 0x14;
        const unsigned long CSCHDVI_IC_CALRelays            = CSCHDVIBase_IC | 0x20;
        const unsigned long CSCHDVI_IC_CALLoad              = CSCHDVIBase_IC | 0x24;
        const unsigned long CSCHDVI_IC_GangRelays           = CSCHDVIBase_IC | 0x28;


        /***************************************
         * VIS Register Definitions
         **************************************/

        const unsigned long CSCHDVI_VIS_VoltageClamps       = CSCHDVIBase_VIS | ( 0x00 << 2 );
        const unsigned long CSCHDVI_VIS_MeasurementUnit     = CSCHDVIBase_VIS | ( 0x01 << 2 );
        const unsigned long CSCHDVI_VIS_CMRRAdjust          = CSCHDVIBase_VIS | ( 0x02 << 2 );
        const unsigned long CSCHDVI_VIS_ForceVoltage        = CSCHDVIBase_VIS | ( 0x03 << 2 );
        const unsigned long CSCHDVI_VIS_MonitorFeedback     = CSCHDVIBase_VIS | ( 0x04 << 2 );

        const unsigned long CSCHDVI_VIS_Mode                = CSCHDVIBase_VIS | ( 0x05 << 2 );
        const unsigned long CSCHDVI_VIS_ForceSence          = CSCHDVIBase_VIS | ( 0x06 << 2 );
        const unsigned long CSCHDVI_VIS_SlewRateOptions     = CSCHDVIBase_VIS | ( 0x07 << 2 );
        const unsigned long CSCHDVI_VIS_DACCalUpperBits     = CSCHDVIBase_VIS | ( 0x08 << 2 );
        const unsigned long CSCHDVI_VIS_DACCalMiddleBits    = CSCHDVIBase_VIS | ( 0x09 << 2 );

        const unsigned long CSCHDVI_VIS_KelvinClampAlarms   = CSCHDVIBase_VIS | ( 0x0A << 2 );
        const unsigned long CSCHDVI_VIS_TemperatureAlarm    = CSCHDVIBase_VIS | ( 0x0B << 2 );
        const unsigned long CSCHDVI_VIS_AlarmControl        = CSCHDVIBase_VIS | ( 0x0C << 2 );
        const unsigned long CSCHDVI_VIS_ExtDacGain          = CSCHDVIBase_VIS | ( 0x0D << 2 );

        // 0x0D Not Used
        const unsigned long CSCHDVI_VIS_LU_ADCOffset        = CSCHDVIBase_VIS | ( 0x0E << 2 );
        const unsigned long CSCHDVI_VIS_LU_ADCGain          = CSCHDVIBase_VIS | ( 0x0F << 2 );

        const unsigned long CSCHDVI_VIS_RTDACRangeSel       = CSCHDVIBase_VIS | ( 0x10 << 2 );
        const unsigned long CSCHDVI_VIS_ADDERStartAddr      = CSCHDVIBase_VIS | ( 0x11 << 2 );
        const unsigned long CSCHDVI_VIS_ADDERIncAddr        = CSCHDVIBase_VIS | ( 0x12 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACControl        = CSCHDVIBase_VIS | ( 0x13 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACLevel          = CSCHDVIBase_VIS | ( 0x14 << 2 );

        const unsigned long CSCHDVI_VIS_RTDelta             = CSCHDVIBase_VIS | ( 0x15 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce0Value    = CSCHDVIBase_VIS | ( 0x16 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce1Value    = CSCHDVIBase_VIS | ( 0x17 << 2 );
        const unsigned long CSCHDVI_VIS_ICLSource           = CSCHDVIBase_VIS | ( 0x18 << 2 );
        const unsigned long CSCHDVI_VIS_ICLSink             = CSCHDVIBase_VIS | ( 0x19 << 2 );

        const unsigned long CSCHDVI_VIS_VCLSource           = CSCHDVIBase_VIS | ( 0x1A << 2 );
        const unsigned long CSCHDVI_VIS_VCLSink             = CSCHDVIBase_VIS | ( 0x1B << 2 );
        const unsigned long CSCHDVI_VIS_RTDACCALUpperBits   = CSCHDVIBase_VIS | ( 0x1C << 2 );
        const unsigned long CSCHDVI_VIS_RTDACCALMiddleBits  = CSCHDVIBase_VIS | ( 0x1D << 2 );
        const unsigned long CSCHDVI_VIS_VMid                = CSCHDVIBase_VIS | ( 0x1E << 2 );

        const unsigned long CSCHDVI_VIS_DieID               = CSCHDVIBase_VIS | ( 0x1F << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce0Offset   = CSCHDVIBase_VIS | ( 0x20 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce1Offset   = CSCHDVIBase_VIS | ( 0x21 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce0Gain     = CSCHDVIBase_VIS | ( 0x22 << 2 );
        const unsigned long CSCHDVI_VIS_RTDACForce1Gain     = CSCHDVIBase_VIS | ( 0x23 << 2 );

        const unsigned long CSCHDVI_VIS_ICLSourceOffset     = CSCHDVIBase_VIS | ( 0x24 << 2 );
        const unsigned long CSCHDVI_VIS_ICLSourceGain       = CSCHDVIBase_VIS | ( 0x25 << 2 );
        const unsigned long CSCHDVI_VIS_ICLSinkOffset       = CSCHDVIBase_VIS | ( 0x26 << 2 );
        const unsigned long CSCHDVI_VIS_ICLSinkGain         = CSCHDVIBase_VIS | ( 0x27 << 2 );
        const unsigned long CSCHDVI_VIS_VCLSourceOffset     = CSCHDVIBase_VIS | ( 0x28 << 2 );

        const unsigned long CSCHDVI_VIS_VCLSourceGain       = CSCHDVIBase_VIS | ( 0x29 << 2 );
        const unsigned long CSCHDVI_VIS_VCLSinkOffset       = CSCHDVIBase_VIS | ( 0x2A << 2 );
        const unsigned long CSCHDVI_VIS_VCLSinkGain         = CSCHDVIBase_VIS | ( 0x2B << 2 ); 

        // 0x2C Not Used
        // 0x2D Not Used
        // 0x2E Not Used
        // 0x2F Not Used
        
        const unsigned long CSCHDVI_VIS_LU_PASOffset        = CSCHDVIBase_VIS | ( 0x30 << 2 );
        const unsigned long CSCHDVI_VIS_LU_PASGain          = CSCHDVIBase_VIS | ( 0x31 << 2 );

        const unsigned long CSCHDVI_VIS_StartMeasurement    = CSCHDVIBase_VIS | ( 0x32 << 2 );
        const unsigned long CSCHDVI_VIS_TestCommand         = CSCHDVIBase_VIS | ( 0x33 << 2 );
        const unsigned long CSCHDVI_VIS_MeasuredValueLow    = CSCHDVIBase_VIS | ( 0x34 << 2 );
        const unsigned long CSCHDVI_VIS_MeasuredValueHigh   = CSCHDVIBase_VIS | ( 0x35 << 2 );
        const unsigned long CSCHDVI_VIS_Relays              = CSCHDVIBase_VIS | ( 0x36 << 2 );

        const unsigned long CSCHDVI_VIS_MeasBufPointer      = CSCHDVIBase_VIS | ( 0x37 << 2 );
        const unsigned long CSCHDVI_VIS_WaveBufPointer      = CSCHDVIBase_VIS | ( 0x38 << 2 );
        const unsigned long CSCHDVI_VIS_WaveBufStart        = CSCHDVIBase_VIS | ( 0x39 << 2 );
        const unsigned long CSCHDVI_VIS_WaveBufEnd          = CSCHDVIBase_VIS | ( 0x3A << 2 );
        const unsigned long CSCHDVI_VIS_Events              = CSCHDVIBase_VIS | ( 0x3B << 2 );
        
        const unsigned long CSCHDVI_IC_GROUP_VISSelect0_RO  = CSCHDVIBase_VIS | ( 0x3C << 2 );
        const unsigned long CSCHDVI_IC_GROUP_VISSelect32_RO = CSCHDVIBase_VIS | ( 0x3D << 2 );
        const unsigned long CSCHDVI_IC_GROUP_VISSelect64_RO = CSCHDVIBase_VIS | ( 0x3E << 2 );

        const unsigned long CSCHDVI_VIS_EventStatus         = CSCHDVIBase_VIS | ( 0x3F << 2 );
        
        const unsigned long CSCHDVI_VIS_AlarmStatus         = CSCHDVIBase_VIS | ( 0x40 << 2 );
        
        const unsigned long CSCHDVI_VIS_LM_Temperature      = CSCHDVIBase_VIS | ( 0x41 << 2 );

        const unsigned long CSCHDVI_VIS_DACCorrection       = CSCHDVIBase_VIS | ( 0x47 << 2 );
        
        const unsigned long CSCHDVI_VIS_Measurement_Config  = CSCHDVIBase_VIS | ( 0x54 << 2 );

        const unsigned long CSCHDVI_Temp_Alarm_Control      = CSCHDVIBase_VIS | ( 0x55 << 2 );

        const unsigned long CSCHDVI_VIS_MeasBufControl      = CSCHDVIBase_VIS | ( 0x56 << 2 );

        /***************************************
         * PAS Register Definitions
         **************************************/

        //The following registers use the channelB offset value to access channel B
        const unsigned long CSCHDVI_PAS_MMODE                = CSCHDVIBase_PAS | ( 0x01 << 2 );
        const unsigned long CSCHDVI_PAS_SWTrigger            = CSCHDVIBase_PAS | ( 0x02 << 2 );
        const unsigned long CSCHDVI_PAS_TestLED              = CSCHDVIBase_PAS | ( 0x03 << 2 );
        const unsigned long CSCHDVI_PAS_Revision             = CSCHDVIBase_PAS | ( 0x04 << 2 );
        const unsigned long CSCHDVI_PAS_ModuleMemory         = CSCHDVIBase_PAS | ( 0x05 << 2 );
        const unsigned long CSCHDVI_PAS_StartAddress         = CSCHDVIBase_PAS | ( 0x06 << 2 );
        const unsigned long CSCHDVI_PAS_EndAddress           = CSCHDVIBase_PAS | ( 0x07 << 2 );
        const unsigned long CSCHDVI_PAS_AddressCounter       = CSCHDVIBase_PAS | ( 0x08 << 2 );
        const unsigned long CSCHDVI_PAS_TriggerClockSelect   = CSCHDVIBase_PAS | ( 0x09 << 2 );
        const unsigned long CSCHDVI_PAS_DAC                  = CSCHDVIBase_PAS | ( 0x0A << 2 );
        const unsigned long CSCHDVI_PAS_Range                = CSCHDVIBase_PAS | ( 0x0B << 2 );
        const unsigned long CSCHDVI_PAS_LoopMode             = CSCHDVIBase_PAS | ( 0x0C << 2 );
        const unsigned long CSCHDVI_PAS_IdleStatusControl    = CSCHDVIBase_PAS | ( 0x0D << 2 );
        const unsigned long CSCHDVI_PAS_ManualDDS            = CSCHDVIBase_PAS | ( 0x0E << 2 );
        const unsigned long CSCHDVI_PAS_DDSControl           = CSCHDVIBase_PAS | ( 0x0F << 2 );
        const unsigned long CSCHDVI_PAS_ResetAddressCounter  = CSCHDVIBase_PAS | ( 0x10 << 2 );
        const unsigned long CSCHDVI_PAS_ReTriggerMode        = CSCHDVIBase_PAS | ( 0x11 << 2 );
        const unsigned long CSCHDVI_PAS_DDSRegisterBase      = CSCHDVIBase_PAS | ( 0x40 << 2 );

        const unsigned long CSCHDVI_PAS_SampleClockDevider   = CSCHDVIBase_PAS | ( 0x100 << 2 );
        const unsigned long CSCHDVI_PAS_TriggerMux           = CSCHDVIBase_PAS | ( 0x101 << 2 );
        const unsigned long CSCHDVI_PAS_ModuleBusy           = CSCHDVIBase_PAS | ( 0x102 << 2 );
        const unsigned long CSCHDVI_PAS_StartStopMode        = CSCHDVIBase_PAS | ( 0x103 << 2 );

        const unsigned long CSCHDVI_PAS_CHANNEL_B_OFFSET     = (0x80 << 2);

        //the following registers do NOT use the channelB offset value.
        const unsigned long CSCHDVI_PAS_A_OffsetCourse_3V   = CSCHDVIBase_PAS | ( 0x140 << 2 );
        const unsigned long CSCHDVI_PAS_A_OffsetFine_3V     = CSCHDVIBase_PAS | ( 0x141 << 2 );
        const unsigned long CSCHDVI_PAS_A_GainCourse_3V     = CSCHDVIBase_PAS | ( 0x142 << 2 );
        const unsigned long CSCHDVI_PAS_A_GainFine_3V       = CSCHDVIBase_PAS | ( 0x143 << 2 );

        const unsigned long CSCHDVI_PAS_B_OffsetCourse_3V   = CSCHDVIBase_PAS | ( 0x144 << 2 );
        const unsigned long CSCHDVI_PAS_B_OffsetFine_3V     = CSCHDVIBase_PAS | ( 0x145 << 2 );
        const unsigned long CSCHDVI_PAS_B_GainCourse_3V     = CSCHDVIBase_PAS | ( 0x146 << 2 );
        const unsigned long CSCHDVI_PAS_B_GainFine_3V       = CSCHDVIBase_PAS | ( 0x147 << 2 );

        const unsigned long CSCHDVI_PAS_A_OffsetCourse_6V   = CSCHDVIBase_PAS | ( 0x148 << 2 );
        const unsigned long CSCHDVI_PAS_A_OffsetFine_6V     = CSCHDVIBase_PAS | ( 0x149 << 2 );
        const unsigned long CSCHDVI_PAS_A_GainCourse_6V     = CSCHDVIBase_PAS | ( 0x14A << 2 );
        const unsigned long CSCHDVI_PAS_A_GainFine_6V       = CSCHDVIBase_PAS | ( 0x14B << 2 );

        const unsigned long CSCHDVI_PAS_B_OffsetCourse_6V   = CSCHDVIBase_PAS | ( 0x14C << 2 );
        const unsigned long CSCHDVI_PAS_B_OffsetFine_6V     = CSCHDVIBase_PAS | ( 0x14D << 2 );
        const unsigned long CSCHDVI_PAS_B_GainCourse_6V     = CSCHDVIBase_PAS | ( 0x14E << 2 );
        const unsigned long CSCHDVI_PAS_B_GainFine_6V       = CSCHDVIBase_PAS | ( 0x14F << 2 );

        const unsigned long CSCHDVI_PAS_I2C_PageAddress     = CSCHDVIBase_PAS | ( 0x150 << 2 );
        const unsigned long CSCHDVI_PAS_I2C_Data            = CSCHDVIBase_PAS | ( 0x200 << 2 );

        const unsigned long CSCHDVI_PAS_Temperature         = CSCHDVIBase_PAS | ( 0x2FF << 2 );

        /***************************************
         * IC Group Register Definitions
         **************************************/

        // group data
        const unsigned long CSCHDVI_IC_GROUP_Data            = 0xA00000;

        //select the active sites (each bit is one site)
        const unsigned long CSCHDVI_IC_GROUP_ActiveSites     = CSCHDVIBase_IC_GROUP | (0x00 << 9);

        // Group Select
        const unsigned long CSCHDVI_IC_GROUP_Select          = CSCHDVIBase_IC_GROUP | (0x01 << 9);

        // Site id's per VIS
        const unsigned long CSCHDVI_IC_GROUP_SiteIDs         = CSCHDVIBase_IC_GROUP | (0x02 << 9);

        // Select the DSP's directly (Group Select bypass)
        // SPR 137936:  simplify these logical expressions, so the Python
        // script for XDB can evaluate them correctly.
        // const unsigned long CSCHDVI_IC_GROUP_VISSelect0      = CSCHDVIBase_IC_GROUP | (0x03 << 9) | (0x00 << 2);
        // const unsigned long CSCHDVI_IC_GROUP_VISSelect32     = CSCHDVIBase_IC_GROUP | (0x03 << 9) | (0x01 << 2);
        // const unsigned long CSCHDVI_IC_GROUP_VISSelect64     = CSCHDVIBase_IC_GROUP | (0x03 << 9) | (0x02 << 2);
        const unsigned long CSCHDVI_IC_GROUP_VISSelect0      = CSCHDVIBase_IC_GROUP | 0x0600;
        const unsigned long CSCHDVI_IC_GROUP_VISSelect32     = CSCHDVIBase_IC_GROUP | 0x0604;
        const unsigned long CSCHDVI_IC_GROUP_VISSelect64     = CSCHDVIBase_IC_GROUP | 0x0608;

        /***************************************
         * IC Flash Register Definitions
         **************************************/
        const unsigned long CSCHDVI_IC_FLASH_Data            = CSCHDVIBase_IC_FLASH;        
        
        /***************************************
         * Software Registers
         **************************************/
        const unsigned long CSCHDVI_SW_LIMITVHI              = CSCHDVIBase_SW_SHADOWS | 0x1;
        const unsigned long CSCHDVI_SW_LIMITVLO              = CSCHDVIBase_SW_SHADOWS | 0x2;
        const unsigned long CSCHDVI_SW_LIMITIHI              = CSCHDVIBase_SW_SHADOWS | 0x3;
        const unsigned long CSCHDVI_SW_LIMITILO              = CSCHDVIBase_SW_SHADOWS | 0x4;

        const unsigned long CSCHDVI_SW_VISSELECT             = CSCHDVIBase_SW_SHADOWS | 0x5;
//        const unsigned long CSCHDVI_SW_PASBASELINE_INTERVAL  = CSCHDVIBase_SW_SHADOWS | 0x6;

		const unsigned long CSCHDVI_SW_DIFFPAIR             = CSCHDVIBase_SW_SHADOWS | 0x7;
    }
}



#endif //__CSCHDVIREGDEF_H__
