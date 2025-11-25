// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: JALA35B4/PUTFILENAMEHERE.cxx
// *
// * Functions Declared:
// * Functions called:
// * Globals used:
// * Dependencies:
// * Comments:
// *
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * SivaP       1/19/2002       Created for TI By Siva Paramanandam. 
//******************************************************************************
//
//  Module : ClearAllSolns.cxx
//  Purpose: Source file for ClearAllSolns
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "ClearAllSolns.hxx"
#include "ClearAllSolns.mid"
#include "RedundancySupport.hxx"
#include <tr_typedefs.h>
#include <tm_globals.hxx>



extern evS_RedundancyContainer RedundancyInfo;



//------------------------------------------------------------------------------
tm_rslt ClearAllSolns::Execute( void )
{
   int32 NumberOfBids = RedundancyInfo.LargestDefined();
   for (int BId = 0; BId < NumberOfBids ; BId++) {
      evS_VMRedContArray &RDC = RedundancyInfo[BId];
      ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
      ev_SiteIterator nSites (&SelectedSites);
      for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];
	SiteRedunInfo.ZapSolns();  //Do the dirty deed...
      }
   }
   return(( tm_rslt )1 ); // Return pass every time 
} // ClearAllSolns::Execute */

//------------------------------------------------------------------------------
void ClearAllSolns::MakeReady( EVt_MethodStages stage )
{
   if (0) printf("stage = %d\n",(int32) stage);
} // ClearAllSolns::MakeReady */

//------------------------------------------------------------------------------
void ClearAllSolns::StartUp( void )
{
} // ClearAllSolns::StartUp */

//------------------------------------------------------------------------------
boolean ClearAllSolns::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // ClearAllSolns::ParamCheck */

//------------------------------------------------------------------------------
void ClearAllSolns::Reset( void )
{
} // ClearAllSolns::Reset */

//------------------------------------------------------------------------------
void ClearAllSolns::Release( void )
{
} // ClearAllSolns::Release */

//------------------------------------------------------------------------------
void ClearAllSolns::Help( void )
{
} // ClearAllSolns::Help */

//------------------------------------------------------------------------------
void ClearAllSolns::ProgramLoad( void )
{
} // ClearAllSolns::ProgramLoad */

//------------------------------------------------------------------------------
void ClearAllSolns::ProgramUnLoad( void )
{
} // ClearAllSolns::ProgramUnLoad */

//------------------------------------------------------------------------------
void ClearAllSolns::ProcessStart( void )
{
} // ClearAllSolns::ProcessStart */

//------------------------------------------------------------------------------
void ClearAllSolns::ProcessEnd( void )
{
} // ClearAllSolns::ProcessEnd */

//------------------------------------------------------------------------------
void ClearAllSolns::ResetRecover( void )
{
} // ClearAllSolns::ResetRecover */

//------------------------------------------------------------------------------
const char* ClearAllSolns::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // ClearAllSolns::CompileDate */

