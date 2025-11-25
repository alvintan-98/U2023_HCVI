/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFProg.cxx                
        VERSION NO.     : 1.24
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 02/16/11 13:27:05
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFProg.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFProg.cxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/21/05    First release of TIFFProg            ***/
/***  hho   1.2     04/21/05    Add if (Datalog) to a printf statement**/
/***  hho   1.3     09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Use enVision ev_update_vectors etic  ***/
/***                            to set RowData & RowAddr in          ***/
/***                            FuseFarmSet.                         ***/
/***                            Remove unused patterns from Threads  ***/
/***                            arguments: CheckROM_Norm, Program_Mg1B**/
/***                            Read_Norm, Read_Mg1B.                ***/
/***                            Remove FFStartCycles Enum.           ***/
/***                            Remove NReadVdd & NReadVPP from enum.***/
/***                            Add the error check if StrToProg is  ***/
/***                            not divisible by 32.                 ***/
/***                            Add the execution of RunAutoLoad pat.***/
/***                            before and after programming.        ***/
/***                            Turn off Datalog during comparison   ***/
/***                            of programmed rows & ZeroImage.      ***/
/***                            Use Margin Read instead of Normal Read */
/***                            to verify the programmed data.       ***/
/***                            Add re-programming of intended row   ***/
/***                            after Row 0 is successfully programmed.*/
/***                            Add testware send capability for     ***/
/***                            Efuse and DieID.                     ***/
/***                            Add the include of TWPDLexterns.hxx. ***/
/***                            Set LoadFuseScanChain to FALSE.      ***/
/***                            Remove PSDelay & use PSDelay value   ***/
/***                            sets in TIFuseFarmSupport.hxx.       ***/
/***                            Add PgmFFRow, CalErrAccum, TWPDLDieID***/
/***                            funcs                                ***/
/***                            Add PBitSuccess variable.            ***/
/***                            Change DevSuccess to DieIDSuccess var***/
/***                            Read & assign Row Accumulator to     ***/
/***                            AFUSE & Row Error code to RFUSE.     ***/
/***                            Change PgmRedunRow to PgmRow0.       ***/
/***                            Remove ParityChk variable.           ***/
/***  dvo   1.4     09/27/05    Include TWPDLGlobals.hxx             ***/
/***  hho   1.5     11/21/05    Update to correctly return MF_result ***/
/***                            for each site.                       ***/
/***                            Comment out FuseFarmSet on Outpin.   ***/
/***                            Add Delay after SetSupply.           ***/
/***  hho   1.6     12/19/05    Move the execution of PgmParityBits  ***/
/***                            after the intended row or            ***/
/***                            controller-based row programming     ***/
/***                            fails.                               ***/
/***                            Add the row data to RowImageToWrite  ***/
/***                            during the PgmParityBits.            ***/
/***  hho   1.7     12/21/05    Remove RepairSuccess variable        ***/
/***                            Remove the use of IncrementalImage & ***/
/***                            UpdateWriteImage in the ReProg loop. ***/
/***                            Remove duplicate SetSupply statements***/
/***                            Move PgmParityBits to after read &   ***/
/***                            compare controller-based row to      ***/
/***                            zeroimage.                           ***/
/***                            Remove PgmParityBits execution on the***/
/***                            failed of controller-based row.      ***/
/***                            Add the BuildRowAddr back into the   ***/
/***                            PgmParityBits function.              ***/
/***  hho   1.8     07/07/06    Remove the check for divisible of 32 ***/
/***                            bits on length of the input StrToProg.**/
/***                            If the length of input StrToProg is  ***/
/***                            not divisible by 32, pad the right end**/
/***                            of the input string with 0's to make ***/
/***                            the length divisible by 32.          ***/
/***  hho   1.9     07/31/06    Correct the padding of string to be  ***/
/***                            programmed.                          ***/
/***  hho   1.10    01/12/06    Add the C021 specific to TWPDLDieID. ***/
/***  hho   1.11    01/19/06    Add the C021_ALLBITS to TWPDLDieID.  ***/
/***  hho   1.12    04/24/07    Update FindRepairRow func.           ***/
/***                            Assign RepairRow to 0 when           ***/
/***                            RowAddr > NumRepairRows.             ***/
/***                            Add SetSupply for Margin level before***/
/***                            Read in PgmRow0.                     ***/
/***                            Remove static declaration of FFErrStr***/
/***  hho   1.13    09/24/07    Add dec2bin function.                ***/
/***                            Update default voltages to match PDK.***/
/***                            Add get_voltage_ps of VDDPin & VPPPin***/
/***                            from level object & restore these    ***/
/***                            levels before exit test method.      ***/
/***                            Use VPP & VDD levels from Level Object**/
/***                            to execute InitCheck & RunAutoLoad   ***/
/***                            patterns.                            ***/
/***                            Remove RunAutoLoad pattern at the end***/
/***                            of programming process.              ***/
/***                            Add the check for matching StrToProg ***/
/***                            to read string before program.       ***/
/***                            Compare StrToProg to read string to  ***/
/***                            determine PASS / FAIL result.        ***/
/***                            Add CalCRAStr & PgmCRABits functions.***/
/***                            Add Initial pattern execution of     ***/
/***                            Read_Mg0 & Read_Mg1A.                ***/
/***                            Add C021 & C014 CRA bits programming.***/
/***                            Add C021_GS60 & C014 CRA reg. read.  ***/
/***                            Add CheckRowData func to Pre-read row***/
/***                            before program.                      ***/
/***                            Add WP & RP programming capability.  ***/
/***                            Update Re-Prog and Re-Probe loops.   ***/
/***                            Update Re-Prog/Re-Probe to handle    ***/
/***                            case of Repair Bit programmed.       ***/
/***                            Add ParamCheck on NumRepairRows arg. ***/
/***                            Add TW send for NRRFUSE.             ***/
/***                            Update STRFUSE string to be MSB...LSB***/
/***                            and include WP, RP & Repair bits.    ***/
/***                            STRFUSE is formatted with            ***/
/***                              org<35-bit>exp<35-bit>act<35-bit>  ***/
/***                            Allow TW send on DIEID parameters    ***/
/***                            regardless DieID programming P or F. ***/
/***                            Update all existing func. to support ***/
/***                            above changes.                       ***/
/***  hho   1.14    10/17/07    Get GFUSE00 from ReturnString.       ***/
/***                            Add BuildProgData in CheckRowData fnc***/
/***                            Move all BuildProgData to after      ***/
/***                              Write_RowAddr.                     ***/
/***                            Remove the sending of DEVDESREV,     ***/
/***                              TESTCODE & DEVREMREPAIR to testware***/
/***                            if DEVSUCCESS = '0'.                 ***/
/***                            Correct the Write-Protect programming***/
/***                            flow within the parity programming   ***/
/***                            loop.                                ***/
/***  hho   1.15    03/10/08    Add RowPgmSuccess = TRUE after CRA   ***/
/***                            bit is successfully programmed to    ***/
/***                            avoid the skipping of WP/RP          ***/
/***                            programming.                         ***/
/***                            Add the check for RowPgmSuccess=FALSE***/
/***                            before enter the RepairBit loop.     ***/
/***  hho   1.16    03/10/08    Add Read/Write Protect programming to***/
/***                            row with no data bit when WP/RP      ***/
/***                            parity bits are set.                 ***/
/***  hho   1.17    03/24/08    Update TWPDLFFRow func. to send only ***/
/***                            zeroimage to testware when row RP bit***/
/***                            is set and RP bit is successfully    ***/
/***                            programmed.                          ***/
/***                            Add set_active_sets to correctly     ***/
/***                            program different efuse data for each***/
/***                            site and define site variable type as***/
/***                            ev_SiteNumber                        ***/
/***                            Initialize TotalRowAFUSE to zero in  ***/
/***                            at the beginning of each RowAddr loop***/
/***                            Send RowAFUSE to testware within the ***/
/***                            ReProgramming loop when all data bits***/
/***                            has been programmed correctly.       ***/
/***  hho   1.18    03/04/09    Add ContrlBasedRow variable in func. ***/
/***                            CheckRowData.                        ***/
/***                            Add return FALSE in PgmRow0nRedRow   ***/
/***                            if Row 0 != zeroimage.               ***/
/***                            Add capability to reprogram data row ***/
/***                            with bit 1 to 0. Use redundancy rows ***/
/***                            to repair the original row with the  ***/
/***                            expected data if input argument      ***/
/***                            ReProg1to0 is set to TRUE.  This     ***/
/***                            update is in ReProg section.         ***/
/***                            Correct the programming flow on the  ***/
/***                            row with repair bit blown.           ***/
/***  hho   1.19    02/11/10    Added C014_SR70 technology to enum 8.***/
/***                            Update ResolveVoltages function      ***/
/***                            to support different technologies'   ***/
/***                            default VPP and VDD levels per       ***/
/***                            PDK's eFuse programming specification***/
/***                            version 1.5.                         ***/
/***                            Update the ParamCheck to check for   ***/
/***                            valid NumRepairRows:                 ***/
/***                            - Non-C014_SR70 ctlr = 1,3,5 or 9.   ***/ 
/***                            -     C014_SR70 ctlr = 0,2 or 4.     ***/
/***  hho   1.20    05/04/10    Update ResolveVoltages function      ***/
/***                            to support different technologies'   ***/
/***                            default VPP and VDD levels per       ***/
/***                            PDK's eFuse programming specification***/
/***                            version 1.8.                         ***/
/***                            Update all functions to use string   ***/
/***                            variable ParityBits to handle        ***/
/***                            different control bit length between ***/
/***                            SR70 and previous technologies.      ***/
/***                            Update functions to eliminate the use***/
/***                            of Row 0 for repair row in SR70 tech.***/
/***                            Update programming functions to      ***/
/***                            capture programmed data from         ***/
/***                            Check_RowData label in FuseFarm      ***/
/***                            program pattern.                     ***/
/***                            Update programming flow to use       ***/
/***                            different repair schemes between SR70***/
/***                            and previous technologies.           ***/
/***                            C027 repair scheme:                  ***/
/***                              1) Controller-based row: program   ***/
/***                                 bit 32 to mark the bad row.     ***/
/***                              2) Use Native Redundant row.       ***/
/***                            C021 & GS70 repair scheme:           ***/
/***                              1) CRA bits for single bit fail    ***/
/***                              2) Controller-based row: program   ***/
/***                                 bit 32 to mark the bad row.     ***/
/***                                 If fails, program CRA bits      ***/
/***                                 '001111' to program bit 32.     ***/
/***                              3) Use Row 0 & Native Redundant row***/
/***                            SR70 repair scheme:                  ***/
/***                              1) CRA bits for single bit fail    ***/
/***                              2) Controller-based row: program   ***/
/***                                 CRA string '001111' to mark     ***/
/***                                 the bad row.                    ***/
/***                            Issue error message if EnableFFRedun ***/
/***                            equals TRUE when Technology equals   ***/
/***                            C014_SR70 and force                  ***/
/***                            EnableFFRedun = TRUE.                ***/
/***                            Param Check for input string length  ***/
/***                            only when Technology is not SR70 to  ***/
/***                            allow TMSC memory 4096 max bits.     ***/
/***  rhq   1.21    05/25/10    Fix CRA bit display for Technology=8 ***/
/***  rhq   1.22    06/29/10    Prevent abort if data is all zeroes  ***/
/***                            and one of the parity bits is set    ***/
/***  law   1.24    02/11/11    Fix for ASIC alert 820               ***/
/***                            For Technologies C021_GS60 and C014  ***/
/***                            make sure only program fuses once    ***/
/***                            - mask previously programmed fuses   ***/
/***                            - mask previously programmed RP/WP   ***/
/***                            - force controller based repair if   ***/
/***                              bit 40 is to be programmed         ***/
/***********************************************************************/

//******************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// *
// * Module : TIFFProg.cxx
// * Purpose: Microflow method to program the FuseFarm rows
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     04/21/05       First release of TIFFProg.
// *                           This preliminary test method will have the capability to: 
// *                           1. Program the specified FuseFarm rows. 
// *                           2. Re-program the specified FuseFarm rows. 
// *                           3. Repair the unsuccessfully programmed FuseFarm rows. 
// *                              with the controller-based rows or active redundant row. 
// *                           4. Program the Repair bit on 
// *                              the unsuccessfully programmed FuseFarm rows. 
// *                           5. Support single site only 
// *                           6. No testware send capability in this version.  
// * HongHo     09/21/05       This version is supported by R12.2.x OS and later only.
// *                           Use enVision ev_update_vectors etic to set RowData & RowAddr in FuseFarmSet.
// *                           Remove unused patterns from Threads arguments: 
// *                               CheckROM_Norm, Program_Mg1B
// *                               Read_Norm, Read_Mg1B.
// *                           Remove FFStartCycles Enum.           
// *                           Remove NReadVdd & NReadVPP from enum.
// *                           Add the error check if StrToProg is not divisible by 32.    
// *                           Add the execution of RunAutoLoad pattern before & after programming. 
// *                           Turn off Datalog during comparison of programmed rows & ZeroImage.
// *                           Use Margin Read instead of Normal Read to verify programmed data.
// *                           Add re-programming of intended row after Row 0 is successfully programmed.
// *                           Add testware send capability for Efuse and DieID.
// *                           Add the include of TWPDLexterns.hxx.
// *                           Set LoadFuseScanChain to FALSE.
// *                           Remove PSDelay & use PSDelay value sets in TIFuseFarmSupport.hxx.
// *                           Add PgmFFRow, CalErrAccum, TWPDLDieID funcs                                
// *                           Add PBitSuccess variable.            
// *                           Change DevSuccess to DieIDSuccess variable
// *                           Read & assign Row Accumulator to AFUSE & Row Error code to RFUSE.
// *                           Change PgmRedunRow to PgmRow0.       
// *                           Remove ParityChk variable.           
// * HongHo     11/21/05       Update to correctly return MF_result for each site. 
// *                           Comment out FuseFarmSet on Outpin to avoid the invalid  
// *                           L/H alias warning message from ev_update_vectors etic.  
// *                           Add Delay after SetSupply.
// * HongHo     12/19/05       Move the execution of PgmParityBits after the intended row 
// *                           or controller-based row programming fails. 
// *                           Add the row data to RowImageToWrite during the PgmParityBits.
// * HongHo     12/19/05       Remove RepairSuccess variable        
// *                           Remove the use of IncrementalImage & UpdateWriteImage in 
// *                           the ReProg loop. Use the expected image in the reprogramming.
// *                           The FF Controller is designed not to program the already blown bits.
// *                           This change is done to make sure the accummulator # is correct.
// *                           Remove duplicate SetSupply statements
// *                           Move PgmParityBits to after read & compare controller-based 
// *                           row to zeroimage. Only program the Repair bit on the intended row   
// *                           if the controller-based row is available to use for repair.
// *                           The flow is:
// *                            If controller-based row = zeroimage
// *                            { If Repair Bit is set to 1
// *                                   Program Repair bit 
// *                                   If Repair bit programming PASSES
// *                                      Program controller-based row
// *                                      If controller-based row programming FAILS
// *                                         {Program the intended row address on row 0
// *                                          Program the Active Redundant row with expected image}
// *                                      Else return PASS result
// *                                   Else {Program the intended row address on row 0
// *                                         Program the Active Redundant row with expected image}
// *                                Else {Program the intended row address on row 0
// *                                      Program the Active Redundant row with expected image}
// *                            }
// *                            Else {Program the intended row address on row 0
// *                                  Program the Active Redundant row with expected image}     
// *                           Remove PgmParityBits execution on the failed of controller-based row.
// *                           Add the BuildRowAddr back into the PgmParityBits function.
// * HongHo     07/07/06       Remove the check for divisible of 32 bits on length of the input StrToProg.
// *                           If the length of input StrToProg is not divisible by 32, pad the right end
// *                           of the input string with 0's to make the length divisible by 32.
// * HongHo     07/31/06       Correct the padding of string to be programmed.
// * HongHo     01/12/07       Add the C021 specific to TWPDLDieID.
// * HongHo     01/19/07       Add the C021_ALLBITS to TWPDLDieID.
// * HongHo     04/24/07       Update FindRepairRow func. 
// *                           Assign RepairRow to 0 when RowAddr > NumRepairRows.
// *                           Add SetSupply for Margin level before Read in PgmRow0. 
// *                           Remove static declaration of FFErrStr. 
// * HongHo     09/24/07       Add dec2bin function. 
// *                           Update default voltages to match PDK.
// *                           Add get_voltage_ps of VDDPin & VPPPin from level object 
// *                           & restore these levels before exit test method.
// *                           Use VPP & VDD levels from Level Object to execute 
// *                           InitCheck & RunAutoLoad patterns.
// *                           Remove RunAutoLoad pattern at the end of programming process.
// *                           Add the check for matching StrToProg to read string before program.
// *                           Compare StrToProg to read string to determine PASS / FAIL result.
// *                           Add CalCRAStr & PgmCRABits functions.
// *                           Add Initial pattern execution of Read_Mg0 & Read_Mg1A.
// *                           Add C021 & C014 CRA bits programming.
// *                           Add C021_GS60 & C014 CRA reg. read.
// *                           Add CheckRowData func to Pre-read row before program.
// *                           Add WP & RP programming capability.
// *                           Update Re-Prog and Re-Probe loops.
// *                           Update Re-Prog/Re-Probe to handle case of Repair Bit programmed.
// *                           Add ParamCheck on NumRepairRows arg.
// *                           Add TW send for NRRFUSE.
// *                           Update STRFUSE string to be MSB...LSB and include WP, RP & Repair bits.
// *                           STRFUSE is formatted with org<35 bits>exp<35 bits>act<35 bits>.
// *                           Allow TW send on DIEID parameters regardless DieID programming P or F.
// *                           Update all existing functions to support above changes.
// * HongHo     10/17/07       Get GFUSE00 from ReturnString.
// *                           Add BuildProgData in CheckRowData function.
// *                           Move all BuildProgData to after Write_RowAddr.
// *                           Remove the sending of DEVDESREV, TESTCODE & DEVREMREPAIR  
// *                           to testware if DEVSUCCESS = '0'.
// *                           Correct the Write-Protect programming flow within the parity programming loop.
// * HongHo     03/10/08       Add RowPgmSuccess = TRUE after CRA bit is successfully programmed to
// *                           avoid the skipping of WP/RP programming.
// *                           Add the check for RowPgmSuccess=FALSE before enter the RepairBit loop.
// * HongHo     03/10/08       Add Read/Write Protect programming to row with no data bit when WP/RP
// *                           parity bits are set.
// * HongHo     03/24/08       Update TWPDLFFRow func. to send only zeroimage to testware when row RP bit
// *                           is set and RP bit is successfully programmed.
// *                           Add set_active_sets to correctly program different efuse data for each
// *                           site and define site variable type as ev_SiteNumber.
// *                           Initialize TotalRowAFUSE to zero in at the beginning of each RowAddr loop
// *                           Send RowAFUSE to testware within the ReProgramming loop when all data bits
// *                           has been programmed correctly.
// * HongHo     03/04/09       Add ContrlBasedRow variable in func. CheckRowData.
// *                           Add return FALSE in PgmRow0nRedRow if Row 0 != zeroimage.
// *                           Add capability to reprogram data row with bit 1 to 0. Use redundancy rows
// *                           to repair the original row with the expected data if input argument
// *                           ReProg1to0 is set to TRUE.  This update is in ReProg section.
// *                           Correct the programming flow on the row with repair bit blown.
// * HongHo     02/11/10       Added C014_SR70 technology to enum 8.   
// *                           Update ResolveVoltages function to support different technologies' 
// *                           default VPP and VDD levels per       
// *                           PDK's eFuse programming specification version 1.5. 
// *                           Update the ParamCheck to check for valid NumRepairRows:
// *                           The valid NumRepairRows for 
// *                           - Non-C014_SR70 controller are 1,3,5 or 9.
// *                           -     C014_SR70 controller are 0,2 or 4.
// * HongHo     05/04/10        Update ResolveVoltages function to support different technologies'
// *                            default VPP and VDD levels per PDK's eFuse programming specification
// *                            version 1.8.
// *                            Update all functions to use string variable ParityBits to handle
// *                            different control bit lengths between SR70 and previous technologies.
// *                            Update functions to eliminate the use of Row 0 for repair row in SR70 tech.
// *                            Update programming functions to capture programmed data from
// *                            Check_RowData label in FuseFarm program pattern.
// *                            Update programming flow to use different repair schemes between SR70
// *                            and previous technologies.
// *                            C027 repair scheme:
// *                              1) Controller-based row: program bit 32 to mark the bad row.
// *                              2) Use Native Redundant row.   
// *                            C021 & GS70 repair scheme:   
// *                              1) CRA bits for single bit fail
// *                              2) Controller-based row: program bit 32 to mark the bad row.
// *                                 If fails, program CRA bits '001111' to program bit 32.
// *                              3) Use Row 0 & Native Redundant row.
// *                            SR70 repair scheme:
// *                              1) CRA bits for single bit fail
// *                              2) Controller-based row: program CRA string '001111' to mark the bad row.
// *                            Issue error message if EnableFFRedun equals TRUE when Technology equals
// *                            C014_SR70 and force EnableFFRedun = TRUE.
// *                            Param Check for input string length only when Technology is not SR70 to
// *                            allow TMSC memory 4096 max bits.
// *                            
// * ReneQ      05/18/2010      Fix CRA bit display for Technology = 8 
// *
// * LanceW     02/11/2011      for C021_GS60 and C014 technologies mask previously programmed fuses including WP/RP bits
//                              if bit 40 is to be programmed force controller based repair or row 0 repair
//******************************************************************************
  
#include "TIFFProg.hxx"
#include "TIFFProg.mid"
#include "TIFuseFarmSupport.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


#define LoadFuseScanChain FALSE
#define DEBUGPRINT 0

// static means the values of these are valid in this file only and not shared
// with other methods like TIFFReadDieID. Even if these are declared global 
// and static there.

static int32 FFRunTimeParamChk = 0;
static int32 InitialExecution = 1;

extern ev_multi_str FuseFarmGoldenString;
extern ev_multi_int32 FuseFarmGoldenStartRow;

char FFErrStr[BIGBUFSIZE] = "";


// CLASS DECLARATION ***********************************************************

//----- Many of the parameters to this methods will be passed in as arrays. ------//
//----- Arrays can have different meanings based on technology.  Enums help ------//
//----- sort things out.  					                                ------//

void dec2bin(long decimal, char *binary)
{
  int  k = 0, n = 0;
  int  neg_flag = 0;
  int  remain;
  char temp[80];
  // take care of negative input
  if (decimal < 0) {      
    decimal = -decimal;
    neg_flag = 1;
  } 
  do  {
    remain    = decimal % 2;
    decimal   = decimal / 2;   // whittle down decimal 
    temp[k++] = remain + 0x30; // makes characters 0 or 1 
  } while (decimal > 0);
  if (neg_flag)
    temp[k++] = '-';           // add back - sign
  else
    temp[k++] = ' ';           // or space
  while (k >= 0) {
     binary[n++] = temp[--k];  // reverse spelling
  }
  binary[n-1] = 0;             // end with NULL
}

enum FFThreads {
        InitCheck = 0,
        CheckROM_Mg0,
        RunAutoLoad,
        Program_Mg1A,
        Read_Mg0,
        Read_Mg1A,
        num_threads
};
enum FFVddVoltages {
        InitChkVdd = 0,
        RunAutoLoadVdd,
        ProgVdd,
        MReadVdd,
        num_vdd_voltages
};
enum FFVppVoltages {
        InitChkVpp = 0,
        RunAutoLoadVpp,
        ProgVpp,
        MReadVpp,
        num_vpp_voltages
};

 //Actual voltage array to be used.  Will be filled with defaults + user inputs
static ev_ArrayFloat FFVddArray[num_vdd_voltages];
static ev_ArrayFloat FFVppArray[num_vpp_voltages];

//Defaults for the technologies per Voltage programming spec 1.8 & TSMC spec 
static ev_ArrayFloat defvdd_C027_R1p21[num_vdd_voltages] = { 1.8, 1.8, 1.8, 1.8 };   // C027.0 GS50 spec
static ev_ArrayFloat defvdd_C027_R1p33[num_vdd_voltages] = { 1.9, 1.9, 1.9, 1.9 };   // C027.A SR50 spec
static ev_ArrayFloat defvdd_C021_M[num_vdd_voltages]     = { 1.7, 1.7, 1.7, 1.7 };   // C021.M GS60 spec
static ev_ArrayFloat defvdd_C021_A[num_vdd_voltages]     = { 1.1, 1.1, 1.1, 1.1 };   // C021.A SR60 spec
static ev_ArrayFloat defvdd_C014_M[num_vdd_voltages]     = { 1.1, 1.1, 1.1, 1.1 };   // C014.M GS70 spec
static ev_ArrayFloat defvdd_C014_P[num_vdd_voltages]     = { 0.8, 0.8, 0.8, 0.8 };   // C014.P SR70 spec

static ev_ArrayFloat defvpp_C027_R1p21[num_vpp_voltages] = { 1.8, 1.8, 2.8, 1.8 };   // C027.0 GS50 spec
static ev_ArrayFloat defvpp_C027_R1p33[num_vpp_voltages] = { 1.9, 1.9, 1.9, 1.9 };   // C027.A SR50 spec
static ev_ArrayFloat defvpp_C021_M[num_vpp_voltages]     = { 1.7, 1.7, 1.9, 1.7 };   // C021.M GS60 spec
static ev_ArrayFloat defvpp_C021_A[num_vpp_voltages]     = { 1.1, 1.1, 2.0, 1.1 };   // C021.A SR60 spec
static ev_ArrayFloat defvpp_C014_M[num_vpp_voltages]     = { 1.1, 1.1, 1.7, 1.1 };   // C014.M GS70 spec
static ev_ArrayFloat defvpp_C014_P[num_vpp_voltages]     = { 0.8, 0.8, 1.8, 0.8 };   // C014.P SR70 spec


static int32 ResolveVoltages(evc_ArrayId vddvoltages, evc_ArrayId vppvoltages, int32 technology) {

  int32  argvddindex = 0;
  int32  argvppindex = 0;
  int32  ii;
  ev_ArrayFloat* argFFVddArray = NULL;
  ev_ArrayFloat* argFFVppArray = NULL;

  if (FFVddArray == NULL || FFVppArray == NULL) {
    EVm_error("Couldn't create default Voltage Arrays\n", __FILE__, __LINE__);
    return(-1);  
  }
  //If not null, then reset them
  for (ii = 0; ii < num_vdd_voltages; ii++) 
    FFVddArray[ii] = 0.0;
  for (ii = 0; ii < num_vpp_voltages; ii++) 
    FFVppArray[ii] = 0.0;

  //Get the values passed in, if any...  Asume user knows the order...
  if (vddvoltages.IsValid() && vppvoltages.IsValid()) {
    argvddindex = vddvoltages.GetNumPoints();
    argFFVddArray = vddvoltages.GetFloatArray();
    argvppindex = vppvoltages.GetNumPoints();
    argFFVppArray = vppvoltages.GetFloatArray();
  }

  if (argvddindex != num_vdd_voltages || argFFVddArray == NULL) {
    argvddindex = 0;
  }
  if (argvppindex != num_vpp_voltages || argFFVppArray == NULL) {
    argvppindex = 0;
  }

  for (ii = 0; ii < num_vdd_voltages ; ii++) {
    if (ii < argvddindex && argFFVddArray[ii] > 0.0 ) //If user passed us a valid value
      FFVddArray[ii] = argFFVddArray[ii];
    else { //If user defaulted this value
      switch (technology) {
              case  0 : FFVddArray[ii] = defvdd_C027_R1p21[ii]; break;
              case  1 : FFVddArray[ii] = defvdd_C027_R1p33[ii]; break;
              case  2 : 
              case  3 :  
              case  4 :  
              case  5 : FFVddArray[ii] = defvdd_C021_A[ii]; break; 
              case  6 : FFVddArray[ii] = defvdd_C021_M[ii]; break;
              case  7 : FFVddArray[ii] = defvdd_C014_M[ii]; break;
              case  8 : FFVddArray[ii] = defvdd_C014_P[ii]; break;
      } // end switch 
    }
    //Check 'em
    if ( FFVddArray[ii] == 0.0) return -1;
  }
  for (ii = 0; ii < num_vpp_voltages ; ii++) {
    if ( ii < argvppindex && argFFVppArray[ii] > 0.0 ) //If user passed us a valid value
      FFVppArray[ii] = argFFVppArray[ii];
    else { //If user defaulted this value
      switch (technology) {
              case  0 : FFVppArray[ii] = defvpp_C027_R1p21[ii]; break;
              case  1 : FFVppArray[ii] = defvpp_C027_R1p33[ii]; break;
              case  2 : 
              case  3 :  
              case  4 :  
              case  5 : FFVppArray[ii] = defvpp_C021_A[ii]; break; 
              case  6 : FFVppArray[ii] = defvpp_C021_M[ii]; break;
              case  7 : FFVppArray[ii] = defvpp_C014_M[ii]; break;
              case  8 : FFVppArray[ii] = defvpp_C014_P[ii]; break;
      } // end switch 
    }
    //Check 'em
    if ( FFVppArray[ii] == 0.0) return -1;
  }
  return 0;

}      

boolean TWPDLDieID (EV_String &ReturnString, boolean DevSuccess, int32 NFUSE,
                      boolean Datalog, int Technology, ev_SiteNumber &site) {

 EV_String DEVSUCCESS("");
 EV_String DEVDESREV("");
 EV_String DEVMEMREPAIR("");
 EV_String DEVTESTCODE("");
 EV_String DEVREG = "0b";
 int32 GFUSE = 0;
 
 // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 0)
 int DESREVEnd     =  63;  int DESREVStart   =  60;
 int TSTCODEEnd    =  64;  int TSTCODEStart  =  64;
 int MEMRPEnd      =  65;  int MEMRPStart    =  65;

 // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 1)
 if (Technology == 1) {
     DESREVEnd     =  64;  DESREVStart   =  60;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
 }
 if ((Technology >= 2) && (Technology <= 8)) { // C021 & C014
     DESREVEnd     = 100;  DESREVStart   =  96;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      = 101;  MEMRPStart    = 101;
 }

 if (strlen(ReturnString) < MAXNUMBITS) {
     printf("\n\nThere is only %d bits in this array. "
            "In order to send DieID data to Testware, array needs %d bits.\n", strlen(ReturnString), MAXNUMBITS);
     return FALSE;
 }    
      
 // Convert 128-bit string into integer array
 int   bitcntr = 0;
 int32 d[MAXNUMBITS];
 for (bitcntr = (MAXNUMBITS-1); bitcntr > -1; bitcntr--) {
     d[bitcntr] = (ReturnString[bitcntr] == '0') ? 0  : 1;
     if (d[bitcntr] == 1) GFUSE++;
     if (DEBUGPRINT) printf("dbit%d = %d\n",bitcntr,d[bitcntr]);
 }   

 //***********************   Get DEVREG   *************************//
 DEVREG.concatSprintf("%s", ReturnString.getSafeString());  
 
 //********************    Get DEVSUCCESS *************************//
 DEVSUCCESS.sprintf("%d", DevSuccess);
 
 if (DevSuccess) {

   //*********************** Get Revision Code **********************//
   unsigned32 intdesrev = 0;
 
   for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
     intdesrev = intdesrev*2 + d[revcode_cntr];
   }
   DEVDESREV.sprintf("%c", ((intdesrev != 0) ? (intdesrev+64) : 'Z'));
         
   //*********************** Get Mem Repair Code ********************//
   unsigned32 intmemrp = 0;
 
   for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
     intmemrp = intmemrp*2 + d[rambit_cntr];
   }  
   DEVMEMREPAIR.sprintf("%d", intmemrp);

   //************** Get Test Code / Memory Fail *********************//
   if (Technology == 0) {     

     unsigned32 inttstcode = 0;
     for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
         inttstcode = inttstcode*2 + d[tbit_cntr];
     }
     DEVTESTCODE.sprintf("%d", inttstcode);

   }

 } // end if (DevSuccess)
 
 // Print to Dataviewer
 if (Datalog) {
     printf("\n\n");
     printf("NFUSE00:         %d\n",NFUSE);
     printf("GFUSE00:         %d\n",GFUSE); 
   if (DevSuccess) {
     printf("DEVDESREV:       %s\n",(const char*)DEVDESREV);
     printf("DEVMEMREPAIR:    %s\n",(const char*)DEVMEMREPAIR);
     if (Technology == 0) 
       printf("DEVTESTCODE:     %s\n",(const char*)DEVTESTCODE);
   }
     printf("DEVSUCCESS:      %s\n",(const char*)DEVSUCCESS);
     printf("DEVREG:          %s\n",(const char*)DEVREG);
 }
 

 int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
 evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
 TWPDLControlData = &ControlLog;
 evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
 TWPDLData = &Log;

 //Log Testware Data
 if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { /* OK to log */
      const char *Units = NULL; int N = 0;
      boolean r[32]; 
     
      r[N++] = LogData(TWPDLData, "NFUSE00", NFUSE, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, "GFUSE00", GFUSE, TWMinimumData, Units, site); 
      r[N++] = LogData(TWPDLData, "DEVSUCCESS",   (const char *)DEVSUCCESS  , TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, "DEVREG",       (const char *)DEVREG      , TWMinimumData, Units, site);

      if (DevSuccess) {
        r[N++] = LogData(TWPDLData, "DEVDESREV",    (const char *)DEVDESREV   , TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, "DEVMEMREPAIR", (const char *)DEVMEMREPAIR, TWMinimumData, Units, site);
        if (Technology == 0)
          r[N++] = LogData(TWPDLData, "DEVTESTCODE",  (const char *)DEVTESTCODE , TWMinimumData, Units, site);
      }
      
    } // end if
 } // end if 

 return TRUE;
 
}  // end TWPDLDieID    


boolean TWPDLFFRow (FuseFarmRowImage RowImageToWrite, FuseFarmRowImage RowImageFromRead, 
                    boolean WPSet, boolean RPSet, int RepairSet,
                    int32 RowNum, int32 BlkNum, int32 CtlrNum, int32 AFUSE, int32 RFUSE, 
                    int32 NRRFUSE, boolean Redun, boolean RPProgrammed, int PreRPPgmGFUSE, 
                    int Technology, boolean Datalog, ev_SiteNumber &site) {
  

  char CtlrNumStr[3] = "";
  char BlkNumStr[3] = "";
  char RowNumStr[3] = "";
  char NFUSEvar[64] = "";
  char GFUSEvar[64] = "";
  char AFUSEvar[64] = "";
  char RFUSEvar[64] = "";
  char STRFUSEvar[64] = "";
  char NRRFUSEvar[64] = "";
  char FROMRowData[150]  = "";
  char FROMRowDataAct[64]  = "";
  char FROMRowDataExp[64]  = "";
  char zeroimage[64]  = "";
  int32 comp_result = 0;
  int32 NFUSE = 0;
  int32 GFUSE = 0;
  EV_String ParityBits("");
   
  FuseFarmRowImage ZeroImage; 
  ZeroImage.Set(0);  
  NFUSE = RowImageToWrite.NumberOfFuse();
  RowImageFromRead.PrintToStr(FROMRowDataAct);
  FlipString(FROMRowDataAct);  
  RowImageFromRead.GetProtectBits(Technology, ParityBits);

  if (CtlrNum < 10) { sprintf(CtlrNumStr, "0%d", CtlrNum); }
  else sprintf(CtlrNumStr, "%d", CtlrNum);

  if (BlkNum < 10) { sprintf(BlkNumStr, "0%d", BlkNum); }
  else sprintf(BlkNumStr, "%d", BlkNum);
    
  if (RowNum < 10) { sprintf(RowNumStr, "0%d", RowNum); }
  else sprintf(RowNumStr, "%d", RowNum);

  if (Redun) {
    sprintf(NFUSEvar,  "NFUSE%sB%sRD",    CtlrNumStr, BlkNumStr); 
    sprintf(GFUSEvar,  "GFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(AFUSEvar,  "AFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(RFUSEvar,  "RFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(STRFUSEvar,"STRFUSE%sB%sRD ", CtlrNumStr, BlkNumStr);
  } 
  else {
    sprintf(NFUSEvar,  "NFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr); 
    sprintf(GFUSEvar,  "GFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(AFUSEvar,  "AFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(RFUSEvar,  "RFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(STRFUSEvar,"STRFUSE%sB%sR%s", CtlrNumStr, BlkNumStr, RowNumStr);
  }
  sprintf(NRRFUSEvar,"NRRFUSE%sB%s", CtlrNumStr, BlkNumStr);


  
  if (RPSet && RPProgrammed) {
    GFUSE = PreRPPgmGFUSE;
    ZeroImage.PrintToStr(zeroimage);
    if (Technology == 8) 
      sprintf(FROMRowData, "org%d%d%sexp%d%d%sact%s%s", WPSet, RPSet, zeroimage,
              WPSet, RPSet, zeroimage, ParityBits.getSafeString(), zeroimage);  
    else 
      sprintf(FROMRowData, "org%d%d0%sexp%d%d%d%sact%s%s", WPSet, RPSet, zeroimage,
              WPSet, RPSet, RepairSet, zeroimage, ParityBits.getSafeString(), zeroimage); 
     
  }
  else {
    GFUSE = RowImageFromRead.NumberOfFuse();
    RowImageToWrite.PrintToStr(FROMRowDataExp);
    FlipString(FROMRowDataExp);  
    if (Technology == 8) 
      sprintf(FROMRowData, "org%d%d%sexp%d%d%sact%s%s", WPSet, RPSet, FROMRowDataExp,
              WPSet, RPSet, FROMRowDataExp, ParityBits.getSafeString(), FROMRowDataAct);  
    else 
      sprintf(FROMRowData, "org%d%d0%sexp%d%d%d%sact%s%s", WPSet, RPSet, FROMRowDataExp,
              WPSet, RPSet, RepairSet, FROMRowDataExp, ParityBits.getSafeString(), FROMRowDataAct);
  }

 // Print to Dataviewer
 if (Datalog) {
     printf("\n");
     printf("%s:\t   %d\n", NFUSEvar, NFUSE);
     printf("%s:\t   %d\n", GFUSEvar, GFUSE); 
     printf("%s:\t   %d\n", AFUSEvar, AFUSE); 
     printf("%s:\t   %d\n", RFUSEvar, RFUSE); 
     printf("%s:\t   %d\n", NRRFUSEvar, NRRFUSE); 
     printf("%s:   %s\n",   STRFUSEvar, FROMRowData);
 }
 

 int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
 evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
 TWPDLControlData = &ControlLog;
 evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
 TWPDLData = &Log;

 //Log Testware Data
 if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { 
      const char *Units = NULL; int N = 0;
      boolean r[32]; 
     
      r[N++] = LogData(TWPDLData, NFUSEvar, NFUSE, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, GFUSEvar, GFUSE, TWMinimumData, Units, site); 
      r[N++] = LogData(TWPDLData, AFUSEvar, AFUSE, TWMinimumData, Units, site); 
      r[N++] = LogData(TWPDLData, RFUSEvar, RFUSE, TWMinimumData, Units, site); 
      r[N++] = LogData(TWPDLData, NRRFUSEvar, NRRFUSE, TWMinimumData, Units, site); 
      r[N++] = LogData(TWPDLData, STRFUSEvar, FROMRowData, TWMinimumData, Units, site); 

    } // end if
 } // end if 

 return TRUE;
 
}  // end TWPDLFFRow    


int32 FindRepairRow(int Technology, int RowAddr, int NumRepairRows, int &OddRepaired, 
                    int &EvenRepaired, int &BadRepRow, int &RepairRow) {

  int Remain = 0;
      RepairRow = 0;
      
  switch (NumRepairRows) {
         case 0    : 
         case 1    : if (Technology == 8)
		     	 RepairRow = RowAddr;
		     else RepairRow = 0;
                     break;      
         case 2    :
         case 3    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else {       	             
                        Remain = RowAddr % 2;        
                        if (Remain == 1) {
                           if (OddRepaired > 0) BadRepRow = 1;
                           else { RepairRow = 2; OddRepaired++; }
                        }
                        else {
                           if (EvenRepaired > 0) BadRepRow = 1;
                           else { RepairRow = 1; EvenRepaired++; }
                        }
                     }
                     break;  
         case 4    :
         case 5    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else RepairRow = (RowAddr % 4) + 1;       
                     break;
         case 9    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else RepairRow = (RowAddr % 8) + 1;       
                     break;
  }
  return RepairRow;
      
} // end FindRepairRow


boolean CheckRowData(int &RowAddr, boolean &CntrlBasedRow, int BlkNum, int PgmThrd, int ReadThrd, int NumRepairRows,
                     evc_Pgid InPin, evc_Pgid OutPin, evc_Pgid VddPin, evc_Pgid VppPin, 
                     boolean Datalog, int Technology, ev_SiteNumber site, 
                     FuseFarmRowImage &OrgImageFromRead, FuseFarmRowImage &RowImageFromRead, 
                     boolean &WPProgrammed, boolean &RPProgrammed, int &RowRepaired) { 

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage RowReadCRA, RowProgErrReg;
  RowImageFromRead.Set(0);  
  RowProgErrReg.Set(0);
  RowReadCRA.Set(0);  
  EV_String ParityBits("");
  WPProgrammed = FALSE;
  RPProgrammed = FALSE;
  RowRepaired = 0;
  CntrlBasedRow = FALSE;
  char buff[BUFSIZE];
  EV_String ProgCode = "HHHLL";
  EV_String CRAbits("");
  char CRAReg[33] = "";
  int CRAStart;           
  int CRAEnd;
  int bitcntr;

  if ((Technology >= 6) && (Technology <= 8)) {
      CRAStart = 0;      CRAEnd = 5;
  }
  else {
      CRAStart = 22;      CRAEnd = 27;
  }


  FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
  FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 2) && (Technology <= 5))
    FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  OrgImageFromRead = RowImageFromRead;

//if (site==1) RowImageFromRead.Set(832176128);
//if (site==2) RowImageFromRead.Set(56000512);
    
  // Determine if Row is Repaired.
  if (Technology == 8) 
     RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
  else 
     RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
         
  if (RowRepaired) { // Row is repaired.  Proceed to Read from Controller-based Row

     if (Datalog) {
       if ((Technology >= 2) && (Technology <= 8)) {
         // extract CRA bits from RowReadCRA
         RowReadCRA.PrintToStr(CRAReg);
         for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
            CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
         }

         if (Technology == 8)
           sprintf(buff, "\t     [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", CRAbits.getSafeString(), ParityBits.getSafeString());
         else 
           sprintf(buff, "\t     [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", CRAbits.getSafeString(), ParityBits.getSafeString());
         RowImageFromRead.Print((const char*)buff); 
       } // if ((Technology >= 2) && (Technology <= 8))
       else {
         sprintf(buff, "\t     [WP:RP:Repr]:[D0:D31] => %s", ParityBits.getSafeString());
         RowImageFromRead.Print((const char*)buff); 
       }
    } // end Datalog

    int RepairRow = 0;
    int OddRepaired = 0;
    int EvenRepaired = 0;
    int BadRepRow = 0;
    FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);
    if (Datalog) printf("\tRepair Bit on Row %d programmed.  "
                        "Reading from Redundant Row %d.\n", RowAddr, RepairRow);
    FFOper.BuildRowBlockAddr(BlkNum, RepairRow); 
    FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
    FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);
    if ((Technology >= 2) && (Technology <= 5))
      FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RepairRow, site);
    if ((Technology >= 6) && (Technology <= 8))
      FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RepairRow, site);
    RowImageFromRead.GetProtectBits(Technology, ParityBits);
    RowAddr = RepairRow;
    CntrlBasedRow = TRUE;
  } // if (RowRepaired)
  
  
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

  FFOper.BuildProgData(RowImageFromRead, ParityBits);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", ProgCode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 

  // if the RPFromRead = 1 and Read Image are all 0's, RP bit is programmed
  if ((Technology >= 6) && (Technology <= 8)) {
    char ReadImage[33] = "";
    RowImageFromRead.PrintToStr(ReadImage);
    if (Technology == 8) { 
      if ((strcmp(ParityBits.getSafeString(), "10") == 0) && (strspn(ReadImage,"0") == strlen(ReadImage))) 
         RPProgrammed = TRUE;
    } 
    else {
      if ((ParityBits[1] == '1') && (strspn(ReadImage,"0") == strlen(ReadImage))) 
         RPProgrammed = TRUE;
    }
  }

  // if ErrorCode = '01100', WP is programmed
  char ProgErr[33] = "";
  int32 Mydata[33];
  int Error = 0;
  int ErrStart = 0;     int ErrEnd = 4;   
  RowProgErrReg.PrintToStr(ProgErr);
  for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
    Mydata[bitcntr] = (ProgErr[bitcntr] == '0') ? 0 : 1;
    Error = Error*2 + Mydata[bitcntr];
  }   
  if (Error == 6) WPProgrammed = TRUE;
  
  // check row repaired
  if (Technology == 8) 
     RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
  else 
     RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
 
  if (Datalog) {
     if ((Technology >= 2) && (Technology <= 8)) {
       // extract CRA bits from RowReadCRA
       strcpy(CRAReg, "");
       CRAbits = "";
       RowReadCRA.PrintToStr(CRAReg);
       for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
           CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
       }
       if (Technology == 8)
          sprintf(buff, "\t     [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", CRAbits.getSafeString(), ParityBits.getSafeString());
       else 
          sprintf(buff, "\t     [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", CRAbits.getSafeString(), ParityBits.getSafeString());
       RowImageFromRead.Print((const char*)buff); 
     } // if ((Technology >= 2) && (Technology <= 8))
     else {
       sprintf(buff, "\t      [WP:RP:Repr]:[D0:D31] => %s", ParityBits.getSafeString());
       RowImageFromRead.Print((const char*)buff); 
     }

     printf("\t     Error Code: %d\n", Error);

  } // end Datalog

  return (TRUE);

} // end CheckRowData function


boolean PgmFFRow (int RowAddr, int BlkNum, int PgmThrd, int ReadThrd,  
                  evc_Pgid InPin, evc_Pgid OutPin, evc_Pgid VddPin, 
                  evc_Pgid VppPin, boolean Datalog, int Technology, 
                  ev_SiteNumber &site, 
                  FuseFarmRowImage RowImageToWrite, 
                  FuseFarmRowImage &RowImageFromRead,
                  FuseFarmRowImage &RowProgErrReg,
                  FuseFarmRowImage &RowReadAccReg,
                  boolean ASIC_Alert820=FALSE) {

  FuseFarmVectorOps FFOper;
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  EV_String ParityBits("");
  int RowRepaired = 0;
  char buff[BUFSIZE];
  EV_String ProgCode = "HHHLL";
 
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (tm_rslt)FAIL;
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (tm_rslt)FAIL;
  FFOper.Wait(PSDelay);

  if ( ( Technology == 6 or Technology == 7 ) and ASIC_Alert820 ) {
      FuseFarmRowImage MaxWriteIter;
      FFOper.FuseFarmGet( PgmThrd, "Write_Bypass", MaxWriteIter, OutPin, RowAddr, site );
      char MaxIter[33] = "";
      EV_String MaxIterStr("");
      int IterStart = 9;
      int IterEnd   = 12;
      int MaxIterNum = 1;
      
      MaxWriteIter.PrintToStr( MaxIter );
      for(int bitcntr = IterEnd; bitcntr >= IterStart; bitcntr--)
          if( MaxIter[ bitcntr ] == '1' )
              MaxIterNum <<= 1;

      if ( MaxIterNum > 1 ) {
          if ( Datalog )
              printf( "WARNING - Max iterations for this technology should be 0.\n"
                      "Currently set to %d.\n", MaxIterNum);
      }   
  }
  
  if (Technology == 8)
       ParityBits.sprintf("00");
  else ParityBits.sprintf("000");

  FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin); 

  FFOper.BuildProgData(RowImageToWrite, ParityBits);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);    

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site);    
  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", ProgCode, InPin);            
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin); 
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  
  if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", ParityBits.getSafeString());
      RowImageFromRead.Print((const char*)buff); 
  }

  return (TRUE);

} // end PgmFFRow function


boolean PgmParityBits(int RowAddr, int BlkNum, int PgmThrd, int ReadThrd, 
                      evc_Pgid InPin, evc_Pgid OutPin, evc_Pgid VddPin, evc_Pgid VppPin,
                      boolean Datalog, int Technology, ev_SiteNumber &site, 
                      boolean WPSet, boolean RPSet, int RepairSet, 
                      FuseFarmRowImage RowImageToWrite,
                      FuseFarmRowImage &RowImageFromRead,
                      FuseFarmRowImage &RowProgErrReg, 
                      FuseFarmRowImage &RowReadAccReg,
                      boolean ASIC_Alert820) { 

  FuseFarmVectorOps FFOper;
  RowImageFromRead.Set(0);  
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  boolean WPProgrammed = FALSE;
  boolean RPProgrammed = FALSE;
  EV_String ParityBitsToPgm("");
  EV_String ParityBitsFromRead("");
  char buff[BUFSIZE];
  EV_String ProgCode = "HHHLL";
      //mask row if Technology == 6 or 7
      //ASIC alert 820
  FuseFarmRowImage MaskImage;
  unsigned32 tmpWriteRow[MAXWORDS];
  unsigned32 tmpReadRow[MAXWORDS];

  if ((Technology == 6 or Technology == 7) and ASIC_Alert820) {
      MaskImage = RowImageToWrite;
      RowImageToWrite.Read( tmpWriteRow, 1 );
      RowImageFromRead.Read( tmpReadRow, 1 );
      MaskImage.Mask( tmpWriteRow, tmpReadRow );
  }
  if (Technology == 8) {
     if (WPSet && !RPSet && !RepairSet) ParityBitsToPgm.sprintf("01");
     if (RPSet && !RepairSet)           ParityBitsToPgm.sprintf("10");
     if (RepairSet)                     ParityBitsToPgm.sprintf("11");
  } else if((Technology == 6 or Technology == 7) and ASIC_Alert820) {
      ParityBitsToPgm.sprintf("%d%d%d", WPSet & ~RowImageFromRead.GetBit34(),
                              RPSet & ~RowImageFromRead.GetBit33(),
                              RepairSet & ~RowImageFromRead.GetBit32());
  } else ParityBitsToPgm.sprintf("%d%d%d", WPSet, RPSet, RepairSet);
     
  //Set the Program voltages first and let them settle while we update the vectors.
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (tm_rslt)FAIL;
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (tm_rslt)FAIL;
  FFOper.Wait(PSDelay);

  FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

  if((Technology == 6 or Technology == 7) and ASIC_Alert820)
      FFOper.BuildProgData(MaskImage, ParityBitsToPgm);
  else
      FFOper.BuildProgData(RowImageToWrite, ParityBitsToPgm);

  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site); 
  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", ProgCode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin); 
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);

  if( (Technology==6 or Technology==7) and ASIC_Alert820 ) {
          // expect error code 8 when programming WP and RP error when masking RP bit
          // clear error if code = 8 and WP and RP are set
      if( RPSet and WPSet and RowImageFromRead.GetBit34() and RowImageFromRead.GetBit33() ) {
          char ProgErr[33] = "";
          EV_String ProgErrStr("");
          int ErrEnd = 4;   int ErrStart = 0;
          RowProgErrReg.PrintToStr(ProgErr);
          for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--)
              ProgErrStr.concatSprintf("%s", (ProgErr[bitcntr]=='0'?"0":"1"));
              
          if( strcmp(ProgErrStr,"01000") == 0 )
              RowProgErrReg.Set(0);
      }
  }

  if (Datalog) { 
    printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
    sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", ParityBitsFromRead.getSafeString());
    RowImageFromRead.Print((const char*)buff); 
    sprintf(buff, "\tError Register");
    RowProgErrReg.Print((const char*)buff); 
  }

  if (RPSet) {
    // if the RP bit is blown and Read Image are all 0's, Row is Read Protected
    char ReadImage[33] = "";
    RowImageFromRead.PrintToStr(ReadImage);
    if (Technology == 8) {
      if ((strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) && ((strspn(ReadImage,"0")) == strlen(ReadImage))) 
           RPProgrammed = TRUE;
      else RPProgrammed = FALSE;
    }
    else {
      if ((ParityBitsFromRead[1] == '1') && ((strspn(ReadImage,"0")) == strlen(ReadImage))) 
           RPProgrammed = TRUE;
      else RPProgrammed = FALSE;
    }
  } // if (RPSet)
  
  if (WPSet) {
    // if ErrorCode = '01100', WP is programmed
    char ProgErr[33] = "";
    int32 Mydata[33];
    int Error = 0;
    int bitcntr = 0;
    int ErrEnd = 4;   int ErrStart = 0;
    RowProgErrReg.PrintToStr(ProgErr);
    for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
      Mydata[bitcntr] = (ProgErr[bitcntr] == '0') ? 0 : 1;
      Error = Error*2 + Mydata[bitcntr];
    }   
    if (Error == 6) WPProgrammed = TRUE;
  } // if (WPSet)
  
  if((Technology == 6 or Technology == 7) and ASIC_Alert820 ) //Set ParityBitsToPgm to what is expected before masking bits
      ParityBitsToPgm.sprintf("%d%d%d", WPSet,RPSet,RepairSet);
      
  if (ParityBitsToPgm == ParityBitsFromRead) { 
    if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED Parity bits on Row %d:\n"
                        "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                        RowAddr, ParityBitsToPgm.getSafeString(), ParityBitsFromRead.getSafeString());
    return (TRUE);
  }
  else if (RPProgrammed && WPProgrammed) {
    if (Datalog) printf("\n\tRow %d: SUCCESSFULLY PROGRAMMED Write-Protect & Read-Protect bits.\n", RowAddr);
    return (TRUE);
  }   
  else if (WPProgrammed) {
    if (Datalog) printf("\n\tRow %d: SUCCESSFULLY PROGRAMMED Write-Protect bit.\n", RowAddr);
    return (TRUE);
  }   
  else {
    if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED Parity bits on Row %d:\n"
                        "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                        RowAddr, ParityBitsToPgm.getSafeString(), ParityBitsFromRead.getSafeString());
    return (FALSE);
  }
  
} // end PgmParityBits function


boolean CalErrAccum (FuseFarmRowImage &RowProgErrReg, FuseFarmRowImage &RowReadAccReg, 
                     int Technology, int32 &Accum, int32 &Error) { 

  char AccReg[33] = "";
  char ErrReg[33] = "";
  int ErrEnd;   
  int ErrStart;
  int AccEnd;  
  int AccStart;
  
  ErrStart = 0;   ErrEnd =  4;   
  
  if ((Technology >= 6) && (Technology <= 8)) {
    AccStart = 0;  AccEnd = 23;  
  }
  else {
    AccStart = 5;  AccEnd =  27;  
  }
  
  RowProgErrReg.PrintToStr(ErrReg);

  if ((Technology >= 6) && (Technology <= 8)) 
    RowReadAccReg.PrintToStr(AccReg);
  else sprintf(AccReg, "%s", ErrReg);
  
  if (DEBUGPRINT) printf("\n  Program_Error: %s \n", ErrReg);

  // Convert 23-bit Accummulator string into integer array
  int   bitcntr = 0;
  Error = 0;   
  Accum = 0;   
  int32 Mydata[33];
  
  for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
     Mydata[bitcntr] = (ErrReg[bitcntr] == '0') ? 0 : 1;
     Error = Error*2 + Mydata[bitcntr];
     if (DEBUGPRINT) printf("bitcntr%d = %d\t Error = %d\n", bitcntr, Mydata[bitcntr], Error);
  }   

  for (bitcntr = AccEnd; bitcntr >= AccStart; bitcntr--) {
     Mydata[bitcntr] = (AccReg[bitcntr] == '0') ? 0 : 1;
     Accum = Accum*2 + Mydata[bitcntr];
     if (DEBUGPRINT) printf("bitcntr%d = %d\t Accum = %d\n", bitcntr, Mydata[bitcntr], Accum);
  }   

  return TRUE;

} // end CalErrAccum function


boolean CalCRAStr(FuseFarmRowImage Image, EV_String &CRAstr, int Technology, boolean ASIC_Alert820) {
 
  int ii, jj, kk;
  int numCRAbit = 0;
  char ImageStr[33] = "";
  CRAstr = "";

  Image.PrintToStr(ImageStr);
  for (ii = 0; ii < NUMBITSINROW; ii++) {
      if (ImageStr[ii] == '1') numCRAbit++; 
  } // end for loop 

  if (numCRAbit > 1) {
     printf("\tMore than one failed data bits in a Row.  Unable to use CRA to repair data bits on this row.\n");
     CRAstr.sprintf("%s", "000000");
     return FALSE; 
  }
  else if (numCRAbit == 1) { 
    int colnum = 1;
    for (ii = 0; ii <= (NUMBITSINROW-1); ii++, colnum++) {
      if (ImageStr[ii] == '1') {    
         char tempCRAstr[7] = "";
         dec2bin(colnum, tempCRAstr);
         for (jj = (strlen(tempCRAstr)-1); jj >= 1; jj--) {
            if ((tempCRAstr[jj] == '1') || (tempCRAstr[jj] == '0'))     
               CRAstr.concatSprintf("%c", tempCRAstr[jj]);
         }
         int len = CRAstr.length();
         if (len < 6) {
            for (kk = len; kk <= 5; kk++) { 
               CRAstr.sprintf("%s0", CRAstr.getSafeString());
            }
         }
         EV_String FlipCRAstr = CRAstr;
         FlipString((char *)FlipCRAstr.getSafeString());
         printf("Repair column: %d   ==>   CRA bits [CRA5:CRA0] to be programmed: %s\n", 
                 colnum, FlipCRAstr.getSafeString());
         break;
      }
    }
    return TRUE;
  }
  else { 
    CRAstr.sprintf("%s", "000000"); 
    printf("\tUnable to use CRA to repair data bit on this row.\n");
    return FALSE; 
  }
  if((Technology==6 or Technology==7) and ASIC_Alert820) {
          //Added for ASIC alert 820
          //if technology is 6 or 7 
          //compare CRAstr to 100000 (repair for MSB, RP, WP, and Repair)
          //Do not attempt CRA for these bits go directly to Row 0 if available
      EV_String FlipCRAstr = CRAstr;
      FlipString((char *)FlipCRAstr.getSafeString());
      int tmpCRACmpRslt = strcmp(FlipCRAstr.getSafeString(), "100000");
      if( tmpCRACmpRslt == 0  ) {
          CRAstr.sprintf("%s", "000000"); 
          printf("\tUnable to use CRA to repair data bit on this row.\n");
          return FALSE; 
      }    
  }
  
} // end CalCRAStr


boolean PgmCRABits (int RowAddr, int BlkNum, int PgmThrd, int ReadThrd,  
                    evc_Pgid InPin, evc_Pgid OutPin, evc_Pgid VddPin, 
                    evc_Pgid VppPin, boolean Datalog, int Technology, ev_SiteNumber &site,
                    EV_String CRAstr, FuseFarmRowImage RowImageToWrite, 
                    FuseFarmRowImage &RowImageFromRead, 
                    FuseFarmRowImage &RowProgErrReg,
                    FuseFarmRowImage &RowReadAccReg) {

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage RowReadCRA;
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  RowReadCRA.Set(0);  
  EV_String ProgCRACode = "LHLLL";
  int bitcntr = 0;
  int kk = 0;
  char buff[BUFSIZE];
  EV_String ParityBits("");
  EV_String ParityBitsToPgm("");
  EV_String CRAString("");
  EV_String FlipCRAstr = CRAstr;
  FlipString((char *)FlipCRAstr.getSafeString());
  
  // Use Margin Read to read the programmed row 
  if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (tm_rslt)FAIL;
  if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (tm_rslt)FAIL;
  FFOper.Wait(PSDelay); 
  
  FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
  FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  else
    FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
  
  // extract CRA bits from RowReadCRA 
  char PreCRAReg[33] = "";
  EV_String PreCRAbits("");
  int CRAStart;      
  int CRAEnd;   

  if ((Technology >= 6) && (Technology <= 8)) { 
    CRAStart = 0;      CRAEnd = 5;   
  } 
  else {
    CRAStart = 22;      CRAEnd = 27;   
  }
  
  RowReadCRA.PrintToStr(PreCRAReg);
  for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
     PreCRAbits.concatSprintf("%s", (PreCRAReg[bitcntr] == '0') ? "0" : "1");
  }   

  int PreCRAbitsCmprRslt = strcmp(PreCRAbits,"000000");  
  if (PreCRAbitsCmprRslt != 0) {
    RowImageFromRead.GetProtectBits(Technology, ParityBits);
    if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s", 
              PreCRAbits.getSafeString(), ParityBits.getSafeString());
      RowImageFromRead.Print((const char*)buff); 
      sprintf(buff, "\tPins Register Image:");
      RowReadCRA.Print((const char*)buff); 
      printf("\tCRA bits are already programmed to %s.\n"
             "\tUnable to use CRA register to repair this row again.\n", PreCRAbits.getSafeString());
    }
    return FALSE;
  }

  // Convert CRAstr from "01" to "LH"
  for (kk = 0; kk <= 5; kk++) {
     CRAString.concatSprintf("%s", (CRAstr[kk] == '1') ? "H" : "L");
  }

  int RepairCRARslt = strcmp(CRAstr,"001111");
  if (Technology == 8) {
     if  ( RepairCRARslt == 0 )
          ParityBitsToPgm = "11";
     else ParityBitsToPgm = "00";
  }
  else {
     if  ( RepairCRARslt == 0 )
          ParityBitsToPgm = "100";
     else ParityBitsToPgm = "000";
  }
  
  
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (tm_rslt)FAIL;
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (tm_rslt)FAIL;
  FFOper.Wait(PSDelay);

  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);  

  FFOper.BuildProgData(RowImageToWrite, ParityBitsToPgm);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);    

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Write_CRA", CRAString, InPin);              
  FFOper.FuseFarmSet(PgmThrd, "Program_Code", ProgCRACode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site);
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  else
    FFOper.FuseFarmGet(PgmThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);

  // extract CRA bits from RowReadCRA 
  char CRAReg[33] = "";
  EV_String CRAbits("");
  RowReadCRA.PrintToStr(CRAReg);
  for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
     CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
  }   
  
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s", 
              CRAbits.getSafeString(), ParityBits.getSafeString());
      RowImageFromRead.Print((const char*)buff); 
  }

  // if ErrorCode is not equal '01011' 
  char ProgErr[33] = "";
  EV_String ErrCode("");
  int ErrStart = 0;    int ErrEnd = 4;   

  RowProgErrReg.PrintToStr(ProgErr);
  for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
     ErrCode.concatSprintf("%s", (ProgErr[bitcntr] == '0') ? "0" : "1");
  }   
  
  if (strcmp(ErrCode,"01011") == 0) {
     if (Datalog) printf("\tToo many CRA Write Iterations: %s \n"
                         "\n\tUnsuccessfully programmed CRA bits on Row %d.\n", 
                         ErrCode.getSafeString(), RowAddr);
     return FALSE;
  }
  else {
     if (strcmp(FlipCRAstr, CRAbits) != 0) {
       if (strcmp(FlipCRAstr, "111100") == 0) { // Program RepairCRAstr 
          int CRA5 = (CRAbits[5] == '1') ? 1 : 0;
          int CRA4 = (CRAbits[4] == '1') ? 1 : 0;
          int CRA3 = (CRAbits[3] == '1') ? 1 : 0;
          int CRA2 = (CRAbits[2] == '1') ? 1 : 0;
	  if (CRA5 && (CRA4 || CRA3 || CRA2))  { // RepairCRAstr is programmed correctly.    
             if (Datalog) printf("\n\tSuccessfully programmed CRA bits on Row %d.\n"
                                 "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                                 RowAddr, FlipCRAstr.getSafeString(), CRAbits.getSafeString());
	     return TRUE;
	  }
	  else if (strcmp(ParityBits, "11") == 0) { // D33 & D32 are successfully programmed to marked the bad row.
             if (Datalog) printf("\n\tSuccessfully programmed Control bits [D33:D32] on Row %d "
                                 "to '%s' to mark Row %d a bad row. \n", RowAddr, ParityBits.getSafeString(), RowAddr);
	     return TRUE;
	  }      
          else {
             if (Datalog) printf("\n\tUnsuccessfully programmed CRA bits on Row %d.\n"
                                 "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                                 RowAddr, FlipCRAstr.getSafeString(), CRAbits.getSafeString());
	     return FALSE;
	  }
       } // if (strcmp(FlipCRAstr, "111100") == 0)
       else {
          if (Datalog) printf("\n\tUnsuccessfully programmed CRA bits on Row %d.\n"
                              "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                              RowAddr, FlipCRAstr.getSafeString(), CRAbits.getSafeString());
          return FALSE;
       }
     }
     return TRUE;
  }
 
} // end PgmCRABits function


boolean PgmRow0nRedRow (int RowAddr, int BlkNum, int CtlrNum, boolean EnableFFRedun, 
                        int PgmThrd, int ReadThrd, evc_Pgid InPin, evc_Pgid OutPin, 
                        evc_Pgid VddPin, evc_Pgid VppPin, boolean Datalog,
                        int Technology, int &RowCRAUsed, ev_SiteNumber &site,
                        FuseFarmRowImage RowImageToWrite, FuseFarmRowImage &RowImageFromRead,
                        FuseFarmRowImage &RowProgErrReg, FuseFarmRowImage &RowReadAccReg, 
                        boolean &Redun, int &FFRedRowUsed, 
                        boolean &Row0RepSuccess, int &RepairedRowNum, boolean ASIC_Alert820) {

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage zeroimage, IncrementalImage, Row0ImageToWrite, Row0ImageFromRead;
  char buff[BUFSIZE] = "";
  int32 comp_result;
  int RedunRow = 0;
  boolean continuetoprog = TRUE;
  EV_String ProgCode = "HHHLL";
  int WPSet = FALSE;
  int RPSet = FALSE;
  int RepairSet = 0;
  EV_String ParityBits("");
  int RowAFUSE = 0;
  int TotalRowAFUSE = 0;
  int RowRFUSE = 0;
  boolean RPProgrammed; 
  int PreRPPgmGFUSE = 0; 
  zeroimage.SetRowNum(RedunRow);   
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  IncrementalImage.Set(0);
  Row0ImageToWrite.Set(0);
  Row0ImageFromRead.Set(0);
  

  //We'll read the row 0 first, to see what's in it.
  if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (tm_rslt)FAIL;
  if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (tm_rslt)FAIL;
  FFOper.Wait(PSDelay);

  FFOper.BuildRowBlockAddr(BlkNum, RedunRow);
  FFOper.FuseFarmSet( ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet( ReadThrd, "Read_RowData", Row0ImageFromRead, OutPin, RedunRow, site);
 
  if (Datalog) printf("\nComparing Row 0 Image to Zero Image.\n");
  comp_result = zeroimage.CompareImages(zeroimage, Row0ImageFromRead, Datalog);

  //Attempt repair, only if the Row 0 = zeroimage
  if (comp_result == 0) {

    if (Datalog) printf("\nRow 0 has not been used.  Attempt to program Row 0.\n");
    if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (tm_rslt)FAIL;
    if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (tm_rslt)FAIL;
    FFOper.Wait(PSDelay);

    //To implement programmable row, need to program row 0 with the bad row address & 
    //the Redun Enable bit.  Then we re-program the intended data on the active redundant row.

    if (Technology == 8)
         ParityBits.sprintf("00");
    else ParityBits.sprintf("000");


    FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

    FFOper.BuildC027RepImage(Row0ImageToWrite, RowAddr, LoadFuseScanChain);
    FFOper.BuildProgData(Row0ImageToWrite, ParityBits);
    FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

//    FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", Row0ImageFromRead, OutPin, RowAddr, site);
    if ((Technology >= 2) && (Technology <= 8))
      FFOper.FuseFarmSet(PgmThrd, "Program_Code", ProgCode, InPin);     
    FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RedunRow, site);
    if ((Technology >= 6) && (Technology <= 8))
      FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site);
    FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin);
    FFOper.FuseFarmGet(PgmThrd, "Check_RowData", Row0ImageFromRead, OutPin, RedunRow, site);
    int row0_comp_result = Row0ImageToWrite.CompareImages(Row0ImageToWrite, Row0ImageFromRead, Datalog);

    if (row0_comp_result != 0) {
      if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
        EV_String CRAString("");
        boolean CalCRARslt = FALSE;
        boolean PgmCRABitsRslt = FALSE;
        if (Datalog) printf("\nAttempt to program CRA bits to repair Row 0.\n");
        Row0ImageFromRead.GetProtectBits(Technology, ParityBits);
        IncrementalImage.UpdateWriteImage(Row0ImageToWrite, Row0ImageFromRead);
        CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
        if (CalCRARslt) {
          PgmCRABitsRslt = PgmCRABits(RedunRow, BlkNum, PgmThrd, ReadThrd,
                                      InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                      CRAString, Row0ImageToWrite, Row0ImageFromRead, 
                                      RowProgErrReg, RowReadAccReg);
          RowCRAUsed = TRUE;
          if (PgmCRABitsRslt) {
            if (Datalog) printf("\nProgrammed CRA bits on Row 0.  Now, compare the Expected Image "
                                "of Row 0 to Read Image of Row 0.\n");
            int Row0CRA_comp_result = Row0ImageToWrite.CompareImages(Row0ImageToWrite, Row0ImageFromRead, Datalog);

            if (Row0CRA_comp_result == 0) {
              if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW 0. \n");
              Row0RepSuccess = TRUE;
            } // end if (Row0CRA_comp_result == 0)
            else { // if (Row0CRA_comp_result != 0)
              if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW 0. \n");
              Row0RepSuccess = FALSE;
            } // end if (Row0CRA_comp_result != 0)
          } // end if (PgmCRABitsRslt)
        } // end if (CalCRARslt)
      } // end if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
    } // end if (row0_comp_result != 0)  
    else { // if (row0_comp_result == 0)
      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n");
      Row0RepSuccess = TRUE;
    } // end if (row0_comp_result == 0)

    CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
    TWPDLFFRow(Row0ImageToWrite, Row0ImageFromRead, WPSet, RPSet, RepairSet, RedunRow, 
               BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
               RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);        
    FFRedRowUsed = RowAddr; 
    
    if (!Row0RepSuccess) {
      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n");
      continuetoprog = FALSE;
      return (FALSE);
    } // if (!Row0RepSuccess)
    else { // if (Row0RepSuccess)
      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n"
                          "\nNow, PRE-READ the Active Redundant Row. \n");

      if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (tm_rslt)FAIL;
      if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (tm_rslt)FAIL;
      FFOper.Wait(PSDelay);
      
      FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
      FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin); 
      FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
      RowImageFromRead.GetProtectBits(Technology, ParityBits);
      sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", ParityBits.getSafeString());
      RowImageFromRead.Print((const char*)buff);       
      zeroimage.SetRowNum(RowAddr);   
      comp_result = zeroimage.CompareImages(zeroimage, RowImageFromRead, DEBUGPRINT);

      if (comp_result != 0) { 
        if (Datalog) printf("\nActive Redundant Row is not empty."
                            "\nUnable to use Active Redundant Row to repair the bad row %d.\n", RowAddr);
        return (FALSE);
      }
      else { 
        if (Datalog) printf("\nPROGRAM the Active Redundant Row to repair Row %d. \n", RowAddr);
        PgmFFRow(RowAddr, BlkNum, PgmThrd, ReadThrd,
                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg);
        CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
        RepairedRowNum++;
        Redun = TRUE;
        TWPDLFFRow(RowImageToWrite, RowImageFromRead, WPSet, RPSet, RepairSet, RowAddr, 
                   BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                   RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
        if (Datalog) printf("\nCompare the Expected Image on the Intended Row %d "
                            "to the Read Image on Active Redundant Row.\n", RowAddr);
        comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);

        if (comp_result != 0) {
          if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED The Active Redundant Row to repair ROW %d.\n", RowAddr);
          return (FALSE);
        }
        else { // if (comp_result == 0)
          if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED The Active Redundant Row to repair ROW %d.\n", RowAddr);
          return (TRUE);
        } // end Active Redundant Row successfully programmed
      } // end Active Redundant Row is empty
    } // end if (Row0RepSuccess)
  } // end Row 0 = zeroimage
  else { // Row 0 != zeroimage
    if (Datalog) printf("\nRow 0 has already been used. \n");
    return (FALSE);
  } // end else (Row 0 != zeroimage)

} // end PgmRow0nRedRow function



// METHOD FUNCTIONS ************************************************************
//------------------------------------------------------------------------------
ev_multi_int32 TIFFProg::Execute( void ) {
if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFFProg")) 
    return(PARAM_FAIL);

 ev_multi_int32 MF_result = (ev_multi_int32)FAIL;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;

 //Run-time ParamCheck checks are ONLY for things critical to operation that are NOT Arguments
 if (EVt_PARAM_CHECK_ON) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003
   FFRunTimeParamChk = 1; //Enable Run-Time ParamCheck().
   if (!ParamCheck()) {
       FFRunTimeParamChk = 0; //Set back to zero... 
       MSBlockImageToWrite.CleanupBeforeExit();
       return(PARAM_FAIL);  
   }
   FFRunTimeParamChk = 0; //Set back to zero...
 }

 const int32* threads  = Threads.GetIntArray();  //Pull these from ev_ArrayId()
 if (threads == NULL) { 
   EVm_error("Couldn't read data from your Threads arguments.\n"
             "Be sure you are using IntArray() in your arguments.\n", __FILE__, __LINE__);
   return(PARAM_FAIL);  
 }


 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.NumPins();
 int num_vpp_pins = VppPin.NumPins();
 evc_Pgid  Pin;
 float *present_vdd_value = new float [num_vdd_pins];
 float *present_vpp_value = new float [num_vpp_pins];
 float irange;
 float iclamp;
 float delay;
 ev_RTLS_on_off state;
 ev_multi_float initial_supply_value;
 ev_multi_float initial_Vdd_value;
 ev_multi_float initial_Vpp_value;
 
 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   initial_supply_value = 0.0;
   Pin = VddPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
   for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
   {
     present_vdd_value[pin_counter] = initial_supply_value;
     if ((EVt_CONNECTED_TO_TESTER) && (initial_supply_value[active_site] == (float) 0.0)) {
       sprintf(FFErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                         "Please check VDD supply level for Site %d.\n", active_site);
       EVm_error(FFErrStr, __FILE__, __LINE__);
       return PARAM_FAIL;
     }
     initial_Vdd_value = initial_supply_value;
   }     
 }


 for (int pin_counter = 0; pin_counter < VppPin.NumPins(); pin_counter++) {
   initial_supply_value = 0.0;
   Pin = VppPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
   for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
   {
     present_vpp_value[pin_counter] = initial_supply_value;
     if ((EVt_CONNECTED_TO_TESTER) && (initial_supply_value[active_site] == (float) 0.0)) {
       sprintf(FFErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                         "Please check VDD supply level for Site %d.\n", active_site);
       EVm_error(FFErrStr, __FILE__, __LINE__);
       return PARAM_FAIL;
     }
     initial_Vpp_value = initial_supply_value;
   }     
 }


 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (InitialExecution) {
   FFOper.RunPat(threads[Read_Mg0], TRUE);   // TRUE to ignore fails
   FFOper.RunPat(threads[Read_Mg1A], TRUE);  // TRUE to ignore fails
   InitialExecution = 0;
 }


 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber site;
 
 for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    set_active_sites(site, __FILE__, __LINE__, "active_site");

    //Instantiate our local class Objects.  Assures all data is scoped to this execution.
    FuseFarmVectorOps FFOper;
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[site];
    FuseFarmRowImage RowImageToWrite, RowImageFromRead, ZeroImage, 
                     OrgImageFromRead, RepairImageFromRead, 
                     OrgRowProgErrReg, RowProgErrReg, 
                     OrgRowReadAccReg, RowReadAccReg, 
                     IncrementalImage, RowReadCRA, MaskImage ; 

    //Variables global to Execute()
    int32 comp_result = 0;
    char buff[BUFSIZE] = "";
    int32 RowAddr = 0;
    int32 OrgRowAddr = 0;
    boolean continuetoprog = TRUE;
    boolean PassMG0Read = TRUE;  //will set FALSE below if any bits are already blown.
    boolean WP = FALSE;
    boolean RP = FALSE;
    int RepairBit = 0;
    boolean RPProgrammed = FALSE;
    boolean WPProgrammed = FALSE;
    int RepairProgrammed = 0;
    boolean WPFromRead = FALSE;
    boolean RPFromRead = FALSE;
    int RepairFromRead = 0;
    int OrgRepairFromRead = 0;
    boolean WPBitSuccess = TRUE;                             
    boolean RPBitSuccess = TRUE;                             
    boolean RprBitSuccess = TRUE;
    int WPBitFailCnt = 0;                             
    int RPBitFailCnt = 0;                             
    boolean ExpToPgmStrCompare = FALSE;
    boolean RowPgmSuccess = FALSE;
    boolean Row0RepSuccess = FALSE;
    int OddRepaired = 0;
    int EvenRepaired = 0;
    int BadRepRow = 0;
    int RepairRow = 0;     
    int32 NFUSE = 0; 
    int32 RowRFUSE = 0;  
    int32 RowAFUSE = 0;
    int32 PreRPPgmGFUSE = 0; 
    int32 TotalRowAFUSE = 0;
    int CurrentRow = 0;
    int32 RedunRow = 0;
    boolean Redun = FALSE;
    EV_String ExpectedString("");
    EV_String CRAString("");
    EV_String ParityBitsToPgm("");
    EV_String ParityBitsFromRead("");
    boolean CalCRARslt = TRUE;
    boolean PgmCRABitsRslt = TRUE;
    boolean result = TRUE;
    boolean RowCRAUsed = FALSE;
    char ReadImage[33] = "";
    int RepairedRowNum = 0; 
    boolean CntrlBasedRow = FALSE;
    EV_String RPCRAstr;
    EV_String WPCRAstr;    
    EV_String RprBitCRAstr;
    unsigned32 tmpWriteRow[MAXWORDS];
    unsigned32 tmpReadRow[MAXWORDS];
    
    if ( Technology == 8 ) { 
       RprBitCRAstr = "001111"; // (LSB:MSB) CRA string (CRA5*(CRA4+CRA3+CRA2)) can be used to blow the repair row (11)
       WPCRAstr     = "100001"; // (LSB:MSB) CRA string to repair col 33 - ( [C34:C33] 01 => WP )
       RPCRAstr     = "010001"; // (LSB:MSB) CRA string to repair col 34 - ( [C34:C33] 10 => WP & RP )
    }
    if ((Technology >= 2) && (Technology <= 7)) {
       RprBitCRAstr = "001111"; // (LSB:MSB) CRA string (CRA5*(CRA4+CRA3+CRA2)) can be used to blow the repair col 33
       RPCRAstr     = "010001"; // (LSB:MSB) CRA string to repair col 34 => WP
       WPCRAstr     = "110001"; // (LSB:MSB) CRA string to repair col 35 => RP
    }

              
    RowImageToWrite.Set(0);		     
    RowImageFromRead.Set(0); 
    OrgImageFromRead.Set(0);
    RepairImageFromRead.Set(0);
    OrgRowProgErrReg.Set(0);    
    RowProgErrReg.Set(0);    
    OrgRowReadAccReg.Set(0);    
    RowReadAccReg.Set(0);
    IncrementalImage.Set(0);
    RowReadCRA.Set(0);    
    
    //Initialize outputs
    FFRedRowUsed[site] = 0;
    ReturnString[site] = "";  
  
    if ((StartRowNum[site] != TR_NO_INT) &&
        ((StartRowNum[site] == 0) && (EnableFFRedun == TRUE)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - EnableFFRedun argument should be FALSE\n"
                " when program Row 0.\n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (PARAM_FAIL);
    }

    //Resolve FuseFarmGoldenString before calling run-time ParamCheck() below.
    if (StrToProg[site].isEmpty() || (StartRowNum[site] == TR_NO_INT)) { 
      //User Provided a invalid StrToProg / StartRowNum combo
      //If user didn't pass StrToProg Argument, see if TIFFBuildDieID or TIFFBuildRepair did. 
      if ((FuseFarmGoldenString[site] != NULL) && (strcmp(FuseFarmGoldenString[site],""))  
          && (strlen(FuseFarmGoldenString[site]) > 0) && (FuseFarmGoldenStartRow[site] != 0)) { 
        char FFGoldenStr[FROMBLOCKSIZE] = "";
        strcpy(FFGoldenStr, FuseFarmGoldenString[site]);
        BlockImageToWrite.SetInitString(FFGoldenStr);
        BlockImageToWrite.SetStartRow(FuseFarmGoldenStartRow[site]);
      }
    } 
    else {
      BlockImageToWrite.SetInitString(StrToProg[site]); 
      BlockImageToWrite.SetStartRow(StartRowNum[site]);
    }


    //Some checks on our newly resolved data to program.
    const char * tmpstr = BlockImageToWrite.GetInitString();
    int32 tmpStartRow =  BlockImageToWrite.GetStartRow();

    //Pad 0's to row(s) not 32-bit divisible
    int32 len = strlen(tmpstr);
    int32 num_pad_bits = (NUMBITSINROW - (len % NUMBITSINROW)) % NUMBITSINROW;
    if (num_pad_bits > 0) {
      char pad_zero[NUMBITSINROW+1] = "";
      for (int bit = 0; bit < num_pad_bits; bit++) {
        strcat(pad_zero, "0"); 
      }
      char NewStrToProg[FROMBLOCKSIZE] = "";
      strcpy(NewStrToProg, tmpstr); 
      strcat(NewStrToProg, pad_zero);    
      BlockImageToWrite.SetInitString(NewStrToProg); 
    }
    tmpstr = BlockImageToWrite.GetInitString();
    len = strlen(tmpstr);
    

    if (tmpstr == NULL || strcmp(tmpstr,"")==0 || strlen(tmpstr) < 1 || tmpStartRow < 0) {
      sprintf(FFErrStr, "TIFFProg::ERROR - Couldn't find valid data to program!\n"
              "Usage: \n"
              "------ \n\n"
              "This method can be run with it's 'StrToProg' Argument populated with a"
              "Fixed string of arbitrary length and a Valid 'StartRowNum'.\n\n"
              "OR clear these Arguments and let TIFFBuildDieID or TIFFBuildRepair generate them"
              "internally by running one of those methods just prior to running TIFFProg.\n\n"
              "WARNING - If both scenario are used, user input (first scenario) always takes priority\n");
	  EVm_error(FFErrStr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;  
    }

    WP = (ProgParityBits.GetDisplayValue(0,1) == 1) ? TRUE : FALSE;
    RP = (ProgParityBits.GetDisplayValue(1,1) == 1) ? TRUE : FALSE;
    RepairBit = (ProgParityBits.GetDisplayValue(2,1) == 1) ? 1 : 0;

   if ((strstr(tmpstr,"1") == NULL) && (WP==0) && (RP==0) && (RepairBit == 0)){
      printf("\nTIFFProg::WARNING - Microflow: %s   Row: %d  Site: %d\n",  
             EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, site);
      printf("Image to program contains all zeroes: \n%s\nAborting...\n", tmpstr);
      sprintf(FFErrStr, "TIFFProg::WARNING - MicroFlow %s, Row %d,\nImage to program"
              "contains no data. Aborting.\n", EV_NS(evc_RunTime::GetMicroFlowName()), 
              evc_RunTime::GetActiveMicroFlowRow() + 1);
	  EVt_warning(FFErrStr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;  
    }

    if (len > FROMBLOCKSIZE || len < 0) {
      sprintf(FFErrStr, "TIFFProg::ERROR - A FuseFarmBlock only has %d Efuses to blow. "
              "The length of your FuseFarmGoldenString has a length of %d.\n", FROMBLOCKSIZE, len);
      EVm_error(FFErrStr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;  
    }

    if (!(Technology == 8) && (len > ((64-StartRowNum[site])*32))) {
      sprintf(FFErrStr,"TIFFProg::ERROR - If we start at StartRowNum %d, we"
              "only have %d fuses left in the FuseROM.  Your FuseFarmGoldenString\n"
              "has a length of %d.\n",StartRowNum[site], (64-StartRowNum[site])*32, len );
      EVm_error(FFErrStr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;  
    }

    if ((Technology == 8) && (EnableFFRedun == TRUE)) {
      sprintf(FFErrStr,"TIFFProg::ERROR - Row 0 is not a Repair Row for C014_SR70 Technology.\n"
                       "Please set EnableFFRedun = FALSE.  \n");
      EVm_error(FFErrStr, __FILE__, __LINE__);
      MF_result[site] = PARAM_FAIL;
      continue;  
    }

    if ((Technology == 8) && (EnableFFRedun == TRUE)) {  // Force input EnableFFRedun = FALSE for C014_SR70 tech.
       EnableFFRedun == FALSE;
    } 

    if (Datalog) printf("\n\n...................TIFFProg :: STARTING NEW DIE for Site %d ...................\n\n", site);

    // Pre-programming Tests: with InitCheck
    if(!FFOper.SetSupply(VddPin, initial_Vdd_value)) {
      MF_result[site] = FAIL;
      continue;  
    }
    if(!FFOper.SetSupply(VppPin, initial_Vpp_value)) {
      MF_result[site] = FAIL;
      continue;  
    }
    FFOper.Wait(PSDelay);   

    result = FFOper.RunPat(threads[InitCheck], FALSE); //Do not ignore fails.

    if (!result) { //RunPat returns 0 if Pattern Fails, 1 if Pass
      printf("\n\nFuseROM InitCheck pattern Failed.\n"
             "Cannot establish communication with the Efuse Controller.  Aborting Test.\n");
      MF_result[site] = FAIL;
      continue;  
    }
    if (Datalog) printf("\nInitCheck Passed.\n");

 
    // Pre-programming Tests: with RunAutoLoad pattern
    result = FFOper.RunPat(threads[RunAutoLoad], FALSE); //Do not ignore fails.
    if (!result) { //RunPat returns 0 if Pattern Fails, 1 if Pass
      printf("\n\nRunAutoLoad pattern Failed.  Aborting Test.\n");
      MF_result[site] = FAIL;
      continue;  
    }
    if (Datalog) printf("\nRunAutoLoad Passed.\n");


    BlockImageToWrite.SetZeroString(""); //For Testware 

    if (Datalog) printf("\n\nRead each row using Read_MG0 and Compare to Zero Image. \n");

    // Do a MG0 read of all the rows that this execution intends to program.  We don't care
    // If any other rows are programmed. A MG0 read checks to see that each fuse is < 0.5K ohms.  
    // A fuse can be > 0.5K ohms if process defect, OR if already blown. 
    if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) {
      MF_result[site] = FAIL;
      continue;  
    }
    if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) {
      MF_result[site] = FAIL;
      continue;  
    }
    FFOper.Wait(PSDelay); 

    for (RowAddr = BlockImageToWrite.GetStartRow(); 
         BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite); RowAddr++) {
      
      FFOper.BuildRowBlockAddr(BlkNum, RowAddr);  
      FFOper.FuseFarmSet( threads[Read_Mg0], "Read_RowAddr", FFOper.RowBlockAddr, InPin); 
      FFOper.FuseFarmGet( threads[Read_Mg0], "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
//if (site==1) RowImageFromRead.Set(832176128);
//if (site==2) RowImageFromRead.Set(56000512);
     
      if (Datalog) { 
        sprintf(buff, "\n  Golden image on Row %d    ", RowAddr);
                RowImageToWrite.Print((const char*)buff); 
        sprintf(buff, "  Read_MG0 Image from Row %d", RowAddr);
                RowImageFromRead.Print((const char*)buff); 
      }

      if (WP || RP) {
        if (Technology == 8) 
           ParityBitsToPgm.sprintf("%d%d", RP, WP);
        else 
           ParityBitsToPgm.sprintf("%d%d%d", WP, RP, RepairBit);

        RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
        if (Technology == 8) {
           WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
           RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
           RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
        }
        else {
           WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
           RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
           RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
        }
        
        if ((WP != WPFromRead) || (RP != RPFromRead)) {
           if (WP != WPFromRead) WPBitFailCnt++;
           if (RP != RPFromRead) RPBitFailCnt++;
           if (Datalog) printf("   Row %d: The Expected and Programmed Parity bits do not match.\n" 
                               "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                              RowAddr, ParityBitsToPgm.getSafeString(), ParityBitsFromRead.getSafeString());  
        } // if ((WP != WPFromRead) || (RP != RPFromRead))
      } // if (WP || RP)
      
      BlockImageToWrite.UpdateZeroString(RowImageFromRead, Datalog);
      ZeroImage.SetRowNum(RowAddr);   
      comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, FALSE);
      if (comp_result != 0)  PassMG0Read = FALSE;

    }  // end for RowAddr loop

    BlockImageToWrite.CleanupBeforeExit(ReturnString[site]);

    //Abort now, if user only asked for a read.  
    if (ReadOnly) {
      MF_result[site] = PASS;
      continue; 
    } // end ReadOnly
    else {
      ExpectedString = BlockImageToWrite.GetInitString();
      ExpToPgmStrCompare = ((ExpectedString == ReturnString[site]) && (WPBitFailCnt == 0) 
                             && (RPBitFailCnt == 0)) ? TRUE : FALSE;
      if (ExpToPgmStrCompare == FALSE) {
        printf("\nThe Programmed Data, WP & RP bits on the device DOES NOT MATCH the Expected String.\n"
               "Continue on the evaluation of programming or re-programming this unit. \n");
        MF_result[site] = FAIL;
      } // if (ExpToPgmStrCompare == FALSE)
      else {
        printf("\nThe Programmed Data, WP & RP bits on the device MATCHES the Expected String. Abort test!\n");
        MF_result[site] = PASS;
        continue;
      } // if (ExpToPgmStrCompare == TRUE)
    } // end !ReadOnly


    //If there are any fuses already blown, proceed with caution. Further action depends on what 
    //The user has requested with the ReProbe and ReProg Arguments.
    if (PassMG0Read == FALSE) {

      //If the user declared this a ReProbe, then read with Mg1A and compare images...
      if (ReProbe) { 

        //If the User asked us to Attempt reprogram of the die, Attempt it.  Support usage of the repairable row.
        if (ReProg) { 

          if (Datalog) printf("\n\nSome bits are blown on this die, going to attempt an incremental re-program:\n");
          BlockImageToWrite.SetFinalString("");
          continuetoprog = TRUE;

          //Re-Program loop
          for (RowAddr = BlockImageToWrite.GetStartRow();
                        BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite) && continuetoprog; 
                        RowAddr++) {

           NFUSE = NFUSE + RowImageToWrite.NumberOfFuse();
           Redun = FALSE;
           TotalRowAFUSE = 0;
           RowAFUSE = 0;
           RowRFUSE = 0;
           RowCRAUsed = FALSE;
           RprBitSuccess = TRUE;
           RPBitSuccess = TRUE;
           WPBitSuccess = TRUE;
           RowPgmSuccess = FALSE;
           OrgRowAddr = RowAddr;
           PreRPPgmGFUSE = 0;
           CntrlBasedRow = FALSE;
           OrgImageFromRead.Set(0);
           
           
           //If the continuetoprog flag has been set false, then this die is no longer programmable,
           //Continue for loop only to collect a full FinalImageString to send to testware.
           if (!continuetoprog) {
             if (Datalog) printf("Row %d: Continuing to read, only to collect a full image\n", RowAddr);
             BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
             continue;
           }
           
           //If there are no bits to blow... Save test time.
           if (RowImageToWrite.NumberOfFuse() == 0) {
             if (Datalog) printf("\nROW %d: Data indicates that there is no fuse "
                                 "to be programmed for this row. Skipping...\n",RowAddr);
             RowPgmSuccess = TRUE;
             CurrentRow = RowAddr;
             BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
           }
           else { // Row has data bits to be programmed
             if (Datalog) printf("\n\nPRE-READ Image on Row %d:\n", RowAddr); 
             CheckRowData(RowAddr, CntrlBasedRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A], NumRepairRows,
                          InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                          OrgImageFromRead, RowImageFromRead, 
                          WPProgrammed, RPProgrammed, RepairProgrammed);

                 //for asic alert #820 - should only program bits 1 time
                 //need to mask all previously programmed bits
                 //needed for technologies 6 (C021_GS60) and 7 (C014)
             MaskImage = RowImageToWrite;
             RowImageToWrite.Read( tmpWriteRow, 1 );
             RowImageFromRead.Read( tmpReadRow, 1 );
             MaskImage.Mask( tmpWriteRow, tmpReadRow );
                 
             if (CntrlBasedRow) { // Current RowAddr is already a controller-based row
                RepairRow = RowAddr;                     

                // compare the image from the MG0 read to the Zero image.
                ZeroImage.SetRowNum(RepairRow);
                if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                if ( comp_result == 0 ) { // controller-based row matches with ZeroImage
                        //zero image matches read image -  program entire string
                   if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                   PgmFFRow(RepairRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                            InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                            RowImageToWrite, RepairImageFromRead,
                            RowProgErrReg, RowReadAccReg);
                   RepairedRowNum++;
                   CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                   TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                              CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                              PreRPPgmGFUSE, Technology, Datalog, site);
 
                   //Compare the image blown on the controller-based row with the expected image.
                   if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                       "Now, compare the Expected Image of Row %d "
                                       "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                   comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);
              
                   //If the result of the compare above does not reveal a match
                   //then let's attempt using the FROM ROW 0
                   if (comp_result != 0) {
                      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                      if ( Technology < 8 ) {
                         if (Datalog) printf("Checking Availability of Row 0.\n");
                         if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                            result = PgmRow0nRedRow(OrgRowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                    threads[Program_Mg1A], threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog,
                                                    Technology, RowCRAUsed, site,
                                                    RowImageToWrite, RowImageFromRead,
                                                    RowProgErrReg, RowReadAccReg, Redun,
                                                    FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                            if (result) {
                               RowPgmSuccess = TRUE;
                               CurrentRow = OrgRowAddr;
                               BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                            } // end if (result)
                            else { // (!result)
                               RowPgmSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (!result)
                         }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                         else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                            RowPgmSuccess = FALSE;
                            RprBitSuccess = FALSE;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // if ( Technology < 8 )
                      else { // if ( Technology > 8 )
                         RowPgmSuccess = FALSE;
                         RprBitSuccess = FALSE;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      } // end ( Technology > 8 )
                   } // end if ((comp_result != 0)
                   else { // (comp_result == 0)
                      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                      RepairedRowNum++;
                      RowPgmSuccess = TRUE;
                      CurrentRow = RepairRow;
                      RowImageFromRead = RepairImageFromRead;
                      BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                   } // end else (comp_result == 0)
                } // end if ( comp_result == 0 ) - controller-based row matches with ZeroImage
                else { // controller-based row has bit(s) programmed
                   comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, DEBUGPRINT);
                   if ( comp_result == 0 ) { // controller-based row matches with Expected image
                      if (Datalog) printf("\nActual Data on CONTROLLER-BASED ROW %d matches with Expected Data on ROW %d.\n", RepairRow, OrgRowAddr);
                      RowPgmSuccess = TRUE;
                      CurrentRow = RepairRow;
                      BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
                   } // end if ( comp_result == 0 ) - controller-based row matches with Expected image
                   else { // controller-based row has bits programmed and does not match with Expected image
                      if (Datalog) printf("\nActual Data on CONTROLLER-BASED ROW %d does not matches with Expected Data on ROW %d.\n", RepairRow, OrgRowAddr);
                      if (Technology < 8) {              
                         if (Datalog) printf("\nChecking Availability of Row 0.\n");
                         if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                            result = PgmRow0nRedRow(OrgRowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                    threads[Program_Mg1A], threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog,
                                                    Technology, RowCRAUsed, site,
                                                    RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                    Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                            if (result) {
                               RowPgmSuccess = TRUE;
                               CurrentRow = OrgRowAddr;
                               BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                            } // end if (result)
                            else { // (!result)
                               RowPgmSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (!result)
                         }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                         else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                            RowPgmSuccess = FALSE;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // end else (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // end if (Technology < 8)
                      else { // if (Technology > 8)
                         RowPgmSuccess = FALSE;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      }
                   } // end else for controller-based row does not match with Expected image
                } // end else controller-based row has bit(s) programmed


                if ( (WP || RP) && (RowPgmSuccess == TRUE) ) {

                   RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                   if (Technology == 8) {
                      WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                      RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                      RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                   }
                   else {
                      WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                      RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                      RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                   }

                   OrgRepairFromRead = RepairFromRead;
                   TotalRowAFUSE = RowAFUSE;
                   PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                   if (RP) {
                      if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                          "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                      result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                             InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                             WPFromRead, RP, OrgRepairFromRead,
                                             RowImageToWrite, RowImageFromRead,
                                             RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                         RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                         RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }
                      CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                      TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                      if (!result) {
                         // Check for the programmed RP bit
                         RowImageFromRead.PrintToStr(ReadImage);
                         if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                            if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                            RPBitSuccess = TRUE;
                         } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                         else {
                            if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                            RPBitSuccess = FALSE;
                         }

                         if ( !RPBitSuccess && (RowRFUSE != 6) &&
                             ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                            if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                            PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = TRUE;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                               RPBitSuccess = TRUE;
                            } // end if PgmCRABitsRslt
                            else {
                               if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                               RPBitSuccess = FALSE;
                            } // end if !PgmCRABitsRslt
                         } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                      } // end if (!result)
                      else  RPBitSuccess = TRUE;
                   } // end if (RP)

                   if (WP) {
                      if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                          "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                      result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                             InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                             WP, RP, OrgRepairFromRead, 
                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                      CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                      TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                      if (!result) {
                         // Check for the programmed WP bit
                         if (RowRFUSE == 6) {
                            if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                            WPBitSuccess = TRUE;
                         } // end if (RowRFUSE == 6)
                         else {
                            if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                            WPBitSuccess = FALSE;
                         } // end if (RowRFUSE != 6)

                         if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                            if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                            PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = TRUE;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                               WPBitSuccess = TRUE;
                            } // end if PgmCRABitsRslt
                            else {
                               if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                               WPBitSuccess = FALSE;
                            } // end if !PgmCRABitsRslt
                         } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                      } // end if (!result)
                   } // end if (WP)

                   RPProgrammed = RPBitSuccess;
                   TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                              BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                              RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                } // if ( (WP || RP) && (RowPgmSuccess == TRUE) )

                RowAddr = OrgRowAddr;

             } // end if (CntrlBasedRow) 
             else { // Not a CntrlBasedRow              

                OrgImageFromRead = RowImageFromRead;
                comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, DEBUGPRINT);

                if (comp_result == -1) {
                   RowPgmSuccess = FALSE;
                   if (!ReProg1to0) { 
                      if (Datalog) printf("\nRow %d has a blown bit that needs to be zero. ABORT RE-PROGRAM THIS ROW.\n", RowAddr);
                      BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                      continuetoprog = FALSE;
                      RowAddr = OrgRowAddr;
                      continue;
                   } // end if (!ReProg1to0)
                   else { // ReProg1to0
                      continuetoprog = TRUE;
                      if (Datalog) printf("\nRow %d has a blown bit that needs to be zero. Attempt to use Redundancy Row for repair...\n", RowAddr);

                      if ( (RepairBit == 1) && (RowPgmSuccess == FALSE) ) {
                         if (Datalog) printf("\nDetermine the Controller-based Row.\n");
                         /* determine which controller-based row to be used for programming */
                         FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

                         // Program controller-based row
                         if (RepairRow != 0) {
                            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
                            FFOper.FuseFarmSet(threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
                            FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

                            // compare the image from the MG0 read to the Zero image.
                            ZeroImage.SetRowNum(RepairRow);
                            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                            // If the controller-based row contains all zeroes, begin to program this row
                            if ( comp_result == 0 ) {

                               // Program the Repair bit on the unsuccessfully programmed intended row
                               if (Technology == 8) {
                                  if ( !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                                         "was unsuccessfully programmed.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = TRUE;                            
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = TRUE;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = FALSE;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RowCRAUsed )
                               } // if (Technology == 8)
                               else { // if (Technology != 8)
                                  if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                                      "was unsuccessfully programmed.\n", RowAddr);
                                  RprBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                FALSE, FALSE, RepairBit,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);

                                  if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead,
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = TRUE;
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = TRUE;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = FALSE;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                               } // if (Technology != 8)

                               CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                               TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairBit, RowAddr,
                                          BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                          RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                               if (RprBitSuccess) {
                                  if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                                  PgmFFRow(RepairRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                                  RepairedRowNum++;
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);

                                  //Compare the image blown on the controller-based row with the expected image.
                                  if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                                      "Now, compare the Expected Image of Row %d "
                                                      "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                                  //If the result of the compare above does not reveal a match
                                  //then let's attempt using the FROM ROW 0
                                  if (comp_result != 0) {
                                     if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     if ( Technology < 8 ) {
                                        if (Datalog) printf("Checking Availability of Row 0.\n");
                                        if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                           result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                   threads[Program_Mg1A], threads[Read_Mg1A],
                                                                   InPin, OutPin, VddPin, VppPin, Datalog,
                                                                   Technology, RowCRAUsed, site,
                                                                   RowImageToWrite, RowImageFromRead,
                                                                   RowProgErrReg, RowReadAccReg, Redun,
                                                                   FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                           if (result) {
                                              RowPgmSuccess = TRUE;
                                              CurrentRow = RowAddr;
                                              BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                           } // end if (result)
                                           else { // (!result)
                                              RowPgmSuccess = FALSE;
                                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                           } // (!result)
                                        }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                        else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                           if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                           RowPgmSuccess = FALSE;
                                           RprBitSuccess = FALSE;
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     } // if ( Technology < 8 )
                                     else {  // if ( Technology > 8 )
                                        RowPgmSuccess = FALSE;
                                        RprBitSuccess = FALSE;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // if ( Technology > 8 )
                                  } // if (comp_result != 0) 
                                  else { // (comp_result == 0)
                                     if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     RepairedRowNum++;
                                     RowPgmSuccess = TRUE;
                                     CurrentRow = RepairRow;
                                     RowImageFromRead = RepairImageFromRead;
                                     BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                                  } // end (comp_result == 0)
                               } // if (RprBitSuccess)
                               else { // !RprBitSuccess
                                  if (Technology < 8) {
                                     if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                                     if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                        result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                threads[Program_Mg1A], threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog,
                                                                Technology, RowCRAUsed, site,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                                Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                        if (result) {
                                           if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                           RowPgmSuccess = TRUE;
                                           CurrentRow = RowAddr;
                                           BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                        } // end if (result)
                                        else { // (!result)
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (!result)
                                     }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                     else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                        if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                        RowPgmSuccess = FALSE;
                                        RprBitSuccess = FALSE;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  } // end if (Technology < 8)
                                  else {  // if (Technology > 8)
                                     RowPgmSuccess = FALSE;
                                     RprBitSuccess = FALSE;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // if (Technology > 8)
                               }  // !RprBitSuccess
                            } // end controller-based row = zeroimage
                            else { // controller-based row != ZeroImage
                               if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).\n", RepairRow);
                               if (Technology < 8) {
                                  if (Datalog) printf("  Checking Availability of Row 0.\n");
                                  if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                     result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                             threads[Program_Mg1A], threads[Read_Mg1A],
                                                             InPin, OutPin, VddPin, VppPin, Datalog,
                                                             Technology, RowCRAUsed, site,
                                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                             Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                     if (result) {
                                        if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                        RowPgmSuccess = TRUE;
                                        CurrentRow = RowAddr;
                                        BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                     } // end if (result)
                                     else { // (!result)
                                        RowPgmSuccess = FALSE;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (!result)
                                  }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                  else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                     RowPgmSuccess = FALSE;
                                     RprBitSuccess = FALSE;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               } // if (Technology < 8) 
                               else {  // if (Technology > 8) 
                                  RowPgmSuccess = FALSE;
                                  RprBitSuccess = FALSE;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // if (Technology > 8)
                            } // end controller-based row != ZeroImage
                         } // end If Repair Row is a controller-based row
                         else { // use Row 0 as a repair row
                            if (Technology < 8) {
                               if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                                   "Checking Availability of Row 0.\n");
                               if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                  result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                          threads[Program_Mg1A], threads[Read_Mg1A],
                                                          InPin, OutPin, VddPin, VppPin, Datalog,
                                                          Technology, RowCRAUsed, site,
                                                          RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                          Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                  if (result) {
                                     if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                     RowPgmSuccess = TRUE;
                                     CurrentRow = RowAddr;
                                     BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                  } // end if (result)
                                  else { // (!result)
                                     RowPgmSuccess = FALSE;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (!result)
                               }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                               else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                  RowPgmSuccess = FALSE;
                                  RprBitSuccess = FALSE;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            } // end if (Technology < 8)
                            else {  // if (Technology > 8)
                               RowPgmSuccess = FALSE;
                               RprBitSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // if (Technology > 8)
                         } // end Use Row 0 as a repair row
                      } // end if ( (RepairBit == 1) && (RowPgmSuccess == FALSE) )

                      if ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) { // Row 0 is Active Redundant Row
                         if (Technology < 8) {
                            if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                            if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                               result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                       threads[Program_Mg1A], threads[Read_Mg1A],
                                                       InPin, OutPin, VddPin, VppPin, Datalog,
                                                       Technology, RowCRAUsed, site,
                                                       RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                       Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                               if (result) {
                                  if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                  RowPgmSuccess = TRUE;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (result)
                               else { // (!result)
                                  RowPgmSuccess = FALSE;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (!result)
                            }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                            else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                               RprBitSuccess = FALSE;
                               RowPgmSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         } // end if (Technology < 8)
                         else {  // if (Technology > 8) 
                            RowPgmSuccess = FALSE;
                            RprBitSuccess = FALSE;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // if (Technology > 8)
                      } // end ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) --> Row 0 is holding the address of the Active Redundant Row


                      if ( (WP || RP) && (RowPgmSuccess == TRUE) ) {

                         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                         if (Technology == 8) {
                            WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                            RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                            RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                         }
                         else {
                            WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                            RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                            RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                         }
                         OrgRepairFromRead = RepairFromRead;
                         TotalRowAFUSE = RowAFUSE;
                         PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                         if (RP) {
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                            result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   WPFromRead, RP, OrgRepairFromRead,
                                                   RowImageToWrite, RowImageFromRead,
                                                   RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if (!result) {
                               // Check for the programmed RP bit
                               RowImageFromRead.PrintToStr(ReadImage);
                               if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                                  if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                                  RPBitSuccess = TRUE;
                               } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                               else {
                                  if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                                  RPBitSuccess = FALSE;
                               }

                               if ( !RPBitSuccess && (RowRFUSE != 6) &&
                                   ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                                  if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                                  PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                              RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                              RowProgErrReg, RowReadAccReg);
                                  RowCRAUsed = TRUE;
                                  if (PgmCRABitsRslt) {
                                     if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                     RPBitSuccess = TRUE;
                                  } // end if PgmCRABitsRslt
                                  else {
                                     if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                     RPBitSuccess = FALSE;
                                  } // end if !PgmCRABitsRslt
                               } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                            } // end if (!result)
                            else RPBitSuccess = TRUE;
                         } // end if (RP)

                         if (WP) {
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                            result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   WP, RP, OrgRepairFromRead,
                                                   RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if (!result) {
                               // Check for the programmed WP bit
                               if (RowRFUSE == 6) {
                                  if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                                  WPBitSuccess = TRUE;
                               } 
                               else {
                                  if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                                  WPBitSuccess = FALSE;
                               }

                               if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                                  if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                                  PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                              WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                              RowProgErrReg, RowReadAccReg);
                                  RowCRAUsed = TRUE;
                                  if (PgmCRABitsRslt) {
                                     if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                     WPBitSuccess = TRUE;
                                  } // end if PgmCRABitsRslt
                                  else {
                                     if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                     WPBitSuccess = FALSE;
                                  } // end if !PgmCRABitsRslt
                               } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                            } // end if (!result)
                         } // end if (WP)

                         RPProgrammed = RPBitSuccess;
                         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                      } // if ( (WP || RP) && (RowPgmSuccess == TRUE) )

                      RowAddr = OrgRowAddr;

                   } // end if (ReProg1to0) 

                } // end if (comp_result == -1)
                else if (comp_result == 0) {

                   if (Datalog) printf("\nRow %d: Data bits on this row has already been programmed properly.\n",RowAddr);
                   RowPgmSuccess = TRUE;
                   BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);

                   RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                   if (Technology == 8) {
                      WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                      RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                      RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                   }
                   else {
                      WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                      RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                      RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                   }

                   OrgRepairFromRead = RepairFromRead;
                   PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();
 
                   if ((WPBitFailCnt == 0) && (RPBitFailCnt > 0)) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         RPBitSuccess = FALSE;
                         continue;
                      } // end if (WPProgrammed)
                      else { //  if (!WPProgrammed) & RP bit is set -> program RP bit
                         if ( RP && (RPProgrammed == FALSE) ) {
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", RowAddr);
                            RPBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WPFromRead, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", RowAddr);

                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = TRUE;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = FALSE;
                               } // end if !PgmCRABitsRslt
                            } // if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
 
                            RPProgrammed = RPBitSuccess;

                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            if (Technology == 8) {
                               WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                               RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                               RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                            }
                            else {
                               WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                               RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                               RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                            }

                            TWPDLFFRow(RowImageToWrite, RowImageFromRead, WPFromRead, RP, OrgRepairFromRead, RowAddr,
                                       BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                       PreRPPgmGFUSE, Technology, Datalog, site);

                         } // end if ( RP && (RPProgrammed == FALSE) )
                      } // end if (!WPFromRead)
                   } // end if ( (WPBitFailCnt == 0) && (RPBitFailCnt > 0) )

                   if ((WPBitFailCnt > 0) && (RPBitFailCnt == 0)) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         continue;
                      } // end if (WPProgrammed)
                      else { // if (!WPProgrammed)
                         if (WP) {
                            // Program WP Bit
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", RowAddr);
                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            if (Technology == 8) {
                               WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                               RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                               RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                            }
                            else {
                               WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                               RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                               RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                            }

                            WPBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WP, RPFromRead, RepairFromRead,
                                                         RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                               if (Technology == 8) {
                                  WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                                  RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                                  RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                               }
                               else {
                                  WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                                  RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                                  RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                               }
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = TRUE;
                               } // end if (PgmCRABitsRslt)
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = FALSE;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

                            TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RPFromRead, OrgRepairFromRead, RowAddr,
                                       BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                       RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
                         } // end if (WP)
                      } // end else (!WPProgrammed)
                   } // end if ((WPBitFailCnt > 0) && (RPBitFailCnt == 0))

                   if ( (WPBitFailCnt > 0) && (RPBitFailCnt > 0) ) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         RPBitSuccess = FALSE;
                         continue;
                      } // end if (WPProgrammed)
                      else { // if (!WPProgrammed) && (RP & WP) bits are set -> program RP bit, then program WP bit
                         if ( RP && (RPProgrammed == FALSE) ) {
                            // program RP bit
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", RowAddr);
                            RPBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WPFromRead, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = TRUE;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = FALSE;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

                         } // end if ( RP && (RPProgrammed == FALSE) )

                         // Program WP Bit
                         if (WP) {
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", RowAddr);
                            WPBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WP, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
                            if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = TRUE;
                               } // end if (PgmCRABitsRslt)
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = FALSE;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (WP)
 
                         RPProgrammed = RPBitSuccess;
                         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, RowAddr,
                                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                      } // end if (!WPProgrammed) & RP & WP bits are set -> program RP bit, then program WP bit
                   } // end if ((WPBitFailCnt > 0) && (RPBitFailCnt > 0))

                   RowAddr = OrgRowAddr;

                } // end if (comp_result == 0)
                else { // if (comp_result != 0)

                   if (Datalog) printf("\nROW %d: This row qualifies for re-programming.  ATTEMPT TO RE-PROGRAM.\n", RowAddr);

                   if (WPProgrammed) {
                      if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                          "No other programming will be done on this row.\n", RowAddr);
                      RowPgmSuccess = FALSE;
                      BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                      continue;
                   } // end if (WPProgrammed)
                   else { // if (!WPProgrammed)
                       if( (Technology == 6 or Technology == 7) and ASIC_Alert820 ) {
                           if (Datalog) {
                               printf("\nMasking data to prevent re-programming of programmed bits.\n");
                               printf("Using the folowing to program:");
                               MaskImage.Print((const char*)buff); 
                           }
                           PgmFFRow(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A], InPin, OutPin,
                                    VddPin, VppPin, Datalog, Technology, site,
                                    MaskImage, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg, ASIC_Alert820);
                               //compare OrgImageFromRead to orig RowImageToWrite
                               //if match and OrgRowProgErrReg = 7 set OrgRowProgErrReg to 0
                           if( RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog) == 0) {
                               char ProgErr[33] = "";
                               EV_String ProgErrStr("");
                               int ErrEnd = 4;   int ErrStart = 0;
                               OrgRowProgErrReg.PrintToStr(ProgErr);
                               for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--)
                                   ProgErrStr.concatSprintf("%s", (ProgErr[bitcntr]=='0'?"0":"1"));
              
                               if( strcmp(ProgErrStr,"00111") == 0 )
                                   OrgRowProgErrReg.Set(0);
                           }
                       } else {
                           PgmFFRow(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A], InPin, OutPin,
                                    VddPin, VppPin, Datalog, Technology, site,
                                    RowImageToWrite, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg);
                       }
                       CalErrAccum(OrgRowProgErrReg, OrgRowReadAccReg, Technology, RowAFUSE, RowRFUSE);

                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                         RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                         RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }

                      TWPDLFFRow(RowImageToWrite, OrgImageFromRead, WP, RP, RepairProgrammed, RowAddr, 
                                 BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                 PreRPPgmGFUSE, Technology, Datalog, site);

                      //Compare the image blown with the image we wanted to blow.  May need to repair
                      if (Datalog) printf("\nPROGRAMMED ROW %d.  Now, compare the Expected Image of Row %d "
                                          "to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                      comp_result = RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog);
                   } // if (!WPProgrammed)

                   // Read image from Intended Row image != to the Expected image
                   if (comp_result != 0) {

                      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED ROW %d. \n",RowAddr);

                      if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed ) {
                         if (Datalog) printf("\nAttempt to program CRA bits to repair Row %d.\n", RowAddr);
                         IncrementalImage.UpdateWriteImage(RowImageToWrite, OrgImageFromRead);
                         CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
                         if (CalCRARslt) {
                            PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        CRAString, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = TRUE;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\nProgrammed CRA bits on Row %d.  Now, compare the Expected Image "
                                                   "of Row %d to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                               comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
                               if (comp_result == 0) {
                                  if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n"
                                  "\nSUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr, RowAddr);
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairFromRead, RowAddr, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);
                                  RowPgmSuccess = TRUE;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (comp_result == 0)
                               else  // if (comp_result !=0)
                                   if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n", RowAddr);
                            } // end if (PgmCRABitsRslt)
                         } // end if (CalCRARslt)
                      } // end if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed )

                      if ( (RepairBit == 1) && (RowPgmSuccess == FALSE) ) {
                         if (Datalog) printf("\nDetermine the Controller-based Row.\n");

                         /* determine which controller-based row to be used for programming */
                         FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

                         // Program controller-based row
                         if (RepairRow != 0) {
                            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
                            FFOper.FuseFarmSet(threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
                            FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

                            // compare the image from the MG0 read to the Zero image.
                            ZeroImage.SetRowNum(RepairRow);
                            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                            // If the controller-based row contains all zeroes, begin to program this row
                            if ( comp_result == 0 ) {

                               // Program the Repair bit on the unsuccessfully programmed intended row
                               if (Technology == 8) {
                                  if ( !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                                         "was unsuccessfully programmed.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = TRUE;                            
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = TRUE;
                                     } // end if comp_result
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = FALSE;
                                     } // end if PgmCRABitsRslt
                                  } // end if ( !RowCRAUsed )
                               } // if (Technology == 8)
                               else { // if (Technology != 8)
                                  if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                                      "was unsuccessfully programmed.\n", RowAddr);
                                  RprBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                FALSE, FALSE, RepairBit,
                                                                RowImageToWrite, RowImageFromRead,
                                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                                  if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead,
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = TRUE;
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = TRUE;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = FALSE;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                               } // if (Technology != 8)

                               CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                               TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairBit, RowAddr,
                                          BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                          RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                               if (RprBitSuccess) {
                                  if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                                  PgmFFRow(RepairRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                                  RepairedRowNum++;
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);

                                  //Compare the image blown on the controller-based row with the expected image.
                                  if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                                      "Now, compare the Expected Image of Row %d "
                                                      "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                                  //If the result of the compare above does not reveal a match
                                  //then let's attempt using the FROM ROW 0
                                  if (comp_result != 0) {
                                     if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     if (Technology < 8) {
                                        if (Datalog) printf("Checking Availability of Row 0.\n");
                                           if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                              result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                      threads[Program_Mg1A], threads[Read_Mg1A],
                                                                      InPin, OutPin, VddPin, VppPin, Datalog,
                                                                      Technology, RowCRAUsed, site,
                                                                      RowImageToWrite, RowImageFromRead,
                                                                      RowProgErrReg, RowReadAccReg, Redun,
                                                                      FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                              if (result) {
                                                 RowPgmSuccess = TRUE;
                                                 CurrentRow = RowAddr;
                                                 BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                              } // end if (result)
                                              else { // (!result)
                                                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                              } // (!result)
                                           }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                           else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                              if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                              RowPgmSuccess = FALSE;
                                              RprBitSuccess = FALSE;
                                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                           } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     } // if (Technology < 8)
                                     else {  // (Technology > 8)
                                           RowPgmSuccess = FALSE;
                                           RprBitSuccess = FALSE;
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (Technology > 8)
                                  } // if (comp_result != 0) 
                                  else { // (comp_result == 0)
                                     if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     RepairedRowNum++;
                                     RowPgmSuccess = TRUE;
                                     CurrentRow = RepairRow;
                                     RowImageFromRead = RepairImageFromRead;
                                     BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                                  } // end (comp_result == 0)
                               } // if (RprBitSuccess)
                               else { // !RprBitSuccess
                                  if (Technology < 8) {
                                     if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                                     if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                        result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                threads[Program_Mg1A], threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog,
                                                                Technology, RowCRAUsed, site,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                                Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                        if (result) {
                                           RowPgmSuccess = TRUE;
                                           CurrentRow = RowAddr;
                                           BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                        } // end if (result)
                                        else { // (!result)
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (!result)
                                     }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                     else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                        if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                        RowPgmSuccess = FALSE;
                                        RprBitSuccess = FALSE;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  } // end if (Technology < 8)
                                  else {  // if (Technology > 8)
                                     RowPgmSuccess = FALSE;
                                     RprBitSuccess = FALSE;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // if (Technology > 8)
                               } // !RprBitSuccess
                            } // end controller-based row = zeroimage
                            else { // controller-based row != ZeroImage
                               if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).", RepairRow);
                               if (Technology < 8) {
                                  if (Datalog) printf("  Checking Availability of Row 0.\n");
                                  if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                     result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                             threads[Program_Mg1A], threads[Read_Mg1A],
                                                             InPin, OutPin, VddPin, VppPin, Datalog,
                                                             Technology, RowCRAUsed, site,
                                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                             Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                     if (result) {
                                        RowPgmSuccess = TRUE;
                                        CurrentRow = RowAddr;
                                        BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                     } // end if (result)
                                     else { // (!result)
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (!result)
                                  }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                  else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                     RowPgmSuccess = FALSE;
                                     RprBitSuccess = FALSE;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               } // if (Technology < 8) 
                               else {  // if (Technology > 8) 
                                  RowPgmSuccess = FALSE;
                                  RprBitSuccess = FALSE;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // if (Technology > 8)
                            } // end controller-based row != ZeroImage
                         } // end If Repair Row is a controller-based row
                         else { // use Row 0 as a repair row
                            if (Technology < 8) {
                               if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                                   "Checking Availability of Row 0.\n");
                               if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                  result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                          threads[Program_Mg1A], threads[Read_Mg1A],
                                                          InPin, OutPin, VddPin, VppPin, Datalog,
                                                          Technology, RowCRAUsed, site,
                                                          RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                          Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                  if (result) {
                                     RowPgmSuccess = TRUE;
                                     CurrentRow = RowAddr;
                                     BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                  } // end if (result)
                                  else { // (!result)
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (!result)
                               }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                               else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                                  RowPgmSuccess = FALSE;
                                  RprBitSuccess = FALSE;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            } // end if (Technology < 8)
                            else {  // if (Technology > 8) 
                               RowPgmSuccess = FALSE;
                               RprBitSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // if (Technology > 8)
                         } // end Use Row 0 as a repair row
                      } // end if ( (RepairBit == 1) && (RowPgmSuccess == FALSE) )

                      if ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) { // Row 0 is Active Redundant Row
                         if (Technology < 8) { 
                            if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                            if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                               result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                       threads[Program_Mg1A], threads[Read_Mg1A],
                                                       InPin, OutPin, VddPin, VppPin, Datalog,
                                                       Technology, RowCRAUsed, site,
                                                       RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                       Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                               if (result) {
                                  if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                  RowPgmSuccess = TRUE;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (result)
                               else { // (!result)
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (!result)
                            }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                            else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                               RprBitSuccess = FALSE;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         } // end if (Technology < 8)
                         else {  // if (Technology > 8) 
                            RowPgmSuccess = FALSE;
                            RprBitSuccess = FALSE;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // if (Technology > 8)
                      } // end if ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) --> Row 0 is holding the address of the Active Redundant Row

                   } // end if Read image from Intended Row != to the Expected image
                   else {  // Row image from read = to the intended to be programmed image
                      if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                      RowPgmSuccess = TRUE;
                      CurrentRow = RowAddr;
                      RowImageFromRead = OrgImageFromRead;
                      BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                   } // end else (Row image from read = to the intended to be programmed image)


                   if ( (WP || RP) && (RowPgmSuccess == TRUE) ) {

                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                         RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                         RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }
                      OrgRepairFromRead = RepairFromRead;
                      TotalRowAFUSE = RowAFUSE;
                      PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                      if (RP) {
                         if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                             "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                         result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                WPFromRead, RP, OrgRepairFromRead,
                                                RowImageToWrite, RowImageFromRead,
                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                         CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                         TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
 
                         if (!result) {
                            // Check for the programmed RP bit
                            RowImageFromRead.PrintToStr(ReadImage);
                            if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                               if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                               RPBitSuccess = TRUE;
                            } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                            else {
                               if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                               RPBitSuccess = FALSE;
                            }

                            if ( !RPBitSuccess && (RowRFUSE != 6) &&
                                 ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                  RPBitSuccess = TRUE;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                  RPBitSuccess = FALSE;
                               } // end if !PgmCRABitsRslt
                            } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (!result)
                         else RPBitSuccess = TRUE;
                      } // end if (RP)

                      if (WP) {
                         if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                             "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                         result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                WP, RP, OrgRepairFromRead,
                                                RowImageToWrite, RowImageFromRead,
                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                         CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                         TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
 
                         if (!result) {
                            // Check for the programmed WP bit
                            if (RowRFUSE == 6) {
                               if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                               WPBitSuccess = TRUE;
                            } 
                            else {
                               if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                               WPBitSuccess = FALSE;
                            }

                            if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = TRUE;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                  WPBitSuccess = TRUE;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                  WPBitSuccess = FALSE;
                               } // end if !PgmCRABitsRslt
                            } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (!result)
                      } // end if (WP)
 
                      RPProgrammed = RPBitSuccess;
                      TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                                 BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                 RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                   } // if ( (WP || RP) && (RowPgmSuccess == TRUE) )

                   RowAddr = OrgRowAddr;

                } // end if (comp_result != 0)
             } // end else Current RowAddr is not a controller-based row                 
           } // end else Row has data bits to be programmed.
          } // end for each row
        } // end if (ReProg) 
        else if (!ReProg) {  

          //If we are NOT to attempt re-program, then simply read the image with Mg1A read, and store it for testware.
          //If the proper image is read for all rows, return a pass, else return a fail.  Continue through all rows required 
          //To collect the full image...  Of course, !ReProg is redundant with the else.  It's Here for readability.

          if (Datalog) printf("\n\n\nSome bits are blown on this die, ReProg is FALSE.  "
                              "Reading FuseFarm Row(s) & collecting images...\n");
          BlockImageToWrite.SetFinalString(""); 

          for (RowAddr = BlockImageToWrite.GetStartRow(); 
                         BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite); RowAddr++) {

            OrgRowAddr = RowAddr;           
            FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
            FFOper.FuseFarmSet(threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
            FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);

            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
            if (Technology == 8) {
                WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
                RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
                RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
            }
            else {
                WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
                RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
                RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
            }

            if (RepairFromRead) { // Repair Bit blown.  Read from Controller-based Row
              int RepairRow = 0;
              int OddRepaired = 0;
              int EvenRepaired = 0;
              int BadRepRow = 0;
              FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);
              if (Datalog) printf("\nRepair Bit on Row %d programmed.  "
                                  "Read from Controller-based Row %d.\n", RowAddr, RepairRow);
              FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
              FFOper.FuseFarmSet(threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
              FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);
              RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
              RowAddr = RepairRow;
            }

            if ((Technology >= 2) && (Technology <= 5))
              FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
            if ((Technology >= 6) && (Technology <= 8))
              FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);

            if (Datalog) {
              if ((Technology >= 2) && (Technology <= 8)) {
                // extract CRA bits from RowReadCRA
                char CRAReg[33] = "";
                EV_String CRAbits("");
                int CRAStart;
                int CRAEnd;
                if ((Technology >= 6) && (Technology <= 8)) {
                  CRAStart = 0;      CRAEnd = 5;
                }
                else {
                  CRAStart = 22;      CRAEnd = 27;
                }

                RowReadCRA.PrintToStr(CRAReg);
                for (int bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
                   CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
                }
                printf("\n  Mg1A Read Row %d:\n", RowAddr);
                sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s",
                        CRAbits.getSafeString(), ParityBitsFromRead.getSafeString());
                RowImageFromRead.Print((const char*)buff);
              } // if ((Technology >= 2) && (Technology <= 8))
              else {  // not ((Technology >= 2) && (Technology <= 8))
                printf("\n  Mg1A Read Row %d:\n", RowAddr);
                sprintf(buff, "\t[ParityBits]:[D0:D31] ==> %s", ParityBitsFromRead.getSafeString());
                RowImageFromRead.Print((const char*)buff);
              }
            } // end Datalog

            comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
            if (comp_result == 0) {
              if (Datalog) printf("Row %d has already been programmed properly\n", RowAddr);
            } 
            else  {  // if (comp_result != 0)
              if (Datalog) printf("Row %d has NOT been programmed properly. \n", RowAddr);
            }
            BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
            RowAddr = OrgRowAddr;
          } // end For loop

          BlockImageToWrite.CleanupBeforeExit(ReturnString[site]);
          continue;

        } //end no ReProg 

      } //end if ReProbe 
      else if (!ReProbe) { 

        //Reader has not indicated That this is a re-probe.  Since this is the production default.  Abort now
        //in the interest of test time.  A return image for testware has already been collected with the Zero read.  
        //Of course, the !reprobe is redundant with the else, but here for readability.

        if (Datalog) printf("WARNING: This die already has some bits blown. Reprobe is not set. Aborting. \n");
        BlockImageToWrite.CleanupBeforeExit(ReturnString[site]);
        MF_result[site] = FAIL;
        continue;

      } // end else if (!ReProbe)

    }  // if (PassMG0Read == FALSE)
    else { // NORMAL PRODUCTION OPERATION

      // Does NOT Fail Mg0 Read.  Attempt a Normal Program. Use the row 0 upon failure to program, if possible.
      // As soon as repair is not possible, Continue. 

      BlockImageToWrite.SetFinalString(""); 

      for (RowAddr = BlockImageToWrite.GetStartRow(); 
           BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite) && continuetoprog; RowAddr++) {

       NFUSE = NFUSE + RowImageToWrite.NumberOfFuse();
       Redun = FALSE;
       RowAFUSE = 0;
       RowRFUSE = 0;
       RowCRAUsed = FALSE;
       RprBitSuccess = TRUE;
       RPBitSuccess = TRUE;
       WPBitSuccess = TRUE;
       RowPgmSuccess = FALSE;
       OrgRowAddr = RowAddr;
       PreRPPgmGFUSE = 0;
       CntrlBasedRow = FALSE;
       OrgImageFromRead.Set(0);

       //If there is no bit to be blown... Save test time.
       if (RowImageToWrite.NumberOfFuse() == 0) {
          if (Datalog) printf("\nROW %d: Data indicates that there is no fuse "
                              "to be programmed for this row. Skipping...\n",RowAddr);
          TWPDLFFRow(RowImageToWrite, ZeroImage, WP, RP, 0, RowAddr, BlkNum, 
                     CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                     RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
          RowPgmSuccess = TRUE;
          CurrentRow = RowAddr;
          BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
       } // end there is no bit to be blown...
       else { // Row has data bits to be programmed.
       
          if (Datalog) printf("\n\nPRE-READ Image on Row %d:\n", RowAddr);
          CheckRowData(RowAddr, CntrlBasedRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A], NumRepairRows,
                       InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                       OrgImageFromRead, RowImageFromRead, 
                       WPProgrammed, RPProgrammed, RepairProgrammed);

          if (RPProgrammed) {
              if (Datalog) printf("\nRP bit on ROW %d is programmed. "
                                  "No other data bit will be programmed on this row.\n", RowAddr); 
              RowPgmSuccess = FALSE;
              BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
              continue;
        }  
        else if (WPProgrammed) {
          if (Datalog) printf("\nWP bit on ROW %d is programmed. "
                              "No other data bit will be programmed on this row.\n", RowAddr); 
          RowPgmSuccess = FALSE;
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
          continue;
        }  
        else { // if (!RPProgrammed && !WPProgrammed)
          if (Datalog) printf("\nROW %d has not been programmed. "
                              "Attempt to program this row.\n", RowAddr); 
          PgmFFRow(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A], 
                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                   RowImageToWrite, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg);
          CalErrAccum(OrgRowProgErrReg, OrgRowReadAccReg, Technology, RowAFUSE, RowRFUSE);
          TWPDLFFRow(RowImageToWrite, OrgImageFromRead, WP, RP, RepairProgrammed, RowAddr, BlkNum, 
                     CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                     PreRPPgmGFUSE, Technology, Datalog, site);

          if (Datalog) printf("\nPROGRAMMED ROW %d.  Now, compare the Expected Image of Row %d "
                              "to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
          comp_result = RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog);

          // Read image from Intended Row != Golden image
          if (comp_result != 0) {

            if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED ROW %d. \n",RowAddr);

            if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed ) {
              if (Datalog) printf("\nAttempt to program CRA bits to repair Row %d.\n", RowAddr);
              IncrementalImage.UpdateWriteImage(RowImageToWrite, OrgImageFromRead);
              CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
              if (CalCRARslt) {
                PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                            InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                            CRAString, RowImageToWrite, RowImageFromRead, 
                                            RowProgErrReg, RowReadAccReg);
                RowCRAUsed = TRUE;
                if (PgmCRABitsRslt) {
                  if (Datalog) printf("\nPROGRAMMED CRA bits on Row %d.  Now, compare the Expected Image "
                                      "of Row %d to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
                  if (comp_result == 0) {
                    if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n"
                                        "\nSUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr, RowAddr);
                    CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                    TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairProgrammed, RowAddr, BlkNum, 
                               CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                               PreRPPgmGFUSE, Technology, Datalog, site);
                    RowPgmSuccess = TRUE;
                    CurrentRow = RowAddr;
                    BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                  } // end if comp_result
                  else  // if comp_result !=0
                    if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n", RowAddr);
                } // end if PgmCRABitsRslt
              } // end if CalCRARslt
            } // end if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed )

            if ( (RepairBit == 1) && (RowPgmSuccess == FALSE) ) {
              if (Datalog) printf("\nDetermine the Controller-Based Row.\n");

              /* determine which controller-based row to be used for programming */
              FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

              // Program controller-based row
              if (RepairRow != 0) {

	            // Use Margin Read to read the programmed row
                if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (tm_rslt)FAIL;
                if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (tm_rslt)FAIL;
                FFOper.Wait(PSDelay);
  
	            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
	            FFOper.FuseFarmSet(threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
	            FFOper.FuseFarmGet(threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

	            // compare the image from the MG0 read to the Zero image.
	            ZeroImage.SetRowNum(RepairRow);
	            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
	            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

	            // If the controller-based row contains all zeroes, begin to program this row
	            if ( comp_result == 0 ) {

	              // Program the Repair bit on the unsuccessfully programmed intended row
                  if (Technology == 8) {
                     if ( !RowCRAUsed ) {
                        if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                            "was unsuccessfully programmed.\n", RowAddr);
                        PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                    RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                    RowProgErrReg, RowReadAccReg);
                        RowCRAUsed = TRUE;                            
                        if (PgmCRABitsRslt) {
                           if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = TRUE;
                        } // end if PgmCRABitsRslt
                        else {
                           if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = FALSE;
                        } // end if !PgmCRABitsRslt
                     } // end if ( !RowCRAUsed )
                  } // if (Technology == 8)
                  else { // if (Technology != 8)
	                 if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                         "was unsuccessfully programmed.\n", RowAddr);
	                 RprBitSuccess = PgmParityBits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   FALSE, FALSE, RepairBit, 
                                                   RowImageToWrite, RowImageFromRead, 
                                                       RowProgErrReg, RowReadAccReg, ASIC_Alert820);

	                 if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                        if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                        PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                    RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                    RowProgErrReg, RowReadAccReg);
                        RowCRAUsed = TRUE;                            
                        if (PgmCRABitsRslt) {
                           if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = TRUE;
                        } // end if PgmCRABitsRslt
                        else {
                           if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = FALSE;
                        } // end if !PgmCRABitsRslt
                     } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                  } // if (Technology != 8)

                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                  TWPDLFFRow(RowImageToWrite, RowImageFromRead, FALSE, FALSE, RepairBit, RowAddr, BlkNum, 
                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                             PreRPPgmGFUSE, Technology, Datalog, site);

                  if (RprBitSuccess) {
	        	     if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
	        	     PgmFFRow(RepairRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                              RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                     RepairedRowNum++;
	        	     CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
	        	     TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, RepairBit, RepairRow, 
                              BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                              RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

	        	     //Compare the image blown on the controller-based row with the expected image.
                     if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                         "Now, compare the Expected Image of Row %d "
                                         "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                     comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                     //If the result of the compare above does not reveal a match
                     //then let's attempt using the FROM ROW 0
                     if (comp_result != 0 ) {
                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                        if ( Technology < 8 ) {
                           if (Datalog) printf("Checking Availability of Row 0.\n");
                           if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                              result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                      threads[Program_Mg1A], threads[Read_Mg1A],
                                                      InPin, OutPin, VddPin, VppPin, Datalog,
                                                      Technology, RowCRAUsed, site,
                                                      RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                      Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                              if (result) {
                                 RowPgmSuccess = TRUE;
                                 CurrentRow = RowAddr;
                                 BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                              } // end if (result)
                              else { // (!result)
                                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                              } // (!result)
                           }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                           else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                              if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                              RowPgmSuccess = FALSE;
                              RprBitSuccess = FALSE;
                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                           } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                        } // if ( Technology < 8 )
                        else {  // if ( Technology > 8 )
                           RowPgmSuccess = FALSE;
                           RprBitSuccess = FALSE;
                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                        } // if ( Technology > 8 )
                     } // end with Row 0 programming
                     else {  // RepairImageFromRead = to the intended image
                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                        RepairedRowNum++;
                        RowPgmSuccess = TRUE;
                        CurrentRow = RepairRow;
                        RowImageFromRead = RepairImageFromRead;
                        BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                     } // end else (RepairImageFromRead = to the intended image)
	              } // if (RprBitSuccess)
	              else { // !RprBitSuccess
                     if (Technology < 8) {
	        	       if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                          if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                             result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                     threads[Program_Mg1A], threads[Read_Mg1A],
                                                     InPin, OutPin, VddPin, VppPin, Datalog,
                                                     Technology, RowCRAUsed, site,
                                                     RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                     Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                             if (result) {
                                RowPgmSuccess = TRUE;
                                RprBitSuccess = TRUE;
                                CurrentRow = RowAddr;
                                BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                             } // end if (result)
                             else { // (!result)
                                BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                             } // (!result)
                          }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                          else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                             if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                             RowPgmSuccess = FALSE;
                             RprBitSuccess = FALSE;
                             BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                          } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                     } // end if (Technology < 8)
                     else {  // if ( Technology > 8 )
                          RowPgmSuccess = FALSE;
                          RprBitSuccess = FALSE;
                          BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                     } // if ( Technology > 8 )
	              }  // !RprBitSuccess

	            } // end controller-based row = zeroimage
	            else { // controller-based row != ZeroImage
                  if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).\n", RepairRow);
                  if (Technology < 8) {
                      if (Datalog) printf("  Checking Availability of Row 0.\n");
                      if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                         result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                 threads[Program_Mg1A], threads[Read_Mg1A],
                                                 InPin, OutPin, VddPin, VppPin, Datalog,
                                                 Technology, RowCRAUsed, site,
                                                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                 Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                         if (result) {
                             RowPgmSuccess = TRUE;
                             CurrentRow = RowAddr;
                             BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                         } // end if (result)
                         else { // (!result)
                             BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (!result)
                      }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                      else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                            RprBitSuccess = FALSE;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // if (Technology < 8)
                      else {  // if ( Technology > 8 )
                         RowPgmSuccess = FALSE;
                         RprBitSuccess = FALSE;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      } // if ( Technology > 8 )
	            } // end controller-based row != ZeroImage

              } // end If Repair Row is a controller-based row
              else { // use Row 0 as a repair row
                if (Technology < 8) {
                    if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                        "Checking Availability of Row 0.\n");
                    if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                         result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                 threads[Program_Mg1A], threads[Read_Mg1A],
                                                 InPin, OutPin, VddPin, VppPin, Datalog,
                                                 Technology, RowCRAUsed, site,
                                                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                 Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                         if (result) {
                            RowPgmSuccess = TRUE;
                            CurrentRow = RowAddr;
                            BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                         } // end if (result)
                         else { // (!result)
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (!result)
                    } // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                    else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                         RprBitSuccess = FALSE;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                    } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                } // if (Technology < 8) 
                else {  // if ( Technology > 8 )
                    RowPgmSuccess = FALSE;
                    RprBitSuccess = FALSE;
                    BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                } // if ( Technology > 8 )
              } // end Use Row 0 as a repair row
            } // end ( (RepairBit == 1) && (RowPgmSuccess == FALSE) )

            if ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) { // Row 0 is holding the address of Active Redundant Row
              if (Technology < 8) { 
                 if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                 if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                    result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                            threads[Program_Mg1A], threads[Read_Mg1A],
                                            InPin, OutPin, VddPin, VppPin, Datalog,
                                            Technology, RowCRAUsed, site,
                                            RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                            Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                    if (result) {
                       if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                       RowPgmSuccess = TRUE;
                       CurrentRow = RowAddr;
                       BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                    } // end if (result)
                    else { // (!result)
                       BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                    } // (!result)
                 }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                 else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                    if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                    RprBitSuccess = FALSE;
                    BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                 } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
              } // end if (Technology < 8) 
              else {  // if (Technology > 8) 
                 RowPgmSuccess = FALSE;
                 RprBitSuccess = FALSE;
                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
              } // if (Technology > 8)
            } // end if ( (RepairBit != 1) && (RowPgmSuccess == FALSE) ) --> Row 0 is holding the address of Active Redundant Row

          }  // end if Read image from Intended Row != to the Expected image
          else {  // Row image from read = to the intended to be programmed image
            if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
            RowPgmSuccess = TRUE;
            CurrentRow = RowAddr;
            RowImageFromRead = OrgImageFromRead;
            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
          } // end else (Row image from read = to the intended to be programmed image)
        } // end else !RPProgrammed && !WPProgrammed 
       } // end else Row has data bits to be programmed
       
       if ( (WP || RP) && (RowPgmSuccess == TRUE) ) {

         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
         if (Technology == 8) {
            WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
            RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
            RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
         }
         else {
            WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
            RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
            RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
         }
         OrgRepairFromRead = RepairFromRead;
         TotalRowAFUSE = RowAFUSE; 
         PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

         if (RP) { 
           if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                               "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
           result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                  InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                  WPFromRead, RP, OrgRepairFromRead, 
                                  RowImageToWrite, RowImageFromRead, 
                                  RowProgErrReg, RowReadAccReg, ASIC_Alert820);
           RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
           if (Technology == 8) {
              WPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "01") == 0) ? TRUE : FALSE;
              RPFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "10") == 0) ? TRUE : FALSE;
              RepairFromRead = (strcmp(ParityBitsFromRead.getSafeString(), "11") == 0) ? 1 : 0;
           }
           else {
              WPFromRead = (ParityBitsFromRead[0] == '1') ? TRUE : FALSE;
              RPFromRead = (ParityBitsFromRead[1] == '1') ? TRUE : FALSE;
              RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
           }
           CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
           TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

           if (!result) {
             // Check for the programmed RP bit 
             RowImageFromRead.PrintToStr(ReadImage);
             if ( (!RPFromRead) && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
               if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
               RPBitSuccess = TRUE;
             } // end if ( (!RPFromRead) && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
             else {
               if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
               RPBitSuccess = FALSE;
             }

             if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RPCRAstr, RowImageToWrite, RowImageFromRead, 
                                           RowProgErrReg, RowReadAccReg);
               RowCRAUsed = TRUE;
               if (PgmCRABitsRslt) {
                 if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                 RPBitSuccess = TRUE;
               } // end if PgmCRABitsRslt
               else {
                 if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                 RPBitSuccess = FALSE;
               } // end if !PgmCRABitsRslt
             } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

           } // end if (!result)
           else RPBitSuccess = TRUE;
         } // end if (RP)
         
         if (WP) { 
           if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                               "Attempt to program WP Bit on ROW %d.\n", RowAddr);
           result = PgmParityBits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                  InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                  WP, RP, OrgRepairFromRead, 
                                  RowImageToWrite, RowImageFromRead, 
                                  RowProgErrReg, RowReadAccReg, ASIC_Alert820);
           CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
           TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
         
           if (!result) {
             // Check for the programmed WP bit 
             if (RowRFUSE == 6) {
               if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
               WPBitSuccess = TRUE;
             } else {
               if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
               WPBitSuccess = FALSE;
             }

             if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, threads[Program_Mg1A], threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           WPCRAstr, RowImageToWrite, RowImageFromRead, 
                                           RowProgErrReg, RowReadAccReg);
               RowCRAUsed = TRUE;
               if (PgmCRABitsRslt) {
                 if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                 WPBitSuccess = TRUE;
               } // end if PgmCRABitsRslt
               else {
                 if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                 WPBitSuccess = FALSE;
               } // end if !PgmCRABitsRslt
             } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
           } // end if (!result)
         } // end if (WP)

         RPProgrammed = RPBitSuccess;
         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow, 
                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

       } // if ( (WP || RP) && (RowPgmSuccess == TRUE) )

       RowAddr = OrgRowAddr;

      } // end For RowAddr loop
     
    } // end NORMAL PRODUCTION PROGRAMMING

   
    BlockImageToWrite.CleanupBeforeExit(ReturnString[site]);
    ExpectedString = BlockImageToWrite.GetInitString();
    ExpToPgmStrCompare = ((ExpectedString == ReturnString[site]) && WPBitSuccess
                           && RPBitSuccess && RprBitSuccess) ? TRUE : FALSE;
    if (ExpToPgmStrCompare == FALSE) {
      printf("\nUNSUCCESSFULLY PROGRAMMED Data & Parity bits to the Expected string.\n");
      MF_result[site] = FAIL;
    } // if (ExpToPgmStrCompare == FALSE)
    else {
      printf("\nSUCCESSFULLY PROGRAMMED Data & Parity bits to the Expected string.\n");
      MF_result[site] = PASS;
    } // if (ExpToPgmStrCompare == TRUE)

    if (TWDatalog == 0) {  // Send DieID parameters to testware
      EV_String FlipReturnStr("");
      BlockImageToWrite.SetFinalString(ReturnString[site], TRUE);
      FlipReturnStr = BlockImageToWrite.GetFinalString();
      TWPDLDieID(FlipReturnStr, ExpToPgmStrCompare, NFUSE, Datalog, Technology, site);
    } // end if (TWDatalog == 0)

 } // end For Site loop

 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vdd_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);   
 }

 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VppPin.NumPins(); pin_counter++) {
   Pin = VppPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vpp_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);   
 }

 delete [] present_vdd_value;
 delete [] present_vpp_value;
 
 set_active_sites(EnabledSites, __FILE__, __LINE__, "active_site");
 EVm_MF_conclusion();
 return(MF_result); 

} // end Execute



//------------------------------------------------------------------------------
void TIFFProg::StartUp( void )
{ } // TIFFProg::StartUp 

//------------------------------------------------------------------------------
boolean TIFFProg::ParamCheck( void ) {

 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber   site;

 int32 fstat,len;
 FuseFarmVectorOps Oper;
 

 //This ParamCheck can be entered three different ways.  It is called automatically when
 //The program loads, and when the user changes an argument.  At these times, 
 //FFRunTimeParamChk is zero.  We can call it ourselves during run-time, with 
 //FFRunTimeParamChk set high.  Since RunTimeParamCheck is called each time 
 //the method is executed, use it sparingly for things that the user can change outside of
 //the arguments to this method. 

 if (!FFRunTimeParamChk) {
   //First let's check Threads Array.  Make sure we can read the values.
   //check existence of threads at run-time, when there is an active pattern sequence. 
   fstat = 0;  
   if (Threads.IsValid()) 
     if (Threads.GetDataType() == EXPR_INTEGER && Threads.GetIndexType() == EXPR_INTEGER) 
       if ((len = Threads.GetNumPoints()) == num_threads) {
         const int* threads = Threads.GetIntArray();
         if ( threads != NULL)
           for (fstat= 0 ; fstat < len; fstat++) 
             if  (threads[fstat] > 8192 ||threads[fstat] < 0  )
               break; //If we get an invalid thread, break out of for loop
       }

   if (fstat != len) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Threads input.\n"
                "Please make sure you are using the function IntArray() with %d elements.\n"
                "each of those elements should resolve to a valid thread index in your \n"
                "pattern sequence.  See usage.\n",num_threads);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   fstat = 0;
   if (VddVoltages.IsValid()) 
     if (VddVoltages.GetDataType() == EXPR_REAL && VddVoltages.GetIndexType() == EXPR_INTEGER) 
       if ((len = VddVoltages.GetNumPoints()) == num_vdd_voltages)
         if ( VddVoltages.GetIntArray() != NULL)
           fstat++;

   if (!fstat && Technology == TR_NO_INT) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Must specify (valid Technology input)\n"
                "OR (valid VddVoltages & VppVoltages input).  Received invalid VddVoltages.\n"
                "Should resolve to an IntArray() with %d elements.  See usage.\n",num_vdd_voltages);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   fstat = 0;
   if (VppVoltages.IsValid()) 
     if (VppVoltages.GetDataType() == EXPR_REAL && VppVoltages.GetIndexType() == EXPR_INTEGER) 
       if ((len = VppVoltages.GetNumPoints()) == num_vpp_voltages)
         if ( VppVoltages.GetIntArray() != NULL)
           fstat++;

   if (!fstat && Technology == TR_NO_INT)  {
        sprintf(FFErrStr, "TIFFProg::ERROR - Must specify (valid Technology input)\n"
                "OR (valid VddVoltages & VppVoltages input).  Received invalid VppVoltages.\n"
                "Should resolve to an IntArray() with %d elements.  See usage.\n",num_vdd_voltages);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }
   //resolves TIFuseFarm_vddarr and TIFuseFarm_vpparr from VddVoltages, VddVoltages, and Technology args.
   ResolveVoltages(VddVoltages, VppVoltages, Technology);

   //Check for Technology aurgument if subset or no power supply levels are entered.   
   if (Technology == TR_NO_INT  && (VddVoltages.GetNumPoints() < num_vdd_voltages  
        || VppVoltages.GetNumPoints() < num_vpp_voltages)) {
        EVm_error("TIFFProg::ERROR - Need to either define Technology, or give\n"
                  "a full set of Voltages input.", __FILE__, __LINE__);
        return (FALSE);     
   }    

   //Check number of pins.  Support multiple pins for Vdd, and Vpp, but not for Inpin and Outpin.
   if ( (InPin.NumPins() < 1) || (OutPin.NumPins() < 1) 
      || (VddPin.NumPins() < 1) || (VppPin.NumPins() < 1) ) {
       EVm_error("TIFFProg::ERROR - Need to specify at least one pin each \n"
                 "for InPin/OutPin/VddPin/VppPin input.\n", __FILE__, __LINE__);
       return (FALSE);     
   }   

   if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1)) {
       EVm_error("TIFFProg::ERROR - Please supply only one pin for InPin and \n"
          "only one pin for OutPin.\n", __FILE__, __LINE__);
       return (FALSE);     
   }

   //Check Controller Number
   if (CtlrNum == TR_NO_INT || CtlrNum < 0 || CtlrNum > MAXCONTROLLERNUM ) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Controller Num input -> %d.\n"
                "Should be from %d - %d.\n",CtlrNum, 0, MAXCONTROLLERNUM );
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   //Check BlkNum Number
   if (BlkNum == TR_NO_INT || BlkNum < 0 || BlkNum > MAXBLOCKNUM ) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid BlockNum input -> %d.\n"
                "Should be from %d - %d.\n",BlkNum, 0, MAXBLOCKNUM );
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   //Check for empty ProgParityBits argument
   if (ProgParityBits.GetNumPoints()== 0) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Please enter the states of \n"
                "\t        Write Protection Bit\n"
                "\t        Read Protection Bit\n"
                "\t    and Repair Bit.\n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   //Check for empty NumRepairRows argument
   if ((NumRepairRows == TR_NO_INT) || 
       (!(Technology == 8) && 
         (!((NumRepairRows == 1) || (NumRepairRows == 3) 
          ||(NumRepairRows == 5) || (NumRepairRows == 9)))) ||
       ((Technology == 8) && 
        (!((NumRepairRows == 0) || (NumRepairRows == 2) ||(NumRepairRows == 4))))) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid MAX row repairs %d\n"
                          "for Controller %d, Block %d.\n"
                          "The valid NumRepairRows for \n"
                          "- Non-C014_SR70 controller are 1,3,5 or 9.\n"
                          "-     C014_SR70 controller are 0,2 or 4.\n", 
                          NumRepairRows, CtlrNum, BlkNum);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return(FALSE);  
   }

   for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

    if ((StartRowNum[site] != TR_NO_INT) &&
        ((StartRowNum[site] < -1) || (StartRowNum[site] > MAXROWSINBLOCK)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid StartRowNum input -> %d.\n"
                "Should be from %d - %d.\n",StartRowNum[site], 0, MAXROWSINBLOCK );
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
    }

    if ((StartRowNum[site] != TR_NO_INT) &&
        ((StartRowNum[site] == 0) && (EnableFFRedun == TRUE)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - EnableFFRedun argument should be FALSE\n"
                " when program Row 0.\n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
    }

    //If user passed in the String to Program, check it.
    if (StrToProg[site] != NULL) {
     len = strlen(StrToProg[site]);
     if ((len < 0) || (len > FROMBLOCKSIZE)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - A FuseFarmBlock only has %d\n"
                "Efuses to blow. The length of your StrToProg has a length of %d.\n", 
                 FROMBLOCKSIZE, len) ;
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
     }
     if (!(Technology == 8) && (len > ((64-StartRowNum[site])*32))) {
        sprintf(FFErrStr,"TIFFProg::ERROR - If we start at StartRowNum %d, \n"
                "we only have %d fuses left in the FuseROM.  \n"
                "Your StrToProg has a length of %d.\n",
                StartRowNum[site], (64-StartRowNum[site])*32, len);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
     }
     if ((Technology == 8) && (EnableFFRedun == TRUE)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - Row 0 is not a Repair Row for C014_SR70 Technology.\n"
                "Please set EnableFFRedun = FALSE.  \n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
     }
    }

   } // site

   return(TRUE);  //If we got this far...
   //End NON-RunTimeCheck

  } else {  //This is a RunTimeCheck

    EVO_TIPattern* pat_LV = NULL ;
    EVO_Thread*    thread;
    EVO_PSeq*      PSeq ;
    int32          PatToCheck;

    //----- Check pattern indexes:
    len = Threads.GetNumPoints(); 
    if (len != num_threads || (len > EVt_NUMBER_OF_PATTERN_STOPS && Technology < 8)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - InCorrect number of threads in Threads argument.\n"
                "This method requires very specific FuseFarm Pattern threads to be passed \n"
                "through the Threads argument.  See the comment for the Threads argument for\n"
                "more details\n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return((tm_rslt)PARAM_FAIL);  
    }
    const int32* threads  = Threads.GetIntArray();
    if (threads == NULL) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Threads input.\n"
                "Should resolve to an IntArray() with %d elements.  See usage.\n",num_threads);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return (FALSE);     
    }

    PSeq = EV_CURTP->GetActivePSeq();
    if (PSeq==NULL || len > EVt_NUMBER_OF_PATTERN_STOPS) {
        sprintf(FFErrStr,"TIFFProg::ERROR - Couldn't find an Active pattern sequence object\n"
                "With enough pattern threads in it.\n");
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
    }
    //Check validity of each pattern
    for (int ii = 0; ii < len ; ii++) {
      PatToCheck = threads[ii];
      thread = PSeq->GetThread(PatToCheck);
      if ((thread == NULL) || EVm_invalid_pattern_index(PatToCheck, TRUE, __FILE__, __LINE__)) {
        sprintf(FFErrStr,"TIEfuseData::ERROR - Couldn't find thread number %d in the \n"
                "Active pattern sequence. Please make sure you have one.\n", PatToCheck);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
      }
      int32 numrows = thread->NumRows(EVS_InternalMode);
      if (numrows != 1) {
        sprintf(FFErrStr,"TIFFProg::ERROR - Thread number %d does not have one row in it.\n"
                "You should have only one pattern (row) in the FuseFarm threads \n", PatToCheck);
        EVm_error(FFErrStr, __FILE__, __LINE__);
        return ((boolean)FALSE);
      }
    }
          
    //If we made it this far..
    return ((boolean)TRUE);

  } // else RunTimeCheck
  
} // TIFFProg::ParamCheck 

//------------------------------------------------------------------------------
void TIFFProg::Reset( void ) {

  FuseFarmGoldenStartRow = 0;
  
} // TIFFProg::Reset 


//------------------------------------------------------------------------------
const char* TIFFProg::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIFFProg::CompileDate 

