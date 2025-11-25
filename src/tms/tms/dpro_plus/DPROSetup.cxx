/* NOTE: This must remain at the head of the file to avoid include conflicts */
#include <semaphore.h>
extern sem_t *evTMSCalcSem;
extern int evTMSSemGrab(sem_t *&sem);
extern int evTMSSemRelease(sem_t *sem);

#if defined(VXWORKS)
#include <vxLib.h>
#include <taskLib.h>
#endif

#include "DPROInterrupt.h"
#include "DPROGlue.hxx"
#include "DPROSetup.hxx"

#if defined(TMS) && !defined(TMS_SIM)
#include <tms/dsp_supp_compiler.h>
#endif

// #define TMS_DEBUG 1   // bkd debug

#if defined(TMS_DEBUG)
const int dpro_function_debug = 1;
#elif defined(TMS_NODEBUG)
const int dpro_function_debug = 0;
#else
extern int &dpro_function_debug;
#endif


// ----------------------------------------------------------------------------------
// DPROSetupCacheEntry
// ----------------------------------------------------------------------------------


DPROSetupCacheEntry::
DPROSetupCacheEntry() : SetupInstance(0), CalcReference(NULL), SetupMeasure(NULL),
        SetupELHandle(-1), SetupBSHandle(-1), SetupSamples(0), SetupHistogram(FALSE)
    {
    }


DPROSetupCacheEntry::
~DPROSetupCacheEntry()
    {
    if (CalcReference)
        delete CalcReference;

    if (SetupMeasure)
        delete SetupMeasure;
    }


void DPROSetupCacheEntry::
SetInstance(int instance)
    {
    SetupInstance = instance;
    }


void DPROSetupCacheEntry::
SetCalcRef(char *calc_ref)
    {
    if (CalcReference)
        delete CalcReference;

    CalcReference = NULL;

    if (calc_ref)
        {
        CalcReference = new char[strlen(calc_ref)+1];
        strcpy(CalcReference, calc_ref);
        }
    }


void DPROSetupCacheEntry::
SetMeasure(char *measure)
    {
    if( SetupMeasure )
        delete SetupMeasure;

    SetupMeasure = new char[strlen(measure)+1];
    strcpy(SetupMeasure, measure);
    }


// Sets End Location handle (formerly known as SetupCPMHandle)
void DPROSetupCacheEntry::
SetELHandle(int handle)
    {
    SetupELHandle = handle;
    }


// Sets Bank Switch handle
void DPROSetupCacheEntry::
SetBSHandle(int handle)
    {
    SetupBSHandle = handle;
    }


void DPROSetupCacheEntry::
SetSamples(int samples)
    {
    SetupSamples = samples;
    }


void DPROSetupCacheEntry::
SetHistogram(boolean histo)
    {
    SetupHistogram = histo;
    }


void DPROSetupCacheEntry::
SetSiteNumber(int site_num)
    {
    SiteNumber = site_num;
    }


void DPROSetupCacheEntry::
SetData(char *measure, int instance, char *calc_ref, int el_handle, int bs_handle,
        int site_num, int samples, boolean histo)
    {
    SetMeasure(measure);
    SetInstance(instance);
    SetCalcRef(calc_ref);
    SetELHandle(el_handle);
    SetBSHandle(bs_handle);
    SetSiteNumber(site_num);
    SetSamples(samples);
    SetHistogram(histo);

    // Remove the lowlevel table for this entry
    TMSContext.Module().ModuleExtension().RemoveAllLowlevelTables();
    }


// ----------------------------------------------------------------------------------
// DPROSetupCacheTable
// ----------------------------------------------------------------------------------

// Resize the table
//   internal_resize( ~size, size )  // Force table to resize to new size
//   internal_resize( size, ~size )  // Force list to resize to new size
//   internal_resize( size, size )   // Guarentee the list and table for a certain size
void DPROSetupCacheTable::
internal_resize(int new_len, int new_list_len)
    {
    // First level resize
    if (new_len > 0 ? new_len > table_len : ~new_len > table_len)
        {
        if (new_len < 0)
            new_len = ~new_len;

        DPROSetupCacheEntry ***new_ents = new DPROSetupCacheEntry**[new_len];
        int *new_lens = new int[new_len];
        int *new_el_list = new int[new_len];
        int *new_bs_list = new int[new_len];

        if (table_len)
            {
            // Cache Table Resize
            memcpy(new_ents, cache_table, sizeof(DPROSetupCacheEntry**) * table_len);
            delete cache_table;
            memset(&new_ents[table_len], 0,  sizeof(DPROSetupCacheEntry**) *
                   (new_len - table_len));

            // List Length Resize
            memcpy(new_lens, list_lens, sizeof(int) * table_len);
            delete list_lens;
            memset(&new_lens[table_len], 0,  sizeof(int) * (new_len - table_len));

            // CPMEXD List Resize
            memcpy(new_el_list, cpmhandles.end_locs, sizeof(int) * table_len);
            memcpy(new_bs_list, cpmhandles.bs_locs, sizeof(int) * table_len);
            delete cpmhandles.end_locs;
            delete cpmhandles.bs_locs;
            memset(&new_el_list[table_len], 0,  sizeof(int) * (new_len - table_len));
            memset(&new_bs_list[table_len], 0,  sizeof(int) * (new_len - table_len));
            }
        else
            {
            memset(new_ents, 0,  sizeof(DPROSetupCacheEntry**) * new_len);
            memset(new_lens, 0,  sizeof(int) * new_len);
            memset(new_el_list, 0,  sizeof(int) * new_len);
            memset(new_bs_list, 0,  sizeof(int) * new_len);
            }

        cache_table = new_ents;
        list_lens = new_lens;
        cpmhandles.end_locs = new_el_list;
        cpmhandles.bs_locs = new_bs_list;
        table_len = new_len;
        }
    else if( new_len < 0 && ~new_len < table_len )
        {
        if( new_len < 0 )
            new_len = ~new_len;

        DPROSetupCacheEntry ***new_ents = NULL;
        int *new_lens = NULL;
        int *new_el_list = NULL;
        int *new_bs_list = NULL;

        if (new_len > 0)
            {
            new_ents = new DPROSetupCacheEntry**[new_len];
            memcpy(new_ents, cache_table, sizeof(DPROSetupCacheEntry**) * new_len );
            new_lens = new int[new_len];
            memcpy(new_lens, list_lens, sizeof(int) * new_len );
            new_el_list = new int[new_len];
            new_bs_list = new int[new_len]; 
            memcpy(new_el_list, cpmhandles.end_locs, sizeof(int) * new_len);
            memcpy(new_bs_list, cpmhandles.bs_locs, sizeof(int) * new_len);
           }

        // If any of the elements are beyond this point, free them
        for(int iter=new_len;iter<table_len;iter++) {
        
        if( cache_table[iter] != NULL )
            {
            for(int iter2=0;iter2<list_lens[iter];iter2++)
                {
                if( (cache_table[iter])[iter2] )
                    delete (cache_table[iter])[iter2];
                }
            delete cache_table[iter];
            }
        }
        
        if( cache_table )
            delete cache_table;

        if( list_lens )
            delete list_lens;
        
        if( cpmhandles.end_locs )
            delete cpmhandles.end_locs;

        if( cpmhandles.bs_locs )
            delete cpmhandles.bs_locs;

        cache_table = new_ents;
        list_lens = new_lens;
        cpmhandles.end_locs = new_el_list;
        cpmhandles.bs_locs = new_bs_list;
        table_len = new_len;
        }
    else
        {
        if( new_len < 0 )
            new_len = ~new_len;
        }

    int new_off = new_len - 1;

    // Second level resize
    if( new_list_len > 0 ? new_list_len > list_lens[new_off] : ~new_list_len > list_lens[new_off] )
        {
        if( new_list_len < 0 )
            new_list_len = ~new_list_len;

        DPROSetupCacheEntry **new_ents = new DPROSetupCacheEntry*[new_list_len];

        if( list_lens[new_off] )
            {
            memcpy(new_ents, cache_table[new_off], sizeof(DPROSetupCacheEntry*) * list_lens[new_off] );
            delete cache_table[new_off];
            memset(&new_ents[list_lens[new_off]], 0,  sizeof(DPROSetupCacheEntry*) *
                   (new_list_len - list_lens[new_off]) );
            }
        else
            {
            memset(new_ents, 0,  sizeof(DPROSetupCacheEntry*) * new_list_len );
            }
        cache_table[new_off] = new_ents;
        list_lens[new_off] = new_list_len;
        }
    else if( new_list_len < 0 && ~new_list_len < list_lens[new_off] )
        {
        if( new_list_len < 0 )
            new_list_len = ~new_list_len;

        DPROSetupCacheEntry **new_ents = NULL;

        if( new_list_len > 0 )
            {
            new_ents = new DPROSetupCacheEntry*[new_list_len];
            memcpy(new_ents, cache_table[new_off], sizeof(DPROSetupCacheEntry*) * new_list_len );
            }

        // If any of the elements are beyond this point, free them
        for(int iter=new_list_len;iter<list_lens[new_off];iter++)
            {
            delete cache_table[new_off][iter];
            }

        delete cache_table[new_off];
        cache_table[new_off] = new_ents;
        list_lens[new_off] = new_list_len;
        }

    }


// Remove an element
void DPROSetupCacheTable::
internal_remove(int off, int list_off) {
    // Keep the old length
    int old_len = list_lens[off];

    // If we're now of no size, remove the whole list
    if( old_len == 1 ) {
        internal_remove(off);
        return;
    }

    // Get the list
    DPROSetupCacheEntry **list = cache_table[off];

    // Nuke the entry
    if( list[list_off] )
        delete list[list_off];

    // Converge the list
    memcpy(&list[list_off],&list[list_off+1], sizeof(DPROSetupCacheEntry*) *
        ( old_len - list_off - 1 ) );

    // Force the resize
    internal_resize( off, ~(old_len-1) );
}

// Remove a list (does a table resize)
void DPROSetupCacheTable::
internal_remove(int off) {
    // Keep the old length
    int old_len = table_len;
    
    // Get the list
    DPROSetupCacheEntry **list = cache_table[off];
    int list_len = list_lens[off];

    // Run the list and nuke the elements
    for(int iter=0;iter<list_len;iter++,list++) {
        if( *list )
            delete *list;
    }

    // Nuke the list
    delete cache_table[off];

    // Converge the table
    memcpy(&cache_table[off],&cache_table[off+1], sizeof(DPROSetupCacheEntry**) *
        ( old_len - off - 1 ) );

    // Force the resize
    internal_resize( ~(old_len-1), 0 );
}


// Find the offset of a end_location handle (cpmexd value)
int DPROSetupCacheTable::
internal_find(int el_handle)
    {
    // Table pointers
    DPROSetupCacheEntry ***list    = cache_table;
    int                   *lcpmexd = cpmhandles.end_locs;

    // Search the table
    for (int iter=0; iter<table_len; iter++, list++, lcpmexd++)
        {
        if (*lcpmexd == el_handle)
            {
            return iter;
            }
        }
    return -1;
    }


// Find the instance of a stream instance
int DPROSetupCacheTable::
internal_listfind(int cpmexd_off, int stream_inst)
    {
    // Table pointers
    DPROSetupCacheEntry  **list     = cache_table[cpmexd_off];
    int                    list_len = list_lens[cpmexd_off];

    // Search the table
    for (int iter=0; iter<list_len; iter++, list++)
        {
        if (*list && (*list)->GetInstance() == stream_inst)
            {
            return iter;
            }
        }
    return -1;
    }


DPROSetupCacheTable::
DPROSetupCacheTable() : cache_table(NULL), list_lens(NULL), table_len(0)
    {
    }


DPROSetupCacheTable::
~DPROSetupCacheTable()
    {
    // Delete the big ugly table structure
    if (cache_table)
        {
        int iter1, iter2, llen;

        // Table pointers
        DPROSetupCacheEntry ***list    = cache_table;
        DPROSetupCacheEntry  **slist;
        int *list_len = list_lens;

        // Delete any lists in the table
        for (iter1=0; iter1<table_len; iter1++, list++, list_len++)
            {
            if (*list)
                {
                // Make quick local copies of these vars
                slist = *list;
                llen = *list_len;

                // Delete any entries in the list
                for (iter2=0;iter2<llen;iter2++,slist++)
                    {
                    if( *slist )
                        delete *slist;
                    }
                delete *list;
                }
            }
        }

    if (cache_table) 
        delete cache_table; 
    
    if (list_lens)
        delete list_lens;

    if( cpmhandles.end_locs )
        delete cpmhandles.end_locs;

    if( cpmhandles.bs_locs )
        delete cpmhandles.bs_locs;
    }


// Find the element in the table
DPROSetupCacheEntry* DPROSetupCacheTable::
FindEntry(int el_handle, int stream_inst)
    {
    int cpmexd_off = internal_find(el_handle);
    
    if (cpmexd_off != -1)
        {
        int stream_off = internal_listfind(cpmexd_off, stream_inst);

        if (stream_off != -1)
            {
            // We already have this entry
            return cache_table[cpmexd_off][stream_off];
            }
        }

    // We failed out, return NULL
    return NULL;
    }


// Pull the element from the table or create it if we need it
DPROSetupCacheEntry& DPROSetupCacheTable::
GetEntry(int el_handle, int bs_handle, int stream_inst)
    {
    int cpmexd_off = internal_find(el_handle);
    
    if( cpmexd_off != -1 )
        {
        int stream_off = internal_listfind(cpmexd_off, stream_inst);

        if( stream_off != -1 )
            {
            // We already have this entry
            return *cache_table[cpmexd_off][stream_off];
            }
        else
            {
            // Keep the old length
            int old_len = list_lens[cpmexd_off];

            // Make a new entry and return it (cpmexd_off+1, because it is a length and not the offset)
            internal_resize( cpmexd_off+1, old_len+1 );
            
            if( !cache_table[cpmexd_off][old_len] )
                cache_table[cpmexd_off][old_len] = new DPROSetupCacheEntry;
            
            return *cache_table[cpmexd_off][old_len];
            }
        }
    
    // Keep the old length
    int old_len = table_len;
    
    // Make a new list and a single entry and return it
    internal_resize( old_len+1, 1 );
    cpmhandles.end_locs[old_len] = el_handle;
    cpmhandles.bs_locs[old_len] = bs_handle;

    if( !cache_table[old_len][0] )
        cache_table[old_len][0] = new DPROSetupCacheEntry;

    return *cache_table[old_len][0];
    }


// Remove an element from the table
void DPROSetupCacheTable::
RemoveEntry(int el_handle, int stream_inst)
    {
    int cpmexd_off = internal_find(el_handle);
    
    if( cpmexd_off != -1 )
        {
        int stream_off = internal_listfind(cpmexd_off, stream_inst);

        if( stream_off != -1 )
            {
            // Nuke the entry
            internal_remove(cpmexd_off, stream_off);
            }
        }
    }


// Execute the whole table
void DPROSetupCacheTable::
Execute(void)
    {
    // Walk the table executing every entry
    if (cache_table)
        {
        int iter1, iter2, llen;

        // Table pointers
        DPROSetupCacheEntry ***list    = cache_table;
        DPROSetupCacheEntry  **slist;
        int *list_len = list_lens;

        // Execute any lists in the table
        for (iter1=0; iter1<table_len; iter1++, list++, list_len++)
            {
            if (*list)
                {
                // Make quick local copies of these vars
                slist = *list;
                llen = *list_len;

                // Execute any entries in the list
                for (iter2=0; iter2<llen; iter2++, slist++)
                    {
                    if (*slist)
                        (*slist)->RegisterCache().Execute();
                    }
                }
            }
        }
    }


// ----------------------------------------------------------------------------------
// DPROSetupCache
// ----------------------------------------------------------------------------------



// Resize the table
void DPROSetupCache::
internal_resize(int new_size)
    {
    if (new_size > table_size)
        {
        DPROSetupCacheTable **new_ents = new DPROSetupCacheTable*[new_size];
        if (table_size)
            {
            memcpy(new_ents, caches, sizeof(DPROSetupCacheTable*) * table_size);
            delete caches;
            memset(&new_ents[table_size], 0,  sizeof(DPROSetupCacheTable*) *
                   (new_size - table_size));
            }
        else
            {
            memset(new_ents, 0,  sizeof(DPROSetupCacheEntry*) * new_size);
            }
        caches = new_ents;
        table_size = new_size;
        }
    else if (new_size < table_size)
        {
        DPROSetupCacheTable **new_ents = NULL;

        if (new_size)
            {
            new_ents = new DPROSetupCacheTable*[new_size];
            memcpy(new_ents, caches, sizeof(DPROSetupCacheTable*) * new_size);
            }

        // If any of the elements are beyond this point, free them
        for (int iter=new_size; iter<table_size; iter++)
            {
            if (caches[iter] != NULL)
                {
                delete caches[iter];
                }
            }

        delete caches;
        caches = new_ents;
        table_size = new_size;
        }
    }


// Remove an element
void DPROSetupCache::
internal_remove(int off)
    {
    // Remove the entry
    if (caches[off])
        delete caches[off];

    caches[off] = NULL;
    }


// Default constructor
DPROSetupCache::
DPROSetupCache(void) : caches(NULL), table_size(0)
    {
    }


// Default destructor
DPROSetupCache::
~DPROSetupCache(void)
    {
    // If we have a table, delete it
    if (caches)
        {
        for (int iter=0; iter<table_size; iter++)
            {
            if (caches[iter])
                delete caches[iter];
            }
        delete caches;
        }
    }


// Find a table if it exists
DPROSetupCacheTable* DPROSetupCache::
FindTable(int id)
    {
    // We're out of bounds, return NULL
    if (id >= table_size || id < 0)
        return NULL;

    return caches[id];
    }


// Get an element (if there is no entry this WILL create one)
// (Note: Unsigned int is used to prevent negative offsets)
DPROSetupCacheTable& DPROSetupCache::
GetTable(unsigned int id)
    {
    // We're out of bounds, Resize the table
    if (id >= table_size)
        internal_resize(id+1);

    // If we have no cache entry, make one
    if (caches[id] == NULL)
        caches[id] = new DPROSetupCacheTable;

    // Return the entry
    return *caches[id];
    }




// Get an element (build if needed)
// (Note: Unsigned int is used to prevent negative offsets)
DPROSetupCacheEntry& DPROSetupCache::
GetEntry(unsigned int id, int el_handle, int bs_handle, int stream_inst)
    {
    // Pass the get off to the next level after we guarentee this one
    return GetTable(id).GetEntry(el_handle, bs_handle, stream_inst);
    }


// Remove an element from the table
void DPROSetupCache::
RemoveTable(int id)
    {
    // If we have a table, nuke it
    internal_remove(id);
    }


// Remove an element from the table
void DPROSetupCache::
RemoveEntry(int id, int el_handle, int stream_inst)
    {
    // Find the table
    DPROSetupCacheTable *table = FindTable(id);
    
    // If we have a table, pass the delete on
    if (table)
        {
        table->RemoveEntry(el_handle, stream_inst);
        }
    }


// Execute a cahce entry
void DPROSetupCache::
Execute(int id)
    {
    // Find the table
    DPROSetupCacheTable *table = FindTable(id);
    
    // If we have a table, pass the delete on
    if (table)
        {
        table->Execute();
        }
    }


#ifndef TMS_SIM
extern "C" { int DPROExecuteCalcTask(void); }

static char              *EC_CalcName;
static int                EC_VarsInUse = 0;
extern char          *evCalcRunTimeErrMsg;
int DPROExecuteCalcTask(void)
    {
    int fail_flag;
    LWORD sites;

#ifdef VXWORKS  
    //disable floating point exceptions for this task
    vxMsrSet(vxMsrGet() & ~( _PPC_MSR_FE1 | _PPC_MSR_FE0));
    vxFpscrSet(0);
#endif
    // Make a local copy of this just in case it changes
    char calc_name[129];
    strncpy(calc_name, EC_CalcName, 128);
    calc_name[128]='\0';

    // The variables are safe to use
    EC_VarsInUse = 0;

    if (dpro_function_debug)
        {
        printf("Created Background Task for:\n\tCalcName: %s\n",
               (char*) calc_name );
        }

    // Loop forever
    while (1)
        {
        // Suspend ourself
        taskSuspend(0);

        fail_flag = 1;

        if (dpro_function_debug)
            {
            printf("Background ExecCalc:\n\tCalcName: %s\n", (char*)calc_name);
            }

        // Wait for the semaphore
        if (evTMSSemGrab(evTMSCalcSem) == ERROR)
            {
            printf("Error: Semaphore ignored, execution may be unsafe.\n");
            }

        // Gives the compiler a context of where to put the code (This must be done
        //   FIRST so that everything has the proper context)
        SetCurrentHeadWr(TMSContext.TestHead());

        // Clear the error log
        ClearError();

        // Set current active sites
        TMSContext.ActiveSites().GetSiteBitMask(sites, 0);
        SetActiveSitesWr(sites);

        // Execute the calc
        fail_flag = ExecCalcWr((char*) calc_name) ? FALSE : TRUE; 

        // Handle errors.
        if (fail_flag)
            {
            // We got an error, should we return it?
            if (dsp_supp_error_flag[TH] || GetError())
                {
                int total_len = 0;

                if (evCalcRunTimeErrMsg)
                    total_len += strlen(evCalcRunTimeErrMsg);

                if (GetError())
                    total_len += strlen( GetError() );
            
                char *tmp_buf = (char*)malloc((total_len+256)*sizeof(char));
                if (tmp_buf)
                    {
                    sprintf(tmp_buf, "Background Calc (%s) execution error:\n", (char*)calc_name );
                    if (evCalcRunTimeErrMsg)
                        strcat(tmp_buf, evCalcRunTimeErrMsg);
                
                    strcat(tmp_buf, EV_NS(GetError()));

                    //free the old buffer if exists
                    if (evCalcRunTimeErrMsg)
                        free(evCalcRunTimeErrMsg);

                    evCalcRunTimeErrMsg = tmp_buf;
                    }
                ClearError();           
                }

            if (dpro_function_debug)
                {
                printf("%s", evCalcRunTimeErrMsg );
                }
            }

        // Return the semaphore
        evTMSSemRelease(evTMSCalcSem);
        }
    }
#endif

// ----------------------------------------------------------------------------------
// AppendSetupCacheEntry
// ----------------------------------------------------------------------------------

int AppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
        ev_DPRO_CaptureMode SetupCapMode, ev_DPRO_CollectMode SetupColMode,
        ev_DPRO_CaptureSpeed SetupCapSpeed, evt_ArrayExt<int>& SetupChannels,
        int SetupWordSize)
    {
    // Rule for pingpong mode (Instances 0-15 program A0-A1/B0-B1 banks)
    if( SetupStrInst < 32 )
        {
        int Inst = SetupStrInst + ( SetupStrInst < 8 ? 32 : 40 );

        if (AppendSetupCacheEntry(Cache, Inst, SetupCapMode, SetupColMode,
                SetupCapSpeed, SetupChannels, SetupWordSize ) == 0 &&
                AppendSetupCacheEntry(Cache, Inst + 8, SetupCapMode, SetupColMode,
                SetupCapSpeed, SetupChannels, SetupWordSize ) == 0)
            {
            return 0;
            }

        return -1;
        }

    // Add cache entries for the setup
    switch (SetupCapMode)
        {
        case DPRO_Serial:
            {
            if (SetupWordSize < 2 || SetupWordSize > 18)
                {
                if (dpro_function_debug)
                    {
                    printf("\t*** Error ***: serial mode only supports 2-18 bits.\n");
                    }
                return -1;
                }
         
            int iter2, iter3 = 0;
            int bank = ( SetupStrInst - 32 ) / 4;

            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );

            Cache.Append( DMODESEL2, 0,
                DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_SER_DSP ) |// Set Parallel DSP Mode
                DMODESEL2_NSITES_Set( DMODESEL2_NSITES_FOUR ) );

            Cache.Append( DCAPWIDTH, 0,
                DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_SER1B ) );     // Set the capture width accordingly

            // Fill out the crosspoint
            for (iter2=0; iter2<DXPT.Instances()/4; iter2++)
                {
                Cache.Append( DXPT, (SetupStrInst & 0x3) * 4 + iter2,// Set the crosspoints based on pins
                    SetupChannels[0] & 0x3F );                      // Bring this channel into the right range
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                APACNT_PACNT_Set( SetupWordSize-1 ) |               // Set the Pack Counter to 0
                APACNT_PACNTMSK_Set( APACNT_PACNTMSK_SER1 ) |       // Set the mask to parallel
                APACNT_PACNTUPDN_Set( !SetupColMode ) );            // Set it to increase

            Cache.Append( ARACNT, 0,
                ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to start with block 0
            Cache.Append( ARACNTMSK, 0,
                ARACNTMSK_ADDR_Set( 0x0FFFF ) );                    // Wrap at 64k

            break;
            }
        case DPRO_Parallel:
            {
            if ((SetupStrInst & 0x3) >= 1)
                {
                if (dpro_function_debug)
                    {
                    printf("\t*** Error ***: instance out of range for bit size\n");
                    }
                return -1;
                }

            int iter2, iter3 = 0;
            int bank = ( SetupStrInst - 32 ) / 4;

            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );

            Cache.Append( DMODESEL2, 0,
                DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_PARA_DSP ) |// Set Parallel DSP Mode
                DMODESEL2_NSITES_Set( DMODESEL2_NSITES_ONE ) );     // Set it to use one site

            Cache.Append( DCAPWIDTH, 0,
                DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_PAR ) );       // Set the capture width accordingly
            if( SetupColMode == DPRO_LSB_First )
                { 
                // Fill out the crosspoint
                for (iter2=0, iter3=SetupChannels.Length()-1; iter2<DXPT.Instances();
                    iter2++, iter3--)
                    {
                    // Set the data controller
                    if( iter3 >= 0 )
                        {
                        Cache.Append( DXPT, iter2,                      // Set the crosspoints based on pins
                            SetupChannels[iter3] & 0x3F );              // Bring this channel into the right range
                        }
                    else
                        {
                        Cache.Append( DXPT, iter2, DXPT_XPT_DISABLE );  // Force to disabled
                        }
                    }
                }
            else
                {
                // Fill out the crosspoint
                for (iter2=0; iter2<DXPT.Instances(); iter2++)
                    {
                    // Set the data controller
                    if (iter2 < SetupChannels.Length())
                        {
                        Cache.Append( DXPT, iter2,                      // Set the crosspoints based on pins
                            SetupChannels[iter2] & 0x3F );              // Bring this channel into the right range
                        }
                    else
                        {
                        Cache.Append( DXPT, iter2, DXPT_XPT_DISABLE );  // Force to disabled
                        }
                    }
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                APACNT_PACNT_Set( 0 ) |                             // Set the Pack Counter to 0
                APACNT_PACNTMSK_Set( APACNT_PACNTMSK_PAR ) |        // Set the mask to parallel
                APACNT_PACNTUPDN_Set( 0 ) );                        // Set it to increase

            Cache.Append( ARACNT, 0,
                ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to start with block 0
            Cache.Append( ARACNTMSK, 0,
                ARACNTMSK_ADDR_Set( 0x3FFFF ) );                    // Wrap at 256k

            break;
            }
        default:
            if (dpro_function_debug)
                {
                printf("\t*** Error ***: Unknown mode\n");
                }

            return -1;
        }

    return 0;
    }


// ----------------------------------------------------------------------------------
// BuildLowlevelTables
// ----------------------------------------------------------------------------------

#include <tms/dsp_supp_compiler.h>


void evTMSModuleExt::
BuildLowlevelTables(void)
    {
    // Find the address of the variable
    LCOUNT num_els;  // stored with number of els below
    WORD tmp2;    // stored with variable type below
    char buf[1024];

    // If the lowlevel table doesn't exist, build it
    if (!lowlevel_table && (TMSContext.Module().GetModuleName() != NULL))
        {
        DPROSetupCacheEntry ***ctable;          // CPM Table
        DPROSetupCacheEntry  **clist;           // CPM List
        int                   *el_list;         // end loc handle list
        int                   *bs_list;         // bs loc handle list
        int                   *list_lens;       // Length of lists
        cpmexd_record_st      *cttab;           // Low level CPM Table
        dpro_download_st      *ctlist;          // Low level CPM List
        int iter1, iter2, instance;
        unsigned int *var_ptr;

        // Get the proper setup table to mirror
        DPROSetupCacheTable *table =
            TMSContext.ContextExtension().SetupCache().FindTable(setup_reload_id);

        // No table exists, so don't try to make a lowlevel version (this would be bad)
        if( !table )
            {
            printf("evTMSModuleExt::BuildLowlevelTables: ERROR: table = <null>\n");
            return;
            }

        // Make the new top level (lowlevel_table is a private member of evTMSModuleExt)
        lowlevel_table = new dpro_cpm_table_st;

        // Get the table length
        int ctlen = lowlevel_table->table_length = table->table_len;

        // Set the CPM Table and info
        ctable = table->cache_table;
        el_list = table->cpmhandles.end_locs;
        bs_list = table->cpmhandles.bs_locs;
        list_lens = table->list_lens;

        // Make the next level array (array of cpmexd_record_st)
        cttab = lowlevel_table->cpmexd_table = new cpmexd_record_st[ctlen];

        // Stuff 2nd level
        for (iter1=0; iter1 < ctlen; iter1++, cttab++, ctable++, el_list++, bs_list++, list_lens++)
            {
            // Set the list on this level  (clist is DPROSetupCacheEntry**)
            clist = *ctable;

            // Set the new table length   (cttab is cpmexd_record_st*)
            cttab->table_length = *list_lens;

            // Set the end loc and bank switch values
            cttab->el_value = *el_list;
            cttab->bs_value = *bs_list;

            // Make a new list  (ctlist is dpro_download_st*)
            ctlist = cttab->downloads = new dpro_download_st[*list_lens];

            // Stuff the 3rd and 4th levels
            for (iter2=0; iter2 < *list_lens; iter2++,ctlist++,clist++)
                {
                // Get the instance
                instance = (*clist)->GetInstance();  // returns SetupInstance from clist

                // Compute the address controller (AddrcA=0, AddrcB=2)
                ctlist->address_cont = ( instance / 8 ) << 1;

                // Compute the data controller (Datac0=0, Datac1=1)
                ctlist->data_cont = ( instance & 0x4 ) >> 2;

                ctlist->alt_bank = 0;  // Start in primary bank (A0 or B0)

                ctlist->do_hist_reset = 0;  // should we clear histo var before next bs or endloc?

                // Set the download length
                ctlist->download_length = (*clist)->GetSamples();

                // Compute the instance and offset for memory
                int mminst = instance / 4 + ( instance < 8 ? 0 : 2 );
                int mmoff = ( instance & 0x3 ) * ( MMEM.MemorySize() / 4 );

                /*
                ** There seems to be a Tornado2 compiler bug that causes odd
                ** exceptions sometimes when passing an int as a evTestCh reference
                ** into  MMEM.Address().  If we convert the int to evTestCh first,
                ** the problem goes away.
                */
                evTestCh bsht;  // temp var for class to avoid compiler bug 

                // Set the primary address (A0 or B0)
                bsht.Set(mminst);
                ctlist->memory_address[0] = (unsigned long) MMEM.Address(bsht, mmoff);
                
                // Set the secondary address (A1 or B1)
                bsht.Set(mminst+2);
                ctlist->memory_address[1] = (unsigned long) MMEM.Address(bsht, mmoff);

                // printf("inst 0x%x  mminst 0x%x  mmoff 0x%x  ma0 0x%x  ma1 0x%x\n", instance,
                //       mminst, mmoff, ctlist->memory_address[0], ctlist->memory_address[1]);

                // Set the site map  (this is clists site number converted to site map)
                ctlist->site_map = (*clist)->GetSiteMap();

                // is_histogram -- bool says whether histo or not
                // histogram_complete -- tracks whether we've completed all histo samples
                // calc_complete -- tracks whether we've run the calc yet after histo complete
                ctlist->is_histogram = (*clist)->IsHistogram();
                ctlist->histogram_complete = FALSE;
                ctlist->calc_complete = FALSE;

                // Setup the variable record
                ctlist->variable = new dpro_variable_st;
                memset(ctlist->variable, 0, sizeof(dpro_variable_st));
                ctlist->variable->el_value = *el_list;
                ctlist->variable->bs_value = *bs_list;

                ctlist->variable->cur_total_samples = 0;

                sprintf(buf, "%s:%s", TMSContext.Module().GetModuleName(), (*clist)->GetMeasure());
                 // printf("variable: %s\n", buf);

                var_ptr = (unsigned int*) GetVariable( (*clist)->GetSiteNumber(),
                                                       buf, &num_els, &tmp2 ); 
                ctlist->variable->var_els = num_els;

                // clear out the histogram data so new histo doesn't sum into it
                memset(var_ptr, 0, num_els*sizeof(int));

                // Set the variable's location in memory
                ctlist->variable->data_ptr = var_ptr;
                ctlist->task_id = 0;
                }

            // Reset the clist and ctlist variable for the first entry of this CPMEXD
            clist = *ctable;
            ctlist = cttab->downloads;

#if defined(TMS) && !defined(TMS_SIM)
            // Get the calc reference if we have one
            char                   calcName[1024];  // Buffer for calc name
            char                   taskName[128];   // Buffer for task name
            char *reference_name = (*clist)->GetCalcRef();

            if ((reference_name != NULL) && (*reference_name != '\0'))
                {
                sprintf(calcName, "%s:%s", TMSContext.Module().GetModuleName(), reference_name);
                EC_CalcName = calcName;

                // Build a task name, and set the data
                sprintf(taskName, "tD%06X_%s", *el_list,
                        TMSContext.Module().GetModuleName() );

                // printf("spawning task \"%s\"\n", taskName);
                // Make the download task
                ctlist->task_id =  taskSpawn(taskName, 20, VX_FP_TASK, 16384,
                                             (FUNCPTR)DPROExecuteCalcTask, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0);
    
                // **NOTE**: Obviously the variables are not global or else this would've worked.
                // Flag it as in use (Quick hack, should really use a semaphore)
                //if( ctlist->task_id ) {
                //  EC_VarsInUse = 1;
                //  while( EC_VarsInUse );
                //} else {
                //  // No task was created
                //}
                }
            else
                {
                ctlist->task_id = 0;
                }
#endif
            }
        }
    else if (!lowlevel_table)  // if module name is null
        {
        // Make the new top level
        lowlevel_table = new dpro_cpm_table_st;

        // Set the CPM Table and info

        // Make the next level array
        lowlevel_table->cpmexd_table = NULL;
        lowlevel_table->table_length = 0;
        }

    // Set the active site map
    LWORD sites;
    TMSContext.ActiveSites().GetSiteBitMask(sites, 0); 
    lowlevel_table->current_site_map = sites;

    // Do Validation
        {
        unsigned long *start = (unsigned long*) lowlevel_table;
        unsigned long *end = start + (sizeof(dpro_cpm_table_st) - sizeof(int) ) /
            sizeof(unsigned long);

        unsigned long value = 0;

        while (start != end)
            {
            value += *start++;
            }

        lowlevel_table->check_sum = ~value;

        if (!lowlevel_table->check_sum)
            {
            lowlevel_table->check_sum = (int)start;
            }
        }

        // Set the top level pointer to the new tables  (dpro_cpm_table appears to be global)
        dpro_cpm_table = lowlevel_table;
    }


void evTMSModuleExt::
RemoveLowlevelTables(void)
    {
    // If the lowlevel table exists, remove it
    if (lowlevel_table)
        {
        int                   listlen;          // Length of list
        int                   ctlen;            // Length of table
        cpmexd_record_st      *cttab;           // Low level CPM Table
        dpro_download_st      *ctlist;          // Low level CPM List

        // Invalidate ourself
        lowlevel_table->check_sum = 0;

        // Get the table length
        ctlen = lowlevel_table->table_length;

        // Set the CPM Table and info
        cttab = lowlevel_table->cpmexd_table;

        // Walk the list
        while (ctlen)
            {
            // Set the CPM list
            ctlist = cttab->downloads;
            listlen = cttab->table_length;

            // Wait for the semaphore
            if (evTMSSemGrab(evTMSCalcSem) == ERROR)
                {
                printf("Error: Semaphore ignored, deletion of tasks may be unsafe.\n");
                }

#if defined(TMS) && !defined(TMS_SIM)
            
            if( ctlist->task_id )
                {
                taskDelete( ctlist->task_id );
                }
#endif
            // Walk the list
            while (listlen)
                {
                // Delete the variable
                delete ctlist->variable;

                // Next element
                ctlist++;
                listlen--;
                }

            // Return the semaphore
            evTMSSemRelease(evTMSCalcSem);
    
            // Delete the whole list
            delete cttab->downloads;

            // Next element
            cttab++;
            ctlen--;
            }

        // Delete the whole table
        delete lowlevel_table->cpmexd_table;
        
        // If the DPRO CPM table is pointing to us, clear it also
        if (dpro_cpm_table == lowlevel_table)
            {
            dpro_cpm_table = NULL;
            }

        // Delete ourself
        delete lowlevel_table;
        lowlevel_table = NULL;
        }
    }


void evTMSModuleExt::
DumpLowlevelTables(void)
    {
    printf("  Lowlevel Table:    0x%08X\n", lowlevel_table );
    // If the lowlevel table exists, dump it
    if (lowlevel_table)
        {
        int                   listlen;          // Length of list
        int                   ctlen;            // Length of table
        int                   iter;             // Iterator
        cpmexd_record_st      *cttab;           // Low level CPM Table
        dpro_download_st      *ctlist;          // Low level CPM List

        // Checksum
        printf("  Checksum:        0x%08X\n", lowlevel_table->check_sum );

        // Get the table length
        ctlen = lowlevel_table->table_length;
        printf("  Length:          %d\n", ctlen );

        // Set the CPM Table and info
        cttab = lowlevel_table->cpmexd_table;

        // Walk the list
        while (ctlen)
            {
            printf("  end_loc:          0x%08X\n", cttab->el_value );
            printf("  bs_loc:           0x%08X\n", cttab->bs_value );
 
            // Set the CPM list
            ctlist = cttab->downloads;
            listlen = cttab->table_length;

            iter = 1;

            // Walk the list
            while (listlen)
                {
                printf("  Entry:           %d\n", iter );

                printf("    TaskID:        0x%08X\n", ctlist->task_id );
                printf("    Addr Ctrlr:    %d\n", ctlist->address_cont );
                printf("    Addr Ctrlr:    %d\n", ctlist->data_cont );
                printf("    Length:        %d\n", ctlist->download_length );
                printf("    Addr 1:        0x%08X\n", ctlist->memory_address[0] );
                printf("    Addr 2:        0x%08X\n", ctlist->memory_address[1] );
                printf("    Site Map:      0x%08X\n", ctlist->site_map );
                printf("    VarStruct:     0x%08X\n", ctlist->variable );
                printf("    Variable:      0x%08X\n", ctlist->variable->data_ptr );

                // Next element
                iter++;
                ctlist++;
                listlen--;
                }

            // Next element
            cttab++;
            ctlen--;
            }

        }
    
    // If the DPRO CPM table is pointing to us, clear it also
    if (dpro_cpm_table == lowlevel_table)
        {
        dpro_cpm_table = NULL;
        }

    }


void evTMSModuleExt::
RemoveAllLowlevelTables(void)
    {
    int max_reload_id = TMSContext.Module().GetMaxReloadIDIndex();

    //walk through the modules and remove lowlevel tables
    for (int ii = 0; ii <= max_reload_id; ii++)
        {
        evTMSModule *module = TMSContext.Module().FindModule( ii );
        if (module != NULL)
            {
            module->ModuleExtension().RemoveLowlevelTables();
            }
        }
    }



