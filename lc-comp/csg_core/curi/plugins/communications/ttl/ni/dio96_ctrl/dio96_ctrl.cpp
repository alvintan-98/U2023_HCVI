#include <osiBus.h>
#include <t8255.h>
#include <tDIO96.h>

#include <string>
#include <iostream>
#include <stdexcept>

#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
#define _SLEEP_MSEC_(a) { struct timespec t, r ; t.tv_sec = 0; t.tv_nsec = (a * 1000000) ; nanosleep(&t, &r); }
#include "cmos_curi_platform.h"

union portData {
    uint32_t ui32;
    unsigned char u8[4];
};

class dio96Driver {
private:
	iBus* m_bus;
        tAddressSpace m_Bar1;
        t8255 *m_PPIA, *m_PPIB, *m_PPIC, *m_PPID;
        bool m_strobeRead;
		portData  m_readMask;
		portData  m_writeMask;

public:
	dio96Driver();
	~dio96Driver();
	
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(std::string& value);
	bool commsRead(std::string& reply);
	bool commsWrite(void);
	bool commsQuery(std::string& reply);

	bool directCommand(std::string& reply);
};


dio96Driver::dio96Driver()
{
    m_bus = NULL;
    m_Bar1 = NULL;
    m_PPIA = NULL;
    m_PPIB = NULL;
    m_PPIC = NULL;
    m_PPID = NULL;
    m_strobeRead = false;
	m_readMask.ui32 = (unsigned int)(-1);
	m_writeMask.ui32 = (unsigned int)(-1);
}

dio96Driver::~dio96Driver()
{
    if (m_PPIA) delete m_PPIA;
    if (m_PPIB) delete m_PPIB;
    if (m_PPIC) delete m_PPIC;
    if (m_PPID) delete m_PPID;

    if (m_bus && m_Bar1) m_bus->destroyAddressSpace(m_Bar1);

    if (m_bus != NULL) releaseBoard(m_bus);
}

bool dio96Driver::initComms(void)
{
    if (m_bus == NULL) {
        m_bus = acquireBoard(0x10930160);
    }
    if (m_bus == NULL) return false;


    // Skip MITE initialization for PCMCIA boards
    // (which do not have a MITE DMA controller)
    if (m_bus->get(kIsPciPxiBus, 0)) {
        tAddressSpace Bar0;
        u32 physicalBar1;

        Bar0 = m_bus->createAddressSpace(kPCI_BAR0);

        // Get the physical address of the DAQ board
        physicalBar1 = m_bus->get(kBusAddressPhysical,kPCI_BAR1);

        // Tell the MITE to enable BAR1,
        // where the rest of the board's registers are
        Bar0.write32(0xC0, (physicalBar1 & 0xffffff00L) | 0x80);

        m_bus->destroyAddressSpace(Bar0);
    }

// Here I should really read the settings, for now I am just
// going to hard code a start address.

    if (!m_Bar1) {
        m_Bar1 = m_bus->createAddressSpace(kPCI_BAR1);
        m_PPIA = new t8255(m_Bar1);
        m_PPIB = new t8255(m_Bar1);
        m_PPIC = new t8255(m_Bar1);
        m_PPID = new t8255(m_Bar1);

        m_PPIA->setAddressOffset(0x00);
        m_PPIB->setAddressOffset(0x04);
        m_PPIC->setAddressOffset(0x08);
        m_PPID->setAddressOffset(0x0C);

        m_PPIA->ConfigurationRegister.setControlModeSetType1(1);
        // m_PPIA->ConfigurationRegister.setGroupCMode(0);
        // m_PPIA->ConfigurationRegister.setPortCDirection(0);
        m_PPIA->ConfigurationRegister.setGroupAMode(0);
        m_PPIA->ConfigurationRegister.setPortADirection(0);
        m_PPIA->ConfigurationRegister.setGroupBMode(1); // Strobed input for pulse SOT
        m_PPIA->ConfigurationRegister.setPortBDirection(1);
        m_PPIA->ConfigurationRegister.flush();

        m_PPIB->ConfigurationRegister.setControlModeSetType1(1);
        // m_PPIB->ConfigurationRegister.setGroupCMode(0);
        // m_PPIB->ConfigurationRegister.setPortCDirection(0);
        m_PPIB->ConfigurationRegister.setGroupAMode(0);
        m_PPIB->ConfigurationRegister.setPortADirection(0);
        m_PPIB->ConfigurationRegister.setGroupBMode(1); // Strobed input for pulse SOT
        m_PPIB->ConfigurationRegister.setPortBDirection(1);
        m_PPIB->ConfigurationRegister.flush();

        m_PPIC->ConfigurationRegister.setControlModeSetType1(1);
        // m_PPIC->ConfigurationRegister.setGroupCMode(0);
        // m_PPIC->ConfigurationRegister.setPortCDirection(0);
        m_PPIC->ConfigurationRegister.setGroupAMode(0);
        m_PPIC->ConfigurationRegister.setPortADirection(0);
        m_PPIC->ConfigurationRegister.setGroupBMode(1); // Strobed input for pulse SOT
        m_PPIC->ConfigurationRegister.setPortBDirection(1);
        m_PPIC->ConfigurationRegister.flush();

        m_PPID->ConfigurationRegister.setControlModeSetType1(1);
        // m_PPID->ConfigurationRegister.setGroupCMode(0);
        // m_PPID->ConfigurationRegister.setPortCDirection(0);
        m_PPID->ConfigurationRegister.setGroupAMode(0);
        m_PPID->ConfigurationRegister.setPortADirection(0);
        m_PPID->ConfigurationRegister.setGroupBMode(1); // Strobed input for pulse SOT
        m_PPID->ConfigurationRegister.setPortBDirection(1);
        m_PPID->ConfigurationRegister.flush();

        m_PPIA->PortAData.writeRegister(0xFF);
        m_PPIB->PortAData.writeRegister(0xFF);
        m_PPIC->PortAData.writeRegister(0xFF);
        m_PPID->PortAData.writeRegister(0xFF);

        m_PPIA->PortCData.writeRegister(0xFF);
        m_PPIB->PortCData.writeRegister(0xFF);
        m_PPIC->PortCData.writeRegister(0xFF);
        m_PPID->PortCData.writeRegister(0xFF);

    }


	return true;
}

bool dio96Driver::clearComms(bool fullClear)
{
	return true;
}

bool dio96Driver::directCommand(std::string& reply)
{
	bool ok = false;
        reply = "0";
        std::string cmd;
        std::cin >> cmd;

	if (_STRNICMP_("EOT_CTRL", cmd.c_str()) == 0) {
            portData w_data; 
            #if (defined(WINDOWS_CURI))
	    unsigned int scan;
	    #else
	    uint32_t scan;
	    #endif
            std::cin >> std::hex >> scan;
            w_data.ui32 =0;
            w_data.u8[0] = ((scan & 0X03) << 6);
            w_data.u8[1] = ((scan & 0X0C) << 4);
            w_data.u8[2] = ((scan & 0X30) << 2);
            w_data.u8[3] =  (scan & 0XC0);
            /*
            w_data.u8[0] =  (scan & 0X03);
            w_data.u8[1] = ((scan & 0X0C) >> 2);
            w_data.u8[2] = ((scan & 0X30) >> 4);
            w_data.u8[3] = ((scan & 0XC0) >> 6);
            */

            w_data.ui32 ^= (uint32_t) -1; // Invert for neg logic.

            m_PPIA->PortCData.writeRegister(w_data.u8[0]);
            m_PPIB->PortCData.writeRegister(w_data.u8[1]);
            m_PPIC->PortCData.writeRegister(w_data.u8[2]);
            m_PPID->PortCData.writeRegister(w_data.u8[3]);
            reply = "1";
	    ok = true;
        }

	return ok;
}

bool dio96Driver::settingUpdated(std::string& value)
{
    std::cin >> value;
    if (value.compare("STROBE_READ") == 0) {
       m_strobeRead = true;
       return true;
    }
    else if (value.compare("SOT_READ") == 0) {
       m_strobeRead = false;
       return true;
    }
    return false;
}

bool dio96Driver::commsRead(std::string& reply)
{

    bool retVal = false;
    portData  r_data;
    r_data.ui32 = 0;
    t8255 *whichPort;


	reply.clear();

    unsigned char ctrlData;
    int i;

    for (i = 0; i < 4; i++) {
        if      (i == 0) { whichPort = m_PPIA; }
        else if (i == 1) { whichPort = m_PPIB; }
        else if (i == 2) { whichPort = m_PPIC; }
        else if (i == 3) { whichPort = m_PPID; }
        else return false;
        ctrlData = whichPort->PortCData.readRegister();
        if (ctrlData & 0x02) { 
            if (!m_strobeRead) r_data.u8[i] = (unsigned char) (0x01 ^ m_readMask.u8[i]);
            else r_data.u8[i] = (whichPort->PortBData.readRegister() ^ m_readMask.u8[i]);
            retVal = true;
        }
        while (ctrlData & 0x02) { // Clear the read buffer, need to set this up for single capture on strobe in the future.
                _SLEEP_MSEC_(1);
                whichPort->PortBData.readRegister();
                ctrlData = whichPort->PortCData.readRegister();
        }

    }

    if (!retVal) reply = std::string("0x00");
    else {
        if (!m_strobeRead) {
			reply = std::string("0x");
            for (i = 3; i > -1; i--) {
                if (r_data.u8[i]) reply += std::string("01");
                else              reply += std::string("00");
            }
        }
        else {
            char buf[256];
		    // std::cerr << "Read Buffer: " << std::hex << r_data.ui32 << std::dec << std::endl;
            sprintf(buf, "0x%X", r_data.ui32);
            reply = std::string(buf);
        }
    }

    return retVal;
}


bool dio96Driver::commsWrite(void)
{
    portData  w_data;
    std::cin >> std::hex >> w_data.ui32;
    w_data.ui32 ^= m_writeMask.ui32;

    m_PPIA->PortAData.writeRegister(w_data.u8[0]);
    m_PPIB->PortAData.writeRegister(w_data.u8[1]);
    m_PPIC->PortAData.writeRegister(w_data.u8[2]);
    m_PPID->PortAData.writeRegister(w_data.u8[3]);

    return true;
}


bool dio96Driver::commsQuery(std::string& reply)
{
    commsWrite();
    return commsRead(reply);
}


int main()
{
    dio96Driver dio96;
    dio96.initComms();

    bool quitApp = false;
    std::string cinBuf;

    try {
    while (!quitApp && std::cin.good()) {
        std::cin >> cinBuf;
        if (_STRNICMP_("R:", cinBuf.c_str()) == 0) {
            std::string rdBuf;
	    if (dio96.commsRead(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
            else std::cout << "FAIL" << std::endl;
        }
        else if (_STRNICMP_("W:", cinBuf.c_str()) == 0) {
	    if (dio96.commsWrite()) std::cout << "OK" << std::endl;
            else std::cout << "FAIL" << std::endl;
        }
        else if (_STRNICMP_("Q:", cinBuf.c_str()) == 0) {
            std::string rdBuf;
	    if (dio96.commsQuery(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
            else std::cout << "FAIL" << std::endl;
        }
        else if (_STRNICMP_("D:", cinBuf.c_str()) == 0) {
            std::string rdBuf;
	    if (dio96.directCommand(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
            else std::cout << "FAIL" << std::endl;
        }
        else if (_STRNICMP_("S:", cinBuf.c_str()) == 0) {
            std::string rdBuf;
	    if (dio96.settingUpdated(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
            else std::cout << "FAIL" << std::endl;
        }
        else if (_STRNICMP_("init", cinBuf.c_str()) == 0) {
            std::cout << "OK" << std::endl;
        }
        else if (_STRNICMP_("quit", cinBuf.c_str()) == 0) quitApp = true;
        else std::cout << "FAIL" << std::endl;
    }
    } catch (...) {}

    return 0;
}

