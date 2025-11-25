/*
 * This file contains share routines between nicmond and tad.
 * The routines in this file return information about the physical node
 * configuration and OS installed on the machine on which these run.
 *
 * Since the node configuration does not change while a program is running
 * (though it may change between program runs) the routines are set up to query
 * the information the first time they are called and save the information in
 * static variables.
 *
 *  Revision History:                                                   
 *
 *  2002-11-07  Sherryl Radbil Created.
 */

#include <unistd.h>
#include <stdio.h>
#include <strings.h>
#include <errno.h>
#include <sys/types.h> 
#include <sys/utsname.h>

#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"

bool	LtxSoftwareUnitTest = false;

/* Just a number to hold the strings we will return, way bigger than 
 * could ever need */
#define MAX_RETURN_STRING 1024

/* Global variables */
static BOOL  initialized = FALSE;
static char mem_and_procs[MAX_RETURN_STRING+1] = ""; 
static char sys_release_info[MAX_RETURN_STRING+1] = "";
static char node_info[MAX_RETURN_STRING+1] = "";

/* Private routines */
static VOID initialize_values();
static VOID initialize_sys_and_node();
static VOID initialize_mem_and_procs();

////////////////////////////////////////////////////////////////////////////////
/*-h- VOID initialize_values(char *)
 *
 *  Call the routines that do the work and remember we've done it.
 */

VOID initialize_values()
{
    initialize_mem_and_procs();
    initialize_sys_and_node();

    initialized = TRUE;
}

////////////////////////////////////////////////////////////////////////////////
/*-h- VOID initialize_sys_and_node(char *)
 *
 *  This function does the initialization of both the physical node
 *  and system and release strings
 *  on the assumption that if they are asking for one, before long they'll
 *  ask for the rest.
 */

VOID initialize_sys_and_node()
{
    struct utsname utsobjectstr; // local utsobject
    struct utsname* utsobject;   // pointer to local object
    utsobject = &utsobjectstr;   // set pointer to local object
    int test;
    test = uname(utsobject);     // fill object and check status
    if (test == -1)
    {
        strcpy(utsobject->release, "unknown");
        strcpy(utsobject->sysname, "unknown");
        strcpy(utsobject->nodename, "unknown");
        strcpy(utsobject->version, "unknown");
        strcpy(utsobject->machine, "unknown");
    } 

    #define SYSINFO_COUNT 257
    char architecture[SYSINFO_COUNT];
    char platform[SYSINFO_COUNT];
    // better to find a function call
    strcpy(architecture, "i686");
    strcpy(platform, "GNU/Linux");
    
    snprintf(sys_release_info, sizeof(sys_release_info), "%s %s",  utsobject->sysname, utsobject->release);
    snprintf(node_info, sizeof(node_info), "%s: %s %s %s %s",
            utsobject->nodename, 
            utsobject->version, 
            utsobject->machine,
            architecture,
            platform);

}

////////////////////////////////////////////////////////////////////////////////
/*-h- VOID initialize_mem_and_procs(char *)
 *
 *  Initializes the memory and processor information.
 */

VOID initialize_mem_and_procs()
{
    int               status;
    int               pageSize, numPages;
    long long         result;
    
    // Get the memory size.
    pageSize = sysconf(_SC_PAGESIZE);
    numPages = sysconf(_SC_PHYS_PAGES);
    if ((pageSize == -1) || (numPages == -1)) {
        sprintf(mem_and_procs, "memory unknown");
    }
    else {
        result = (pageSize/1024)*(numPages/1024);
        sprintf(mem_and_procs, "%dMB", (int)result);
    }

    // Get the number of processors
    // int n = sysconf(_SC_NPROCESSORS_ONLN);

    // in Linux, it does not have equallent calls to p_online/processor_info
    // /proc/cpuinfo is used for processor information
    // not clear the format of /proc/cpuinfo if multiple processor are active
    // following code might need to be revised
    
    FILE *ffd;
    char temp_string[15], processor_string[5] = "0", cpu_string[30]="unknown";
    char holdStr[50];
    int flag = 0;

    if ( ( ffd=fopen("/proc/cpuinfo", "r") ) != NULL )
        {
        while ( fscanf(ffd, "%14s", temp_string) != EOF )
            {
            if ( !strcmp(temp_string, "processor") )
                {
                fscanf(ffd, "%14s", temp_string); // skip :
                fscanf(ffd, "%4s", processor_string);
                flag++;
                }
            else if ( !strcmp(temp_string, "cpu") )
                {
                fscanf(ffd, "%14s :", temp_string);
                if( !strcmp(temp_string, "MHz") )
                    {
                    fscanf(ffd, "%29s", cpu_string);
                    flag++;
                    }
                }
            if (flag == 2)
                {
                sprintf(holdStr, " CPU%d:%dMHz", atoi(processor_string), atoi(cpu_string));
                break;
                }
            }
            fclose(ffd);
        }
    strcat(mem_and_procs, holdStr);
}
////////////////////////////////////////////////////////////////////////////////
/*-h-  char *get_memory_and_processors()
 *
 *  Returns the amount of memory on the node and speed of all processors.
 */

char *get_memory_and_processor_info()
{
    if (!initialized)
        initialize_values();

    return (mem_and_procs);
}


////////////////////////////////////////////////////////////////////////////////
/*-h-  char *get_node_info()
 *
 *  Returns the node name, OS version, machine type, architecture and platform.
 */

char *get_node_info()
{
    if (!initialized)
        initialize_values();

    return (node_info);
}

////////////////////////////////////////////////////////////////////////////////
/*-h-  char *sys_release_info()
 *
 *  Returns the system OS name and release.
 */

char *get_sys_release_info()
{
    if (!initialized)
        initialize_values();

    return(sys_release_info);
}

