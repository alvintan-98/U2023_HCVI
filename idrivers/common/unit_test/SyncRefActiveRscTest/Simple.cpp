#include <Unison.h>
#include <math.h>
#include <iomanip>
#include "Serdes.h"


void splitLanes(PinML SerdesPins, StringS TxRx, UnsignedS MAX_LANES, PinML &SerdesPosLanes, PinML &SerdesNegLanes)
{
    UnsignedS SerdesPinsLen = SerdesPins.GetNumPins();
    SerdesPosLanes = UTL_VOID;
    SerdesNegLanes = UTL_VOID;
    
    if (SerdesPinsLen < 2) {
        cout << "ERROR: Must have at least one pin pair for " << TxRx << endl;
        return;
    }
        
    if ((SerdesPinsLen % 2) != 0) {
        cout << "ERROR: Must have both P and N pins for " << TxRx << endl;
        return;
    }

    if (SerdesPinsLen > MAX_LANES * UnsignedS(2)) {
        cout << "ERROR: Must have at most " << MAX_LANES << " pin pairs for " << TxRx << endl;
        return;
    }

    for (UnsignedS n = 0; n < SerdesPinsLen; n += 2) {
        SerdesPosLanes = SerdesPosLanes + SerdesPins[n];
        SerdesNegLanes = SerdesNegLanes + SerdesPins[n+1];
    }
}


TMResultM Create_MIPI_Sequences(PinML ClkPins, PinML DataPins,
                                StringS MipiClockSequence,
                                StringS MipiRampSequence,
                                StringS MipiFF00Sequence,
                                StringS Mipi55AASequence,
                                StringS MipiPRBS7Sequence,
                                BoolS   DeleteSequences) {

  // The same Clock Sequence will be used with all the Data Sequences
  // All Sequences need to be the same length
  
  TMResultM testResult = TM_NOTEST;

  PinML ClkPosLegs, ClkNegLegs;
  PinML DataPosLegs, DataNegLegs;
  PinML AllPosLegs;
  splitLanes(ClkPins, "Clk", MAX_TX_LANES, ClkPosLegs,ClkNegLegs);
  splitLanes(DataPins, "Data", MAX_TX_LANES, DataPosLegs,DataNegLegs);

  StringS RPT_INF("COUNT 16, RPT INF");
  StringS RPT_65536("COUNT 16, RPT 65536");
  StringS1D Empty(1, "");

  int SymbolSize = 32; // use 32 so it is the same as word size of UnsignedS1D
  // Build Ramp Pattern
  int PatternSize = 4096; // in bits, large enough for 2104 required data bits plus extra clocks
  UnsignedS1D ClockPat(PatternSize/SymbolSize);
  UnsignedS1D DataPat(PatternSize/SymbolSize);

  for (int i = 0; i < PatternSize/SymbolSize; i++) {
    ClockPat[i] = 0xaaaaaaaa; 
  }
  for (int i = 0; i < PatternSize/SymbolSize; i++) {
//    DataPat[i] = 0xaaaaaaaa; // Fill with toggling (helps scope maintain lock) 
    DataPat[i] = 0x00000000; // Fill with zeros
  }
  DataPat[52] = 0x04030201; // Data   01 02 03 04  
  DataPat[53] = 0x08070605; // Data   05 06 07 08  
  DataPat[54] = 0x0c0b0a09; // Data   09 0a 0b 0c  
  DataPat[55] = 0x100f0e0d; // Data   0d 0e 0f 10  
  DataPat[56] = 0x14131211; // Data   11 12 13 14
  DataPat[57] = 0x18171615; // Data   15 16 17 18
  DataPat[58] = 0x1c1b1a19; // Data   19 1a 1b 1c  
  DataPat[59] = 0x201f1e1d; // Data   1d 1e 1f 20  
  DataPat[60] = 0x24232221; // Data   21 22 23 24
  DataPat[61] = 0x28272625; // Data   25 26 27 28
  DataPat[62] = 0x2c2b2a29; // Data   29 2a 2b 2c
  DataPat[63] = 0x302f2e2d; // Data   2d 2e 2f 30
  DataPat[64] = 0x34333231; // Data   31 32 33 34
  DataPat[65] = 0x38373635; // Data   35 36 37 38
  DataPat[66] = 0x3c3b3a39; // Data   39 3a 3b 3c
  DataPat[67] = 0x403f3e3d; // Data   3d 3e 3f 40
  DataPat[68] = 0x44434241; // Data   41 42 43 44
  DataPat[69] = 0x48474645; // Data   45 46 47 48
  DataPat[70] = 0x4c4b4a49; // Data   49 4a 4b 4c
  DataPat[71] = 0x504f4e4d; // Data   4d 4e 4f 50
  DataPat[72] = 0x54535251; // Data   51 52 53 54
  DataPat[73] = 0x58575655; // Data   55 56 57 58
  DataPat[74] = 0x5c5b5a59; // Data   59 5a 5b 5c
  DataPat[75] = 0x605f5e5d; // Data   5d 5e 5f 60
  DataPat[76] = 0x64636261; // Data   61 62 63 64
  DataPat[77] = 0x68676665; // Data   65 66 67 68
  DataPat[78] = 0x6c6b6a69; // Data   69 6a 6b 6c
  DataPat[79] = 0x706f6e6d; // Data   6d 6e 6f 70
  DataPat[80] = 0x74737271; // Data   71 72 73 74
  DataPat[81] = 0x78777675; // Data   75 76 77 78
  DataPat[82] = 0x7c7b7a79; // Data   79 7a 7b 7c
  DataPat[83] = 0x807f7e7d; // Data   7d 7e 7f 80
  DataPat[84] = 0x84838281; // Data   81 82 83 84
  DataPat[85] = 0x88878685; // Data   85 86 87 88
  DataPat[86] = 0x8c8b8a89; // Data   89 8a 8b 8c
  DataPat[87] = 0x908f8e8d; // Data   8d 8e 8f 90
  DataPat[88] = 0x94939291; // Data   91 92 93 94
  DataPat[89] = 0x98979695; // Data   95 96 97 98
  DataPat[90] = 0x9c9b9a99; // Data   99 9a 9b 9c
  DataPat[91] = 0xa09f9e9d; // Data   9d 9e 9f a0
  DataPat[92] = 0xa4a3a2a1; // Data   a1 a2 a3 a4
  DataPat[93] = 0xa8a7a6a5; // Data   a5 a6 a7 a8
  DataPat[94] = 0xacabaaa9; // Data   a9 aa ab ac
  DataPat[95] = 0xb0afaead; // Data   ad ae af b0
  DataPat[96] = 0xb4b3b2b1; // Data   b1 b2 b3 b4
  DataPat[97] = 0xb8b7b6b5; // Data   b5 b6 b7 b8
  DataPat[98] = 0xbcbbbab9; // Data   b9 ba bb bc
  DataPat[99] = 0xc0bfbebd; // Data   bd be bf c0
  DataPat[100] = 0xc4c3c2c1; // Data  c1 c2 c3 c4 
  DataPat[101] = 0xc8c7c6c5; // Data  c5 c6 c7 c8 
  DataPat[102] = 0xcccbcac9; // Data  c9 ca cb cc 
  DataPat[103] = 0xd0cfcecd; // Data  cd ce cf d0 
  DataPat[104] = 0xd4d3d2d1; // Data  d1 d2 d3 d4 
  DataPat[105] = 0xd8d7d6d5; // Data  d5 d6 d7 d8 
  DataPat[106] = 0xdcdbdad9; // Data  d9 da db dc 
  DataPat[107] = 0xe0dfdedd; // Data  dd de df e0 
  DataPat[108] = 0xe4e3e2e1; // Data  e1 e2 e3 e4 
  DataPat[109] = 0xe8e7e6e5; // Data  e5 e6 e7 e8 
  DataPat[110] = 0xecebeae9; // Data  e9 ea eb ec 
  DataPat[111] = 0xf0efeeed; // Data  ed ee ef f0
  DataPat[112] = 0xf4f3f2f1; // Data  f1 f2 f3 f4
  DataPat[113] = 0xf8f7f6f5; // Data  f5 f6 f7 f8
  DataPat[114] = 0xfcfbfaf9; // Data  f9 fa fb fc
  DataPat[115] = 0x00fffefd; // Data  fd fe ff 00
  if (DeleteSequences) {
    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms(); 
  }     
  SERDES.SetTimeout(100ms);

	DatasetStruct ALL_ZERO_RPT_Struct("Drive", "", "ALL_ZERO", "COUNT 16,RPT INF");
	SERDES.DefineDataset("ALL_ZERO_RPTINF_DS", DataPosLegs, ALL_ZERO_RPT_Struct);
  
  // Pattern Size = 4096 bits, SymbolSize = 32, Count = 128 symbols
  DatasetStruct Clock_Struct ("Drive", "SRAM", "", "COUNT 128");
  SERDES.DefineDataset ("Clock_DS", ClkPosLegs, Clock_Struct, ClockPat, Empty);
  SERDES.DefineSequence (MipiClockSequence, ClkPosLegs, SERDES_DISPARITY_NONE, SymbolSize); {
    SERDES.AddDataset (MipiClockSequence, "Clock_DS");
  }
  SERDES.EndSequence (MipiClockSequence);

  DatasetStruct Ramp_Struct("Drive", "SRAM", "", "COUNT 128"); // 3rd arg is for built in pattern, so empty string
  SERDES.DefineDataset("Ramp_DS", DataPosLegs, Ramp_Struct, DataPat, Empty);
  SERDES.DefineSequence(MipiRampSequence, DataPosLegs, SERDES_DISPARITY_NONE, SymbolSize); {
  	  SERDES.AddDataset(MipiRampSequence, "Ramp_DS");
  	  SERDES.AddDataset(MipiRampSequence, "ALL_ZERO_RPTINF_DS");
  }
  SERDES.EndSequence(MipiRampSequence);

  // Build FF00 Pattern
  for (int i = 0; i < PatternSize/SymbolSize; i++) {
//    DataPat[i] = 0xaaaaaaaa; // Fill with toggling (helps scope maintain lock) 
    DataPat[i] = 0x00000000; // Fill with zeros
  }
  // Some 0's to recognize start of data
  DataPat[49] =  0x00000000;  
//  DataPat[49] =  0x00aaaaaa; // only 8 zeros now 
  // Start data after 1600 bits of clock running
  DataPat[50] = 0xaaff55ff; // 4 byte sync field, LSB first (FF 55 FF AA)
  // Data Type field  Bits 7-2 = 0's, bits 1,0 are Pattern Indicator = 01 for FF00
  DataPat[51] = 0xffff0001; // Data Type field = 01, Data Length filed = 00 FF, first data byte = ff
  for (int i = 52; i < 115; i++) {
    DataPat[i] = 0xff00ff00; // 63 words of alternating 00FF = 252 bytes
  }
  DataPat[115] = 0x0000ff00; // Last 3 bytes plus 00
  DataPat[116] = 0x00000000; // Zeros to help recognize the end of the data
  
  DatasetStruct FF00_Struct("Drive", "SRAM", "", "COUNT 128"); // 3rd arg is for built in pattern, so empty string
  SERDES.DefineDataset("FF00_DS", DataPosLegs, FF00_Struct, DataPat, Empty);
  SERDES.DefineSequence(MipiFF00Sequence, DataPosLegs, SERDES_DISPARITY_NONE, SymbolSize); {
  	  SERDES.AddDataset(MipiFF00Sequence, "FF00_DS");
  	  SERDES.AddDataset(MipiFF00Sequence, "ALL_ZERO_RPTINF_DS");
  }
  SERDES.EndSequence(MipiFF00Sequence);

  // Build 55AA Pattern
  for (int i = 0; i < PatternSize/SymbolSize; i++) {
    DataPat[i] = 0x00000000; // Fill with zeros
  }
  // Some 0's to recognize start of data
  DataPat[49] =  0x00000000;  
  for (int i = 52; i < 115; i++) {
    DataPat[i] = 0x55aa55aa; // 63 words of alternating aa55 = 252 bytes
  }
  DataPat[115] = 0x00aa55aa; // Last 3 bytes plus 00
  DataPat[116] = 0x00000000; // Zeros to help recognize the end of the data


  DatasetStruct aa55_Struct("Drive", "SRAM", "", "COUNT 128"); // 3rd arg is for built in pattern, so empty string
  SERDES.DefineDataset("AA55_DS", DataPosLegs, aa55_Struct, DataPat, Empty);
  SERDES.DefineSequence(Mipi55AASequence, DataPosLegs, SERDES_DISPARITY_NONE, SymbolSize); {
  	  SERDES.AddDataset(Mipi55AASequence, "AA55_DS");
  	  SERDES.AddDataset(Mipi55AASequence, "ALL_ZERO_RPTINF_DS");
  }
  SERDES.EndSequence(Mipi55AASequence);

  // Build PRBS7 Pattern
  for (int i = 0; i < PatternSize/SymbolSize; i++) {
    DataPat[i] = 0x00000000; // Fill with zeros
  }
  DataPat[51] =  0x00000035; // first data byte = 35
  DataPat[52] =  0x5d1a7b6b;  
  DataPat[53] =  0x10f8abcc;  
  DataPat[54] =  0x67914761;  
  DataPat[55] =  0x2671e853;  
  DataPat[56] =  0xbb34f6d6;
  DataPat[57] =  0x20f05799;
  DataPat[58] =  0xce228fc2;  
  DataPat[59] =  0x4de2d0a7;  
  DataPat[60] =  0x7769ecad;
  DataPat[61] =  0x41e0af32;
  DataPat[62] =  0x9d451e85;
  DataPat[63] =  0x9bc4a14f;
  DataPat[64] =  0xeed2d85b;
  DataPat[65] =  0x83c05f65;
  DataPat[66] =  0x3a8b3c0a;
  DataPat[67] =  0x3689439f;
  DataPat[68] =  0xdca5b1b7;
  DataPat[69] =  0x0681bfca;
  DataPat[70] =  0x75167914;
  DataPat[71] =  0x6d12873e;
  DataPat[72] =  0xb94b636f;
  DataPat[73] =  0x0c027f95;
  DataPat[74] =  0xea2cf228;
  DataPat[75] =  0xda240e7d;
  DataPat[76] =  0x7397c6de;
  DataPat[77] =  0x1804fe2a;
  DataPat[78] =  0xd459e451;
  DataPat[79] =  0xb5491cfa;
  DataPat[80] =  0xe62e8dbd;
  DataPat[81] =  0x3008fc55;
  DataPat[82] =  0xa9b3c8a3;
  DataPat[83] =  0x6b9338f4;
  DataPat[84] =  0xcc5d1a7b;
  DataPat[85] =  0x6110f8ab;
  DataPat[86] =  0x53679147;
  DataPat[87] =  0xd62671e8;
  DataPat[88] =  0x99bb34f6;
  DataPat[89] =  0xc220f057;
  DataPat[90] =  0xa7ce228f;
  DataPat[91] =  0xad4de2d0;
  DataPat[92] =  0x327769ec;
  DataPat[93] =  0x8541e0af;
  DataPat[94] =  0x4f9d451e;
  DataPat[95] =  0x5b9bc4a1;
  DataPat[96] =  0x65eed2d8;
  DataPat[97] =  0x0a83c05f;
  DataPat[98] =  0x9f3a8b3c;
  DataPat[99] =  0xb7368943;
  DataPat[100] = 0xcadca5b1;
  DataPat[101] = 0x140681bf;
  DataPat[102] = 0x3e751679;
  DataPat[103] = 0x6f6d1287;
  DataPat[104] = 0x95b94b63;
  DataPat[105] = 0x280c027f;
  DataPat[106] = 0x7dea2cf2;
  DataPat[107] = 0xdeda240e;
  DataPat[108] = 0x2a7397c6;
  DataPat[109] = 0x511804fe;
  DataPat[110] = 0xfad459e4;
  DataPat[111] = 0xbdb5491c;
  DataPat[112] = 0x55e62e8d;
  DataPat[113] = 0xa33008fc;
  DataPat[114] = 0xf4a9b3c8;
  DataPat[115] = 0x006b9338; // Last 3 bytes plus 00
  DataPat[116] = 0x00000000; // Zeros to help recognize the end of the data

  DatasetStruct PRBS7_Struct("Drive", "SRAM", "", "COUNT 128"); // 3rd arg is for built in pattern, so empty string
  SERDES.DefineDataset("PRBS7_DS", DataPosLegs, PRBS7_Struct, DataPat, Empty);
  SERDES.DefineSequence(MipiPRBS7Sequence, DataPosLegs, SERDES_DISPARITY_NONE, SymbolSize); {
  	  SERDES.AddDataset(MipiPRBS7Sequence, "PRBS7_DS");
  	  SERDES.AddDataset(MipiPRBS7Sequence, "ALL_ZERO_RPTINF_DS");
  }
  SERDES.EndSequence(MipiPRBS7Sequence);


  // DEBUG
  // Set up K28.5 Pattern
	DatasetStruct K28p5_RPT_Struct("Drive", "", "K28_5", "COUNT 16,RPT INF");
	SERDES.DefineDataset("K28p5_RPT_DS", DataPosLegs, K28p5_RPT_Struct);
	SERDES.DefineSequence("K28p5TxSeq", DataPosLegs, SERDES_DISPARITY_NONE, SymbolSize);    {           
		SERDES.AddDataset("K28p5TxSeq", "K28p5_RPT_DS"); 
	}
	SERDES.EndSequence("K28p5TxSeq");

  return(TM_PASS);
}

TMResultM TX_Setup ( PinML ClkPins, PinML DataPins,
                          FloatM VSwing,
                          FloatM PreEmphasis, FloatM Post1, FloatM Post2,
                          FloatS DrvOfstAdj) {
  BoolS Debug = false;
  PinML ClkPosLegs, ClkNegLegs;
  PinML DataPosLegs, DataNegLegs;
  splitLanes(ClkPins, "Clk", MAX_TX_LANES, ClkPosLegs,ClkNegLegs);
  splitLanes(DataPins, "Data", MAX_TX_LANES, DataPosLegs,DataNegLegs);
  PinML AllPosLegs(ClkPosLegs+DataPosLegs);

  // Get the UI from the PatternSetup for setting the clock timing offset
  PatternSetup PS = RunTime.GetActivePatternSetup();
  InstrumentRowInfo IRI = PS.GetInstrumentRowInfo(0);
  FloatS BitPeriod = IRI.ActualPeriod;
  
  SERDES.SetDriveMode (AllPosLegs, SERDES_DRV_MODE_PAT);
  SERDES.SetEmphasis(AllPosLegs, SERDES_EMPHASIS_PRE_TAP, PreEmphasis);
  SERDES.SetEmphasis(AllPosLegs, SERDES_EMPHASIS_POST_TAP1, Post1);
  SERDES.SetEmphasis(AllPosLegs, SERDES_EMPHASIS_POST_TAP2, Post2);
  
  if (Debug) {
    cout << "Emphasis Settings, Pre = " << PreEmphasis << ", Post1 = " << Post1 << ", Post2 = " << Post2 << endl;
  }
  
  // SetDriveOffset compiles but may not yet do anything on the HSI1x
  SERDES.SetDriveOffset (DataPosLegs, 0s); // In case previously set.
  FloatS ClockOffset = BitPeriod/2+DrvOfstAdj;
  SERDES.SetDriveOffset (ClkPosLegs, ClockOffset); 
  if (Debug) cout << "Clock offset from Data = " << ClockOffset << endl;
  SERDES.Connect (ClkPins+DataPins, SERDES_DCL_TO_DUT);

  return (TM_PASS);
}



TMResultM Run_LVDS_Test_BP_trig ( PinML ClkPins, PinML DataPins,
                          StringS MipiClockSequence,
                          StringS MipiDataSequence,
                          StringS DigitalPattern,
                          FloatM PreEmphasis, FloatM Post1, FloatM Post2,
                          BoolS UseDutTrigger,
                          StringS TestName,
                          IntS MinorID,
                          FloatS DrvOfstAdj) {

  TMResultM testResult = TM_NOTEST;

  if (UseDutTrigger) {
    // Connect the trigger (to use Backplane trigger)
    //SitesContext cxt(LOADED_SITES_TYPE);
    //Sites SavedSites = ActiveSites;
    //for (SiteIter site_iter = SavedSites.Begin(); !site_iter.End(); ++site_iter) {
    //  SITE current_site = site_iter.GetValue();// GetValue returns the current SITE
    //  RunTime.SetActiveSites(current_site);
    //  cout << "Site " << current_site << ", ClkPins " << ClkPins << ", DataPins " << DataPins << endl;
      DIGITAL.ConnectSyncRefTrigger("HSI1xTXSyncref","PTRIG1",DIGITAL_CMP_VOH,EDGE_RISING,DIGITAL_TRIGGER_PULSE);
      SERDES.ConnectTrigger (ClkPins+DataPins, "HSI1xTXSyncref");
    //}
    //RunTime.SetActiveSites(SavedSites);
  }

  SERDES.Select(MipiClockSequence);
  SERDES.Select(MipiDataSequence);
  SERDES.Prepare();
  SERDES.Start(MipiClockSequence, UseDutTrigger);
  SERDES.Start(MipiDataSequence, UseDutTrigger); // Should be waiting for the trigger now

  DIGITAL.StartPattern(DigitalPattern, true);
  testResult = DIGITAL.WaitForPatternResult(TM_PASS);
  DLOG.Functional ("PTRIG1", testResult, TestName + "_" + MipiDataSequence, UTL_VOID, UTL_VOID, ++MinorID,ER_PASS,true);

  if (UseDutTrigger) {
    SERDES.DisconnectTrigger(ClkPins+DataPins);
    DIGITAL.DisconnectSyncRefs();
  }
  
  return(testResult);
} // end Run_LVDS_Test_BP_trig()

