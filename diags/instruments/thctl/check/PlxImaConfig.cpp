/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PlxImaConfig.h" // Assure can compile standalone.

#include "core/instrument_generic/eeprom/Eeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "TestIDRegistry.h"     // for localRegistry[]
#include "system/diag/SYSTEMDiag.h"

using namespace LTXC;
using namespace LTXC::Phoenix;
using namespace std;

#if !defined(DEBUG_PRINT)
#define DEBUG_PRINT  (1)
#endif
#undef DEBUG_PRINT

static int          test_id;

const int testid_readeeprom   = 200;
const int testid_writeeeprom  = 500;
const int testid_copy         = 600;
const int testid_overall      = 700;
const int testid_sizeof       = 800;

// Register addresses must be shifted right when stored in EEPROM, per the
// note in section 6.4 of the PLX 8664 data sheet.
const unsigned int EEPROM_ADDRESS_SHIFT = 2;

// Initialize the EEPROM config structures.  At this time, we are only
// concerned with one register, the Link Control and Status 2 reg.  See page
// 324 of the PLX 8664 data sheet.
static LTXC::Phoenix::PlxConfigRegister link_status_2 = { (0x98 >> EEPROM_ADDRESS_SHIFT), 0x0000 };
//static LTXC::Phoenix::PlxConfigEeprom config_eep(0);  // Need a real THCTL slot #

// Initialize the Eeprom object, if not already done.
// TODO:  This class should be implemented as a singleton (one instance per
// THCTL).
PlxConfigEeprom::PlxConfigEeprom(unsigned int slot) :
      m_slot(slot)
    , m_config_file_present(false)
{

    eep_image.validation_signature = EXPECTED_VALIDATION_SIGNATURE;
    eep_image.unused_1 = 0;

    unsigned i=0;
    {
        // Put 2 lines below for each register defined in the EEPROM image.
        eep_image.config_reg[i] = link_status_2;
        eep_image.reg_byte_count += 6;
        i++;
    }
    if (i != NUM_CONFIG_REGISTERS) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "Phoenix::PciConfigurator Config EEPROM error",
                     "Num registers not == num expected registers");
    }

    // Create a testerbus hardware context, for reading and writing to the
    // EEPROM device.  Bill Fritzsche has said that this approach to creating
    // a HWContext should work for accessing a Core::Eeprom object.
    ostringstream slotName;
    slotName << "Slot" << slot;

    Core::Resource tstRsrc(slotName.str());
    Core::SlotRsrcIter slotItr(tstRsrc);
    // TODO:  change this to
    // m_hwc.forceResource(*slotItr);
    // because the push obj goes out of scope at the closing brace.
    Core::HWContext::ResourcePusher push(m_hwc, *slotItr);

    return ;
}

// Initialize the Eeprom object, if not already done.
// TODO:  This class should be implemented as a singleton (one instance per
// THCTL).
PlxConfigEeprom3::PlxConfigEeprom3(unsigned int slot) :
    m_slot(slot),
    _totalSize(0)
{

    // Create a testerbus hardware context, for reading and writing to the
    // EEPROM device.  Bill Fritzsche has said that this approach to creating
    // a HWContext should work for accessing a Core::Eeprom object.
    ostringstream slotName;
    slotName << "Slot" << slot;

    Core::Resource tstRsrc(slotName.str());
    Core::SlotRsrcIter slotItr(tstRsrc);
    // TODO:  change this to
    // m_hwc.forceResource(*slotItr);
    // because the push obj goes out of scope at the closing brace.
    Core::HWContext::ResourcePusher push(m_hwc, *slotItr);

    return ;
}

PlxConfigEeprom::~PlxConfigEeprom()
{
}
PlxConfigEeprom3::~PlxConfigEeprom3()
{
}

// For Beta 1.1 use, instead of a configuration file, we will create
// a hard-coded set of data representing the value(s) we want to
// write to the EEPROM.  At this time, we want to program link status 2
// register to force Gen-1 bus speed.
bool PlxConfigEeprom::createConfigFileImage()
{
#if defined(DEBUG_PRINT)
    cerr << "debug:  PlxConfigEeprom::createConfigFileImage()" << endl;
#endif

    file_image.validation_signature = EXPECTED_VALIDATION_SIGNATURE;
    file_image.unused_1 = 0;  // must be = 0; is essentially part of val. sig.
    file_image.reg_byte_count = 0;
    const unsigned int linkstat2  = (0x98 >> EEPROM_ADDRESS_SHIFT);  // register address
    const unsigned int gen1_speed = 0x01;
    const unsigned int gen2_speed = 0x02;

    for (unsigned int i=0; i<1; i++)
    {
        // Address 98 = PLX 8664 Link Status and Config Register.
        // D3:0   0x01 = 2.5 GT/s link speed
        //        0x02 = 5.0 GT/s link speed
        file_image.config_reg[i].reg_addr = linkstat2;
        file_image.config_reg[i].reg_data = gen1_speed;
        file_image.reg_byte_count += 6;
        i++;
        if (i > NUM_CONFIG_REGISTERS) {
            COSMOS_THROW(Cosmos::RuntimeError,
                         "PlxImaConfig: too many registers in config file",
                         CONFIG_FILE_NAME);
        }
    }

    return true;
}

// Create an STL map of all register entries from the config file.  This
// allows for quick lookup of a register by address.
bool PlxConfigEeprom::createConfigFileMap()
{
    for (unsigned int i=0; i<NUM_CONFIG_REGISTERS; i++) {
        // push_back appends to the end of the list.
        unsigned short addr = file_image.config_reg[i].reg_addr;
        unsigned int   data = file_image.config_reg[i].reg_data;
        config_file_reg_map[addr] = data;
    }
    return true;
}


// If EEPROM image size != expected size, this is an error. The image will not
// fit into the locations expected by the PLX 8664.  This is really a software
// consistency check.  The most likely cause of a failure would be if someone
// makes an incorrect change to the EEPROM image structure in the header file.
bool PlxConfigEeprom::checkImageSize()
{
#if defined(DEBUG_PRINT)
cout << " sizeof(PlxEepromImage) = " << sizeof(PlxEepromImage) << endl << endl;
#endif
    // 4 bytes for Validation signature, unused byte, and reg byte count.
    // 6 bytes for each register definition.
    unsigned expectedImageSize = 4 + (NUM_CONFIG_REGISTERS * 6);
    if (sizeof(PlxEepromImage) != expectedImageSize) {
        return(false);
    }
    return true;
}

unsigned int PlxConfigEeprom3::getSectionSize(unsigned char *img, int offset) {
    unsigned int secAddr(*(unsigned int *)&(img[offset]));
    unsigned int secSize(*(unsigned int *)&(img[offset+4]));
    if (secAddr == 0 && secSize == 1)
        return 0;
    else
        return secSize;
}

// Do a basic read of the initial fixed size of the EEPROM image. Store the sizezs of the sections in internal attributes
bool PlxConfigEeprom3::checkImageSize()
{
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(m_slot));
    Core::Eeprom     &eep(inst->getEeprom("PlxImaConfig"));
    unsigned char hwStationImg[508]; // 4b HW device ID, 88b SBR index, 416b station HW settings

    const unsigned int startAddr = 0x400;
    int bytesRead(eep.read(m_hwc, startAddr, hwStationImg, sizeof(hwStationImg)));

#if defined(DEBUG_PRINT)
    std::cout<<" Read  Eep: "<<eep.getName()<<" "<< bytesRead <<" bytes, "<<std::endl;

    std::cout << "EEPROM data:" << std::endl;
    for (unsigned int i=0; i<bytesRead; i++) {
        std::cout << hex << static_cast<unsigned short>(hwStationImg[i]) << std::endl;
    }
#endif
    _totalSize = 512; // 4b HW signature, 88b station index, 416b HW settings, 4b checksum
    _pcieSize =  getSectionSize(hwStationImg, 4); // Size of pcie station HW settings block
    _psw0Size = getSectionSize(hwStationImg, 12); // Size of psw0 station HW settings block
    _psw1Size = getSectionSize(hwStationImg, 20); // Size of psw1 station HW settings block
    _psw2Size = getSectionSize(hwStationImg, 28); // Size of psw2 station HW settings block
    _psw3Size = getSectionSize(hwStationImg, 36); // Size of psw3 station HW settings block
    _psw4Size = getSectionSize(hwStationImg, 44); // Size of psw4 station HW settings block
    _psw5Size = getSectionSize(hwStationImg, 52); // Size of psw5 station HW settings block
    _pswx2Size = getSectionSize(hwStationImg, 68); // Size of pswx2 station HW settings block
    _serdesSize = getSectionSize(hwStationImg, 76); // Size of serdes station HW settings block
    _totalSize += _pcieSize + _psw0Size + _psw1Size + _psw2Size + _psw3Size + _psw4Size + _psw5Size +  _pswx2Size + _serdesSize;
    return true;
}

// Read the data from the PLX config EEPROM on the THCTL board.
// The EEPROM will be there (it is part of the board design), although
// it may  not be initialized.
// Returns true if EEPROM was read successfully, false otherwise.
bool PlxConfigEeprom::readConfigEeprom()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom::readConfigEeprom()" << endl;
#endif

    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(m_slot));
    Core::Eeprom     &eep(inst->getEeprom("PlxImaConfig"));


    const unsigned int startAddr = 0;
    eep.read(m_hwc, startAddr , (unsigned char *) &eep_image,
            sizeof(PlxEepromImage) );

#if defined(DEBUG_PRINT)
std::cout<<" Read  Eep: "<<eep.getName()<<" "<<sizeof(PlxEepromImage)
             <<" bytes, "<<std::endl;

std::cout << "EEPROM data:" << std::endl;
    for (unsigned int i=0; i<sizeof(PlxEepromImage); i++) {
        void *p1 = static_cast<void *>(&eep_image);
        const unsigned char *pEep   = static_cast<unsigned char *>(p1);
        std::cout << hex << static_cast<unsigned short>(pEep[i]) << std::endl;
    }
#endif

    return true;
}

// Create an ordered list (using an STL container) of all registers found in
// the EEPROM.  Proper operation of the PLX 8664 requires that some registers
// be programmed before others, and the order they appear in EEPROM determines
// the order in which they're programmed at PLX startup.
// At this time, none of the registers we are programming are order-dependent.
// So, we will simply append each register to the end of the list.
//
// Return true for success, false for fail.
bool PlxConfigEeprom::createEepromList()
{
    for (unsigned int i=0; i<NUM_CONFIG_REGISTERS; i++) {
        // push_back appends to the end of the list.
        eep_reg_list.push_back(eep_image.config_reg[i]);
    }
    return true;
}


// Write the data from the image in memory to the config EEPROM on the THCTL
// board.  Returns true if EEPROM was written successfully, false otherwise.
bool PlxConfigEeprom::writeConfigEeprom()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom::writeConfigEeprom()" << endl;
#endif

    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(m_slot));
    Core::Eeprom     &eep(inst->getEeprom("PlxImaConfig"));

    const unsigned int startAddr = 0;
    eep.write(m_hwc, startAddr , (unsigned char *) &eep_image,
            sizeof(PlxEepromImage), false /*pre-clear*/ );

#if defined(DEBUG_PRINT)
std::cout<<" Write  Eep: "<<eep.getName()<<" "<<sizeof(PlxEepromImage)
             <<" bytes, "<<std::endl;
#endif

    return true;
}

// See if the data in EEPROM (now stored in a linked list) match the data in
// the config file.  The EEPROM may contain more data than the config file;
// for example, a PCI bus analyzer may program debug settings into the EEPROM,
// and our software must not overwrite those data.
//
// So, If there is an address match between the config file and the EEPROM
// data, then the data must also be compared.  There are 3 cases to consider:
//     a. If a register definition exists only in the config file, then append
//        a new definition to the linked list.
//     b. If a register definition exists only in the linked list, do nothing.
//     c. If a register definition exists in both the config file and the
//        linked list, then compare the data, and if there's a mismatch,
//        update the linked list.
//
// Returns true if there are no updates to the linked list, false otherwise.
bool PlxConfigEeprom::compareConfigData()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom::compareConfigData()" << endl;
#endif

    bool mismatch = false;

    // Iterate through the list of EEPROM register definitions.

    std::list<PlxConfigRegister>::iterator  itr;
    regMap_t                      eep_reg_map;
    for (itr = eep_reg_list.begin(); itr != eep_reg_list.end(); itr++) {
        PlxConfigRegister reg = *itr;
        unsigned short addr = reg.reg_addr;
        unsigned short data = reg.reg_data;

        // Does this register exist in the config file?
        // You must test for existence of a map entry first; if you simply
        // subscript a non-existent address (map key), the map will create a
        // new entry, which is the wrong behavior here.
        if (config_file_reg_map.count(addr) > 0) {
            unsigned int config_file_data = config_file_reg_map[addr];
            //PlxConfigRegister config_file_reg = config_file_reg_map[addr];
            //unsigned int config_file_data = config_file_reg.reg_data;
            if (data != config_file_data) {
                // We have an address match, and non-matching data, so update
                // the EEPROM data.  And, set a flag indicating that a
                // mismatch was found.
                reg.reg_data = config_file_data;
                mismatch = true;
#if defined(DEBUG_PRINT)
                cout << "Mismatch found for EEPROM address "
                     << hex << addr << endl;
#endif
            }  // if (reg_data)
        }  // if (count)

        // Create an up-to-date STL map of the EEPROM data as we iterate
        // through the list.
        eep_reg_map[addr] = data;
    }  // for itr

    // Now make sure all config file registers are accounted for in the EEPROM
    // list (i.e. check for new register definitions).
    regMap_t::iterator  map_itr;
    for (map_itr = config_file_reg_map.begin(); map_itr != config_file_reg_map.end(); map_itr++) {
        unsigned short config_file_addr = map_itr->first;
        if (eep_reg_map.count(config_file_addr) == 0) {
            // count() == 0 means the address was not found in the EEPROM map,
            // so add a new entry to the EEPROM list (not the map!), because
            // the the ordered list is the data we want to eventually write to
            // EEPROM.
            // For now, we add new registers at the end of the list.  We may
            // need to adopt more complicated ordering rules in the future.
            PlxConfigRegister reg;
            reg.reg_addr = config_file_addr;
            reg.reg_data = map_itr->second;
            eep_reg_list.push_back(reg);
        }
    }


    return (! mismatch);
}

// Does the number in byte 0 of the EEPROM image match the value defined
// in the PLX 8664 data sheet?  This function will compare and find out.
// Pre-requisite:  readConfigEeprom() must be called first.
// Return true if the validation signature matches, false otherwise.
bool PlxConfigEeprom::validateEepromSignature()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom::validateEepromSignature()" << endl;
#endif

    bool match = true;
    void *p1 = static_cast<void *>(&eep_image);
    const unsigned char *pEeprom = static_cast<unsigned char *>(p1);
    if (*pEeprom != EXPECTED_VALIDATION_SIGNATURE) {
#if defined(DEBUG_PRINT)
        cout << "EEPROM validation signature not found." << endl;
#endif
        match = false;
    }

    return (match);
}

// Validates that the first 4 bytes contains the HW signature
// Return true if the validation signature matches, false otherwise.
bool PlxConfigEeprom3::validateEepromSignature()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom3::validateEepromSignature()" << endl;
#endif
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(m_slot));
    Core::Eeprom     &eep(inst->getEeprom("PlxImaConfig"));
    unsigned int signature;
    const unsigned int startAddr = 0x400;
    eep.read(m_hwc, startAddr, (unsigned char *)&signature, sizeof(signature));
#if defined(DEBUG_PRINT)
    if (signature != 0xc0103dc4)
        cerr << "debug:  PlxConfigEeprom3::validateEepromSignature(), value = " << std::hex << signature << endl;
#endif
    
    return (signature == 0xC0103dc4);
}

// Validates that the first 4 bytes contains the HW signature
// Return true if the validation signature matches, false otherwise.
bool PlxConfigEeprom3::validateCheckSum()
{
#if defined(DEBUG_PRINT)
    cerr << "debug:  PlxConfigEeprom3::validateCheckSum(), size = " << _totalSize << endl;
#endif
    if (_totalSize == 0)
        return false;
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(m_slot));
    Core::Eeprom     &eep(inst->getEeprom("PlxImaConfig"));
    unsigned char img[_totalSize];
    const unsigned int startAddr = 0x400;
    unsigned int checkSum(0xa5); // The valid checksum includes this starting value.
    eep.read(m_hwc, startAddr, (unsigned char *)img, _totalSize); // Include checksum bytes at the end
    for (int i(0); i < _totalSize; i++)
        checkSum = (checkSum + img[i]) & 0xFF;
#if defined(DEBUG_PRINT)
                    cerr << "debug:  PlxConfigEeprom3::validateCheckSum(), checksum = " << std::hex << checkSum << std::dec << endl;
#endif
    return (checkSum == 0);
}

// Copy register definitions from the ordered list in memory to a memory image
// matching the PLX EEPROM data layout.
// Returns true for success, false for fail.
bool PlxConfigEeprom::copyEepromListToEepromImage()
{
#if defined(DEBUG_PRINT)
cerr << "debug:  PlxConfigEeprom::copyEepromListToEepromImage()" << endl;
#endif
    bool mismatch = false;

    // Set up the header data.
    eep_image.validation_signature = EXPECTED_VALIDATION_SIGNATURE;
    eep_image.unused_1 = 0;
    eep_image.reg_byte_count = file_image.reg_byte_count;

    // Iterate through the list of EEPROM register definitions.

    std::list<PlxConfigRegister>::iterator  itr;
    unsigned int i=0;
    for (itr = eep_reg_list.begin(); itr != eep_reg_list.end(); itr++) {
        PlxConfigRegister reg = *itr;
        unsigned short addr = reg.reg_addr;
        unsigned short data = reg.reg_data;

        eep_image.config_reg[i].reg_addr = addr;
        eep_image.config_reg[i].reg_data = data;
        if (i > NUM_CONFIG_REGISTERS) {
            COSMOS_THROW(Cosmos::RuntimeError,
                         "PlxImaConfig: too many registers in reg list",
                         "");
        }
    }  // for itr

    return (true);
}


//******************************************************************************
//* Test framework for the PlxConfigEeprom class.
//******************************************************************************
void
TestPlxEepromConfig::DCVTaskExecute()        // Used to execute a Task
{
    int             error;
    std::string     name;
    const int       chan = 0;

    m_dlog->useRegistry(localRegistry);
    m_dlog->DLogTestTitle("System EEPROM Validation");

    //Get all pins that match the Hardware Type Attribute in Task Description
    const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

    SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

    for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
            if (!TestSlot(thctl_slot)) continue;

            test_id = 0;

            if (!(LTXC::Core::Resource("_PHX_THCTL").constructMask(false)[thctl_slot]))
                {
                    continue;
                }

            // Test begins here.  Use a for loop to provide a context for 'break'
            // statements to exit from.
            if (LTXC::Core::Resource("_PHX_THCTL3").constructMask(false)[thctl_slot]) {
                bool status = true;   // true = ok, false = error
                for (unsigned int ii=0; ii<1; ii++)
                    {
                        PlxConfigEeprom3 eep(thctl_slot);

                        // Validate EEPROM signature
                        bool validSignature = eep.validateEepromSignature();
                        if (validSignature) {
                            m_dlog->DLogTestMessage(0, "Validation signature was found in EEPROM.");
                        }
                        else {
                            m_dlog->DLogTestMessage(0, "Validation signature was NOT found in EEPROM.");
                            break;
                        }

                        bool sizeStatus = eep.checkImageSize();
                        if (! sizeStatus) {
                            m_dlog->DLogFailMessage(testid_sizeof, thctl_slot, chan,
                                                    "", "PlxEepromImage size is inconsistent.");
                            break;
                        }

                        bool checkSumStatus  = eep.validateCheckSum();
                        if (checkSumStatus) {
                            m_dlog->DLogTestMessage(0, "Config file matches EEPROM data.");
                        }
                        else {
                            m_dlog->DLogTestMessage(0, "Config file does NOT match EEPROM data.");
                            break;
                        }
                    }   // Test ends here

                // Always datalog something, so the test does not appear as "untested" in
                // the summary.
                m_dlog->DLog(testid_overall, thctl_slot, chan, status, 1, 1, 1,
                             DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                             "Broadcom 88096 Config EEPROM Check");

            }
            else {
                bool status = true;   // true = ok, false = error
                for (unsigned int ii=0; ii<1; ii++)
                    {
                        PlxConfigEeprom eep(thctl_slot);

                        // Config file is not needed for U3.0.B1.1.  We will always program
                        // the EEPROM for PCIe Gen 1.
#if 0
                        // Here are the steps to check and update the PLX config EEPROM.
                        // Open and read the tester-specific configuration data file,
                        //   /opt/ltx_nic/pwrup/pci_config.
                        // If file not found, return immediately (with no error status).
                        bool configFilePresent = eep.readConfigFile();
                        if (! configFilePresent) {
                            m_dlog->DLogTestMessage(0, "/opt/ltx_nic/pwrup/pci_config file not found, skipping EEPROM configuration.");
                            break;
                        }
#else
                        // Create a hard-coded EEPROM image that represents the PCIe gen 1
                        // settings.
                        bool configFilePresent = eep.createConfigFileImage();
#endif
                        bool createMapStatus = eep.createConfigFileMap();
                        
                        bool sizeStatus = eep.checkImageSize();
                        if (! sizeStatus) {
                            m_dlog->DLogFailMessage(testid_sizeof, thctl_slot, chan,
                                                    "", "PlxEepromImage size is incorrect.");
                            break;
                        }

                        // Read EEPROM content from the PLX config EEPROM (not from the PLX
                        // itself).  If file data matches EEPROM data for register "Link Status
                        // and Control 2", return with no error.
                        //
                        bool eepReadStatus = eep.readConfigEeprom();
                        if (! eepReadStatus) {
                            m_dlog->DLogFailMessage(testid_readeeprom, thctl_slot, chan,
                                                    "", "Unable to read PLX config EEPROM.");
                            status = false;
                            break;
                        }

                        // Transfer EEPROM data to a linked list, to facilitate comparison.
                        bool createListStatus = eep.createEepromList();
                        bool validSignature = eep.validateEepromSignature();
                        if (validSignature) {
                            m_dlog->DLogTestMessage(0, "Validation signature was found in EEPROM.");
                        }
                        else {
                            m_dlog->DLogTestMessage(0, "Validation signature was NOT found in EEPROM.");
                        }

                        bool compareStatus  = eep.compareConfigData();
                        if (compareStatus) {
                            m_dlog->DLogTestMessage(0, "Config file matches EEPROM data.");
                        }
                        else {
                            m_dlog->DLogTestMessage(0, "Config file does NOT match EEPROM data.");
                        }
                        if (compareStatus && validSignature) {
                            // Matching file and eeprom images don't count, unless the validation
                            // signature is present in the EEPROM.
                            break;
                        }

                        // If EEPROM validation signature (byte 0) != 0x5A, that means no valid
                        // EEPROM was found, and we must program the complete EEPROM image.
                        // Even if the validation signature is present, we will program the
                        // complete EEPROM image anyway.  The code is much simpler, and the
                        // EEPROM image is fairly small.
                        //bool eepCopyStatus  = eep.copyFileImageToEepromImage();
                        bool eepCopyStatus  = eep.copyEepromListToEepromImage();
                        if (! eepCopyStatus) {
                            m_dlog->DLogFailMessage(testid_copy, thctl_slot, chan,
                                                    "", "Unable to copy internal data.");
                            status = false;
                            break;
                        }
                        //bool eepWriteStatus = false;
                        bool eepWriteStatus = eep.writeConfigEeprom();
                        if (eepWriteStatus) {
                            // Always log a write to the EEPROM, even if datalog level == off.
                            m_dlog->DLogTestMessage(1, "Write to EEPROM completed.");
                        }
                        else {
                            m_dlog->DLogFailMessage(testid_writeeeprom, thctl_slot, chan,
                                                    "", "Write to EEPROM failed.");
                            status = false;
                            break;
                        }

                        //
                        // If EEPROM config reg byte count == 0, this is a first-time update.  If
                        // byte count >= 6, this is a subsequent update.  We handle both cases the
                        // same way.  If byte count > 6, there are other (more than one) config
                        // data items in the EEPROM that must be preserved (I think the
                        // PlxConfigEeprom object does specify all of the config data).  If (byte
                        // count modulo 6) != 0, that's a config error from a software point of
                        // view, and it will be corrected when the new image is written out to
                        // EEPROM.
                        //
                        // Update selected fields in the PlxConfigEeprom object from the config
                        // file.  Data from the file data overrides the entire register contents,
                        // not just a single bit field.
                        //
                        // Write the new data to the PLX config EEPROM.  Write the entire data
                        // image to the EEPROM.  After writing new data to EEPROM, output a
                        // message stating that a power cycle of the tester and a CPU reboot are
                        // required.
                        //
                    } // test ends here

                // Always datalog something, so the test does not appear as "untested" in
                // the summary.
                m_dlog->DLog(testid_overall, thctl_slot, chan, status, 1, 1, 1,
                             DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                             "PLX 8664 Config EEPROM Check");
            }
        }   // for bucket

} // end TestPlxEepromConfig::DCVTaskExecute()
