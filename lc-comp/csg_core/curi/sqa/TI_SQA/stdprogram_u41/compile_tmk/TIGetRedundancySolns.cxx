 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetRedundancySolns.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 11/02/07 15:50:23
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetRedundancySolns.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetRedundancySolns.cxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho  1.1     11/02/07    First release of TIGetRedundancySolns ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetRedundancySolns.cxx
//  Purpose: Get redundancy solutions from Redundancy Container
//
//  Developed by kkim  in  08/19/07
//******************************************************************************


// IMPORT LIBRARIES ************************************************************

#include "TIGetRedundancySolns.hxx"
#include "TIGetRedundancySolns.mid"
#include <tm_globals.hxx>
#include <MFMid.hxx>
#include "TIRedundancySupport.hxx"

#include <evxa/ProgramControl.hxx>
#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <VirtArray.hxx>
#include <ev_ns.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>


extern evS_RedundancyContainer RedundancyInfo;

//------------------------------------------------------------------------------
boolean TIGetRedundancySolns::Execute( void )
{

    
 if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIGetRedundancySolns"))
    return((tm_rslt)PARAM_FAIL);
   
     
    if (EVt_PARAM_CHECK_ON) {
       if (Memory_BitMap == NULL) {
          EVm_error("Memory_Bitmap is not specified in microflow.", __FILE__, __LINE__);
          return ((tm_rslt)PARAM_FAIL);
       }
    }
    
    int32 BId;                                                
    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Memory_BitMap;   
    BId = BMC -> MemoryId ();   
    evS_VMRedContArray &RDC = RedundancyInfo[BId];
    ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites());
    
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    
        int32 NumSoln = 0;
        int32 solnvalue;
        int32 soln;
        int32 soln_type;
	
        EV_RedunSolType solntype; 
        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];   
		  
        NumSoln = SiteRedunInfo.Largest_assigned();
        RepairSolutions.SetNumPoints(NumSoln);
        SolutionType.SetNumPoints(NumSoln);
        NumOfSolutions = NumSoln;
	
        for (soln = 0 ; soln< NumSoln ; soln++) {
            //int32 Do_Next_Sol = 0;
            soln_type = 0;
            
            SiteRedunInfo.GetSoln(soln,solntype,solnvalue);  	    
            RepairSolutions.SetIntValue(solnvalue, soln);        

            if(solntype == EVM_ColSoln)  soln_type = 1;
            SolutionType.SetIntValue(soln_type, soln);        
        }	
    }	    
     
    return ((int32) NumOfSolutions);  

} // TIGetRedundancySolns::Execute */

//------------------------------------------------------------------------------
void TIGetRedundancySolns::StartUp( void )
{ } // TIGetRedundancySolns::StartUp */

//------------------------------------------------------------------------------
boolean TIGetRedundancySolns::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIGetRedundancySolns::ParamCheck */

//------------------------------------------------------------------------------
void TIGetRedundancySolns::Reset( void )
{ } // TIGetRedundancySolns::Reset */

//------------------------------------------------------------------------------
const char* TIGetRedundancySolns::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetRedundancySolns::CompileDate */

