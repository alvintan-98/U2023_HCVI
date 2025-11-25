/*
	Author: Ed McLaughlin
          Date: March 1996
       Purpose: To do a simple check of a CD for readability by performing
                the following commands:
                
                /usr/etc/mount -r /dev/sr0 /cdrom
                /bin/ls -la /cdrom
                /bin/eject cdrom

         Usage: $ CheckCD

 
       Development Notes: The executable is put in the root directory of cdmaker.
       If this file is changed, make sure to change the ownership to root and
       set the "s" bit on the owners executable.

                CC CheckCD.cxx -o CheckCD
                rsh cdmaker
                su root
                Password: ......
                cd /
                cp /from/where/ever/CheckCD .
                chown root.daemon CheckCD    
                chmod 4755 CheckCD     

*/
#include <stream.h>
#include <stdlib.h>
#include <signal.h>
//#include <string.h>
//#include <unistd.h>
#include <stdlib.h>
char* Command[] = {
    "/usr/etc/mount -r /dev/sr0 /cdrom",
    "/bin/echo ",
    "/bin/echo CD built from target:",
    "/bin/cat /cdrom/BUILD",
    "/bin/echo ",
    "/bin/echo It contains:",
    "/bin/ls -la /cdrom",
    "/bin/echo ",
    "/bin/eject cdrom",
};
int s = 0;

void DoCommand( char* cmd )
{
    s = system( cmd ); // run command
    if ( s ) {
        cout << "Error doing command: " << cmd << endl;
        exit ( 1 );
    }
}

main( int , char** )
{
    DoCommand( Command[0] );             // mount -r /dev/sr0 /cdrom
    DoCommand( Command[1] );             // ls -la /cdrom    
    DoCommand( Command[2] );             // 
    DoCommand( Command[3] );             // 
    DoCommand( Command[4] );             // 
    DoCommand( Command[5] );             // 
    DoCommand( Command[6] );             // eject cdrom
    DoCommand( Command[7] );             // eject cdrom
    DoCommand( Command[8] );             // eject cdrom
    exit( 0 );
}
