#ifndef DPROSETUP_HXX
#define DPROSETUP_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Header for DPRO Setup and Setup Cacheing system
//  History:     
//    06/29/99 EvB Created
//
//**************************************************************************

#include "DPROInterrupt.h"
#include <tms/TMSGlue.hxx>
#include <tms/TMSRegisters.hxx>


// dual arrays of the cpm end location and bank switch location values
// for each capture/histogram.  There is 1 end_loc and 1 bs_loc handle
// for every capture or histo (but the bs_loc can be -1 meaning there
// are no bank switches on that capture or histo
typedef struct struct_cpmhandles
    {
    int *end_locs;
    int *bs_locs;
    } CPMHANDLES;


// Function to create the SetupCache Entries...
int AppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
	ev_DPRO_CaptureMode SetupCapMode, ev_DPRO_CollectMode SetupColMode,
	ev_DPRO_CaptureSpeed SetupCapSpeed, evt_ArrayExt<int>& SetupChannels,
	int SetupWordSize );


// Any data which is set inside us needs to be reported to Setup so we can
// increment the use counters to track changes
class DPROSetupCacheEntry {
	friend class evTMSModuleExt;
	private:
        int               SetupInstance;  // contains data on addr and data
                                          // controllers and the mem instance and offset
		char             *CalcReference;  // string name of calc
        char             *SetupMeasure;   // string name of measure
        int               SetupELHandle;  // end location key value
		int               SetupBSHandle;  // bank switch location key value
		int               SetupSamples;   // download length
        boolean           SetupHistogram;  // is this a capture or histogram?
		int               SiteNumber;
		evRegCache        SetupRegCache;
	public:
		DPROSetupCacheEntry();
		~DPROSetupCacheEntry();

		// Get the register cache (and allow the user to modify it--
		//   It's okay if this doesn't change the Use Count)
		evRegCache& RegisterCache(void) { return SetupRegCache; }

		int GetInstance(void) { return SetupInstance; }
		char* GetCalcRef(void) { return CalcReference; }
		char* GetMeasure(void) { return SetupMeasure; }
		int GetSamples(void) { return SetupSamples; }
        boolean IsHistogram(void) { return SetupHistogram; }
		int GetSiteNumber(void) { return SiteNumber; }
		unsigned int GetSiteMap(void) { return 1 << (SiteNumber-1); }

		void SetInstance(int instance);
		void SetCalcRef(char *calc_ref);
		void SetMeasure(char *measure);
		void SetELHandle(int el_handle);
		void SetBSHandle(int bs_handle);
		void SetSamples(int samples);
        void SetHistogram(boolean histo);
		void SetSiteNumber(int site_num);
		void SetData(char *measure, int instance, char *calc_ref, int el_handle, int bs_handle,
                     int site_num, int samples, boolean histo);
};


class DPROSetupCacheTable {
	friend class evTMSModuleExt;
	private:
		DPROSetupCacheEntry ***cache_table;     // Cache table
        CPMHANDLES             cpmhandles;      // struct containing end loc/bs handle lists
		int                   *list_lens;       // Length of lists
		int                    table_len;       // Lenght of table
	private:
		// Resize the table
		void internal_resize(int new_len, int new_list_len);

		// Remove an element (does a list resize)
		void internal_remove(int off, int list_off);

		// Remove a list (does a table resize)
		void internal_remove(int off);

		// Find the offset of a cpmexd value
		int internal_find(int el_handle);

		// Find the instance of a stream instance
		int internal_listfind(int cpmexd_off, int stream_inst);
	public:
		DPROSetupCacheTable();
		~DPROSetupCacheTable();

		// Find the element in the table
		DPROSetupCacheEntry* FindEntry(int el_handle, int stream_inst);

		// Pull the element from the table or create it if we need it
		DPROSetupCacheEntry& GetEntry(int el_handle, int bs_handle, int stream_inst);

		// Remove an element from the table
		void RemoveEntry(int el_handle, int stream_inst);

		// Execute the whole table
		void Execute(void);
};


//static const int COMPACT_THRESHOLD = 10;


class DPROSetupCache {
	friend class evTMSModuleExt;
	private:
		DPROSetupCacheTable  **caches;          // Table of register caches
		int                    table_size;      // Size of the cache table
	private:
		// Validate the lowlevel table
		void internal_validate(void);

		// Compact the table
		void internal_compact(void);

		// Resize the table
		void internal_resize(int new_size);

		// Remove an element
		void internal_remove(int off);
	public:
		// Default constructor
		DPROSetupCache(void);

		// Default destructor
		~DPROSetupCache(void);

		// Find a table if it exists
		DPROSetupCacheTable* FindTable(int id);

		// Get an element (if there is no entry this WILL create one)
		// (Note: Unsigned int is used to prevent negative offsets)
		DPROSetupCacheTable& GetTable(unsigned int id);

		// Find an element if it exists
		DPROSetupCacheEntry* FindEntry(int id, int el_handle, int stream_inst);

		// Get an element (build if needed)
		// (Note: Unsigned int is used to prevent negative offsets)
		DPROSetupCacheEntry& GetEntry(unsigned int id, int el_handle, int bs_handle, int stream_inst);

		// Remove an element from the table
		void RemoveTable(int id);

		// Remove an element from the table
		void RemoveEntry(int id, int el_handle, int stream_inst);

		// Execute a cahce entry
		void Execute(int id);
};


#endif /* DPROSETUP_HXX */
