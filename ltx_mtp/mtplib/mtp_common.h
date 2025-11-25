////////////////////////////////////////////////////////////////////////////////
//  EVXA and Unison Common Functions
//  Created by Jim Panopulos Feb 2012
//
//  NO SYSTEM SOFTWARE DEPENDENT STRUCTURES IN THIS FILE OR LIBRARY
//
////////////////////////////////////////////////////////////////////////////////

#ifndef MTP_COMMON_H
#define MTP_COMMON_H

#include <string>

// Copy the INI_FILE class here.  Also in /vobs/sys/idrivers_util.
// This is for evxa use and should be isolated from the rest of the system software.
// No system libraries should be linnked with evxa executables.

// This enum defines the error codes the EVX_INI_FILE class returns.
enum EVX_INI_RET                
{
   /// Operation successful!
   EVX_INI_RET_OK,              

   /// Section not found.
   EVX_INI_RET_NOSECTION,    

   /// Variable not found in the current section.
   EVX_INI_RET_NOVARIABLE,                 

   /// No more values left to read.
   EVX_INI_RET_NOVALUE,                

   /// Input/output error.
   EVX_INI_RET_IOERR       
};

/// This enum defines the EVX_INI_FILE class access options.
enum EVX_INI_ACCESS                        
{                                      
   /// Don't create a file if it doesn't exist.
   EVX_INI_NOCREATE,        

   /// Create a file if it doesn't exist.
   EVX_INI_CREATE,

   /// open the file read only; no writing allowed
   EVX_INI_READ_ONLY

};

/// This enum defines some EVX_INI_FILE class seek options intended mainly for internal use.
enum EVX_INI_SYSTEM   
{
   /// Don't load a variable at seek time.
   EVX_INI_NOLOAD,                         

   /// Load the variable at seek time.
   EVX_INI_LOAD,   

   /** Reset the file pointer before seek start, i.e. always seek from 
       the beginning.
   */    
   EVX_INI_RESET,                          

   /// Go to seek in the next section.
   EVX_INI_NEXT                     
};

/// Maximum length in characters of an INI file line. See class EVX_INI_FILE.
#define EVX_INI_STRING_LENGTH 1024

/// Maximum number of different delimiters supported at INI file read. See class EVX_INI_FILE.
#define EVX_INI_DELIMIT_LENGTH 27      

/** This class implements an INI file. This is a popular text file format, in 
    which the information is classified in sections and each record in a section
    is referred to as variable. The class supports basic operations such as
    seek, write, read, and delete.
    More details on the file format:
    
    - The section titles in the file must be in brackets (e.g. [My Tytle]").
      Whitespace characters are allowed in the section title.
    
    - By default, the variable notation can be as follows:

                 Var1 = 10, 20

                 Var2 10.00 20.00

                 Var3, Ten, Two

      Whitespaces are NOT allowed in the variable name with the default set
      of delimiters. User-defined delimiters are supported as well.
      
    - Multiple values are allowed per variable (e.g."Var = 10, 20, 30").
      Each call of a <Read*> method will return the next value in the order from
      left to right.

    - Semicolon (';') defines a comment until the end of the line. Any comments
      will be ignored at read, but may be deleted at write.
      
    - Blank lines will be ignored.
    
    Usage examples:
   
    EVX_INI_FILE ini ("myfile.ini");

    ini.Create("Sect1", "var1", "string1").WriteString("string2");

    ini.Create("Sect1", "var2").WriteInt(-2000000000).WriteUnsigned(0xffffffff);

    ini.Create("Sect1", "var3").WriteFloat(3.141592653);

    ini.WriteDouble(-30.123456789e-108);

    ini.Seek("Sect1", "var1");

    printf("%s %s\n", ini.ReadString(), ini.ReadString());

    ini.Seek("Sect1", "var3");

    printf("%f %.15e\n", ini.ReadFloat(), ini.ReadDouble());

    ini.Seek();

    // The variables get written in a reverse order so we are now at var2.

    printf("%s %d %u\n", ini.ReadVariable(), ini.ReadInt(), ini.ReadUnsigned());
   
   ini.Delete("Sect1", "var2");

   ini.Delete("Sect1");
*/
class EVX_INI_FILE
{
   /// A pointer to the file access structure.
   FILE *IniFile;
   
   /** The position in the file of the beginning of the first record in the
       current section.
   */
   fpos_t SectionPosition;

   /// A pointer to the file name.
   char *FileName;
   
   /// A pointer to the last found substring by strtok_r
   char* m_lasts;
   
   /// The title of the current section.
   char SectionTitle [EVX_INI_STRING_LENGTH];
   
   /// The name of the current variable.
   char VariableName [EVX_INI_STRING_LENGTH];
   
   /// The last line read or written;
   char LineBuffer [EVX_INI_STRING_LENGTH];
   
   /// A spare buffer.
   char MirrorBuffer [EVX_INI_STRING_LENGTH];
   
   /** A string of all delimiters currently used to separate the tokens as 
       for the strtok_r function.
   */    
   char Delimit [EVX_INI_DELIMIT_LENGTH];
   
   /// File access options.
   EVX_INI_ACCESS Access;

   /// The execution status of the last operation.
   EVX_INI_RET            LastError;

   /** This function strips the comments and removes the tab and the new-line
       characters from the given string. The result is returned in the same 
       string location.
   */	       
   char* StripString (char *str);
   
   /** This function returns the next token of the current variable record in the 
       current section. The Delimit attribute is used to define the delimiters
       for token separation.
       It can be used only after Seek or Create where a variable name has been 
       specified.
       The execution status is returned through the Error attribute.
       @return A pointer to the next token of the current variable record and
               EVX_INI_RET_OK in the Error attribute on success.
               A pointer to an empty string and EVX_INI_RET_NOVALUE in the Error 
	       attribute if no more tokes are left to read.
   */	       
   char* ReadWord ();
   

public:

   /// The execution status of the last operation.
   EVX_INI_RET            Error( void )  
   {
	   return LastError;
   }

   /** This is the constructor. It saves the file name and the access option,
       initializes the token delimiters to their defaults (" =,") and
       opens the file.
       @param filename The full name of the INI file.
       @param access   The file access option.
       @return The execution status is returned through the Error attribute and
               the possible results are as in the Open member function.
       @see Open, EVX_INI_ACCESS	       
   */	       
   EVX_INI_FILE (const char * filename, EVX_INI_ACCESS access = EVX_INI_CREATE);
   
   /// This is the destructor. It closes the INI file.
   ~EVX_INI_FILE ();

   /** This function opens the specified INI file. The file name is taken from
       the FileName attribute. Such file will be created if doesn't exist and 
       the Access attribute is set to EVX_INI_CREATE. The execution status is 
       returned through the Error attribute.
       @return EVX_INI_RET_OK - on success.
               EVX_INI_RET_IOERR - if the file doesn't exist and EVX_INI_NOCREATE 
	       access has been specified, or if an I/O error has occurred.
   */	       
   void Open();

   /// This function closes the INI file.
   void Close ();
   
   /** This function changes the current delimiters used for token separation
       at read.
       @param delimiters A string of delimeters as required by the strtok_r
                         function. Up to EVX_INI_DELIMIT_LENGTH-1 delimiters can be
			 used at a time.
   */	       
   void Delimiters(const char *delimiters);

   /** This function finds the specified section and variable (if not omitted) 
       and allows for the next token to be subsequently read. The search is 
       case-sensitive.
       Seek(<section>, NULL) will position the file at the first variable 
       in a section. 
       Seek(NULL, NULL) will position the file at the next variable in 
       the current section.
       The ReadVariable method can be used to read the name of the current
       variable if it's unknown.
       @param section  A section name.
       @param variable Name of a variable in the section.
       @param mode     Seek mode for internal use.
       @return A reference to the current object. The execution status is 
               returned through the Error attribute - EVX_INI_RET_OK on success,
	       EVX_INI_RET_IOERR in case of an I/O error, EVX_INI_RET_NOSECTION if
	       the given section has not been found, or EVX_INI_RET_NOVARIABLE
	       if no variable to read has been found at the given position. 
       @see ReadVariable, ReadSection	       
   */	       
   EVX_INI_FILE& Seek (const char *section  = NULL, const char *variable = NULL,
                   EVX_INI_SYSTEM mode = EVX_INI_LOAD);


   /** This function appends the current variable with a float value. The
       new value will be separated from the previous ones with a comma.
       It can be used only after Seek or Create where a variable name has been 
       specified.
       @param value A value to append to the current variable.
       @return A reference to the current object. The execution status is 
               returned through the Error attribute and the possible results 
	       are as in the WriteWord member function.
       @see WriteWord
   */	      
 

   /** This function reads the next integer value associated with the current 
       variable. The current set of delimiters is used to identify the end of
       the token representing the value to read.
       It can be used only after Seek or Create where a variable name has been 
       specified.
       @return An integer value. The execution status is returned through the 
       Error attribute and the possible results are as in the ReadWord member 
       function.
       @see ReadWord
   */	       
   int ReadInt ();

   /** This function reads the next unsigned integer value associated with the 
       current variable. The current set of delimiters is used to identify the 
       end of the token representing the value to read.
       It can be used only after Seek or Create where a variable name has been 
       specified.
       @return An unsigned integer value. The execution status is returned 
       through the Error attribute and the possible results are as in the 
       ReadWord member function.
       @see ReadWord
   */	

   /** This function reads the next string value associated with the current 
       variable. The current set of delimiters is used to identify the end of
       the token representing the value to read.
       It can be used only after Seek or Create where a variable name has been 
       specified.
       The reading is done into an internal buffer and a successive reading 
       (especially from another variable) may alter the previously returned
       strings.
       @return A string value. The execution status is returned through the 
       Error attribute and the possible results are as in the ReadWord member 
       function.
       @see ReadWord
   */	       
   char *ReadString ();

   /** This function returns the name of the current variable.
       It can be useful to obtain the name of an unknown variable when seeking
       with the Seek (<section>, NULL) and Seek (NULL, NULL) commands. These
       commands allow all variables of a section to be read, even if they 
       have equal names.
       The set of delimiters used for the Seek command determines how the
       variable name will be separated from the beginning of the record.
       @return A pointer to the name of the current variable.
       @see Seek
   */	       
   char *ReadVariable();

   /** This function returns the name of the current section.
       It can be useful to obtain the name of an unknown section when seeking
       with the Seek (NULL, <variable>, EVX_INI_NEXT) command.
       @return A pointer to the name of the current section.
       @see Seek
   */	 

};


// Function Definitions in mtp_common.cxx.
bool EVXGetConfigInfrastructure(const std::string &tester_name, std::string &type, std::string &variation);



#endif
