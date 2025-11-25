#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Stored states manager
    @ingroup Drivers */

#include <list>
#include <vector>
#include <mutex>
#include <string>
#include "dev/UTLPropertyManager.h"

/// Invalid stored state ID
#define UTL_INVALID_STORED_STATE  (-1)


/// Stored state type
enum UTL_STORED_STATE_TYPE
{
  /// Invalid stored state
  UTL_STORED_STATE_UNKNOWN, 
  /// Global stored state for recording cache updates for all instruments as part of a bus sequence recording.
  UTL_STORED_STATE_GLOBAL,   
  /// Local stored state for recording cache updates for a given instrument in support of instrument stored states.
  UTL_STORED_STATE_LOCAL,    
  /// A stored state for recording the original cache state before applying changes in support of the cache changes rollback.
  UTL_STORED_STATE_ORIGINAL  
};


/// Stored state information kept on a per stored state basis
struct UTL_STORED_STATE_INFO
{
  /// Type - global, local, etc.
  UTL_STORED_STATE_TYPE     	 Type;           
  /// Name
  std::string                    Name;           
  /// A list of cache updates to be applied upon making the state current in hardware.
  std::list<UTL_CACHE_UPDATE*>   CacheUpdates;   
  /// A list of cache states to be restored after recording a bus sequence to bring the cache back in sync with the hardware.
  std::list<UTL_CACHE_UPDATE*>   CacheOriginals; 
  /// A list of drivers subscribing to a stored state. Valid only for local stored states.
  std::vector<const UTL_DRIVER*> Drivers;        
};


/// Stored states singleton
/** The purpose of the stored states manager is to record changes to the property
    cache, remove the redundancies in them, and apply them to the property
    cache at a later time. This functionality is necessary in the following cases.
    - When a bus sequence is being recorded, the register writes are only recorded and not
    executed, which without this type of cache management will bring the cache out
    of sync with the hardware once when the sequence is recorded and another time
    when the sequence is executed. The bus sequencer drivers control the stored
    states manager to record the cache updates during the sequence recording, restore
    the cache after that, and update the cache after executing the sequence.
    - Instruments may support local stored states where the hardware saves a 
    snapshot of its settings and it can apply it on demand. The same functionality
    must me mirrored in the physical driver where a snapshot of the property cache
    needs to be saved into a local-type stored state and applied later on demand.
    - There is a requirement for the system to validate values as the user enters
    them in the GUI through the execution of the property Validate methods. The
    program is not running at that time and any changes that might occur to the 
    property cache need to be rolled back before the program start to ensure the
    cache is in sync with the hardware.
    
    The property infrastructure interacts with the stored states manager as
    needed. The SetCache and StoreCache property methods register
    cache update objects (UTL_CACHE_UPDATE base) with the stotred state manager 
    to report changes to their cache. */
class UTL_STORED_STATES_MANAGER
{
  public:

    /// Instantiates the class and creates the array of stored states.
  	UTL_STORED_STATES_MANAGER () : OpenStoredStateID(UTL_INVALID_STORED_STATE), 
    	ExecutedStoredStateID(UTL_INVALID_STORED_STATE),
        SequenceRecordingFlag(false) {};

    /// Deletes the cache update objects and clears the stored states array.
    ~UTL_STORED_STATES_MANAGER ();

    /// Cleans the stored state without deleting it, i.e. it deletes the cache updates registered for that state.
    void CleanStoredState (int id);

    /// Closes the current stored state and performs a redundancy elimination by checking each update against all.  
    /** It errors if no state is currently open. It also restores the original values
        in the property cache, i.e. the values before the recording started. */
    void CloseStoredState ();

    /// Creates a stored state by name and type returning the ID.
    int CreateStoredState(UTL_STORED_STATE_TYPE type, const char* name = NULL);

    /// Deletes a stored state by removing cache updates and clearing the driver array. 
    /** The stored states array does not resize but the type is set to unknown. 
        It errors if the ID is not found or deleted. */
    void DeleteStoredState (int id);

    /// Executes the cache updates for the given stored state ID. Errors if the ID is not found or deleted.
    void ExecuteCacheUpdates (int id);



    /// Returns true if the given driver is registered with the open stored state.
    bool IsDriverValid (const UTL_DRIVER* driver) const;

    /// Returns true if the given stored state ID is valid.
    bool IsStoredStateValid (int id) const;

    /// Returns true a bus sequence recording is in progress. 
    /** See the description of SetSequenceRecording. */
    bool IsSequenceRecording () const 
    	{return SequenceRecordingFlag;}

    /// Sets the bus sequence recording flag. 
    /** The delay manager uses this flag to know when to post a bus sequence 
        delay instead of handling the delay in the workstation. 
        The OpenStoredState and CloseStoredState methods set this flag 
        accordingly if global stored states are recorded.
        This method is only useful when instrument drivers create and execute
        immediate sequences and something needs to tell the delay manager to
        handle the delays in the HW. In those cases no stored state recording
        is necessary since the cache will reflect the state of the hardware. */
    void SetSequenceRecording (bool flag) 
    	{SequenceRecordingFlag = flag;}

    /// Opens the stored state by id. Resets it if it has recorded contents.
    void OpenStoredState (int id);


    /// Registers a driver with a local stored state by ID. 
    /** Errors if the ID is not found.
        The physical drivers need to do that for every local stored state they
        create. */
    void RegisterDriver (int id, const UTL_DRIVER* driver);

    /// Creates and registers a non pin-based cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheUpdate (Tproperty& property, Tvalue& value)
    { 
      RegisterCacheUpdate(new UTL_CACHE_UPDATE_NON_PIN<Tproperty,Tvalue>(property, value)); 
    }

    /// Creates and registers a site-based cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheUpdate (Tproperty& property, UTL::SITE site, Tvalue& value)
    { 
      RegisterCacheUpdate(new UTL_CACHE_UPDATE_SITE<Tproperty,Tvalue>(property, site, value)); 
    }

    /// Creates and registers a pin-based cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheUpdate (Tproperty& property, const utl_IPinML& pins, Tvalue& value)
    { 
      RegisterCacheUpdate(new UTL_CACHE_UPDATE_PIN<Tproperty,Tvalue>(property, pins, value)); 
    }

    /// Creates and registers an instance-based cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheUpdate (Tproperty& property, int instance, Tvalue& value)
    { 
      RegisterCacheUpdate(new UTL_CACHE_UPDATE_INSTANCE<Tproperty,Tvalue>(property, instance, value)); 
    }

    /// Creates and registers a mux instance-based cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheUpdate (Tproperty& property, int instance, int mux_instance, Tvalue& value)
    { 
      RegisterCacheUpdate(new UTL_CACHE_UPDATE_MUX_INSTANCE<Tproperty,Tvalue>(property, instance, mux_instance, value)); 
    }

    /// Registers a cache update with the current stored state. Errors if no stored state is open.
    template <typename Tcu> 
    void RegisterCacheUpdate (Tcu* cache_update)
    {
      // check for open stored state
      if (OpenStoredStateID == UTL_INVALID_STORED_STATE)
      {
        UTL_ReportError(UTL_ERR_INTERNAL, "No opened stored state", UTL::UTL_VOID, UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);
        return;
      }
    
	  std::lock_guard< std::recursive_mutex > lock( SSCacheLock_mutex );	//	protect CacheUpdates and CacheOriginals list access

      // add cache update to list
      StoredStates[OpenStoredStateID]->CacheUpdates.push_back(cache_update);
    }

    /// Creates and registers a non pin-based original value cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheOriginal (Tproperty& property, Tvalue& value)
    { 
      RegisterCacheOriginal(new UTL_CACHE_UPDATE_NON_PIN<Tproperty,Tvalue>(property, value)); 
    }

    /// Creates and registers a site-based original value cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheOriginal (Tproperty& property, UTL::SITE site, Tvalue& value)
    { 
      RegisterCacheOriginal(new UTL_CACHE_UPDATE_SITE<Tproperty,Tvalue>(property, site, value)); 
    }

    /// Creates and registers a pin-based original value cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheOriginal (Tproperty& property, const utl_IPinML& pins, Tvalue& value)
    { 
      RegisterCacheOriginal(new UTL_CACHE_UPDATE_PIN<Tproperty,Tvalue>(property, pins, value)); 
    }

    /// Creates and registers an instance-based original value cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheOriginal (Tproperty& property, int instance, Tvalue& value)
    { 
      RegisterCacheOriginal(new UTL_CACHE_UPDATE_INSTANCE<Tproperty,Tvalue>(property, instance, value)); 
    }

    /// Creates and registers a mux instance-based original value cache update.
    template <typename Tproperty, class Tvalue> 
    void RegisterCacheOriginal (Tproperty& property, int instance, int mux_instance, Tvalue& value)
    { 
      RegisterCacheOriginal(new UTL_CACHE_UPDATE_MUX_INSTANCE<Tproperty,Tvalue>(property, instance, mux_instance, value)); 
    }

    /// Registers a cache update for an original cache value. Errors if no stored state is open.
    template <typename Tcu> 
    void RegisterCacheOriginal (Tcu* cache_update)
    {
      // check for open stored state
      if (OpenStoredStateID == UTL_INVALID_STORED_STATE)
      {
        UTL_ReportError(UTL_ERR_INTERNAL, "No opened stored state", UTL::UTL_VOID, UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);
        return;
      }
    
	  std::lock_guard< std::recursive_mutex > lock( SSCacheLock_mutex );	//	protect CacheUpdates and CacheOriginals list access

      // add cache update to list
      StoredStates[OpenStoredStateID]->CacheOriginals.push_back(cache_update);
    }

    /// Returns a pointer to this singleton.
    static UTL_STORED_STATES_MANAGER* GetStoredStatesManager ()
    { 
      return (UTLStoredStatesManager ? UTLStoredStatesManager : UTLStoredStatesManager = new UTL_STORED_STATES_MANAGER()); 
    }

    /// Returns the ID of the current stored state.
    int GetOpenStoredStateID () const
    { 
      return OpenStoredStateID; 
    }

    /// Returns the type of the current stored state.
    UTL_STORED_STATE_TYPE GetOpenStoredStateType () const
    { 
      return (OpenStoredStateID != UTL_INVALID_STORED_STATE) ?
      	StoredStates[OpenStoredStateID]->Type: UTL_STORED_STATE_UNKNOWN; 
    }

    /// Returns the ID of the last executed stored state. 
    int GetExecutedStoredStateID () const
    { 
      return ExecutedStoredStateID; 
    }

  private:

    // ***** members

    // pointer to this object
    static UTL_STORED_STATES_MANAGER* UTLStoredStatesManager;

    // List of stored states.
	std::vector <UTL_STORED_STATE_INFO*> StoredStates;

    // ID of opened stored state
    int OpenStoredStateID;

    // ID of last executed stored state
    int ExecutedStoredStateID;

    // Sequence recording status:
    bool SequenceRecordingFlag;

	//	mutex to protect CacheUpdates and CacheOriginals list access
	std::recursive_mutex	SSCacheLock_mutex;


};

