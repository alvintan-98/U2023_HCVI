#include <cmos_curi_platform.h>
#include <iostream>
#include <awt2led.h>


class CtestSocket : public CipcServer {
public:
    CtestSocket() : CipcServer(64) {
    }

    virtual ~CtestSocket() {
    }

    void listeningState(bool isEnabled, const std::string& ipAddr, const std::string& FQN, const std::string& hostname, unsigned long port, bool isPublished, const std::string& testerName, LTXService whichService) {
        std::cout << (isEnabled ? "Server Enabled" : "Server Disabled") << std::endl;
        std::cout << "IP Address           :   " << ipAddr << std::endl;
        std::cout << "Hostname             :   " << hostname << std::endl;
        std::cout << "Fully Qualified Name :   " << FQN << std::endl;
        std::cout << "Port                 :   " << port << std::endl;
        std::cout << "isPublished?         :   " << (isPublished ? "Yes" : "No") << std::endl;
        std::cout << "Tester Name          :   " << testerName << std::endl;
        std::cout << "LTX Service          :   " << whichService << std::endl;
    }
};

class CtestAwtConnection : public CawtConnection {
private:
    public:
    CtestAwtConnection() {}

    virtual ~CtestAwtConnection() {}


    bool onServerEvent(CawtConnection::LedConnectionStatus event) {
        switch (event) {
        case CawtConnection::NO_UPDATE:
	    break;
        case CawtConnection::LED_CONNECT:
            std::cout << "LED_CONNECT" << std::endl;
            break;
        case CawtConnection::RW_ENABLE:
            std::cout << "RW_ENABLE" << std::endl;
            break;
        case CawtConnection::RW_DISABLE:
            std::cout << "RW_DISABLE" << std::endl;
            break;
        case CawtConnection::UPDATED_ARRAYS:
            std::cout << "UPDATED_ARRAYS" << std::endl;
            showArrayList(true);
            break;
        case CawtConnection::LED_DISCONNECT:
            std::cout << "LED_DISCONNECT" << std::endl;
            break;
        }
        return true;
    }

    bool showArrayList(bool updatedList = false) {
    	std::vector<std::string> l_arrayNames;
        bool ok = false;
    	if (updatedList) ok = getUpdatedArrayNames(l_arrayNames, "");
    	else             ok = getArrayNames(l_arrayNames, "");
 
        if (ok) {
            for (size_t idx = 0; idx < l_arrayNames.size(); idx++) {
                std::cout << l_arrayNames[idx] << std::endl;
            }
    	}
        return ok;
    }

};

int main(int argc, char *argv[])
{
#if 0
    CtestSocket l_testIt;


    l_testIt.startServer();

    for (int idx = 0; idx < 30; idx++) {
        _SLEEP_MSEC_(1000);
    }

    l_testIt.stopServer();
#else


    CtestAwtConnection g_awtConnection;

    g_awtConnection.connect("agilliga_fx1_sim");

    g_awtConnection.showArrayList();

    CawtConnection::CtesterArray& review = g_awtConnection.get("LOCAL/fa");
    review.notifyOnChange(true);

//    bool b = true;
//    while (b) { sleep(10); }
    sleep(100);


    g_awtConnection.disconnect();


#endif
    return 0;
}



