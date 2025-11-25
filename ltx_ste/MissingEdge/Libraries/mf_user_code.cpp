#include <Unison.h>
#include "enV2uniMFE.h"
#include "cadence_wo_ArrayDefine.h"
#include "Libfunctions.h"

using namespace std;

//NOTE: This support is still limited. This file will need a bunch of fixes!!!

//      Support has been added to parameterize and compress the expressions
//      used in these calls. You will need to set the Param type (currently FixMeType).

//      If less than 8 expressions occur then single instances will be parameterized.
//      If more than 8 expressions occur then only expressions that occur more than once will be kept.
//      Any expressions with enums, boolean values, or assignments <- will not be parameterized.
//      PatSeq.Thread.ThrdName is simplified to 'ThrdName'
//      The una file now uses these parameters.

//      In the 'C' code, most of the remaining expressions are currently placed as strings and need
//      modification. Enums are treated as StringS and the MF library routines test them as Strings.
//      This means enum expressions won't work and you will need to accomodate this.
//      All Microflow !OBJECT! calls are assumed to return a BoolM. You can change
//      this in the .una code and the microflow user support CPP function code.
//      Cadence CPP calls are not setup correctly yet as the TYPEs are not know at this
//      stage. Support for Tag variable access also needs to be added. These have **FIXME** markers.
//      Beware also the internal .Tag references: 
//          UMFE_Test_float(".Val2", "-1ns", "7ns", UTL_VOID, UTL_VOID); 
//        this should grab one of the prior values.
//      Enables are commented out in the user function CPP code below. These have **FIXME** markers
//      and will need some sort of 'if' statement.
//      UTL_VOID is used when the type doesn't match (or doesn't occur). This won't work for StringS!
//      You may wish to look for MFEXPRMAP and MAPC tags in E2U.log for additional traceability.

BoolM USERMF_SETUP_COUNTERS(IntS& PER_COUNTER, IntS& T0_COUNTER) {
   BoolM RETVAL = true;// change to true once debugged!

   PER_COUNTER = 0;
   T0_COUNTER = 0;
   return(RETVAL);
}

IntS USERMF_INC_COUNTER(IntS NumPerSteps, IntS NumT0Steps, FloatS StartPeriod, FloatS EndPeriod, BoolS LOOP_T0_FIRST) {
   IntS RETVAL = 0;
   Parameter  T0_COUNTER = "T0_COUNTER";
   Expression T0 = T0_COUNTER.GetExpression(PARAM_SELECTED);
   
   Parameter PER_COUNTER = "PER_COUNTER";
   Expression PER = PER_COUNTER.GetExpression(PARAM_SELECTED);
   
   IntM T0_COUNTER_OUT, PER_COUNTER_OUT;
   
   T0_COUNTER_OUT = T0.GetIntValue();
   PER_COUNTER_OUT = PER.GetIntValue();
    
   Expression EExpr2 = "IncCounter(8)";
   
   Mask mask1 = "CNTRL_MASK";
   ParamMaskTypeS T0_MASK = mask1.GetMask(mask1.FindParameter(T0_COUNTER));
   ParamMaskTypeS PER_MASK = mask1.GetMask(mask1.FindParameter(PER_COUNTER));
   
   if (T0_MASK != PARAM_MEAS || PER_MASK != PARAM_MEAS) {
      PinML mypins;
      IntS i;
      ERR.ReportError (ERR_GENERIC_CRITICAL , "Mask in CNTRL Mask not set to .Meas for either T0_COUNTER or PER_COUNTER!" , i, NO_SITES, mypins);
      RETVAL = 2;
   }
   
   if (LOOP_T0_FIRST) {
      ++T0_COUNTER_OUT;
      if (T0_COUNTER_OUT >= NumT0Steps) {
         T0_COUNTER_OUT = 0;
         ++PER_COUNTER_OUT;
         if (PER_COUNTER_OUT >= NumPerSteps) {
            RETVAL = 3;
         }
      }
   }
   else {
      ++PER_COUNTER_OUT;
      if (PER_COUNTER_OUT >= NumPerSteps) {
         PER_COUNTER_OUT = 0;
         ++T0_COUNTER_OUT;;
         if (T0_COUNTER_OUT >= NumT0Steps) {
            RETVAL = 3;
         }
      }
   }

   PER_COUNTER.SetMeasureValue(PER_COUNTER_OUT);
   T0_COUNTER.SetMeasureValue(T0_COUNTER_OUT);
 //  IO.Print(IO.Stdout, "PER=%d T0=%d\n",PER_COUNTER_OUT,T0_COUNTER_OUT);
   if (RETVAL == 3) {
      return(3);
   }
   else if (RETVAL == 2) { // mask wrong.
      return(2);
   }
   else {
      return(1); // good
   }

}

BoolM USERMF_gatherdata_MF1(IntS PER_COUNTER) {
   BoolM RETVAL = true;// change to true once debugged!
   //------------ "1" ------------
    IO.Print(IO.Stdout,"%d.\n",PER_COUNTER) ;
   return(RETVAL);
}

BoolM USERMF_FIRST_RUN_SET() {
   BoolM RETVAL = true;// change to true once debugged!
 
   return(RETVAL);
}

BoolM USERMF_FIRST_RUN_INCREMENT() {
   BoolM RETVAL = false;// change to true once debugged!
   //------------ "1" ------------
   Expression EExpr0 = "IncCounter(20)";
   //------------ "2" ------------
   UnsignedS Hour, Minute, Second, Month, Day, Year;
   TIME.GetTime(Hour, Minute, Second); 
   TIME.GetDate(Month, Day, Year);
   // FIXME add: Minute+(TOT_LOOP-ACT_LOOP)*RT2
    IO.Print(IO.Stdout,"Start Time:%u %u %u:%u\n",Month, Day, Hour,Minute) ;
   return(RETVAL);
}

BoolM USERMF_loop_print(PinML Pins0_, IntS ACT_LOOP, IntS TOT_LOOP, IntS PER_COUNTER, IntS T0_COUNTER, FloatS wPer, FloatS wT0, PinML FAIL_LEDS) {
   BoolM RETVAL = false;// change to true once debugged!
   // Pins0_ = "NonNullPins(OVICBIT_001_CT1+OVICBIT_002_CT1+OVICBIT_003_CT1+OVICBIT_004_CT1+OVICBIT_005_CT1+OVICBIT_006_CT1+OVICBIT_007_CT1+OVICBIT_008_CT1+OVICBIT_065_CT2+OVICBIT_066_CT2+OVICBIT_067_CT2+OVICBIT_068_CT2+OVICBIT_069_CT2+OVICBIT_070_CT2+OVICBIT_071_CT2+OVICBIT_072_CT2+OVICBIT_129_CT3+OVICBIT_130_CT3+OVICBIT_131_CT3+OVICBIT_134_CT3)"
   //------------ "1" ------------
    IO.Print(IO.Stdout,"LOOP %d of", ACT_LOOP) ;
   //------------ "2" ------------
    IO.Print(IO.Stdout,"  %d ", TOT_LOOP) ;
   //------------ "3" ------------
    IO.Print(IO.Stdout," %5d", PER_COUNTER) ;
   //------------ "4" ------------
    IO.Print(IO.Stdout,"%-4d ", T0_COUNTER) ;
   //------------ "5" ------------
    IO.Print(IO.Stdout,"wPer=%8.3fns ", wPer/1ns) ;
   //------------ "6" ------------
    IO.Print(IO.Stdout," wT0=%8.3fns ", wT0/1ns) ;
   //------------ "7" ------------
   //**FIXME** Value statement might need fixing:"#"
   FloatS RT1 = TIME.GetTimer();
   // TAG:RT1
//   IntM RT1 = EExpr6.GetIntValue(); // you might want .GetIntValue() or .GetFloatValue()
   UnsignedS Hour, Minute, Second, Month, Day, Year;
   TIME.GetTime(Hour, Minute, Second); 
   TIME.GetDate(Month, Day, Year);
   // FIXME add: Minute+(TOT_LOOP-ACT_LOOP)*RT2
   FloatS T2GO = (float)RT1/(float)ACT_LOOP*(float)TOT_LOOP-(float)RT1;
   IO.Print(IO.Stdout, "Elapsed Time:%7.2fs    Time To Go:%7.2fs", RT1, T2GO);
    IO.Print(IO.Stdout,"expcomp=%u/%u %u:%u\n",Month, Day, Hour, Minute) ;
      //------------ "12" ------------
   //**FIXME**: ENABLE is set to:false
//   UMFE_Pin_connections(Pins0_, "Operation:RELAY_CONTROL", "Connect:HIGH");
   //------------ "13" ------------
//   UMFE_Pin_connections(Pins0_, "Operation:RELAY_CONTROL", "Connect:HIGH");
   //------------ "14" ------------
   //**FIXME**: ENABLE is set to:"if(GetCounter(9)>0,TRUE,FALSE)"
//   UMFE_Voltage(FAIL_LEDS, "Control:APPLY", 5V, UTL_VOID, UTL_VOID, UTL_VOID);
   return(RETVAL);
}

IntS USERMF_determineAdapterBdToUse(Adapterboard ProbeBoardCh2Ch, Adapterboard ProbeSlot2Slot, Adapterboard ProbeModule2Module, Adapterboard FinalCh2Ch, Adapterboard FinalSlot2Slot, PinML Pins2Ignore) {
    BoolS EnableTraceCal;
    UnsignedSL PChannels, FChannels, D10Channels;
    IntS PortExit = 2;

    EnableTraceCal = false;

// TIProbeConfig
    PChannels += 576;//slot 6
    PChannels += 672;//slot 7
    PChannels += 960;//slot 10
    PChannels += 1056;//slot 11
    PChannels += 1344;//slot 14
    PChannels += 1440;//slot 15
    PChannels += 2496;//slot 38
    PChannels += 2592;//slot 39
    PChannels += 2880;//slot 42
    PChannels += 2976;//slot 43
    PChannels += 3264;//slot 46
    PChannels += 3360;//slot 47
    
	int		pSlots[ 12 ] = { 6, 7, 10, 11, 14, 15, 38, 39, 42, 43, 46, 47 };
	int		numPSlots = 12;

// TIFinalConfig
    FChannels += 384;//???slot 4
    FChannels += 576;//slot 6
    FChannels += 672;//slot 7
    FChannels += 800;//???slot 8
    FChannels += 900;//???slot 9
    FChannels += 960;//slot 10
    FChannels += 1056;//slot 11
    FChannels += 1344;//slot 14
    FChannels += 1440;//slot 15
    FChannels += 1600;//???slot 16
    FChannels += 1700;//???slot 17
    
	int		fSlots[ 11 ] = { 4, 6, 7, 8, 9, 10, 11, 14, 15, 16, 17 };
	int		numFSlots = 12;

    BoolS TIProbe = true;
    BoolS TIFinal = false;
    BoolS D10 	  = false;

	BoolS		slotValid( false );
	StringS		InstrumentName( "DD1096_32" );
	for ( int	nslot = 0; nslot < numPSlots; nslot++ )
	{
		bool		foundSlot( false );
		StringS1D	hwType = SYS.GetHardwareType( pSlots[ nslot ], slotValid );
		if ( slotValid )
		{
			for ( int type = 0; type < hwType.GetSize(); ++type )
			{
				if (hwType[ type ] == InstrumentName)	// if there are multiple types 
				{
					foundSlot = true;;
				}
			}
		}
		if ( ! foundSlot )
		{
			TIProbe = false;			//	not all P slots found so mark it
			break;
		}
	}
	if ( ! TIProbe  )
	{
		TIFinal = true;
		for ( int	nslot = 0; nslot < numFSlots; nslot++ )
		{
			bool		foundSlot( false );
			StringS1D	hwType = SYS.GetHardwareType( fSlots[ nslot ], slotValid );
			if ( slotValid )
			{
				for ( int type = 0; type < hwType.GetSize(); ++type )
				{
					if (hwType[ type ] == InstrumentName)	// if there are multiple types 
					{
						foundSlot = true;;
					}
				}
			}
			if ( ! foundSlot )
			{
				TIFinal = false;			//	not all F slots found so mark it
				break;
			}
		}
	}

    if( TIProbe )
	{
         IO.Print(IO.Stdout,"Config is TIProbeConfig\n") ;
    }
    else if( TIFinal )
	{
         IO.Print(IO.Stdout,"Config is TIFinalConfig\n") ;
    }
    else D10 = true;// default 

    BoolS Ch2Ch = false, Ch2ChShorted = false;
    BoolS Slot2Slot = false, Slot2SlotShorted = false;
    BoolS Module2Module = false, Module2ModuleShorted = false;
    BoardInfoStruct Info;

    if (!SYS.DUTBoardPresent()) {
       Info.PartNumber = 50;
    }
    else {
       Info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
       IO.Print(IO.Stdout,"Loadboard PartNumber:%3u-%4u\n         Variation:%u\n          Revision:%2s\n",
          Info.Prefix, Info.PartNumber, Info.Variation, Info.Revision);

       IO.Print(IO.Stdout,"          SerialNumber:%s\n          Date:%s\n", Info.SerialNumber, Info.Date);
    }

    switch (Info.PartNumber) {
        case 50: Ch2Ch = true; break;
        case 51: Ch2ChShorted = true; break;
        case 52: Slot2Slot = true; break;
        case 53: Slot2SlotShorted = true; break;
        case 54: Module2Module = true; break;
        case 55: Module2ModuleShorted = true; break;
        default: Ch2Ch = true; break; // this should swap to D10!
    }
    if (Ch2Ch == true && TIProbe == true) {
        UMFE_Set_active_adapterboard(ProbeBoardCh2Ch);
        PortExit = 0;
    }
    else if (Ch2ChShorted == true && TIProbe == true) {
       UMFE_Set_active_adapterboard(ProbeBoardCh2Ch);
        EnableTraceCal = true;
        PortExit = 1;
    }
    else if (Slot2Slot == true && TIProbe == true) {
        UMFE_Set_active_adapterboard(ProbeSlot2Slot);
        PortExit = 0;
    }
    else if (Slot2SlotShorted == true && TIProbe == true) {
       UMFE_Set_active_adapterboard(ProbeSlot2Slot);
        EnableTraceCal = true;
        PortExit = 1;
    }
    else if (Module2Module == true && TIProbe == true) {
        UMFE_Set_active_adapterboard(ProbeModule2Module);
        PortExit = 0;
    }
    else if (Module2ModuleShorted == true && TIProbe == true) {
       UMFE_Set_active_adapterboard(ProbeModule2Module);
        EnableTraceCal = true;
        PortExit = 1;
    }
    else if (Ch2Ch == true && TIFinal == true) {
        UMFE_Set_active_adapterboard(FinalCh2Ch);
        PortExit = 0;
    }
    else if (Ch2ChShorted == true && TIFinal == true) {
       UMFE_Set_active_adapterboard(FinalCh2Ch);
        EnableTraceCal = true;
        PortExit = 1;
    }
    else if (Slot2Slot == true && TIFinal == true) {
        UMFE_Set_active_adapterboard(FinalSlot2Slot);
        PortExit = 0;
    }
    else if (Slot2SlotShorted == true && TIFinal == true) {
       UMFE_Set_active_adapterboard(FinalSlot2Slot);
        EnableTraceCal = true;
        PortExit = 1;
    }
    else {
        UMFE_Set_active_adapterboard("D10");
        PortExit = 2;
   return(PortExit);
   }

   //------------ "10" ------------
   //         Cadence call:
   UC_assign_array1 ();
   //         End Cadence call
   //------------ "11" ------------
   return(PortExit);
}

BoolM USERMF_paab(Adapterboard ActiveLoadBoard) {
   BoolM RETVAL = false;// change to true once debugged!
   //------------ "1" ------------
    IO.Print(IO.Stdout,"LD ACT AB=%s\n",ActiveLoadBoard.GetName()) ;
   //------------ "7" ------------
   Expression EExpr6 = "0ns->tAlignFANormal";
   //------------ "8" ------------
   Expression EExpr7 = "0ns->tAlignFAHold";
   //------------ "9" ------------
   Expression EExpr8 = "0ns->tAlignFAInvert";
   //------------ "10" ------------
   Expression EExpr9 = "0ns->tAlignFAFloat";
   //------------ "11" ------------
   Expression EExpr10 = "0ns->tAlignFBNormal";
   //------------ "12" ------------
   Expression EExpr11 = "0ns->tAlignFBInvert";
   //------------ "13" ------------
   Expression EExpr12 = "0ns->tAlignFBHold";
   //------------ "14" ------------
   Expression EExpr13 = "0ns->tAlignFBFloat";
   return(RETVAL);
}

BoolM USERMF_Find_TIShortedBoard() {
   BoolM RETVAL = false;// change to true once debugged!
   //------------ "1" ------------
   //**FIXME** Value statement might need fixing:"#"
   Expression EExpr0 = "MaxGroupCount";
   // TAG:tiShortedBoard
   IntM tiShortedBoard = EExpr0.GetIntValue(); // you might want .GetIntValue() or .GetFloatValue()
   //------------ "2" ------------
   //**FIXME** Value statement might need fixing:"#"
   Expression EExpr1 = "(.tiShortedBoard > 0)";
   // TAG:tiShortedFound
   IntM tiShortedFound = EExpr1.GetIntValue(); // you might want .GetIntValue() or .GetFloatValue()
   //------------ "3" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"##################################################################### \n") ;
   //------------ "4" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"#                                                                   # \n") ;
   //------------ "5" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"# Found TI Open Board installed. You must put TI Shorted Board      # \n") ;
   //------------ "6" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"# before you run Verfication Program. Please put TI Shorted LBD on. #\n") ;
   //------------ "7" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"#                                                                   # \n") ;
   //------------ "8" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"##################################################################### \n") ;
   return(RETVAL);
}

BoolM USERMF_Find_FBBoard() {
   BoolM RETVAL = false;// change to true once debugged!
   //------------ "1" ------------
   //**FIXME** Value statement might need fixing:"#"
   Expression EExpr0 = "MaxGroupCount";
   // TAG:tiShortedBoard
   IntM tiShortedBoard = EExpr0.GetIntValue(); // you might want .GetIntValue() or .GetFloatValue()
   //------------ "2" ------------
   //**FIXME** Value statement might need fixing:"#"
   Expression EExpr1 = "(.tiShortedBoard > 0)";
   // TAG:tiShortedFound
   IntM tiShortedFound = EExpr1.GetIntValue(); // you might want .GetIntValue() or .GetFloatValue()
   //------------ "3" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"##################################################################### \n") ;
   //------------ "4" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"#                                                                   # \n") ;
   //------------ "5" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"# No Load Board Installed or Wrong Adapter Object is selected.      # \n") ;
   //------------ "6" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"# Please check Loadbaord is on or select correct Adapter Object.    #\n") ;
   //------------ "7" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"#                                                                   # \n") ;
   //------------ "8" ------------
   //**FIXME**: ENABLE is set to:".tiShortedFound"
    IO.Print(IO.Stdout,"##################################################################### \n") ;
   return(RETVAL);
}

BoolM USERMF_FBTermCont_MF(PinML Pins0_, PinML Pins1_) {
   BoolM RETVAL = false;// change to true once debugged!
   // Pins0_ = "NonNullPins(FA)"
   // Pins1_ = "NonNullPins(FB)"
   //------------ "1" ------------
   DIGITAL.SetLoadMode(Pins1_, DIGITAL_LD_MODE_VTT);
   DIGITAL.SetLoadMode(Pins0_, DIGITAL_LD_MODE_OFF);
// UMFE_Pin_modes(Pins1_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:VTT_LOADS_NORMAL");
   //------------ "2" ------------
// UMFE_Pin_modes(Pins0_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:LOADS_OFF");
   return(RETVAL);
}

BoolM USERMF_FATermCont_MF(PinML Pins0_, PinML Pins1_) {
   BoolM RETVAL = false;// change to true once debugged!
   // Pins0_ = "NonNullPins(FA)"
   // Pins1_ = "NonNullPins(FB)"
   //------------ "1" ------------
   DIGITAL.SetLoadMode(Pins0_, DIGITAL_LD_MODE_VTT);
   DIGITAL.SetLoadMode(Pins1_, DIGITAL_LD_MODE_OFF);
// UMFE_Pin_modes(Pins1_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:LOADS_OFF");
   //------------ "2" ------------
// UMFE_Pin_modes(Pins0_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:VTT_LOADS_NORMAL");
   return(RETVAL);
}

BoolM USERMF_FAFBShorts_MF(PinML Pins0_, PinML Pins1_) {
   BoolM RETVAL = false;// change to true once debugged!
   // Pins0_ = "NonNullPins(FA)"
   // Pins1_ = "NonNullPins(FB)"
   //------------ "1" ------------
   DIGITAL.SetLoadMode(Pins0_, DIGITAL_LD_MODE_OFF);
   DIGITAL.SetLoadMode(Pins1_, DIGITAL_LD_MODE_OFF);
   //UMFE_Pin_modes(Pins1_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:LOADS_OFF");
   //------------ "2" ------------
   //UMFE_Pin_modes(Pins0_, "Mode:CHANGE", "Drivers:DRIVER_NO_CHANGE", "Comparators:COMPARATOR_NO_CHANGE", "Loads:LOADS_OFF");
   return(RETVAL);
}
