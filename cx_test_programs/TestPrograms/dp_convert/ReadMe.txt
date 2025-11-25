==========================================================================
 WIN32 CONSOLE APPLICATION : dp_convert Rev 1.0 Aug 28, 2001 J. Chakuroff
==========================================================================

This program will read a Fusion dp pattern file and convert it to a Fusion CX ddp pattern file. 


1. All comments are passed thru with no changes except the delimiter has been changed from "--" to ";". 
2. The following keywords are searched for:
	A. pattern module:			commented out
	B. use dp:					changed to ".chmap <ChannelMap> ="
	C. define:					commented out
	D. dp_pattern:				changed to ".pattern"
	E. dp_export:				changed to ".extern"
	F. dp_control_pattern:		commented out
	G. end_dp_pattern:			commented out
	F. end_dp_control_pattern:	commented out

3. Patterns are delimited by surrounding "*":
    A. both "*" are replaced by a space.
    B. spaces between bits are removed.
	C. all lower case letters converted to zeros "0"
	D. all upper case letters converted to ones "1"
	E. patters are moved to the second field.

4. Labels and opcodes are moved to the first field. 
   There is no attempted to further parse these at this time.
   Field is padded to be 24 characters wide.

5. The input filename is passed as the first argument. 
   The output filename is passed as the second augument.
   If it is omitted or passed as "." the output filename 
   will be the input filename with the ".ds" extension.
   
   usage: dp_convert [-h] [-v] infile [outfile]
          dp_convert [-h] [-v] s1020d3x_pat02 .
          dp_convert [-h] [-v] s1020d3x_pat02
   
6. This will be ported to unix C in the future.
   It does run from a DOS command line.

Jim.


********************************************************************
********** Example input file "s1020d3x_pat02" *********************
********************************************************************

pattern module

use dp [2,3,4,5]  

define dp chan [3] as DAT
define dp chan [4] as CLK
define dp chan [2] as ENA
define dp chan [5] as Fsys

-- format definitions for all patterns in this file

define dp format n/N drv_a format to nrz with markers t1    enabled source cpm,cmp_b format to no_fail
define dp format r/R drv_a format to  rz with markers t1,t2 enabled source cpm,cmp_b format to no_fail


Dp_pattern  S1020_pat_optimised

-- Test time reduction exercise, LW, Sep 99
-- This pattern module has been copied from the original and all the 
-- original patterns converted to subroutines. Therefore the original
-- export labels have been commented out to prevent duplication 
-- errors. This  makes it easy for changes in any of the patterns
-- to be copied across. New routines have been added that call groups
-- of these subroutines, structured initially on the test procedures.
-- So the igen is only started at the beginning of each test procedure.
-- This can be easily updated to a single pattern for the whole program
-- by using the jsri instruction to link patterns between tests.

-- 01.10.99 digital fsys implimented
-- 29.11.99 text n1 to n5 updated
-- 09.02.00 swapped to D-design programming, added n81..n84

---------------------------------------------------------------------
--    Pattern for DAT CLK ENA telegrams
---------------------------------------------------------------------

dp_export idle_loop , pat_end
dp_export pre_sample_hold , sample_hold
dp_export supply_current_tx , supply_current_tx_sequ
dp_export supply_current_rx , supply_current_rx_sequ
dp_export charge_pump_CPL01
dp_export charge_pump_CPL02
dp_export charge_pump_CPTX
dp_export vco_curve_IFsel
dp_export modulator
dp_export txvco_fct
dp_export b_a_r_Counter , b_a_r_Counter_ge
dp_export mixer_new, mixer_new2
dp_export if_gain
dp_export iq_roll_off
dp_export static_offsets_TX_mode
dp_export offsets_RX_sample_and_hold_S
dp_export offsets_RX_sample_and_hold_2
dp_export offsets_RX_sample_and_hold_3
dp_export BB_pat_10
dp_export BB_pat_12
dp_export BB_pat_14
dp_export BB_pat_16
dp_export static_offsets_RX_mode
dp_export static_offsets_RX_mode2
dp_export static_offsets_RX_mode3
dp_export supply_current_down

--dp_export sequ1,sequ2,sequ3,sequ4,sequ5,clock39,clock598,clock78,sequ6                 --  RX sequencer
--dp_export sequ7,sequ8,sequ9,sequ10,clock390,clock130,sequ11                     --  TX sequencer
dp_export PLLprot,PLLprot26

--dp_export n1,n2,n3,n4,n5,n6,n7       --n0
--dp_export n10,n11,n12,n13,n14,n15       
--dp_export rx5,rx0v950_10db,rx1v200_10db,rx1v350_10db,rx1v425_10db
--dp_export rx0v950_12db,rx1v200_12db,rx1v350_12db,rx1v425_12db
--dp_export rx0v950_14db,rx1v200_14db,rx1v350_14db,rx1v425_14db
--dp_export rx0v950_16db,rx1v200_16db,rx1v350_16db,rx1v425_16db
--dp_export bb10_0db,bb12_0db,bb14_0db,bb16_0db           --BaseBand PGC        
--dp_export n20,n21,n22,n25,n26,n27,n28                   --  Testmodes
--dp_export n30,n31,n32,n33,n34,n35,n36,n37,n38,n39       --  Testmodes for Charge_pump_CPL01/02
--dp_export n40,n41,n42,n43,n44,n45,n46,n47,n48           --  Testmodes for Charge_pump_CPTX, CPLO1 add
--dp_export n50,n51,n53,n54,n55,n56,n57,n58               --  Testmode for IFVCO fct.
--dp_export n50s,n51s,n53s,n54s,n55s,n56s                 --  Testmode for PGC fct.
--dp_export n60,n64,n65                                   --  Testmode for TXVCO fct.
--dp_export n71,n72,n73,n74,n75,n76,n77,n78               --  Testmode for Counter fct.
--dp_export n81,n82,n83,n84                               --  Testmode for Accum. fkt.
--dp_export mix1, mix2
--dp_export n100,n101                                         --  Testmode for PGC fct.
--dp_export n102,n103,n104,n105,n106,n107,n108,n109,n110,n111 -- Testmode for PGC fct.
--dp_export n112,n113,n114,n115,n116,n117,n118,n119,n120,n121 -- Testmode for PGC fct.
--dp_export n122,n123,n124,n125,n126,n127,n128,n129,n130,n131 -- Testmode for PGC fct.
--dp_export n132,n133,n134,n135,n136,n137,n138,n139,n140,n141 -- Testmode for PGC fct.
--dp_export n142                                       -- Testmode for PGC fct.
--dp_export n143                                      -- LNAG high out

--dp_export n1_fsys,n2_fsys,n3_fsys,n4_fsys,n5_fsys,n6_fsys,n7_fsys       --digital fsys


define dp header 3,4,2,5 ;code

-- *DA CL EN FSYS*

Dp_control_pattern

--************************************************************************************************************************
--************************************************************************************************************************
-- JSRI IDLE LOOP
--************************************************************************************************************************
--************************************************************************************************************************

*n r n r*	idle_loop:            -- main pattern to control the 12c bus
*n r n r*	cond f3
*n r n r*	cjmp . false          -- wait loop  for f1 goes to "true" in main program
*n r n r*	scond jsri
*n r n r*	esjsr
*n r n r*
*n r n r*	jsri		        -- jump to subroutine
*n r n r*	flag (f1 true)
*n r n r*	flag (f2 true)
*n r n r*	flag (f3 false)
*n r n r*	jmp idle_loop 

*n r n r* pat_end:            -- End of pattern
*n r n r* rpt 2               --
*n r n r* mode(stop)          --

--************************************************************************************************************************
--************************************************************************************************************************
-- JSRI CALLS
--************************************************************************************************************************
--************************************************************************************************************************

-- pattern is running with 17.09us period
*n r n n* pre_sample_hold:        -- initial part of gain test
*n r n N* rpt 10              -- trigger SMS via PM line
*n r n n* jsr n50s            -- PLL control data tst
*n r n n*                     --
*n r n n* jsr n56s            -- n56 PLL A/N counter   (RX:1440MHz)
*n r n n*                     --
*n r n n* jsr n53t            -- RX programming word
*n r n n*                     --
*n r n n* jsr n54s            -- TX programming word
*n r n n* flag(f1 false)      --
*n r n n* flag(f2 false)      --
*n r n n* ret                 -- return to idle loop

-- pattern is running with 17.09us period
*n r n r* sample_hold:        -- initial part of gain test
*n r n r*                     --
*n r n r* flag(f2 false)      --
*n r n r* cond f2             --
*n r n r* cjmp . false        -- **** HOLDING POINT ****
*n r n r*                     --
*n r n r* jsr oce01           -- oce permanently high
*n r n r*                     --
*n r n r* jsr n50s            -- PLL control data tst
*n r n r*                     --
*n r n r* jsr n56s            -- n56 PLL A/N counter   (RX:1440MHz)
*n r n r*                     --
*n r n r* jsr n53t            -- RX programming word
*n r n r*                     --
*n r n r* jsr n54s            -- TX programming word
*n r n N* rpt 10              -- trigger SMS via PM line
*n r n r* rpt 500             -- old ap measure holding point, new rpt 07.00
*n r n r* jsr oce11           -- sample&hold logic off, same as n55s
*n r n r* flag(f1 false)      --
*n r n r* flag(f2 false)      --
*n r n r* ret                 -- return to idle loop

*n r n r*       oce01:          -- ocemode2:ocemode1 = 01
*n R n r*    -- LSB15           * 
*n R n r*    -- LSB14           * 
*n R n r*    -- LSB13           * 
*n R n r*    -- MODENtst        *
*n R n r*    --         MIXENtst        *          
*n R n r*    --         PDPFatst        * 
*n R n r*    --         TXCPENtst       *
*n R n r*    -- LO2tst          *
*n R n r*    -- RXON2tst        *    table 25
*n R n r*    --         RXON1tst        * 
*n R n r*    -- ocemode2        *    table 24
*N R n r*    -- ocemode1        *       
*n R n r*    -- RX/TX-testaddr1 *    RX/TX testmode register address            
*n R n r*    -- RX/TX-testaddr0 |       
*n R n r*    -- baddr1          *    block address      
*n R n r*    -- baddr0          |               
*N r N r* ret


********************************************************************
******* Example resulting output file "s1020d3x_pat02.ds" **********
********************************************************************

; ---------------- Header Section --------------------------
;       Module          : smarti_01                         
;       Program         :                                   
;       Device Type     : DDP syntax debug                  
;       Description     : Dynamic Digital Pattern File      
; ----------------------------------------------------------

.chmap    spi      = {3,4,2,5}    ;<name>={<ChannelList>} ;1 to 16 maps
;.chmap    all_pins = {8..1}       ;<name>={<ChannelList>}

.tset TSET1       ;<TsetName> ;16 maximum timing sets, TSET1 is default
.tset TSET2

.extern label_1
.extern label_2
.extern label_3

.pattern smarti_01   ;<PatterName>
         spi         ;<ChannelMap(s) List>
; ----------------------------------------------------------

;C:\dp_convert\Debug\dp_convert.exe: Generated from file: s1020d3x_pat02

;pattern module 

.chmap <ChannelMap> = {2,3,4,5} 

;define dp chan [3] as DAT 
;define dp chan [4] as CLK 
;define dp chan [2] as ENA 
;define dp chan [5] as Fsys 

; format definitions for all patterns in this file

;define dp format n/N drv_a format to nrz with markers t1    enabled source cpm,cmp_b format to no_fail 
;define dp format r/R drv_a format to  rz with markers t1,t2 enabled source cpm,cmp_b format to no_fail 


.pattern  S1020_pat_optimised
  ****enter ChannelMap(s) used here**** 

; Test time reduction exercise, LW, Sep 99
; This pattern module has been copied from the original and all the
; original patterns converted to subroutines. Therefore the original
; export labels have been commented out to prevent duplication
; errors. This  makes it easy for changes in any of the patterns
; to be copied across. New routines have been added that call groups
; of these subroutines, structured initially on the test procedures.
; So the igen is only started at the beginning of each test procedure.
; This can be easily updated to a single pattern for the whole program
; by using the jsri instruction to link patterns between tests.

; 01.10.99 digital fsys implimented
; 29.11.99 text n1 to n5 updated
; 09.02.00 swapped to D-design programming, added n81..n84

;-------------------------------------------------------------------
;    Pattern for DAT CLK ENA telegrams
;-------------------------------------------------------------------

.extern idle_loop , pat_end 
.extern pre_sample_hold , sample_hold 
.extern supply_current_tx , supply_current_tx_sequ 
.extern supply_current_rx , supply_current_rx_sequ 
.extern charge_pump_CPL01 
.extern charge_pump_CPL02 
.extern charge_pump_CPTX 
.extern vco_curve_IFsel 
.extern modulator 
.extern txvco_fct 
.extern b_a_r_Counter , b_a_r_Counter_ge 
.extern mixer_new, mixer_new2 
.extern if_gain 
.extern iq_roll_off 
.extern static_offsets_TX_mode 
.extern offsets_RX_sample_and_hold_S 
.extern offsets_RX_sample_and_hold_2 
.extern offsets_RX_sample_and_hold_3 
.extern BB_pat_10 
.extern BB_pat_12 
.extern BB_pat_14 
.extern BB_pat_16 
.extern static_offsets_RX_mode 
.extern static_offsets_RX_mode2 
.extern static_offsets_RX_mode3 
.extern supply_current_down 

;dp_export sequ1,sequ2,sequ3,sequ4,sequ5,clock39,clock598,clock78,sequ6                 --  RX sequencer
;dp_export sequ7,sequ8,sequ9,sequ10,clock390,clock130,sequ11                     --  TX sequencer
.extern PLLprot,PLLprot26 

;dp_export n1,n2,n3,n4,n5,n6,n7       --n0
;dp_export n10,n11,n12,n13,n14,n15
;dp_export rx5,rx0v950_10db,rx1v200_10db,rx1v350_10db,rx1v425_10db
;dp_export rx0v950_12db,rx1v200_12db,rx1v350_12db,rx1v425_12db
;dp_export rx0v950_14db,rx1v200_14db,rx1v350_14db,rx1v425_14db
;dp_export rx0v950_16db,rx1v200_16db,rx1v350_16db,rx1v425_16db
;dp_export bb10_0db,bb12_0db,bb14_0db,bb16_0db           --BaseBand PGC
;dp_export n20,n21,n22,n25,n26,n27,n28                   --  Testmodes
;dp_export n30,n31,n32,n33,n34,n35,n36,n37,n38,n39       --  Testmodes for Charge_pump_CPL01/02
;dp_export n40,n41,n42,n43,n44,n45,n46,n47,n48           --  Testmodes for Charge_pump_CPTX, CPLO1 add
;dp_export n50,n51,n53,n54,n55,n56,n57,n58               --  Testmode for IFVCO fct.
;dp_export n50s,n51s,n53s,n54s,n55s,n56s                 --  Testmode for PGC fct.
;dp_export n60,n64,n65                                   --  Testmode for TXVCO fct.
;dp_export n71,n72,n73,n74,n75,n76,n77,n78               --  Testmode for Counter fct.
;dp_export n81,n82,n83,n84                               --  Testmode for Accum. fkt.
;dp_export mix1, mix2
;dp_export n100,n101                                         --  Testmode for PGC fct.
;dp_export n102,n103,n104,n105,n106,n107,n108,n109,n110,n111 -- Testmode for PGC fct.
;dp_export n112,n113,n114,n115,n116,n117,n118,n119,n120,n121 -- Testmode for PGC fct.
;dp_export n122,n123,n124,n125,n126,n127,n128,n129,n130,n131 -- Testmode for PGC fct.
;dp_export n132,n133,n134,n135,n136,n137,n138,n139,n140,n141 -- Testmode for PGC fct.
;dp_export n142                                       -- Testmode for PGC fct.
;dp_export n143                                      -- LNAG high out

;dp_export n1_fsys,n2_fsys,n3_fsys,n4_fsys,n5_fsys,n6_fsys,n7_fsys       --digital fsys


;define dp header 3,4,2,5 ;code 

; *DA CL EN FSYS*

;Dp_control_pattern 

;************************************************************************************************************************
;************************************************************************************************************************
; JSRI IDLE LOOP
;************************************************************************************************************************
;************************************************************************************************************************

idle_loop:               0000 ; main pattern to control the 12c bus
     cond f3             0000 
     cjmp . false        0000 ; wait loop  for f1 goes to "true" in main program
     scond jsri          0000 
     esjsr               0000 
                         0000 
     jsri                0000 ; jump to subroutine
     flag (f1 true)      0000 
     flag (f2 true)      0000 
     flag (f3 false)     0000 
     jmp idle_loop       0000 

pat_end:                 0000 ; End of pattern
     rpt 2               0000 ;
     mode(stop)          0000 ;

;************************************************************************************************************************
;************************************************************************************************************************
; JSRI CALLS
;************************************************************************************************************************
;************************************************************************************************************************

; pattern is running with 17.09us period
pre_sample_hold:         0000 ; initial part of gain test
     rpt 10              0001 ; trigger SMS via PM line
     jsr n50s            0000 ; PLL control data tst
                         0000 ;
     jsr n56s            0000 ; n56 PLL A/N counter   (RX:1440MHz)
                         0000 ;
     jsr n53t            0000 ; RX programming word
                         0000 ;
     jsr n54s            0000 ; TX programming word
     flag(f1 false)      0000 ;
     flag(f2 false)      0000 ;
     ret                 0000 ; return to idle loop

; pattern is running with 17.09us period
sample_hold:             0000 ; initial part of gain test
                         0000 ;
     flag(f2 false)      0000 ;
     cond f2             0000 ;
     cjmp . false        0000 ; **** HOLDING POINT ****
                         0000 ;
     jsr oce01           0000 ; oce permanently high
                         0000 ;
     jsr n50s            0000 ; PLL control data tst
                         0000 ;
     jsr n56s            0000 ; n56 PLL A/N counter   (RX:1440MHz)
                         0000 ;
     jsr n53t            0000 ; RX programming word
                         0000 ;
     jsr n54s            0000 ; TX programming word
     rpt 10              0001 ; trigger SMS via PM line
     rpt 500             0000 ; old ap measure holding point, new rpt 07.00
     jsr oce11           0000 ; sample&hold logic off, same as n55s
     flag(f1 false)      0000 ;
     flag(f2 false)      0000 ;
     ret                 0000 ; return to idle loop

oce01:                   0000 ; ocemode2:ocemode1 = 01
                         0100 ; LSB15           *
                         0100 ; LSB14           *
                         0100 ; LSB13           *
                         0100 ; MODENtst        *
                         0100 ;         MIXENtst        *
                         0100 ;         PDPFatst        *
                         0100 ;         TXCPENtst       *
                         0100 ; LO2tst          *
                         0100 ; RXON2tst        *    table 25
                         0100 ;         RXON1tst        *
                         0100 ; ocemode2        *    table 24
                         1100 ; ocemode1        *
                         0100 ; RX/TX-testaddr1 *    RX/TX testmode register address
                         0100 ; RX/TX-testaddr0 |
                         0100 ; baddr1          *    block address
                         0100 ; baddr0          |
     ret                 1010 

