/*
#include "WriteDir.h"


//=================================================================================
//Pass in serial number then generate folder base on serial number
int folderGenerate(char *buffer) 
{
	int flag	 = 0; 
	char *old	 = new char[];
 	char *s		 = new char[];
	char *ss	 = new char[];
	char *oldDir = new char[];

	sprintf( s,"..\\%s",buffer);
	old = ChangeToDir ("c:\\CXTester\\Dlog\\DIGHSB\\start");
	
	int flag =  _mkdir(s);
	oldDir = ChangeToDir (ss); //change directory to serial number directory
    if( flag == 0)
    {
      printf( "Directory %s was successfully created\n",s);
	  sprintf( ss,"c:\\CXTester\\Dlog\\DIGHSB%s",buffer);
    }
    else
      printf( "directory %s aldready exist or PROBLEM creating the folder\n",s );
	
	delete(old);	
    delete(s);
	delete(ss);
	delete(oldDir);
	return(flag);
}
*/