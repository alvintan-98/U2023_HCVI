// pinFileReader.cpp : Defines the entry point for the console application.
//

#include <cmos_curi_platform.h>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include "TTLPinData.h"
#include "common_helper.h"

#ifndef NO_COMMUNICATION_WITH_INTERFACE
// To build with the interface, a copy of mapmem.cpp is required.
#include <mapmem.h>
#endif

bool commsWrite(ASL_HANDLER_PORT::C_ASL_TTL& m_ttlPins, const std::string& command);
bool commsRead(ASL_HANDLER_PORT::C_ASL_TTL& m_ttlPins, std::string& reply);

int main(int argc, char* argv[])
{
	int arg_idx = 1;
	std::string m_pinFile("");

	while (arg_idx < argc) {
		std::string argCheck(argv[arg_idx]);
		std::transform(argCheck.begin(), argCheck.end(), argCheck.begin(), tolower);

		if (argCheck.compare(0, 4, "-pin") == 0) {
			arg_idx++;
			if (arg_idx < argc) m_pinFile = argv[arg_idx];
		}
		arg_idx++;
	}

	if (m_pinFile.length() < 1) {
		std::cout << "Usage: " << argv[0] << " -pin [pinfile]" << std::endl;
		return 0;
	}

	std::ifstream fs(m_pinFile.c_str(), std::ifstream::in | std::ifstream::binary);
	bool b1, b2, b3;
	if (!(b1 = fs.good()) || (b2 = fs.eof()) || !(b3 = fs.is_open())) {
		std::cout << "Failed to read pin file" << std::endl;
		return 0;
	}


//	C_TTL_PinData l_pd(fs, std::cerr);
	ASL_HANDLER_PORT::C_ASL_TTL l_pd(fs, std::cout);
	fs.close();

#ifdef NO_COMMUNICATION_WITH_INTERFACE
	l_pd.baseAddr(1000); // Just set to a number to bypass == 0 tests.
#else

	int status = HWMapMemory(); // Lets see what happens next...

	if (status) {

		unsigned long l_handArea = (unsigned long)g_pHandlerArea + 2; // PCI Card
		// unsigned long l_handArea = g_pTestHead + 0x0328; // AT Card
		l_pd.baseAddr(l_handArea);
#endif

		l_pd.showDebugInfo(true);
		l_pd.resetAllLines(true);

		for (int idx = 0; idx < 50;) {
			std::string l_str("START TEST");
			commsRead(l_pd, l_str);

			unsigned long l_start = 0;
			if (1 == sscanf(l_str.c_str(), "%lx", &l_start)) {
				if (l_start == 0) l_start = -1; //std::cout << "No Sites ready to test" << std::endl;
				else if (l_start == 3) {
					commsWrite(l_pd, "END TEST FIRST: 0,0x8");
					commsWrite(l_pd, "END TEST LAST: 1,0x8");
					idx++;
				}
				else {
					if (l_start & 0x01) { commsWrite(l_pd, "END TEST LATCH: 0,0x8"); idx++; }
					else if (l_start & 0x02) { commsWrite(l_pd, "END TEST LATCH: 1,0x8"); idx++; }
					else l_pd.getOutputStream() << "Error on start/end test" << std::endl;
				}
			}
			else l_pd.getOutputStream() << "Error on read START_TEST" << std::endl;
		}
		
//		for (int i = 0; i < 10; i++) testMonolithicPowerCarryLatch(l_pd);
		
#ifndef NO_COMMUNICATION_WITH_INTERFACE
		status = HWUnmapMemory();
	}
#endif

	return 0;
}

bool commsRead(ASL_HANDLER_PORT::C_ASL_TTL& m_ttlPins, std::string& reply)
{
	bool ok = true;
	// Just turning on all start test for the moment.
	if (_STRNICMP_("START TEST", reply.c_str()) == 0) {
		unsigned long sot = 0, retest = 0, eow = 0;
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream()  << "Read SOT Sequence... ";
		m_ttlPins.readData(sot, retest, eow);
		char buffer[2048];
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "0x%lX 0x%lX 0x%lX", sot, retest, eow);
		reply = buffer;
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream()  << buffer << std::endl;
		ok = true;
	}

	return ok;
}


bool commsWrite(ASL_HANDLER_PORT::C_ASL_TTL& m_ttlPins, const std::string& command)
{
	bool ok = false;
    size_t loc;
    std::string wData(command);
	std::string reply("");
	std::string seqName("");
	// std::cerr << "Perform write: " << command << std::endl;

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        seqName = command.substr(0, loc);
        wData = command.substr(loc+1, std::string::npos);
    }

	if (_STRNICMP_("END TEST", seqName.c_str()) == 0) {
		std::istringstream l_is(wData);
		unsigned long l_site = 0;
		unsigned long l_data = 0;
		std::string l_str("");
		bool l_resetLead = false;
		bool l_resetTrail = false;
		m_ttlPins.getOutputStream()  << "EOT: " << command << std::endl;

		

		// hack using so many string compares, but it is quick and easy.
		if (_STRNICMP_("END TEST LATCH", seqName.c_str()) == 0) {
			l_resetLead = true;
			l_resetTrail = true;
		}
		else if (_STRNICMP_("END TEST FIRST", seqName.c_str()) == 0) l_resetLead = true;
		else if (_STRNICMP_("END TEST LAST", seqName.c_str()) == 0) l_resetTrail = true;

		m_ttlPins.getOutputStream() << "clearWriteData()...";



		m_ttlPins.clearWriteData(); // Just to be sure.

		m_ttlPins.getOutputStream() << "Done"<< std::endl;


		while (!l_is.eof()) {
			l_is >> l_str;
			size_t sitePos = l_str.find_first_of(",;:", 0);
			if (sitePos != std::string::npos) {
				sscanf(l_str.substr(0, sitePos).c_str(), "%ld", &l_site);
				sscanf(l_str.substr(sitePos+1).c_str(), "%lx", &l_data);
			}
			else sscanf(l_str.c_str(), "%lx", &l_data);

			m_ttlPins.setWriteData(l_data, l_site);
		}
		m_ttlPins.getOutputStream() << "start writeData()...";

		ok = m_ttlPins.writeData(l_resetLead, l_resetTrail);
		m_ttlPins.getOutputStream() << "done" << std::endl;

	}

	return ok;
}


