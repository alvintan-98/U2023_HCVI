//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// 
// sqatest_misc.cxx  --  This program will demonstrate the basic
//                       features of the EVXA library, performing
//                       useful operations using the different classes
//                       that are provided in the library.
//
//
//
//  In order to compile and link this program, use the evxa_makefile
//  in this directory. You can use the following command.
//
//          make -f sqatest_misc.cxx
//
//  If run without any arguments, e.g.,  evxa_test.sh, it will connect to
//  username_sim and head 1.
//
//
//  Revision History:
//
//  00-11-30  Rob Deming     Created
//////////////////////////////////////////////////////////////////////


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

#include "evxa/EVXA.hxx"
#include "evxa/TesterConnection.hxx"
#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "evxa/StateNotification.hxx" 
#include "evxa/EVX_Types.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"
#include "mtplib/evx_typedefs.hxx"
#include "evxa/include/ltx_lib.h"


void parseArgs(int argc, char **argv);
void setDefaults();

const int SIZE = 1024;

char testerName[SIZE];
int head;
int timeout;
char programName[SIZE];


int main(int argc, char **argv)
    {
    setDefaults();
    parseArgs(argc, argv);

    // Create a connection to a tester.
    TesterConnection tester(testerName, timeout);
    if (tester.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TesterConnection constructor:\n%s\n",
                tester.getStatusBuffer());
        exit(1);
        }
    // Create a connection to Testhead.
    TestheadConnection testHead(testerName, head, timeout);
    if (testHead.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TestheadConnection constructor:\n%s\n",
                testHead.getStatusBuffer());
       exit(1);
       }
    // Create a ProgramControl object.
    ProgramControl prog(testHead);
    if (prog.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in ProgramControl constructor:\n%s\n",
                prog.getStatusBuffer());
       exit(1);
       }
    
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester: %s\n", tester.getName());

    // Print out the software and tester revisions.
    const int getVNum = 1;
    fprintf(stdout, "\n");
    fprintf(stdout, "Software Revision:\t%s\n", EVXA::getRevision(getVNum));
    fprintf(stdout, "Tester Revision:\t%s\n", tester.getTesterRevision(getVNum));
    

    // Load a program
      system("/ltx/com/cex -c load evxa_simple.eva");
      
      
      // Execute Flow
      fprintf(stdout, "\n");
      fprintf(stdout, "Flow:\n");
      fprintf(stdout, "-----\n");
    
      evo_flow_entry_point entry;
      entry = EVOF_ON_UNLOAD;

      if (prog.executeFlow(entry) == EVXA::OK)
        fprintf(stdout, "Flow executed\n");
      else
        fprintf(stdout, "Flow not executed\n");
    
    
      // EIM's
      fprintf(stdout, "\n");
      fprintf(stdout, "EIM:\n");
      fprintf(stdout, "----\n");
        
     const char **cm = prog.getEimCurrentMethods();
      fprintf(stdout, "Current EIM method [1] = %s\n", cm[0]);
    
      if (prog.loadEim() == EVXA::OK)
        fprintf(stdout, "Successful loading of Eim\n");
      else
        fprintf(stdout, "Unsuccessful loading of Eim\n");
    
      if (prog.examineEim(prog.getEimCurrentObject()) == EVXA::OK)
        fprintf(stdout, "Successful examination of Eim\n");
      else
        fprintf(stdout, "Unsuccessful examination of Eim\n");
    
      if (prog.saveEim() == EVXA::OK)
        fprintf(stdout, "Successful saving of Eim\n");
      else
        fprintf(stdout, "Unsuccessful saving of Eim\n");

      // Testing Multisite
      fprintf(stdout, "\n");
      fprintf(stdout, "Multisite:\n");
      fprintf(stdout, "----------\n");
      
      int *lSite = NULL;
      int *sSite = NULL;
      
      // The EVXA routines below are really weird, so I'll try to explain...
      // The getNumberOfSelectedSites() and getNumberOfLoadedSites() routines 
      // give you the size of an array that is to contain the status of the 
      // selected sites (either 1 or 0). The evxa_simple.eva is a 5 site program, so 
      // we would expect the value to be 6 for these. We subtract 1 so that 
      // we display the actual number of sites set up in the program.
      
      fprintf(stdout, "Number of selected sites = %d\n", prog.getNumberOfSelectedSites()-1);
      fprintf(stdout, "Number of loaded sites = %d\n\n", prog.getNumberOfLoadedSites()-1);
      
      // The getSelectedSites(), getLoadedSites() routines give you an array
      // of states (1 or 0) for the number of sites available. 
      sSite = prog.getSelectedSites();
      fprintf(stdout, "Old Selected Site Array = [%d,%d,%d,%d,%d]\n", 
              sSite[1], sSite[2], sSite[3], sSite[4], sSite[5]);
      lSite = prog.getLoadedSites();
      fprintf(stdout, "Old Loaded Site Array = [%d,%d,%d,%d,%d]\n\n", 
              lSite[1], lSite[2], lSite[3], lSite[4], lSite[5]);
      
      // Clear all sites and make sure they're cleared
      int array1[6] = {0,0,0,0,0,0};
      prog.setLoadedSites(6,&array1[0]);
      prog.setSelectedSites(6,&array1[0]);
      fprintf(stdout, "Loaded and selected sites all cleared...\n");
      
      sSite = prog.getSelectedSites();
      fprintf(stdout, "Cleared Selected Site Array = [%d,%d,%d,%d,%d]\n", 
              sSite[1], sSite[2], sSite[3], sSite[4], sSite[5]);
      lSite = prog.getLoadedSites();
      fprintf(stdout, "Cleared Loaded Site Array = [%d,%d,%d,%d,%d]\n\n", 
              lSite[1], lSite[2], lSite[3], lSite[4], lSite[5]);    

      // Select sites 1,3,5 (odd numbered sites), make sure they're on
      int array[6] = {0,1,0,1,0,1};
      prog.setLoadedSites(6,&array[0]);
      prog.setSelectedSites(6,&array[0]);
      fprintf(stdout, "Setting odd numbered loaded and selected sites on...\n");
      
      sSite = prog.getSelectedSites();
      fprintf(stdout, "New Selected Site Array = [%d,%d,%d,%d,%d]\n", 
              sSite[1], sSite[2], sSite[3], sSite[4], sSite[5]);
      lSite = prog.getLoadedSites();
      fprintf(stdout, "New Loaded Site Array = [%d,%d,%d,%d,%d]\n\n\n", 
              lSite[1], lSite[2], lSite[3], lSite[4], lSite[5]);    

      
      // Unload the program
      system("/ltx/com/cex -c unload");
    

     // Load a program
      system("/ltx/com/cex -c load mv_new.eva");
      
     
      //Get Bin
      // GetBinInfo
      fprintf(stdout, "\n");
      fprintf(stdout, "Bin:\n");
      fprintf(stdout, "----\n");

      ProgramControlBinInfoStruct *binPtr;
    
      if(prog.GetBinInfo(binPtr) == EVXA::OK)
	fprintf(stdout, "Get Info was successful\n");
      else
	fprintf(stdout, "Get Info was unsuccessful\n\n");

     // Testing ID
     fprintf(stdout, "\n");
     fprintf(stdout, "Testing Id:\n");
     fprintf(stdout, "-----------\n");
    
     char *buffer;
     buffer = "nothing";
     if (prog.formatNextMajorIdDefault(buffer,0) == EVXA::OK)
       fprintf(stdout, "Format successful\n");
     else
       fprintf(stdout, "Format unsuccessful\n");
    
    
     // Testing Wafer Coords    
     int *wSite = NULL;
     int *xCrd = NULL;
     int *yCrd = NULL;
    
     prog.setWaferCoords(0, wSite, xCrd, yCrd);
     if (prog.getWaferCoords(0, wSite, xCrd, yCrd) == EVXA::OK)
       fprintf(stdout, "Get Wafer Coords successful\n");
     else
       fprintf(stdout, "Get Wafer Coords successful\n");
    
    
     //Translate Expr String
     fprintf(stdout, "\n");
    fprintf(stdout, "Translate:\n");
     fprintf(stdout, "----------\n");
    
     char* client_name = NULL;
     char* client;
     client = "one";
     client_name = prog.translate_expr_string(client);
     if (client_name == NULL)
       fprintf(stdout, "Translate was unsuccessful\n");
     else 
       fprintf(stdout, "Translate was successful\n");
    
    
     //Modevars
     /* MODEV disabled. -- ALIGNMENT project
     fprintf(stdout, "\n");
     fprintf(stdout, "Modevars:\n");
     fprintf(stdout, "---------\n");
    
     MODEVAR *mv;
     const char *mdvrname;
     LTX_VAL_TYP mdvrtype;// = mv->val.type;
    
     mdvrname = "array";
     int mdvrarray = prog.setModevarArray(mdvrname,NULL,0);
     if(mdvrarray == 0)
       fprintf(stdout, "Array was successful\n");
     else
       fprintf(stdout, "Array was unsuccessful\n");
    
     mdvrtype = LTX_DOUBLE;
     mdvrname = "double";
     prog.setModevarDouble(mdvrname,1);
          if (mdvrtype  == LTX_DOUBLE)
       fprintf(stdout, "Double was successful\n");
     else
       fprintf(stdout, "Double was unsuccessful\n");
    
     mdvrtype = LTX_FLOAT;
     mdvrname = "float";
     prog.setModevarFloat(mdvrname,1);
     if (mdvrtype == LTX_FLOAT)
       fprintf(stdout, "Float was successful\n");
     else
       fprintf(stdout, "Float was unsuccessful\n");
    
     mdvrtype = LTX_INTEGER;
     mdvrname = "integer";
     prog.setModevarInteger(mdvrname,1);
     if (mdvrtype == LTX_INTEGER)
       fprintf(stdout, "Integer was successful\n");
     else
       fprintf(stdout, "Integer was unsuccessful\n");
    
     LTX_LIST_TYP *listptr;
     mdvrtype = LTX_LIST;
     mdvrname = "list";
     prog.setModevarList(mdvrname,listptr);
     if (mdvrtype == LTX_LIST)
       fprintf(stdout, "List was successful\n");
     else
       fprintf(stdout, "List was unsuccessful\n");
    
     mdvrtype = LTX_LWORD;
     mdvrname = "lword";
     prog.setModevarLword(mdvrname,1);
     if (mdvrtype == LTX_LWORD)
       fprintf(stdout, "Lword was successful\n");
     else
       fprintf(stdout, "Lword was unsuccessful\n");
   
     LTX_SET_TYP *setptr;
          mdvrtype = LTX_SET;
     mdvrname = "set";
     prog.setModevarSet(mdvrname,setptr);
     if (mdvrtype == LTX_SET)
       fprintf(stdout, "Set was successful\n");
     else
       fprintf(stdout, "Set was unsuccessful\n");
    
     mdvrtype = LTX_SHORT;
     mdvrname = "short";
     prog.setModevarShort(mdvrname,1);
     if (mdvrtype == LTX_SHORT)
       fprintf(stdout, "Short was successful\n");
     else
       fprintf(stdout, "Short was unsuccessful\n");

     LTX_STR_TYP *strptr;
     mdvrtype = LTX_STRING;
     mdvrname = "string";
     prog.setModevarString(mdvrname,strptr);
     if (mdvrtype == LTX_STRING)
       fprintf(stdout, "String was successful\n");
     else
       fprintf(stdout, "String was unsuccessful\n");
    
     mdvrtype = LTX_WORD;
     mdvrname = "word";
     prog.setModevarWord(mdvrname,1);
     if (mdvrtype == LTX_WORD)
       fprintf(stdout, "Word was successful\n");
     else
       fprintf(stdout, "Word was unsuccessful\n");
     */
     

 // Unload the program
      system("/ltx/com/cex -c unload");


    exit(0);
    }    


    void setDefaults()
    {
    uid_t uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    // Use the passwd info to set the tester name based on the user name.
    if (!passwd_info)
        {
        if (rc != 0)
            errno = rc;
        strcpy(testerName, "sim");
        }
    else
        {
        strcpy(testerName, passwd_info->pw_name);
        strcat(testerName, "_sim");
        }

    head = 1;
    timeout = 5;
    strcpy(programName, "");

    return;
    }


void parseArgs(int argc, char **argv)
    {
    // If there are any arguments, parse them.
    for (int i = 1; i < argc; i++)
        {
        if (!strcmp(argv[i], "-t") || !strcmp(argv[i], "-tester"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -t/-tester argument but no tester name.\n");
                fprintf(stderr, "       Using tester: %s\n", testerName);
                }
            else
                {
                strcpy(testerName, argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-hd") || !strcmp(argv[i], "-head"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -hd/-head argument but no head number.\n");
                fprintf(stderr, "       Using head: %d\n", head);
                }
            else
                {
                head = atoi(argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "-help"))
            {
            fprintf(stderr, "\nUsage: %s [-tester testerName] [-head headNum] [-help]\n\n",
                    argv[0]);
            exit(0);
            }
        else
            {
            fprintf(stderr, "ERROR: found unknown argument '%s'.\n", argv[i]);
            fprintf(stderr, "       Ignoring.\n");
            }
        }

    return;
    }
