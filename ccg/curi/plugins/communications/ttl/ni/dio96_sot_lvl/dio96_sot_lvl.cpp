#include <osiBus.h>
#include <t8255.h>
#include <tDIO96.h>

#include <string>
#include <iostream>
#include <stdexcept>

#define CONTROL_MODE_TYPE   1

#define GROUP_A_MODE        0
#define GROUP_A_DIRECTION   0

#define GROUP_B_MODE        0
#define GROUP_B_DIRECTION   0

#define GROUP_C_IO          1
#define GROUP_C_LOW_NIBBLE_DIRECTION    1
#define GROUP_C_HIGH_NIBBLE_DIRECTION   0



#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
#define _SLEEP_MSEC_(a) { struct timespec t, r ; t.tv_sec = 0; t.tv_nsec = (a * 1000000) ; nanosleep(&t, &r); }

union portData {
    unsigned int ui32;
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
    virtual ~dio96Driver();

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
    clearComms(true);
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

        m_PPIA->ConfigurationRegister.setControlModeSetType1(CONTROL_MODE_TYPE);
        m_PPIA->ConfigurationRegister.setGroupAMode(GROUP_A_MODE);
        m_PPIA->ConfigurationRegister.setPortADirection(GROUP_A_DIRECTION);
        m_PPIA->ConfigurationRegister.setGroupBMode(GROUP_B_MODE);
        m_PPIA->ConfigurationRegister.setPortBDirection(GROUP_B_DIRECTION);
#if (GROUP_C_IO == 1)
        m_PPIA->ConfigurationRegister.setPortCDirectionLowNibble(GROUP_C_LOW_NIBBLE_DIRECTION);
        m_PPIA->ConfigurationRegister.setPortCDirectionHighNibble(GROUP_C_HIGH_NIBBLE_DIRECTION);
#endif
        m_PPIA->ConfigurationRegister.flush();

        m_PPIB->ConfigurationRegister.setControlModeSetType1(CONTROL_MODE_TYPE);
        m_PPIB->ConfigurationRegister.setGroupAMode(GROUP_A_MODE);
        m_PPIB->ConfigurationRegister.setPortADirection(GROUP_A_DIRECTION);
        m_PPIB->ConfigurationRegister.setGroupBMode(GROUP_B_MODE);
        m_PPIB->ConfigurationRegister.setPortBDirection(GROUP_B_DIRECTION);
#if (GROUP_C_IO == 1)
        m_PPIB->ConfigurationRegister.setPortCDirectionLowNibble(GROUP_C_LOW_NIBBLE_DIRECTION);
        m_PPIB->ConfigurationRegister.setPortCDirectionHighNibble(GROUP_C_HIGH_NIBBLE_DIRECTION);
#endif
        m_PPIB->ConfigurationRegister.flush();

        m_PPIC->ConfigurationRegister.setControlModeSetType1(CONTROL_MODE_TYPE);
        m_PPIC->ConfigurationRegister.setGroupAMode(GROUP_A_MODE);
        m_PPIC->ConfigurationRegister.setPortADirection(GROUP_A_DIRECTION);
        m_PPIC->ConfigurationRegister.setGroupBMode(GROUP_B_MODE);
        m_PPIC->ConfigurationRegister.setPortBDirection(GROUP_B_DIRECTION);
#if (GROUP_C_IO == 1)
        m_PPIC->ConfigurationRegister.setPortCDirectionLowNibble(GROUP_C_LOW_NIBBLE_DIRECTION);
        m_PPIC->ConfigurationRegister.setPortCDirectionHighNibble(GROUP_C_HIGH_NIBBLE_DIRECTION);
#endif
        m_PPIC->ConfigurationRegister.flush();

        m_PPID->ConfigurationRegister.setControlModeSetType1(CONTROL_MODE_TYPE);
        m_PPID->ConfigurationRegister.setGroupAMode(GROUP_A_MODE);
        m_PPID->ConfigurationRegister.setPortADirection(GROUP_A_DIRECTION);
        m_PPID->ConfigurationRegister.setGroupBMode(GROUP_B_MODE);
        m_PPID->ConfigurationRegister.setPortBDirection(GROUP_B_DIRECTION);
#if (GROUP_C_IO == 1)
        m_PPID->ConfigurationRegister.setPortCDirectionLowNibble(GROUP_C_LOW_NIBBLE_DIRECTION);
        m_PPID->ConfigurationRegister.setPortCDirectionHighNibble(GROUP_C_HIGH_NIBBLE_DIRECTION);
#endif
        m_PPID->ConfigurationRegister.flush();

    }

    return clearComms(true);
}

bool dio96Driver::clearComms(bool fullClear)
{
    bool ok = false;

    try {
        if (m_Bar1) {
            m_PPIA->ConfigurationRegister.flush();
            m_PPIB->ConfigurationRegister.flush();
            m_PPIC->ConfigurationRegister.flush();
            m_PPID->ConfigurationRegister.flush();

            if (GROUP_A_DIRECTION == 0) {
                m_PPIA->PortAData.writeRegister(0xFF);
                m_PPIB->PortAData.writeRegister(0xFF);
                m_PPIC->PortAData.writeRegister(0xFF);
                m_PPID->PortAData.writeRegister(0xFF);
            }

            if (GROUP_B_DIRECTION == 0) {
                m_PPIA->PortBData.writeRegister(0xFF);
                m_PPIB->PortBData.writeRegister(0xFF);
                m_PPIC->PortBData.writeRegister(0xFF);
                m_PPID->PortBData.writeRegister(0xFF);
            }

            m_PPIA->PortCData.writeRegister(0xFF);
            m_PPIB->PortCData.writeRegister(0xFF);
            m_PPIC->PortCData.writeRegister(0xFF);
            m_PPID->PortCData.writeRegister(0xFF);

            ok = true;
        }
    }
    catch (...) {}

    return ok;
}

bool dio96Driver::directCommand(std::string& reply)
{
    bool ok = false;
        reply = "0";
        std::string cmd;
        std::cin >> cmd;

    if (_STRNICMP_("EOT_CTRL", cmd.c_str()) == 0) {
            portData w_data;
            unsigned long scan;
            std::cin >> std::hex >> scan;
            w_data.ui32 =0;
            w_data.u8[0] = ((scan & 0X03) << 6);
            w_data.u8[1] = ((scan & 0X0C) << 4);
            w_data.u8[2] = ((scan & 0X30) << 2);
            w_data.u8[3] =  (scan & 0XC0);

            w_data.ui32 ^= (unsigned long) -1; // Invert for neg logic.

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

    reply.clear();
    portData r_data;
    r_data.ui32 = 0;
    r_data.u8[0] = m_PPIA->PortCData.readRegister();
    r_data.u8[1] = m_PPIB->PortCData.readRegister();
    r_data.u8[2] = m_PPIC->PortCData.readRegister();
    r_data.u8[3] = m_PPID->PortCData.readRegister();

    char buf[256];
//    sprintf (buf, "A: 0x%02X B: 0x%02X C: 0x%02X D: 0x%02X", r_data.u8[0], r_data.u8[1], r_data.u8[2], r_data.u8[3]);

//    std::cerr << buf << std::endl;


   bool retVal = false;
#if 0
    bool sotA = ((r_data.u8[0] & 0x04) == 0);
    bool sotB = ((r_data.u8[1] & 0x04) == 0);
    bool sotC = ((r_data.u8[2] & 0x04) == 0);
    bool sotD = ((r_data.u8[3] & 0x04) == 0);

    if (sotA || sotB || sotC || sotD ) {
    _SLEEP_MSEC_(2); // To allow all sites to sync up...
    if (!sotA) sotA = ((m_PPIA->PortCData.readRegister() & 0x04) == 0);
    if (!sotB) sotB = ((m_PPIB->PortCData.readRegister() & 0x04) == 0);
    if (!sotC) sotC = ((m_PPIC->PortCData.readRegister() & 0x04) == 0);
    if (!sotD) sotD = ((m_PPID->PortCData.readRegister() & 0x04) == 0);
    }


    sprintf(buf, "0x%s%s%s%s",
    (sotD ? "01" : "00"),
    (sotC ? "01" : "00"),
    (sotB ? "01" : "00"),
    (sotA ? "01" : "00"));

    retVal = (sotA || sotB || sotC || sotD );
#else
    unsigned char site_1_5 = (((~r_data.u8[0]) & 0x0C) >> 2);
    unsigned char site_2_6 = (((~r_data.u8[1]) & 0x0C) >> 2);
    unsigned char site_3_7 = (((~r_data.u8[2]) & 0x0C) >> 2);
    unsigned char site_4_8 = (((~r_data.u8[3]) & 0x0C) >> 2);

    if (site_1_5 || site_2_6 || site_3_7 || site_4_8 ) {
        _SLEEP_MSEC_(2); // To allow all sites to sync up...
	if (site_1_5 != 3) site_1_5 = (((~r_data.u8[0]) & 0x0C) >> 2);
	if (site_2_6 != 3) site_2_6 = (((~r_data.u8[1]) & 0x0C) >> 2);
	if (site_3_7 != 3) site_3_7 = (((~r_data.u8[2]) & 0x0C) >> 2);
	if (site_4_8 != 3) site_4_8 = (((~r_data.u8[3]) & 0x0C) >> 2);
    }

    sprintf(buf, "0x%02X%02X%02X%02X", site_4_8, site_3_7, site_2_6, site_1_5);
    retVal =  (site_1_5 || site_2_6 || site_3_7 || site_4_8 );
#endif

    reply = std::string(buf);
    return  retVal;
}


bool dio96Driver::commsWrite(void)
{
    portData  w_data_1to4;
    portData  w_data_5to8;
    char buffer[1024];
    std::cin.getline(buffer, 1024);

    w_data_1to4.ui32 = 0;
    w_data_5to8.ui32 = 0;

    int nBlocks = sscanf(buffer, "%X %X", &w_data_1to4.ui32, &w_data_5to8.ui32);

    w_data_1to4.ui32 ^= m_writeMask.ui32;
    w_data_5to8.ui32 ^= m_writeMask.ui32;

    if (nBlocks > 0) {
        m_PPIA->PortAData.writeRegister(w_data_1to4.u8[0]);
        m_PPIB->PortAData.writeRegister(w_data_1to4.u8[1]);
        m_PPIC->PortAData.writeRegister(w_data_1to4.u8[2]);
        m_PPID->PortAData.writeRegister(w_data_1to4.u8[3]);
    }

    if (nBlocks > 1) {
        m_PPIA->PortBData.writeRegister(w_data_5to8.u8[0]);
        m_PPIB->PortBData.writeRegister(w_data_5to8.u8[1]);
        m_PPIC->PortBData.writeRegister(w_data_5to8.u8[2]);
        m_PPID->PortBData.writeRegister(w_data_5to8.u8[3]);
    }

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
    //std::cerr << "DIO Init : " << (dio96.initComms() ? "PASSED" : "FAILED") << std::endl;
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
}
catch (...) {}
    return 0; // To call destructor, using exit will not call it, only atexit static function
}

