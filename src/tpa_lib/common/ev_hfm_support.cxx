/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	wrsysmemory.cxx

	Created: 1/21/03 -- Support for HFM Pattern Loading. Used by both 
                            tpa and Ev_exec..

	History:


***************************************************************************/


#include <pattern_load.h>

#if defined (ENVISION_TC)
#endif

/***************************** HFM FUNCTIONS and ARRAYS ************************************/
// The following arrays are used in the4 HFM pattern load etics and in the HW decomp etic.
// The size constants are in tester_config.h
#if defined (TPA)
unsigned8 EVP_CacheLookupTable[PINS_PER_TPA][EVP_MAX_LOOKUP_TABLE_SIZE]; 	
unsigned32 EVP_PinPairBuff[EVP_PIN_BUFF_SIZE];			
unsigned32 EVP_SourceSyncModeBuff[EVP_SOURCE_SYNC_BUFF_SIZE];	
unsigned32 EVP_XORModeBuff[EVP_XOR_BUFF_SIZE];	
unsigned32 EVP_SourceSyncCache[EVP_SOURCE_SYNC_MAX_PAIRS][EVP_MAX_PAT_LOAD_SIZE];  // only caching at most 1/2 the pins
unsigned32 EVP_PatSelectCache[EVP_SOURCE_SYNC_MAX_PAIRS][EVP_MAX_PAT_LOAD_SIZE];  // only caching at most 1/2 the pins
unsigned32 EVP_SourceSyncChanUsed[EVP_SOURCE_SYNC_BUFF_SIZE];

#endif

// Below is the static table generated for Reverse XOR of 2 4bit words.
// The even bits are bits4-7.  The odd bits are bits0-3.

unsigned8 EVP_REVXORLU[] = { 0x00, 0x21, 0x42, 0x63, 0x84, 0xA5, 0xC6, 0xE7, 0x08, 0x29, 0x4A, 0x6B, 0x8C, 0xAD, 0xCE, 0xEF, 
		0x11, 0x30, 0x53, 0x72, 0x95, 0xB4, 0xD7, 0xF6, 0x19, 0x38, 0x5B, 0x7A, 0x9D, 0xBC, 0xDF, 0xFE, 
		0x22, 0x03, 0x60, 0x41, 0xA6, 0x87, 0xE4, 0xC5, 0x2A, 0x0B, 0x68, 0x49, 0xAE, 0x8F, 0xEC, 0xCD, 
		0x33, 0x12, 0x71, 0x50, 0xB7, 0x96, 0xF5, 0xD4, 0x3B, 0x1A, 0x79, 0x58, 0xBF, 0x9E, 0xFD, 0xDC, 
		0x44, 0x65, 0x06, 0x27, 0xC0, 0xE1, 0x82, 0xA3, 0x4C, 0x6D, 0x0E, 0x2F, 0xC8, 0xE9, 0x8A, 0xAB, 
		0x55, 0x74, 0x17, 0x36, 0xD1, 0xF0, 0x93, 0xB2, 0x5D, 0x7C, 0x1F, 0x3E, 0xD9, 0xF8, 0x9B, 0xBA, 
		0x66, 0x47, 0x24, 0x05, 0xE2, 0xC3, 0xA0, 0x81, 0x6E, 0x4F, 0x2C, 0x0D, 0xEA, 0xCB, 0xA8, 0x89, 
		0x77, 0x56, 0x35, 0x14, 0xF3, 0xD2, 0xB1, 0x90, 0x7F, 0x5E, 0x3D, 0x1C, 0xFB, 0xDA, 0xB9, 0x98, 
		0x88, 0xA9, 0xCA, 0xEB, 0x0C, 0x2D, 0x4E, 0x6F, 0x80, 0xA1, 0xC2, 0xE3, 0x04, 0x25, 0x46, 0x67, 
		0x99, 0xB8, 0xDB, 0xFA, 0x1D, 0x3C, 0x5F, 0x7E, 0x91, 0xB0, 0xD3, 0xF2, 0x15, 0x34, 0x57, 0x76, 
		0xAA, 0x8B, 0xE8, 0xC9, 0x2E, 0x0F, 0x6C, 0x4D, 0xA2, 0x83, 0xE0, 0xC1, 0x26, 0x07, 0x64, 0x45, 
		0xBB, 0x9A, 0xF9, 0xD8, 0x3F, 0x1E, 0x7D, 0x5C, 0xB3, 0x92, 0xF1, 0xD0, 0x37, 0x16, 0x75, 0x54, 
		0xCC, 0xED, 0x8E, 0xAF, 0x48, 0x69, 0x0A, 0x2B, 0xC4, 0xE5, 0x86, 0xA7, 0x40, 0x61, 0x02, 0x23, 
		0xDD, 0xFC, 0x9F, 0xBE, 0x59, 0x78, 0x1B, 0x3A, 0xD5, 0xF4, 0x97, 0xB6, 0x51, 0x70, 0x13, 0x32, 
		0xEE, 0xCF, 0xAC, 0x8D, 0x6A, 0x4B, 0x28, 0x09, 0xE6, 0xC7, 0xA4, 0x85, 0x62, 0x43, 0x20, 0x01, 
		0xFF, 0xDE, 0xBD, 0x9C, 0x7B, 0x5A, 0x39, 0x18, 0xF7, 0xD6, 0xB5, 0x94, 0x73, 0x52, 0x31, 0x10, };



// Below is the static table generated for XOR of 2 4bit words.  
// The even bits are bits4-7.  The odd bits are bits0-3.

unsigned8 EVP_XORLU[] = { 0x00, 0xEF, 0xCE, 0x21, 0x8C, 0x63, 0x42, 0xAD, 0x08, 0xE7, 0xC6, 0x29, 0x84, 0x6B, 0x4A, 0xA5, 
		0xFF, 0x10, 0x31, 0xDE, 0x73, 0x9C, 0xBD, 0x52, 0xF7, 0x18, 0x39, 0xD6, 0x7B, 0x94, 0xB5, 0x5A, 
		0xEE, 0x01, 0x20, 0xCF, 0x62, 0x8D, 0xAC, 0x43, 0xE6, 0x09, 0x28, 0xC7, 0x6A, 0x85, 0xA4, 0x4B, 
		0x11, 0xFE, 0xDF, 0x30, 0x9D, 0x72, 0x53, 0xBC, 0x19, 0xF6, 0xD7, 0x38, 0x95, 0x7A, 0x5B, 0xB4, 
		0xCC, 0x23, 0x02, 0xED, 0x40, 0xAF, 0x8E, 0x61, 0xC4, 0x2B, 0x0A, 0xE5, 0x48, 0xA7, 0x86, 0x69, 
		0x33, 0xDC, 0xFD, 0x12, 0xBF, 0x50, 0x71, 0x9E, 0x3B, 0xD4, 0xF5, 0x1A, 0xB7, 0x58, 0x79, 0x96, 
		0x22, 0xCD, 0xEC, 0x03, 0xAE, 0x41, 0x60, 0x8F, 0x2A, 0xC5, 0xE4, 0x0B, 0xA6, 0x49, 0x68, 0x87, 
		0xDD, 0x32, 0x13, 0xFC, 0x51, 0xBE, 0x9F, 0x70, 0xD5, 0x3A, 0x1B, 0xF4, 0x59, 0xB6, 0x97, 0x78, 
		0x88, 0x67, 0x46, 0xA9, 0x04, 0xEB, 0xCA, 0x25, 0x80, 0x6F, 0x4E, 0xA1, 0x0C, 0xE3, 0xC2, 0x2D, 
		0x77, 0x98, 0xB9, 0x56, 0xFB, 0x14, 0x35, 0xDA, 0x7F, 0x90, 0xB1, 0x5E, 0xF3, 0x1C, 0x3D, 0xD2, 
		0x66, 0x89, 0xA8, 0x47, 0xEA, 0x05, 0x24, 0xCB, 0x6E, 0x81, 0xA0, 0x4F, 0xE2, 0x0D, 0x2C, 0xC3, 
		0x99, 0x76, 0x57, 0xB8, 0x15, 0xFA, 0xDB, 0x34, 0x91, 0x7E, 0x5F, 0xB0, 0x1D, 0xF2, 0xD3, 0x3C, 
		0x44, 0xAB, 0x8A, 0x65, 0xC8, 0x27, 0x06, 0xE9, 0x4C, 0xA3, 0x82, 0x6D, 0xC0, 0x2F, 0x0E, 0xE1, 
		0xBB, 0x54, 0x75, 0x9A, 0x37, 0xD8, 0xF9, 0x16, 0xB3, 0x5C, 0x7D, 0x92, 0x3F, 0xD0, 0xF1, 0x1E, 
		0xAA, 0x45, 0x64, 0x8B, 0x26, 0xC9, 0xE8, 0x07, 0xA2, 0x4D, 0x6C, 0x83, 0x2E, 0xC1, 0xE0, 0x0F, 
		0x55, 0xBA, 0x9B, 0x74, 0xD9, 0x36, 0x17, 0xF8, 0x5D, 0xB2, 0x93, 0x7C, 0xD1, 0x3E, 0x1F, 0xF0 };





#if defined (ENVISION_TC)


#elif defined (TPA)


//************************************************************************************************
// QMMLookupManagement Class
// This class manages the cache of QMM Lookup tables for HF modes.
// The definition of the class is in pattern_load.h.
//*************************************************************************************************

QMMLookupManagement::
QMMLookupManagement () 
{
    memset (LUTableAliasEvenChan, 0, sizeof (LUTableAliasEvenChan));
    memset (LUTableAliasOddChan, 0, sizeof (LUTableAliasOddChan)); 
    memset (LUTablePtrEvenChan, 0, sizeof (LUTablePtrEvenChan)); 
    memset (LUTablePtrOddChan, 0, sizeof (LUTablePtrOddChan)); 
    NumLUTablesEvenChan = 0;
    NumLUTablesOddChan = 0;
    LastUsedEvenTable = 0;
    LastUsedOddTable = 0;
}

QMMLookupManagement::
~QMMLookupManagement () 
{
    for (int ii = 0; ii < NumLUTablesEvenChan; ii++) {
	if (LUTablePtrEvenChan[ii] != NULL) {
	    delete [] LUTablePtrEvenChan[ii];
	    LUTablePtrEvenChan[ii] = NULL;
	}
    }
    LastUsedEvenTable = NumLUTablesEvenChan = 0;
    for (int jj = 0; jj < NumLUTablesOddChan; jj++) {
	if (LUTablePtrOddChan[jj] != NULL) {
	    delete [] LUTablePtrOddChan[jj];
	    LUTablePtrOddChan[jj] = NULL;
	}
    }
    LastUsedOddTable = NumLUTablesOddChan = 0;
}



//***************************************************************************************************
// This function prints out the LastUsedTable number so we can tell how tables were used.
//***************************************************************************************************
void QMMLookupManagement::
DebugDump ()
{
    fprintf(stdout, "QMMLookupManagement:\n");
    fprintf(stdout, "\tLastUsedEvenTable=%d\n", LastUsedEvenTable);
    fprintf(stdout, "\tLastUsedOddTable=%d\n", LastUsedOddTable);
    fprintf(stdout, "\tNumLUTablesEvenChan=%d\n", NumLUTablesEvenChan);
    fprintf(stdout, "\tNumLUTablesOddChan=%d\n", NumLUTablesOddChan);
}



//************************************************************************************************
// QMM8BitLookupManagement Class
// This class manages the cache of QMM 8Bit Lookup tables for HF modes.
// The definition of the class is in pattern_load.h.
//*************************************************************************************************

QMM8BitLookupManagement::
QMM8BitLookupManagement ()
{
    memset (LUAliasTable, 0, sizeof (LUAliasTable)); 
    memset (LUPtrTable, 0, sizeof (LUPtrTable)); 
    NumLUTables = 0;
    LastUsedTable = 0;
}


QMM8BitLookupManagement::
~QMM8BitLookupManagement ()
{
    for (int ii = 0; ii < NumLUTables; ii++) {
	if (LUPtrTable[ii] != NULL) {
	    delete [] LUPtrTable[ii];
	    LUPtrTable[ii] = NULL;
	}
    }
    LastUsedTable = NumLUTables = 0;
}



//***************************************************************************************************
// This function prints out the LastUsedTable number so we can tell how tables were used.
//***************************************************************************************************
void QMM8BitLookupManagement::
DebugDump ()
{
    fprintf(stdout, "QMM8BitLookupManagement:\n");
    fprintf(stdout, "\tLastUsedTable=%d\n", LastUsedTable);
    fprintf(stdout, "\tNumLUTables=%d\n", NumLUTables);
}



//************************************************************************************************
// TMMLookupManagement Class
// This class manages the cache of QMM Lookup tables for HF modes.
// The definition of the class is in pattern_load.h.
//*************************************************************************************************

TMMLookupManagement::
TMMLookupManagement ()
{
    memset (LUAliasTable, 0, sizeof (LUAliasTable)); 
    memset (LUPtrTable, 0, sizeof (LUPtrTable)); 
    NumLUTables = 0;
    LastUsedTable = 0;
}


TMMLookupManagement::
~TMMLookupManagement ()
{
    for (int ii = 0; ii < NumLUTables; ii++) {
	if (LUPtrTable[ii] != NULL) {
	    delete [] LUPtrTable[ii];
	    LUPtrTable[ii] = NULL;
	}
    }
    LastUsedTable = NumLUTables = 0;
}


//***************************************************************************************************
// This function prints out the LastUsedTable number so we can tell how tables were used.
//***************************************************************************************************
void TMMLookupManagement::
DebugDump ()
{
    fprintf(stdout, "TMMLookupManagement:\n");
    fprintf(stdout, "\tLastUsedTable=%d\n", LastUsedTable);
    fprintf(stdout, "\tNumLUTables=%d\n", NumLUTables);
}



//************************************************************************************************
// DMMLookupManagement Class
// This class manages the cache of DMM Lookup tables for HF modes.
// The definition of the class is in pattern_load.h.
//*************************************************************************************************

DMMLookupManagement::
DMMLookupManagement ()
{
    memset (LUAliasTable, 0, sizeof (LUAliasTable)); 
    memset (LUPtrTable, 0, sizeof (LUPtrTable)); 
    NumLUTables = 0;
    LastUsedTable = 0;
}


DMMLookupManagement::
~DMMLookupManagement ()
{
    for (int ii = 0; ii < NumLUTables; ii++) {
	if (LUPtrTable[ii] != NULL) {
	    delete [] (LUPtrTable[ii]);
	    LUPtrTable[ii] = NULL;
	}
    }
    LastUsedTable = NumLUTables = 0;
}


//***************************************************************************************************
// This function prints out the LastUsedTable number so we can tell how tables were used.
//***************************************************************************************************
void DMMLookupManagement::
DebugDump ()
{
    fprintf(stdout, "DMMLookupManagement:\n");
    fprintf(stdout, "\tLastUsedTable=%d\n", LastUsedTable);
    fprintf(stdout, "\tNumLUTables=%d\n", NumLUTables);
}



//************************************************************************************************
// HfmLookupManagement Class
// This class manages the cache of HFM Lookup tables for HF modes.
// The definition of the class is in pattern_load.h.
//*************************************************************************************************

HFMLookupManagement::
HFMLookupManagement ()
{
    
}

HFMLookupManagement::
~HFMLookupManagement ()
{
   DebugDump ();
    
}




void HFMLookupManagement::
DebugDump ()
{
    // print out the number of lookups for each type.
    if (TR_DEBUG (EV_PT_LOAD_VECTORS, BIT_18, FALSE)) {
	dmm_lookup.DebugDump ();
	tmm_lookup.DebugDump ();
	qmm_8bit_lookup.DebugDump ();
	qmm_lookup.DebugDump ();
    }
}

// END OF CLASS
//************************************************************************************************
//************************************************************************************************

#endif // elif defined (TPA)





