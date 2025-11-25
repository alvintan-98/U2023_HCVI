#ifndef __ISG_COMMON_HELPER_TEMPLATES_AND_MACROS_H_INCLUDED__

#pragma once

template <typename T>
bool checkStreamState(T &whichStream, std::ostream& dumpTo) 
{
	bool ok = true;

	std::ios_base::io_state ioState = whichStream.rdstate();

	if (ioState & std::ios_base::eofbit) {
		dumpTo << "IO State: EOF BIT" << std::endl;
		ok = false;
	}
	if (ioState & std::ios_base::failbit) {
		dumpTo << "IO State: FAIL BIT" << std::endl;
		ok = false;
	}
	if (ioState & std::ios_base::badbit) {
		dumpTo << "IO State: BAD BIT" << std::endl;
		ok = false;
	}
	if (ioState & std::ios_base::goodbit) {
		dumpTo << "IO State: Good Bit" << std::endl;
	}

	return ok;
}
#if 0 // Not working in VS6, review later when I have time.

template <typename T>
bool binaryReadStream(T &whichStream, bool &whichData) {
// Special case as we could be using BOOL or bool

	std::streamsize readSize =
#ifdef _SCAN_bool_AS_BOOL_INT_
		sizeof(BOOL);
#else
		sizeof(bool);
#endif

	whichStream.read((char *)&whichData, readSize);
	return whichData;
}
#endif

template <typename T, typename R>
R binaryReadStream(T &whichStream, R &whichData) {

	whichStream.read((char *)&whichData, sizeof(R));
	return whichData;
}

#define __ISG_COMMON_HELPER_TEMPLATES_AND_MACROS_H_INCLUDED__
#endif // __ISG_COMMON_HELPER_TEMPLATES_AND_MACROS_H_INCLUDED__
