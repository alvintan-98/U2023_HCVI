////////////////////////////////////////////////////////////////////////////////
//
//  INI File Management
//
//  Created by Todor Petrov, October'2003
//
//  Modified by aday , June'2007 for UTL : added READ_ONLY access
//
////////////////////////////////////////////////////////////////////////////////

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fstream>
#include <climits>

#include "ini.h"

using namespace std;

/*----------------------------- Definitions: -------------------------------*/
const char         INI_SECTION_MARK  = '[';
const char         INI_SECTION_EMARK = ']';
const char         INI_COMMENT_MARK  = ';';
const char         INI_TAB_MARK      = 9;
      char         INI_EMPTY_WORD [] = ""; // Used in ReadWord as non-const
const char * const INI_SEPARATORS    = " =,";

/*------------------------------- Methods: ---------------------------------*/

INI_FILE::INI_FILE (const char * filename, INI_ACCESS access)
////////////////////////////////////////////////////////////////////////////////
// This is the ini file object constructor.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   Access   = access;

   //	encapsulate the FileName better within the class
   FileName = new char [ strlen( filename ) + 1 ];
   if ( FileName != NULL )
   {
	   strcpy( FileName, filename );
   }

   Delimiters((char*)INI_SEPARATORS);
   Open();
}

void INI_FILE::Close ()
////////////////////////////////////////////////////////////////////////////////
// This function closes the ini file.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   if (IniFile) 
   {
       fclose (IniFile);
       IniFile = NULL;
   }    
}

INI_FILE::~INI_FILE ()
////////////////////////////////////////////////////////////////////////////////
// This is the ini file object destructor.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   Close();

   if ( FileName != NULL )  delete [] FileName;
}

void INI_FILE::Delimiters(const char *delimiters)
////////////////////////////////////////////////////////////////////////////////
// This function changed the current token delimiters for reading.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   strncpy (Delimit, delimiters, INI_DELIMIT_LENGTH);
   Delimit[INI_DELIMIT_LENGTH - 1] = 0;
}


char* stripSpaces(char* str)
{
    char* rval = str;

    // strip trailing spaces
    while (rval && *rval && rval[strlen(rval)-1] == ' ')
        rval[strlen(rval)-1] = '\0';
        
    // strip leading spaces
    while (rval && rval[0] == ' ')
        ++rval;
    return rval;
}

char * INI_FILE::ReadString ()
////////////////////////////////////////////////////////////////////////////////
// This function returns the remainder of the entry for the current variable.				     
////////////////////////////////////////////////////////////////////////////////
{
   char *p = l;
   if (p != nullptr)
   {
       l = nullptr;
       LastError = INI_RET_OK;
       return stripSpaces(p);
   }
    LastError = INI_RET_NOVALUE;
    return INI_EMPTY_WORD;
}

char * INI_FILE::ReadVariable()
////////////////////////////////////////////////////////////////////////////////
// This function returns the name of the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return stripSpaces(VariableName);
}

char * INI_FILE::ReadSection()
////////////////////////////////////////////////////////////////////////////////
// This function returns the name of the current section.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return SectionTitle;
}


void INI_FILE::Open ()
////////////////////////////////////////////////////////////////////////////////
// This function opens the ini file.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   LastError = INI_RET_OK;
   *SectionTitle = 0;
   *VariableName = 0;
#if 0
   if ((IniFile = fopen (FileName, "r+")) == NULL)
   {
      if (Access == INI_CREATE)
         if ((IniFile = fopen (FileName, "w+")) != NULL) return;
      LastError = INI_RET_IOERR;
   }
#else
   switch ( Access )
   {
	   case  INI_CREATE :
			if ((IniFile = fopen (FileName, "a+")) == NULL)
			{
				LastError = INI_RET_IOERR;
			}
			return;

	   case  INI_NOCREATE :

			if ((IniFile = fopen (FileName, "r+")) == NULL)
			{
				LastError = INI_RET_IOERR;
			}
			return;

	   case  INI_READ_ONLY :

			if ((IniFile = fopen (FileName, "r")) == NULL)
			{
				LastError = INI_RET_IOERR;
			}
			return;

	   default :

			LastError = INI_RET_IOERR;
			return;

   }

#endif
}

char * INI_FILE::StripString (char *str)
////////////////////////////////////////////////////////////////////////////////
// This function strips a string from comments, tabs and new line characters.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char   *p;

   if (str [strlen (str) - 1] == '\n')
      str [strlen (str) - 1] = 0;                     // clear \n character
   p = str;

   // Comment mark only applies if it is the first character of the line
   if (*p == INI_COMMENT_MARK) 
   {
       Comment = p+1;
       *p = 0;             // clear the comments
   }
   while (*p)
   {
      if (*p == INI_TAB_MARK)  *p = 32;            // clear the tabs
      p++;
   }
   return str;
}

INI_FILE& INI_FILE::Seek (const char *section, const char *variable, INI_SYSTEM mode)
////////////////////////////////////////////////////////////////////////////////
// This function seeks a section and variable and makes them current.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char   *p, *q;
   Comment = NULL;

   if (mode == INI_RESET)
   {
      fseek (IniFile, 0, SEEK_SET);              // start from file's origin
      LastError = INI_RET_OK;
      return *this;
   }   
   if (!section && mode != INI_NEXT)
      goto sectfound;                            // no section change if NULL
   if (!*SectionTitle || mode == INI_NEXT ||
       strcmp(SectionTitle, section))            // skip some work if possible
   {                                             // search for section
      int sectlen = 0;
      if (section)
         sectlen = strlen(section); 
      if (mode != INI_NEXT || !SectionTitle || !*SectionTitle)
         fseek (IniFile, 0, SEEK_SET);           // start from file's origin
      else   
         if (*SectionTitle)
            fsetpos (IniFile, &SectionPosition); // locate at beginning of current section

      while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
         if ((p = strchr (StripString(LineBuffer), INI_SECTION_MARK)) == LineBuffer &&
             (q = strrchr (LineBuffer, INI_SECTION_EMARK)) != NULL &&        
             (mode == INI_NEXT ||
             !strncasecmp (p + 1, section, (sectlen > q - p - 1) ? sectlen : q-p-1))) 
         {
            fgetpos (IniFile, &SectionPosition); // save section position
            if (mode != INI_NEXT)
               strcpy(SectionTitle, (char *)section);
            else
            {
               *q = 0;
               strcpy(SectionTitle, p+1);
            }   
            goto sectfound;
         }
      LastError = INI_RET_NOSECTION;                 // section seek failed!
      return *this;
   }
   else
      fsetpos (IniFile, &SectionPosition);       // locate at beginning

sectfound:                                       // section found!

   if (mode == INI_NOLOAD)                      // leave if seek sect. only
   {
      LastError = INI_RET_OK;
      return *this;
   }
   while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile)
          && strchr (StripString(LineBuffer), INI_SECTION_MARK) != LineBuffer)
   {
      strcpy (MirrorBuffer, LineBuffer);              // save line before bust
      if ((p = strtok_r (LineBuffer, Delimit, &l)) != NULL &&
           (!variable || !strcasecmp (p, variable)))      // any or a given var?
      {
         LastError = INI_RET_OK;                          // next variable loaded
         strcpy (VariableName, p);                    // var name memorized
         return *this;
      }
    }
   LastError = INI_RET_NOVARIABLE;                        // seek failed!
   return *this;
}

