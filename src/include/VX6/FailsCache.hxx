#ifndef FAILS_CACHE_HXX
#define FAILS_CACHE_HXX

/*
  Confidential and Proprietary.  Copyright 2009 by LTX-Credence, Milpitas, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX-Credence reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  Header file for FX2 patgen HFM register exceptions.
  Created:      2009-11-05 Tom Lamson
  Source:       /vobs/src/4gl/class/pattern_exec/FX1/FX1_PatternExec.cxx

*/

#ifndef VFLATARRAY_HXX
#include <VFlatArray.hxx>
#endif

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx> // For MIN_PINS_PER_SEGMENT
#endif

#include <vector>

static const int EV_MAX_HS_BOARDS = 16;

// Hardware Fails return values
enum ev_HardwareFailsStatus{
    status_ok,
    status_done,
    status_mem_corrupt
};

// Forward declarations 
class ev_FailsCache;
class ev_BrdFailsCache;

//------------------------------------------------------------------------------
// Class to read RegCap Fails results
//------------------------------------------------------------------------------
class ev_RegCapFailsReader {
private:    

    struct EV_DTable {
	unsigned32 sca_num;
	unsigned32 fail_data;
    };

    int MaxFails;
    int FirstTesterChannel;

public:

    ev_RegCapFailsReader(); 
    ~ev_RegCapFailsReader();

    //-------------------------------------------------------------------------
    // Read the fail data byte streams from regcap
    //-------------------------------------------------------------------------
    ev_HardwareFailsStatus ReadData(ev_BrdFailsCache &BFCache);

private:
    //-------------------------------------------------------------------------
    // disallow copy constructor and operator=
    //-------------------------------------------------------------------------
    ev_RegCapFailsReader(const ev_RegCapFailsReader&);
    ev_RegCapFailsReader& operator=(const ev_RegCapFailsReader&);

    //-------------------------------------------------------------------------
    // Read and decompress 1 fail data byte stream from regcap
    //-------------------------------------------------------------------------
    ev_HardwareFailsStatus Decompress(EV_DTable *dtable, unsigned32 rcMemSz, int32 &fail_count);

    //-------------------------------------------------------------------------
    // Process a data table fail entry
    //-------------------------------------------------------------------------
    ev_HardwareFailsStatus ProcessDataTable(EV_DTable *dtable, unsigned32 num_entries, ev_BrdFailsCache &BFCache);

    //-------------------------------------------------------------------------
    // Get the number of bytes captured in regcap for this slot
    //-------------------------------------------------------------------------
    unsigned32 GetCapBufNumBytes();

    //-------------------------------------------------------------------------
    // Read regcap byte and advance byte counter
    //-------------------------------------------------------------------------
    unsigned char GetByte(unsigned32 &bcount);
 
}; // end class ev_RegCapFailsReader

//------------------------------------------------------------------------------
// Class to read PatGen failure results
//------------------------------------------------------------------------------
class ev_PatGenFailsReader {
public:

    ev_PatGenFailsReader(); 
    ~ev_PatGenFailsReader();

    //-------------------------------------------------------------------------
    // Read the fail data from the patgen
    //-------------------------------------------------------------------------
    ev_HardwareFailsStatus ReadData(ev_BrdFailsCache &BFCache);

private:
    //-------------------------------------------------------------------------
    // disallow copy constructor and operator=
    //-------------------------------------------------------------------------
    ev_PatGenFailsReader(const ev_PatGenFailsReader&);
    ev_PatGenFailsReader& operator=(const ev_PatGenFailsReader&);

}; // end class ev_PatGenFailsReader



//------------------------------------------------------------------------------
// Container of ev_FailsCacheData objects
//------------------------------------------------------------------------------
class ev_BrdFailsCache {

  public:

  struct ev_FailsCacheData {
    int32 fail_count;
    unsigned16 failing_pins;
    int16 lgptr;
    unsigned16 failing_pins2;		// second cycle on phantom fails
  };

private:

    ev_FailsCache *Parent;
    bool Enabled;
    bool Dirty;
    int FirstTesterChannel;
    int FailsCacheSize;
    VFlatArray FailsCacheDataArray; /* container for struct ev_FailsCacheData */
    int VSeg;

public:
    //-------------------------------------------------------------------------
    // Constructor
    //-------------------------------------------------------------------------
    ev_BrdFailsCache();

    //-------------------------------------------------------------------------
    // Destructor
    //-------------------------------------------------------------------------
    ~ev_BrdFailsCache();

    //-------------------------------------------------------------------------
    // Set the parent
    //-------------------------------------------------------------------------
    void SetParent(ev_FailsCache *parent);

    //-------------------------------------------------------------------------
    // Set the first tester channel
    //-------------------------------------------------------------------------
    void SetFirstTesterChannel(int firstTesterChannel);

    //-------------------------------------------------------------------------
    //  Helper method called by WriteLGPTR, ReadFCNTLD, ReadFAILSD8, (but not by ReadBFCNT).
    //  If enabled and dirty read the RegCap cache data and update the LGPTR values 
    //  for fails that the PatGen log has.
    //-------------------------------------------------------------------------
    void UpdateCache();

    //-------------------------------------------------------------------------
    // Adds a regcap failure in the List of fails which has the specified count, 
    // failing pins and sets the LGPTR entry to -1.
    //-------------------------------------------------------------------------
    bool AddRegCapFail (int32 fail_count, unsigned16 failing_pins);

    //-------------------------------------------------------------------------
    // Adds an patgen failure entry in the List of fails which has the 
    // specified count.
    //-------------------------------------------------------------------------
    bool AddPatGenFail (int32 fail_count, int32 lgptr);

    //-------------------------------------------------------------------------
    // Use cache for LGPTR register
    //-------------------------------------------------------------------------
    void WriteLGPTR(int tch, int LastLGPTR);

    //-------------------------------------------------------------------------
    // Returns LGPTR entry for the specified index.
    //-------------------------------------------------------------------------
    int32 GetLGPTR(int index);

    //-------------------------------------------------------------------------
    // Use cache for FCNTLD register
    //-------------------------------------------------------------------------
    int32 ReadFCNTLD(int tch, int LastLGPTR);

    //-------------------------------------------------------------------------
    // Use cache for FAILSD8 register
    //-------------------------------------------------------------------------
    int32 ReadFAILSD8(int tch, int LastLGPTR);

    //-------------------------------------------------------------------------
    // Use cache for BFCNT register
    //-------------------------------------------------------------------------
    int32 ReadBFCNT(int tch);

    //-------------------------------------------------------------------------
    // Get enabled flag
    //-------------------------------------------------------------------------
    bool IsEnabled() { return Enabled; }

    //-------------------------------------------------------------------------
    // Set dirty flag
    //-------------------------------------------------------------------------
    void SetDirty(bool d);

    //-------------------------------------------------------------------------
    // Check dirty flag
    //-------------------------------------------------------------------------
    bool IsDirty() { return Dirty; }

    //-------------------------------------------------------------------------
    // Get max fails from the parent
    //-------------------------------------------------------------------------
    int GetMaxFails();

    //-------------------------------------------------------------------------
    // Get slot number for debug
    //-------------------------------------------------------------------------
    int GetSlotNumber() { return FirstTesterChannel/MIN_PINS_PER_SEGMENT; }

    //-------------------------------------------------------------------------
    // Get first tester channel
    //-------------------------------------------------------------------------
    int GetFirstTesterChannel() { return FirstTesterChannel; }

    //-------------------------------------------------------------------------
    // Get the number of entries in cache
    //-------------------------------------------------------------------------
    int GetFailsCacheSize() { return FailsCacheSize; }

    //-------------------------------------------------------------------------
    // Display fails data FIX ME. Change to DebugDump (FILE *fp, int32 indent) const
    //-------------------------------------------------------------------------
    void DisplayFailsData();


    //-------------------------------------------------------------------------
    // Get pointer to ev_FailsCacheData
    //-------------------------------------------------------------------------
    ev_FailsCacheData* GetFailsCacheData(int index);

    void SetVSegment(int vseg) { VSeg = vseg; }
    int GetVSegment() const { return VSeg; }

private:
    //-------------------------------------------------------------------------
    // disallow copy constructor and operator=
    //-------------------------------------------------------------------------
    ev_BrdFailsCache(const ev_BrdFailsCache&);
    ev_BrdFailsCache& operator=(const ev_BrdFailsCache&);

    //-------------------------------------------------------------------------
    // Reads the fails data from the regcap memory and adds fails entries 
    // for up to maxfails, in the ev_BrdFailsCache object.
    //-------------------------------------------------------------------------
    void ReadRegCapData();

    //-------------------------------------------------------------------------
    // Reads the fails data from the patgen memory and adds fails entries 
    // for up to maxfails, in the ev_BrdFailsCache object.
    //-------------------------------------------------------------------------
    void ReadPatGenData();

    //-------------------------------------------------------------------------
    // Returns the Fail Count entry and the specified index.
    //-------------------------------------------------------------------------
    int32 GetFailCount(int index);

    //-------------------------------------------------------------------------
    // Returns the failing pins that were not logged by the patgen log for
    // the specified index.
    //-------------------------------------------------------------------------
    unsigned16 GetFailingPins(int index);
    unsigned16 GetFailingPins2(int index);

}; // class ev_BrdFailsCache

struct ev_SegPhantomInfo {
    int32 FailCount;				// fail location
    int32 AltChannel;				// optional log channel for same cycle, -1 if not found
    int32 AltLogLocation;			// optional log location for same cycle, -1 if not found
    std::vector<int> PhantomPins;		// list of phantom fail pins to process
};

//------------------------------------------------------------------------------
//  Container of per board ev_BrdFailsCache objects 
//------------------------------------------------------------------------------
class ev_FailsCache {
private:
    int LastLGPTR;
    int MaxFails;
    ev_BrdFailsCache BoardArray[EV_MAX_HS_BOARDS];

public:
    //-------------------------------------------------------------------------
    // Constructor
    //-------------------------------------------------------------------------
    ev_FailsCache ();

    //-------------------------------------------------------------------------
    // Destructor
    //-------------------------------------------------------------------------
    ~ev_FailsCache ();

    //-------------------------------------------------------------------------
    // Set dirty flag for each enabled board
    //-------------------------------------------------------------------------
    void SetDirty(bool dirty);

    //-------------------------------------------------------------------------
    // Get MaxFails
    //-------------------------------------------------------------------------
    int GetMaxFails () { return MaxFails; }

    //-------------------------------------------------------------------------
    // Use cache for LGPTR register
    //-------------------------------------------------------------------------
    void WriteLGPTR(int tch, int32 lgptr_value);

    //-------------------------------------------------------------------------
    // Use cache for FCNTLD register
    //-------------------------------------------------------------------------
    int32 ReadFCNTLD(int tch);

    //-------------------------------------------------------------------------
    // Use cache for FAILSD8 register
    //-------------------------------------------------------------------------
    int32 ReadFAILSD8(int tch);

    //-------------------------------------------------------------------------
    // Use cache for BFCNT register
    //-------------------------------------------------------------------------
    int32 ReadBFCNT(int tch);

    //-------------------------------------------------------------------------------
    // Returns array which has 2 elements per possbile fail entry. The data includes
    // the count, [board number, pins] of fails that were created from the RegCap FOM
    // mode. The data is stored in the order of the boards (i.e., all possible board 0
    // fails, followed by all possbile board 2 fails, ... etc.). The number of possible
    // phantom fails is returned.
    //-------------------------------------------------------------------------------

    void MarkPhantomDirty();
					// will sort all potential phantom fails by cycle and return true if there are any phantom fails
    bool ProcessPhantomFails();

    void ResetLastLGPTR();

private:
    //-------------------------------------------------------------------------
    // disallow copy constructor and operator=
    //-------------------------------------------------------------------------
    ev_FailsCache(const ev_FailsCache&);
    ev_FailsCache& operator=(const ev_FailsCache&);

    //-------------------------------------------------------------------------
    // Convert tester channel number to BoardArray index
    //-------------------------------------------------------------------------
    int GetBoardIndexFromTesterChannel(int tch) const;

    //-------------------------------------------------------------------------
    // Check that board index is valid
    //-------------------------------------------------------------------------
    bool ValidBoardIndex(int index) const { return ((index >= 0) && (index < EV_MAX_HS_BOARDS)); }

}; // class ev_FailsCache




#endif // of #ifndef FAILS_CACHE_HXX











