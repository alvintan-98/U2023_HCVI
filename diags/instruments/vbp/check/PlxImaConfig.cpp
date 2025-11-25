/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PlxImaConfig.h" // Assure can compile standalone.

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
const int testid_overall      = 700;


// Initialize the Eeprom object, if not already done.
// TODO:  This class should be implemented as a singleton (one instance per
// THCTL).
PlxConfigEeprom::PlxConfigEeprom(unsigned int slot) :
      m_slot(slot)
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
    bool stat = eep.read(m_hwc, startAddr , (unsigned char *) &eep_image,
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

    return stat;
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

        name = UTL::UTL_SYSTEMDIAG::GetInstrumentNameForSlot(thctl_slot);
        if (name != "PHX_VBP")
        {
            continue;
        }

    // Test begins here.  Use a for loop to provide a context for 'break'
    // statements to exit from.
    bool status = true;   // true = ok, false = error
    for (unsigned int ii=0; ii<1; ii++)
    {
        PlxConfigEeprom eep(thctl_slot);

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
 
    } // test ends here

    // Always datalog something, so the test does not appear as "untested" in
    // the summary.
    m_dlog->DLog(testid_overall, thctl_slot, chan, status, 1, 1, 1,
            DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
            "PLX 8664 Config EEPROM Check");

    }   // for bucket

} // end TestPlxEepromConfig::DCVTaskExecute()
