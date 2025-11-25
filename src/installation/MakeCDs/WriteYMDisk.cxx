/*
	Author: Ed McLaughlin
          Date: March 1996
       Purpose: To transfer files in a specified directory to the YoungMinds removable disk.
                
                For example:

                $ WriteYMDisk /net/deadeye1/cd_work_area/cdarea 
 
          Development Notes: The executable is put in the root directory of cdmaker.
          If this file is changed, make sure to change the ownership to root and
          set the "s" bit on the owners executable:

                CC WriteYMDisk.cxx -o WriteYMDisk
                rsh cdmaker
                su root
                Password: ......
                cd /
                cp /from/where/ever/WriteYMDisk .
                chown root.daemon WriteYMDisk
                chmod 4755 WriteYMDisk 

          Note: The "rm /cdarea/.[\ -_/-~]*" below removes all files that begin with dot but 
                does not give error from directories . and ..
                (The simple "rm .*" gives error messages.)
*/
#include <stream.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
char  path[1024];
char* Command[] = {
    "/usr/etc/mount -a",
    "/usr/bin/rm -rf /cdarea/*