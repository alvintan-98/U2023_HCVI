////////////////////////////////////////////////////////////////////////////////
//
//  Common Functions used in EVXA and Unison
//
//  Created by Jim Panopulos, Feb 2012
//
//
//  NO UNISON SOFTWARE DEPENDENT STRUCTURES IN THIS FILE OR LIBRARY
//
//
////////////////////////////////////////////////////////////////////////////////


#include <mtp_common.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <pwd.h>
#include <errno.h>
#include <unistd.h>

#include <string>
#include <cstring>
#include <cstdlib>

// Copy the INI_FILE class here.  Also in /vobs/sys/idrivers_util.
// This is for evxa use and should be isolated from the rest of the system software.
// No system libraries should be linnked with evxa executables.

/*----------------------------- Definitions: -------------------------------*/
const char         EVX_INI_SECTION_MARK  = '[';
const char         EVX_INI_SECTION_EMARK = ']';
const char         EVX_INI_COMMENT_MARK  = ';';
const char         EVX_INI_TAB_MARK      = 9;
      char         EVX_INI_EMPTY_WORD [] = ""; // Used in ReadWord as non-const
const char * const EVX_INI_SEPARATORS    = " =,";


/*------------------------------- Methods: ---------------------------------*/

EVX_INI_FILE::EVX_INI_FILE (const char * filename, EVX_INI_ACCESS access)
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

   Delimiters(EVX_INI_SEPARATORS);
   Open();
}

void EVX_INI_FILE::Close ()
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

EVX_INI_FILE::~EVX_INI_FILE ()
////////////////////////////////////////////////////////////////////////////////
// This is the ini file object destructor.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   Close();

   if ( FileName != NULL )  delete [] FileName;
}

void EVX_INI_FILE::Delimiters(const char *delimiters)
////////////////////////////////////////////////////////////////////////////////
// This function changed the current token delimiters for reading.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   strncpy (Delimit, delimiters, EVX_INI_DELIMIT_LENGTH);
   Delimit[EVX_INI_DELIMIT_LENGTH - 1] = 0;
}

int EVX_INI_FILE::ReadInt ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next integer value for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return atoi(ReadWord());
}


char * EVX_INI_FILE::ReadString ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next string value for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return ReadWord();
}

char * EVX_INI_FILE::ReadVariable()
////////////////////////////////////////////////////////////////////////////////
// This function returns the name of the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   return VariableName;
}


void EVX_INI_FILE::Open ()
////////////////////////////////////////////////////////////////////////////////
// This function opens the ini file.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   LastError = EVX_INI_RET_OK;
   *SectionTitle = 0;
#if 0
   if ((IniFile = fopen (FileName, "r+")) == NULL)
   {
      if (Access == EVX_INI_CREATE)
         if ((IniFile = fopen (FileName, "w+")) != NULL) return;
      LastError = EVX_INI_RET_IOERR;
   }
#else
   switch ( Access )
   {
	   case  EVX_INI_CREATE :

			if ((IniFile = fopen (FileName, "w+")) == NULL)
			{
				LastError = EVX_INI_RET_IOERR;
			}
			return;

	   case  EVX_INI_NOCREATE :

			if ((IniFile = fopen (FileName, "r+")) == NULL)
			{
				LastError = EVX_INI_RET_IOERR;
			}
			return;

	   case  EVX_INI_READ_ONLY :

			if ((IniFile = fopen (FileName, "r")) == NULL)
			{
				LastError = EVX_INI_RET_IOERR;
			}
			return;

	   default :

			LastError = EVX_INI_RET_IOERR;
			return;

   }

#endif
}

char * EVX_INI_FILE::StripString (char *str)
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
      if (*p == EVX_INI_COMMENT_MARK) *p = 0;             // clear the comments
      else
      {
         if (*p == EVX_INI_TAB_MARK)  *p = 32;            // clear the tabs
         p++;
      }
   return str;
}

EVX_INI_FILE& EVX_INI_FILE::Seek (const char *section, const char *variable, EVX_INI_SYSTEM mode)
////////////////////////////////////////////////////////////////////////////////
// This function seeks a section and variable and makes them current.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char   *p, *q;
   int     sectlen;

   if (mode == EVX_INI_RESET)
   {
      fseek (IniFile, 0, SEEK_SET);              // start from file's origin
      LastError = EVX_INI_RET_OK;
      return *this;
   }   
   if (!section && mode != EVX_INI_NEXT)
      goto sectfound;                            // no section change if NULL
   if (!*SectionTitle || mode == EVX_INI_NEXT ||
       strcmp(SectionTitle, section))            // skip some work if possible
   {                                             // search for section
      if (section)
         sectlen = strlen(section); 
      if (mode != EVX_INI_NEXT)
         fseek (IniFile, 0, SEEK_SET);           // start from file's origin
      else   
         if (*SectionTitle)
            fsetpos (IniFile, &SectionPosition); // locate at beginning of current section
      while (fgets (LineBuffer, EVX_INI_STRING_LENGTH, IniFile))
         if ((p = strchr (StripString(LineBuffer), EVX_INI_SECTION_MARK)) != NULL &&
             (q = strrchr (LineBuffer, EVX_INI_SECTION_EMARK)) != NULL &&        
             (mode == EVX_INI_NEXT ||
             !strncasecmp (p + 1, section, (sectlen > q - p - 1) ? sectlen : q-p-1))) 
         {
            fgetpos (IniFile, &SectionPosition); // save section position
            if (mode != EVX_INI_NEXT)
               strcpy(SectionTitle, (char *)section);
            else
            {
               *q = 0;
               strcpy(SectionTitle, p+1);
            }   
            goto sectfound;
         }
      LastError = EVX_INI_RET_NOSECTION;                 // section seek failed!
      return *this;
   }
   else
      fsetpos (IniFile, &SectionPosition);       // locate at beginning

sectfound:                                       // section found!

   if (mode == EVX_INI_NOLOAD)                      // leave if seek sect. only
   {
      LastError = EVX_INI_RET_OK;
      return *this;
   }
   while (fgets (LineBuffer, EVX_INI_STRING_LENGTH, IniFile)
          && strchr (StripString(LineBuffer), EVX_INI_SECTION_MARK) == NULL)
   {
      strcpy (MirrorBuffer, LineBuffer);              // save line before bust
      if ((p = strtok_r (LineBuffer, Delimit, &m_lasts)) != NULL &&
           (!variable || !strcasecmp (p, variable)))      // any or a given var?
      {
         LastError = EVX_INI_RET_OK;                          // next variable loaded
         strcpy (VariableName, p);                    // var name memorized
                                 return *this;
      }
         }
   LastError = EVX_INI_RET_NOVARIABLE;                        // seek failed!
   return *this;
}

char * EVX_INI_FILE::ReadWord ()
////////////////////////////////////////////////////////////////////////////////
// This function reads the next string word (token) for the current variable.
// See the documentation in the header file or the automanual.				     
////////////////////////////////////////////////////////////////////////////////
{
   char *p;

   if ((p = strtok_r (NULL, Delimit, &m_lasts)) != NULL)
   {
      LastError = EVX_INI_RET_OK;
      return p;
   }
   LastError = EVX_INI_RET_NOVALUE;
   return EVX_INI_EMPTY_WORD;
}


/*------------------------------- END Methods: ---------------------------------*/

////////////////////////////////////////////////////////////////////////////////
// check if tester_name exists in /opt/ltx/testers and if so that's the path.
// if not then check if it's in the user's home dir as a synchro_sim.
// return true if a path to the tester is found.
////////////////////////////////////////////////////////////////////////////////
static bool GetTesterDirPath(const std::string &tester_name, std::string &path)
{
    bool result = false;
    path.clear();
    
    std::string tpath("/opt/ltx/testers/");
    tpath.append(tester_name);
    DIR *dir = opendir(tpath.c_str());
    if (NULL != dir)
    {
	path = tpath;
	result = true;
	closedir(dir);
    }
    else
    {
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *pw;

        rc = getpwuid_r(::getuid(), &password, buf_passw, 1024, &pw);

        if (pw == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
	else
        {
	    tpath = pw->pw_dir;
	    tpath.append("/synchro_sim/");
	    tpath.append(tester_name);
	    dir = opendir(tpath.c_str());
	    if (NULL != dir)
	    {
		path = tpath;
		result = true;
		closedir(dir);
	    }
	}
    }
    return result;
}


////////////////////////////////////////////////////////////////////////////////
// This function returns the infrastructure type and variation 
// from the unison_config file.  Returns true if the infrastructure
// section is found in the file.
////////////////////////////////////////////////////////////////////////////////
bool EVXGetConfigInfrastructure(const std::string &tester_name, std::string &type, std::string &variation)
{
    bool result = false;
    const char	*unisonPwrupDir = "/unison_pwrup/unison_config";
    const char	*pwrupDir   	= "/pwrup/unison_config";

    std::string configPath;
    std::string unisonConfigPath;

    type.clear();
    variation.clear();

    bool result2 = GetTesterDirPath(tester_name, configPath);
    if (false == result2)
	return result2;

    unisonConfigPath = configPath;
    configPath.append(pwrupDir);
    unisonConfigPath.append(unisonPwrupDir);
    
    if ( access( unisonConfigPath.c_str(), R_OK ) == 0 )
    {
	configPath = unisonConfigPath;
    }

    EVX_INI_FILE  configIni( configPath.c_str(), EVX_INI_READ_ONLY );
    if ( configIni.Error() == EVX_INI_RET_OK )
    {
	configIni.Seek( "infrastructure", NULL, EVX_INI_NOLOAD );
	if ( configIni.Error() == EVX_INI_RET_OK )
	{
	    result = true;
	    
	    int num_vars = 2;
	    for (int ii=0; ii<num_vars; ii++) 
	    {
		configIni.Seek(NULL, NULL, EVX_INI_LOAD);
		std::string temp = configIni.ReadVariable();
		if (configIni.Error() == EVX_INI_RET_OK)
		{
		    if (temp.compare("type") == 0)
		    {
			type = configIni.ReadString();
		    }
		    else if (temp.compare("variation") == 0)
		    {
			variation = configIni.ReadString();
		    }
		}
	    }
	}
    }
    return result;
}


