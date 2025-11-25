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
     system("/ltx/com/cex -c load mv_new.eva");
    


      // Op vars
      fprintf(stdout, "\n");
      fprintf(stdout, "Op Vars:\n");
      fprintf(stdout, "--------\n");

      const char *name = "anything";
      if(prog.insertOpVar(name) == EVXA::OK)
        fprintf(stdout, "Insert Name was successful\n");
      else
        fprintf(stdout, "Insert Name was unsuccessful\n");
      
      int row = 1;
      if(prog.insertOpVar(row) == EVXA::OK)
        fprintf(stdout, "Insert Row was successful\n");
      else
        fprintf(stdout, "Insert Row was unsuccessful\n");
      
      if(prog.deleteOpVar(name) == EVXA::OK)
        fprintf(stdout, "Delete Name was successful\n");
      else
        fprintf(stdout, "Delete Name was unsuccessful\n");
    
      if(prog.deleteOpVar(row) == EVXA::OK)
        fprintf(stdout, "Delete Row was successful\n");
      else
        fprintf(stdout, "Delete Row was unsuccessful\n");

      OpVarStruct *opStructGet = prog.getOpVarList();
      OpVarStruct *opStructSet;
    
      int opStructNum;


      opStructNum = prog.getNumOpVars();
      opStructSet = new OpVarStruct[opStructNum+1];
      
      for (int i = 0; i < opStructNum; i++)
          opStructSet[i]  = opStructGet[i];
      
      opStructSet[opStructNum].name = strdup(name);
      opStructSet[opStructNum].value_expression = strdup("FALSE");
      opStructSet[opStructNum].comment = "";
      opStructSet[opStructNum].direction = 0;
      opStructSet[opStructNum].mode = 0;
      opStructSet[opStructNum].value_value = "";
      opStructSet[opStructNum].value_multivalue = "";
      opStructSet[opStructNum].value_multirange = "";
      opStructSet[opStructNum].internal = 0;

      if(prog.setOpVar(name,opStructSet) == EVXA::OK)
        fprintf(stdout, "Set Name was successful\n");
      else
        fprintf(stdout, "Set Name was unsuccessful\n");
     
      if(prog.setOpVar(row,opStructSet) == EVXA::OK)
        fprintf(stdout, "Set Row was successful\n");
      else
        fprintf(stdout, "Set Row was unsuccessful\n");

      // Free memory allocated for opStructGet list
      for (int i = 0; i < opStructNum; i++)
      {
          if (opStructGet[i].name) delete [] opStructGet[i].name;
          if (opStructGet[i].value_expression) delete [] opStructGet[i].value_expression;
          if (opStructGet[i].comment) delete [] opStructGet[i].comment;
          if (opStructGet[i].value_value) delete [] opStructGet[i].value_value;
          if (opStructGet[i].value_multivalue) delete [] opStructGet[i].value_multivalue;
          if (opStructGet[i].value_multirange) delete [] opStructGet[i].value_multirange;
      }

      // free strings created by strdup
      free (opStructSet[opStructNum].name);
      free (opStructSet[opStructNum].value_expression);
      
      if (opStructGet)
          delete [] opStructGet;
      
      if (opStructSet)
          delete [] opStructSet;
      
      //    OpVarStruct *opNameGet = prog.getOpVar(name);
      //    OpVarStruct *opRowGet = prog.getOpVar(row);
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
