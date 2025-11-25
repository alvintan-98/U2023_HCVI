#ifndef TMSREGISTERS_HXX
#define TMSREGISTERS_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Definitions and includes for Registers and Memory
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdio.h>
#include <string.h>
#include <evPin.hxx>

#undef READ_ONLY
#undef NORMAL_TYPE
#undef WRITE_ONLY

#ifdef TMS_SIM
extern unsigned int *TMSSimMemoryMap( unsigned int * );
#endif

// Combining the common code to evRegisterBase from both other real classes

class evRegisterBase {
	protected:
		static int GlobalVerbose;
		static unsigned int Storage;	// in-case someone goof'd and attempt to address a non-existing register
		const char *RegName;

		// The default and copy constructor should not be called.
		// Pass object by reference.
		evRegisterBase() : RegName(NULL) {}
		evRegisterBase(evRegisterBase & /* From */) : RegName(NULL) {}

	public:
		// Each type is mutually exclusive, for each type there are 8 type-specific
		//   flags, each of these flags should also contain the identity of the type
		//   in them.  Type specific flags should not be mixed from one type to another.
		typedef enum {
			INVALID_TYPE     = 0x0000,	// All: Invalid type (default)
			READ_ONLY        = 0x0001,	// All: Read only
			WRITE_ONLY       = 0x0002,	// All: Write only
			READ_WRITE       = 0x0003,	// All: Read/write
			SOFTWARE_ONLY    = 0x0004,	// All: Software simulated only
			FLOATING_POINT   = 0x0008,	// All: Floating point
			REGISTER_TYPE    = 0x1000,	// Type: Register type
			MEMORY_TYPE      = 0x2000,	// Type: Memory type
			MEMORY_MAPPED    = 0x2010,	// Memory Specific: Direct mapping
			POINTER_PORT     = 0x2020,	// Memory Specific: Address pointer/Data port
			AUTOINCREMENT    = 0x2040	// Memory Specific: Pointer port that auto-increments
		} evRegType;

		// Low-level reads and writes 
		unsigned int lRead(unsigned int *addr);
		unsigned int lWrite(unsigned int *addr, const unsigned int data);

		evRegisterBase(const char *name);

		~evRegisterBase();
		
		// Returns the element name
		const char *Name() { return RegName; }
		// Returns a register type
		virtual const evRegType Type();

		// Returns the number of instances
		virtual const unsigned int Instances(void);
		// Returns the address of the specified element
		virtual unsigned int *Address(const evTestCh &inst);
		// Reads the register and returns the read value
		virtual const unsigned int Read(const evTestCh &inst);
		// Writes the register and returns the written value
		virtual unsigned int Write(const evTestCh &inst, const unsigned int data);
		// Floating point read (only valid for certain registers)
		virtual float ReadF(const evTestCh &inst);
		// Floating point write (only valid for certain registers)
		virtual float WriteF(const evTestCh &inst, const float data);
};

class evRegister : public evRegisterBase {
	private:

		// The default and copy constructor should not be called.
		// Pass object by reference.
		evRegister() : evRegisterBase() {}
		evRegister(evRegister &From) : evRegisterBase(From) {}
		
	public:

		evRegister(const char *regname) : evRegisterBase(regname) { }
		~evRegister() { }

};


class evMemory : public evRegisterBase {
	private:
		// The default and copy constructor should not be called.
		// Pass object by reference.
		evMemory() : evRegisterBase() {}
		evMemory(evMemory &From) : evRegisterBase(From) {}
		
	public:
		evMemory(const char *memoryname) : evRegisterBase(memoryname) { }
		~evMemory() { }
		
		// Returns the address of the specified memory
		virtual unsigned int *Address(const evTestCh &inst);
		// Returns the address of the specified memory location
		virtual unsigned int *Address(const evTestCh &inst, const unsigned int offset);
		// Reads the specified memory and returns the read value
		virtual const unsigned int Read(const evTestCh &inst);
		// Reads the specified memory location and returns the read value
		virtual const unsigned int Read(const evTestCh &inst, const unsigned int offset);
		// Writes the specified memory and returns the written value
		virtual unsigned int Write(const evTestCh &inst, const unsigned int data);
		// Writes the specified memory location and returns the written value
		virtual unsigned int Write(const evTestCh &inst, const unsigned int offset, const unsigned int data);
		// Floating point read (only valid for certain memory)
		virtual float ReadF(const evTestCh &inst);
		// Floating point read (only valid for certain memory)
		virtual float ReadF(const evTestCh &inst, unsigned int offset);
		// Floating point write (only valid for certain memory)
		virtual float WriteF(const evTestCh &inst, const float data);
		// Floating point write (only valid for certain memory)
		virtual float WriteF(const evTestCh &inst, unsigned int offset, const float data);

		// Returns the Memory Size
		virtual const unsigned int MemorySize(void);
		
		virtual int seek(const evTestCh &inst, unsigned int offset);
		virtual unsigned int tell(const evTestCh &inst);
		virtual int ReadS(unsigned int *ptr, int NumLongWords);
		virtual int WriteS(unsigned int *ptr, int NumLongWords);
};

// Cache class for holding on to strings of registers we want to re-execute

class evRegCache {
	private:
		struct CacheEntry {
			evRegisterBase    *Reg;
			int                Inst;
			unsigned int      Data;
		};
	private:
		CacheEntry            *Entries;		 // Pointer to cache entries
		int                    UsedEntries;	 // Number of used entries
		int                    NumEntries;   // Number of allocated entries
	private:
		// Resize the internal array
		void internal_resize(int new_size);

		// Used for Dump, converts an unsigned int to a binary string
		char* internal_to_binary(unsigned int val);
	public:
		// Default constructor
		evRegCache(void);

		// Copy constructor
		evRegCache(evRegCache &copy);

		// Constructor with presizing
		evRegCache(int presize);

		// Get the length of the cache
		int Length(void);

		// Write and Append to cache
		void WriteAppend(evRegisterBase &reg, int inst, unsigned int data);

		// Append to cache
		void Append(evRegisterBase &reg, int inst, unsigned int data);

		// Assignment operator
		evRegCache& operator=(evRegCache &copy);

		// Playback the execution
		void Execute(void);

		// Dump the execution to stdout
		void Dump(void);

		// Default destructor
		~evRegCache();
};

#endif // TMSREGISTERS_HXX
