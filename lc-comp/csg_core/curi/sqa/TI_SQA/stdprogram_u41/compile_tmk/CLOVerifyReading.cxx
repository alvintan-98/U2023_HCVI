 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : CLOVerifyReading.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 07/31/08 15:36:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CLOVerifyReading.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CLOVerifyReading.cxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     07/11/08    First release of CorrelationLockout  ***/
/***  dvo   1.2     07/31/08    Complete debug of CorrelationLockout ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CLOVerifyReading.cxx
//  Purpose: Source file for CLOVerifyReading
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CLOVerifyReading.hxx"
#include "CLOVerifyReading.mid"

//------------------------------------------------------------------------------
boolean CLOVerifyReading::Execute( void )
{
   boolean stat;
   boolean found;
   int strloop;
   char outbuf[1024];
   char instr[1024];
   char tname[512];
   char *strptr;
   float measval = MeasValue;
   double filevalues[3];
   FILE *fp = fopen(FileName, "r");
   if (fp != NULL)
   {
     int end_of_file = fscanf(fp, "%s", instr);
     found = FALSE;
     while (end_of_file != EOF) 
     {
       strptr = strtok(instr, ",");
       if (strptr != NULL)
       {
         strcpy(tname, strptr);
         strloop = 0;  
         while (strptr != NULL)
         {
           strptr = strtok(NULL, ",");
           if (strptr != NULL)
           {
             filevalues[strloop] = atof(strptr);
             strloop++;
           }
         }
       }
       if (strstr(tname, TestName.getString()) != NULL)
       {
         found = TRUE;
         if ((MeasValue > filevalues[1]) && (MeasValue < filevalues[2]))
         {
           stat = TRUE;
           fprintf(stdout, "CorrLO PASSED: LowLimit = %f MeasValu  = %f, HighLimit = %f\n", filevalues[1], measval, filevalues[2]);
           break;
         }
         else
         {
           stat = FALSE;
           fprintf(stdout, "CorrLO failed for device: LowLimit = %f MeasValu  = %f, HighLimit = %f\n", filevalues[1], measval, filevalues[2]);
         }
       }
       end_of_file = fscanf(fp, "%s", instr);
     }
     if (!found)
     {
       stat = FALSE;
       fprintf(stdout, "CorrLO data not found for Test %s\n", TestName.getString());
     }
     if (fclose(fp) == -1)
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
} // CLOVerifyReading::Execute */

//------------------------------------------------------------------------------
void CLOVerifyReading::ProgramLoad( void )
{
} // CLOVerifyReading::ProgramLoad */

//------------------------------------------------------------------------------
void CLOVerifyReading::ProgramUnLoad( void )
{
} // CLOVerifyReading::ProgramUnLoad */

//------------------------------------------------------------------------------
void CLOVerifyReading::ProcessStart( void )
{
} // CLOVerifyReading::ProcessStart */

//------------------------------------------------------------------------------
void CLOVerifyReading::ProcessEnd( void )
{
} // CLOVerifyReading::ProcessEnd */

//------------------------------------------------------------------------------
void CLOVerifyReading::ResetRecover( void )
{
} // CLOVerifyReading::ResetRecover */

//------------------------------------------------------------------------------
const char* CLOVerifyReading::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CLOVerifyReading::CompileDate */

