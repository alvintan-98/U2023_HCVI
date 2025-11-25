//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_DpmPatternLoad.cpp
// Created: Oct 28, 2010
// Description:
#if !defined(STAND_ALONE)

#include "XS_TimesetLookup.h"
#include "tester_config.h"
#undef TPA
#include "XS_MicroInstObj.h"
using namespace std;

//
// Handy debug functions, but feel free to delete
#if 0
ostream & operator<<(ostream &out, map<int, vector<int16> >& vecData)
{
    for (map<int, vector<int16> >::const_iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
    {
        out << vecDataIter->first << " [" << vecDataIter->first << "]=";
        for (vector<int16>::const_iterator dataIter = vecDataIter->second.begin(); dataIter != vecDataIter->second.end(); dataIter++)
            out << hex << *dataIter << dec << ", ";
        out << endl;
    }
    out << endl;
    return out;
}

void DumpSequence()
{
    return;
    int seqAddr = evReg.Read (SQST, 0);
    seqAddr = 104;
    evReg.Write (CBALL, 0, TPA_AM_EXEC);
    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
    evReg.Write (DPASTR, 0, seqAddr);					// Write the DPASTR, which can be modulo 4
    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
    cout << " Sequence entry " << seqAddr << hex;
    cout << " SQS0=" << evReg.Read (SQSO, 0);
    cout << " SQSA=" << evReg.Read (SQSA, 0);
    cout << " SQCN=" << evReg.Read (SQCN, 0);
    cout << dec << endl;
    evReg.Write (CBALL, 0, TPA_AM_EXEC | TPA_A_EXEC);

}


void ClearDpmData (const XS_PatternLV *patlv)
{
    return;
    vector<int> pins = patlv->GetPinPgidList();
    int startAddress = patlv->GetPhysicalAddr();
    int size = patlv->GetPatternSize();
    int m_vectorsPerWord = 4;

    for (int address = startAddress; address < startAddress+size; address++)
    {
        int modAddress = address - address % m_vectorsPerWord;
        int byte_offset = (m_vectorsPerWord - 1) - (address % m_vectorsPerWord); // the vectors in the DPM word are backwards        
        for (vector<int>::iterator pinIter = pins.begin(); pinIter != pins.end(); pinIter++)
        {
            utl_PinSRec pinSRec = UTL_GetPinRecFromPgid(*pinIter, UTL::SITE(1));
            int m_tchan = pinSRec.GetInstance();
            evReg.Write(_DPASTR4, m_tchan, modAddress);
            evReg.Write(FADPM, m_tchan, 0);
        }
    }
}

void DumpDpmData (const XS_PatternLV *patlv)
{
    cout << patlv->GetName() << endl;
    cout << "Physical address=" << patlv->GetPhysicalAddr() << endl;
    DumpSequence();
    vector<int> pins = patlv->GetPinPgidList();
    int startAddress = patlv->GetPhysicalAddr();
    int size = patlv->GetPatternSize();
    fprintf (stdout, "        ");
    for (vector<int>::iterator pinIter = pins.begin(); pinIter != pins.end(); pinIter++)
        fprintf (stdout, "%02d ", *pinIter);
    fprintf (stdout, "\n");
    int first_tchan = -1;
    bool first_channelMode_32 = false;

    map<int, vector<int> > vecData;
    vector<int> pltsaData;
    for (vector<int>::iterator pinIter = pins.begin(); pinIter != pins.end(); pinIter++)
    {
        utl_PinSRec pinSRec = UTL_GetPinRecFromPgid(*pinIter, UTL::SITE(1));
        int tchan = pinSRec.GetInstance();
        evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(tchan);
        bool channelMode_32 = (pin_attrs && pin_attrs->IsAttrFlagSet(evAttr_MD32CH));
        if (first_tchan == -1)
        {
            first_tchan = tchan;
            first_channelMode_32 = channelMode_32;
        }
        XSMemoryReadHelper readHelper(tchan, patlv->GetPhysicalAddr(), FADPM, _DPASTR4, channelMode_32 ? 8 : 4);
        for (int address = 0; address < size; address++)
            vecData[tchan].push_back(readHelper.Read(address));
    }
    // get pltsa data
    XSMemoryReadHelper readHelper(first_tchan, patlv->GetPhysicalAddr(), TSDLTSA, DPASTR, first_channelMode_32 ? 8 : 4);
    for (int address = 0; address < size; address++)
        pltsaData.push_back (readHelper.Read(address));

    for (int address = 0; address < size; address++)
    {
        fprintf (stdout, "%04d:   ", address);
        for (map<int, vector<int> >::iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
            fprintf (stdout, "%02x ", vecDataIter->second[address]);
        fprintf (stdout, "    %5d", pltsaData[address]);
        fprintf (stdout, "\n");
    }
}

#endif

//----------------------------------------------------------------------------
// Load the passed in data into the DPM memory.
// 
// vecData - is a map from the pgid to a vector of data to be loaded for that pgid.
// offset - is an offset from the physical addres for loaded, it is used for keep-alive padding.
// vectorOffset - is the starting vector of the data in the array. It will be incremented as we load
// multiple blocks
// useLoadXRef - runs the vector offset through the loadXRef lookup. This is important for scan patterns
// because we need to insert some extra vectors for the scan data, and the lookup tells us where the 
// vector is actually supposed to be loaded.
//----------------------------------------------------------------------------
void  XS_PatternLV::
LoadDpm(map<int, vector<int16> >& vecData, int offset, int vectorOffset, bool useLoadXRef) const
{
    for (map<int, vector<int16> >::const_iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
    {
        int pin_pgid = vecDataIter->first;
        const vector<int16>& pinData = vecDataIter->second;

        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        bool show_load = src_patlv.GetName() == "DpmX1Simple" ? true : false;

        XS_TimeSetLookup *timeset_lookup = GetTimeSetLookup();
        if ((timeset_lookup == NULL) || (timeset_lookup -> IsValid(pin_pgid) == false))
            continue;

        const vector<int> &LtoCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
        int numCells = LtoCellids.size();
        //
        // pec modes are 16 channel mode and 32 channel mode. There might be both within one
        // site, and they will have different ltsa assignments, we we need to load them one 
        // at a time.
        for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
            const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
            if (lookup_data.LU.empty())
                continue;

            int num_lts = lookup_data.LU.size();
            unsigned32 sites_used = 0xffffffff;
            //
            // Loop over sites
            for (std::set<int>::const_iterator s1 = lookup_data.Sites.begin(); s1 != lookup_data.Sites.end(); ++s1)
            {
                int site = *s1; 
                utl_PinSRec pinSRec = UTL_GetPinRecFromPgid(pin_pgid, UTL::SITE(site));
                int vectorsPerWord = (imode == EV_PIN_PEC_MODE_FX2_8CH) ? 8 : 4;
                XSMemoryWriteHelper writeHelper(pinSRec.GetInstance(), GetPhysicalAddr(), FADPM, _DPASTR4, vectorsPerWord);

                int numVec = pinData.size();
                // convert to pin data (cellid) to LTSA and write to the hardware
                for (int vectorIdx = 0; vectorIdx < numVec; vectorIdx++)  
                {
                    // normally we use the loadxref, which handles mapping vectors for scan patterns
                    // into their proper load locations. We don't use it for the extra copies of
                    // KAP patterns.
                    int loadAddress = -1, loadEndAddress = -1;
                    if (useLoadXRef)
                        LoadXref.GetDestAddr(vectorIdx + vectorOffset, loadAddress, loadEndAddress);
                    else
                        loadAddress = vectorIdx + vectorOffset;
                    //
                    // convert lcellid->cellid->ltsa and write it out
                    int lcellid = pinData[vectorIdx];
                    int cellid = (lcellid >= 0 && lcellid < numCells) ? LtoCellids[lcellid] : 0;
                    int ltsa_addr = (cellid >= 0 && cellid < num_lts) ? lookup_data.LU[cellid] : 0;
                    writeHelper.Write(loadAddress + offset, ltsa_addr);
                }
                writeHelper.FlushBuffer();
            }
        }
    }
}

//----------------------------------------------------------------------------
// Given an address range and a tester channel scan shift chain, reform the original
// scan chain by reading the tester memory. This is used for unit testing.
std::vector<int> XS_PatternLV::
ReadDpmScanData(int startAddr, int endAddr, vector<int> testerChannelShift)
{
    std::vector<int>rval;
    int cnt=0;
    if (testerChannelShift.empty())
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ReadDpmScanData: testerChannelShift param is empty.");
    int first_tchan = (!testerChannelShift.empty()) ? testerChannelShift.front() : 0;
    evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(first_tchan);
    bool channelMode_32 = (pin_attrs && pin_attrs->IsAttrFlagSet(evAttr_MD32CH));
    int vectorsPerRegister = channelMode_32 ? 8 : 4;
    std::map<int, int> dpmAddrToDPAIMMap;
    std::map<int, vector<int> > dpmAddrToScanDataMap;

    // iterate over the tester channels, and get their vector data
    int tcShiftSize = testerChannelShift.size();
    for (int tcShiftIndex = 0; tcShiftIndex < tcShiftSize; tcShiftIndex++)
    {
        XSMemoryReadHelper readHelper(testerChannelShift[tcShiftIndex], GetPhysicalAddr(), FADPM, DPASTR, vectorsPerRegister);
        // iterate over all vectors
        for (int dpmAddr = startAddr; dpmAddr <= endAddr; dpmAddr++) 
            dpmAddrToScanDataMap[dpmAddr].push_back(readHelper.Read(dpmAddr));
    }
    // if we're in 32-channel mode, the last loop only got us the lower 3 bits of vector data from each pin.
    // the upper 3 bits is in the upper 512 channels.
    if (channelMode_32)
    {
        for (int tcShiftIndex = 0; tcShiftIndex < tcShiftSize; tcShiftIndex++)
        {
            XSMemoryReadHelper readHelper(testerChannelShift[tcShiftIndex]+512, GetPhysicalAddr(), FADPM, DPASTR, vectorsPerRegister);
            // iterate over all vectors
            for (int dpmAddr = startAddr; dpmAddr <= endAddr; dpmAddr++) 
                dpmAddrToScanDataMap[dpmAddr][tcShiftIndex] |= (readHelper.Read(dpmAddr) << 3);
        }
    }
    // Read the DPAIM0 and DPAIM1 registers for each vector to get the SHD count
    { // DPAIM0 holds the lower 6 bits of the shd count
        XSMemoryReadHelper readHelper(first_tchan, GetPhysicalAddr(), DPAIM0, DPASTR, 4);
        for (int dpmAddr = startAddr; dpmAddr <= endAddr; dpmAddr++)
            dpmAddrToDPAIMMap[dpmAddr] = readHelper.Read(dpmAddr) & 0x3f;
    }
    { // DPAIM1 holds the upper 5 bits of the shd count
        XSMemoryReadHelper readHelper(first_tchan, GetPhysicalAddr(), DPAIM1, DPASTR, 4);
        for (int dpmAddr = startAddr; dpmAddr <= endAddr; dpmAddr++)
            dpmAddrToDPAIMMap[dpmAddr] |= (readHelper.Read(dpmAddr) & 0x1f) << 6;
    }
    // loop to the shd count within each vector and populate the scan data from the pin vector data
    for (int dpmAddr = startAddr; dpmAddr <= endAddr; dpmAddr++) 
    {
        int shdCount = XS_DpmMicroInstObj::GetActualRepeat(dpmAddrToDPAIMMap[dpmAddr]);
        for (int cycle = 0; cycle < shdCount; cycle++)
        {   // 2 bits per cycle, 3 cycles per vector per channel
            rval.push_back((dpmAddrToScanDataMap[dpmAddr][cycle/3] >> (2*(cycle%3))) & 0x3);
        }
    }
    return rval;
}
//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
//
// Load DPM with no lookups and the input structure is a map from tester channel to vector data
// rather than pgid to vector data.
void  XS_PatternLV::
LoadDpmScanData(map<int, vector<int16> >& vecData, int offset) const
{
    for (map<int, vector<int16> >::const_iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
    {
        int testerChannel = vecDataIter->first;
        const vector<int16>& pinData = vecDataIter->second;
        evTestChAttr *pin_attrs = ev_conf.GetTesterChannelAttr(testerChannel);
        if (!(pin_attrs && pin_attrs->IsAttrFlagSet(evAttr_MD32CH)))
        {
            // 16-channel mode, just write the data into the ram
            XSMemoryWriteHelper writeHelper(testerChannel, GetPhysicalAddr(), FADPM, _DPASTR4, 4);

            int numVec = pinData.size();
            for (int vectorIdx = 0; vectorIdx < numVec; vectorIdx++)  {
                writeHelper.Write(vectorIdx + offset, pinData[vectorIdx]);
            }

            writeHelper.FlushBuffer();
        }
        else
        {
            // if we are in 32-channel mode we need to loop twice with the lower 3 bits to the lower
            // channel and the upper 3 bits to the upper channel
            XSMemoryWriteHelper writeHelperLower(testerChannel, GetPhysicalAddr(), FADPM, _DPASTR4, 8);
            int numVec = pinData.size();
            for (int vectorIdx = 0; vectorIdx < numVec; vectorIdx++) {
                writeHelperLower.Write(vectorIdx + offset, pinData[vectorIdx] & 0x7);
            }
            writeHelperLower.FlushBuffer();

            XSMemoryWriteHelper writeHelperUpper(testerChannel + 512, GetPhysicalAddr(), FADPM, _DPASTR4, 8);
            for (int vectorIdx = 0; vectorIdx < numVec; vectorIdx++) {
                writeHelperUpper.Write(vectorIdx + offset, ((pinData[vectorIdx] >> 3) & 0x7));
            }
            writeHelperUpper.FlushBuffer();
        }
    }
}

#endif
