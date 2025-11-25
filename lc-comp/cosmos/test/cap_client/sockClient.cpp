#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <iostream>

// Complete the Serverport request for the default server port#.
//  Do this without reference to the CapServer/Worker lib so it is not started.
void startServer(int) {
}
bool isServer() {
	return false;
}
int getServerPort() {
	int lPort(LTXC::Cosmos::EnvAccess::getInt("COSMOS_CAPPORT")); 
	if (lPort <= 0) lPort = 6620; // Default port#, something above 5000. 6620 is the ASAP:HAT listen port.
	return lPort;
}
int getServerMode() {
	return 0;
}

void doExtra(int testFlags) {
    std::cout<<"** Process["<<LTXC::Cosmos::ProcessInfo::getProcessId()
             <<"]:ServerMode["<<LTXC::Cosmos::ProcessInfo::getProcessName()
             <<"]:port"<<getServerPort()
             <<":mode"<<std::hex<<getServerMode()<<std::dec
             <<": hit return to exit"<<std::endl;
    std::string tmpIn;
    std::cin>>tmpIn;
    std::cout<<"** Exiting loopMode."<<std::endl;
}
