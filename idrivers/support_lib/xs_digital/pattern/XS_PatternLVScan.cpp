//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_PatternLVScan.cpp
// Created: 7/29/2015
// Description:
//
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <algorithm>

#if !defined(STAND_ALONE)

#include <HWT_Primitives.hxx>
#include "XS_ScanShiftData.h"

#include <iostream>
#include <iterator>


#endif // !defined(STAND_ALONE)

//
// DPMOS pattern demystified
//
// Elements of DPMOS
// - Scan configuration
// - Scan XRef
// - Initial vector
// - Parallel data
// - Background vector
// - Scan Data
// - Sequence table
//
// DPMOS scan configuration
//     The scan configuration is a matter of taking the scan pins needed and figuring out which pins make up the scan chain
//   for each one. 
//     In FX1, the scan shift order is fixed and so the scan chain is determined by the proximity of the scan 
//   pins to each other within the chain. This shift order is the legacy_shift_order below. So for example, scan pins at
//   0 and 12 are 8 spaces away from each other and could each have a full 8 pins worth of vector data to work with, but
//   scan pins at 0 and 1 are right next to each other and so each pin can only use its own vector memory.
//     In FX2, there are muxes that can be configured to generate many different shift orders. There is a data structure,
//   ScanShiftOrderArray which holds the different shift orders available. This data structure is indexed by the scan pin
//   usage per patgen within the board.
//
// Scan XRef
//     The Scan Xref is a data structure which maps the offset of a vector in the patternLV to the offset at which
//   that vector gets loaded. For non-scan patterns, this is a simple 1:1 mapping, but scan patterns require the insertion
//   of additional vectors into the memory. There is an additional vector at the start of the pattern as well as vectors
//   which contain data for the scan chains. The scanXRef can be used by calling the API GetDestLoadAddress().
//
// Initial vector
//     DPMOS patterns contain an extra initial vector which tells the patgen which pins are the scan pins. This vector contains
//   0x20 (16 channel mode) or 0x4 (32 channel mode) for scan pins and 0x0 for non-scan pins. There is a microinstruction on
//   vector of RPT 2047.
//
// Parallel data
//     DPMOS patterns can contain parallel vectors that are like any other DPM vectors.
//
// Background vectors
//     Background vectors are vectors which are not executed by the patgen, they supply the background data that will be used
//   for the scan cycles. Background vectors are found in the patternLV and get loaded just like ordinary parallel data. 
//   Background vectors have a microinstruction of RPT 0x7ff.
//
// Scan Data
//     Scan data is loaded after the background vectors. Scan data is interleaved through the scan chain pins for the scan pin.
//   For example, if our scan chain is pins 0, 1, 2, 3 we will put 3 cycles of scan data on pin 0, 3 cycles on pin 1, 3 cycles
//   on pin 2, 3 cycles on pin 3 then advance to the next vector and start over with pin 0. Scan vectors have a micro instruction
//   of SHD with a count of the number of cycles in the scan chain. So our example of 4 pins would be SHD 12.
//     In 32-chanel mode, we build our 6 bits of vector data per pin (3 cycles at 2 bits per cycle), but when we load the data,
//   we load the lower 3 bits in the lower channel 
// 
//
// Sequence Table
//     The sequence table entry for a scan pattern needs to be flagged as a DPMOS pattern. The pattern count loaded into the 
//   Sequence Table needs to contain the appropriate number of scan cycles, but not the initial vector or the background vectors
//   since those are not actual executable cycles.
//
const int XSNumPatgen = 4;
const int XSPinsPerPatgen = 4;

std::ostream& ScanShiftData::
dump(std::ostream& out) const
{
    out << "Chan: " << testerChannel << " scanPatgenUage:" << hex << scanPatgenUsage << dec << endl;
    for (int i = 0; i < XSNumPatgen; i++)
        out << "Patgen: " << i << hex << " pscan0c: " << pscan0c[i] << " pscan2c: " << pscan2c[i] << " pscandLower: " << pscandLower[i] << " pscandUpper: " << pscandUpper[i] << dec << endl;
    return (out);
}

ostream&operator<<(std::ostream& out, const ScanShiftData& scanShiftData)
{
    return (scanShiftData.dump(out));
}

#if !defined(STAND_ALONE)

static const int legacy_shift_order[] = { 0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11 };
extern utl_HWAttr &GetXSDigitalFilter(); // in XS_PatternLV.cpp

void XS_PatternLV::
ScanSetup()
{
    if (IsScanPatternType())
    {
        SlotToScanPinsSetMap.clear();
        GlobalMinShiftCount = 16;
        //
        // First get the list of scan pins per slot
        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        UTL::PinML scanPins = src_patlv.GetScanPins();
        TesterChannelToPgidMap.clear();
        if (scanPins.Valid())
        {
            utl_IPinML iScanPins = UTL_GetInternalPinML(scanPins);
            // Disable NULL_PINS and pins not of this hwType
            iScanPins.SetFilter(GetXSDigitalFilter());
            for (utl_IPinMLIter pinItr = iScanPins.Begin(); !pinItr.End(); pinItr++)
            {
                SlotToScanPinsSetMap[(*pinItr).GetBoardSlot()].insert((*pinItr).GetBoardChannel());
                TesterChannelToPgidMap[(*pinItr).GetInstance()] = (*pinItr).GetPgid();
            }
        }
        //
        // Now, get the scan mux configuration for FX2 and get the scan shift order
        if (!SlotToScanPinsSetMap.empty())
        {
            for (std::map<int, std::set<int> >::const_iterator SlotToScanPinsSetMapIter = SlotToScanPinsSetMap.begin(); SlotToScanPinsSetMapIter != SlotToScanPinsSetMap.end(); SlotToScanPinsSetMapIter++)
            {
                int boardSlot = SlotToScanPinsSetMapIter->first;
                const std::set<int>& scanPinsForSlot = SlotToScanPinsSetMapIter->second;
                ScanShiftData scanShiftData;
                int min_shift_count = 16;
                GenerateScanShiftData(boardSlot, scanPinsForSlot, XS_SeaOfScanMode, scanShiftData, min_shift_count);
                GlobalMinShiftCount = std::min(min_shift_count, GlobalMinShiftCount);
                SlotToScanShiftDataMap[boardSlot] = scanShiftData; // Save the scan shift configuration
            }
        }
        //
        // Now build the load xref to plan out where parallel vectors and scan data will be loaded.
        BuildScanLoadXref();
    }
}

std::vector<int> XS_PatternLV::
GetScanShiftOrder (UTL::PinM pin, UTL::SITE site) const
{
    utl_PinSRec pinSRec = UTL_GetPinRecFromPinM(pin, site);
    int boardSlot = pinSRec.GetBoardSlot();
    int boardChannel = pinSRec.GetBoardChannel();
    return GetScanShiftOrder(boardSlot, boardChannel);
}

//
// Given a pin and site, get an array of tester channels to be loaded with data for that pin.
std::vector<int> XS_PatternLV::
GetScanShiftOrder (int boardSlot, int boardChannel) const
{
    std::vector<int> rval;
    //
    // Check our scan configs to see if one exists for this board
    std::map<int, ScanShiftData>::const_iterator SlotToScanShiftDataMapIter = SlotToScanShiftDataMap.find(boardSlot);
    if (SlotToScanShiftDataMapIter != SlotToScanShiftDataMap.end())
    {
        bool foundPin = false;
        const ScanShiftData& shiftData = SlotToScanShiftDataMapIter->second;
        int startOffset = 0;
        const int* shiftOrder = NULL;
        int shift_order_length = 1;

        map<int,int>::const_iterator scanShiftLookupIter = shiftData.scanShiftLookup.find(boardChannel);
        if (scanShiftLookupIter != shiftData.scanShiftLookup.end())
        {
            //
            // Legacy mode, build a scan shift order using the legacy mode ordering
            if (shiftData.scanPatgenUsage == 0 || shiftData.scanPatgenUsage == 1)
            {
                startOffset = find(legacy_shift_order, legacy_shift_order + 16, boardChannel % 16) - legacy_shift_order;
                shiftOrder = legacy_shift_order;
                shift_order_length = 16;

                if (startOffset == 16)
                    return (rval); // should never happen
            }
            //
            // Sea of scan mode, lookup the scan shift order in the big table
            else
            {
                int scanShiftIndex = scanShiftLookupIter->second;
                // Look up the scan shift ordering from the big data structure
                const ScanShiftOrderDataRec& shift_rec_data = ScanShiftOrderArray[shiftData.scanPatgenUsage];
                shiftOrder = shift_rec_data.scan_pins_array[scanShiftIndex];
                shift_order_length = shift_rec_data.num_pins_in_shift;
            }
        }
        else
            return (rval); // no data to be loaded for this channel

        for (int shiftOrderIndex = 0; shiftOrderIndex < GlobalMinShiftCount; shiftOrderIndex++)
        {
            int shiftOrderOffset = (startOffset + shiftOrderIndex) % shift_order_length;
            int testerChannel = shiftData.testerChannel + shiftOrder[shiftOrderOffset];
            if (shiftData.legacyOverlap32ChMode == true) {
                // we are loading in legacy shift with pins that overlap (same patgen and pin index)
                // i.e., tester channel 0 and 512, need to convert the load pin to point the the correct
                // scan data buffer.
                int boardOffset = 0;
                if (boardChannel >= 16) {
                    boardOffset = 16;
                }
                // upper channel, look at pscand for this pin to find the offset from the first channel
                // for this patgen.
                int patGenIndex = ((boardChannel-boardOffset)/4);
                int pinIndex = boardChannel % 4;
                int firstPatGenChannel = patGenIndex*4;
                int DataBank = 0;
                if (boardChannel >=16)
                    DataBank = (shiftData.pscandUpper[patGenIndex] >> (pinIndex*8)) & 0x3;
                else
                    DataBank = (shiftData.pscandLower[patGenIndex] >> (pinIndex*8)) & 0x3;
                testerChannel = shiftData.testerChannel + firstPatGenChannel + DataBank;
            }
            rval.push_back(testerChannel);
        }            
//        cout << " scan shift order for tester channel:" << shiftData.testerChannel << " is:";
//        for (vector<int>::const_iterator rvalIter = rval.begin(); rvalIter != rval.end(); rvalIter++)
//            cout << *rvalIter << ", ";
//        cout << endl;
    }
    return rval;
}

//-------------------------------------------------------------------------------------------------------
// This method creates the data needed to program the pscan0c, pscan2c and pscand registers
// for the FX2 scan hardware. The data is written into the scanShiftData array and is used
// by the CreateScanLoadId method of Thread_Stage3.cxx. The scan_pin_usage parameter contains
// one bit for every scan pin used (pins 0..15 or are in bits 0..15, pins 512..537 are in bits
// 16..31).  The data_index is the location to start writing the register data into
// the scanShiftData array at.
//-------------------------------------------------------------------------------------------------------
int XS_PatternLV::
GenerateScanShiftData(int boardSlot,
                      const std::set<int> &scanPinsForSlot,
                      XS_ScanHardwareMode shift_mode,
                      ScanShiftData& scanShiftData,
                      int& min_shift_count) const
{
    int status = 0;
    int boardScanIndex = 0; // index of the scan pin on this board
    scanShiftData.legacyOverlap32ChMode = false;
    int boardTesterChannel = GetTesterChannelForSlot(boardSlot); // first tester channel on the board

    // The hardware shift mode for the pattern can be XS_ScanHardwareMode and it have a mixture of FX1 and
    // FX2 scan pins. First we need to see if this board has FX2 pins, in that case the shift hardware needs
    // to be program and thus we set the internal_mode to XS_ScanHardwareMode. If the card is FX1, then
    // the card does not have shift hardware to be programed and thus we set the internal_mode to
    // XS_NoLoadReq.

    XS_ScanHardwareMode internal_mode = XS_NoLoadReq;
    evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(boardTesterChannel);
    if (pin_attrs != NULL && (pin_attrs->IsAttrFlagSet(evAttr_PECHD) == TRUE || pin_attrs->IsAttrFlagSet(evAttr_PECHS) == TRUE))
        internal_mode = XS_SeaOfScanMode;

    int lowerUpperCount = (pin_attrs && pin_attrs->IsAttrFlagSet(evAttr_MD32CH)) ? 2 : 1;

    if (internal_mode == XS_SeaOfScanMode) // FX2 patgen
    {
        // create a scan_pin_usage word that contains the number of pins per patgen
        // 3 bits per patgen, with patgen0 at bits 0,1,2.  This word will be used to
        // lookup the how to program the shift hardware ports. The ports to use are
        // dependent on the number of pins per patgen.
        int scan_patgen_usage = 0;
        //
        // Loop over patgens
        for (int patgenIndex = 0; patgenIndex < XSNumPatgen; patgenIndex++)
        {
            map<int, int> pgidToScanChainIndex; // map from the pgid of the tester channel to the scan chain index used
            int nextScanChainIndex = 0;         // used to track assignments of the patgen scan chain to pins
            //
            // Loop over pins within each patgen
            for (int patgenPinIndex = 0; patgenPinIndex < XSPinsPerPatgen; patgenPinIndex++)
            {
                bool pinsOverlap = false;
                int lowerScanChainIndex = -1;
                //
                // Loop over the lower 16 pins vs upper 16 pins in 32-channel mode
                bool pinUsed = false;
                for (int lowerUpper = 0; lowerUpper < lowerUpperCount; lowerUpper++)
                {
                    // index of the channel within the board
                    int boardChannelIndex = (patgenIndex * XSPinsPerPatgen) + patgenPinIndex + ((lowerUpper) == 1 ? 16 : 0);

                    if (!scanPinsForSlot.count(boardChannelIndex))
                        continue; // not a scan pin

                    if (lowerUpper==0)
                        pinUsed = true;

                    // index of the channel within the tester
                    int testerChannel = boardTesterChannel + (patgenIndex * XSPinsPerPatgen) + patgenPinIndex + ((lowerUpper) == 1 ? 512 : 0);
                    // look up the pgid of this tester channel.
                    std::map<int,int>::const_iterator TesterChannelToPgidMapIter = TesterChannelToPgidMap.find(testerChannel);
                    int pgid = (TesterChannelToPgidMapIter != TesterChannelToPgidMap.end()) ? TesterChannelToPgidMapIter->second : -1;
                    //
                    // pgids within a patgen can share scan data. So we are going to allocate scan chains to pgids
                    // in case the same pgid is found within the same patgen a second time.
                    map<int, int>::iterator pgidToScanChainIndexIter = pgidToScanChainIndex.lower_bound(pgid);
                    int scanChainIndex = nextScanChainIndex;
                    if (pgidToScanChainIndexIter == pgidToScanChainIndex.end() || pgidToScanChainIndexIter->first != pgid)
                    {   // not found, allocate a new scan chain to this pgid
                        pgidToScanChainIndex.insert(pgidToScanChainIndexIter, make_pair(pgid, nextScanChainIndex));
                        scanShiftData.scanShiftLookup[boardChannelIndex] = boardScanIndex++;
                        nextScanChainIndex++;
                    }
                    else
                        scanChainIndex = pgidToScanChainIndexIter->second;

                    if (lowerUpper == 0) {
                        scanShiftData.pscandLower[patgenIndex] |= ((scanChainIndex | 0x10) << 8 * patgenPinIndex);
                        lowerScanChainIndex = scanChainIndex;
                    }
                    else {
                        scanShiftData.pscandUpper[patgenIndex] |= ((scanChainIndex | 0x10) << 8 * patgenPinIndex);
                        if (pinUsed && lowerScanChainIndex != scanChainIndex) 
                            // upper and lower pins both used and contain different scan chains.
                            pinsOverlap = true;
                    }
                }
                if (pinsOverlap)
                    scanShiftData.legacyOverlap32ChMode = true;
            }
            if (nextScanChainIndex > XSPinsPerPatgen)
            {
                ostringstream errMsg;
                errMsg << "Unable to load pattern: " <<  EV_NS(GetName());
                errMsg << ". This pattern violates the FX2 channel assignment rules when utilizing FX2-32 channel mode. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels can support scan operations. This pattern violates this rule for pins ";
                for (map<int,int>::const_iterator pgidToScanChainIndexIter = pgidToScanChainIndex.begin(); pgidToScanChainIndexIter != pgidToScanChainIndex.end(); pgidToScanChainIndexIter++)
                {
                    if (pgidToScanChainIndexIter != pgidToScanChainIndex.begin())
                        errMsg << ", ";
                    errMsg << EV_NS(UTL_GetPinMFromPgid(pgidToScanChainIndexIter->first).GetName());
                }
                status = -1;
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
            }

            scan_patgen_usage |= (nextScanChainIndex << patgenIndex * 3);
        }
        if (status == 0)
        {
            // now get the information needed to program the shift order to the pins on this PEC.
            
            const ScanShiftOrderDataRec& shift_rec_data = ScanShiftOrderArray[scan_patgen_usage];
            min_shift_count = shift_rec_data.num_pins_in_shift;
            int num_scan_pins = shift_rec_data.num_scan_pins;

            if (num_scan_pins != 0) // entry was found in the table
            {
                for (int patgen = 0; patgen < XSNumPatgen; patgen++)
                {
                    // initialize the entries to write 0s to all pscan0c and pscan2c registers
                    scanShiftData.pscan0c[patgen] = 0xD0101010;
                    scanShiftData.pscan2c[patgen] = 0x10101010;
                }


                // loop through each set of scan pins and determine the ports required to program the shift order
                for (int scan_pin_index = 0; scan_pin_index <  shift_rec_data.num_scan_pins; scan_pin_index++)
                {
                    for (int shift_pin_index = 0; shift_pin_index < shift_rec_data.num_pins_in_shift - 1; shift_pin_index++)
                    {
                        int to_scan_pin = shift_rec_data.scan_pins_array[scan_pin_index][shift_pin_index];
                        int from_scan_pin = shift_rec_data.scan_pins_array[scan_pin_index][shift_pin_index + 1];
                        int from_bus = shift_rec_data.scan_pins_bus_array[scan_pin_index][shift_pin_index + 1];
                        int from_patgen = from_scan_pin / XSNumPatgen;
                        int from_patgen_pin = from_scan_pin % 4;
                        int to_patgen = to_scan_pin / XSNumPatgen;
                        int to_patgen_pin = to_scan_pin % 4;
                        int from_port = -1;
                        int to_port = -1;
                        if ((XS_ScanBusToPort[from_bus].portA - 1) / XS_PortsPerPatgen == from_patgen)
                        {
                            from_port = XS_Port_To_OutputBits[XS_ScanBusToPort[from_bus].portA];
                            to_port = XS_Port_To_InputBits[XS_ScanBusToPort[from_bus].portB];
                        }
                        else
                        {
                            from_port = XS_Port_To_OutputBits[XS_ScanBusToPort[from_bus].portB];
                            to_port = XS_Port_To_InputBits[XS_ScanBusToPort[from_bus].portA];
                        }

                        // fill in the from port in the scan register data
                        int from_shift = (from_patgen_pin % 2) * 16 + 8;
                        if (from_patgen_pin  > 1)
                            scanShiftData.pscan2c[from_patgen] |= ((from_port | 0x10) << from_shift);
                        else
                            scanShiftData.pscan0c[from_patgen] |= ((from_port | 0x10) << from_shift);

                        // fill in the to port in the scan register data
                        int to_shift = (to_patgen_pin % 2) * 16;
                        if (to_patgen_pin  > 1)
                            scanShiftData.pscan2c[to_patgen] |= ((to_port | 0x10) << to_shift);
                        else
                            scanShiftData.pscan0c[to_patgen] |= ((to_port | 0x10) << to_shift);

                    }
                }

                scanShiftData.testerChannel = boardTesterChannel;
                scanShiftData.scanPatgenUsage = scan_patgen_usage;
                scanShiftData.legacyOverlap32ChMode = false;
            }
            else  //  (num_scan_pins == 0) means that entry was not found in the table, load legacy shift order
            {

                // Legacy shift order is used when the number of scan pins per card is 1, anywhere the
                // lookup table contains 0 scan pins (this can occur when there are more than 4 scan pins
                // on a patgen, more than 8 pins per card, etc.).
                //
                min_shift_count = (boardScanIndex > 1) ? 1 : 16; // more than 1 scan pin on the board and we only
                // have a shift depth of 1.
                scanShiftData.testerChannel = boardTesterChannel;
                scanShiftData.pscan0c[0] = 0xD0101910;  // pscan0c patgen 0
                scanShiftData.pscan2c[0] = 0x10141010;  // pscan2c patgen 0
                scanShiftData.pscan0c[1] = 0xD0101610;  // pscan0c patgen 1
                scanShiftData.pscan2c[1] = 0x10131010;  // pscan2c patgen 1
                scanShiftData.pscan0c[2] = 0xD0101310;  // pscan0c patgen 2
                scanShiftData.pscan2c[2] = 0x10131010;  // pscan2c patgen 2
                scanShiftData.pscan0c[3] = 0xD0101910; // pscan0c patgen 3
                scanShiftData.pscan2c[3] = 0x10171010; // pscan2c patgen 3
                scanShiftData.scanPatgenUsage = 1;           // legacy scan, 1 pin per card does not matter which pin

                if (scanShiftData.legacyOverlap32ChMode == false) {
                    // if pins 32 ch mode pins overlap we need to use pscand to chose the scan bank
                    // to load the scan data to. If there is no overlap the scan data can be loaded
                    // directly to the scan pin, thus we program the pin to data bank 1 to 1.
                    scanShiftData.pscandLower[0] = 0x13121110;  // pscand  patgen 0 lower channels
                    scanShiftData.pscandUpper[0] = 0x13121110;  // pscand  patgen 0 upper channels
                    scanShiftData.pscandLower[1] = 0x13121110;  // pscand  patgen 1 lower channels
                    scanShiftData.pscandUpper[1] = 0x13121110;  // pscand  patgen 1 upper channels
                    scanShiftData.pscandLower[2] = 0x13121110;  // pscand  patgen 2 lower channels
                    scanShiftData.pscandUpper[2] = 0x13121110;  // pscand  patgen 2 upper channels
                    scanShiftData.pscandLower[3] = 0x13121110; // pscand  patgen 3 lower channels
                    scanShiftData.pscandUpper[3] = 0x13121110; // pscand  patgen 3 upper channels
                }
            }
        }
    }
    else // FX1 patgen
    {
        // The hardware shift mode is SeaOfScan but this card is not a FX2 card and thus
        // does not need to be programed. A entry is being made for this card so the
        // GetTesterChannelShiftOrder method will fill in the shift order for the
        // FX1 pins. The tester channel and scan_patgen_usage are all that is filled in
        // and the scan_patgen_usage is 0, this will cause the load code to skip this
        // entry.

        scanShiftData.testerChannel = boardTesterChannel;
        scanShiftData.pscandLower[0] = 0x13121110;  // pscand  patgen 0 lower channels
        scanShiftData.pscandUpper[0] = 0x13121110;  // pscand  patgen 0 upper channels
        scanShiftData.pscandLower[1] = 0x13121110;  // pscand  patgen 1 lower channels
        scanShiftData.pscandUpper[1] = 0x13121110;  // pscand  patgen 1 upper channels
        scanShiftData.pscandLower[2] = 0x13121110;  // pscand  patgen 2 lower channels
        scanShiftData.pscandUpper[2] = 0x13121110;  // pscand  patgen 2 upper channels
        scanShiftData.pscandLower[3] = 0x13121110; // pscand  patgen 3 lower channels
        scanShiftData.pscandUpper[3] = 0x13121110; // pscand  patgen 3 upper channels
        scanShiftData.scanPatgenUsage = 0;
        //
        // Calculate the minimum distance between two scan pins.
        min_shift_count = 16;
        int lastPin = -1;
        for (int i = 0; i < 32; i++) // iterate over the array twice
        {
            if (scanPinsForSlot.count(legacy_shift_order[i % 16])) // if this pin is a scan pin
            {
                if (lastPin != -1)
                    min_shift_count = std::min(min_shift_count, (i - lastPin));
                lastPin = i;
            }
        }
        for (std::set<int>::const_iterator scanPinsForSlotIter = scanPinsForSlot.begin(); 
             scanPinsForSlotIter != scanPinsForSlot.end(); scanPinsForSlotIter++)
            scanShiftData.scanShiftLookup[*scanPinsForSlotIter] = 0;
    }

    return (status);
}

std::ostream&operator<<(ostream& out, XSmicro_instr_id id)
{
    if (id.id.inst_id == XS_MICRO_ID_SHD)
        out << "SHD:" << id.id.repeat_count;
    else if (id.id.inst_id == XS_MICRO_ID_RPT)
        out << "RPT:" << id.id.repeat_count;
    else if (id.id.inst_id == XS_MICRO_ID_NOP)
        out << "NOP";
    else 
        out << "???";
    return out;
    
}


//
// This function fills in the microids into the extra vectors needed for scan patterns.
// It also populates the LoadOffsetToScanVectorInfoMap, which is used to reverse engineer scan info for datalogging
void XS_PatternLV::
InsertScanDataMicroinstructions(const std::vector<XSmicro_instr_id>& microids, int Offset, std::vector<XSmicro_instr_id>& microidsWithScan) 
{
    //
    // get the source pattern scan vector locations and
    // translate them to their locations in the destlv
    std::vector<pair<int,int> > destScanOffsets;
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    std::vector<std::pair<int, int> > scanOffsets = src_patlv.GetScanVectorList();
    for (std::vector<std::pair<int, int> >::const_iterator nextScanIter = scanOffsets.begin(); nextScanIter != scanOffsets.end(); nextScanIter++)
    {
        int destScanOffset = -1, destEndAddr = -1;
        GetGenericDestAddress(nextScanIter->first, destScanOffset, destEndAddr);
        if (destScanOffset >= Offset) // we only care about scan vectors after Offset
            destScanOffsets.push_back(make_pair(destScanOffset, nextScanIter->second));
    }
    microidsWithScan.reserve(GetPatternSize()); // reserve memory so we don't have memory 
                                                //  allocations happening as we fill up this vector
    XSmicro_instr_id bgMicroId;
    bgMicroId.id.inst_id = XS_MICRO_ID_RPT;
    bgMicroId.id.repeat_count = 0x800; // magic value that signals a background vector
    bgMicroId.id.is_const = 0;

    if (Offset == 0) {
        // scan patterns start with an initial vector that identifies the scan pins. Insert an
    // empty micro id for that vector
        XSmicro_instr_id initialMicroId;
        initialMicroId.id.inst_id = XS_MICRO_ID_RPT;
        initialMicroId.id.repeat_count = 2047; // magic value that signals the patgen
        initialMicroId.id.is_const = 0;
        microidsWithScan.push_back(initialMicroId);
    }
    int scanChainIndex = 0;
    int numScanChain = destScanOffsets.size();

    int NumVecs = microids.size();
    int cycleCount = 0; // cycle count at the start of the current vector
    for (int destVector = 0; destVector < NumVecs; destVector++)
    {
        // copy the original microid, this will be the background vector microid for scan vectors.
        microidsWithScan.push_back(microids[destVector]);

        // if this is a scan vector, add the extra vectors for the shift data. Add a SHD microInstr
        // to each one with the appropriate count.
        if (scanChainIndex < numScanChain && destScanOffsets[scanChainIndex].first == Offset + destVector)
        {
            microidsWithScan.back() = bgMicroId; // flag this as a background vector
            int shiftDepth = GlobalMinShiftCount * 3; // each of the pins in the shift order carries 3 vectors worth of data.
            int scanChainLength = destScanOffsets[scanChainIndex].second;
            int scanChainOffset = 0;
            int numScanVectors = scanChainLength / shiftDepth + ((scanChainLength % shiftDepth) ? 1 : 0);

            // The FX1 patgen has a bug that prevents SHD 1 vectors from working properly. Because of this,
            // if our scan chain length is going to cause us to end up with a vector with an SHD of 1.
            // Make the 2nd last vector SHD 1 smaller so that the last vector can be SHD 2.
            bool needShd1Fix = ((scanChainLength % shiftDepth) == 1);
            for (int j = 0; j < numScanVectors; j++)
            {
                int remainingScanChainCount = scanChainLength - scanChainOffset;
                int shdCount = (remainingScanChainCount > shiftDepth) ? shiftDepth : remainingScanChainCount;
                if (needShd1Fix && (j == (numScanVectors-2)))
                    shdCount--;
                XSmicro_instr_id microId; 
                microId.id.inst_id = XS_MICRO_ID_SHD;
                microId.id.repeat_count = shdCount;
                microId.id.is_const = 0;
                microidsWithScan.push_back(microId);
                // Track the scan chain and offset for each vector. This will be used later for a reverse lookup
                // for datalogging.
                int loadOffset = microidsWithScan.size() - 1;
                LoadOffsetToScanVectorInfoMap.insert(make_pair(loadOffset, ScanVectorInfo(scanChainIndex, scanChainOffset, cycleCount)));
                cycleCount += shdCount;
                scanChainOffset += shdCount;
            }
            // advance to the next scan vector
            scanChainIndex++;
        }
        // Not a scan vector, but has a repeat instruction. Bump the cycle count by the repeat count
        else if (microids[destVector].id.inst_id == XS_MICRO_ID_RPT)
            cycleCount += microids[destVector].id.repeat_count;
        // Not a scan vector, no repeat instruction. Bump the cycle count by 1.
        else
            cycleCount++;
    }
}

// This function returns info that is used to reverse engineer scan for datalogging purposes.
// We start with an address that is the loaded vector offset from the start of the pattern.
// Given this, we return:
// - The index of the scan chain to which the vector belongs
// - The offset into the scan chain at the start of that vector
// - The cycle count into pattern execution at the start of that vector
// With that information and the cycle count of the pattern cycle in which we are interested
// we can get the scan chain index and the offset into that scan chain that we are interested in.
// While the hardware logs the scan bit (the scan offset from the start of the vector), there is
// a bug which prevents the scan bit from being logged correctly. So we need to use the cycle
// count to get that info instead.
// Reference SPR100471: PATGEN: Scan Bit does not log correctly in the first scan vector.
bool XS_PatternLV::
GetScanBit(int physicalAddress, int& scanChain, int& scanOffset, int &scanStartCycle) const
{
    bool rval = false;
    int loadOffset = physicalAddress;// - GetPhysicalAddr(); // passed in address is already relative to pattern load address
    std::map<int, ScanVectorInfo >::const_iterator iter = LoadOffsetToScanVectorInfoMap.find(loadOffset);
    if (iter != LoadOffsetToScanVectorInfoMap.end())
    {
        scanChain = iter->second.m_scanChain;
        scanOffset = iter->second.m_scanOffset;
        scanStartCycle = iter->second.m_scanStartCycle;
        rval = true;
    }
    else
    {
        scanChain = -1;
        scanOffset = -1;
        scanStartCycle = -1;
    }
    return rval;
}


const int XS_DPMOS_SCAN_PIN = 0x20; // bit 5 signals a scan pin
const int XS_DPMOS32_SCAN_PIN = 0x4; // bit 3 signals a scan pin

//
// Load a single vector at 0 in which scan pins have the value 0xFF and non-scan pins have the value 0.
// This is a special flag to the patgen indicating which pins are scan.
void XS_PatternLV::
LoadInitialDpmosVec() const
{
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    std::map<int, vector<int16> > vec_data;
    UTL::PinML patternPins = src_patlv.GetPins();
    UTL::PinML scanPins = src_patlv.GetScanPins();
    utl_IPinML iPatternPins = UTL_GetInternalPinML(patternPins);
    // Disable NULL_PINS and pins not of this hwType
    iPatternPins.SetFilter(GetXSDigitalFilter());

    for (utl_IPinMLIter pinItr = iPatternPins.Begin(); !pinItr.End(); pinItr++)
    {
        int tchan = (*pinItr).GetInstance();
        evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(tchan);
        UTL::PinM pin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
        bool IsScanPin = (scanPins.Find(pin) != -1);

        if ((pin_attrs && pin_attrs->IsAttrFlagSet(evAttr_MD32CH))) 
        {
            XSMemoryWriteHelper writeHelper(tchan, GetPhysicalAddr(), FADPM, _DPASTR4, 8);
            writeHelper.Write (0, (IsScanPin) ? XS_DPMOS32_SCAN_PIN : 0);
        }
        else
        {
            XSMemoryWriteHelper writeHelper(tchan, GetPhysicalAddr(), FADPM, _DPASTR4, 4);
            writeHelper.Write (0, (IsScanPin) ? XS_DPMOS_SCAN_PIN: 0);
        }
    }
}

//
// Load the scan setup for this pattern. This needs to be done every time the burst is executed
void XS_PatternLV::
LoadScanSetup() const
{
    const ScanConfiguration &loadedScanConfiguration = XS_PatternLVManager::Instance()->GetLoadedScanConfiguration();
    //
    // if this patternlv has no scan or if the scan setup of this patternlv matches the already
    // loaded scan setup, then we are done.
    if (!HasScanConfiguration() || loadedScanConfiguration == SlotToScanShiftDataMap)
        return;

    // reset the scan enable 
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (PSCAN0C, 0, 0x80000000);
    evReg.Write (CBALL, 0, 0x2);

    //
    // Load the scan setup into the hardware.
    for (std::map<int, ScanShiftData>::const_iterator SlotToScanShiftDataMapIter = SlotToScanShiftDataMap.begin(); 
          SlotToScanShiftDataMapIter != SlotToScanShiftDataMap.end(); SlotToScanShiftDataMapIter++)
    {
        const ScanShiftData& scanShiftData = SlotToScanShiftDataMapIter->second;
        //
        // If this channel is not on a PECHS or PECHD board, skip it.
        evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(scanShiftData.testerChannel);
        if (pin_attrs == NULL || (pin_attrs->IsAttrFlagSet(evAttr_PECHD) != TRUE && pin_attrs->IsAttrFlagSet(evAttr_PECHS) != TRUE))
            continue;

        for (int patgen = 0; patgen < XSNumPatgen; patgen++)
        {
            int patgenChannel = scanShiftData.testerChannel + patgen*XSPinsPerPatgen;
            evReg.Write (PSCAN0C, patgenChannel, scanShiftData.pscan0c[patgen]);
            evReg.Write (PSCAN2C, patgenChannel, scanShiftData.pscan2c[patgen]);
            evReg.Write (PSCAND, patgenChannel, scanShiftData.pscandLower[patgen]);
            if (scanShiftData.pscandUpper[patgen] != 0)
                evReg.Write (PSCAND, patgenChannel+512, scanShiftData.pscandUpper[patgen]);
        }
    }
    XS_PatternLVManager::Instance()->SetLoadedScanConfiguration(GetScanConfiguration());
}

void XS_PatternLV::
LoadScanData(int pin_pgid) const
{
    if (!IsScanPatternType())
        return;

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    UTL::PinML scanPins = src_patlv.GetScanPins();
    //
    // if there are no scan pins or if a pin_pgid was specified and it is not a scan pin then return
    if (!scanPins.Valid() || (pin_pgid != -1 && scanPins.Find(UTL_GetPinMFromPgid(pin_pgid)) == -1))
        return;

    utl_IPinML iScanPins = UTL_GetInternalPinML(scanPins);
    // Disable NULL_PINS and pins not of this hwType
    iScanPins.SetFilter(GetXSDigitalFilter());

    // First load the magic initial vector
    if (pin_pgid == -1) // not an incremental load
        LoadInitialDpmosVec();

    // Loop over the scan chains
    std::vector<std::pair<int, int> > scanOffsets = src_patlv.GetScanVectorList();
    for (std::vector<std::pair<int, int> >::const_iterator scanOffsetsIter = scanOffsets.begin(); 
          scanOffsetsIter != scanOffsets.end(); scanOffsetsIter++)
    {
        int scanVectorOffset = scanOffsetsIter->first;

        int scanChainLength = scanOffsetsIter->second; 
        std::map<int, vector<int16> > vec_data;
        for (utl_IPinMLIter pinItr = iScanPins.Begin(); !pinItr.End(); pinItr++)
        {
            //
            // If a pin was passed in, load only that pin. If pin is -1, load them all
            if (pin_pgid != -1 && pinItr->GetPgid() != pin_pgid)
            continue;

            // the scan data will be spread across the pins in the scan shift order, 3 vectors of 2-bit data per pin,
            // then advance to the next pin in the scan shift order.
            std::vector<int> scanData = src_patlv.GetScanVectorData(scanVectorOffset, pinItr->GetPgid());
            std::vector<int> scanShiftOrder = GetScanShiftOrder(pinItr->GetBoardSlot(), pinItr->GetBoardChannel());
            int scanShiftOrderSize = scanShiftOrder.size();
            if (scanShiftOrderSize == 0)
                continue; // no scan setup for this channel, it's probably a shared scan pin

            uint8_t scanDataWord = 0;

            // iterate over the data in this scan chain.
            int indexWithinWord = 0;
            int scanShiftOrderIndex = 0;
            int shiftDepth = scanShiftOrderSize * 3;        // max SHD count per vector
            // The FX1 patgen has a bug that prevents SHD 1 vectors from working properly. Because of this,
            // if our scan chain length is going to cause us to end up with a vector with an SHD of 1.
            // Make the 2nd last vector SHD 1 smaller so that the last vector can be SHD 2.
            bool needShd1Fix = ((scanData.size() % shiftDepth) == 1);
            for (int scanDataIdx(0), scanDataSize(scanData.size()); scanDataIdx < scanDataSize; scanDataIdx++)
            {
                // accumulate vector data for 3 vectors of 2 bit data, shifting them into the right place
                scanDataWord |= (scanData[scanDataIdx] & 0x3) << (indexWithinWord++ * 2);
                // on the third vectors worth of data (or on the last vector of the chain)
                // add the word to our data structure and reset it.
                if ((indexWithinWord == 3) ||                             // word is full
                    (scanDataIdx == scanDataSize - 1) ||                  // last element of scan chain
                    (needShd1Fix && (scanDataIdx == (scanDataSize - 3)))) // 2nd last element of scan chain and fix needed
                {
                    int scanDataChannel = scanShiftOrder[scanShiftOrderIndex];
                    vec_data[scanDataChannel].push_back(scanDataWord);
                    scanDataWord = 0;    // reset word
                    indexWithinWord = 0; // reset our position within word
                    // advance to next pin of the scan shift order
                    scanShiftOrderIndex = (scanShiftOrderIndex + 1) % scanShiftOrderSize;
                }
            }
        }
        // Figure out where to load this. The LoadXRef will point to the background vector for this
        // scan vector, so start 1 after that.
        int destBeginAddr = -1, destEndAddr = -1;
        GetGenericDestAddress(scanVectorOffset, destBeginAddr, destEndAddr);
        int loadAddress = -1, loadEndAddress = -1;
        LoadXref.GetDestAddr(destBeginAddr, loadAddress, loadEndAddress);
        if (!vec_data.empty())
            LoadDpmScanData(vec_data, loadAddress + 1);
    }
}


//
// Build an Xref detailing where the parallel data and where the serial data get loaded for scan.
// These maps are from the dest addr (the expanded version of the patternLV) to the expanded for scan
// version of the patternLV.
void XS_PatternLV::
BuildScanLoadXref()
{
    if (IsScanPatternType())
    {
        LoadXref.clear();

        int destVectorOffset = 1;
        // Add an initial space at the start of the pattern for the special scan vector
        LoadXref.AddEntry(-1, -1, 0);
        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        std::vector<std::pair<int,int> > scanOffsets = src_patlv.GetScanVectorList();
        // Expand the scan vectors in the pattern to make room for scan data
        for (std::vector<std::pair<int,int> >::const_iterator scanOffsetsIter = scanOffsets.begin(); 
              scanOffsetsIter != scanOffsets.end(); scanOffsetsIter++)
        {
            int scanVector = -1, dummy = -1;
            GetGenericDestAddress(scanOffsetsIter->first, scanVector, dummy);
            int scanChainLength = scanOffsetsIter->second;
            int shiftDepth = GlobalMinShiftCount * 3; // each of the pins in the shift order carries 3 vectors worth of data.
            int numScanVectors = scanChainLength / shiftDepth + ((scanChainLength % shiftDepth) ? 1 : 0);
            destVectorOffset += numScanVectors;
            // Add an entry to make room for scan data after the background vector.
            LoadXref.AddEntry(scanVector, scanVector, scanVector+destVectorOffset);
        }
    }
}

bool XS_PatternLV::
HasCompatibleScanConfiguration(const XS_PatternLV *otherPatlv) const
{
    // if both patterns have scan configurations, they must be the same.
    if (otherPatlv && otherPatlv->HasScanConfiguration() && HasScanConfiguration())
        return (GetScanConfiguration() == otherPatlv->GetScanConfiguration());
    return true;
}

#endif //!defined(STAND_ALONE)



