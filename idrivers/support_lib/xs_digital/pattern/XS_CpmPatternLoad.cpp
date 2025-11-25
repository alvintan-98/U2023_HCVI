//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_CpmPatternLoad.cpp
// Created: Oct 28, 2010
// Description:
//

#if !defined(STAND_ALONE)

#include "XS_TimesetLookup.h"
#include "pattern_load.h"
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


void ClearCpmData (const XS_PatternLV *patlv)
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
            evReg.Write(FACPMA, m_tchan, modAddress);
            evReg.Write(FACPM, m_tchan, 0);
        }
    }
}

void DumpCpmData (const XS_PatternLV *patlv)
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
        XSMemoryReadHelper readHelper(tchan, patlv->GetPhysicalAddr(), FACPM, FACPMA, 4);
        for (int address = 0; address < size; address++)
            vecData[tchan].push_back(readHelper.Read(address));
    }
    // get pltsa data
//    XSMemoryReadHelper readHelper(first_tchan, patlv->GetPhysicalAddr(), TSDLTSA, DPASTR, 4);
//    for (int address = 0; address < size; address++)
//        pltsaData.push_back (readHelper.Read(address));

    for (int address = 0; address < size; address++)
    {
        fprintf (stdout, "%04d:   ", address);
        for (map<int, vector<int> >::iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
            fprintf (stdout, "%02x ", vecDataIter->second[address]);
//        fprintf (stdout, "    %5d", pltsaData[address]);
        fprintf (stdout, "\n");
    }
}

#endif

//----------------------------------------------------------------------------
// Load the passed in data into the CPM memory.
// 
// vecData - is a map from the pgid to a vector of data to be loaded for that pgid.
// offset - is an offset from the physical addres for loaded, it is used for keep-alive padding.
// vectorOffset - is the starting vector of the data in the array. It will be incremented as we load
// multiple blocks
//----------------------------------------------------------------------------
void  XS_PatternLV::
LoadCpm(map<int, vector<int16> >& vecData, int offset, int vectorOffset, const UTLSrcPatVarSupport &src_patlv) const
{
    for (map<int, vector<int16> >::const_iterator vecDataIter = vecData.begin(); vecDataIter != vecData.end(); vecDataIter++)
    {
        int pin_pgid = vecDataIter->first;
        const vector<int16>& pinData = vecDataIter->second;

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
                int vectorsPerWord = 4;
                XSMemoryWriteHelper writeHelper(pinSRec.GetInstance(), GetPhysicalAddr(), FACPM, FACPMA, vectorsPerWord);

                int numVec = pinData.size();
                // convert to pin data (cellid) to LTSA and write to the hardware
                for (int vectorIdx = 0; vectorIdx < numVec; vectorIdx++)  
                {
                    int loadAddress = -1, loadEndAddress = -1;
                    loadAddress = vectorIdx + vectorOffset;
                    //
                    // convert lcellid->cellid->ltsa and write it out
                    int lcellid = pinData[vectorIdx];
                    int ltsa_addr = 0;
                    if (lcellid == EVP_GenericSelectDPM)
                        ltsa_addr = 0x40;
                    else
                    {
                        int cellid = (lcellid >= 0 && lcellid < numCells) ? LtoCellids[lcellid] : 0;
                        ltsa_addr = (cellid >= 0 && cellid < num_lts) ? lookup_data.LU[cellid] : 0;
                    }
                    writeHelper.Write(loadAddress + offset, ltsa_addr);
                }
                writeHelper.FlushBuffer();
            }
        }
    }
    if (!vecData.empty())
        GpidObject::CacheOidForPostProcess(GetPhysicalAddr()+offset+vectorOffset, vecData.begin()->second.size(), 
                                            GetPID(), GetDigitalSlice());
}

#endif




