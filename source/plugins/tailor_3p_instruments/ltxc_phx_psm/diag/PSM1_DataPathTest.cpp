/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_DataPathTest.cpp
// Description:
//
// History:
//   2015/11/17  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cstdlib>
#include "UnisonDriver.h"
#include "include/Psm.h"             // adrivers

#include "PSM1_DataPathTest.h"
#include "PSM1_DiagUtil.h"

#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "PSM_TestID_Registry.h"

#include "testerbus/resource/SlotRsrcIter.h"


#include "tailor/config/infrastructure/TailorHwInterface.h"

using namespace	LTXC;
using namespace LTXC::DCVAPI;
using namespace Core;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

void PSM1_DataPathTest::TaskCleanup(const utl_IPinML &psm1Ipins)
{
   PSM.Initialize();
}

LTXC::DCVAPI::DiagStatus PSM1_DataPathTest::Execute(const utl_IPinML &psm1Ipins)
{
    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int  testId = 0;
    int sizeOfInt = 4;

    Core::Resource psm1Rsrc(psm1Ipins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    for (Core::SlotRsrcIter sItr(psm1Rsrc); !sItr.atEnd(); ++sItr) {
        int psmSlot = sItr.getSlotId();
        BoolS slotValid(false);
        StringS hwType = SYS.GetHardwareType(psmSlot, slotValid)[0];
        Core::Instrument *psm1Instr = Psm1DiagUtil::getInstrumentForSlot(psmSlot);
        Tailor::TailorHwInterface *hwItf(Tailor::TailorHwInterface::getInterface(psm1Instr));

        if (!hwItf) return DCVAPI::DIAGSTATUS_DONE;  // Or handle error message.

        Core::SPI_Bus & discSpi(hwItf->getSpiBus(0));  // Spi0 is disconnect
        Core::SPI_Bus & attnSpi(hwItf->getSpiBus(1));  // Spi1 is attenuate.

        bool TestFailed(false);

        const unsigned int testPat(0x12345678);  //  Some simple test-pattern.
        const unsigned int sizeofTestPat(sizeof(testPat));
        int readArr[64];
        {
            // 552 Disconnect bits or 69 bytes for PSM1
            // 66 bytes for PSM7
            unsigned int readData;
            Cosmos::Mutex & lockit(discSpi.getMutex());
            int speed = 5;
            Core::SPI_Bus::SpiMode spiMode = Core::SPI_Bus::SPIMode0;
            discSpi.init(hwc, speed, spiMode);
            // Start shift of test-pattern.
            discSpi.write(hwc, (const unsigned char*)&testPat, sizeofTestPat, true);
            // Capture testPat and shift in zeros, terminate transaction.
            discSpi.read(hwc, (unsigned char*)readArr, sizeof(readArr), false);
#if 0
            std::cout << "readData: " << std::hex;
            for (int i = 0; i < 64; ++i) 
                std::cout << readArr[i] << " ";
            std::cout << std::endl;
#endif
            if (TesterBusIf::isSimMode())
                readData = testPat;
            else {
                int discBytes = 4;
                if (hwType == "PSM1") {
                    // 69 (total disconnect bytes) - 4 (size of int) = 65
                    discBytes = 69;
                }
                else if (hwType == "PSM7") {
                    // 66 (total disconnect bytes) - 4 (size of int) = 62
                    discBytes = 66;
                    testId += 7000;
                }
                else if (hwType == "PSM8") {
                    // 27 (total disconnect bytes) - 4 (size of int) = 156
                    discBytes = 160;
                    testId += 8000;
                }
                readData = *((unsigned int *) &(((unsigned char*)readArr)[discBytes-sizeOfInt]));

                DLOG::DLog(
                    testId,
                    psmSlot,
                    0,
                    readData,
                    testPat,
                    testPat,
                    testPat,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_HEX32,
                    "Disconnect data pattern 0x12345678");
            }
        }

        {
            // 80 Attenuate bits or 10 bytes for PSM1
            // PSM7 does not have attenuate. 66 disconnect bytes
            unsigned int readData;
            Cosmos::Mutex & lockit(attnSpi.getMutex());
            int speed = 5;
            Core::SPI_Bus::SpiMode spiMode;
            if (hwType != "PSM8") {
                // Init for Spi Mode 3 operation.
                spiMode = Core::SPI_Bus::SPIMode3;
            }
            else { // PSM8
                // Init for Spi Mode 0 operation.
                spiMode = Core::SPI_Bus::SPIMode0;
            }
            attnSpi.init(hwc, speed, spiMode);
            // Start shift of test-pattern.
            attnSpi.write(hwc, (const unsigned char*)&testPat, sizeofTestPat, true);
            // Capture testPat and shift in zeros, terminate transaction.
            discSpi.read(hwc, (unsigned char*)readArr, sizeof(readArr), false);
#if 0
            std::cout << "readData: " << std::hex;
            for (int i = 0; i < 64; ++i) 
                std::cout << readArr[i] << " ";
            std::cout << std::endl;
#endif
            if (TesterBusIf::isSimMode())
                readData = testPat;
            else {
                int attnBytes = 4;
                if (hwType == "PSM1") {
                    // 10 (total attenuate bytes) - 4 (size of int) = 6 
                    attnBytes = 10;
                }
                else if (hwType == "PSM7") {
                    // 66 (total disconnect bytes) - 4 (size of int) = 62
                    // no attenuate on PSM7; use disconnect bytes
                    attnBytes = 66;
                }
                else if (hwType == "PSM8") {
                    // 27 (total disconnect bytes) - 4 (size of int) = 23
                    attnBytes = 27;
                }
                readData = *((unsigned int *) &(((unsigned char*)readArr)[attnBytes-sizeOfInt]));

                DLOG::DLog(
                    testId + 10,
                    psmSlot,
                    0,
                    readData,
                    testPat,
                    testPat,
                    testPat,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_HEX32,
                    "Connect data pattern 0x12345678");
            }
        }
    }
    return DCVAPI::DIAGSTATUS_DONE;
};
