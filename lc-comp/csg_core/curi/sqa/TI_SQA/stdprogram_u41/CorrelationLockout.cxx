 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : CorrelationLockout.cxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 08/06/12 18:19:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CorrelationLockout.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CorrelationLockout.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     07/09/08    First release of CorrelationLockout  ***/
/***  dvo   1.2     07/31/08    Complete debug of CorrelationLockout ***/
/***  dvo   1.3     08/06/08    Better site management; Run OnInit   ***/
/***                            before and OnPowerDown after the CLO ***/
/***                            runs                                 ***/
/***  dvo   1.4     08/24/08    Fix numloadedsites (-1)              ***/
/***  dvo   1.5     09/03/08    Initialize CorrelationLockoutOK to   ***/
/***                            TRUE for programs with no CLO setup  ***/
/***  dvo   1.6     12/01/08    Modify Verify to use local data, and ***/
/***                            not to require write access; List the***/
/***                            available files for Verify; If any   ***/
/***                            files exist, require the Verify      ***/
/***                            option before doing Generate         ***/
/***  dvo   1.7     04/01/09    Fix crash on attempt to close NULL   ***/
/***                            CLOFileName file pointer             ***/
/***  dvo   1.8     02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.9     03/22/10    Change SPCRules into records with    ***/
/***                            more information                     ***/
/***  dvo   1.10    03/27/10    Remove old variable LASkipRules      ***/
/***  dvo   1.11    04/06/10    Run CorrelationLockout on non-SPC    ***/
/***                            handlers if program needs it; Do not ***/
/***                            run CorrelationLockout on QA L/A     ***/
/***  dvo   1.12    04/06/10    Updates for CorrelationLockout OEE   ***/
/***  dvo   1.13    04/07/10    Provide site-level retry capability  ***/
/***                            and fix logic that allowed ignored   ***/
/***                            site to pass Correlation Lockout     ***/
/***  dvo   1.14    06/28/10    Set CLOFunctionSelect variable for   ***/
/***                            Cadence auto-CLO routines            ***/
/***  dvo   1.15    07/03/10    Change CLOFunctionSelect calls to    ***/
/***                            SetEnvisionEnumParam                 ***/
/***  dvo   1.16    08/06/12    Add TICLOOverrideDefault for force   ***/
/***                            CLO OFF for all programs. Only new   ***/
/***                            programs with special approval will  ***/
/***                            override this value                  ***/
/***                                                                 ***/
/***********************************************************************/

#include "TIStdglobal.hxx"
#include "std_globs.hxx"
#include <UserInterfaceUtilities.hxx>
#include "zstr.hxx"
#include "sys/wait.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <dirent.h>

const char* CorrelationLockoutDirectory = "/u/TI_apps/enVision/CLO";
const char* CorrelationLockoutProgramDirectory= "CLO";
mode_t saveumask;

char* BuildCLOFileName(int unitid, char rw, const char* basename)
{
  static char CLOFileName[512];
  static char* CLOFileNamePtr=CLOFileName;
  zstr prompt;
  FILE *fp;

  if (rw == 'w')    // If we are generating data, check for write permission, build file if necessary
  {
    while (access(basename, W_OK) != 0)
    {
      prompt.reset();
      prompt << "\n\nCLO ERROR: No write access to " << basename << "\n"
             << "Please ensure the directory exists and has write permissions.\n"
             << "Try again?";
      if (!AskYN(prompt))
      {
        cout << "Exiting program due to Correlation Lockout directory failure\n";
        DeleteAndExit(SUCCESS_EXIT, "CLO directory failure");
      }
    }

    saveumask = umask(0);

    sprintf(CLOFileName, "%s/%s_%s_%s_%s", basename, deviceprogram,
                                GetOperatorVariableValue("TITestType"), GetOperatorVariableValue("TIDeviceType"), 
                                GetOperatorVariableValue("TITestTemp")); 
    if (access(CLOFileName, W_OK | R_OK | X_OK) != 0)
    {
      if (mkdir(CLOFileName, 0777) != 0)
      {
        cout << "Exiting program due to Correlation Lockout directory open failure on file " << CLOFileName << "\n";
        DeleteAndExit(SUCCESS_EXIT, "CLO file open failure");
      }
    }
  }

  sprintf(CLOFileName, "%s/%s_%s_%s_%s/%d", basename, deviceprogram,
                              GetOperatorVariableValue("TITestType"), GetOperatorVariableValue("TIDeviceType"), 
                              GetOperatorVariableValue("TITestTemp"), (unitid)); 
  if (rw == 'w') 
  { 
    fp = fopen(CLOFileName, "w");
    
    if (fp == NULL)
    {
      cout << "Exiting program due to Correlation Lockout file open failure on file " << CLOFileName << "\n";
      DeleteAndExit(SUCCESS_EXIT, "CLO file open failure");
    }
    fprintf(fp, "");
    if (fclose(fp) != 0)
    {
      cout << "Exiting program due to Correlation Lockout file close failure\n";
      DeleteAndExit(SUCCESS_EXIT, "CLO file close failure");
    }
  }
  else if (rw == 'r') 
  { 
    fp = fopen(CLOFileName, "r");
    if (fp == NULL)
    {
      cout << "CLO WARNING " << CLOFileName << " not found!\n";
      strcpy(CLOFileName, "");
    }
    else if (fclose(fp) != 0)
    {
      cout << "Exiting program due to Correlation Lockout file close failure\n";
      DeleteAndExit(SUCCESS_EXIT, "CLO file close failure");
    }
  }
  umask (saveumask);
  return CLOFileNamePtr;
}

int CountAvailableCLOUnits()
{
 dirent *dp;
 DIR *dirp;
 int count=0;
 dirp = opendir("./CLO");
 cout << "   Unit IDs that are available for CorrelationLockout Verification are:\n";
 cout << "   ";
 while (dirp) {
   errno = 0;
   if ((dp = readdir(dirp)) != NULL) {
     if ((strcmp(dp->d_name, ".") != 0) && (strcmp(dp->d_name, "..") != 0))
     {
       count++;
     }
   }
   else {
    closedir(dirp);
    return count;
  }
 }
 closedir(dirp);
 return count;
}

boolean GenerateCorrelationLockoutData()
{
  zstr prompt;
  int unitnum;
  int numloadedsites;
  const char* CLOenable;
  const char* TICLOOverrideDefault;
  char* CLOfile;
  int sitearray[MAX_SITES+1];
  int *siteptr = sitearray;
  int allsites[MAX_SITES+1];
  int *allsiteptr= allsites;
  int site;

  numloadedsites=TINumLoadedSites;

  for (site=0; site <= MAX_SITES; site++)
  {
    sitearray[site] = 0;
  }
  sitearray[1] = 1;                            // Enable only Site 1 for Generate Correlation Data
  allsites[0] = 0;
  for (site=1; site <= numloadedsites+1; site++)
  {
    allsites[site] = 1;                        // Used to turn on all loaded sites when done
  }

  CLOenable = GetEnvisionParam("TICLOEnable.Meas");
  TICLOOverrideDefault = GetEnvisionParam("TICLOOverrideDefault.Meas");
  if ((strcmp(CLOenable, "TRUE") == 0) && (strcmp(TICLOOverrideDefault, "TRUE") == 0))
  {
    TesterProfile("CLO Generate Begin", GOLDEN_UNIT_BEGIN);      
    PrintBanner("CLO");

    if (CountAvailableCLOUnits() > 0)
    {
      cout << "\n\n"
           << "*************  Correlation Lockout Data WARNING\n"
           << "Correlation Lockout data already exists for some units.\n"
           << "To generate ADDITIONAL CorrelationLockout unit, you must first Verify one unit.\n"
           << "Starting Correlation Lockout Verify process NOW!\n";
      if (!VerifyCorrelationLockoutUnit()) 
      {
        cout << "\n\nFAILED CorrelationLockout Verification!\n\n";
        return FALSE;
      }
    }

    prompt.reset();
    prompt << "\n\n"
           << "*************  Correlation Lockout Data Generation  *************\n"
           << "\n"
           << "Starting process to Generate Correlation Lockout Data for one unit"
           << "\n"
           << "Place the reference unit in SITE 1 of the loadboard\n"
           << "WHEN UNIT IS READY, Please enter the Unit Number of the unit to be tested -->";
    unitnum = AskInt(prompt);
    CLOfile=BuildCLOFileName(unitnum, 'w', CorrelationLockoutDirectory);
    SetEnvisionParam("TICLOFileName.Typ.TIGlobalTypes", CLOfile);
    SetEnvisionEnumParam("TICLOFunctionSelect.Typ.TIGlobalTypes", "CLOFunctionType", "CLO_GENERATE");
    EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites+1, siteptr), "setSelectedSites in GenerateCorrelationLockoutData");
    TesterObjects.Program->clearStatus();
    EVXA_ChkError(TesterObjects.Program->executeFlow(EVOF_ON_INIT_FLOW, EVXA::WAIT), "CLOGenerate OnInitFlow");
    EVXA_ChkError(TesterObjects.Program->executeFlow(CLO_GENERATE_FLOW, EVXA::WAIT), "CLOGenerate Flow");
    EVXA_ChkError(TesterObjects.Program->executeFlow(EVOF_ON_POWERDOWN, EVXA::WAIT), "CLOGenerate OnPowerDown Flow");
    EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites+1, allsiteptr), "SET ALL setSelectedSites in GenerateCorrelationLockoutData");
    SetEnvisionEnumParam("TICLOFunctionSelect.Typ.TIGlobalTypes", "CLOFunctionType", "CLO_NONE");
    return TRUE;    
  }
  else
  {
    fprintf(stdout, "No Correlation Lockout capability enabled in the Test Program\n");
    return TRUE;
  }
}

void ListAvailableCLOUnits()
{
 dirent *dp;
 DIR *dirp;
 dirp = opendir("./CLO");
 cout << "   Unit IDs that are available for CorrelationLockout Verification are:\n";
 cout << "   ";
 while (dirp) {
   errno = 0;
   if ((dp = readdir(dirp)) != NULL) {
     if ((strcmp(dp->d_name, ".") != 0) && (strcmp(dp->d_name, "..") != 0))
     {
       cout << dp->d_name;
     }
   }
   else {
    cout << "\n\n";
    closedir(dirp);
    return;
  }
 }
 cout << "\n\n";
 closedir(dirp);
 return;
}

boolean VerifyCorrelationLockoutUnit()
{
  zstr prompt;
  int unitnum;
  int numloadedsites;
  int site;
  int sitearray[MAX_SITES+1];
  int *siteptr = sitearray;
  int allsites[MAX_SITES+1];
  int *allsiteptr = sitearray;
  char* CLOfile;
  const char* CLOenable;
  const char* TICLOOverrideDefault;
  const char* CLOstatus;
  boolean clounitdone = FALSE;

  numloadedsites=TINumLoadedSites;

  for (site=0; site <= MAX_SITES; site++)
  {
    sitearray[site] = 0;
  }
  allsites[0] = 0;
  for (site=1; site <= numloadedsites+1; site++)
  {
    allsites[site] = 1;                        // Used to turn on all loaded sites when done
  }

  CLOenable = GetEnvisionParam("TICLOEnable.Meas");
  TICLOOverrideDefault = GetEnvisionParam("TICLOOverrideDefault.Meas");
  if ((strcmp(CLOenable, "TRUE") == 0) && (strcmp(TICLOOverrideDefault, "TRUE") == 0))
  {
    PrintBanner("CLO");
    cout   << "\n\n"
           << "*************  Correlation Lockout Verification  *************\n"
           << "\n"
           << "Starting process to Verify Correlation Lockout Data for one unit in all sites"
           << "\n";
    ListAvailableCLOUnits();

    prompt.reset();
    prompt << "\n\n"
           << "*************  Correlation Lockout Data Verification  *************\n"
           << "\n"
           << "Starting process to Verify Correlation Lockout Data for one unit"
           << "\n"
           << "Please enter the Unit Number of the unit to be tested -->";
    do 
    {
      unitnum = AskInt(prompt);
      CLOfile=BuildCLOFileName(unitnum, 'r', CorrelationLockoutProgramDirectory);
    } while (strlen(CLOfile) == 0);
    SetEnvisionParam("TICLOFileName.Typ.TIGlobalTypes", CLOfile);
    SetEnvisionEnumParam("TICLOFunctionSelect.Typ.TIGlobalTypes", "CLOFunctionType", "CLO_VERIFY");


    PassSPCRule(CorrelationLockoutOK);
    for (site = 1; site <= numloadedsites; site++)
    {
      prompt.reset();
      prompt << "\n\n"
             << "\n"
             << "Starting process to Verify Correlation Lockout Measurements for one unit"
             << "\n"
             << "Please place the unit to be verified in site " << site << "\n"
             << "Is the unit ready in site " << site << "?\n";

      clounitdone = FALSE;
      do
      {
        if (AskYN(prompt))
        {
          sitearray[site] = 1;
          EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites+1, siteptr), "setSelectedSites in VerifyCorrelationLockoutUnit");
          TesterObjects.Program->clearStatus();
          EVXA_ChkError(TesterObjects.Program->executeFlow(EVOF_ON_INIT_FLOW, EVXA::WAIT), "CLOVerify OnInitFlow");
          EVXA_ChkError(TesterObjects.Program->executeFlow(CLO_VERIFY_FLOW, EVXA::WAIT), "CLOVerify Flow");
          EVXA_ChkError(TesterObjects.Program->executeFlow(EVOF_ON_POWERDOWN, EVXA::WAIT), "CLOVerify OnPowerDown Flow");
          CLOstatus = GetEnvisionParam("TICLOVerified.Meas");
          EVXA_ChkError(TesterObjects.Program->setSelectedSites(numloadedsites+1, allsiteptr), "ALLSITE setSelectedSites in VerifyCorrelationLockoutUnit");
          if (strcmp(CLOstatus, "TRUE") != 0) 
          {
           if (!AskYN("Correlation Lockout has failed. Do you want to retry this unit in this site?"))
           {
             clounitdone = TRUE;
             FailSPCRule(CorrelationLockoutOK, "Correlation Lockout FAIL in site %d", site);
           }
          }
          else
          {
            clounitdone = TRUE;
          }
          sitearray[site] = 0;
        }
      } while (!clounitdone);
    }
    SetEnvisionEnumParam("TICLOFunctionSelect.Typ.TIGlobalTypes", "CLOFunctionType", "CLO_NONE");
    if (CheckSPCRule(CorrelationLockoutOK))
    {
       return TRUE;
    }
    else
    {
       return FALSE;
    }
  }
  else
  {
    fprintf(stdout, "No Correlation Lockout capability enabled in the Test Program\n");
    return TRUE;
  }
}

boolean LoadTimeCorrelationLockoutCheck()
{
  const char* CLOenable;
  const char* TICLOOverrideDefault;
  zstr prompt;
  if  (TILotType == ProductionLot)
  {
    CLOenable = GetEnvisionParam("TICLOEnable.Meas");
    TICLOOverrideDefault = GetEnvisionParam("TICLOOverrideDefault.Meas");
    if ((strcmp(CLOenable, "TRUE") == 0) && (strcmp(TICLOOverrideDefault, "TRUE") == 0))
    {
      TesterProfile("CLO Auto Verify Begin", GOLDEN_UNIT_BEGIN);      
      while (!VerifyCorrelationLockoutUnit())
      {
        prompt.reset();
        prompt << "CorrelationLockout has FAILED!\n"
               << "Do you want to try again?";
        if (!AskYN(prompt))
        {
          FailSPCRule(CorrelationLockoutOK, "LoadTime CorrelationLockout FAILED");
          TesterProfile("CLO Auto Verify FAIL", GOLDEN_UNIT_END);      
          return FALSE;
        }
      }
      PassSPCRule(CorrelationLockoutOK);
      TesterProfile("CLO Auto Verify PASS", GOLDEN_UNIT_END);      
      return TRUE;
    }
    else
    {
      PassSPCRule(CorrelationLockoutOK);
      return TRUE;                                    // Correlation Lockout not enabled by test program
    }
  }
  else
  {
    PassSPCRule(CorrelationLockoutOK);
    return TRUE;                                      // TestSPC is not enabled
  }
}

boolean OperatorVerifyCorrelationLockoutUnit()
{
  const char* CLOenable;
  TesterProfile("CLO Auto Verify Begin", GOLDEN_UNIT_BEGIN);      
  if (VerifyCorrelationLockoutUnit())
  {
    TesterProfile("CLO Operator Verify PASS", GOLDEN_UNIT_END);      
    return TRUE;
  }
  else
  {
    TesterProfile("CLO Operator Verify FAIL", GOLDEN_UNIT_END);      
    return FALSE;                                      // TestSPC is not enabled
  }
}

