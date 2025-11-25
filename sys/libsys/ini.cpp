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

#include "dev/ini.h"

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


unsigned INI_FILE::ReadUnsigned ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next iunsigned nteger value for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return atoi(ReadWord());
}


char * INI_FILE::ReadString ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next string value for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return ReadWord();
}

char * INI_FILE::ReadVariable()
////////////////////////////////////////////////////////////////////////////////
// This function returns the name of the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return VariableName;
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
   while (*p)
      if (*p == INI_COMMENT_MARK) 
	  {
		  Comment = p+1;
		  *p = 0;             // clear the comments
	  }
      else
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
      if (mode != INI_NEXT)
         fseek (IniFile, 0, SEEK_SET);           // start from file's origin
      else   
         if (*SectionTitle)
            fsetpos (IniFile, &SectionPosition); // locate at beginning of current section
      while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
         if ((p = strchr (StripString(LineBuffer), INI_SECTION_MARK)) != NULL &&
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
          && strchr (StripString(LineBuffer), INI_SECTION_MARK) == NULL)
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

char * INI_FILE::TmpFilename (char *buff, char *orgname)
////////////////////////////////////////////////////////////////////////////////
// This function produces a temporary file name for a given file.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
	size_t pos = strlen(orgname)-1;
	strcpy (buff, orgname);

	if(orgname[pos] != '$') 
		buff[pos] = '$';
	else
		buff[pos] = '#';

	return buff;
}

void INI_FILE::DeleteBlock (fpos_t startpos, fpos_t endpos)
////////////////////////////////////////////////////////////////////////////////
// This function deletes a block of bytes between two positions in the file.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   fpos_t pos;
   FILE  *tmpfile;
   char   tmpname[PATH_MAX]={0};
                                                 // open temporary file
   if ((tmpfile = fopen (TmpFilename(tmpname, FileName), "w")) == NULL)
   {
      LastError = INI_RET_IOERR;
      return;
   }
   errno = 0;                                    // clear error flag
   fseek (IniFile, 0, SEEK_SET);                 // rewind ini file
                                                                                                                                                                                                 // copy ini file to tmp file
                                                                                                                                                                                                 // except the block
   while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
   {
      fgetpos (IniFile, &pos);
      if (pos.__pos <= startpos.__pos || pos.__pos > endpos.__pos)
         fputs (LineBuffer, tmpfile);
   }
   fclose (tmpfile);                             // close tmp file
   Close ();                                     // close ini file
   if (errno)
   {
      Open ();                                   // open the old ini file
      remove (tmpname);                          // delete the tmp file
      LastError = INI_RET_IOERR;                     // deletion failed!
      return;
   }
   remove (FileName);                            // delete old ini file
   rename (tmpname, FileName);                   // rename the tmp file
   Open ();                                      // open the new ini file
}

void INI_FILE::InsertBlock (char *block, fpos_t position)
////////////////////////////////////////////////////////////////////////////////
// This function inserts a block at the given file position.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   fpos_t pos;
   FILE  *tmpfile;
   char   tmpname[PATH_MAX]={0};
   struct stat buff;
                                                 // open temporary file
   if ((tmpfile = fopen (TmpFilename(tmpname, FileName), "w")) == NULL)
   {
      LastError = INI_RET_IOERR;
      return;
   }
   errno = 0;                                    // clear error flag
   fseek (IniFile, 0, SEEK_SET);                 // rewind ini file
                                                                                                                                                                                                 // copy ini file to tmp file
   if (((fstat(fileno(IniFile), &buff)) ? 0: buff.st_size)) // if file not empty:
   {
	   if (position.__pos == 0)
		   fputs (block, tmpfile);              // insert the block

       while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
	   {
		 fputs (LineBuffer, tmpfile);
		 fgetpos (IniFile, &pos);
		 if (pos.__pos == position.__pos)
			fputs (block, tmpfile);              // insert the block
	   }
   }
   else
      fputs (block, tmpfile);                    // paste directly if empty
   fclose (tmpfile);                             // close tmp file
   Close ();                                     // close ini file
   if (errno)
   {
      Open ();                                   // open the old ini file
      remove (tmpname);                          // delete the tmp file
      LastError = INI_RET_IOERR;                     // deletion failed!
      return;
   }
   remove (FileName);                            // delete old ini file
   rename (tmpname, FileName);                   // rename the tmp file
   Open ();                                      // open the new ini file
}

INI_FILE& INI_FILE::Delete(const char *section, const char *variable)
////////////////////////////////////////////////////////////////////////////////
// This function deletes a variable or section.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char   *p;
   int     start_found, bufflen;
   fpos_t  startpos,
           endpos;

   fseek (IniFile, 0, SEEK_SET);                 // start from file's origin
   start_found = 0;
   while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
   {
      bufflen = strlen(LineBuffer);
                                                 // search for the section
      if ((p = strchr (StripString(LineBuffer), INI_SECTION_MARK)) != NULL)
      {
         if (start_found)                        // look for start or end?
         {
            fgetpos (IniFile, &endpos);          // memorize the end position
            endpos.__pos -= bufflen;                   // unwind the next sect's length
            goto sectfound;
         }
         if (strstr (p + 1, section))            // if section found:
         {
            fgetpos (IniFile, &startpos);        // memorize the start position
            SectionPosition = startpos;
            startpos.__pos -= bufflen;                 // unwind this sect.'s length
            start_found = 1;                     // keep looking for next sect
         }
      }
   }    
   if (start_found)                              // if it's the last section
      fgetpos (IniFile, &endpos);                // get the end position
   else
   {
      LastError = INI_RET_NOSECTION;                 // section seek failed!
      return *this;
   }

sectfound:                                       // section located&measured!

   if (variable)                                 // if necessary,
   {                                             // search for a variable
      fsetpos (IniFile, &SectionPosition);
      while (fgets (LineBuffer, INI_STRING_LENGTH, IniFile))
      {
         bufflen = strlen(LineBuffer);
         if (strchr (StripString(LineBuffer), INI_SECTION_MARK)) break;
         if ((p = strtok_r (LineBuffer, Delimit, &l)) != NULL
            && !strcmp (p, variable))
         {
            fgetpos (IniFile, &endpos);            // memorize the end pos
            startpos.__pos = endpos.__pos - bufflen;           // memorize the start pos
            goto delblock;
         }              
      }		        
      LastError = INI_RET_NOVARIABLE;
      return *this;
    }
delblock:                                          // delete the block finally
    DeleteBlock (startpos, endpos);
    return *this;
}

INI_FILE& INI_FILE::Create(const char *section, const char *variable, const char *value)
////////////////////////////////////////////////////////////////////////////////
// This function creates a section and a variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   fpos_t currpos;
   char   buff [INI_STRING_LENGTH];

   Delete (section, variable);                    // delete if exists
   if (LastError == INI_RET_IOERR)                    // i/o problems?
      return *this;

   Seek (section, NULL, INI_NOLOAD);              // locate at right place
   if (LastError == INI_RET_IOERR)                    // i/o problems?
      return *this;

   fgetpos (IniFile, &currpos);                   // get file position

   if (LastError == INI_RET_NOSECTION)                // create section
   {
      sprintf (buff, "%c%s%c\n", INI_SECTION_MARK, section, INI_SECTION_EMARK);
      InsertBlock (buff, currpos);                // insert section
      if (LastError == INI_RET_IOERR)                 // i/o problems?
         return *this;
      if (!variable)
         return *this;                            // nothing else to create
      Seek (section, NULL, INI_NOLOAD);           // locate at the new section
      if (LastError == INI_RET_IOERR)                 // i/o problems?
         return *this;
      fgetpos (IniFile, &currpos);                // get file position
   }

   if (variable)                                                                                                                           // create variable
   {
      sprintf (buff, "%s=%s\n", variable, (value) ? value : INI_EMPTY_WORD);
               InsertBlock (buff, currpos);
      if (LastError == INI_RET_IOERR)                 // i/o problems?
         return *this;
      Seek (section, variable);                   // locate at the new variable
   }
   return *this;
}


INI_FILE& INI_FILE::PushFront (const char *section, const char *variable, const char *value)
////////////////////////////////////////////////////////////////////////////////
// This function nserts at beginning a section and/or a variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
	if (!section)
		return *this;

	fpos_t currpos;
	char   buff[INI_STRING_LENGTH];

	Delete(section);                                  // delete if exists
	if (LastError == INI_RET_IOERR)                    // i/o problems?
		return *this;

	Seek(section, NULL, INI_RESET);              // locate at right place
	if (LastError == INI_RET_IOERR)                    // i/o problems?
		return *this;

	fgetpos(IniFile, &currpos);                   // get file position

	sprintf(buff, "%c%s%c\n", INI_SECTION_MARK, section, INI_SECTION_EMARK);
	InsertBlock(buff, currpos);                // insert section
	if (LastError == INI_RET_IOERR)                 // i/o problems?
		return *this;

	if (!variable) 
		return *this;                            // nothing else to create

	Seek(section, NULL, INI_NOLOAD);           // locate at the new section
	if (LastError == INI_RET_IOERR)                 // i/o problems?
		return *this;
	fgetpos(IniFile, &currpos);                // get file position

	sprintf(buff, "%s=%s\n", variable, (value) ? value : INI_EMPTY_WORD);
	InsertBlock(buff, currpos);
	if (LastError == INI_RET_IOERR)                 // i/o problems?
		return *this;
	Seek(section, variable);                   // locate at the new variable

	LastError = INI_RET_OK;
	return *this;
}

char * INI_FILE::ReadWord ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next string word (token) for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char *p;

   if ((p = strtok_r (NULL, Delimit, &l)) != NULL)
   {
      LastError = INI_RET_OK;
      return p;
   }
   LastError = INI_RET_NOVALUE;
   return INI_EMPTY_WORD;
}


char * INI_FILE::ReadComment ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the comment for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
	return (Comment && (LastError == INI_RET_OK || LastError == INI_RET_NOVALUE)) ? Comment : INI_EMPTY_WORD;
}

INI_FILE& INI_FILE::AppendComment (const char *comment)
////////////////////////////////////////////////////////////////////////////////
// This function appends a comment.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
	fseek (IniFile, 0, SEEK_END);               // go to the end of the file
	*SectionTitle = 0;                          // mark the current section as unknown

   if (comment)                                                                                                                           // create variable
   {
      errno = 0;                                  // clear error flag
      fprintf (IniFile, ";%s\n", comment);
      if (errno)
      {
         LastError = INI_RET_IOERR;                   // append failed!
         return *this;
      }
   }
   fflush (IniFile);                              // SEEk_END might fail otherwise
   LastError = INI_RET_OK;
   return *this;
}

INI_FILE& INI_FILE::AppendBlankLine ()
////////////////////////////////////////////////////////////////////////////////
// This function add blank line to the end
////////////////////////////////////////////////////////////////////////////////
{
	fseek (IniFile, 0, SEEK_END);				// go to the end of the file
	*SectionTitle = 0;							// mark the current section as unknown

	errno = 0;									// clear error flag
	fprintf (IniFile, "\n");
	if (errno) {
		LastError = INI_RET_IOERR;					 // append failed!
		return *this;
	}
	fflush (IniFile);							   // SEEk_END might fail otherwise
	LastError = INI_RET_OK;
	return *this;
}

INI_FILE& INI_FILE::PushFrontBlankLine ()
////////////////////////////////////////////////////////////////////////////////
// This function add blank line at the beginning
////////////////////////////////////////////////////////////////////////////////
{
	fpos_t currpos;
	char   buff [INI_STRING_LENGTH];

	rewind (IniFile);							// go to the  beginning of the file
	*SectionTitle = 0;							// mark the current section as unknown

	fgetpos(IniFile, &currpos);                   // get file position

	sprintf(buff, "\n");
	InsertBlock(buff, currpos);                		// insert new line
	if (LastError == INI_RET_IOERR)                 // i/o problems?
		return *this;

	fflush (IniFile);							   // SEEk_END might fail otherwise
	LastError = INI_RET_OK;
	return *this;
}


