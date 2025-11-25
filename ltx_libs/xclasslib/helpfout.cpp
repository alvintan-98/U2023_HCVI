// helpfout.cxx - module implementing the HelpFileOutput class.
//
// Revision History
//  95-11-02    jfs     Created this history and removed unused variables
//                      causing warnings for SPR 7726.
//


#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/param.h>
#include <sys/types.h>
#include <sys/stat.h>

#ifdef apollo
#	include <sys/dir.h>
#else
#	include <dirent.h>
#endif

#include "include/helpfout.hxx"
#include "include/filename.hxx"

 HelpFileOutput::HelpFileOutput (FILE *fMyFile)
{
	// Set the file to output on.
	setFile (fMyFile);
}

 HelpFileOutput::~HelpFileOutput ()
{
}

BOOL HelpFileOutput::displayFile (TEXT *szAppName, TEXT *szHelpFile,
								  BOOL bTopicIsFileName) const
{
	FILE	*fHelpFile;
	
	// Open the file
	if ((fHelpFile = fopen (szHelpFile, "r")) != NULL)
		{
			TEXT	szLine [1024];
			TEXT	szTopic [1024];			
	
			if (bTopicIsFileName)
				{
					FILENAME fnFile;
					fnFile = szHelpFile;
					
					fnFile.leaf (szTopic);
				}
			else
				{
					// Get the topic - the first line in the file.
					fgets (szTopic, sizeof (szTopic), fHelpFile);
				}
			
			// Output the preamble.
			fprintf (f, "%s Help on %s:\n", szAppName, szTopic);
			
			// Read the file line by line and pump it out on the file.
			while (!feof (fHelpFile))
				{
					fgets (szLine, sizeof (szLine), fHelpFile);
					fprintf (f, szLine);
				}
			
			// Close the file.
			fclose (fHelpFile);
			
			// Return OK.
			return (YES);
		}
	else
		{
			return (NO);
		}
}

BOOL HelpFileOutput::displayText (TEXT *szAppName, TEXT *szTopic, 
								  TEXT *szHelp, BOOL) const
{
	return (fprintf (f, "%s Help on %s\n%s", szAppName, szTopic, szHelp) > 0);
}


VOID HelpFileOutput::setFile (FILE *fMyFile)
{
	// Set the file to output on.
	f = fMyFile;
}
