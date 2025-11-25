/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include <vector>
#include <string>

#include <cstring>


// Make sure the structures are packed and that doesn't depend on 32 vs. 64-bit
// Linux:
#pragma pack(1)

// Revision numbers for the cal file infrastructure:
#define UTL_CALFILE_MAJOR_REV			1
#define UTL_CALFILE_MINOR_REV			0

class UTL_CALFILE;

// Calibration file record types
enum UTL_CALFILE_REC_TYPE
{
    // Master record. Contains file size and time, user and internal revision numbers.
	UTL_CALFILE_REC_TYPE_MASTER,				

    // A record indicating the beginning of a named scope (aka section).
	UTL_CALFILE_REC_TYPE_SCOPE,				

    // A record indicating the end of the last open scope (aka section).
	UTL_CALFILE_REC_TYPE_SCOPE_END,				

    // A record contaning a named double value
	UTL_CALFILE_REC_TYPE_DOUBLE,				

    // A record contaning a named double array value
	UTL_CALFILE_REC_TYPE_DOUBLE_ARRAY,				

    // A record contaning a named float value
	UTL_CALFILE_REC_TYPE_FLOAT,				

    // A record contaning a named float array
	UTL_CALFILE_REC_TYPE_FLOAT_ARRAY,				

    // A record contaning a named int value
	UTL_CALFILE_REC_TYPE_INT,				

    // A record contaning a named int array
	UTL_CALFILE_REC_TYPE_INT_ARRAY,				

    // A record contaning a named unsigned value
	UTL_CALFILE_REC_TYPE_UNSIGNED,				

    // A record contaning a named unsigned array
	UTL_CALFILE_REC_TYPE_UNSIGNED_ARRAY,				

    // A record contaning a named string value
	UTL_CALFILE_REC_TYPE_STRING,				

    // The maximum record type number
	UTL_CALFILE_REC_TYPE_MAX = UTL_CALFILE_REC_TYPE_STRING, // Bump this up when adding new types
    
    // A bit of the record type field indicating if the record has valid data in it. The caller can set it as they wish.
	UTL_CALFILE_REC_VALID_BIT = 128			// Use the MSB of this byte for the valid flag				
};


// Base calibration file record class

class UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    struct fields_t
    {
	    uint8_t 	Type;			// Record type
	    uint32_t 	Size;	        // Record size
    } Fields;
	const char* 	Name;			// Record name
	const int8_t* 	Data;			// Data location in buffer in read mode

protected:
    
	// Text indentation for printing

    static std::string TextIndent;
    
	// Copy constructor 
	UTL_CALFILE_REC (const UTL_CALFILE_REC* other)
    {
    	Name = other->Name; 
     	Fields = other->Fields;
        Data = other->Data;
    }

	// Constructor for write mode. It stores the parameters in the object.
	UTL_CALFILE_REC (const char* name, UTL_CALFILE_REC_TYPE type, bool valid)
    {
    	Name = name; 
     	Fields.Type = (uint8_t)(type + ((valid) ? UTL_CALFILE_REC_VALID_BIT: 0));
        Fields.Size = GetBaseSize();
        Data = NULL;
    }

	// Constructor for read mode. It loads the parameters from the passed pointer to the read buffer.
	UTL_CALFILE_REC (const int8_t* data)
    {
    	Fields = *(fields_t*)(data);
		Name = (const char*)(data + sizeof(fields_t));
        Data = data;
    }
        
	// Sets the binary size of the record by automatically adding the base object size.
    void SetSize(uint32_t size)
    {Fields.Size = GetBaseSize() + size;}    

    // Returns the record's binary size
    uint32_t GetSize() const
    {return Fields.Size;}    

    // Returns the binary size of the base object itself.
    uint32_t GetBaseSize() const
    {return sizeof(fields_t) + strlen(Name) + 1;} // +1 for string termination

    // Translates the object content into binary and stores it at the passed pointer.
    virtual void GetBinary(int8_t* data) const
    {
		*(fields_t*)(data) = Fields;
    	strcpy ((char*)(data + sizeof(fields_t)), Name);
    }

    // Returns the pointer to the object data in the read buffer (in read mode only).
    const int8_t *GetDataPointer() const
    {return Data;} 

public:
    virtual ~UTL_CALFILE_REC() {}

    // Obtains the record name.
    const char* GetName() const
    {return Name;}

    // Obtains the record type.
    UTL_CALFILE_REC_TYPE GetType() const
    {return (UTL_CALFILE_REC_TYPE)(Fields.Type & ~UTL_CALFILE_REC_VALID_BIT);}

    // Obtains the valid flag. The caller can set it upon construction in write mode.

    bool IsValid() const
    {return Fields.Type & UTL_CALFILE_REC_VALID_BIT;}
    
    // Obtains textual size and representation. Should be overridden in derived classes.
    virtual void GetText(std::string& text) const
    {
    	text += UTL_CALFILE_REC::TextIndent; text += Name; text += ':';
     	if (GetType() > UTL_CALFILE_REC_TYPE_MAX)
     		text += " Unrecognized or custom record type\n"; 
    }
};


// Master calibration record class
/* The calibration file begins with this record. It contains the file size and
   creation time plus version information. There are two types of version
   information - user and internal. The internal version pertains to the format
   of the records. The user version pertains to the actual collection of records 
   in a given file. If a new type of record is being added, the user version should
   be bumped up and the reader should use that to detect if the new record
   is present or not. The version information has major and minor revision numbers.
   The desired behavior for the reader is to refuse to read (i.e. error upon) 
   a file that has a greater major revision than it can recognize and ignore the 
   unknown records in case only the minor revision is higher that what it can 
   recognize. The master record is created automatically by the UTL_CALFILE
   class. */
class UTL_CALFILE_MASTER_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 
    
	struct fields_t
    {
    	uint32_t	FileSize;		// File size
		uint64_t	FileTime;		// Creation time
    	uint8_t 	MajorUserRev;	// User's major revision
    	uint8_t 	MinorUserRev;	// User's minor revision
    	uint8_t 	MajorIntrRev;	// Internal major revision
    	uint8_t 	MinorIntrRev;	// Internal minor revision
    } Fields;
    
	// Constructor for read mode:
	UTL_CALFILE_MASTER_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Fields = *(fields_t*)(data + GetBaseSize());}

	// Constructor for write mode:
	UTL_CALFILE_MASTER_REC (uint8_t major_rev, uint8_t minor_rev):
    	UTL_CALFILE_REC ("", UTL_CALFILE_REC_TYPE_MASTER, true)
    {
    	Fields.FileSize = 0;
        Fields.FileTime = (uint64_t)time (NULL); // it's 64-bit in Linux64
        Fields.MajorUserRev = major_rev;
        Fields.MinorUserRev = minor_rev;
        Fields.MajorIntrRev = UTL_CALFILE_MAJOR_REV;
        Fields.MinorIntrRev = UTL_CALFILE_MINOR_REV;
        SetSize(sizeof(fields_t));
    }

    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
        *(fields_t*)(data + GetBaseSize()) = Fields;
    }    

	// Save the file size:
    void SetFileSize(uint32_t size)		{Fields.FileSize = size;}

public:

    // Returns the text representation of the record for printing purposes.
    void GetText(std::string& text) const
    {
        char buff[1024];
        tm t;
        char acb[32];
        sprintf (buff, "File size: %d\nFile time: %sUser rev: %u.%u\nInternal rev: %u.%u\n\n",
        	Fields.FileSize, asctime_r(localtime_r((time_t*)&(Fields.FileTime), &t), acb), 
            Fields.MajorUserRev,	Fields.MinorUserRev,	
            Fields.MajorIntrRev,	Fields.MinorIntrRev);	
        text += buff;
    }

    // Returns the major user revision.
    uint8_t GetMajorRev() const			{return Fields.MajorUserRev;}

    // Returns the minor user revision.
    uint8_t GetMinorRev() const			{return Fields.MinorUserRev;}
    
    // Returns the creation time.
    time_t GetFileTime() const 			{return (time_t)Fields.FileTime;}
    
    // Returns the binary file size:
    uint32_t GetFileSize() const 		{return Fields.FileSize;}
};


// Calibration scope begin record class

class UTL_CALFILE_SCOPE_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

	// Constructor for read mode:
	UTL_CALFILE_SCOPE_REC (const int8_t* data): UTL_CALFILE_REC (data) {}

public:
	// Constructor for write mode
	UTL_CALFILE_SCOPE_REC (const char* name, bool valid = true) :
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_SCOPE, valid) {}

    // Obtains textual representation.
    void GetText(std::string& text) const
    {UTL_CALFILE_REC::GetText(text); text += '\n'; 
     UTL_CALFILE_REC::TextIndent += "  ";}
};


// Calibration scope end record class

class UTL_CALFILE_SCOPE_END_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

	// Constructor for read mode:
	UTL_CALFILE_SCOPE_END_REC (const int8_t* data): UTL_CALFILE_REC (data) {}
    
public:
	// Constructor for write mode
	UTL_CALFILE_SCOPE_END_REC (const char* name, bool valid = true) :
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_SCOPE_END, valid) {}

    // Obtains textual representation.
    void GetText(std::string& text) const
    {UTL_CALFILE_REC::TextIndent.erase(UTL_CALFILE_REC::TextIndent.length() - 2);}
};


// Double value record class

class UTL_CALFILE_DOUBLE_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    double Value;	// The value

	// Constructor for read mode:
	UTL_CALFILE_DOUBLE_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Value = *(double*)(data + GetBaseSize());}

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
        *(double*)(data + GetBaseSize()) = Value;
    }    

public:
	// Constructor for write mode
	UTL_CALFILE_DOUBLE_REC (const char* name, double value, bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_DOUBLE, valid)
    {Value = value; SetSize(sizeof(double));}    

	// Obtains the value
    double GetValue() const
    {return Value;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
        UTL_CALFILE_REC::GetText(text);
        char buff[32];
        sprintf (buff, " %.16e\n", Value);
        text += buff;
    }    
};


// Float value record class

class UTL_CALFILE_FLOAT_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    float Value;	// The value

	// Constructor for read mode:
	UTL_CALFILE_FLOAT_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Value = *(float*)(data + GetBaseSize());}

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
        *(float*)(data + GetBaseSize()) = Value;
    }    

public:
	// Constructor for write mode
	UTL_CALFILE_FLOAT_REC (const char* name, float value, bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_FLOAT, valid)
    {Value = value; SetSize(sizeof(float));}    

	// Obtains the value
    float GetValue() const
    {return Value;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
        UTL_CALFILE_REC::GetText(text);
        char buff[32];
        sprintf (buff, " %.8e\n", Value);
        text += buff;
    }    
};


// Unsigned value record class

class UTL_CALFILE_UNSIGNED_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    uint32_t Value;	// The value

	// Constructor for read mode:
	UTL_CALFILE_UNSIGNED_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Value = *(uint32_t*)(data + GetBaseSize());}

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
        *(uint32_t*)(data + GetBaseSize()) = Value;
    }    

public:
	// Constructor for write mode
	UTL_CALFILE_UNSIGNED_REC (const char* name, uint32_t value, bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_UNSIGNED, valid)
    {Value = value; SetSize(sizeof(uint32_t));}    

	// Obtains the value
    uint32_t GetValue() const
    {return Value;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
        UTL_CALFILE_REC::GetText(text);
        char buff[32];
        sprintf (buff, " %u\n", Value);
        text += buff;
    }    
};

// Int value record class

class UTL_CALFILE_INT_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    int32_t Value;	// The value

	// Constructor for read mode:
	UTL_CALFILE_INT_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Value = *(int32_t*)(data + GetBaseSize());}

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
        *(int32_t*)(data + GetBaseSize()) = Value;
    }    

public:
	// Constructor for write mode
	UTL_CALFILE_INT_REC (const char* name, int32_t value, bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_INT, valid)
    {Value = value; SetSize(sizeof(int32_t));}    

	// Obtains the value
    int32_t GetValue() const
    {return Value;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
        UTL_CALFILE_REC::GetText(text);
        char buff[32];
        sprintf (buff, " %d\n", Value);
        text += buff;
    }    
};


// String value record class

class UTL_CALFILE_STRING_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 

    const char* Value;	// The value

	// Constructor for read mode:
	UTL_CALFILE_STRING_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {Value = (const char*)(data + GetBaseSize());}

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
    	strcpy ((char*)(data + GetBaseSize()), Value);
    }    

public:
	// Constructor for write mode
	UTL_CALFILE_STRING_REC (const char* name, const char* value, bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_STRING, valid)
    {Value = value; SetSize(strlen(Value) + 1);}

	// Obtains the value
    const char* GetValue() const
    {return Value;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
        UTL_CALFILE_REC::GetText(text);
        text += ' ';
        text += Value;
        text += '\n';
    }    
};


// Double array record class

class UTL_CALFILE_DOUBLE_ARRAY_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 
    
    uint16_t		Size;	// The size
    const double*	Array;	// The array pointer

	// Constructor for read mode:
	UTL_CALFILE_DOUBLE_ARRAY_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {
    	uint32_t base_size = GetBaseSize();
    	Size = *(uint16_t*)(data + base_size);
        Array = (const double*)(data + base_size + sizeof(Size)); 
    }

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
    	uint32_t base_size = GetBaseSize();
        *(uint16_t*)(data + base_size) = Size;
        memcpy (data + base_size + sizeof(Size), Array, Size*sizeof(double));
    }    

public:
	// Constructor for write mode. Takes the record name, array size, array, and a valid flag.
	UTL_CALFILE_DOUBLE_ARRAY_REC (const char* name, uint16_t size, const double* array, 
    							  bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_DOUBLE_ARRAY, valid)
    {Size = size; Array = array; SetSize(sizeof(Size) + Size*sizeof(double));}    

	// Obtains the array and size
    const double* GetArray(uint16_t& size) const
    {size = Size; return Array;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
    	UTL_CALFILE_REC::GetText(text);
        char buff[32]; 
        const double* parr = Array;
        for (int i = Size; i--;)
        {
        	sprintf (buff, " %.16e", *parr++);
        	text += buff;
        }
        text += '\n';    
    }    
};


// Float array record class

class UTL_CALFILE_FLOAT_ARRAY_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 
    
    uint16_t		Size;	// The size
    const float*	Array;	// The array pointer

	// Constructor for read mode:
	UTL_CALFILE_FLOAT_ARRAY_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {
    	uint32_t base_size = GetBaseSize();
    	Size = *(uint16_t*)(data + base_size);
        Array = (const float*)(data + base_size + sizeof(Size)); 
    }

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
    	uint32_t base_size = GetBaseSize();
        *(uint16_t*)(data + base_size) = Size;
        memcpy (data + base_size + sizeof(Size), Array, Size*sizeof(float));
    }    

public:
	// Constructor for write mode. Takes the record name, array size, array, and a valid flag.
	UTL_CALFILE_FLOAT_ARRAY_REC (const char* name, uint16_t size, const float* array, 
    							  bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_FLOAT_ARRAY, valid)
    {Size = size; Array = array; SetSize(sizeof(Size) + Size*sizeof(float));}    

	// Obtains the array and size
    const float* GetArray(uint16_t& size) const
    {size = Size; return Array;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
    	UTL_CALFILE_REC::GetText(text);
        char buff[32]; 
        const float* parr = Array;
        for (int i = Size; i--;)
        {
        	sprintf (buff, " %.8e", *parr++);
        	text += buff;
        }
        text += '\n';    
    }    
};


// Int array record class

class UTL_CALFILE_INT_ARRAY_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 
    
    uint16_t		Size;	// The size
    const int*		Array;	// The array pointer

	// Constructor for read mode:
	UTL_CALFILE_INT_ARRAY_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {
    	uint32_t base_size = GetBaseSize();
    	Size = *(uint16_t*)(data + base_size);
        Array = (const int*)(data + base_size + sizeof(Size)); 
    }

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
    	uint32_t base_size = GetBaseSize();
        *(uint16_t*)(data + base_size) = Size;
        memcpy (data + base_size + sizeof(Size), Array, Size*sizeof(int));
    }    

public:
	// Constructor for write mode. Takes the record name, array size, array, and a valid flag.
	UTL_CALFILE_INT_ARRAY_REC (const char* name, uint16_t size, const int* array, 
    							  bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_INT_ARRAY, valid)
    {Size = size; Array = array; SetSize(sizeof(Size) + Size*sizeof(int));}    

	// Obtains the array and size
    const int* GetArray(uint16_t& size) const
    {size = Size; return Array;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
    	UTL_CALFILE_REC::GetText(text);
        char buff[32]; 
        const int* parr = Array;
        for (int i = Size; i--;)
        {
        	sprintf (buff, " %d", *parr++);
        	text += buff;
        }
        text += '\n';    
    }    
};


// Unsigned array record class

class UTL_CALFILE_UNSIGNED_ARRAY_REC: public UTL_CALFILE_REC
{
	friend class UTL_CALFILE; 
    
    uint16_t		Size;	// The size
    const unsigned*	Array;	// The array pointer

	// Constructor for read mode:
	UTL_CALFILE_UNSIGNED_ARRAY_REC (const int8_t* data): UTL_CALFILE_REC (data)
    {
    	uint32_t base_size = GetBaseSize();
    	Size = *(uint16_t*)(data + base_size);
        Array = (const unsigned*)(data + base_size + sizeof(Size)); 
    }

    // Obtain binary representation:
    void GetBinary(int8_t* data) const
    {
    	UTL_CALFILE_REC::GetBinary(data);
    	uint32_t base_size = GetBaseSize();
        *(uint16_t*)(data + base_size) = Size;
        memcpy (data + base_size + sizeof(Size), Array, Size*sizeof(unsigned));
    }    

public:
	// Constructor for write mode. Takes the record name, array size, array, and a valid flag.
	UTL_CALFILE_UNSIGNED_ARRAY_REC (const char* name, uint16_t size, const unsigned* array, 
    							  bool valid = true):
    	UTL_CALFILE_REC (name, UTL_CALFILE_REC_TYPE_UNSIGNED_ARRAY, valid)
    {Size = size; Array = array; SetSize(sizeof(Size) + Size*sizeof(unsigned));}    

	// Obtains the array and size
    const unsigned* GetArray(uint16_t& size) const
    {size = Size; return Array;}

    // Obtains textual representation
    void GetText(std::string& text) const
    {
    	UTL_CALFILE_REC::GetText(text);
        char buff[32]; 
        const unsigned* parr = Array;
        for (int i = Size; i--;)
        {
        	sprintf (buff, " %u", *parr++);
        	text += buff;
        }
        text += '\n';    
    }    
};


//-------------------------------- Calfile Class ------------------------------

// Calibration file access modes
enum UTL_CALFILE_MODE
{
    // Read access only
	UTL_CALFILE_MODE_READ,	

    // Write access only
	UTL_CALFILE_MODE_WRITE,
    
    // Write access with creation of a backup file for the old file
	UTL_CALFILE_MODE_WRITE_WITH_BACKUP,	// write only, but save the old file
};


// Calibration file search record modes
enum UTL_CALFILE_SEARCH_MODE
{
	// Skip scope and scope end records
	UTL_CALFILE_SEARCH_NO_SCOPE,		
    
    // Search for a scope record only
	UTL_CALFILE_SEARCH_SCOPE,			
    
    // Seard for a scope end record only
	UTL_CALFILE_SEARCH_SCOPE_END	
};

// Calibration file access class. 

class UTL_CALFILE 
{
	const char* 			FileName;		// File name with path
    FILE*					File;			// File stream
    UTL_CALFILE_MODE 		Mode;			// Access mode
    void*					StorageDetail;  // For derived classes (e.g. EEPROM address info)			
    int8_t*			    	Buffer;			// I/O buffer
    uint32_t				BufferSize;		// Buffer size
    uint32_t				BufferOrigin;	// Buffer offset in file
    uint32_t				BufferOffset;	// Offset of the next record to read from the buffer
    uint32_t				BufferTopOffset;// Offset past the end of last read or written record in buffer
    std::vector<uint32_t>	ScopeOffsets;	// Absolute offsets of the beginning of scopes
	uint32_t				CurrentScope;	// Current scope number
	UTL_CALFILE_MASTER_REC *MasterRec;		// Master rec
	UTL_CALFILE_REC 	   *LastRec;		// Last accessed rec
	bool					ErrorFlag;		// Indicates if an error has occurred    

	// Finds a record with mode:
    const UTL_CALFILE_REC* 	FindRecord(const char* name, 
    						UTL_CALFILE_SEARCH_MODE mode);

protected:    
	// Methods for storage access. Override these to support other storages.
    // Return true on success, false otherwise.    
    
    // Writes a block of binary data to the cal file storage.

    virtual bool WriteBlock (uint32_t offset, uint32_t size, const int8_t* data,
    						 void* storage_detail);

    // Reads a block of binary data from the cal file storage.

    virtual bool ReadBlock  (uint32_t offset, uint32_t size, int8_t* data,
        					 void* storage_detail);

    // Reports an error

    virtual void ReportError (const char* message);
    
public:
	// Constructor

	UTL_CALFILE (const char* file_name, uint8_t major_rev, uint8_t minor_rev,
    			 UTL_CALFILE_MODE mode, uint32_t buff_size = 16*1024*1024,
                 void* storage_detail = NULL);    			 

    // Destructor
	virtual ~UTL_CALFILE ();
    
    // Returns the minor user revision. Useful for read access.

    uint8_t GetMinorRev() const
    {return MasterRec->GetMinorRev();}
    
    // Returns the major user revision. Useful for read access.

    uint8_t GetMajorRev() const
    {return MasterRec->GetMajorRev();}
    
    // Returns the file creation time. Useful for read access.
    time_t GetTime() const
    {return MasterRec->GetFileTime();}
    
    // Returns the file size. Useful for read access.
    uint32_t GetSize() const
    {return MasterRec->GetFileSize();}

	// Clears the error flag. The ReportError method sets it.
    void ClearError () {ErrorFlag = false;}
    
    // Indicates if an error has occurred. The ReportError method sets the error flag.

    bool GetErrorFlag () const {return ErrorFlag;}

    // Searches for a scope record.

    const UTL_CALFILE_REC* FindScope(const char* name)
    {return FindRecord (name, UTL_CALFILE_SEARCH_SCOPE);}

    // Searches for the end record of the current scope.

    const UTL_CALFILE_REC* FindEndOfScope()
    {return FindRecord ("", UTL_CALFILE_SEARCH_SCOPE_END);}

    // Searches for a non-scope/scope-end record.

    const UTL_CALFILE_REC* FindRecord(const char* name)
    {return FindRecord (name, UTL_CALFILE_SEARCH_NO_SCOPE);}

    // Retrieves the next record

    const UTL_CALFILE_REC* NextRecord();

    // Retrieves the master record
	const UTL_CALFILE_MASTER_REC *GetMasterRecord()    
    {return MasterRec;}
    
    // Adds a record. 

    bool AddRecord(const UTL_CALFILE_REC& record);    
};

// Restore the default structure packing:
#pragma pack()
