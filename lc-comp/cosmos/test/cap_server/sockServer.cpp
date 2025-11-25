#include "cap/worker/server/CapServer.h"

using namespace LTXC;

// Reference to CapServer forces lib access / initialization
//  which triggers the startup of the CapServer itself.
bool isServer()
{
	return true;
}
void startServer(int mode)
{
	if      (mode <= 0) Cosmos::CapServer::Startup();
	else if (mode == 1) Cosmos::CapServer::Startup(Cosmos::CapServer::BootSrv);
	else if (mode == 2) Cosmos::CapServer::Startup(Cosmos::CapServer::SessSrv);
	else Cosmos::CapServer::Startup(Cosmos::CapServer::UserMsk | mode);
}
int getServerPort()
{
	return Cosmos::CapServer::getListenPort();
}
int getServerMode()
{
	return Cosmos::CapServer::getServerMode();
}

void doExtra(int testFlags) {
}
