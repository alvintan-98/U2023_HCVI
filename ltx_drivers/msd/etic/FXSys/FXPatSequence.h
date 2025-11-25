#ifndef PATTERNSEQUENCE_H
#define PATTERNSEQUENCE_H

#include <Pattern.h>
#include "FXConst.h"
#include <vector>
using std::vector;

class FXPatSeqEntry;
class PatSeqEntryPatchData;

class PatternSequence {
public:
    PatternSequence(const Pattern& p);


    unsigned int StartAddr();
    void SetStartAddr(unsigned int addr);

	// returns actual start label
    const char* SetPatternStartLabel(const char* name);

                        
    void WritePatternStartData();
    void Write();

    ~PatternSequence();

protected:    
    vector<void*> m_sequence;
    vector<void*> m_patches;
    unsigned int m_startAddr;
    unsigned int m_patternStartEntryOffset;
    const Pattern* m_pattern;

    static const unsigned int DPM_VECTORS_PER_SEQUENCE_ENTRY;

    bool StartAddrValid();
    void AddEntry(FXPatSeqEntry* e);
    int EntryCount();
    int PatchCount();
    FXPatSeqEntry* GetEntry(int index);
    void SetEntry(int index, FXPatSeqEntry* pse);

    PatSeqEntryPatchData* GetPatch(int index);

    void Clear();
	void SetEndBit();

    void RestoreSequence();
    void ApplyPatch(int index, FXPatSeqEntry* newEntry);
};


// inline definitions

inline unsigned int PatternSequence::StartAddr()
{
    return m_startAddr;
}

inline void PatternSequence::SetStartAddr(unsigned int addr)
{
    m_startAddr = addr;
}

inline bool PatternSequence::StartAddrValid()
{
    if (INVALID_ADDR == m_startAddr) 
        return false;
    else
        return true;
}

/*
              Title: Sequence Table Data                 Register: SQDAT
              Board: GLOBX           Base Address: E080C000      

Data fields:
+-----------------------------------------------------------------------------------------------+
|                                             SQDAT                                             |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                 W  SQDAT        ?    Sequence Table Data

              Notes:

                Each write to SQDAT, writes the sequence table in the following order, 
                SQSA-SQSO-SQCN. DPASTR points to the starting address of the sequence table.
                Actual write to the DPM memory happens only after every third write to
                SQDAT, ie. internally 96 bits of sequence table data are cached, before being
                written to the DPM memory.
*************************************************************************************************                 

              Title: Sequence Table Entry A
              Board: GLOBX           Base Address: E0274000      Register: SQSA
Data fields:
+--+--+-----+-----------------------------------------------------------------------------------+
|ND|IG|/////|                                      DPM_STR                                      |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  ND           -    End of Pattern Bit.
                RW  IGF          -    Ignore Fail Bit.
                RW  DPM_STR      -    DPM Start Address.

              Notes:
                The ND (end) bit indicates that this is the last pattern 
                in the sequence table to be executed. DPM_STR is the DPM start 
                address for DPM only, iLDA and KAL entries. For CPM patterns 
                this field is the start location for the NEXT DPM only or KAL 
                pattern. The IGF bit if set, ignores fails for that pattern.
*************************************************************************************************
              Title: Sequence Table Entry O
              Board: GLOBX           Base Address: E027C000      Register: SQSO
Data fields:
+--------+--+-----------------------------------------------------------------------------------+
|   PT   |//|                                     STOP_ADDR                                     |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
| 0  0  0 - CPM   Pattern
| 0  0  1 - CPMK  Pattern
| 0  1  0 - DPM   Pattern
| 0  1  1 - KAL   Pattern
| 1  0  0 - iLDA  Pattern
| 1  0  1 - DPMOS Pattern
| 1  0  1 - SPARE
| 1  1  0 - SPARE
| 1  1  1 - SPARE

                I/O Field      Reset  Description
                RW  PT           -    Pattern Type.
                RW  STOP_ADDR    -    DPM / KAL Stop Address.
              Notes:
                PT specifies the Pattern Type as shown above. STOP_ADDR is the 
                DPM stop address for for DPM only and KAL patterns. For CPM 
                patterns this field is the stop location for the NEXT DPM only 
                or KAL pattern. For iLDA entries this field is unused.
                 
                PT    STOP_ADDR
                ----  ----------------------------------------------
                CPM   DPM stop address for the next DPM only pattern
                CPMK  DPM stop address for the following KAL pattern
                DPM   DPM stop address for the DPM only pattern
                KAL   DPM stop address for the KAL pattern
                DPMOS DPM stop address for the DPMO scan pattern
                ILDA  Not Used
*************************************************************************************************
              Title: Sequence Table Entry Control.          Rev Date: 10-03-2000
              Board: GLOBX           Base Address: E0284000      Register: SQCN

CPM Pattern:
+-----------------------------------------------+-----------------------------------------------+
|                    CP_STP                     |                    CP_STR                     |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  CP_STP       -    CPM Stop Address.
                RW  CP_STR       -    CPM Start Address.

KAL Pattern:
+-----------------------------------------------------------------------------------------------+
|                                            KAL_STP                                            |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  KAL_STP      -    KAL Stop Count.

DPM Pattern:
+-----------------------------------------------------------------------------------------------+
|                                            DP_STPC                                            |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  DP_STPC      -    DPM Stop Count.

iLDA Pattern:
+-----------------------------------------------------------------------------------------------+
|                                           NOT_USED                                            |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  NOT_USED     -    Field not used in ILDA.
              Notes:
                For CPM patterns this register specifies the CPM start and 
                stop address (CP_STR & CP_STP respectively). For DPM and KAL 
                patterns it specifies the number of counts in the pattern 
                (one execution of the loop for KAL patterns).  
***************************************************************************************************              
              Board: GLOBX           Base Address: E026C000      Register: SQST

Data fields:
+-----------+-----------------------------------------------------------------------------------+
|///////////|                                   SEQ_START_ADD                                   |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
                
                I/O Field      Reset  Description
                RW  SEQ_START_   -    PATI Sequence Start Location.

              Notes:
                This register provides the Address in DPM memory for the beginning of 
                the Pattern Thread sequence. It is not the location of the first DPM or 
                CPM pattern, rather it is the location, in DPM, of the Sequence Table 
                entry that specifies the first pattern in the thread.   

............................................................................................              
              Title: Sequence Table Stop Address.           Register: SQSTOP

Data fields:
+-----------+-----------------------------------------------------------------------------------+
|///////////|                                    STOPADDRESS                                    |
+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

                I/O Field      Reset  Description
                RW  STOPADDRES   ?    Sequence stop address in DPM memory 

              Notes:
                The register is cleared by PURST and SCLR. 
*/


#endif // PATTERNSEQUENCE_H
