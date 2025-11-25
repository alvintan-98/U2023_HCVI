// Container class for the io bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
    {

    /** @file
    @brief Defines @ref IOAPIs "IO.*" built-in I/O functions, see @ref IOoverview "I/O Overview". */
    /** @defgroup IOAPIs I/O
    @ingroup BIFS
    @anchor IOoverview
    @par I/O Overview
    
    These are services for working with files and string formatting.
    
    The file operations require a file descriptor. It can be
    obtained upon opening a file. It is of an integer type and although it's safe
    to perform an assignment to and from such a variable, no other operations that
    can alter the contents of a file descriptor variable should be performed,
    because they would result into an invalid or wrong file descriptor.

    The following files are opened automatically.
    @starttable
      @startrow
         @header{ File Descriptor }
         @header{ Purpose }
      @endrow
      @startrow
         @cell{ IO.Stdout }
         @cell{ Standard output for the program. It is redirected to the Data Viewer. }
      @endrow
      @startrow
         @cell{ IO.Stdin }
         @cell{ Standard input for the program. It originates from the Data Viewer. }
      @endrow
    @endtable

    The file system buffers the input and output operations in order
    to reduce overhead. On order to ensure that data is written into a file at a
    given moment either Flush() or Close() must be used to flush
    the buffers.
              
    @par Encrypted User Files in Encrypted programs

    Encrypted user-files (eg. not .uno, .una, .cpp, .h, LimitTable-based .csv) in an encrypted 
    program (see @ref unisonencryptionmain) can only be accessed by using the Unison I/O API 
    functions. (See @ref encryptionapichanges)
    
    @par File I/O
    
    The file I/O routines are not meant to be a replacement for the 
    standard library fstream capabilities, but have the advantage of
    working directly with structured variables. Scan() is used to read
    up to 10 ASCII variables (which may be multisite and/or arrays) at
    time. Read() is used for reading one binary variable (which may be
    multisite and/or an array) at a time.

    For example, we can print some variables to an ASCII file:
    @code
IntS WriteASCIIFile(StringS fileName, StringS arbString, BoolS fileBool, UnsignedS fileUns, FloatS fileFl, FloatM fileFlM)
{
IntS fileHandle = IO.Open(fileName, "w");
IntS errorNumber = IO.GetErrorNumber();
if (fileHandle == 0) {
    IntS errorNumber = IO.GetErrorNumber();
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);}
IO.Print(fileHandle, "\"%s:\"\t%s\n", arbString, fileBool);
IO.Print(fileHandle, "%d\t%f\n", fileUns, fileFl);
IO.Print(fileHandle, "%f\n", fileFlM);
errorNumber = IO.GetErrorNumber();
IO.Close(fileHandle);
if ((! IO.Exist(fileName)) || (errorNumber)){
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to find file;"+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);}
return errorNumber;
}
    
    @endcode

    If we know exactly what is in the file, we can read the values directly.
    @code
IntS ReadASCIIFile(StringS fileName, StringS &arbString, BoolS &fileBool, UnsignedS &fileUns, FloatS &fileFl, FloatM &fileFlM)
{
IntS fileHandle = IO.Open(fileName, "r");
IntS errorNumber = IO.GetErrorNumber();
if (fileHandle == 0) {
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);
    }
IntS Count = IO.Scan(fileHandle, "%s %s %d %f %f", arbString, fileBool, fileUns, fileFl, fileFlM);
errorNumber = IO.GetErrorNumber();
IO.Close(fileHandle);
if (errorNumber != 0) {
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Problem while reading file "+fileName+"; "+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);
    }
return errorNumber;
}
   
    @endcode
    
    For any case where reading a file one line at a time is required,
    use ReadLine().

    For example, the following reads the data file one line at a time 
    and omits comments and empty lines.
    @code
IntS OpenForRead(StringS fileName)
{
IntS fileHandle = IO.Open(fileName, "r");
if (fileHandle == 0) {
   IntS errorNumber = IO.GetErrorNumber();
   ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
   errorNumber, NO_SITES, UTL_VOID);}
return fileHandle;
}

// This routine accepts a file name argument.
// It reads the file expecting to find at most 100 rows of data, 
// which must be 6 columns each. The 6 columns in each row are 3 integers
// followed by 3 floats. The data found are inserted into 6 arrays, one array per column.
// Rows which contain "#" comments and rows which are blank are skipped.
// 
IntS ReadDataFile (StringS dataFileName){
    IntS dataFile = OpenForRead(dataFileName);    

    const IntS MAX_FREQS = 100;
    IntS rfGen;
    IntS awgFilter;
    IntS irfFreq;
    FloatS skew;
    FloatS phase;
    FloatS mag;
    IntS1D rfGenAr(MAX_FREQS);
    IntS1D awgFilterAr(MAX_FREQS);
    IntS1D irfFreqAr(MAX_FREQS);
    FloatS1D skewAr(MAX_FREQS);
    FloatS1D phaseAr(MAX_FREQS);
    FloatS1D magAr(MAX_FREQS);
    IntS freqCount = 0;
    //IntS errorNumber = 0;  
    StringS inLine;
    IntS argCount = 0;

    while(( IO.ReadLine( dataFile, inLine) >= 0) && (freqCount < MAX_FREQS)){
        if ( (inLine.Find("#") < 0) && ( //skip comments
            ((inLine.Find("0")) > 0) || ((inLine.Find("1")) > 0) || // skip blank and non-numeric lines
            ((inLine.Find("2")) > 0) || ((inLine.Find("3")) > 0) ||
            ((inLine.Find("4")) > 0) || ((inLine.Find("5")) > 0) ||
            ((inLine.Find("6")) > 0) || ((inLine.Find("7")) > 0) ||
            ((inLine.Find("8")) > 0) || ((inLine.Find("9")) > 0) )) {
            argCount = IO.Scan(inLine, 
                            "%d     %d         %d       %f    %f     %f", 
                             rfGen, awgFilter, irfFreq, skew, phase, mag);
            rfGenAr[freqCount]=rfGen;
            awgFilterAr[freqCount]=awgFilter;
            irfFreqAr[freqCount]=irfFreq; 
            skewAr[freqCount]=skew;
            phaseAr[freqCount]=phase;
            magAr[freqCount]=mag;
            freqCount++;            
        }        
    }
    errorNumber = IO.GetErrorNumber();
    std::cout << "File read:" + IO.GetErrorText(errorNumber) << "  Frequency count:" << freqCount << std::endl;
    IO.Close(dataFile);
    if (errorNumber) {
        ERR.ReportError(ERR_GENERIC_CRITICAL,"File error reported while reading file "+dataFileName, errorNumber, NO_SITES, UTL_VOID);
    }
    else {
    // do stuff with the data
    }
    return errorNumber;
}
@endcode
    */
    /** @defgroup IOAPIVars I/O Support Variables
    @{
    @ingroup IOAPIs
    */

	enum CONVERT_FROM
	{
		NO_CONVERT, 
		BIG_ENDIAN_FLOAT,
		BIG_ENDIAN_DOUBLE,
		BIG_ENDIAN_INT16,
		BIG_ENDIAN_INT32,
		BIG_ENDIAN_UNS16,
		BIG_ENDIAN_UNS32
	};
	typedef EnumS<CONVERT_FROM>       ConvertFromS;

	enum WAVE_TYPE
	{
		WAVE_RRECT,	///< Real rectangular coordinates (Y only)
		WAVE_CRECT,	///< Complex coordinates (REAL and IMG) 
		WAVE_POLAR	///< Polar coordinates (MAG and PHASE)
	};
	typedef EnumS<WAVE_TYPE>	WaveTypeS;  ///< Analog Wave Tool data types
    /** @} */


    /** @brief Class for @ref IOAPIs "IO.*" built-in I/O functions.
    @details See @ref IOoverview "I/O Overview". */
    class UTL_IO
    {
    private:


    public:

    /** @addtogroup IOAPIVars
    @{
    */
    /**
    The following files are opened automatically.
    @starttable
      @startrow
         @header{ File Descriptor }
         @header{ Purpose }
      @endrow
      @startrow
         @cell{ IO.Stdout }
         @cell{ Standard output for the program. It is redirected to the Data Viewer. }
      @endrow
      @startrow
         @cell{ IO.Stdin }
         @cell{ Standard input for the program. It originates from the Data Viewer. }
      @endrow
    @endtable
    */
    int  Stdin, Stdout;
	int  Stdhdr; ///< @deprecated Use IO.Stdout instead.
    /** @} */
      
         UTL_IO();
        ~UTL_IO();

        //        enum {Stdin = 0, Stdout = 1};

    /** @defgroup FileAPIs File APIs
    @{
    @ingroup IOAPIs
    */
        /**
        @par Synopsis
        
        - FileDescriptor = IO.Open(FileName, AccessType);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS FileName  }
             @cell{ I }
             @cell{ The name of the file including the path }
          @endrow
          @startrow
             @cell{ StringS AccessType }
             @cell{ I }
             @cell{ A string defining the access type }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ A file descriptor }
          @endrow
        @endtable
         
        @par Description

        This routine opens a file with the given name for the specified
        access type and returns a file descriptor. Note that the user's account must
        have the privilege to access the file in the way described by the
		AccessType()
        argument.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ A file name containing the path. Note that he program path
			 can be obtained using the @ref UTL_SYSTEM::GetProgramPath() "SYS.GetProgramPath()" service. }
          @endrow
          @startrow
             @cell{ AccessType }
             @startcell
                A string containing one of the following access type specifiers.
                - "r" - Read access only. An IO error is recorded if the file does not exist. The initial position is the beginning of 
                  the file (location 0) in case of success.
                - "r+" - Read and write access. An IO error is recorded if the file does not exist. The 
                  initial position is the beginning of the file (location 0) in case of success.
                - "w", "w+" - Read and write access. If it exists, its length is truncated to zero, 
                  otherwise an attempt is made to create such a file. The initial position is the beginning 
                  of the file (location 0) in case of success.
                - "a" - Read and write access for appending. It's the same as "w", except that the initial position is at the end of the file.
                - "s" - Socket I/O. This opens a UNIX socket for the purpose of inter-process communication. In this case the file indicated by 
                  <i>FileName</i> has to be a text file containing two lines. The first one should hold the name of the workstation running the 
                  server application and the second line should have the port number of the socket. The sockets are sequential by nature and 
                  allow bidirectional I/O.
             @endcell
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                A file descriptor.
                A zero is returned if the operation is unsuccessful. See
				GetErrorNumber() and GetErrorText() 
				for information on the error in case of a failure. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
IntS OpenForWrite(StringS fileName)
{
IntS fileHandle = IO.Open(fileName, "w");
if (fileHandle == 0) {
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);
    }
return fileHandle;
}
        @endcode
        @par See also
        - Close() - Closes a file.
        */
		
        static IntS       Open (const StringS& FileName, const StringS& AccessType);
        
        /**
        @par Synopsis
        
        - Status = IO.Close(FileDescriptor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ Status where zero indicates success and a negative value indicates an error }
          @endrow
        @endtable
         
        @par Description

        This routine closes a file previously opened with Open().
        Any buffered data is written first. Once a file is closed, its file descriptor
        becomes invalid and can be reused by the system. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A zero is returned in case of success\, a negative value
			 otherwise. See GetErrorNumber() 
			 and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IntS MyFile = IO.Open(SYS.GetProgramPath() + "myfile.txt", "w");
        ...
        IO.Close(MyFile);
        @endcode
        @par See also
        - Open() - Opens a file.
        */

        static IntS       Close (const IntS& FileDescriptor);
        
        /**
        @par Synopsis
        
        - FilePointer = IO.GetFilePointer(FileDescriptor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
		 @cell{ Return }
		 @emptycell
		 @emptycell
          @endrow
          @startrow
             @cell{ FILE * }
             @cell{ O }
             @cell{ File pointer where zero indicates invalid FileDescriptor }
        @endtable
         
        @par Description

        This routine returns a file pointer previously opened with Open().
        It is the type "FILE*" returned by the underlying ANSI C-language "fopen" routine.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A "FILE*" is returned in case of success\, a null pointer otherwise. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IntS MyFile = IO.Open("myfile.txt", "w");
        FILE *FilePtr = IO.GetFilePointer(MyFile);
        @endcode
        @par See also
        - Open() - Opens a file.
        */

        static FILE* GetFilePointer (const IntS& FileDescriptor);
        /** @} */
    /** @defgroup ASCIIAPIs ASCII File and StringS APIs
    @{
    @ingroup IOAPIs
    */
        /**
        @par Synopsis
        
        - Count = IO.Print(FileDescriptor, Format[, Variable, ...);
        - Count = IO.Print(String, Format[, Variable, ...);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor }
             @cell{ I }
             @cell{ The descriptor of a previously opened file }
          @endrow
          @startrow
             @cell{ StringS String }
             @cell{ I }
             @cell{ A string variable to print into }
          @endrow
          @startrow
             @cell{ StringS Format }
             @cell{ I }
             @cell{ A string containing format characters }
          @endrow
          @startrow
             @cell{ BasicVar Variable }
             @cell{ I }
             @cell{ An optional comma-separated list of structured variables }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS } 
             @cell{ O }
             @cell{ The number of character written or a negative value in case of failure }
          @endrow
        @endtable
         
        @par Description

        The first routine prints a string into a text file indicated by
        the file descriptor. The string is formatted using standard ANSI C-language
        format conversion characters and modifiers (e.g. \%d, \%10.5f, \%x, \%s, etc.). The
        comma-separated list of structured variables must contain an entry for each
        format in the format string.

        A single format (e.g. %10.5f) is sufficient for a multi-site variable,
        an array or a list. It will be applied to all elements of the variable for each
        active site. The elements will be separated by the space character (" ").
        Up to 10 variables can be printed. 
 
		The second routine composes a string using format characters in
        the same manner, but writes it into a string variable instead of a file.

		The ANSI C-language format characters are of the general form:<br>
        <tt>%&lt;FieldWidth#&gt;.&lt;Precision#&gt;&lt;ConversionCharacter&gt;</tt><br>
        The field width and precision numbers are optional, the conversion
        character is required.
        
        IO.Print() supports the following C-language conversion characters:
        
        @starttable
          @startrow
             @header{ Conversion Character }
             @header{ Conversion }
             @header{ Valid Structured Variable Types }
          @endrow
          @startrow
             @cell{ x }
             @cell{ hexadecimal, lower case a-f }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ X }
             @cell{ Hexadecimal, upper case A-F }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ o }
             @cell{ octal }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ s }
             @cell{ string }
             @cell{ String, Bool }
          @endrow
          @startrow
             @cell{ p }
             @cell{ pointer }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ d or i }
             @cell{ Signed decimal integer }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ u }
             @cell{ Unsigned decimal integer }
             @cell{ Int\, Unsigned }
          @endrow
          @startrow
             @cell{ f }
             @cell{ Floating point value }
             @cell{ Float }
          @endrow
          @startrow
             @cell{ e }
             @cell{ Float with exponential }
             @cell{ Float }
          @endrow
          @startrow
             @cell{ E }
             @cell{ Float with Exponential }
             @cell{ Float }
          @endrow
          @startrow
             @cell{ g }
             @cell{ Prints exponential (e) or regular float (f) depending on the size of the value exponent and the specified precision.}
             @cell{ Float }
          @endrow
          @startrow
             @cell{ G }
             @cell{ Same as g but uses Exponential. }
             @cell{ Float }
          @endrow
          @startrow
             @cell{ % }
             @cell{ %% Allows printing % }
             @cell{ not applicable }
          @endrow
        @endtable

        @warning A mismatch between the data type and the format
        character can produce unexpected output or even crash
        the test system.

		A "[units]" modifier is supported for the 10-base numerical
        formats (\%f, \%F, \%e, \%E, \%d, \%i, \%g, \%G). Note that this is not part of the
        ANSI standard. It allows the caller to pass units and a unit modifier to scale
        the result. For example, the format of "%f[mA]" will scale the value to
        milliamps, i.e. it will multiply it by 1000 before converting it to a string
        and will append the units after it (e.g. 0.001234567 becomes 1.234567mA). 

        If a multi-site structured variable or an array is passed, each
        element will be scaled, converted, and appended with the units.
        
        In order for the opening square bracket to be accepted as a
        literal bracket to print after a numerical format, the brackets
        have to be doubled (e.g. "%f[[free text in brackets]]") to
        prevent it from being interpreted as a format. If there is a
        space between the format character and the bracket, double
        brackets are not needed.

        Note that if the structured variables have units set
        through the corresponding SetUnits() method, those will
        be ignored by this command regardless whether or not the unit
        format modifier is used.

		If a field size is passed, it should account for the units, the
        sign, and the decimal point (e.g. \%10.5f[mA] will have the following digits :
        "-0.00000mA").

        A string format is required for printing boolean variables.
        "True" or "False" is printed.
        
        To print SITE variables, use "%d" and cast them as UnsignedS.
        
        Note that this routine requires variables in the variable
        list, fundamental or literal values are not accepted. A
        structured variable has to be constructed first in order to
        pass a fundamental value. (e.g. FloatS(5.6789)).

		Prints to disconnected sockets are discarded.
        To guarantee that the data is written at a given point, the
        write buffer needs to be flushed with the Flush() routine or the file
        must be closed.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Format }
             @cell{ A string containing format characters. See the Linux manual page for the fprintf function (e.g. "man fprintf"). }
          @endrow
          @startrow
             @cell{ Variable }
             @cell{ An optional list of structured variables that derive from the BasicVar type 
			 (e.g. FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatSL\, FloatM\, FloatM1D\, FloatM2D\, 
			 FloatM3D\, FloatML\, IntS\, IntS1D\, etc.) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Returns the number of characters written or a negative value in the case of a failure. 
			 See GetErrorNumber() and GetErrorText() for information on the error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        - The \%n (character count) format is not supported.
                  
        @par Errors
                
        - #ERR_INVALID_PARAMETER - The output variable type is not supported by the corresponding format or if
        there are more formats than values.
                  
        @par Examples
        
        @code
        // Print into a file:
        IntS fileHandle = IO.Open(fileName, "w");
        if (fileHandle == 0) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
            errorNumber, NO_SITES, UTL_VOID);}
        IO.Print(fileHandle, "Values: %s %8.3f[mA] %4x %d\n", MyString, MyFloat, MyUnsigned, MyInt);
        IO.Print(fileHandle, "\"%s:\"\t%s\n", arbString, fileBool); // use %s for BoolS
        IO.Print(fileHandle, "%d\t%f\n", fileUns, fileFl);
        IO.Print(fileHandle, "%f\n", fileFlM); // multisite FloatM
        IO.Print(fileHandle, "Site number %d\n", static_cast <UnsignedS> (mySite));
        IO.Close(fileHandle);
        IntS errorNumber = IO.GetErrorNumber();
        if ((! IO.Exist(fileName)) || (errorNumber)){
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to find or print to file;"+IO.GetErrorText(errorNumber),
            errorNumber, NO_SITES, UTL_VOID);
         
        // Print into a string:
        StringS MyOutputString;
        IO.Print(MyOutputString, "Values: %s %8.3f[mA] %4x %d", MyString, MyFloat, MyUnsigned, MyInt);
        //MyOutputString has "Values: hello 3141.600mA 5ba0 55"
        @endcode
                
        @par See also

        - Open() - Opens a file.
        - Scan() - Reads tokens from a text file.
        - ReadLine() - Reads lines from a text file
        */ 
        
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format);

        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1);

        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2);
		
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
		                  BasicVar Variable3);
        
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4);
		
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5);
		
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2, 
		                  BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6);
		
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7);
		
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8);
        
        /** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9);
        
		/** See @ref Print() */
        static IntS       Print (const IntS& FileDescriptor, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9, BasicVar Variable10);

        /** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5);
        /** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9);
        
		/** See @ref Print() */
        static IntS       Print (StringSRef DestString, const StringS& Format, BasicVar Variable1, BasicVar Variable2,
                          BasicVar Variable3, BasicVar Variable4, BasicVar Variable5, BasicVar Variable6, BasicVar Variable7,
                          BasicVar Variable8, BasicVar Variable9, BasicVar Variable10);
        
		/**
        @par Synopsis
        
        - Count = IO.Scan(FileDescriptor, Format[, Variable, ...]);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor }
             @cell{ I }
             @cell{ The descriptor of a previously opened file }
          @endrow
          @startrow
             @cell{ StringS Format }
             @cell{ I }
             @cell{ A string containing format characters }
          @endrow
          @startrow
             @cell{ BasicVar Variable }
             @cell{ O }
             @cell{ An optional comma-separated list of structured variables }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of variables assigned or a negative value in case of failure }
          @endrow
        @endtable
        
        - Count = IO.Scan(String, Format[, Variable, ...);
          
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS String }
             @cell{ I }
             @cell{ A string variable to read from }
          @endrow
          @startrow
             @cell{ StringS Format }
             @cell{ I }
             @cell{ A string containing format characters }
          @endrow
          @startrow
             @cell{ BasicVar Variable }
             @cell{ O }
             @cell{ An optional comma-separated list of structured variables }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of variables assigned or a negative value in case of failure }
          @endrow
        @endtable
         
        @par Description
                  
        The first routine reads a string from a text file indicated by
        the file descriptor, breaks it down into tokens using the information in the
        format string (standard ANSI C-language format characters), converts each token
        to a proper type, if necessary, and assigns it to the corresponding output variable.
        There may be up to 10 output variables.

        The comma-separated list of output structured variables must contain an
        entry for each format in the format string. The scanning stops
        when an input character does not match a format character or if
        a conversion cannot be made. If this happens, Scan() returns a
        negative number, and GetErrorNumber() will return non-zero. 
        
        @warning A mismatch between the data type and the format
        character can produce unexpected output or even crash
        the test system.
        
		The ANSI C-language format characters are of the general form:<br>
        <tt>%&lt;FieldWidth#&gt;&lt;SizeCharacter&gt;ConversionCharacter&gt;</tt><br>
        The maximum field width and size character are optional, the conversion
        character is required. However, for Unison the size character is 
        not supported, since the data size within structured variables 
        cannot be modified.
        
        IO.Scan() supports the following C-language conversion characters:
        
        @starttable
          @startrow
             @header{ Conversion Character }
             @header{ Conversion }
             @header{ Valid Structured Variable Types }
          @endrow
          @startrow
             @cell{ x or X }
             @cell{ Read a hexadecimal integer }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ o }
             @cell{ Read an octal integer }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ s }
             @cell{ Read a string }
             @cell{ String or Bool }
          @endrow
          @startrow
             @cell{ p }
             @cell{ Read a pointer address }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ d }
             @cell{ Read a signed decimal integer }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ i }
             @cell{ Read a signed decimal, octal, or hexadecimal integer }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ u }
             @cell{ Read an unsigned decimal integer }
             @cell{ Int, Unsigned }
          @endrow
          @startrow
             @cell{ e, E, f, g, or G }
             @cell{ Read a floating point value }
             @cell{ Float }
          @endrow
        @endtable

        White space in either the format or the string is ignored with
        the exception that white space is used to determine the end of
        a string token.
                  
		A single format (e.g. "%f") is sufficient for a multi-site
        variable, an array or a list. It will be applied to all elements of the
        variable for each active site. 

		The second routine reads from a string using format characters
        in the same manner.

		A "[units]" modifier is supported for the 10-base numerical
        formats (\%f, \%F, \%e, \%E, \%d, \%i, \%g, \%G). Note that this is not part of the
        ANSI standard. It allows units and a unit modifier to be read and scale the
        result. For example, the format of "%f[uV]" will read the value, the unit
        modifier (e-6), and the units (V). Then it will convert the value to numerical,
        apply the modifier (e.g. for "%f[mA]" it will divide it by 1000), and set the units
        to the structured variable (see the @ref Type_Float_SetUnits "SetUnits()" method).

        A string format is required for reading boolean variables.
        "TRUE", "True", "true", "FALSE", "False", or "false" will be
        expected, otherwise the conversion fails.

        Note that these routines are meant to complement the
        Print() methods so that anything written with the latter
        can be read back with the former. They are not meant for reading
        data of unknown sizes. Reading into arrays require they be sized
        large enough to accommodate the expected data, they are not auto-sized.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Format }
             @cell{ A string containing format characters. See the Linux manual page for the fscanf function (e.g. "man fscanf"). }
          @endrow
          @startrow
             @cell{ Variable }
             @cell{ An optional list of structured variables that derive from the BasicVar type (e.g. FloatS\, FloatS1D\, 
			 FloatS2D\, FloatS3D\, FloatSL\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D\, FloatML\, IntS\, IntS1D\, etc.) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Returns the number of variables assigned or a negative value in the case of a failure. 
			 See GetErrorNumber() and GetErrorText() for information on the error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        - The "%n" (character count) format is not supported.
        - The size specifiers (l, h, and L, e.g. "%hx") are not supported.
        - The assignment suppression character * (for example, "%*s") is not supported.
        - Scan sets (%[abc]s) are not supported.

        @par Errors
                
        - #ERR_INVALID_PARAMETER - The input variable type is not supported by the corresponding format or if
        there are more formats than values.
                  
        @par Examples
        
        @code
// Read from a file:
IntS fileHandle = IO.Open(fileName, "r");
if (fileHandle == 0) {
    ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
    errorNumber, NO_SITES, UTL_VOID);}
IntS Count = IO.Scan(fileHandle, "%s %f %x %d %f", MyString, MyFloat, MyUnsigned, MyInt, MyFloatM);
IO.Close(fileHandle);
IntS errorNumber = IO.GetErrorNumber();
std::cout << "File read:" + IO.GetErrorText(errorNumber) << "  Item count:" << Count << std::endl;

// Read from a string:
String MyInputString;
MyInputString = "string 4.509 0xfafa 235";
IO.Scan(MyInputString, "%s %f %x %d", MyString, MyFloat, MyUnsigned, MyInt);
        @endcode
                
        @par See also
                
        - Open() - Opens a file.
        - Print() - Prints into a text file.
        - ReadLine() - Reads lines from a text file
        */
 

        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1);
		
        /** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9);
        
		/** See @ref Scan() */
        static IntS       Scan (const IntS& FileDescriptor, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9, BasicVar &Variable10);

        /** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9);
        
		/** See @ref Scan() */
        static IntS       Scan (const StringS& InputString, const StringS& Format, BasicVar &Variable1, BasicVar &Variable2,
                          BasicVar &Variable3, BasicVar &Variable4, BasicVar &Variable5, BasicVar &Variable6, BasicVar &Variable7,
                          BasicVar &Variable8, BasicVar &Variable9, BasicVar &Variable10);
        /**
        @par Synopsis
        
        - Count = IO.ReadLine(FileDescriptor, StringS Variable);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor }
             @cell{ I }
             @cell{ The descriptor of a previously opened file }
          @endrow
          @startrow
             @cell{ StringS Variable }
             @cell{ O }
             @cell{ A variable to read the line from the file }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of bytes read or a negative value in case of failure }
          @endrow
        @endtable
         
        @par Description

        This routine reads a line from a text file.  It will read all text until
        it detects a newline.  The newline is not included in the returned
        string.  

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Variable }
             @cell{ A variable to read from a binary file }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Returns the number of bytes read or a negative value in the case of a failure. 
			 See GetErrorNumber() and GetErrorText() for information on the error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        StringS svalue;
        file = IO.Open(path, "r");
        do
            {
            size = IO.ReadLine(file, svalue);
            }
        while (size != -1);
        @endcode
        @par See also
        - Open() - Opens a file.
        - Print() - Prints into a text file.
        - Scan() - Reads tokens from a text file.
        */
        
        static IntS ReadLine (const IntS& FileDescriptor, StringSRef Value);

        /** @} */
        /** @defgroup BinaryFileAPIs Binary File APIs
        @{
        @ingroup IOAPIs
        */
        /**
        @par Synopsis
        
        - Count = IO.Write(FileDescriptor, Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor }
             @cell{ I }
             @cell{ The descriptor of a previously opened file }
          @endrow
          @startrow
             @cell{ Any integer\, unsigned integer\, float\, string\, or boolean structured variable type 
			 (single-site\, multi-site\, array\, or list) Value }
             @cell{ I }
             @cell{ A value to write into the file }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of bytes written or a negative value in case of failure }
          @endrow
        @endtable
         
        @par Description

        This routine writes the specified value as binary into a file
        indicated by the file descriptor. If a multi-site variable, an array or a list
        is passed, the function will be applied to all elements of the variable for
        each active site. There will be no separation between the elements. 
        Prints to disconnected sockets are discarded.@newline
        Note that to guarantee that the data is written at a given
        point, the write buffer needs to be flushed with the Flush() routine or
        the file must be closed.@newline
        This routine is meant to complement the Read() method
        so that anything written with the latter can be read back with the former.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A value to write into the file as binary }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Returns the number of bytes written or a negative value in the case of a failure. 
			 See GetErrorNumber() and GetErrorText() for information on the error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM MyFloat;
        IntS MyFile = IO.Open(SYS.GetProgramPath() + "myfile.bin", "w");
        IO.Write (MyFile, MyFloat);
        IO.Close(MyFile);
        @endcode
        @par See also
        - Open() - Opens a file.
        - Read() - Reads from a binary file.
        */
        
        static IntS       Write (const IntS& FileDescriptor, const IntS& Value);
		
        /** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntS1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntS2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntS3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntM& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntM1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntM2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntM3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntSL& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const IntML& Value);
        
        /** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedS3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedM3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedSL& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const UnsignedML& Value);
        
        /** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatS& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatS1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatS2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatS3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatM& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatM1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatM2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatM3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatSL& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const FloatML& Value);
        
        /** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringS& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringS1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringS2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringS3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringM& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringM1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringM2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringM3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringSL& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const StringML& Value);
        
        /** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolS& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolS1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolS2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolS3D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolM& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolM1D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolM2D& Value);
        
		/** See @ref Write() */
        static IntS       Write (const IntS& FileDescriptor, const BoolM3D& Value);
                    

        /**
        @par Synopsis
        
        - Count = IO.Read(FileDescriptor, Variable);
        - Count = IO.Read(FileDescriptor, Variable, Type = NO_CONVERT);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor }
             @cell{ I }
             @cell{ The descriptor of a previously opened file }
          @endrow
          @startrow
             @cell{ Any integer\, unsigned integer\, float\, string\, or boolean structured variable 
			 type (single-site\, multi-site\, array\, or list) Variable }
             @cell{ O }
             @cell{ A variable to read from the file }
          @endrow
          @startrow
             @cell{ ConvertFromS Type }
             @cell{ I }
             @cell{ Type to convert the data from\, one of #CONVERT_FROM  }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of bytes read or a negative value in case of failure }
          @endrow
        @endtable
         
        @par Description

        This routine reads a variable from a binary file indicated by
        the file descriptor. If a multi-site variable, an array or a list is passed, the
        function will be applied to all elements of the variable for each active site. Note
        that the number of elements read depends on the dimensions of the variable and
        if it's a string, on the size of the string variable. @newline
        This routine is meant to complement the Write() method
        so that anything written with the latter can be read back with the former.
        The Read routines are not meant for reading
        data of unknown sizes. Reading into arrays require the arrays be sized
        large enough to accommodate the expected data, they are not auto-sized.
        
		@note Some of the IO.Read() commands use @ref PerfTune "Performance Tuning".
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file. }
          @endrow
          @startrow
             @cell{ Variable }
             @cell{ A variable to read from a binary file }
          @endrow
          @startrow
             @cell{ Type }
             @cell{ Type to convert the data from\, one of #CONVERT_FROM. The data
                    is presumed to be the specified type\, and is converted to the
                    structured variable accordingly.}
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Returns the number of bytes read or a negative value in the case of a failure. 
			 See GetErrorNumber() and GetErrorText() for information on the error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM MyFloat;
        IntS MyFile = IO.Open(SYS.GetProgramPath() + "myfile.bin", "r");
        IO.Read (MyFile, MyFloat);
        IO.Close(MyFile);
        @endcode
        @par See also
        - Open() - Opens a file.
        - Write() - Writes into a binary file.
        */
        
        static IntS       Read (const IntS& FileDescriptor, IntSRef Value,ConvertFromS Type = NO_CONVERT);
		
        /** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntS1DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntS2DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntS3DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntMRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntM1DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntM2DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntM3DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntSLRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, IntMLRef Value);
        
        /** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedSRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedS1DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedS2DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedS3DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedMRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedM1DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedM2DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedM3DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedSLRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, UnsignedMLRef Value);
        
        /** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatSRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatS1DRef Value, ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatS2DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatS3DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatMRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatM1DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatM2DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatM3DRef Value,ConvertFromS Type = NO_CONVERT);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatSLRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, FloatMLRef Value);
        
        /** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringSRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringS1DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringS2DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringS3DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringMRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringM1DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringM2DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringM3DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringSLRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, StringMLRef Value);
        
        /** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolSRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolS1DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolS2DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolS3DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolMRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolM1DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolM2DRef Value);
        
		/** See @ref Read() */
        static IntS       Read (const IntS& FileDescriptor, BoolM3DRef Value);
        /** @} */
        /** @addtogroup FileAPIs
        @{
        */
		/**
        @par Synopsis
        
        - Status = IO.Flush(FileDescriptor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ Status where zero indicates success and a negative value indicates an error }
          @endrow
        @endtable
         
        @par Description

        This routine flushes the write buffer for the specified file or
        all open files if zero is passed. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file or zero to indicate all open files. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A zero is returned in case of success\, a negative value otherwise. See 
			 GetErrorNumber() and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM MyFloat;
        IntS MyFile = IO.Open(SYS.GetProgramPath() + "myfile.bin", "w");
        IO.Write(MyFile, MyFloat);
        IO.Flush(MyFile);
        @endcode
        @par See also
        - Write() - Writes into a binary file.
        - Print() - Writes into a text file.
        */ 
        
        static IntS       Flush (const IntS& FileDescriptor);

        /**
        @par Synopsis
        
        - Count = IO.Inquire(FileDescriptor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The number of bytes available for reading }
          @endrow
        @endtable
         
        @par Description

        This routine returns the number of bytes available for reading
        from a file. It's useful when reading files that are being actively updated
        (e.g. sockets) to figure out if there is new input to be read. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The number of bytes available for reading }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        if (IO.Inquire(MyFile) != 0);
         // There is data available for reading
        @endcode
        @par See also
        - Read() - Reads from a binary file.
        - Scan() - Reads from a text file.
        */
        
        static IntS       Inquire (const IntS& FileDescriptor);

        /**
        @par Synopsis
        
        - Status = IO.SetPosition(FileDescriptor, Position);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
             @cell{ IntS Position }
             @cell{ I }
             @cell{ An offset in bytes from the beginning of the file\, a negative value indicates an offset from the end of the file. }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ Status where zero indicates success and a negative value indicates an error }
          @endrow
        @endtable
         
        @par Description

        This routine moves the file pointer to the specified position. This
        operation is discarded for sockets.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file }
          @endrow
          @startrow
             @cell{ Position }
             @cell{ The position to move the file pointer to. It's an offset from the beginning of the file in bytes. 
			 A negative value indicates the offset from the end of the file. -1 would be the end of the file\, 
			 -2 the last byte in the file\, etc. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A zero is returned in case of success\, a negative value otherwise. 
			 See GetErrorNumber() and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.SetPosition(fileHandle, -1); // end of file
        IntS eoF = IO.GetPosition(fileHandle); // save eof
        IO.SetPosition(MyFile,0); // Go to the beginning of the file
        @endcode
        @par See also
        - GetPosition() - Obtains the current position in a file.
         
        */
        
        static IntS       SetPosition (const IntS& FileDescriptor, IntS Position);

        /**
        @par Synopsis
        
        - Position = IO.GetPosition(FileDescriptor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ The current offset in the file in bytes or a negative value indicating an error }
          @endrow
        @endtable
         
        @par Description

        This routine returns the current position in a file. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The current offset from the beginning of the file in bytes or a negative value indicating an error. 
			 See GetErrorNumber() and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.SetPosition(fileHandle, -1); // end of file
        IntS eoF = IO.GetPosition(fileHandle); // save eof
        IO.SetPosition(MyFile,0); // Go to the beginning of the file
        @endcode
        @par See also
        - SetPosition() - Sets the position of the read/write pointer in a file.
        */
		
        static IntS       GetPosition (const IntS& FileDescriptor);
        /**
        @par Synopsis
        
        - Status = IO.Truncate(FileName, Length);
        - Status = IO.Truncate(FileDescriptor, Length);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS FileDescriptor  }
             @cell{ I }
             @cell{ A file descriptor }
          @endrow
          @startrow
             @cell{ StringS FileName  }
             @cell{ I }
             @cell{ A file name containing the path }
          @endrow
          @startrow
             @cell{ UnsignedS Length }
             @cell{ I }
             @cell{ The length of the file in bytes after the truncation }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ Status where zero indicates success and a negative value indicates an error }
          @endrow
        @endtable
                  
        @par Description
                  
        These routines truncate a file given by name or descriptor to
        the specified length in bytes. If the file is longer, the end of it is lost. If
        it's shorter, it gets padded with zeros. The current position of the file
        pointer is not changed by this operation.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileDescriptor }
             @cell{ A file descriptor of an open file }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ A string containing the name of the file with the path }
          @endrow
          @startrow
             @cell{ Length }
             @cell{ The desired file length in bytes }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A zero is returned in case of success\, a negative value otherwise. 
			 See GetErrorNumber() and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.Truncate(MyFile,1024); 
        @endcode
        @par See also
        - SetPosition() - Sets the current position in a file.
        - GetPosition() - Obtains the current position in a file.
        */
        
        static IntS       Truncate (const IntS& FileDescriptor, UnsignedSRef Length);

        /**
        @par Synopsis
        
        - Status = IO.Delete(FileName);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS FileName  }
             @cell{ I }
             @cell{ The name of the file including the path }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ IntS }
             @cell{ O }
             @cell{ Status where zero indicates success and a negative value indicates an error }
          @endrow
        @endtable
         
        @par Description

        This routine deletes an existing file. It will fail if the file
        is open or if the user has no privileges to perform this operation. 
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ A file name containing the path. Note that he program path
			 can be obtained using the @ref UTL_SYSTEM::GetProgramPath() "SYS.GetProgramPath()" service. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A zero is returned in case of success\, a negative value otherwise. 
			 See GetErrorNumber() and GetErrorText() for information on the error in case of a failure. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.Delete(SYS.GetProgramPath() + "myfile.bin");
        @endcode
        @par See also
        - Truncate() - limit the file size
        - Close() - close the file
        */
        
        static IntS       Delete (const StringS& FileName);

        /**
        @par Synopsis
        
        - Result = IO.Exist(FileName);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS FileName  }
             @cell{ I }
             @cell{ The name of the file including the path }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ BoolS }
             @cell{ O }
             @cell{ True if the file exists\, false otherwise }
          @endrow
        @endtable
         
        @par Description

        This routine can be used to find out if a file with the
        specified name exists or not. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ FileName }
             @cell{ A file name containing the path. Note that he program path
			 can be obtained using the @ref UTL_SYSTEM::GetProgramPath() "SYS.GetProgramPath()" service. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ True if the file exists\, false otherwise }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        StringS FineName = SYS.GetProgramPath() + "myfile.bin";
        if (IO.Exist(FileName)) MyFile = IO.Open(FileName, "r");
        @endcode
        @par See also
        - Delete() - delete the file
         
        */
        
        static BoolS      Exist (const StringS& FileName);
        /** @} */

        /** @defgroup AWAVFileAPIs AWAV File APIs
        @ingroup IOAPIs */
        /** @defgroup IOErrorAPIs I/O Error APIs
        @{
        @ingroup IOAPIs
        */
        /**
        @par Synopsis
        
        - ErrorNumber = IO.GetErrorNumber();
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ IntS  }
             @cell{ O }
             @cell{ The error number indicating the result of the last failed I/O operation\, or zero. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns the error number to indicate if the last I/O
        operation has failed. The error number is cleared upon end of test,
        and also cleared by most I/O operations if they are successful.
                  
        Note that Scan() and Print() do not clear the error number if it
        is successful. If the IO.Scan() or IO.Print() operations
        following the failed operation are successful, the error number
        will retain its previous failed value until it is explicitly
        cleared or the program run is done. This behavior can be used to
        detect an error across a block of Scan() or Print() operations.

        ClearError() can be used to explicitly clear the error.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An error number indicating an I/O failure. A zero indicates that the error number has been 
			 cleared and no failures have been encountered since then. The valid values are standard ANSI C-language 
			 error codes (e.g. "man errno" ). }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.ClearError();
        IO.Delete(SYS.GetProgramPath() + "myfile.bin");
        IntS ErrorNum = IO.GetErrorNumber();
        if (ErrorNum) 
		    IO.Print(IO.Stdout, "Delete failed with code %d! %s\n", ErrorNum, IO.GetErrorText(ErrorNum));
        @endcode
        @par See also
        - GetErrorText() - Obtains the textual representation for a given error.
        - ClearError() - Clears the error number for the last failed I/O operation.
         
        */
        static IntS       GetErrorNumber();

        /**
        @par Synopsis
        
        - ErrorText = IO.GetErrorText(ErrorNumber);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS ErrorNumber  }
             @cell{ I }
             @cell{ An error number  }
          @endrow
          @startrow
			 @cell{ Return }
			 @emptycell
			 @emptycell
          @endrow
          @startrow
             @cell{ StringS }
             @cell{ O }
             @cell{ A textual representation of the given error number  }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns the textual representation for a given
        error number. It can be used in conjunction with GetErrorNumber() to
        detect an error across a block of I/O operations.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A textual representation of an error number obtained with
			 GetErrorNumber(). }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.ClearError();
        IO.Delete(SYS.GetProgramPath() + "myfile.bin");
        IntS ErrorNum = IO.GetErrorNumber();
        if (ErrorNum)
            IO.Print(IO.Stdout, "Delete error: %s", IO.GetErrorText(ErrorNum));
        @endcode
        @par See also
        - GetErrorNumber() - Obtains the error number for the last failed I/O operation.
        */
        
        static StringS    GetErrorText (const IntS& ErrorNumber);
		
        /**
        @par Synopsis
        
        - IO.ClearError();
         
        @par Description

        This routine clears the error number from the last failed I/O
        operation. It can be used in conjunction with GetErrorNumber() to
        detect an error across a block of I/O operations.
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        IO.ClearError();
        IO.Delete(SYS.GetProgramPath() + "myfile.bin");
        IntS ErrorNum = IO.GetErrorNumber();
        if (ErrorNum)
		    IO.Print(IO.Stdout, "Delete failed with code %d!", ErrorNum);
        @endcode
        @par See also
        - GetErrorNumber() - Obtains the error number for the last failed I/O operation.  
        */
        
        static void       ClearError();
        /** @} */
        /** @addtogroup AWAVFileAPIs
        @{

        @par AWAV Files
        These APIs are used for reading and writing AWAV files, used by the 
         <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Characterization&topic=section_AnalogWaveTool">
        Analog Waveform Tool</a>.
        */
 	    /**
        @par Synopsis
        
        - IO.SetWavePath(Path);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Path  }
             @cell{ I }
             @cell{ A path to user waveform files }
          @endrow
        @endtable
         
        @par Description
                  
        This routine sets the path for reading and writing analog
        waveform files.  The program directory is assumed by default. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Path }
             @cell{ An absolute path to user waveform files. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
                  
        - #ERR_INVALID_PARAMETER - The specified path doesn't exist.

        @par Examples
        
        @code
// The following example reads the file "my_files/my_wave.awav"
// under the program directory:
FloatS1D MyWaveData;
FloatS	MySampleInterval;
IO.SetWavePath(SYS.GetProgramPath() + "/my_files"); 
IO.ReadWave("my_wave", WAVE_RRECT, MyWaveData, MySampleInterval);
        @endcode
        @par See also
                
        - @ref ReadWave() - Reads an analog waveform.
        - @ref WriteWave() - Writes an analog waveform.
         
        */
        
        static void      SetWavePath (const StringS& Path);

	/**
        @par Synopsis
        
        - IO.ReadWave(Name, Type, Data, SampleInterval);
        - IO.ReadWave(Name, Type, Data, SampleInterval, Points);
    
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name  }
             @cell{ I }
             @cell{ Waveform Filename }
          @endrow
          @startrow
             @cell{ WaveTypeS Type  }
             @cell{ I }
             @cell{ #WAVE_RRECT\,#WAVE_CRECT\,#WAVE_POLAR }
          @endrow
          @startrow
	     @cell{ Return }
	     @emptycell
	     @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D\, UnsignedS1D\, UnsignedM1D Data  }
             @cell{ O }
             @cell{ Waveform Data }
          @endrow
          @startrow
	     @cell{ FloatS\, FloatM SampleInterval }
             @cell{ O }
             @cell{ Sample interval in seconds }
          @endrow
          @startrow
	     @cell{ UnsignedS\, UnsignedM Points }
             @cell{ O }
             @cell{ Number of points in the waveform }
          @endrow
        @endtable
         
        @par Description
                  
        This routine reads an analog time-domain waveform from Analog
        Wave Tool (AWAV) files into a variable.

        If the Data argument is of a site-less type, the name of the
        expected file is "<Name>.awav".  The SampleInterval and Points
        arguments must be of a site-less type, too.

        If the Data argument is of a multi-site type, a file is read
        for each active site.  The names of the expected files follow
        the format "<Name>_site<N>.awav",  where N is the number of an
        active site.  The SampleInterval and Points arguments must
        also be of a multi-site type.

        The file path is the program directory by default. The file
        path can be changed using @ref SetWavePath().

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of the file from which waveform data will be read }
          @endrow
          @startrow
             @cell{ Type }
             @cell{ The type of data in the %file: 
                    - #WAVE_RRECT - Real rectangular coordinates\, the file contains the Y values only.
                    - #WAVE_CRECT - Complex rectangular coordinates\, the file contains the real and 
                      imaginary parts for each waveform point.
                    - #WAVE_POLAR - Polar coordinates\, the file contains the magnitude and 
                      phase for each waveform point. }
          @endrow
          @startrow
             @cell{ Data }
             @cell{ Waveform data array. It is resized automatically to fit the data. 
                    For complex and polar waveforms each point occupies two adjacent
                    locations in the array where the real or magnitude component is first.}
          @endrow
          @startrow
	     @cell{ SampleInterval }
             @cell{ Waveform sample interval in seconds }
          @endrow
          @startrow
	     @cell{ Points }
             @cell{ The number of points in the waveform. This optional argument can be
                    used to obtain the number of points if it is different per site.
                    Note that for complex and polar coordinates twice as many array elements will be read.}
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
                  
        - #ERR_INVALID_PARAMETER - One or more expected files have not
        been found or a file doesn't adhere to the AWAV format.

        @par Examples
        
        @code
// The following example loads a DSP instrument with a complex arbitrary 
// multisite waveform from a file:

FloatM1D 	MyWaveData;
FloatM		MySampleInterval;
UnsignedM	MyPointsCount;
IO.ReadWave ("my_wave_file", WAVE_CRECT, MyWaveData, MySampleInterval, MyPointsCount);
DSP.DefineComplexWaveform ("MyWaveform", MyPins);
DSP.SetSampleRate ("MyWaveform", 1/MySampleInterval);
DSP.LoadWaveform ("MyWaveform", MyWaveData);
        @endcode
        @par See Also

        - @ref SetWavePath() - Sets the path to analog waveform.
        - @ref WriteWave() - Writes an analog waveform to a file.

        */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval);

		/** See @ref ReadWave() */
      	static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, FloatM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedS1DRef Data, FloatSRef SampleInterval, UnsignedSRef Points);
		/** See @ref ReadWave() */
        static void	ReadWave(const StringS& Name, const WaveTypeS& Type, UnsignedM1DRef Data, FloatMRef SampleInterval, UnsignedMRef Points);

        
	/**
        @par Synopsis
        
        - IO.WriteWave(Name, Data, SampleInterval);
        - IO.WriteWave(Name, Data, SampleInterval, Points);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name  }
             @cell{ I }
             @cell{ Waveform Filename }
          @endrow
          @startrow
             @cell{ WaveTypeS Type  }
             @cell{ I }
             @cell{ #WAVE_RRECT\, #WAVE_CRECT\, #WAVE_POLAR }
          @endrow
          @startrow
	         @cell{ FloatS1D\, FloatM1D\, UnsignedS1D\, UnsignedM1D Data }
             @cell{ I }
             @cell{ Waveform data }
          @endrow
          @startrow
	     @cell{ FloatS\, FloatM SampleInterval }
             @cell{ I }
             @cell{ Sample interval in seconds }
          @endrow
          @startrow
	     @cell{ UnsignedS\, UnsignedM Points }
             @cell{ I }
             @cell{ Number of points in the waveform }
          @endrow
        @endtable
         
        @par Description
                  
        This routine writes an analog time-domain waveform to Analog Wave Tool (AWAV) files.

	    If the Data argument is of a site-less type, the name of the output file is "<Name>.awav". 
        The SampleInterval and Points arguments must be of a site-less type, too.

	    If the Data argument is of a multi-site type, a file is written for each active site. 
        The names of the output files follow the format "<Name>_site<N>.awav", 
        where N is the number of an active site. 
        The SampleInterval and Points arguments must also be of a multi-site type.

        The file path is the program directory by default. The file
        path can be changed using @ref SetWavePath().

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of the fle to which waveform data will be written }
          @endrow
          @startrow
             @cell{ Type }
             @cell{ The type of data in the %file: 
                   - #WAVE_RRECT - Real rectangular coordinates\, the file contains the Y values only.
                   - #WAVE_CRECT - Complex rectangular coordinates\, the file contains the real and 
                     imaginary parts for each waveform point.
                   - #WAVE_POLAR - Polar coordinates\, the file contains the magnitude and 
                     phase for each waveform point.}
          @endrow
          @startrow
             @cell{ Data }
             @cell{ Waveform data array. For complex and polar waveforms each point occupies two adjacent
                    locations in the array where the real or magnitude component is first.}
          @endrow
          @startrow
	     @cell{ SampleInterval }
             @cell{ Waveform sample interval in seconds }
          @endrow
          @startrow
	     @cell{ Points }
             @cell{ The number of points in the waveform. This optional argument can be
                     used to obtain the number of points if it is different per site.
                     The number of points is determined from the data array size if this argument is omitted.
                     
                     Note that for complex and polar coordinates twice as many array elements need to be present.}
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors

        - #ERR_GENERIC_CRITICAL - An attempt to write a file has failed.

        @par Examples

        @code
// The following example reads a waveform from a DSP instrument
// and saves it into a file:

DSP.DefineWaveform (MyWaveform, MyPin);
DSP.SetSampleRate (MyWaveform, 1MHz);
DSP.SetPoints (MyWaveform, 1000);
DSP.SetRange (MyWaveform, 1.25V);
DSP.SetLowPassFilter( MyWaveform, DSP_FILTER_LOW_PASS, 10kHz);
DSP.Select (MyWaveform, MyPin);
DSP.Prepare();
DSP.Start (MyPin);
...
FloatM1D MyWaveData;
DSP.ReadWaveform(MyWaveform, MyPin, MyWaveData, 0V);
IO.WriteWave ("my_wave_file", WAVE_RRECT, MyWaveData, 1/1MHz);
        @endcode

        @par See Also
                
        - @ref SetWavePath() - Sets the path to analog waveform.
        - @ref ReadWave() - Reads an analog waveform from a file.
        */

   	static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval);

		/** See @ref WriteWave() */
      	static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const FloatM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedS1D& Data, const FloatS& SampleInterval, const UnsignedS& Points);
		/** See @ref WriteWave() */
        static void	WriteWave(const StringS& Name, const WaveTypeS& Type, const UnsignedM1D& Data, const FloatM& SampleInterval, const UnsignedM& Points);


         /** @} */
        };
    
        extern UTL_IO IO;       /**< Instantiated class for @ref IOAPIs "IO.*" built-in I/O functions */
}        

