// This driver does not work on windows yet, the project is here just to give
// a place holder in clearcase.

#if (defined(WIN32) || defined(_WINDOWS))
#include "stdafx.h"
#else
#define BYTE unsigned char
#endif


#include <osiBus.h>
#include <t8255.h>
#include <tDIO96.h>

#include <iostream>
#include <cmos_curi_communications.h>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

union portData {
    unsigned int ui32;
    unsigned char u8[4];
};

class comm_link : public curi::plugins::comms {
private:
        curi::plugins::comms_controller& m_ctrl;

	iBus* m_bus;
        tAddressSpace m_Bar1;
        t8255 *m_PPIA, *m_PPIB, *m_PPIC, *m_PPID;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
	~comm_link();
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, long& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
	bool directCommand(const std::string& command, std::string& reply);
};

// If we are using direct access to the PCI bus, then we only allow one instance of the class
comm_link *g_onlyOne = NULL;

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
    m_bus = NULL;
    m_Bar1 = NULL;
    m_PPIA = NULL;
    m_PPIB = NULL;
    m_PPIC = NULL;
    m_PPID = NULL;
}

comm_link::~comm_link()
{
    if (m_PPIA) delete m_PPIA;
    if (m_PPIB) delete m_PPIB;
    if (m_PPIC) delete m_PPIC;
    if (m_PPID) delete m_PPID;

    if (m_bus && m_Bar1) m_bus->destroyAddressSpace(m_Bar1);

    if (m_bus != NULL) releaseBoard(m_bus);
}

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	if (g_onlyOne != NULL) return NULL;
	comm_link *cLink = new comm_link(ctrl);
	g_onlyOne = cLink;

	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = reinterpret_cast<comm_link *>(commPtr);
	delete cPtr;

	return true;
}


bool comm_link::initComms(void)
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

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	return true;
}

bool comm_link::directCommand(const std::string& command, long& reply)
{
        unsigned char chReply;
	bool ok = directCommand(command, chReply);
        if (ok) reply = 1;
        else reply = 0;
	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = false;
        reply = '0';

	if (_STRNICMP_("EOT_CTRL", command.c_str()) == 0) {
            portData w_data; 
            unsigned long scan;
            char buf[64];
            sscanf(command.c_str(), "%*s %s", buf);
            scan = (unsigned int) strtoul(buf, NULL, 16);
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

            w_data.ui32 ^= (unsigned long) -1; // Invert for neg logic.

            m_PPIA->PortCData.writeRegister(w_data.u8[0]);
            m_PPIB->PortCData.writeRegister(w_data.u8[1]);
            m_PPIC->PortCData.writeRegister(w_data.u8[2]);
            m_PPID->PortCData.writeRegister(w_data.u8[3]);
            reply = '1';
	    ok = true;
        }

	return ok;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
        unsigned char chReply;
	bool ok = directCommand(command, chReply);
        if (ok) reply = "1";
        else reply = "0";
	return ok;
}

bool comm_link::commsRead(std::string& reply)
{

    bool retVal = false;
    portData  r_data;
    r_data.ui32 = 0;
    t8255 *whichPort;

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
            r_data.u8[i] = (unsigned char) 0x01;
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
        reply = std::string("0x");
        for (i = 3; i > -1; i--) {
            if (r_data.u8[i]) reply += std::string("01");
            else              reply += std::string("00");
        }
    }

    return retVal;
}


bool comm_link::commsWrite(const std::string& command)
{
    portData  w_data;
    w_data.ui32 = (unsigned int) strtoul(command.c_str(), NULL, 16);
    w_data.ui32 ^= (unsigned int) -1; // Invert for neg logic.

    m_PPIA->PortAData.writeRegister(w_data.u8[0]);
    m_PPIB->PortAData.writeRegister(w_data.u8[1]);
    m_PPIC->PortAData.writeRegister(w_data.u8[2]);
    m_PPID->PortAData.writeRegister(w_data.u8[3]);

    return true;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
    commsWrite(command);
    return commsRead(reply);
}
