 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : CLOGenerateData.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 07/31/08 15:36:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CLOGenerateData.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CLOGenerateData.cxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     07/11/08    First release of CorrelationLockout  ***/
/***  dvo   1.2     07/31/08    Complete debug of CorrelationLockout ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : CLOGenerateData.cxx
//  Purpose: Source file for CLOGenerateData
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CLOGenerateData.hxx"
#include "CLOGenerateData.mid"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

//------------------------------------------------------------------------------
boolean CLOGenerateData::Execute( void )
{
   FILE *fp;
   boolean stat;
   char outbuf[1024];
   double val = MeasValue;
   double lowl = LowLimit;
   double highl = HighLimit;
   fp = fopen(FileName, "a");
   if (fp != NULL)
   {
     sprintf(outbuf, "%s,%f,%f,%f", TestName.getString(), val, lowl, highl);
     if (fprintf(fp, "%s\n", outbuf) < 0)
     {
       stat = FALSE;
       fprintf(stdout, "CorrLO Data Write failed for %s to file %s\n", TestName.getString(), FileName.getString());
     }
     else
     {
       stat = TRUE;
     }
     if (fclose(fp) != 0)
     {
       stat = FALSE;
       fprintf(stdout, "CorrLO File Close failed for file %s\n", FileName.getString());
     }
   }
   else 
   {
     stat = FALSE;
     fprintf(stdout, "CorrLO File Open failed for file %s\n", FileName.getString());
   }
   return(stat); 
} // CLOGenerateData::Execute */

//------------------------------------------------------------------------------
void CLOGenerateData::ProgramLoad( void )
{
} // CLOGenerateData::ProgramLoad */

//------------------------------------------------------------------------------
void CLOGenerateData::ProgramUnLoad( void )
{
} // CLOGenerateData::ProgramUnLoad */

//------------------------------------------------------------------------------
void CLOGenerateData::ProcessStart( void )
{
} // CLOGenerateData::ProcessStart */

//------------------------------------------------------------------------------
void CLOGenerateData::ProcessEnd( void )
{
} // CLOGenerateData::ProcessEnd */

//------------------------------------------------------------------------------
void CLOGenerateData::ResetRecover( void )
{
} // CLOGenerateData::ResetRecover */

//------------------------------------------------------------------------------
const char* CLOGenerateData::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CLOGenerateData::CompileDate */

