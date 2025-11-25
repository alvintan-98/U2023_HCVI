/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseDevID.cxx                
        VERSION NO.     : 1.38
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 09/25/08 16:11:16
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseDevID.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

  

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIEfuseDevID.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/07/03    First release of TIEfuseDevID to     ***/
/***                            standard program.                    ***/
/***  hho   1.2     02/07/03    Add comment                          ***/
/***  hho   1.3     02/07/03    Add Comment                          ***/
/***  hho   1.4     02/13/03    Remove SoftTest arguments since not  ***/
/***                            needed for DieID.                    ***/
/***                            Change SoftBinNum to EFUSE00 and     ***/
/***                            remove related SoftBinNum variables  ***/
/***                            Add Pre Margin Read routine          ***/
/***                            Add bit_not_correct check at every   ***/
/***                            CompareImage call and in the         ***/
/***                            CompareImage function                ***/
/***                            Add return FAIL at every routine     ***/
/***                            if a fail occurs.                    ***/
/***  hho   1.5     05/15/03    Add the include of RunTimeData, add a***/
/***                            inttostr function.                   ***/   
/***                            Add the return of Fabcode to         ***/
/***                            GetFabcode function                  ***/
/***                            Add GetLotNumber function to return  ***/
/***                            lot number from the read image       ***/
/***                            Add GetWafNum function to return     ***/
/***                            wafer number from the read image.    ***/     
/***                            Add GetYCoord and GetXCoord functions***/
/***                            from the read image.                 ***/
/***                            Remove the temporary GetCheckSum fnc.***/
/***                            Remove the unused variables:         ***/
/***                            DieIDGoldenImage, DieIDInitialImage, ***/
/***                            DieIDFinalImage.                     ***/
/***                            Remove the return (tm_rslt)FAIL in   ***/
/***                            the PreNormRd section.               ***/
/***                            Add the param check for              ***/
/***                            NormRd_st_cycle/MargRd_St_Cycle in   ***/
/***                            the ReadDieId function.              ***/
/***                            Add the TWPDLDevParm function to use ***/
/***                            TWPDL function to send device id     ***/
/***                            parameters and efuse parameters to   ***/
/***                            testware.                            ***/
/***                            Following are the parameters will be ***/
/***                            sent on every execution: DEVDESREV,  ***/
/***                            DEVMEMREPAIR, DEVTESTCODE, DEVSUCCESS,**/
/***                            NFUSE00, GFUSE00, AFUSE00.  If the   ***/
/***                            test pass, the actual programmed     ***/
/***                            DEVDESREV, DEVMEMREPAIR, DEVTESTCODE ***/
/***                            will be sent, else the golden        ***/
/***                            DEVDESREV, DEVMEMREPAIR, DEVTESTCODE ***/
/***                            will be sent to testware instead.    ***/
/***                            Following are the Efuse parameters   ***/
/***                            will be sent when TWDatalog switch is***/
/***                            set to TRUE: EFUSE00, EFUSE00PREXP,  ***/
/***                            EFUSE00PRERD, EFUSE00PSTXP,          ***/
/***                            EFUSE00PSTMG, EFUSE00PSTRD,          ***/
/***                            EFUSE00PSTPG.                        ***/
/***                            Update the softbin numbers.          ***/
/***                            Remove the return (tm_rslt)FAIL in   ***/
/***                            the PostMargRd section.              ***/
/***  hho   1.6     06/10/03    Update the param check section to    ***/
/***                            check for valid input Design Rev:    ***/
/***                            Z,A-O.                               ***/
/***  hho   1.7     06/10/03    Return the DEVDESREV as string       ***/
/***                            character Z,A-O instead of string    ***/
/***                            character 0,1-15.                    ***/
/***  hho   1.8     06/11/03    Use TWPDLDataLogText instead of      ***/
/***                            TWPDLDataLogC035DieID to send        ***/
/***                            DEVDESREV, DEVTESTCODE, DEVSUCCESS,  ***/
/***                            DEVMEMREPAIR.                        ***/
/***  hho   1.9     08/06/03    Change DMOS4SITE to DMOS4_DMOS5SITE  ***/
/***                            to handle the DMOS5 Fabsite and add  ***/
/***                            Fabcode "C".                         ***/
/***                            Remove the unused TIEfuseUpdateSpec  ***/
/***                            function.                            ***/
/***                            Update the PrinttoStr function.      ***/
/***  hho   1.10    11/21/03    Remove inttostr function and use the ***/
/***                            sprintf function instead.            ***/
/***                            Correct the order of memfail and     ***/
/***                            memrepairable fields.                ***/
/***                            Initialize the Efuse array with empty***/
/***                            strings to prevent the junk outputs  ***/
/***                            during simulation.                   ***/
/***  hho   1.11    12/01/03    Update the default Vdd and Vpp levels***/
/***                            to C035EfusePgmSpec_V3p0.            ***/
/***  hho   1.12    03/08/04    Update the VX4 support using etic in ***/
/***                            the stand-alone function.            ***/
/***                            Remove ModNum since divisible by 8 is***/
/***                            no longer needed.                    ***/
/***                            Pattern can be either CPM or DPM.    ***/
/***                            This function is using LVPat version ***/
/***                            support in R11.1.x OS and later.     ***/
/***                            Modify to print out verbose msg to   ***/
/***                            Dataviewer only when Datalog input   ***/
/***                            argument is set to TRUE.             ***/
/***  hho   1.13    03/09/04    In EVe_ResponseDataReceive function  ***/
/***                            call change FirstCycle to            ***/
/***                            (FirstCycle-1) b/c Pattern starts at ***/
/***                            cycle 0 and responselog starts at 1; ***/
/***                            in order to have backward compatible ***/
/***                            w/ the existing test pgm using Cycles***/
/***                            function in the StartCycle input     ***/
/***                            argument.                            ***/
/***  dvo   1.14    03/29/04    Corrections for R6 compiler          ***/
/***  dvo   1.15    04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  hho   1.16    07/26/04    Update strings with EV_NS for R12    ***/
/***                            compatibility.                       ***/
/***  hho   1.17    10/08/04    Add FS_UMCI Fabsite.                 ***/
/***  hho   1.18    10/11/04    Add Fabcode "S" to ParamCheck.       ***/
/***  hho   1.19    11/05/04    Add DesRev string "-" to value 0.    ***/
/***  hho   1.20    08/02/05    Update TWDatalog sections to better  ***/
/***                            the handling techniques of string    ***/
/***                            variables and of testware send to    ***/
/***                            avoid crashes.                       ***/
/***  hho   1.21    09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Remove the include of                ***/
/***                            TWPDLGlobals.hxx & TWPDLexterns.cxx. ***/
/***                            Remove the extern functions and      ***/
/***                            include TIFuseFarmSupport.hxx.       ***/
/***                            Add the include of TWPDLexterns.hxx, ***/
/***                            EVe_UpdateVectors.hxx                ***/
/***                            & EVe_CaptureFails.hxx.              ***/
/***                            Add enVision built-in etic           ***/
/***                            ev_update_vectors to UpdateVector func.*/
/***                            Use the local GetPLID function to get***/
/***                            the PLID data for ev_update_vectors  ***/
/***                            input argument.                      ***/
/***                            Hardcode the start_label with        ***/
/***                            "Start_eFuse". This change requires  ***/
/***                            Efuse pattern used in the            ***/
/***                            ev_update_vectors to have            ***/
/***                            "Start_eFuse" label.                 ***/
/***                            Remove LOAD_REF_VEC variable.        ***/
/***                            Update UpdateVectors func to use     ***/
/***                            ev_update_vector etic.               ***/
/***                            Add capture_all_cycles call for      ***/
/***                            VX4 & EX support in ReadDieID func.  ***/
/***                            Use EVeResponseDataReceive call only ***/
/***                            on VX250 and VX500 testers in        ***/
/***                            ReadDieID func.                      ***/
/***  dvo   1.22    09/27/05    Include TWPDLGlobals.hxx             ***/
/***  dvo   1.23    05/30/06    Update for Linux                     ***/
/***  hho   1.24    06/30/06    Update to support multi-site DieID   ***/
/***                            programming.                         ***/
/***                            Remove the default ResvBit value 0 & ***/
/***                            add Reserved argument to allow users ***/
/***                            define the bit.  If no input, default***/
/***                            Reserved bit to value 0.             ***/
/***                            Add a define simulation variable     ***/
/***                            Define ErrStr variable               ***/
/***                            Update SetReservBit, SetMemRepairable,**/
/***                            SetMemFail and SetDesignRev funcs.   ***/
/***                            Change UpDateVectors to use single   ***/
/***                            site image.                          ***/
/***                            Add initial execution of NRead pattern**/
/***                            Move the DesRev conversion outside of***/
/***                            site loop. The same wafer should have***/
/***                            the same WaferID and Design Rev.     ***/
/***  hho   1.25    11/22/06    Update ReadDieID & UpdateVectors func.**/
/***                            to check for PLID results & use      ***/
/***                            DefRowInThrd value in FuseFarmSupport.**/
/***                            Add the check if ReadDieID or        ***/
/***                            UpdateVectors execution fails, return***/
/***                            tm_rslt FAIL.                        ***/
/***                            Make LocalErrStr a Global variable.  ***/
/***                            Remove initial execution of NReadThrd***/
/***                            Add the initial setup_pattern_execution*/
/***                            for NReadThrd & MReadThrd.           ***/
/***  hho   1.26    02/08/07    Add execute_patterns of Normal &     ***/
/***                            Margin patterns prior to Pre-Normal &***/
/***                            Pre-Margin data capture to make sure ***/
/***                            patterns are loaded into pattern     ***/
/***                            memory.                              ***/
/***                            Add Power supply sets for VDD & VPP  ***/
/***                            at Pre-Normal read .                 ***/
/***                            Add the setup_execute_patterns of    ***/
/***                            Load & Program patterns.             ***/
/***  hho   1.27    02/09/07    Move execute_pattern of Normal Read  ***/
/***                            pattern prior to Pre-Normal &        ***/
/***                            ReadOnly data capture.               ***/
/***  hho   1.28    02/15/07    Add a initial execution of NRead &   ***/
/***                            MRead patterns with 0V to load       ***/
/***                            patterns on hardware.                ***/
/***                            Re-execute NRead & MRead patterns    ***/
/***                            with RunPat function at Normal &     ***/
/***                            margin PS levels before capture data.***/
/***  hho   1.29    03/01/07    Remove LocalErrStr variable.         ***/
/***                            Remove EVe_ResponseDataReceive func. ***/
/***                            call & use capture_all_cycles etic   ***/
/***                            for all tester types.                ***/
/***                            Remove FirstCycle argument from the  ***/
/***                            ReadDieId function.                  ***/
/***                            Use RunPat func. for all execution   ***/
/***                            of Normal & Margin patterns.         ***/
/***                            Update the string handling in        ***/
/***                            PrintToImageStr.  Use concatSprintf  ***/
/***                            instead of "+=".                     ***/
/***                            This version support R14 OS & later. ***/        
/***  hho   1.30    03/02/07    Add getSafeString to concatSprintf & ***/
/***                            use %s instead of %c in              ***/
/***                            PrintToImageStr func.                ***/
/***  hho   1.31    03/16/07    Remove extra RunPat at Pre-NRead     ***/
/***  hho   1.32    03/16/07    Remove extra RunPat at Pre-MarginRead***/
/***  hho   1.33    05/30/07    Remove 0V PS setup for NRead & MRead ***/
/***                            initial pattern executions.          ***/
/***  hho   1.34    05/31/07    Add get_voltage_ps of VDDPin & VPPPin***/
/***                            from level object & re-setup these   ***/
/***                            levels before exit test method.      ***/
/***  hho   1.35    07/31/07    Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            argument. Restore these supply pins  ***/
/***                            to its own initial voltage level.    ***/
/***  hho   1.36    07/31/07    Edit comment.                        ***/
/***  hho   1.37    09/02/08    Use mtp_endian macro to correct the  ***/
/***                            bitfield order differences between   ***/
/***                            Solaris and Linux in the union func. ***/
/***  hho   1.38    09/25/08    To properly handle the single-pin    ***/
/***                            pingroup in R15.2 OS, use NumPins()  ***/
/***                            to determine number of pin(s) & use  ***/
/***                            EVt_next_pin to get 1st pin in a     ***/
/***                            single-pin pingroup for InPin &      ***/
/***                            OutPin arguments.                    ***/
/***********************************************************************/
    
// ****************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// *
// * Module : TIEfuseDevID.cxx
// * Purpose: Microflow method for programming C035 Efuse Device ID register
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX
// *
// * Revision History before release to Fusion stdprogram:
// *
// * SivaP       01/19/02       Created for TI By LTX 
// * HongHo      12/14/02       Major edits to sync up to VLCT Efuse program
// * SivaP       12/20/02       Added Lessons learned from PVD40 and Kelvin
// * HongHo      12/23/02       Added the check for bit_not_correct, updated
// *                            the input argument checks, updated the conditions
// *                            for reprobe/reprog/comp_results.
// * HongHo      12/27/02       Correct the bit_not_correct condition in the  
// *                            CompareImage function & correct the param-check 
// *                            for ProbeX and ProbeY.
// * HongHo      01/03/03       Add FabSite input argument, update the FabCode
// *                            cases as spec by C035 DieID documentation. 
// *                            Add TIEnums.evo link to read the TIFabSite enums.
// * HongHo      01/11/03       Add Technology input argument, add default voltages
// *                            bases on the technology if no input voltage entered.
// *                            Add the param check for Technology.
// *                            Update the bit_not_correct check. 
// * HongHo      01/16/03       Change READ_ST_VEC to NormRd_St_Cycle and add 
// *                            MargRd_St_Cycle.  Change LOAD_ST_VEC to Load_St_Vec.
// *                            Change the equation for tmpint1 in the DumpVectors 
// *                            function to %1024 and -1 cycle.  
// *                            Change the initialization of Ignorefailcnt in the 
// *                            ReadDieId function from FirstVector/8 to 
// *                            (FirstVector-1)/8.
// * HongHo      01/22/03       Change the ReadDieId and UpdateVectors functions to
// *                            have FirstVector divisible by eight.  Change the 
// *                            ignorefailcnt to equal the FirstVector in the 
// *                            UpdateVectors function.  The requirements to use this 
// *                            method is the input arguments for starting the read 
// *                            and load patterns should have the numbers divisible by 8.
// *                            The read patterns use the input start cycles, where the
// *                            load pattern uses the input start vector. Add the ModNum 
// *                            variable for divisible by 8 usage.
// *                            Move the ParamCheck for input arguments into the
// *                            ParamCheck function and call for the ParamCheck within
// *                            the execute function.  Add the param check for the 
// *                            divisible for eight in the starting cycles in the read 
// *                            patterns and vector in the load pattern.
// *                            Add the Notched eFuse C035.1 power supply voltage specs.
// *                            Remove the unused variables.  Remove the DumpVector
// *                            function since it is not used.
// * HongHo     01/23/03        Remove the ParamCheck within the execution function.
// *                            Change the fail of param check to return FALSE.  Test method
// *                            will result to a PARAM_FAIL if the param check failed.
// * HongHo     01/31/03        Reinsert -1 to bring the odd FirstVector to an even number
// *                            and divisible by 8 due to the offset by 1 in the FALOG and
// *                            cycle number. FALOG starts at 0 where cycle number starts
// *                            at 1.
// * HongHo     05/15/03        Add the include of RunTimeData, add a inttostr function.   
// *                            Add the return of Fabcode to GetFabcode function. 
// *                            Add GetLotNumber function to return lot number from
// *                            the read image.
// *                            Add GetWafNum function to return wafer number from
// *                            the read image.
// *                            Add GetYCoord and GetXCoord functions from the read image
// *                            Remove the temporary GetCheckSum function
// *                            Remove the unused variables: DieIDGoldenImage, 
// *                            DieIDInitialImage, DieIDFinalImage.
// *                            Remove the return (tm_rslt)FAIL in the PreNormRd section.
// *                            Add the param check for NormRd_st_cycle/MargRd_St_Cycle 
// *                            in the ReadDieId function.
// *                            Add the TWPDLDevParm function to use TWPDL function to
// *                            send device id parameters and efuse parameters to testware.
// *                            Following are the parameters will be sent on every
// *                            execution: DEVDESREV, DEVMEMREPAIR, DEVTESTCODE, 
// *                            DEVSUCCESS, NFUSE00, GFUSE00, AFUSE00.  If the test pass,
// *                            the actual programmed DEVDESREV, DEVMEMREPAIR, DEVTESTCODE
// *                            will be sent, else the golden DEVDESREV, DEVMEMREPAIR,
// *                            DEVTESTCODE will be sent to testware instead.
// *                            Following are the Efuse parameters will be sent when
// *                            TWDatalog switch is set to TRUE: EFUSE00, EFUSE00PREXP,
// *                            EFUSE00PRERD, EFUSE00PSTXP, EFUSE00PSTMG, EFUSE00PSTRD,
// *                            EFUSE00PSTPG.
// *                            Update the softbin numbers.
// *                            Remove the return (tm_rslt)FAIL in the PostMargRd section.
// * HongHo      06/10/03       Update the param check section to check for valid input 
// *                            Design Rev: Z,A-O.  
// *                            Return the DEVDESREV as string character Z,A-O instead of
// *                            string character 0,1-15.  
// * HongHo      06/11/03       Use TWPDLDataLogText instead of TWPDLDataLogC035DieID to send
// *                            DEVDESREV, DEVTESTCODE, DEVSUCCESS, DEVMEMREPAIR. 
// * HongHo      08/06/03       Change DMOS4SITE to DMOS4_DMOS5SITE  to handle 
// *                            the DMOS5 Fabsite and add Fabcode "C". 
// *                            Remove the unused TIEfuseUpdateSpec function.
// *                            Update the PrinttoStr function.
// * HongHo      11/21/03       Remove inttostr function and use the sprintf function instead.
// *                            Correct the order of memfail and memrepairable fields.
// *                            Initialize the Efuse array with empty strings to prevent the 
// *                            junk outputs during simulation. 
// * HongHo      12/01/03       Update the default Vdd and Vpp levels to C035EfusePgmSpec_V3p0.
// * HongHo      03/08/04       Update the VX4 support using etic in the stand-alone function.
// *                            Pattern can be either CPM or DPM.
// *                            This function is using LVPat version support in R11.1.x OS 
// *                            and higher.
// *                            Modify to print out verbose msg to Dataviewer only when Datalog 
// *                            input argument is set to TRUE.
// * HongHo      03/09/04       In EVe_ResponseDataReceive function call change FirstCycle to 
// *                            (FirstCycle-1) b/c Pattern starts at cycle 0 and responselog 
// *                            starts at 1; in order to have backward compatible w/ the 
// *                            existing test pgm using Cycles function in the StartCycle 
// *                            input argument.  
// * HongHo      10/08/04       Add FS_UMCI Fabsite. 
// * HongHo      10/11/04       Add Fabcode "S" to ParamCheck.
// * HongHo      11/05/04       Add DesRev string "-" to value 0.   
// * HongHo      08/02/05       Update TWDatalog sections to better the handling techniques of 
// *                            string variables and of testware send to avoid crashes.
// * HongHo      09/21/05       This version is supported by R12.2.x OS and later only.         
// *                            Remove the include of TWPDLGlobals.hxx & TWPDLexterns.cxx. 
// *                            Remove the extern functions and include TIFuseFarmSupport.hxx.       
// *                            Add the include of TWPDLexterns.hxx, EVe_UpdateVectors.hxx                
// *                            & EVe_CaptureFails.hxx.              
// *                            Add enVision built-in etic ev_update_vectors to UpdateVector func.
// *                            Use the local GetPLID function to get the PLID data for ev_update_vectors  
// *                            input argument.                      
// *                            Hardcode the start_label with "Start_eFuse". 
// *                            This change requires Efuse pattern used in the ev_update_vectors 
// *                            to have "Start_eFuse" label. 
// *                            Remove LOAD_REF_VEC variable.
// *                            Update UpdateVectors func to use ev_update_vector etic.
// *                            Add capture_all_cycles call for VX4 & EX support in ReadDieID func. 
// *                            Use EVeResponseDataReceive call only on VX250 and VX500 testers
// *                            in ReadDieID func.
// *                            Update to support multi-site DieID programming.                         
// *                            Remove the default ResvBit value 0 & add Reserved argument to  
// *                            allow users define the bit.  If no input, default
// *                            Reserved bit to value 0.             
// *                            Add a define simulation variable     
// *                            Define ErrStr variable               
// *                            Update SetReservBit, SetMemRepairable, SetMemFail & SetDesignRev funcs.   
// *                            Change UpDateVectors to use single site image.                          
// *                            Add initial execution of NRead pattern
// *                            Move the DesRev conversion outside of site loop. 
// *                            The same wafer should have the same WaferID and Design Rev.     
// * HongHo      11/22/06       Update ReadDieID & UpdateVectors func.to check for PLID 
// *                            results & use DefRowInThrd value in FuseFarmSupport.
// *                            Add the check if ReadDieID or UpdateVectors execution fails, 
// *                            return tm_rslt FAIL.                        
// *                            Make LocalErrStr a Global variable. 
// *                            Remove initial execution of NReadThrd
// *                            Add the initial setup_pattern_execution for NReadThrd & MReadThrd.   
// * HongHo      02/08/07       Add execute_patterns of Normal & Margin patterns prior to Pre-Normal &
// *                            Pre-Margin data capture to make sure patterns are loaded into pattern
// *                            memory.
// *                            Add Power supply sets for VDD & VPP before Pre-Normal read .
// *                            Add the setup_execute_patterns of Load & Program patterns.
// * HongHo      02/09/07       Move execute_pattern of Normal Read pattern prior to Pre-Normal &
// *                            ReadOnly data capture.
// * HongHo      02/15/07       Add a initial execution of NRead & MRead patterns with 0V to load
// *                            patterns on hardware.
// *                            Re-execute NRead & MRead patterns with RunPat function at Normal &
// *                            margin PS levels before capture data.
// * HongHo      03/01/07       Remove LocalErrStr variable.
// *                            Remove EVe_ResponseDataReceive func. call & use 
// *                            capture_all_cycles etic for all tester types.
// *                            Remove FirstCycle argument from the ReadDieId function.
// *                            Use RunPat func. for all execution of Normal & Margin patterns.
// *                            Update the string handling in PrintToImageStr.
// *                            Use concatSprintf instead of "+=".
// *                            This version support R14 OS & later.
// * HongHo      03/02/07       Add getSafeString to concatSprintf & use %s instead of %c 
// *                            in PrintToImageStr function.
// * HongHo      03/16/07       Remove extra RunPat at Pre-NRead.
// *                            Remove extra RunPat at Pre-MarginRead.
// * HongHo      05/30/07       Remove 0V PS setup for NRead & MRead initial pattern executions.
// * HongHo      05/31/07       Add get_voltage_ps of VDDPin & VPPPin from level object & 
// *                            re-setup these levels before exit test method.
// * HongHo      07/31/07       Use pin counter loop to store the voltage level & 
// *                            current clamp/range for each supply pin defined in VddPin
// *                            argument. Restore these supply pins to its own initial voltage level.
// *                            This change is needed to handle with case of more than one 
// *                            power supply pin used in VddPin having the different IccMax.
// * HongHo      09/02/08       Use mtp_endian macro to correct the bitfield order differences  
// *                            between Solaris and Linux in the union func.                          
// * HongHo      09/25/08       To properly handle the single-pin pingroup in R15.2 OS, use NumPins()
// *                            to determine number of pin(s) & use EVt_next_pin to get 1st pin in a
// *                            single-pin pingroup for InPin & OutPin arguments.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseDevID.hxx"
#include "TIEfuseDevID.mid"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <etic/EVe_CaptureFails.hxx>
#include <RunTimeData.hxx>
#include <mtplib/mtp_endian.hxx>
#include "TITypes.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include "TIFuseFarmSupport.hxx"
  
#define DEBUG 0
#define EFUSE_DEBUG 0
#define start_label "Start_eFuse"  
#define SIMULATION 0
   
char ErrStr[BIGBUFSIZE] = "";
int32 NumOfDieIDBlown[100];
int32 NumOfDieIDToBlow = 0;
int32 bit_not_correct;


// CLASS DECLARATION ***********************************************************
#undef MAXNUMBITS
#undef MAXWORDS
#define MAXNUMBITS 64 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32 
#define MAXNUMFABS 8  //Change if adding another fab to enum TIFabs;
#define CHECKSUMWIDTH 8  //Number of bits used for checksum


//Change if adding another fab to enum TIFabs;
const char UMCIFABCODE           = 'S';    /* FS_UMCI    UMCi       (300mm)    */
const char UMC12AFABCODE         = 'K';    /* FS_UMC12A  UMCFAB12A  (300mm)    */
const char TSMCFABCODE           = 'G';    /* TSMC       TSMC Fab 6 (200mm)    */
const char KFABFABCODE           = 'D';    /* KFAB       KFAB       (200mm)    */
const char DMOS4_DMOS5_SMICCODE1 = 'C';    /* DM5FAB     DMOS5                 */
const char DMOS4_DMOS5_SMICCODE2 = 'E';    /* DM4FAB     DMOS4                 */
const char DMOS6FABCODE          = '4';    /* DM6FAB     DMOS6      (300mm)    */
const char UMC8DFABCODE          = 'Q';    /* FS_UMC     UMCFAB8D   (200mm)    */


enum TIFabs {
	    UMCISITE        = 0,
	    UMC12ASITE      = 1,
  	    TSMCSITE        = 2,
	    KFABSITE        = 3,
	    DMOS4_DMOS5SITE = 4,
	    SMICSITE        = 5, 
	    DMOS6SITE       = 6,
	    UMC8DSITE       = 7
};



class TIDieIDbyfield {

          /**************************************************
         *      C035 DieID Register Format:  Q63-Q0	        *
         *                                     	            *
         *      Name         	   Q       i   # Values     *
         *      ------------- 	  ----- ----- -- ---------- *
         *      checksum      	  63:56        8 0-255      *
         *      Reserved      	  55           1 0-1        *
         *      Mem_RepairableBit 54           1 0-1        *
         *      Mem_FailBit       53           1 0-1        *
         *      DesignRev         52:49        4 0-15       *
         *      Fab           	  48:46        3 0-7        *
         *      Lot Number    	  45:22       24 0-16777215 *
         *      Wafer Number  	  21:16        6 0-63       *
         *      Y-Coordinate  	  15:8         8 0-255      *
         *      X-Coordinate  	   7:0         8 0-255      *
         ***************************************************/

        // total number of bits here SHOULD be < MAXNUMBITS
	// If you add a field, add the appropriate methods to read and write to those fields
  
	private:
       BITFIELD7(
          unsigned32       checksum          : 8,
          unsigned32       resvbit           : 1,
          unsigned32       memrepairable     : 1,
          unsigned32       memfail           : 1,
          unsigned32       designrev         : 4,
          unsigned32       fabcode           : 3,
          unsigned32       lotnumber1        : 14
       )
       BITFIELD4(
          unsigned32       lotnumber2        : 10,
          unsigned32       wafernumber       : 6,
          unsigned32       ycoord            : 8,
          unsigned32       xcoord            : 8
       )

          unsigned32       lotnumber;
       
	public:

	  //Note These functions don't take up memory in a variable decared as TIDieIDbyfield.
	  //The number of bytes associated with a variable of type TIDieIDbyfield is the 
	  //sum of the field lengths in the private section of this class 
	  //(IE 3+24+6+8+8 = 49 bits = two int32 words.
	  //This is why the enum below works.
 
	  void  SetResvBit(int32 setval) {
          if ((setval == 0) || (setval == 1)) 
             resvbit = setval;
      } 
	  void  SetMemRepairable(int32 setval) {
          if ((setval == 0) || (setval == 1)) 
             memrepairable = setval;
      } 
	  void  SetMemFail(int32 setval) {
          if ((setval == 0) || (setval == 1)) 
             memfail = setval;
      } 
	  void  SetDesignRev(int32 setval) {
          if ((setval > -1) && (setval <= 15)) 
             designrev = setval;
      } 
	  void  SetLotNumber(int32 setval) {
          if (setval>0 && setval<=9999999) {
              lotnumber2 = setval & 0x03ff;
              lotnumber1 = (setval >> 10) & 0x3fff;
          }       
      }
	  void  SetWafNumber(int32 setval) {
          if (setval>0 && setval<=999) 
              wafernumber = setval;
      } 
	  void  SetXcoord(int32 setval) {
          if (setval>0 && setval<256) 
              xcoord = setval;
      }
	  void  SetYcoord(int32 setval) {
          if (setval>0 && setval<256) 
              ycoord = setval;
      }
	  void  SetFabcode(int32 fabtoset) { 
          if (fabtoset <= MAXNUMFABS) 
              fabcode = fabtoset;
      }
	  void  SetFabcode(char codetowrite, int FabSite) { 
          switch (codetowrite) {
              case UMCIFABCODE    : fabcode = UMCISITE;    break;
              case UMC12AFABCODE  : fabcode = UMC12ASITE;  break;
              case TSMCFABCODE    : fabcode = TSMCSITE;    break;
              case KFABFABCODE    : fabcode = KFABSITE;    break;
              case DMOS4_DMOS5_SMICCODE1 : if((FabSite==DM4FAB) || (FabSite==DM5FAB)) 
                                                 fabcode = DMOS4_DMOS5SITE; 
                                           else  fabcode = SMICSITE; 
                                           break;
              case DMOS4_DMOS5_SMICCODE2 : if((FabSite==DM4FAB) || (FabSite==DM5FAB)) 
                                                 fabcode = DMOS4_DMOS5SITE; 
                                           else  fabcode = SMICSITE; 
                                           break;
              case DMOS6FABCODE   : fabcode = DMOS6SITE; break;
              case UMC8DFABCODE   : fabcode = UMC8DSITE; break;
	      } //end switch
	  }
      void AddChecksum (int32 chksum) { checksum = chksum; }
   
      int32 GetResvBit() {return resvbit;}
      int32 GetMemFail() {return memfail;}
      int32 GetMemRepairable() {return memrepairable;}
      char  GetDesRev() {
      	  char devdesrev = (designrev != 0) ? (designrev+64) : 'Z';
      	  return devdesrev;
      }
      char  GetFabcode() {  
          switch (fabcode) {
		      case UMCISITE         : return UMCIFABCODE;    
		      case UMC12ASITE       : return UMC12AFABCODE;    
	 	      case TSMCSITE         : return TSMCFABCODE;   
	 	      case KFABSITE         : return KFABFABCODE;  
		      case DMOS4_DMOS5SITE  : return DMOS4_DMOS5_SMICCODE1;  
		      case SMICSITE         : return DMOS4_DMOS5_SMICCODE2;   
		      case DMOS6SITE        : return DMOS6FABCODE;  
		      case UMC8DSITE        : return UMC8DFABCODE; 
          } //end switch  
          return fabcode;  
	  }
	  unsigned32 GetLotNumber() {
          lotnumber = 0; 
          lotnumber |= lotnumber1; 
          lotnumber = lotnumber << 10; 
          lotnumber |= lotnumber2;
          return lotnumber;  
      }
      int32 GetWafNum() {return wafernumber;}
	  int32 GetYcoord() {return ycoord;}
	  int32 GetXcoord() {return xcoord;}
};
	
    
  
union DieIDImage {

	  //this union Allows access to our DieIDImage either by fields 
	  //(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	  unsigned32 Word[MAXWORDS];
	  TIDieIDbyfield DieID;

      //Methods to get data into and out of a DieIDImage 
	  //in Bulk (using complete words, not by fields)

      //Constructor  - clears itself
	  DieIDImage () {
	      for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	  }

      int32 NumberOfFuse() {
      int32 NumberOfFusesProgramed = 0;
      for (int ii=0;ii<MAXWORDS;ii++) {
          for (int jj= 0; jj < 32; jj++){
              if(Word[ii] >> (31-jj) & 0x00000001 == 1){NumberOfFusesProgramed++;}
          }
      }
      return NumberOfFusesProgramed;
      }

	  void Write(unsigned32 *intarray, unsigned32 numwords) {
	      if (numwords <= MAXWORDS)
	          for (int ii=0;ii<numwords;ii++)
	          Word[ii]=intarray[ii];
	  }

	  void Read(unsigned32 *intarray, unsigned32 numwords) {
	      if (numwords <= MAXWORDS)
	          for (int ii=0;ii<numwords;ii++)
	          intarray[ii]=Word[ii];
	  }

      void Set(unsigned32 intarray) {
          for (int ii=0;ii<MAXWORDS;ii++)
              Word[ii]=intarray;
      }

      void PrintToImageStr(EV_String& str) {
          EV_String buff;
          for (int ii=0;ii<MAXWORDS;ii++) {
	          for (int jj=0;jj<32;jj++) {
                 buff = ((Word[ii] >> (31-jj)) & 0x0000000000000001) ? "H" : "L";
                 str.concatSprintf("%s", buff.getSafeString());
              }   
          }
      }

	  void Print() {
	      for (int ii=0;ii<MAXWORDS;ii++) {
	          for (int jj=0;jj<32;jj++) 
	            fprintf(stdout,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	            fprintf(stdout,"-");
	      }
	      fprintf(stdout,"\n");
	  }

      void PrintToHexStr(char * str) {
          char buff[5];
          sprintf(buff,"%x", Word[0]);
          strcpy(str, buff);
          strcat(str,"-");
          for (int ii=1;ii<MAXWORDS;ii++) {
              sprintf(buff,"%x", Word[ii]);
              strcat(str,buff);
              if(ii< MAXWORDS -1) {strcat(str,"-");}
          }
      }

	  void PrintToStr(char * str) {
	      char buff[4];
	      for (int ii=0;ii<MAXWORDS;ii++) {
	          for (int jj=0;jj<32;jj++) {
		        sprintf(buff,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
		        strcat(str,buff);
	          }
	      }
	  }

      void Flip() {
          int32 other[MAXWORDS];
          int ii=0;
          for (ii=0;ii<MAXWORDS;ii++) {
              other[MAXWORDS-ii-1]=0;
              for (int jj=0;jj<32;jj++)
                other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (31-jj));
          }
          for (ii=0;ii<MAXWORDS;ii++)
              Word[ii]=other[ii];
      }

      int32 CalcChecksum() {
          int32 d[MAXNUMBITS];
          int32 chkbits[MAXNUMBITS];
          int32 mask = 0x00000001;
          for (int jj=0;jj< MAXWORDS ;jj++) {
              for (int ii=0;ii< 32;ii++) {
                int32 tmp = (mask << (ii%32)) & Word[MAXWORDS-1-jj];
                if (tmp) d[(jj*32)+ii] = mask;
                else d[(jj*32)+ii] = 0;
              }
          }

	      chkbits[0] = 0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	      chkbits[1] = 0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
 	      chkbits[2] = 0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	      chkbits[3] = 0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55];
  	      chkbits[4] = 0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55];
  	      chkbits[5] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54];
  	      chkbits[6] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53];
  	      chkbits[7] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52];

          int32 chksum = 0;
          for (int ii=0;ii< CHECKSUMWIDTH ;ii++) 
		      chksum |= (chkbits[ii] & mask) << ii;

	      return (chksum);
	  } //end calcshecksum

};

//-----------------------Local Functions----------------------------------------

boolean Wait(float delay_value) {
   if (delay_value > 1e-6)  // 1uS or less is less than overhead.
   EVt_delay(delay_value, "", __FILE__, __LINE__);

   // dummy read to force a wait for time delay on the TPA server
   //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

   return(TRUE);
}

boolean TIEfuseSetSupply(evc_Pgid Pin, float value) {

   ev_pintype_states_t types_used;

   (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);
   //ev_multi_float progvalue = value;

   if (types_used.Power) {
        voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
   } else {
	  printf("TIEfuseSetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
	  return FALSE;
   }
   return TRUE;

}

boolean RunPat(int Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0) {
   if (!Override_fails) {
      ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS, Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);
   } else {
      execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);
   }
   return(TRUE);
}


void split4vecs(int32 *vec, int32 &tmpint) {
   for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}

void join4vecs(int32 *vec, int32 &tmpint) {
   tmpint = 0;
   for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void split8vecs(int32 *vec, int32 &tmpint) {
   for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void join8vecs(int32 *vec, int32 &tmpint) {
   tmpint = 0;
   for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



void  CompareImages(DieIDImage &Image_golden, DieIDImage &Image, int32 &result) {
   int32 cmp_result[MAXWORDS];
   result = 0;
   bit_not_correct = 0;
   int32 imgword = 0;
	
   for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
       if ((Image_golden.Word[imgword] ^ Image.Word[imgword]) == 0){ cmp_result[imgword] = 0;}
       else {cmp_result[imgword] = 1; }
         
       // Check for the programmed bit "1" when the bit from the golden image is "0"     
       for (int ii= 0; ii < 32; ii++){
           if( ((Image_golden.Word[imgword] >> (31-ii) & 0x00000001)==0) && ((Image.Word[imgword] >> (31-ii) & 0x00000001)==1) )
           { 
               bit_not_correct = 1; 
               if (DEBUG) printf("\n\nThere is bit from the Golden Image is 0, but DieID already has this bit programmed to 1.\n");
               break;
           }  
       } 
       if (bit_not_correct) break;
   }
     
   for (imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}
 

void UpdateWriteImage(DieIDImage &Image_golden, DieIDImage &Image_read, DieIDImage &Image_write) {
  
   int result[32],gold[32],read[32];

   DieIDImage NewImage_to_write; //new Image cleared as declared
     //   Image_golden.Print();
     //   Image_write.Print();
     //   NewImage_to_write.Print();

   for (int32 imgword = 0; imgword < MAXWORDS; imgword++){
       for (int ii= 0; ii < 32; ii++){
           result[ii] = ((Image_golden.Word[imgword]>> (31-ii) & 0x00000001) && !(Image_read.Word[imgword] >> (31-ii) & 0x00000001)? 1:0);
           NewImage_to_write.Word[imgword] |= (result[ii] & 0x00000001) <<(31- ii);

           if (EFUSE_DEBUG) {
              gold[ii] = Image_golden.Word[imgword] >> (31-ii) & 0x00000001;
              read[ii] = Image_read.Word[imgword] >> (31-ii) & 0x000000001;
              printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);
           }
       } 
       Image_write.Word[imgword] = NewImage_to_write.Word[imgword]; // update the new words to write to efuse
   } 
}


boolean  ReadDieId(DieIDImage &Image, int ReadThread, evc_Pgid OutPin, int32 site) {
   //This funcion now calls capture_all_cycles etic, pulls multi-site data from evc_ArrayId passed 
   //back and shoves the results into the new MultiSiteDieIDImage

   //Check Args 
   if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > EVt_NUMBER_OF_PATTERN_STOPS)) 
      return FALSE;
   if ( !(OutPin.Valid())  || !(OutPin.IsPin()) )
      return FALSE;


   EV_Pgid MyOutPin(OutPin);
   ev_ArrayId MyData;
   int32 numexecs = 1;
   ev_multi_int32 nfails = 0;
   EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;

   EV_String PatternName;
   EV_String LabelName(start_label);
   EV_Plid PLID = GetPLID (ReadThread, 0, LabelName, PatternName);

   if (PatternName.isEmpty()) {
      sprintf(ErrStr,"ReadDieId::ERROR - Couldn't find pattern in row %d of thread %d \n"
                     "in the current active pattern sequence.", DefRowInThread, ReadThread);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
   }

   if (!(PLID.Valid())) {
      sprintf(ErrStr,"ReadDieId::ERROR - Couldn't find label %s in the pattern ' %s ',\n"
                     "in row %d of thread %d in the current active pattern sequence.", 
                     EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ReadThread);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
   } 

   int32 startcycle = PLID.Cycles();  
   if (capture_all_cycles(MyOutPin, ReadThread, numexecs, pack, 
                          startcycle, MAXNUMBITS, nfails, &MyData) < 0) {
      EVm_error("ReadDieId:: Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
      return(FAIL);
   }

   Image.Set(0); // Sets all words of Image to zero

   int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
   ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (site) : NULL;
   if (len == 0 || data == NULL) {
      EVm_error("ReadDieId:: Length of returned data OR the returned data is empty.\n", __FILE__, __LINE__);
      return FALSE;
   }

   //Copy the data into Image       
   for (int32 pin = 0 ; pin <  OutPin.NumPins();  pin++) 
      for (int32 Word = 0 ; Word < MAXWORDS ; Word++) 
         Image.Word[(pin*MAXWORDS)+Word] = data[(pin*MAXWORDS)+Word];
      return TRUE;
}


boolean  UpdateVectors(DieIDImage Image, int ThreadToUpdate, evc_Pgid InPin) {

  //Check Args 
  if ((&Image == NULL) || (ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
      return FALSE;
  if ( !(InPin.Valid())  || !(InPin.IsPin()) )
      return FALSE;


  // Use enVision built-in ev_update_vectors for R12.2 OS and later
  // Get needed info about the pattern 
  EV_String PatternName;
  EV_String LabelName(start_label);

  EV_Plid PLID = GetPLID (ThreadToUpdate, DefRowInThread, LabelName, PatternName);

  if (PatternName.isEmpty()) {
      sprintf(ErrStr,"UpdateVectors::ERROR - Couldn't find pattern in row %d of thread %d \n"
                     "in the current active pattern sequence.", DefRowInThread, ThreadToUpdate);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
  }

  if (!(PLID.Valid())) {
      sprintf(ErrStr,"UpdateVectors::ERROR - Couldn't find label %s in the pattern ' %s ',\n"
                     "in row %d of thread %d in the current active pattern sequence.", 
                     EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadToUpdate);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
  } 

  //Copy same data to all sites.
  EV_String StringData;
  Image.PrintToImageStr(StringData);
  int32 BitsUpdated = -1;

  //Call the Etic
  boolean retval = ev_update_vectors(ThreadToUpdate, StringData, PLID, InPin, BitsUpdated);
    if (EVt_CONNECTED_TO_TESTER) {
//      7/13/05 - ev_update_vectors returns incorrect BitsUpdated.  
//                Comment out this condition until the ev_update_vectors is fixed.
      if (retval == FALSE) { 
         sprintf(ErrStr,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
                        "in pattern %s. This should be equal to length of data input %d.\n"
                        "Data input was %s.\n", BitsUpdated, PatternName.getSafeString(), 
                         StringData.length(), StringData.getSafeString()); 
         EVm_error(ErrStr, __FILE__, __LINE__);
         return FALSE;
      }
    }


//  ev_multi_int BitsUpdated = -1;
//  ev_multi_str ms_data;
//  ms_data = StringData;

  //Call the Etic
//  ev_multi_boolean retval = ev_update_vectors(ThreadToUpdate, ms_data, PLID, InPin, BitsUpdated);
//  ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
//  for (int32 site = Iter.Start (); !Iter.Done () ; site = Iter.Next ())  {
//    if (EVt_CONNECTED_TO_TESTER) {
//      7/13/05 - ev_update_vectors returns incorrect BitsUpdated.  
//                Comment out this condition until the ev_update_vectors is fixed.
//      if (BitsUpdated[site] != ms_data[site].length() || (retval[site] == FALSE) ) { 
//      if (retval[site] == FALSE) { 
//         sprintf(ErrStr,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
//                        "in pattern %s. This should be equal to length of data input %d.\n"
//                        "Data input was %s\n", BitsUpdated[site], PatternName.getSafeString(), 
//                         ms_data[site].length(), ms_data[site].getSafeString()); 
//         EVm_error(ErrStr, __FILE__, __LINE__);
//         return FALSE;
//      }
//    }
//  }

  return TRUE;
}
         
    
boolean TWPDLDevParm (DieIDImage &Image_golden, DieIDImage &Image_read, char &DevSuccess, 
                      int AFUSE00, int NFUSE00, int GFUSE00, boolean Datalog,
                      boolean TWDatalog, int EFUSE00, DieIDImage &EFUSE00PREXParray, 
                      DieIDImage &EFUSE00PRERDarray, DieIDImage &EFUSE00PSTXParray, 
                      DieIDImage &EFUSE00PSTRDarray, DieIDImage &EFUSE00PSTMGarray, 
                      ev_SiteNumber &site) {
  

    char  DEVSUCCESS[2]    = "";
    char  DEVDESREV[2]     = "";
    char  DEVMEMREPAIR[20] = "";
    char  DEVTESTCODE[20]  = "";
    
    
    if (DevSuccess == '1') {   
        char  DevDesRev  = Image_read.DieID.GetDesRev();
        sprintf( DEVDESREV, "%c", DevDesRev );
        sprintf( DEVMEMREPAIR, "%d", Image_read.DieID.GetMemRepairable() );
        sprintf( DEVTESTCODE,"%d", Image_read.DieID.GetMemFail() );
    }
    else {
        char  DevDesRev  = Image_golden.DieID.GetDesRev();
        sprintf( DEVDESREV, "%c", DevDesRev);
        sprintf( DEVMEMREPAIR, "%d",Image_golden.DieID.GetMemRepairable());
        sprintf( DEVTESTCODE, "%d", Image_golden.DieID.GetMemFail());
    }
   
    sprintf( DEVSUCCESS, "%c", DevSuccess );
    

    // Convert Efuse Images into string arrays
    char  EFUSE00PREXP[MAXNUMBITS+1] = "";
    char  EFUSE00PRERD[MAXNUMBITS+1] = "";
    char  EFUSE00PSTXP[MAXNUMBITS+1] = "";
    char  EFUSE00PSTMG[MAXNUMBITS+1] = "";
    char  EFUSE00PSTRD[MAXNUMBITS+1] = "";

    EFUSE00PREXParray.PrintToStr(EFUSE00PREXP);   
    EFUSE00PRERDarray.PrintToStr(EFUSE00PRERD);
    EFUSE00PSTXParray.PrintToStr(EFUSE00PSTXP);
    EFUSE00PSTMGarray.PrintToStr(EFUSE00PSTMG);
    EFUSE00PSTRDarray.PrintToStr(EFUSE00PSTRD);


    // Print to Dataviewer
    if (Datalog) {
        printf("\n\n");
        if (TWDatalog) {
            printf("EFUSE00PREXP:    %s\n",EFUSE00PREXP);
            printf("EFUSE00PRERD:    %s\n",EFUSE00PRERD);
            printf("EFUSE00PSTXP:    %s\n",EFUSE00PSTXP); 
            printf("EFUSE00PSTMG:    %s\n",EFUSE00PSTMG);
            printf("EFUSE00PSTRD:    %s\n",EFUSE00PSTRD);
            printf("EFUSE00:         %d\n",EFUSE00);
        }
        printf("AFUSE00:         %d\n",AFUSE00);
        printf("NFUSE00:         %d\n",NFUSE00);
        printf("GFUSE00:         %d\n",GFUSE00);
        printf("DEVDESREV:       %s\n",DEVDESREV);
        printf("DEVTESTCODE:     %s\n",DEVTESTCODE);
        printf("DEVMEMREPAIR:    %s\n",DEVMEMREPAIR);
        printf("DEVSUCCESS:      %s\n",DEVSUCCESS);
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
        
         if (TWDatalog) { 
           r[N++] = LogData(TWPDLData, "EFUSE00PREXP", EFUSE00PREXP, TWMinimumData, Units, site);
           r[N++] = LogData(TWPDLData, "EFUSE00PRERD", EFUSE00PRERD, TWMinimumData, Units, site);
           r[N++] = LogData(TWPDLData, "EFUSE00PSTXP", EFUSE00PSTXP, TWMinimumData, Units, site);
           r[N++] = LogData(TWPDLData, "EFUSE00PSTMG", EFUSE00PSTMG, TWMinimumData, Units, site);
           r[N++] = LogData(TWPDLData, "EFUSE00PSTRD", EFUSE00PSTRD, TWMinimumData, Units, site);
           r[N++] = LogData(TWPDLData, "EFUSE00",      EFUSE00     , TWMinimumData, Units, site);
         }
         r[N++] = LogData(TWPDLData, "AFUSE00",      AFUSE00     , TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "NFUSE00",      NFUSE00     , TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "GFUSE00",      GFUSE00     , TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "DEVDESREV",    (const char *)DEVDESREV   , TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "DEVTESTCODE",  (const char *)DEVTESTCODE , TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "DEVMEMREPAIR", (const char *)DEVMEMREPAIR, TWMinimumData, Units, site);
         r[N++] = LogData(TWPDLData, "DEVSUCCESS",   (const char *)DEVSUCCESS  , TWMinimumData, Units, site);

       } // end if
    } // end if 

    return TRUE;
 
}  // end TWPDLDevParm    
         
   
//-------------------End Local Functions----------------------------------------
//------------------------------------------------------------------------------
ev_multi_int32 TIEfuseDevID::Execute( void ){
   if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEfuseDevID")) 
      return(PARAM_FAIL);

   ev_multi_int32 MF_result = (ev_multi_int32)FAIL;
   int32 comp_result = 0; // 0 when results match
   int32 *error_flag = NULL;
   float ProgramVpp;
   float ProgVpp0, ProgVpp1;
   ev_ArrayFloat* ProgVppData = ProgVpp.GetFloatArray();
   int32 iteration = 0;
   int32 NumAttmpt = (int32)NumAttempt.GetDisplayValue(0,1);
   boolean result = TRUE;
           
         
   DieIDImage ZeroImage, ImageToWrite, ImageToWrite_golden, ImageFromRead, 
              EFUSE00PREXParray, EFUSE00PRERDarray, EFUSE00PSTXParray, 
              EFUSE00PSTRDarray, EFUSE00PSTMGarray;
   DieIDImage EFUSE00PSTPGarray[15];
   
               
   if ( EVt_PARAM_CHECK_ON ) {

    //----- Check that A pattern sequence is specified 
      if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Pattern Seq. entry object is not specified. \n"
                        "\tYou need to put the Pattern Sequence in the entry object.\n");
        EVm_error(ErrStr, __FILE__, __LINE__);
        return((tm_rslt)PARAM_FAIL);  
      }
      //----- Check pattern indexes:
      if ((EVm_invalid_pattern_index(NReadThrd, TRUE, __FILE__, __LINE__))
         || (EVm_invalid_pattern_index(LoadThrd, TRUE, __FILE__, __LINE__))
         || (EVm_invalid_pattern_index(MReadThrd, TRUE, __FILE__, __LINE__))
         || (EVm_invalid_pattern_index(ProgThrd, TRUE, __FILE__, __LINE__))) 
        return((tm_rslt)PARAM_FAIL);  
  
   }   


//Need to run all the patterns once to guarantee they are loaded into the hardware.
   if (NReadThrd != TR_NO_INT) {
        result = RunPat(NReadThrd, TRUE);
        if (!result) {
           EVm_error("TIEfuseDevID::ERROR while running the Efuse Normal Read Pattern\n", __FILE__, __LINE__);
           return (tm_rslt)FAIL;
        }
   }
   if (MReadThrd != TR_NO_INT) {
        result = RunPat(MReadThrd, TRUE);
        if (!result) {
           EVm_error("TIEfuseDevID::ERROR while running the Efuse Margin Read Pattern\n", __FILE__, __LINE__);
           return (tm_rslt)FAIL;
        }
   }
   if ( !(InPin.Valid())  || (InPin.NumPins() != 1) ) {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                        "Please supply only one pin for InPin. \n");
        EVm_error(ErrStr, __FILE__, __LINE__);
        return (tm_rslt)FAIL;
   }
   if ( !(OutPin.Valid())  || (OutPin.NumPins() != 1) ) {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                        "Please supply only one pin for OutPin. \n");
        EVm_error(ErrStr, __FILE__, __LINE__);
        return (tm_rslt)FAIL;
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

   for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
     ev_multi_float initial_supply_value;
     Pin = VddPin.GetPgid(pin_counter);
     get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
     present_vdd_value[pin_counter] = initial_supply_value;
   }

   for (int pin_counter = 0; pin_counter < VppPin.NumPins(); pin_counter++) {
     ev_multi_float initial_supply_value;
     Pin = VppPin.GetPgid(pin_counter);
     get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
     present_vpp_value[pin_counter] = initial_supply_value;
   }

   

//Check for input voltage levels. If there is no input voltage levels, use the following defaults:
   if (NReadV==TR_NO_FLOAT) { 
	  if ((Technology == 0) || (Technology == 1)) NReadV = 2;     // C035.1 and C035.1Notch
      else NReadV = 1.8;                                          // C035.A
   }         
   if (MReadV==TR_NO_FLOAT) { 
	  if ((Technology == 0) || (Technology == 1)) MReadV = 1.2;   // C035.1 and C035.1Notch
      else MReadV = 1.0;                                          // C035.A
   }
   if (LoadVdd==TR_NO_FLOAT) { 
	  if ((Technology == 0) || (Technology == 1)) LoadVdd = 1.5;  // C035.1 and C035.1Notch
      else LoadVdd = 1.2;                                         // C035.A
   }
   if (LoadVpp==TR_NO_FLOAT) { 
	  if ((Technology == 0) || (Technology == 1)) LoadVpp = 1.5;  // C035.1 and C035.1Notch
      else LoadVpp = 1.2;                                         // C035.A
   }   
   if (ProgVdd==TR_NO_FLOAT) { 
	  if ((Technology == 0) || (Technology == 1)) ProgVdd = 2.5;  // C035.1 and C035.1Notch
      else ProgVdd = 2.0;                                         // C035.A
   }
   if (ProgVpp.GetNumPoints()== 0) { 
	  if (Technology == 0) {         // C035.1
               ProgVpp0 = 2.9;         
               ProgVpp1 = 3.1; 
      } 
	  else if (Technology == 1) {    // C035.1Notch
               ProgVpp0 = 3.2;         
               ProgVpp1 = 3.2; 
      }
      else {                         // C035.1Notch and C035.A
               ProgVpp0 = 3.1;                    
               ProgVpp1 = 3.1;  
      }
      ProgramVpp = ProgVpp0;                        
   }              
   else ProgramVpp = ProgVppData[0]; 
   
    

   char FabCode[2]="Z";
   char LotNum[8]="0";
   char Wafer[3]="0";
   char buf[BUFSIZE] = "";
   
   strcpy(buf, WaferId.getSafeString()); 

   if (strstr(buf,"-")) {
      strcpy(FabCode,strtok(buf,"-")); //Get pointers
      strcpy(LotNum , strtok(NULL,"-"));
      strcpy(Wafer , strtok(NULL,"-"));
      if (DEBUG) cout << "\nFabcode =" << EV_NS(FabCode) << "\nLotNum = " << EV_NS(LotNum) << "\nWaferNum = " << EV_NS(Wafer) << endl;
   } 
   else {
      EVm_error("\nTIEfuseDevID::ERROR - Didn't get a valid Wafer Scribe ID\n", __FILE__, __LINE__);
      return (tm_rslt) PARAM_FAIL;
   }

   int32 DesRevValue = (strcmp(DesRev,"Z") || strcmp(DesRev,"-")) ? (strtol(DesRev,NULL,36) - 10 + 1) : 0;


   ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
   ev_SiteIterator Iter (EnabledSites);
   ev_SiteNumber   site;
   evc_Pgid Serial_InPin = EVt_next_pin(InPin, 0);
   evc_Pgid Serial_OutPin = EVt_next_pin(OutPin, 0);

   for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    set_active_sites(site, __FILE__, __LINE__, "Imeas_reset");

    //This section builds the data passed to the method (presumably from prober) 
    //into ImageToWrite.  This image represents what we *want* to blow in the DieID 
    //register. We are writing by fields here (see the DieIDImage union declaration).

    //Send reserved bit 
    if (Reserved[site] != TR_NO_INT) {
       ImageToWrite.DieID.SetResvBit(Reserved[site]);
    }
    else { ImageToWrite.DieID.SetResvBit(0);}

    /* Get the Bitmap ID from the Bitmap Container, and use it to index the right solutions */
    //Send Memory repairable 
    ImageToWrite.DieID.SetMemRepairable(MemRepairBit[site]);
    //Send Memory not_repairable 
    ImageToWrite.DieID.SetMemFail(MemFailBit[site]);  

    //Send Design Rev 
    ImageToWrite.DieID.SetDesignRev(DesRevValue);

    //Send first character of fabcode string 
    ImageToWrite.DieID.SetFabcode(FabCode[0], FabSite);

    //Send lot number 
    ImageToWrite.DieID.SetLotNumber(atoi(LotNum));

    //Send wafer number 
    ImageToWrite.DieID.SetWafNumber(atoi(Wafer));

    //Send Ycoordinate 
    ImageToWrite.DieID.SetYcoord(ProbeY[site]);

    //Send xcoordinate  
    ImageToWrite.DieID.SetXcoord(ProbeX[site]);

    //Calculate and set the Checksum
    int32 CheckSum = ImageToWrite.CalcChecksum();
    ImageToWrite.DieID.AddChecksum(CheckSum);


    // CREATE AN IMAGE WITH ALL ZEROES 
    int imgword;
    for (imgword = 0; imgword < MAXWORDS; imgword++){
             ZeroImage.Word[imgword] = 0;
    }
   
    // Initialize efuse arrays
    EFUSE00PREXParray    = ZeroImage;
    EFUSE00PRERDarray    = ZeroImage;
    EFUSE00PSTXParray    = ZeroImage;
    EFUSE00PSTRDarray    = ZeroImage;
    EFUSE00PSTMGarray    = ZeroImage;
    EFUSE00PSTPGarray[0] = ZeroImage;

    char  DevSuccess     = '0';   
    int32 EFUSE00PRENR   = 0;
    int32 EFUSE00PREMR   = 0;
    int32 EFUSE00PSTNR   = 0;
    int32 EFUSE00PSTMR   = 0;
          EFUSE00[site]  = 0;

    if (Datalog) printf("\n\n............. TIEfuseDevID :: STARTING NEW DIEID for Site %d ....................\n", site);

    // Assigned image from input parameters to Golden image 
    for (imgword = 0; imgword < MAXWORDS; imgword++) {
      ImageToWrite_golden.Word[imgword] = ImageToWrite.Word[imgword];
    }
    
    if (!TIEfuseSetSupply(VddPin, NReadV)) return (tm_rslt)FAIL;
    if (!TIEfuseSetSupply(VppPin, NReadV)) return (tm_rslt)FAIL;
    Wait(PSDelay);   
   
    // ReadOnly Argument = TRUE
    if (ReadOnly) {
     if (!ReadDieId(ImageFromRead, NReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 
     if (Datalog) {
       printf("\n****************************** Golden Image calculated from solution ***************\n");
       ImageToWrite_golden.Print();
       printf("\n*************************************** Image Read From Fuses **********************\n");
       ImageFromRead.Print();
     }
     MF_result[site] = PASS;
    }
    else { // ReadOnly Argument = FALSE
     // COMPARE GOLDEN IMAGE TO ZERO IMAGE
     CompareImages(ImageToWrite_golden, ZeroImage, comp_result);
     if (!comp_result) {
        if (Datalog) {  
            printf("\nWARNING: DieID contains no information to program !!!! \n\n" );
            printf("ImageToWrite:\n");ImageToWrite_golden.Print();
        }
        MF_result[site] = FAIL;
        continue; 
     }  


     // PRE NORMAL READ & COMPARE TO GOLDEN IMAGE
     if (!ReadDieId(ImageFromRead, NReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 
     CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

     NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
     NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
     EFUSE00PREXParray = ImageToWrite_golden;
     EFUSE00PRERDarray = ImageFromRead;
      
     if (comp_result) {
        if (Datalog) {  
            printf("\n\n*********** FAIL: DieID failed Pre Normal Read !!!*********** \n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
        }
        EFUSE00PRENR = 20;
     }  
     else {
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID passed Pre Normal Read !!!*********** \n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
        }
     }

     
     // PRE MARGIN READ & COMPARE TO GOLDEN IMAGE
     if (!TIEfuseSetSupply(VddPin, MReadV)) return (tm_rslt)FAIL;
     if (!TIEfuseSetSupply(VppPin, MReadV)) return (tm_rslt)FAIL;
     Wait(PSDelay);   

     if (!ReadDieId(ImageFromRead, MReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 
     CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

     NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
     NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
  
     if ((!comp_result) && (EFUSE00PRENR == 0)) {  
        DevSuccess = '1';
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID Passed Pre Margin Read !!! **********\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print(); 
            printf("\n\n********************** PASS DieID PRE-READ !!! **********************\n" );
        }
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration,  
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00, 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);  
        MF_result[site] = PASS;
        continue;
     }        
     if ((ReProbe == TRUE) && (ReProg == FALSE) && (!comp_result) && (EFUSE00PRENR == 20)) {  
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID Passed Pre Margin Read !!! **********\n" );
            printf("********************* REPROBE only ! ************************\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print(); 
        }
        EFUSE00 = 20; 
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00, 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
        if (Datalog) printf("\n\n********************** FAIL DieID PRE-READ !!! **********************\n" );
        MF_result[site] = FAIL;
        continue;
     } 
     if ((ReProbe == TRUE) && (ReProg == FALSE) && (comp_result))  {
        if (Datalog) {  
            printf("\n\n******************* FAIL: DieID failed Pre Margin Read !!! ******************\n" );
            printf("************ Some bits have already been programmed on this Die. ************\n" );
            printf("****** AND Comparison between Golden & Normal Read images do not match. *****\n" );
            printf("******************************* REPROBE only ! ******************************\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
            printf("\n\n********** FAIL DieID PRE NORMAL or MARGIN READ !!! ********** \n" );
        }
        EFUSE00PREMR = 21;
        if ((EFUSE00PRENR ==  0) && (EFUSE00PREMR == 21)) {EFUSE00 = 21;} 
        if ((EFUSE00PRENR == 20) && (EFUSE00PREMR == 21)) {EFUSE00 = 22;}       
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00, 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
        MF_result[site] = FAIL;
        break;
     }                  
     else {       
        if (bit_not_correct) {  // Check for the programmed bit "1" when the bit from the golden image is "0"
            if (Datalog) {  
                printf("\n\n*********** FAIL: DieID failed Pre Margin Read !!! ********** \n" );
	            printf("One or more bit(s) need to be a zero, but bit(s) already blown.\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
                printf("\n\n********** FAIL DieID PRE NORMAL or MARGIN READ !!! ********* \n" );
            }
       	    EFUSE00PREMR = 21;
            if ((EFUSE00PRENR ==  0) && (EFUSE00PREMR == 21)) {EFUSE00 = 21;} 
            if ((EFUSE00PRENR == 20) && (EFUSE00PREMR == 21)) {EFUSE00 = 22;} 
            TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00, 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
            MF_result[site] = FAIL;
            break;
        }
       
        if (Datalog) {  
            printf("\n\n********* FAIL: DieID PRE NORMAL or MARGIN READ !!! *********\n" );
            printf(".....................  Programming DieID .................... \n\n" );
            printf("Die ID Image to program:\n");ImageToWrite_golden.Print();
            printf("Margin Read from DieID before Programming:\n");ImageFromRead.Print();
        }
        
        iteration = 1;
        while (iteration <= NumAttmpt) {

            UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);

            if (!UpdateVectors(ImageToWrite, LoadThrd, Serial_InPin)) return (tm_rslt)FAIL;
            // Getting number of Fuses Blown 
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();

            if (Datalog) {
                printf("\n********************** # of Efuse Try: %d  *************************\n",iteration);
                if (DEBUG) printf("ProgVdd is : %fV\n",ProgVdd);
                if (DEBUG) printf("ProgVpp is : %fV\n",ProgramVpp);
                printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
                printf("ImageToWrite:\n");ImageToWrite.Print();
                printf("%d of %d Fuses are programmed!!\n", NumOfDieIDBlown[iteration], NumOfDieIDToBlow);
            } 

            // Set VDD and VPP for Loading
            if (!TIEfuseSetSupply(VddPin, LoadVdd)) return (tm_rslt)FAIL;
            if (!TIEfuseSetSupply(VppPin, LoadVpp)) return (tm_rslt)FAIL;
            Wait(PSDelay);  

            result = RunPat(LoadThrd, TRUE);
            if (!result) {
                EVm_error("TIEfuseDevID::ERROR while running the Efuse Load Pattern\n", __FILE__, __LINE__);
                MF_result[site] = FAIL;
                break;
            }

                
            if (!(LoadVdd==ProgVdd && LoadVpp == ProgramVpp)) {
                //Before ProgramEfuse cell, need to set the VPP to program voltage
                if (!TIEfuseSetSupply(VddPin, ProgVdd)) return (tm_rslt)FAIL;
                if (!TIEfuseSetSupply(VppPin, ProgramVpp)) return (tm_rslt)FAIL;
                Wait(PSDelay);   
            }
	        result = RunPat(ProgThrd, TRUE);
            if (!result) {
	            EVm_error("TIEfuseDevID::ERROR while running the Efuse Prog. Pattern\n", __FILE__, __LINE__);
	            MF_result[site] = FAIL;
                break;
	        }
            

            //Before Read the DieID, need to set the VDD and VPP to Margin Read Voltage
            if (!TIEfuseSetSupply(VddPin, MReadV)) return (tm_rslt)FAIL;
	        if (!TIEfuseSetSupply(VppPin, MReadV)) return (tm_rslt)FAIL;
            Wait(PSDelay);   

            if (!ReadDieId(ImageFromRead, MReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 
            CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

            NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
            EFUSE00PSTXParray = ImageToWrite_golden;
            EFUSE00PSTPGarray[iteration-1] = ImageFromRead; 
      
            if (TWDatalog) {
                char  EFUSE00PSTPG[15][MAXNUMBITS];
                char  EFUSE00PSTPGChain[MAXNUMBITS] = "";

                EFUSE00PSTPGarray[iteration-1].PrintToStr(EFUSE00PSTPG[iteration-1]);

                int len = strlen(EFUSE00PSTPG[iteration-1]);
                int j=0;
                for ( int i = len-MAXNUMBITS; j<MAXNUMBITS; i++) {
                          EFUSE00PSTPGChain[j++]= *(EFUSE00PSTPG[iteration-1]+i);
                }
                EFUSE00PSTPGChain[j] = '\0';
    
                char PSTPGVar[20] = ""; 
	            if (iteration < 10) sprintf(PSTPGVar,"EFUSE00PSTPG0%d", iteration); 
                else sprintf(PSTPGVar,"EFUSE00PSTPG%d", iteration);

                if (Datalog) printf("%s: %s\n", PSTPGVar, EFUSE00PSTPGChain); 
                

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
        
                      r[N++] = LogData(TWPDLData, PSTPGVar, EFUSE00PSTPGChain, TWMinimumData, Units, site);

                   } // end if
                } // end if 
            }  // end if (TWDatalog)

            if (bit_not_correct) {
                if (Datalog) {
                    printf("\n*******************************************************************");
                    printf("\nFAIL:  Couldn't update the write image.  Probably caused\n"
                           "         by a bit that needs to be a zero, but is already blown.\n"
                           "******************* Exit Programming loop !!! *********************\n");
                    printf("\nImageFromGolden:\n");ImageToWrite_golden.Print();
                    printf("ImageFromRead:\n");ImageFromRead.Print();
                }
                EFUSE00 = 34;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00, EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                MF_result[site] = FAIL;
                break;
            }

            if (comp_result == 0) { 
                if (Datalog) {        
	                printf("\n\n******* PASS: All eFuse bits are successfully programmed. *********\n");
                    printf("******************* Exit Programming loop !!! *********************\n");
                }
                MF_result[site] = PASS;
                break; 
            }
   
            if ((iteration == (NumAttempt.GetDisplayValue(0,1) + NumAttempt.GetDisplayValue(1,1))) && (comp_result)) {
                if(Datalog) {            
                    printf("\n\n*********** FAIL: Programming Efuse DieID FAILED !!! **************\n\n");
                    printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                    printf("ImageFromRead:\n");ImageFromRead.Print();
                }
                EFUSE00 = 34;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00, EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                MF_result[site] = FAIL;
                break;
            }      
            
            if (iteration == NumAttempt.GetDisplayValue(0,1)) {
                NumAttmpt = (int32)(NumAttempt.GetDisplayValue(0,1) + NumAttempt.GetDisplayValue(1,1));
                if  (ProgVpp.GetNumPoints()== 0)  ProgramVpp = ProgVpp1;
                else ProgramVpp = ProgVppData[1];
            }

            iteration++;          

        } // end while loop
 
 
    
        // POST MARGIN READ & COMPARE TO GOLDEN IMAGE
	    if (!TIEfuseSetSupply(VddPin, MReadV)) return (tm_rslt)FAIL;
	    if (!TIEfuseSetSupply(VppPin, MReadV)) return (tm_rslt)FAIL;
	    Wait(PSDelay);   

	    if (!ReadDieId(ImageFromRead, MReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 

if (SIMULATION) {
     if (site==1) {ImageToWrite_golden.Set(15); ImageFromRead.Set(15);} 
     else {ImageToWrite_golden.Set(3751); ImageFromRead.Set(3741);}
}   
	    CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

        NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
        NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
        EFUSE00PSTMGarray = ImageFromRead;

	    if (comp_result) {
            if (Datalog) {
                printf("\n\n*********** FAIL: Failed Post Margin Read !!! **************\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
            }
	        EFUSE00PSTMR = 31;
	    } else {
            if (Datalog) {
                printf("\n\n*********** PASS: DieID passed Post Margin Read !!!*********** \n\n" );
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
            }
        }



	    // POST NORMAL READ  & COMPARE TO GOLDEN IMAGE
        if(!TIEfuseSetSupply(VddPin, NReadV)) return (tm_rslt)FAIL;
        if(!TIEfuseSetSupply(VppPin, NReadV)) return (tm_rslt)FAIL;
	    Wait(PSDelay);   

        if (!ReadDieId(ImageFromRead, NReadThrd, Serial_OutPin, site)) return (tm_rslt)FAIL; 

if (SIMULATION) {
     if (site==1) {ImageToWrite_golden.Set(15); ImageFromRead.Set(15);} 
     else {ImageToWrite_golden.Set(3751); ImageFromRead.Set(3741);}
}   
        CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

        NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
        NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
        EFUSE00PSTRDarray = ImageFromRead;

        if (comp_result) {
            EFUSE00PSTNR = 30; 
            if (Datalog) {       
                printf("\n\n*********** FAIL: Failed Post Normal Read !!! **************\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
            }
            if ((EFUSE00PSTNR == 30) && (EFUSE00PSTMR ==  0)) {EFUSE00 = 30;} 
            if ((EFUSE00PSTNR == 30) && (EFUSE00PSTMR == 31)) {EFUSE00 = 32;} 
            TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                         NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                         TWDatalog, EFUSE00, EFUSE00PREXParray, EFUSE00PRERDarray, 
                         EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
            MF_result[site] = FAIL;
        } // end if comp_result > 0
        if (!comp_result) {
            if (Datalog) {       
                printf("\n\n*********** PASS: Passed Post Normal Read !!! ****************\n\n");
                printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
            }
            if ((EFUSE00PSTNR ==  0) && (EFUSE00PSTMR == 31)) {
                EFUSE00 = 31;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                         NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                         TWDatalog, EFUSE00, EFUSE00PREXParray, EFUSE00PRERDarray, 
                         EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                if (Datalog) printf("\n\n********************** FAIL DieID POST-READ !!! **********************\n\n" );
                MF_result[site] = FAIL;
            } else {
                DevSuccess = '1';
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00, EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                if (Datalog) {
                  printf("\n\n********************** PASS DieID POST-READ !!! **********************\n\n" );
                  printf("***** PASS: Site %d - Efuse DieID is successfully programmed at %d iterations !!! ***** \n\n", site, iteration);
                }
                MF_result[site] = PASS;
            }    
        } // end if comp_result = 0  
     } // end ((ReProbe == TRUE) && (ReProg == FALSE) && (comp_result))
    } // end ReadOnly = FALSE         
   } // end site loop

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
           
   //----- Successful completion:
   set_active_sites(EnabledSites, __FILE__, __LINE__, "Imeas_reset");
   EVm_MF_conclusion();
   return(MF_result);
     
} // TIEfuseDevID::Execute */

//------------------------------------------------------------------------------
void TIEfuseDevID::StartUp( void )
{ } // TIEfuseDevID::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseDevID::ParamCheck( void )  {

 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber   site;

 for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
 
//8 bits allowed for xcoord
   if ((ProbeX[site] < 0) || (ProbeX[site] > 255))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Site %d: Received invalid X-Coordinate. \n"
                       "Please pass a ProbeX number from 0 to 255.\n", site);
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }
//8 bits allowed for ycoord
   if ((ProbeY[site] < 0) || (ProbeY[site] > 255))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Site %d: Received invalid Y-Coordinate. \n"
                       "Please pass a ProbeY number from 0 to 255.\n", site);
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }
//Check for valid MemFailBit 53 
   if ((MemFailBit[site] < 0) || (MemFailBit[site] > 1))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid MemFailBit. \n"
                       "Please pass a MemFailBit number from 0 or 1.\n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }
//Check for valid MemRepairBit 54
   if ((MemRepairBit[site] < 0) || (MemRepairBit[site] > 1))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid MemRepairBit. \n"
                       "Please pass a MemRepairBit number from 0 or 1.\n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }
//Check for valid Reserved Bit
   if (Reserved[site] != TR_NO_INT) {
     if ((Reserved[site] < 0) || (Reserved[site] > 1)) {
        sprintf(ErrStr, "\nTIEfuseDevID::ERROR - Site %d: Received invalid Reserved Bit. \n"
                        "Please enter a valid Reserved number 0 or 1.\n", site);
        EVm_error(ErrStr, __FILE__, __LINE__);
        return (FALSE);     
     }
   }

 } // end site loop

//if WaferID field is empty 
   if ((WaferId == NULL) || !(strcmp(WaferId,"")))
   {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid WaferID string\n");
        EVm_error(ErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }
//if Lot is not from DMOS5, KFAB, or DMOS4, etc 
   if (!((WaferId[0]=='S') || (WaferId[0]=='K') 
      || (WaferId[0]=='G') || (WaferId[0]=='D') 
      || (WaferId[0]=='C') || (WaferId[0]=='E') 
      || (WaferId[0]=='4') || (WaferId[0]=='Q') ))
   {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid fabcode. \n"
                  "Please pass a valid one character Fabcode: \n"
                  " \t\t  S=FS_UMCI \n"
                  " \t\t  K=UMC12A  \n"
                  " \t\t  G=TSMC    \n"
                  " \t\t  D=KFAB    \n"
                  " \t\t  C=DMOS4/DMOS5/SMIC  \n"
                  " \t\t  E=DMOS4/DMOS5/SMIC  \n"
                  " \t\t  4=DMOS6   \n"
                  " \t\t  Q=UMC8D   \n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }

//Check for valid Design Revision
   if ( (DesRev == NULL) || !(strcmp(DesRev,""))
         || !( (DesRev[0] =='Z') || (DesRev[0] =='A') 
         || (DesRev[0] =='B') || (DesRev[0] =='C') 
         || (DesRev[0] =='D') || (DesRev[0] =='E') 
         || (DesRev[0] =='F') || (DesRev[0] =='G') 
         || (DesRev[0] =='H') || (DesRev[0] =='I')
         || (DesRev[0] =='J') || (DesRev[0] =='K') 
         || (DesRev[0] =='L') || (DesRev[0] =='M') 
         || (DesRev[0] =='N') || (DesRev[0] =='O') 
         || (DesRev[0] =='-')) )
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid DesRev. \n"
                       "Please pass a valid DesRev: Z,A-O or TIDesignRev. \n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }

//Check for Technology aurgument if no power supply levels are entered.   
   if ( ( (NReadV==TR_NO_FLOAT) || (MReadV==TR_NO_FLOAT) 
       || (LoadVdd==TR_NO_FLOAT) || (LoadVpp==TR_NO_FLOAT) 
       || (ProgVdd==TR_NO_FLOAT) || (ProgVpp.GetNumPoints()== 0) )
       && ( Technology == TR_NO_INT ) )
   {
	   EVm_error("TIEfuseDevID::ERROR - Need to define Technology.", __FILE__, __LINE__);
       return (FALSE);     
   }    
//if FabSite field is empty 
   if (FabSite == TR_NO_INT)
   {
	   EVm_error("TIEfuseDevID::ERROR - Received invalid FabSite", __FILE__, __LINE__);
       return (FALSE);     
   }

//Check that we have one and only one inpin, and one and and only one outpin.
   if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1) || (VddPin.NumPins() < 1) || (VppPin.NumPins() < 1))
   {
       EVm_error("TIEfuseDevID::ERROR - Need to specify a pin for InPin/OutPin/VddPin/VppPin\n", __FILE__, __LINE__);
       return (FALSE);     
   }   
   if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                       "Please supply only one pin for InPin and only one pin for OutPin. \n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }
//Check for empty NumAttempt argument
   if (NumAttempt.GetNumPoints()== 0)
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid NumAttempt argument. \n"
                       "Please pass an array of NumAttempt. \n");
       EVm_error(ErrStr, __FILE__, __LINE__);
       return (FALSE);     
   }

   return(TRUE);  // default return
} // TIEfuseDevID::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseDevID::Reset( void )
{ } // TIEfuseDevID::Reset */

//------------------------------------------------------------------------------
const char* TIEfuseDevID::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseDevID::CompileDate */






