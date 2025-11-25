////////////////////////////////////////////////////////////////////////////////
//  INI File Management
//  Created by Todor Petrov long time ago, but reviewed October'2003
////////////////////////////////////////////////////////////////////////////////

#ifndef INI_H
#define INI_H
#include <stdio.h>


// This enum defines the error codes the INI_FILE class returns.
enum INI_RET                
{
   // Operation successful!
   INI_RET_OK,              

   // Section not found.
   INI_RET_NOSECTION,    

   // Variable not found in the current section.
   INI_RET_NOVARIABLE,                 

   // No more values left to read.
   INI_RET_NOVALUE,                

   // Input/output error.
   INI_RET_IOERR       
};

// This enum defines the INI_FILE class access options.
enum INI_ACCESS                        
{                                      
   // Don't create a file if it doesn't exist.
   INI_NOCREATE,        

   // Create a file if it doesn't exist.
   INI_CREATE,

   // open the file read only; no writing allowed
   INI_READ_ONLY

};

// This enum defines some INI_FILE class seek options intended mainly for internal use.
enum INI_SYSTEM   
{
   // Don't load a variable at seek time.
   INI_NOLOAD,                         

   // Load the variable at seek time.
   INI_LOAD,   

    
   INI_RESET,                          

   // Go to seek in the next section.
   INI_NEXT                     
};

// Maximum length in characters of an INI file line. See class INI_FILE.
#define INI_STRING_LENGTH 1024

// Maximum number of different delimiters supported at INI file read. See class INI_FILE.
#define INI_DELIMIT_LENGTH 27      


class INI_FILE
{
   // A pointer to the file access structure.
   FILE *IniFile;
   

   fpos_t SectionPosition;

   // A pointer to the file name.
   char *FileName;
   
   // The title of the current section.
   char SectionTitle [INI_STRING_LENGTH];
   
   // The name of the current variable.
   char VariableName [INI_STRING_LENGTH];
   
   // The last line read or written;
   char LineBuffer [INI_STRING_LENGTH];
   
   // A spare buffer.
   char MirrorBuffer [INI_STRING_LENGTH];
   
    
   char Delimit [INI_DELIMIT_LENGTH];
   
   // File access options.
   INI_ACCESS Access;

   // The execution status of the last operation.
   INI_RET            LastError;

   // The last line comment pointer in LineBuffer;
   char* Comment;

   // The pointer that points to the last found string of strtok_r;
   char* l;


	       
   void DeleteBlock (fpos_t startpos, fpos_t endpos);
   
	       
   void InsertBlock (char * block, fpos_t position);

	       
   char* TmpFilename (char *buff, char *orgname);

	       
   char* StripString (char *str);
   
	       
   char* ReadWord ();
   

public:

   // The execution status of the last operation.
   INI_RET            Error( void )  
   {
	   return LastError;
   }

	       
   INI_FILE (const char * filename, INI_ACCESS access = INI_CREATE);
   
   // This is the destructor. It closes the INI file.
   ~INI_FILE ();

	       
   void Open();

   // This function closes the INI file.
   void Close ();
   
	       
   void Delimiters(const char *delimiters);

	       
   INI_FILE& Seek (const char *section  = NULL, const char *variable = NULL,
                   INI_SYSTEM mode = INI_LOAD);

	       
   INI_FILE& Delete(const char *section, const char *variable = NULL);

	       
   INI_FILE& Create(const char *section, const char *variable = NULL, 
                    const char *value = NULL);


	       
   INI_FILE& PushFront (const char *section, const char *variable = NULL, 
                     const char *value = NULL);


	       
   unsigned ReadUnsigned ();


	       
   char *ReadString ();

	       
   char *ReadVariable();

	       
   char *ReadSection ();

	       
   INI_FILE& AppendBlankLine ();

	       
   INI_FILE& PushFrontBlankLine ();


	       
   char *ReadComment ();

	       
   INI_FILE& AppendComment (const char *comment);
};

#endif
