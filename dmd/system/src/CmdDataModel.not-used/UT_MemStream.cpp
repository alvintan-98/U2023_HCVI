#include <fstream>
#include <iostream>
#include "stdlib.h"
#include "CSCMemStreamULongs.h"
#include "CSCMemStreamStrings.h"

int main(int argc, char *argv[])
{
	const unsigned int numULongs = 20;
	CSCMemStreamULongs uLongStream1;
	for (unsigned long i = 0; i < numULongs; ++i) {
		uLongStream1.addData(i);
	}
	std::string buffer;
	uLongStream1.toBuffer(buffer);
	CSCMemStreamULongs *uLongStream2 =
	  dynamic_cast<CSCMemStreamULongs*>(CSCCmdResult::getObject(buffer));
	if (uLongStream2 == 0) {
		std::cerr << "UT_MemStream - CSCCmdResult::getObject() - FAILED"
		  << std::endl;
		return EXIT_FAILURE;
	}
	const std::vector<unsigned long>&uLongData = uLongStream2->getData();
	unsigned int ii = 0;
	for ( ; ii < uLongData.size(); ++ii) {
		if (ii != uLongData[ii]) {
			break;
		}
	}
	delete uLongStream2;
	if (ii != numULongs) {
		std::cerr << "UT_MemStream - CSCMemStreamULongs - FAILED" << std::endl;
		return EXIT_FAILURE;
	}

	CSCMemStreamStrings stringStream1;
	std::ifstream s("/vobs/dmd/system/src/CmdDataModel/UT_MemStream.cpp");
	if (s) {
		while (!s.eof()) {
			char b[1024];
			s.getline(b, sizeof(b));
			stringStream1.addData(b);
		}
	}
	// Force a single write into multiple buffers.
	std::string bigString;
	for (unsigned int i = 0; i < 4 * CSCMemStream::Buffer::Size; ++i) {
		bigString += '0' + i % 10;
	}
	stringStream1.addData(bigString);
	stringStream1.toBuffer(buffer);
	CSCMemStreamStrings *stringStream2 =
	  dynamic_cast<CSCMemStreamStrings*>(CSCCmdResult::getObject(buffer));
	if (stringStream2 == 0) {
		std::cerr << "UT_MemStream - CSCCmdResult::getObject() - FAILED"
		  << std::endl;
		return EXIT_FAILURE;
	}
	const std::vector<std::string>&data1 = stringStream1.getData();
	const std::vector<std::string>&data2 = stringStream2->getData();
	std::vector<std::string>::const_iterator pos1 = data1.begin();
	std::vector<std::string>::const_iterator pos2 = data2.begin();
	for ( ; pos1 != data1.end() && pos2 != data2.end(); ++pos1, ++pos2) {
		if (*pos1 != *pos2) {
			break;
		}
	}
	delete stringStream2;
	if (pos1 != data1.end() || pos2 != data2.end()) {
		std::cerr << "UT_MemStream - CSCMemStreamStrings - FAILED" << std::endl;
		return EXIT_FAILURE;
	}

	std::cout << "UT_MemStream - PASSED" << std::endl;
	return EXIT_SUCCESS;
}
