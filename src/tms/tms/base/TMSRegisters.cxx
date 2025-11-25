//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Code for Registers and Memory
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdio.h>

#include <tms/TMSBoards.hxx>
#include <tms/TMSRegisters.hxx>

extern boolean print_hw;

int evRegisterBase::GlobalVerbose			= 0;
unsigned long evRegisterBase::Storage		= 0;


evRegisterBase::
evRegisterBase(const char *name) : RegName(NULL) 
{ 
	RegName = name;
}

evRegisterBase::
~evRegisterBase() 
{
	RegName = NULL;
}


unsigned long evRegisterBase::
lRead(unsigned long *addr) 
{
#ifdef TMS_SIM
    unsigned long data = *(TMSSimMemoryMap(addr));
#else
	unsigned long data = *addr;
#endif
    //	if (GlobalVerbose) fprintf(stderr,"\t%10s lRead(0x%08X) = \t 0x%08X\n", Name(), addr, data);
	//if (print_hw)
    //    {
    //    if (strcmp(Name(), "DPRO_lite.HFLHPORT") != 0)
    //        printf("\t%10s lRead(0x%08X) = \t 0x%08X\n", Name(), addr, data);
    //    }
	return(data);
}

unsigned long evRegisterBase::
lWrite(unsigned long *addr, const unsigned long data) 
{
    //  if (GlobalVerbose) fprintf(stderr,"\t%10s lWrite(0x%08X) = \t 0x%08X\n", Name(), addr, data);
//if (print_hw)
//        {
//        if (strcmp(Name(), "DPRO_lite.HFLHPORT") != 0)
//            printf("\t%10s lWrite(0x%08X) = \t 0x%08X\n", Name(), addr, data);
//        }
#ifdef TMS_SIM
	*(TMSSimMemoryMap(addr)) = data;
#else
	*addr = data;
#endif
	return(data);
}

unsigned long evRegisterBase::
Write(const evTestCh &inst, const unsigned long data)
{
	if (GlobalVerbose) fprintf(stderr,"\t%10s Write[%04d] = \t 0x%08X\n", Name(), int(inst), data);
	*(Address(inst)) = data;
	return(data);
}

const unsigned long evRegisterBase::
Read(const evTestCh &inst)
{
	unsigned long data = *(Address(inst));
	if (GlobalVerbose) fprintf(stderr,"\t%10s Read[%04d] = \t 0x%08X\n", Name(), int(inst), data);
	return(data);
}

float evRegisterBase::
ReadF(const evTestCh &inst)
{
	if (GlobalVerbose) fprintf(stderr,"\t%10s ReadF[%04d] = \t NAN\n", Name(), int(inst));
	return(0.0);
}

float evRegisterBase::
WriteF(const evTestCh &inst, const float )          //data is not use in the method which generates warning
//WriteF(const evTestCh &inst, const float data)
{
	if (GlobalVerbose) fprintf(stderr,"\t%10s WriteF[%04d] = \t NAN\n", Name(), int(inst));
	return(0.0);
}

unsigned long *evRegisterBase::
Address(const evTestCh &inst)
{
	if (GlobalVerbose) fprintf(stderr,"\t%10s Address[%04d] = \t 0x%08X (fake)\n", Name(), int(inst), &(Storage) );
	return (&(Storage));
}

const unsigned long evRegisterBase::
Instances()
{
	return 0;
}

const evRegisterBase::evRegType evRegisterBase::
Type()
{
	return(INVALID_TYPE);
}


unsigned long *evMemory::
Address(const evTestCh &inst, const unsigned long offset) {
	if (GlobalVerbose) fprintf(stderr,"\t%10s Address[%04d,%04d] = \t 0x%08X (fake)\n", Name(), int(inst), int(offset), &(Storage) );
	return (&(Storage));
}

unsigned long *evMemory::
Address(const evTestCh &inst) {
	return Address(inst, 0);
}

const unsigned long evMemory::
Read(const evTestCh &inst, const unsigned long offset) {
	unsigned long data = *( Address(inst,offset) );
	if (GlobalVerbose) fprintf(stderr,"\t%10s Read[%04d,%04d] = \t 0x%08X\n", Name(), int(inst), int(offset), data);
	return(data);
}

const unsigned long evMemory::
Read(const evTestCh &inst) {
	return Read(inst, 0);
}

unsigned long evMemory::
Write(const evTestCh &inst, const unsigned long offset, const unsigned long data) {
	if (GlobalVerbose) fprintf(stderr,"\t%10s Write[%04d,%04d] = \t 0x%08X\n", Name(), int(inst), int(offset), data);
	*(Address(inst, offset)) = data;
	return(data);
}

unsigned long evMemory::
Write(const evTestCh &inst, const unsigned long data) {
	return Write(inst, 0, data);
}

float evMemory::
ReadF(const evTestCh &inst, unsigned long offset) {
	if (GlobalVerbose) fprintf(stderr,"\t%10s ReadF[%04d,%04d] = \t NAN\n", Name(), int(inst), int(offset) );
	return(0.0);
}

float evMemory::
ReadF(const evTestCh &inst) {
	return ReadF(inst, 0);
}

float evMemory::
WriteF(const evTestCh &inst, unsigned long offset, const float ) {    //data is not use in method which generates warning
//WriteF(const evTestCh &inst, unsigned long offset, const float data) {
	if (GlobalVerbose) fprintf(stderr,"\t%10s WriteF[%04d,%04d] = \t NAN\n", Name(), int(inst), int(offset) );
	return(0.0);
}

float evMemory::
WriteF(const evTestCh &inst, const float data) {
	return WriteF(inst, 0, data);
}

const unsigned long evMemory::
MemorySize(void) {
	return 0;
}

int evMemory::
seek(const evTestCh &, unsigned long ) {   //inst and offset are not use in method which generate warning
// seek(const evTestCh &inst, unsigned long offset) {
	// Not implemented yet!  (for simulated and real pointer port memories)
	return 0;
}

unsigned long evMemory::
tell(const evTestCh &) {     //inst is not use in method which generates warning
// tell(const evTestCh &inst) {
	// Not implemented yet!  (for simulated and real pointer port memories)
	return 0;
}

int evMemory::
ReadS(unsigned long *, int ) {     //ptr, and NumLongWords are not use in the method which generate warning
//Read(unsigned long *ptr, int NumLongWords) {
	// Not implemented yet!  (for simulated and real pointer port memories)
	return 0;
}

int evMemory::
WriteS(unsigned long *, int ) {     //ptr, and NumLongWords are not use in the method which generate warning
//Write(unsigned long *ptr, int NumLongWords) {
	// Not implemented yet!  (for simulated and real pointer port memories)
	return 0;
}

// Resize the internal array
void evRegCache::
internal_resize(int new_size) {
	if( new_size > NumEntries ) {
		CacheEntry *new_ents = new CacheEntry[new_size];
		if( NumEntries ) {
			memcpy(new_ents, Entries, sizeof(CacheEntry) * NumEntries );
			delete Entries;
			memset(&new_ents[NumEntries], 0,  sizeof(CacheEntry) *
				(new_size - NumEntries) );
		} else {
			memset(new_ents, 0,  sizeof(CacheEntry) * new_size );
		}
		Entries = new_ents;
		NumEntries = new_size;
	} else if( new_size < NumEntries ) {
		CacheEntry *new_ents = new CacheEntry[new_size];
		memcpy(new_ents, Entries, sizeof(CacheEntry) * new_size );
		delete Entries;
		Entries = new_ents;
		NumEntries = new_size;
		if( UsedEntries > new_size )
			UsedEntries = new_size;
	}
}

// Used for Dump, converts an unsigned long to a binary string
char* evRegCache::
internal_to_binary(unsigned long val) {
	static char bin[36];
	char *ptr = &bin[34];
	int iter = 0;

	strcpy(bin, "00000000 00000000 00000000 00000000");
	while( val && ( ptr - bin >= 0 ) ) {
		if( val & 1 )
			*ptr = '1';

		val >>= 1;
		
		iter++;

		// Add the extra spaces in
		if( ( ( iter & 0x7 ) == 0 ) )
			ptr--;

		ptr--;
	}
	return (char*) &bin;
}

// Default constructor
evRegCache::
evRegCache(void) : Entries(NULL), NumEntries(0), UsedEntries(0) { }

// Copy constructor
evRegCache::
evRegCache(evRegCache &copy) : Entries(NULL), NumEntries(0), UsedEntries(0) {
	operator=(copy);
}

// Constructor with presizing
evRegCache::
evRegCache(int presize) : Entries(NULL), NumEntries(0), UsedEntries(0) {
	internal_resize(presize);
}



// Append to cache
void evRegCache::
Append(evRegisterBase &reg, int inst, unsigned long data) {
	// Make more space if we need it
	if( UsedEntries == NumEntries )
		internal_resize( NumEntries + 10 );
	
	// Add the entry
	Entries[UsedEntries].Reg =  &reg;
	Entries[UsedEntries].Inst = inst;
	Entries[UsedEntries].Data = data;

	// Bump the used entries
	UsedEntries++;
}

// Assignment operator
evRegCache& evRegCache::
operator=(evRegCache &copy) {
	// Delete the old entries if they exist
	if( Entries )
		delete Entries;

	// Make a new entry list
	Entries = new CacheEntry[copy.NumEntries];

	// Copy the new list over
	memcpy(Entries, copy.Entries, sizeof(CacheEntry) * copy.NumEntries);

	// Set the internals
	NumEntries = copy.NumEntries;
	UsedEntries = copy.UsedEntries;
    return *this;
}

// Playback the execution
void evRegCache::
Execute(void) {
	CacheEntry *ent;
	int iter;

	// Blast through all the writes
	for(iter=0;iter<UsedEntries;iter++) {
		ent = &Entries[iter];
		ent->Reg->Write(ent->Inst, ent->Data);
	}
}
		
// Dump the execution to stdout
void evRegCache::
Dump(void) {
	CacheEntry *ent;
	int iter;

	printf(
		"                                    33222222 22221111 11111100 00000000\n"
		" Ent       Register       Instance  10987654 32109876 54321098 76543210\n"
		"------------------------------------------------------------------------\n" );

	// Blast through all the writes
	for(iter=0;iter<UsedEntries;iter++) {
		ent = &Entries[iter];
		printf("[%3d] %-20s %7d  %32s\n", iter, ent->Reg->Name(),
			ent->Inst, internal_to_binary(ent->Data) );
	}

	printf("\n");
}

// Default destructor
evRegCache::
~evRegCache() {
	if( Entries ) {
		delete Entries;
	}
}
