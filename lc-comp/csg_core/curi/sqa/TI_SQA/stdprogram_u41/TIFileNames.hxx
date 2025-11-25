 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFileNames.hxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 02/26/08 04:02:22
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFileNames.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFileNames.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/08/00    SCCS release of TIFileNames          ***/
/***        1.2     10/08/00    Add TILotInfoFile                    ***/
/***        1.3     10/08/00    Move entire list of files here       ***/
/***        1.4     10/08/00    Add Enums files                      ***/
/***        1.5     10/15/00    Separate out path from filename      ***/
/***  dvo   1.6     10/16/00    Point to /u/TI_apps directory        ***/
/***  dvo   1.7     10/03/01    Add TestWareErrorFile                ***/
/***  wbb   1.7     10/03/01    Add 3D continuity log for autoZ      ***/
/***  dvo   1.8     03/09/04    Add currentuser file                 ***/
/***  dvo   1.9     03/24/05    Add MiniDiagsFailFile                ***/
/***  dvo   1.10    06/30/05    Add SiteListConfigFile,SiteConfigFile***/
/***  dvo   1.11    07/18/06    Add HandlerCommLogFile               ***/
/***  dvo   1.12    01/20/07    Add DataLogToggleHistory             ***/
/***  dvo   1.13    07/07/07    Add support for saving and checking  ***/
/***                            program data to avoid pattern load on***/
/***                            repeat program loads                 ***/
/***  dvo   1.14    07/09/07    Add file names for CheckSum routines ***/
/***  dvo   1.15    07/12/07    Add HandlerDownloadJamStatistics     ***/
/***  dvo   1.16    02/26/08    Add TWACErrorLogFile                 ***/
/***                                                                 ***/
/***********************************************************************/

const char FusionAppsPath[]                     = "/opt/ltx/ltx_os/testers/";

const char TIOperatorInputFile[]                = "OperatorInputData.txt";
const char TILotInfoFile[]                      = "lotinfo";
const char TesterProfileFile[]  		= "testerprofile";
const char TesterProfileErrorFile[]		= "testerprofileerror";
const char TesterStatusFile[]   		= "testerstatus";
const char CurrentUserFile[]                    = "currentuser";
const char HandlerProfileFile[] 		= "handlerprofile";
const char HandlerReadyFile[]   		= "handlerreadyfile";
const char SPCRuleFailFile[]    		= "spcrulefails";
const char YieldRuleFailFile[]  		= "yieldrulefails";
const char HandlerCommFailFile[]		= "handlercommfails";
const char HandlerCommLogFile[]			= "handlercommlog";
const char TestTimeFile[]       		= "testtimefile";
const char IndexTimeFile[]      		= "indextimefile";
const char LotTestTimeFile[]    		= "lottesttimefile";
const char StackTraceFile[]     		= "stacktracelog";
const char RuntimeErrorFile[]   		= "runtimeerrorlog";
const char TesterSPCStatusFile[]		= "testerspcstatus";
const char EdgeCollisionStatusFile[]    	= "edgecollisionstatus";
const char TesterResourcesFile[]		= "testerresources";
const char TestWareErrorFile[]                  = "testwareerrorlog";
const char MiniDiagsFailFile[]                  = "minidiagssummary";
const char DataLogToggleHistory[]               = "datalogtogglelog";
const char LastProgramInfoFile[]                = "programloadinfo";
const char HandlerJamStatisticsFile[]           = "jamstatisticsfile";
const char TWACErrorLogFile[]                   = "twcommerrorfile";

const char SPCVerificationFile[]		= "/u/TI_apps/etc/spcfile";
const char SiteConfigFile[]                     = "/u/TI_apps/enVision/site_config";
const char SiteListConfigFile[]                 = "/u/TI_apps/enVision/site_list.cfg";

const char StandardEnumsFile[]                  = "/u/TI_apps/enVision/stdprogram/TIEnums.evo";
const char UserEnumsFile[]                      = "./enums.evo";
const char TWACAutoZLogFile[]                   = "TWACAutoZ.log";

const char CurrentCheckSumFile[]                = "/tmp/.currentchecksums";
const char CheckSumsDirectory[]                 = "/u/TI_apps/enVision/CKSUMS";
const char CheckSumListFile[]                   = "/u/TI_apps/enVision/CKSUMS/.pgmlist";
