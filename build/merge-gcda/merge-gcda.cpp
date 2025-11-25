#include <iostream>
#include <fstream>
#include <stdlib.h>

using namespace std;


// These are the various tags that we expect to be in the .gcda file.

const unsigned int TAG_FUNCTION 	= 0x01000000;
const unsigned int TAG_COUNTER	= 0x01a10000;
const unsigned int TAG_OBJECT_SUMMARY	= 0xa1000000;
const unsigned int TAG_PROGRAM_SUMMARY	= 0xa3000000;


//-----------------------------------------------------------------------------
//
// Give up if something goes wrong.
//
//-----------------------------------------------------------------------------

static void errorExit(const char *message)
{
	cerr << "Error: " << message << endl;
	exit(1);
}


//-----------------------------------------------------------------------------
//
// Read an unsigned 32-bit value from the input stream.
//
//-----------------------------------------------------------------------------

static unsigned int readU32(fstream &input)
{
	unsigned int value = 0;

	input.read((char *)&value, sizeof(value));

	return value;
}


//-----------------------------------------------------------------------------
//
// Read an unsigned 64-bit value from the input stream.
//
//-----------------------------------------------------------------------------

static unsigned long long readU64(fstream &input)
{
	unsigned long long value = 0;

	input.read((char *)&value, 8);

	return value;
}


//-----------------------------------------------------------------------------
//
// Write an unsigned 32-bit value into the output stream.
//
//-----------------------------------------------------------------------------

static void writeU32(unsigned int value, fstream &output)
{
	output.write((char *)&value, 4);
}


//-----------------------------------------------------------------------------
//
// Write an unsigned 64-bit value into the output stream.
//
//-----------------------------------------------------------------------------

static void writeU64(unsigned long long value, fstream &output)
{
	output.write((char *)&value, 8);
}


//-----------------------------------------------------------------------------
//
// Confirm that the next value in the input stream matches the expected value.
//
//-----------------------------------------------------------------------------

static void compareU32(unsigned int expected, fstream &into, const char *message)
{
	if (expected != readU32(into))
		errorExit(message);
}


//-----------------------------------------------------------------------------
//
// Confirm that the next value in the input stream matches the expected value.
//
//-----------------------------------------------------------------------------

static void compareU64(unsigned long long expected, fstream &into, const char *message)
{
	if (expected != readU64(into))
		errorExit(message);
}


//-----------------------------------------------------------------------------
//
// Add the specified value to the stream's value and write it back out again.
//
//-----------------------------------------------------------------------------

static void accumulateU32(unsigned int value, fstream &into)
{
	signed int pos = into.tellg();

	unsigned int total = value + readU32(into);

	into.seekp(pos, ios_base::beg);
	writeU32(total, into);
	into.seekg(pos+4, ios_base::beg);
}


//-----------------------------------------------------------------------------
//
// Add the specified value to the stream's value and write it back out again.
//
//-----------------------------------------------------------------------------

static void accumulateU64(unsigned long long value, fstream &into)
{
	signed int pos = into.tellg();

	unsigned long long total = value + readU64(into);

	into.seekp(pos, ios_base::beg);
	writeU64(total, into);
	into.seekg(pos+8, ios_base::beg);
}


//-----------------------------------------------------------------------------
//
// Find the maximum of the specified value and the stream's value,
// and then write it back out again.
//
//-----------------------------------------------------------------------------

static void maximizeU64(unsigned long long value, fstream &into)
{
	streampos pos = into.tellg();
	value = std::max(value, readU64(into));

	into.seekp(pos, ios_base::beg);
	writeU64(value, into);
}


//-----------------------------------------------------------------------------
//
// Merge the contents of two .gcda files.
//
// Usage: merge-gcda from.gcda into.gcda
//
// The contents of the into.gcda file will be updated.
//
//-----------------------------------------------------------------------------

int main(int argc, const char *argv[])
{
	if (argc != 3)
		errorExit("usage: merge-gcda from.gcda into.gcda");

	fstream from(argv[1], ios_base::in);
	if (!from.good())
		errorExit("cannot open input file");

	fstream into(argv[2], ios_base::in|ios_base::out);
	if (!into.good())
		errorExit("cannot open input file");

	// Compare the header.

	if (readU32(from) != 0x67636461)	// = "gcda"
		errorExit("not a gcda file");
	if (readU32(into) != 0x67636461)	// = "gcda"
		errorExit("not a gcda file");

	compareU32(readU32(from), into, "different gcc versions");
	compareU32(readU32(from), into, "different builds");

	// Now merge all the tags.

	unsigned int tag;

	while ((tag = readU32(from)) != 0)
	{
		unsigned int length = readU32(from);

		if (!from.good() || !into.good())
			errorExit("unexpected end of file");

		compareU32(tag, into, "tags differ");
		compareU32(length, into, "tag lengths differ");

		switch(tag)
		{
		case TAG_FUNCTION:
			for (unsigned int i = 0; i < length/2; ++i)
				compareU64(readU64(from), into, "functions differ");
			break;

		case TAG_COUNTER:
			for (unsigned int i = 0; i < length/2; ++i)
				accumulateU64(readU64(from), into);
			break;

		case TAG_OBJECT_SUMMARY:
		case TAG_PROGRAM_SUMMARY:
			if (length != 9)
				errorExit("unexpected length");

			compareU32(readU32(from), into, "checksum differs");
			compareU32(readU32(from), into, "counters differs");
			accumulateU32(readU32(from), into);	// Number of runs.
			accumulateU64(readU64(from), into);	// Sum of all counters.
			maximizeU64(readU64(from), into);	// Max value on a single run.
			accumulateU64(readU64(from), into);	// Sum of max values.
			break;

		default:
			cerr << "Unexpected tag: " << hex << tag << dec << endl;
			errorExit("unknown tag");
		}
	}
}

