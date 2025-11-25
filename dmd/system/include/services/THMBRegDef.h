//
//*******************************************************************
//
//	$Workfile: THMBRegDef.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0.27
// 
// Date: 15.03.2007
//
// Author: Schröder Stefan
//          
//-------------------------------------------------------------------


#if !defined ( __THMB_REGDEF_H__ )
#define __THMB_REGDEF_H__ 


namespace CSC 
{
    namespace Services 
    {
        namespace THMB
        {
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           //           THMB address values from sierra
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

           // ~~~~~~~~~~~~~~~~~~~~ AND ~~~~~~~~~~~~~~~~~~~~~~~~~~~~

           const unsigned int THMBEventLogic_And_En0_Adrs  = 0x2420;
           const unsigned int THMBEventLogic_And_En1_Adrs  = 0x2460;
           const unsigned int THMBEventLogic_And_En2_Adrs  = 0x24A0;
           const unsigned int THMBEventLogic_And_En3_Adrs  = 0x24E0;
           const unsigned int THMBEventLogic_And_En4_Adrs  = 0x2520;
           const unsigned int THMBEventLogic_And_En5_Adrs  = 0x2560;
           const unsigned int THMBEventLogic_And_En6_Adrs  = 0x25A0;
           const unsigned int THMBEventLogic_And_En7_Adrs  = 0x25E0;
           const unsigned int THMBEventLogic_And_En8_Adrs  = 0x2620;
           const unsigned int THMBEventLogic_And_En9_Adrs  = 0x2660;
           const unsigned int THMBEventLogic_And_En10_Adrs = 0x26A0;
           const unsigned int THMBEventLogic_And_En11_Adrs = 0x26E0;
           const unsigned int THMBEventLogic_And_En12_Adrs = 0x2720;
           const unsigned int THMBEventLogic_And_En13_Adrs = 0x2760;
           const unsigned int THMBEventLogic_And_En14_Adrs = 0x27A0;
           const unsigned int THMBEventLogic_And_En15_Adrs = 0x27E0;

           // ~~~~~~~~~~~~~~~~~~~~~ OR ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

           const unsigned int THMBEventLogic_Or_En0_Adrs  = 0x2400;
           const unsigned int THMBEventLogic_Or_En1_Adrs  = 0x2440;
           const unsigned int THMBEventLogic_Or_En2_Adrs  = 0x2480;
           const unsigned int THMBEventLogic_Or_En3_Adrs  = 0x24C0;
           const unsigned int THMBEventLogic_Or_En4_Adrs  = 0x2500;
           const unsigned int THMBEventLogic_Or_En5_Adrs  = 0x2540;
           const unsigned int THMBEventLogic_Or_En6_Adrs  = 0x2580;
           const unsigned int THMBEventLogic_Or_En7_Adrs  = 0x25C0;
           const unsigned int THMBEventLogic_Or_En8_Adrs  = 0x2600;
           const unsigned int THMBEventLogic_Or_En9_Adrs  = 0x2640;
           const unsigned int THMBEventLogic_Or_En10_Adrs = 0x2680;
           const unsigned int THMBEventLogic_Or_En11_Adrs = 0x26C0;
           const unsigned int THMBEventLogic_Or_En12_Adrs = 0x2700;
           const unsigned int THMBEventLogic_Or_En13_Adrs = 0x2740;
           const unsigned int THMBEventLogic_Or_En14_Adrs = 0x2780;
           const unsigned int THMBEventLogic_Or_En15_Adrs = 0x27C0;
           
           // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           
           const unsigned int THMB_EVENT_IN_RB_Adrs            = 0x20E0; // THMB Event In Readback
           const unsigned int THMB_EVENT_OUT_RB_Adrs           = 0x20C0; // THMB Event Out Readback
           const unsigned int THMB_EVENT_ROUTING_SEL_Adrs      = 0x2200; // THMB Event Routing Select
           const unsigned int THMB_EVENT_SER_LOGIC_OR_EN0_Adrs = 0x2100; // Event Serial Logic OR Enable Block 0
           const unsigned int THMB_EVENT_SER_LOGIC_OR_EN1_Adrs = 0x2104; // Event Serial Logic OR Enable Block 1
           const unsigned int THMB_EVENT_SER_LOGIC_OR_EN2_Adrs = 0x2108; // Event Serial Logic OR Enable Block 2
           const unsigned int THMB_EVENT_SER_LOGIC_OR_EN3_Adrs = 0x210C; // Event Serial Logic OR Enable Block 3

           // ~~~~~~~~~~~~~~~~~~ SYSTEM ~~~~~~~~~~~~~~~~~~~~~~~~~~~ 
           
           const unsigned int THMB_ADC_IF_Adrs            = 0x2090; // ADC Interface
           const unsigned int THMB_BKT_FAULTS_Adrs        = 0x2010; // Bucket Faults
           const unsigned int THMB_BKT_PWR_EN_Adrs        = 0x202C; // Bucket Power Enable Override
           const unsigned int THMB_BRD_PRES_Adrs          = 0x2014; // Board Present Status
           const unsigned int THMB_CAL_RLY0_Adrs          = 0x2080; // Calibration Relays[15:0]
           const unsigned int THMB_CAL_RLY1_Adrs          = 0x2084; // Calibration Relays[31:16]  
           const unsigned int THMB_CLK_CSR_Adrs           = 0x2008; // Clock Control and Status 
           const unsigned int THMB_EEPROM_I2C_CSR_Adrs    = 0x20B0; // EEPROM I2C Command/Status
           const unsigned int THMB_EEPROM_I2C_CTRL_Adrs   = 0x20A8; // EEPROM I2C Control
           const unsigned int THMB_EEPROM_I2C_PRESCALE_HI_Adrs = 0x20A4; // EEPROM I2C Prescale Hi-Byte
           const unsigned int THMB_EEPROM_I2C_PRESCALE_LO_Adrs = 0x20A0; // EEPROM I2C Prescale Lo-Byte
           const unsigned int THMB_EEPROM_I2C_TX_RX_Adrs  = 0x20AC; // EEPROM I2C Transmit/Receive
           const unsigned int THMB_FAN_CTRL_Adrs          = 0x2040; // Fan Control
           const unsigned int THMB_FAN_PWM_Adrs           = 0x2060; // Fan Power Duty Cycle
           const unsigned int THMB_FAN_RATE_Adrs          = 0x2050; // Fan Rate is decimal value times 100RPM.
           const unsigned int THMB_JTAG_CSR_Adrs          = 0x2020; // JTAG Configuration Control 
           const unsigned int THMB_RST_Adrs               = 0x2004; // System Reset
           const unsigned int THMB_STAT_BRD_CSR_Adrs      = 0x2098; // Status Board Control and Status
           const unsigned int THMB_SYS_CSR_Adrs           = 0x200C; // System Control and Status
           const unsigned int THMB_UTIL_PWR_EN_Adrs       = 0x2028; // Utility Power Enable Override
           const unsigned int THMB_VERSION_Adrs           = 0x2000; // FPGA Version
           
           // spi register addresses 
           const unsigned int THMB_OFFSET_Adrs            = 0x4000; // ? = spi register addresses like 'const unsigned int BpmSpiRegAdrs = 0x4000';


           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           //                   THMB system event enum
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           enum EventSystemType 
           { 
               // ~~~~~~~~~~~~~~~~~~~~ AND ~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    
               THMBEventLogic_And_En0 = 0,  // #0
               THMBEventLogic_And_En1,
               THMBEventLogic_And_En2,
               THMBEventLogic_And_En3,
               
               THMBEventLogic_And_En4,
               THMBEventLogic_And_En5,
               THMBEventLogic_And_En6,
               THMBEventLogic_And_En7,
               
               THMBEventLogic_And_En8,
               THMBEventLogic_And_En9,
               THMBEventLogic_And_En10,
               THMBEventLogic_And_En11,
               
               THMBEventLogic_And_En12,
               THMBEventLogic_And_En13,
               THMBEventLogic_And_En14,
               THMBEventLogic_And_En15,     // #15
          
               // ~~~~~~~~~~~~~~~~~~~~~ OR ~~~~~~~~~~~~~~~~~~~~~~~~~~~~

               THMBEventLogic_Or_En0,   
               THMBEventLogic_Or_En1,
               THMBEventLogic_Or_En2,
               THMBEventLogic_Or_En3,

               THMBEventLogic_Or_En4,       // #20
               THMBEventLogic_Or_En5,
               THMBEventLogic_Or_En6,
               THMBEventLogic_Or_En7,

               THMBEventLogic_Or_En8,
               THMBEventLogic_Or_En9,
               THMBEventLogic_Or_En10,
               THMBEventLogic_Or_En11,

               THMBEventLogic_Or_En12,
               THMBEventLogic_Or_En13,
               THMBEventLogic_Or_En14,      // #30
               THMBEventLogic_Or_En15,      // #31
               
               // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
               
               THMB_EVENT_OUT_RB,           // THMB Event Out Readback 
               THMB_EVENT_ROUTING_SEL,      // THMB Event Routing Select                 #33
               THMB_EVENT_SER_LOGIC_OR_EN0, // Event Serial Logic OR Enable Block 0
               THMB_EVENT_SER_LOGIC_OR_EN1, // Event Serial Logic OR Enable Block 1
               THMB_EVENT_SER_LOGIC_OR_EN2, // Event Serial Logic OR Enable Block 2
               THMB_EVENT_SER_LOGIC_OR_EN3, // Event Serial Logic OR Enable Block 3
               
               // ~~~~~~~~~~~~~~~~~~ SYSTEM ~~~~~~~~~~~~~~~~~~~~~~~~~~~ 
               
               THMB_ADC_IF,                 // ADC Interface                             #38
               THMB_BKT_FAULTS,             // Bucket Faults
               THMB_BKT_PWR_EN,             // Bucket Power Enable Override              #40
               THMB_BRD_PRES,               // Board Present Status
               THMB_CAL_RLY0,               // Calibration Relays[15:0]
               THMB_CAL_RLY1,               // Calibration Relays[31:16]  
               THMB_CLK_CSR,                // Clock Control and Status 
               THMB_EEPROM_I2C_CSR,         // EEPROM I2C Command/Status
               THMB_EEPROM_I2C_CTRL,        // EEPROM I2C Control
               THMB_EEPROM_I2C_PRESCALE_HI, // EEPROM I2C Prescale Hi-Byte
               THMB_EEPROM_I2C_PRESCALE_LO, // EEPROM I2C Prescale Lo-Byte
               THMB_EEPROM_I2C_TX_RX,       // EEPROM I2C Transmit/Receive
               THMB_FAN_CTRL,               // Fan Control                               #50
               THMB_FAN_PWM,                // Fan Power Duty Cycle
               THMB_FAN_RATE,               // Fan Rate is decimal value times 100RPM.
               THMB_JTAG_CSR,               // JTAG Configuration Control 
               THMB_RST,                    // System Reset
               THMB_STAT_BRD_CSR,           // Status Board Control and Status
               THMB_SYS_CSR,                // System Control and Status
               THMB_UTIL_PWR_EN,            // Utility Power Enable Override             #57
               THMB_VERSION,                // FPGA Version.                             #58
               THMB_EVENT_IN_RB,            // THMB Event In Readback 

               THMB_ELSE                    // For user defined messages
           }; // EventSystemType 
           
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           //          enum datatype for function getADCInterface
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           
           enum ADCdataType
           {
               IN0 = 0, // +1.2V BP
               IN1,     // +3.3V BP
               IN2,     // +5.0V BP
               IN3,     // +2.5V BP
               IN4      // +1.8V BP
           };
           
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // enum datatype for and/or determination in set- and getEvent
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           enum eLogicType 
           {
              eAndLogic,
              eOrLogic
           };

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Bucket enum datatype (function setEventRoutingSel)
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           enum THMBBucketType
           {
              BucketA = 0,
              BucketB,
              BucketC,
              BucketD,
              A = 0,
              B = 1,
              C = 2,
              D = 3,
              a = 0,
              b = 1,
              c = 2,
              d = 3,
              debugportin = 4, // for Event Serial Logic OR Enable Block , m_SerEvtLogicEnableVec[]
              DebugPortIn = 4,
              dp = 4,
              DP = 4
           };

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Fan enum datatype (function getFanPowerDutyCycle)
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           enum THMBFanType
           {
              FanA = 0,
              FanB = 1,
              FanC = 2,
              FanD = 4 
           };

           // Flags for Logic Block Async Sel
           const bool Synchron_B  = true;
           const bool Asynchron_B = false;

           // Flag for addInOutEvent to connect atonce after changing/adding IO indices
           const bool SetIOAtOnce_B = true;
           const bool DontSetAtOnce_B = false;
           // flag, if In/Out Vector should [not] be cleared
           const bool ClearInOutVektor_B  = true;
           const bool DontClearInOutVektor_B  = false;
           // flags for eepromTx routine
           const bool ShiftLeft_B = true; // shift left address Byte one position
           const bool shl_B       = true; // shift left address Byte one position
           const bool notshl_B    = false;// do not shift left Byte to write
           const bool nshl_B      = false;// do not shift left Byte to write
           const bool setRWn_B    = true; // set RWn bit for address Byte
           const bool nsetRWn_B   = false;// don't set RWn bit for address Byte

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           //     Relays constants to switch for switchRelay funktion
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           
           const unsigned int K1=1;      const unsigned int K2=2;
           const unsigned int K3=16;     const unsigned int K4=32;
           const unsigned int K5=256;    const unsigned int K6=512;
           const unsigned int K7=1<<12;  const unsigned int K8=1<<13;
           const unsigned int K9=1<<16;  const unsigned int K10=1<<17;
           const unsigned int K11=1<<20; const unsigned int K12=1<<21;
           const unsigned int K13=1<<24; const unsigned int K14=1<<25;
           const unsigned int K15=1<<28; const unsigned int K16=1<<29;
           const unsigned int K17=4;     const unsigned int K18=8;
           const unsigned int K19=1<<10; const unsigned int K20=1<<11;
           const unsigned int K21=1<<18; const unsigned int K22=1<<19;
           const unsigned int K23=1<<26; const unsigned int K24=1<<27;
           const unsigned int K25=1<<6;  const unsigned int K26=1<<14;
           const unsigned int K27=1<<22; const unsigned int K28=1<<30;
                                
           const unsigned int k1=1;      const unsigned int k2=2;
           const unsigned int k3=16;     const unsigned int k4=32;
           const unsigned int k5=256;    const unsigned int k6=512;
           const unsigned int k7=1<<12;  const unsigned int k8=1<<13;
           const unsigned int k9=1<<16;  const unsigned int k10=1<<17;
           const unsigned int k11=1<<20; const unsigned int k12=1<<21;
           const unsigned int k13=1<<24; const unsigned int k14=1<<25;
           const unsigned int k15=1<<28; const unsigned int k16=1<<29;
           const unsigned int k17=4;     const unsigned int k18=8;
           const unsigned int k19=1<<10; const unsigned int k20=1<<11;
           const unsigned int k21=1<<18; const unsigned int k22=1<<19;
           const unsigned int k23=1<<26; const unsigned int k24=1<<27;
           const unsigned int k25=1<<6;  const unsigned int k26=1<<14;
           const unsigned int k27=1<<22; const unsigned int k28=1<<30;
           
           // All relays are off
           const unsigned int KNON = 0;
           const unsigned int Knon = 0;
           const unsigned int knon = 0;
           // All relays are off
           const unsigned int KOFF = 0;
           const unsigned int Koff = 0;
           const unsigned int koff = 0;
           // All relays are on
           const unsigned int KALL = 0xFFFFFFFF;
           const unsigned int Kall = 0xFFFFFFFF;
           const unsigned int kall = 0xFFFFFFFF;
           
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Constants for Mux selection (see THMB_EVENT_ROUTING_SEL)
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Bucket A, 1..15 
           const unsigned int  BA1  =  0; const unsigned int  BA2  =  1;
           const unsigned int  BA3  =  2; const unsigned int  BA4  =  3;
           const unsigned int  BA5  =  4; const unsigned int  BA6  =  5;
           const unsigned int  BA7  =  6; const unsigned int  BA8  =  7;
           const unsigned int  BA9  =  8; const unsigned int  BA10 =  9;
           const unsigned int  BA11 = 10; const unsigned int  BA12 = 11;
           const unsigned int  BA13 = 12; const unsigned int  BA14 = 13;
           const unsigned int  BA15 = 14; 

           const unsigned int  ba1  =  0; const unsigned int  ba2  =  1;
           const unsigned int  ba3  =  2; const unsigned int  ba4  =  3;
           const unsigned int  ba5  =  4; const unsigned int  ba6  =  5;
           const unsigned int  ba7  =  6; const unsigned int  ba8  =  7;
           const unsigned int  ba9  =  8; const unsigned int  ba10 =  9;
           const unsigned int  ba11 = 10; const unsigned int  ba12 = 11;
           const unsigned int  ba13 = 12; const unsigned int  ba14 = 13;
           const unsigned int  ba15 = 14; 
           // Bucket B, 1..15
           const unsigned int  BB1  = 32; const unsigned int  BB2  = 33;
           const unsigned int  BB3  = 34; const unsigned int  BB4  = 35;
           const unsigned int  BB5  = 36; const unsigned int  BB6  = 37;
           const unsigned int  BB7  = 38; const unsigned int  BB8  = 39;
           const unsigned int  BB9  = 40; const unsigned int  BB10 = 41;
           const unsigned int  BB11 = 42; const unsigned int  BB12 = 43;
           const unsigned int  BB13 = 44; const unsigned int  BB14 = 45;
           const unsigned int  BB15 = 46; 

           const unsigned int  bb1  = 32; const unsigned int  bb2  = 33;
           const unsigned int  bb3  = 34; const unsigned int  bb4  = 35;
           const unsigned int  bb5  = 36; const unsigned int  bb6  = 37;
           const unsigned int  bb7  = 38; const unsigned int  bb8  = 39;
           const unsigned int  bb9  = 40; const unsigned int  bb10 = 41;
           const unsigned int  bb11 = 42; const unsigned int  bb12 = 43;
           const unsigned int  bb13 = 44; const unsigned int  bb14 = 45;
           const unsigned int  bb15 = 46; 
           // Bucket C, 1..15
           const unsigned int  BC1  = 64; const unsigned int  BC2  = 65;
           const unsigned int  BC3  = 66; const unsigned int  BC4  = 67;
           const unsigned int  BC5  = 68; const unsigned int  BC6  = 69;
           const unsigned int  BC7  = 70; const unsigned int  BC8  = 71;
           const unsigned int  BC9  = 72; const unsigned int  BC10 = 73;
           const unsigned int  BC11 = 74; const unsigned int  BC12 = 75;
           const unsigned int  BC13 = 76; const unsigned int  BC14 = 77;
           const unsigned int  BC15 = 78; 

           const unsigned int  bc1  = 64; const unsigned int  bc2  = 65;
           const unsigned int  bc3  = 66; const unsigned int  bc4  = 67;
           const unsigned int  bc5  = 68; const unsigned int  bc6  = 69;
           const unsigned int  bc7  = 70; const unsigned int  bc8  = 71;
           const unsigned int  bc9  = 72; const unsigned int  bc10 = 73;
           const unsigned int  bc11 = 74; const unsigned int  bc12 = 75;
           const unsigned int  bc13 = 76; const unsigned int  bc14 = 77;
           const unsigned int  bc15 = 78; 
           // Bucket D, 1..15
           const unsigned int  BD1  =  96; const unsigned int  BD2  = 97;
           const unsigned int  BD3  =  98; const unsigned int  BD4  = 99;
           const unsigned int  BD5  = 100; const unsigned int  BD6  = 101;
           const unsigned int  BD7  = 102; const unsigned int  BD8  = 103;
           const unsigned int  BD9  = 104; const unsigned int  BD10 = 105;
           const unsigned int  BD11 = 106; const unsigned int  BD12 = 107;
           const unsigned int  BD13 = 108; const unsigned int  BD14 = 109;
           const unsigned int  BD15 = 110; 

           const unsigned int  bd1  =  96; const unsigned int  bd2  = 97;
           const unsigned int  bd3  =  98; const unsigned int  bd4  = 99;
           const unsigned int  bd5  = 100; const unsigned int  bd6  = 101;
           const unsigned int  bd7  = 102; const unsigned int  bd8  = 103;
           const unsigned int  bd9  = 104; const unsigned int  bd10 = 105;
           const unsigned int  bd11 = 106; const unsigned int  bd12 = 107;
           const unsigned int  bd13 = 108; const unsigned int  bd14 = 109;
           const unsigned int  bd15 = 110; 
           // Debug Ports in
           const unsigned int DP1 = 128;
           const unsigned int DP2 = 129;

           const unsigned int dp1 = 128;
           const unsigned int dp2 = 129;
           // Static high  (1'b1)
           const unsigned int SOUT = 254;
           const unsigned int sout = 254;
           // Disconnected (1'b0)
           const unsigned int SLOW = 255;
           const unsigned int slow = 255;
           const unsigned int disconnected = 255;
           // Serialization Logic Array[3:0] Cells 0..3
           const unsigned int slc0 = 224;
           const unsigned int slc1 = 225;
           const unsigned int slc2 = 226;
           const unsigned int slc3 = 227;

           // Bucket Mux index table to associate Bucket index 1..60 to Mux index 0..255
           const unsigned int BucketEventInput[] = {0,BA1,BA2,BA3,BA4,BA5,BA6,BA7,BA8,BA9,BA10,BA11,BA12,BA13,BA14,BA15,
                                                      BB1,BB2,BB3,BB4,BB5,BB6,BB7,BB8,BB9,BB10,BB11,BB12,BB13,BB14,BB15,
                                                      BC1,BC2,BC3,BC4,BC5,BC6,BC7,BC8,BC9,BC10,BC11,BC12,BC13,BC14,BC15,
                                                      BD1,BD2,BD3,BD4,BD5,BD6,BD7,BD8,BD9,BD10,BD11,BD12,BD13,BD14,BD15,
                                                      dp1,dp2,SOUT};

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Event AND/OR Logic Cell Array 0..15 for THMB_EVENT_ROUTING_SEL
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           const unsigned int EAOLA0  = 192;
           const unsigned int EAOLA1  = 193;
           const unsigned int EAOLA2  = 194;
           const unsigned int EAOLA3  = 195;
           const unsigned int EAOLA4  = 196;
           const unsigned int EAOLA5  = 197;
           const unsigned int EAOLA6  = 198;
           const unsigned int EAOLA7  = 199;
           const unsigned int EAOLA8  = 200;
           const unsigned int EAOLA9  = 201;
           const unsigned int EAOLA10 = 202;
           const unsigned int EAOLA11 = 203;
           const unsigned int EAOLA12 = 204;
           const unsigned int EAOLA13 = 205;
           const unsigned int EAOLA14 = 206;
           const unsigned int EAOLA15 = 207;

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Constants to switch Bucket Utility Power Enable[3:0] in THMB_UTIL_PWR_EN register
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           const unsigned short UtlPwrBkt0 = 1;
           const unsigned short UtlPwrBkt1 = 1<<1;
           const unsigned short UtlPwrBkt2 = 1<<2;
           const unsigned short UtlPwrBkt3 = 1<<3;

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Constants to switch Force Bucket Utility Power Enable[3:0] in THMB_UTIL_PWR_EN register
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           const unsigned short FUtlPwrBkt0 = 1;
           const unsigned short FUtlPwrBkt1 = 1<<1;
           const unsigned short FUtlPwrBkt2 = 1<<2;
           const unsigned short FUtlPwrBkt3 = 1<<3;

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Constatnts for Ports indices
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Debug ports in
           const unsigned int dpin1  = 61;
           const unsigned int dpin2  = 62; 
           // Debug ports out
           const unsigned int dpout1 = 61;
           const unsigned int dpout2 = 62;
           const unsigned int dpout3 = 63;
           const unsigned int dpout4 = 64;
           const unsigned int dpout5 = 65;
           const unsigned int dpout6 = 66;

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Constatnts for range verification 
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

           // Number of Buckets used from THMB
           const unsigned int THMB_NUMBER_OF_BUCKETS          = 4;  

           // the number of events genereted by oring/anding 
           // of the events that are generated from the instruments.
           // these 16 events are genereted in the BPM fpga 
           // by oring/anding any of the 100 events from the instruments
           // and the 16 events from the thmb.
           const unsigned int THMB_NUMBER_OF_LOGICAL_EVENTS   = 16;
            
           // max length of read/write blocks from THMB
           const unsigned int MAX_NUMBER_OF_BLOCKS            = 8;

           // Maximum fan revolution per minute
           const unsigned int MAX_FAN_RATE                    = 4600; // RPM

           // Maximum number of THMB to Bucket - event - lines in in/out Array 60*60
           const unsigned int MAX_THMB_BUCKET_EVENT_NUMBER    = 60;

           // Maximum number of event outputs
           const unsigned int MAX_OUT_EVENT_NUMBER            = 66;

           // Maximun MUX index
           const unsigned int MAX_MUX_INDEX                   = 255;

           // Maximum number of serial event pairs
           const unsigned int MAX_SERIAL_EVENT_PAIR           = 7;

           // number of debug input ports
           const unsigned int NUMBER_OF_DEBUG_IN              = 2;

           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           // Types 
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           
           // Buckets Errors
           struct THMBBucketFaults_t
           {
              bool Bucket_Temperature_Fault[THMB_NUMBER_OF_BUCKETS]; // Temperature errors
              bool Bucket_Power_Fault[THMB_NUMBER_OF_BUCKETS];       // Powersupply errors
              bool Bucket_Fault_Flag;                                // Error 
           };  

           // THMB Clock Control and Status
           struct THMBClockControlStatus_t 
           {
              bool Clock_Module_Status[3];
              bool Reference_Clock_Fault_10MHz;
              bool Clock_Fault_400MHz;
              bool Clock_Fault_100MHz; 
           };

           //  EEPROM I2C Command struct type
           struct THMB_EEPROM_I2C_Command_t
           {
              bool STA; // generate (repeated) start condition
              bool STO; // generate stop condition
              bool RD;  // read from slave
              bool WR;  // write to slave
              bool ACK; // when a receiver sent ACK (ACK = 0) or NACK (ACK = 1)
              bool IACK;// Interrupt acknowledge. When set, clears a pending interrupt
           };

           //  EEPROM I2C Status struct type
           struct THMB_EEPROM_I2C_Status_t
           {
              bool RxACK; // Received acknowledge from slave
              bool Busy;  // I2C bus busy = 1 after START signal detected 0 after STOP signal detected
              bool AL;    // Arbitration lostThis bit is set when the core lost arbitration. Arbitration is lost when: 
                          // a STOP signal is detected, but non requested. The master drives SDA high, but SDA is low.
              bool TIP;   // Transfer in progress. 1 when transferring data 0 when transfer complete
              bool IF_;   // Interrupt Flag. This bit is set when an interrupt is pending, which will cause a processor interrupt request if the IEN bit is set.
                          // The Interrupt Flag is set when:· one byte transfer has been completed· arbitration is lost
           };

           // THMB JTAG Configuration Control type
           struct THMB_JTAG_CSR_t
           {
              bool JTAGMuxSelect; // JTAG Mux Select
              bool TDI;           // TDI
              bool TDO;           // TDO
              bool TMS;           // TMS
              bool TCK;           // TCK 
           }; 

           // return type THMB0-Status
           struct THMBStatus_t
           {
              bool Status_Board_Present;                 // if status board present 
              bool Clock_Module_Present;                 // if clock module present
              bool Bucket_Present[THMB_NUMBER_OF_BUCKETS]; // if Bucket 0..3 present
           };

           // THMB System Control and Status type
           struct THMB_SYS_CSR_t
           {
               bool Unused_Comparator_In;     // if Comparator In is used
               bool _5V_BP_Power_Good;        // if +5.0V BP Power Good 
               bool System_Cable_Present;     // if System Cable Present
               bool System_Power_Cycle_Down;  // if System Power Cycle Down
               bool System_Power_Down;        // if System is Power Down (r) or set Power Down (w)
           };

           // THMB Utility Power Enable Override type
           struct THMB_UTIL_PWR_EN_t
           {
              bool Load_Board_Interlock_Switch;   // Load_Board_Interlock_Switch on/off?
              bool FBUPE[THMB_NUMBER_OF_BUCKETS]; // Force Bucket Utility Power Enable
              bool BUPE[THMB_NUMBER_OF_BUCKETS];  // Bucket Utility Power Enable
           };

           // Event type 
           struct THMBEvent_t
           {
              unsigned int   EventAdr;                   // And, Or, System event
              unsigned short Mask[MAX_NUMBER_OF_BLOCKS]; // Mask for all read blocks
              unsigned int   LengthInBlocks;             // Event size in blocks. 1 block = 2 Byte   
           };
           
           // Block type for read and write routines with unsigned short array
           struct Blocks_t
           {
              unsigned int   length;                       // length in blocks
              unsigned short Blocks[MAX_NUMBER_OF_BLOCKS]; // written or read blocks
              unsigned int   Address;                      // free address
           };
           
        } // namespace THMB
    } // namespace Services
} // namespace CSC

#endif // __THMB_REGDEF_H__
