Unison:U0.1:S4.3;

Pattern nvm_at_sat_sgee_ers_mas {
Comment = "
 9 Oct 2012   Rev 1.0   Created by J750 Conversion, Rev. R3.2, from J750 pattern file 'patterns/NVMBIST/nvm_at_sat_sgee_ers_mas.atp'.
";

Type Logic;
PinList = "AllPins";
SubsetPins allFuncPins3 = "ChanA+P01+P02+P05+P06";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;
Default Vector        *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;

// SendRef overlay = "P01+P02";

$nvm_at_sat_sgee_ers_mas_st
$pattern_st
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 18 >
" ######################################################################
 ## SOC Enter NVM BIST mode
 ######################################################################"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Shift test mode register
 Summary of test mode register settings...
   safety:           2
   tclks:            3
   tplls:            Z
   tprdiv:           Z
   vdiv:             Z
   dac_to_force:     Z
   force_to_pmc:     Z
   dac:              Z
   core_hold:        Z
   tm:               Z9"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <Select 0>
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 111 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Shift test mode register
 Summary of test mode register settings...
   safety:           2
   tclks:            3
   tplls:            Z
   tprdiv:           Z
   vdiv:             Z
   dac_to_force:     Z
   force_to_pmc:     Z
   dac:              Z
   core_hold:        Z
   tm:               Z9"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11111 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 111 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Give reset time to finish...
 Wait for 4ZZ.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11111 >
" If this vector fails the device is not in NVM BIST mode"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Write the CLKDIV to ZxZ8
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZ13; Z2Z8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; ZZ13; Z2Z8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Align the clocks for EEERAM RDREG and WRREG
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZZ; 3Z7Z; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 15 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 144Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZ77; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 144Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZ15; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 1449; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 15 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 149Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; Z164; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 1493; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZCZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZ2; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 149Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; Z164; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 1493; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZCZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   2
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZ14; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 149Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; Z164; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 1493; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZCZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   3
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 149Z; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; Z164; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7FZZ; 1493; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 56Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_READ:  ZZZZ; ZZZZ; ZZCZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   NONE
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z, Z, 2, 3
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZF; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Enable SG Voltage during erase
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A4; ZZZ2; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZZ7; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 15 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Download the SWWRREG Command to the Bottom of RAM via WRREG
 ######################################################################
 CCOB_WRITE: 7EZZ; Z9E8; 49ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9E9; 816F; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9EA; AZZ9; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9EB; 59ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9EC; 58Z2; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9ED; F2ZA; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9EE; 6BZ9; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9EF; 8BZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9FZ; 6CZ9; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9FZ; 6DZ9; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F2; 7DZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F3; C3ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F4; 25FC; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F5; AZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F6; 8ZF7; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F7; 59ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; Z9F8; Z2ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Set command execution from the Bottom of RAM
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZ13; Z2Z8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Download the ERSAGUT Command to the Top of RAM via SWWRREG
 ######################################################################
 ######################################################################
 ## Set command execution from the Bottom of RAM
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZ13; Z2Z8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8ZZ; F795; FFZ9; 49ZZ; 816F;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z814; AZZ9; 59ZZ; 58Z2; 4A13;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8Z8; 8A8F; 5A13; 4D13; 3CZ9;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8ZC; 7EZE; 14ZE; ZBZD; 83CZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8ZZ; 8CZZ; 843F; 138E; 6EZD;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z814; 16F6; FZ28; F22Z; 6BZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8Z8; 7B16; 6BZA; 7B16; 6BZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8ZC; 7B16; ZB8D; CZZZ; 6C14;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z82Z; 84ZZ; 1372; 9D8Z; 16FA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z824; 25E7; 7B14; 6BZA; 9D8Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z828; 16FA; 25E2; 7B16; 6BZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z82C; 9D8Z; 16FA; 25DD; 7B16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z83Z; 6BZA; 8BZZ; 6C16; 84ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z834; 1372; F42Z; 78ZZ; FBZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z838; 7B14; 49ZZ; A9ZZ; 59ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z83C; FZ2Z; 3C14; FZ2Z; 6B14;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z84Z; 9B4Z; 242Z; Z2F2; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z844; Z2FZ; 4B13; F62Z; 6EZ8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z848; 9614; 24Z8; 4EZC; 9B8Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z84C; 26ZZ; 86BF; F328; 6BZC;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z85Z; Z878; 3CZ7; 4EZB; 9B8Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z854; 26ZZ; 86BF; F328; 6BZC;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z858; Z8CC; 3ZZ8; 6E14; 9E8Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z85C; 2615; 5BZ9; F66D; FEZ8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z86Z; 16F6; 3FDC; 4BZZ; 8BFE;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z864; 5BZZ; F32Z; 69ZC; 89FE;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z868; 79ZC; FZZZ; F674; FEZ9;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z86C; 16F6; 7EZE; FZAA; F9Z9;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z87Z; F2DA; FAZ9; F683; FEZ8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z874; 16F6; F3AB; FBZ9; 6BZC;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z878; F6E9; FEZ8; 16F6; 6EZD;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z87C; 16F6; 4B42; C3ZZ; 5B42;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z88Z; F3ZZ; F5ZZ; 3CZE; F3ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z884; 3CZZ; F3ZZ; F5ZZ; 5842;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z888; 5844; 4C22; 5C45; 4C2Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z88C; E4ZZ; 5C4Z; F4B2; FCZ9;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z89Z; 5C43; 4C13; 1472; 5C13;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z894; 4B24; 5BZF; 4B25; 5BZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z898; 4B26; 5BZF; 4B27; 5BZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z89C; F315; FB4Z; 5BZF; 4B13;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8AZ; 93Z8; 2414; 7EZE; 16FA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8A4; 3CZ2; 6EZD; 16F6; 7EZE;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8A8; 4B43; Z8AZ; 24ZZ; C3ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8AC; D3B7; DBZ9; 2638; 6CZC;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8BZ; 9CFF; 24Z2; E3ZZ; 3FF8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8B4; 7DZE; F5B5; FDZ9; 6D14;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8B8; FD46; D3B5; DBZ9; 24ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8BC; 84ZZ; ZZZ2; 89ZZ; 85ZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8CZ; 8DFF; 1616; 86FZ; 15D6;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8C4; 8ZZF; D3B6; DBZ9; 24ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8C8; F246; FA14; 6AZ8; FA46;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8CC; 82ZF; Z25A; 16ZA; 86ZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8DZ; 8EZZ; ZE3A; 96FZ; 2416;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8D4; ZA2A; Z854; 2Z13; 15ZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8D8; 3CZZ; ZDA4; 5DZF; E3ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8DC; F2DA; FAZ9; 5B43; 6DZD;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8EZ; Z8AZ; 26Z2; ZC8D; 5C4Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8E4; DZZZ; 6EZD; 16F6; DZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8E8; 3FFC; F5ZZ; 7EZE; F6F2;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8EC; FEZ8; F246; FA14; 6AZ8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8FZ; 7AZE; 3C15; 6DZD; FD46;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8F4; 5DZF; 6EZD; 16F6; F22Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8F8; F464; 4913; 9ZZZ; FZ14;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z8FC; 2614; F4C8; FCZZ; FZ28;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9ZZ; 3CZZ; 79ZE; FZZZ; F94B;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z914; 59ZF; FZZZ; F94C; 59ZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9Z8; 5AZ8; F214; FAZZ; 5A16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9ZC; 4AZZ; 8ADF; 5AZZ; F2DC;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9ZZ; FAZ9; 69Z8; EZZZ; 79Z8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z914; F2AZ; FA14; 6AZ8; FZ23;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9Z8; 6247; 69ZD; 7AZE; ZZFZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9ZC; 4A16; Z84Z; 2413; 4A13;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z92Z; AAZZ; 5A13; F227; FAZ9;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z924; Z2F6; 16F6; 16F6; 5916;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z928; F2AZ; FA14; 6AZ8; 92Z8;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z92C; 2613; F2Z8; FAA2; 5AZF;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z93Z; 14FZ; 5C16; ZZFZ; 4C16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z934; Z88Z; 2413; 4C13; AC2Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z938; 5C13; 4C16; 7CZE; 5B16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z93C; 26ZZ; 6BZD; 69ZD; F4ZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z94Z; F2ZZ; 4DZ8; D5ZF; 24ZE;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z944; FDZZ; 5DZ8; 14FZ; F4ZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z948; FC46; 5CZF; F464; 5C16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z94C; FDZZ; 5DZ8; F464; Z82Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z95Z; 26ZZ; F213; 14FZ; 4D16;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z954; 5C16; Z86Z; 26Z2; ZZFZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z958; 3CZZ; 14FZ; 4C16; Z88Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z95C; 2413; 4C13; AC4Z; 5C13;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z96Z; 5816; F4AZ; FC14; 6CZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z964; 94Z8; 26Z8; F4ZZ; FCA2;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z968; 5CZF; F4ZF; Z88Z; 26Z2;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z96C; C4ZZ; 3FFC; 5A16; F28Z;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z97Z; 14FZ; 5AZ8; Z8AZ; 16F6;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z974; 4AZZ; A2ZZ; Z82Z; 2416;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z978; 4B13; 9B7Z; 26Z2; FZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z97C; 3CZZ; 82F7; 59Z2; 58ZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3FZ2; Z98Z; 5AZZ; Z2ZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Download the following ERASE parameters to RAM via SWWRREG...
 ##    PDBL:            ZxZZ14
 ##    CZ:              Zx9C4Z
 ##    C2:              Zx13E8
 ##    C3:              ZxZFAZ
 ##    VFYZ_VCG:        Zx286Z
 ##    VSRC_VZ:         Zx42Z8
 ##    VSRC_V2:         Zx435A
 ##    VCG_VZ:          Zx4514
 ##    VCG_Z:           ZxZZZZ
 ##    VCG_2:           ZxZ813
 ##    VCG_3:           ZxZ8ZZ
 ##    VCG_MAZ_Z:       Zx13ZA
 ##    VCG_BUMP:        ZxZZZZ
 ######################################################################
 ######################################################################
 ## Set command execution from the Bottom of RAM
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZ13; Z2Z8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9AA; ZZ14; 9C4Z; 13E8; ZFAZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9AE; 286Z; 42Z8; 435A; 4514;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3F14; Z9B2; ZZZZ; Z813; Z8ZZ; 13ZA;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call vcg_max_ers_ov_Z"
"Subroutine vcg_max_ers_ov_Z..."
"$vcg_max_ers_ov_Z"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3; // <NEXT overlay>
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3; // <NEXT overlay>
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3; // <NEXT overlay>
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3; // <NEXT overlay>  "<J75Z>:return"
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 3FZZ; Z9B6; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 2.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 51 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Set command execution from the Top of RAM
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZ13; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_Z"
"Subroutine match_done_Z..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeoutZ>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_Z>         skip over timeout vector
$timeoutZ
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_Z
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_Z"
"Subroutine match_done_Z..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"

*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeoutZ>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_Z>         skip over timeout vector
$timeoutZ
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_Z
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZ2ZZ
 ##    BOUND: ZxZ2ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; Z2ZZ; Z2ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_2"
"Subroutine match_done_Z..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_2"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
  
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout2>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_2>         skip over timeout vector
$timeout2
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_2
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
  CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: Zx13ZZ
 ##    BOUND: Zx13ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; 13ZZ; 13ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_3"
"Subroutine match_done_3..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_3"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
 
 *ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout3>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_3>         skip over timeout vector
$timeout3
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_3
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZ2; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 14 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_4"
"Subroutine match_done_4..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_4"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout4>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_4>         skip over timeout vector
$timeout4
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_4
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_5"
"Subroutine match_done_5..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_5"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout5>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_5>         skip over timeout vector
$timeout5
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_5
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZ2ZZ
 ##    BOUND: ZxZ2ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; Z2ZZ; Z2ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_6"
"Subroutine match_done_6..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_6"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout6>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_6>         skip over timeout vector
$timeout6
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_6
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: Zx13ZZ
 ##    BOUND: Zx13ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; 13ZZ; 13ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_7"
"Subroutine match_done_7..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_7"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout7>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_7>         skip over timeout vector
$timeout7
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_7
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   2
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZ14; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_8"
"Subroutine match_done_8..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_8"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout8>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_8>         skip over timeout vector
$timeout8
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_8
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_9"
"Subroutine match_done_9..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_9"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout9>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_9>         skip over timeout vector
$timeout9
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_9
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZ2ZZ
 ##    BOUND: ZxZ2ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; Z2ZZ; Z2ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_9"
"Subroutine match_done_ZZ..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_ZZ"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeoutZZ>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_ZZ>         skip over timeout vector
$timeoutZZ
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_ZZ
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: Zx13ZZ
 ##    BOUND: Zx13ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; 13ZZ; 13ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_9"
"Subroutine match_done_ZZ..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_ZZ"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeoutZZ>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_ZZ>         skip over timeout vector
$timeoutZZ
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_ZZ
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   3
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
"Subroutine match_done_Z2..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_Z2"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z<J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeoutZ2>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_Z2>         skip over timeout vector
$timeoutZ2
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_Z2
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZZZZ
 ##    BOUND: ZxZZZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
"Subroutine match_done_13..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_13"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout13>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_13>         skip over timeout vector
$timeout13
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_13
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       EVEN
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZE; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: ZxZ2ZZ
 ##    BOUND: ZxZ2ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; Z2ZZ; Z2ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:call match_done_9"
"Subroutine match_done_14..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_14"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                   "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >       " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"

" Start the match loop"                                             "<J75Z>:if (cpuA_cond) jump loop_here_Z"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout14>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_14>         skip over timeout vector
$timeout14
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_14
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: QUARTER
 ##     Sources:       ODD
 ##     Bitlines:      NONE
 ##     Select Gates:  ALL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZD; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZ27; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Write the upper byte of the MAGDELTA register to ZxZZ
 CCOB_WRITE: 7EZZ; ZZ24; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 7 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Connect un-selected CGs to Vss
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZ8; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Run ERSAGUT command with the following parameters...
 ##    MAGCTL...
 ##       AGACT
 ##       FREE-RUNNING
 ##    START: Zx13ZZ
 ##    BOUND: Zx13ZZ
 ##    DELTA: ZxZZZZ
 ##    CNTRZ: ZxZZ
 ##    CNTR2: ZxZZZZ
 ##    DATA:  ZxZZZZ
 ######################################################################
 CCOB_WRITE: 38ZZ; 13ZZ; 13ZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 8 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for Z.Zus"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 25 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Calculated the following AGU sequence stats...
    Active hits:        Z
    Additional cycles:  Z
    Sector changes:     Z
 Wait for the command to complete"
"Subroutine match_done_15..."
" ######################################################################
 ## Generic match loop to wait for a command to complete
 ######################################################################
 Wait for a maximum of 7.ZZs"
"$match_done_15"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "< JMP call_tester >"
" call_tester"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 33 >  " Wait for any prior failures to propagate through the pipeline, <J75Z>:pipe_minus Z"
" Start the match loop"
" match_outer_loop_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < LOOPA 34111  >  ".14Z second delay - until U3.Z <J75Z>:loopB 267Z, <J75Z>:ign, <J75Z>:icc, <J75Z>:ifc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <Loopb 3>                    "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;   <EndLoopB>          "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:end_loopA match_inner_loop_Z, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < ENDLOOPA >         "<J75Z>:end_loopB match_outer_loop_Z, <J75Z>:icc"
                                                                    " for U3.Z use a delay loop in 3.Z we have SEQF to do the match"
                                                                    " To get here something has gone wrong, strobe again to force a pattern failure"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:icc"
" nvm_done_matched_Z"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:pop_loop, <J75Z>:icc"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:clr_fail"
" match_loop_end_Z"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                       "<J75Z>:return"
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
"#################################################### U3.Z SEQ Match loop 

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < TC_OFF, FAIL_OFF>   turn off fail and count 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < CLOOPA 25ZZZZZ  >   conditional loop for 2,5ZZ,ZZZ max counts                 
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RESETFLAG SEQF>      reset the seqf flag 
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <RPT 33>              wait for the pipeline delay     

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                      
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CENDLOOPA SEQF>      end of conditional loop break if match            

*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <TC_ON, FAIL_ON>      turn fail and test count back on
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <COND SEQF>           if no match
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <CJMP timeout15>        jump to timeout 
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check for command complete and pass
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  <JMP go_on_15>         skip over timeout vector
$timeout15
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;                        check Done high to force fail, because of no match and go on.
$go_on_15
###########################################################"
" ######################################################################
 ## Connect un-selected CGs to Vread
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A2; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following blocks...
 ##   Z, Z, 2, 3
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZ8; ZZZF; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 12 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Select the following array options...
 ##     Control Gates: NORMAL
 ##     Sources:       NORMAL
 ##     Bitlines:      NORMAL
 ##     Select Gates:  NORMAL
 ######################################################################
 CCOB_WRITE: 7EZZ; 14AZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Clear SG Voltage during erase
 ######################################################################
 CCOB_WRITE: 7EZZ; 14A4; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB_WRITE: 7EZZ; 14AZ; ZZZZ; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## Force FW Present clear to ensure a full reset
 ######################################################################
 CCOB_WRITE: 7EZZ; ZZZZ; 3Z7Z; ZZZZ; ZZZZ; ZZZZ;"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 6 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 9 >
" CCOBZ"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB2"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 2 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 5 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 3 >
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 4 >
" CCOB3"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB4"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" CCOB5"
*ZZZHZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 16 >
" Wait for 52Zns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 13 >
" Verify that the command has started"
*ZZZLHZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" Wait for 4ZZns"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  < RPT 11 >
" Verify that the command has completed and passed"
*ZZZHLZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
" ######################################################################
 ## SOC Shutdown
 ######################################################################"
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;
$nvm_at_sat_sgee_ers_mas_sp
*ZZZZZZZZZZZ Z*  nvmbist_WFTRef, allFuncPins3;  "<J75Z>:end_module"
}
