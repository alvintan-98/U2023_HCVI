//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLStoredStatesManager.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-04-23 jvf   SPR 112576 - created 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "dev/UTLStoredStatesManager.h"

using namespace std;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DECLARATIONS / DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_STORED_STATES_MANAGER* UTL_STORED_STATES_MANAGER::UTLStoredStatesManager = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ~UTL_STORED_STATES_MANAGER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_STORED_STATES_MANAGER::~UTL_STORED_STATES_MANAGER ()
{
  // clean stored states
  int id = 0;
  vector<UTL_STORED_STATE_INFO*>::iterator iStates;
  for (iStates = StoredStates.begin() ; iStates != StoredStates.end() ; iStates++, id++)
  	if (*iStates)
  	{
    	CleanStoredState(id);
    	delete *iStates;
  	}  

  // clears stored states list
  StoredStates.clear();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CleanStoredState
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::CleanStoredState (int id)
{
  // check for valid id
  if (!IsStoredStateValid(id))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stored state ID", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  std::lock_guard< std::recursive_mutex > lock( SSCacheLock_mutex );	//	protect CacheUpdates and CacheOriginals list access

  // delete cache updates objects
  list<UTL_CACHE_UPDATE*>* pCache = &(StoredStates[id]->CacheUpdates);
  list<UTL_CACHE_UPDATE*>::const_iterator iCache;
  for (iCache = pCache->begin() ; iCache != pCache->end() ; iCache++)
    delete *iCache;

  // clear cache updates list
  pCache->clear();

  // delete cache originals objects
  pCache = &(StoredStates[id]->CacheOriginals);
  for (iCache = pCache->begin() ; iCache != pCache->end() ; iCache++)
    delete *iCache;

  // clear cache originals list
  pCache->clear();

  // clear drivers vector
  StoredStates[id]->Drivers.clear();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CloseStoredState
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::CloseStoredState ()
{
  // check for open stored state
  if (OpenStoredStateID == UTL_INVALID_STORED_STATE)
  {
    UTL_ReportError(UTL_ERR_INTERNAL, "No opened stored state", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // enable the property redundancy checking
  UTL_PROPERTY_MANAGER::SetDriverCallRedundancyCheck(true);
  	
  std::lock_guard< std::recursive_mutex > lock( SSCacheLock_mutex );	//	protect CacheUpdates and CacheOriginals list access

  // redundancy removal on the updates
  list<UTL_CACHE_UPDATE*>* pCache = &(StoredStates[OpenStoredStateID]->CacheUpdates);
  list<UTL_CACHE_UPDATE*>::reverse_iterator iCache1;
  list<UTL_CACHE_UPDATE*>::iterator iCache2;
  for (iCache1 = pCache->rbegin() ; iCache1 != pCache->rend() ; iCache1++)
  {
  	if (!*iCache1) continue;
    for (iCache2 = pCache->begin() ; *iCache2 != *iCache1 ; iCache2++)
      if (*iCache2 && (*iCache1)->IsRedundant(**iCache2))
      {
        delete *iCache2;
        *iCache2 = NULL;
      }
  }      
  pCache->remove(NULL);

  // redundancy removal and execution of the originals
  pCache = &(StoredStates[OpenStoredStateID]->CacheOriginals);
 
  // Need to mark the state closed here, otherwise the execution of the originals
  // further down will add more updates and cause a deadlock.
  OpenStoredStateID = UTL_INVALID_STORED_STATE;

  for (iCache2 = pCache->begin() ; iCache2 != pCache->end() ; iCache2++)
  {
  	if (!*iCache2) continue;
    for (iCache1 = pCache->rbegin() ; *iCache1 != *iCache2 ; iCache1++)
      if (*iCache1 && (*iCache2)->IsRedundant(**iCache1))
      {
        delete *iCache1;
        *iCache1 = NULL;
      }

    (*iCache2)->Execute();
    delete *iCache2;    
  }      
  pCache->clear();

  // Clear the sequence recording flag:
  SequenceRecordingFlag = false;	

  // post UTL_DRIVER_EVENT_GLOBAL_STORED_STATE_CLOSED
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CreateStoredState
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int UTL_STORED_STATES_MANAGER::CreateStoredState(UTL_STORED_STATE_TYPE type, const char* name)
{
  // reset it and return id if stored state already exists
  int id = 0;
  vector<UTL_STORED_STATE_INFO*>::iterator iStates;
  if (name)
  {
    for (iStates = StoredStates.begin() ; iStates != StoredStates.end() ; iStates++, id++)
	  if (*iStates)
        if ((*iStates)->Name == string(name))
        {
          // reset it 
          CleanStoredState(id);

          // return ID
          return id;
        }
  }
  
  // add new stored state; try to find an empty one
  UTL_STORED_STATE_INFO* stored_state = new UTL_STORED_STATE_INFO();
  stored_state->Type = type;
  stored_state->Name = string(name ? name : "");
  for (id = 0, iStates = StoredStates.begin() ; iStates != StoredStates.end() ; iStates++, id++)
      if (!(*iStates))
      {
      	  *iStates = stored_state;
          return id;
      }
  
  StoredStates.push_back(stored_state);

  // return ID
  return StoredStates.size() - 1;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DeleteStoredState
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::DeleteStoredState (int id)
{
  // check for valid id
  if (!IsStoredStateValid(id))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stored state ID", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  // check for open state
  if (id == GetOpenStoredStateID())
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Stored state is open", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  // clean the stored state
  CleanStoredState(id);
  delete StoredStates[id];
  
  // Null the stored state in the vector:
  StoredStates[id] = NULL;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ExecuteCacheUpdates
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::ExecuteCacheUpdates (int id)
{
  // check for valid stored state
  if (!IsStoredStateValid(id))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stored state ID", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  // check for open store state
  if (id == GetOpenStoredStateID())
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Stored state is open", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  std::lock_guard< std::recursive_mutex > lock( SSCacheLock_mutex );	//	protect CacheUpdates and CacheOriginals list access

  // execute cache updates
  list<UTL_CACHE_UPDATE*>* pCache = &(StoredStates[id]->CacheUpdates);
  list<UTL_CACHE_UPDATE*>::iterator iCache;
  for (iCache = pCache->begin() ; iCache != pCache->end() ; iCache++)
    (*iCache)->Execute();

  // saves executed stored state id
  ExecutedStoredStateID = id;

  // FIX UTL_DRIVER_EVENT_GLOBAL_STORED_STATE_EXECUTED
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsDriverValid
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_STORED_STATES_MANAGER::IsDriverValid (const UTL_DRIVER* driver) const
{
  // check for valid stored state
  if (OpenStoredStateID == UTL_INVALID_STORED_STATE)
    return false;

  // returns true if driver found
  vector<const UTL_DRIVER*>::const_iterator iDriver;
  for (iDriver = StoredStates[OpenStoredStateID]->Drivers.begin() ; iDriver != StoredStates[OpenStoredStateID]->Drivers.end() ; iDriver++)
    if ((*iDriver) == driver)
      return true;

  // returns false otherwise
  return false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsStoredStateValid
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_STORED_STATES_MANAGER::IsStoredStateValid (int id) const
{
  // check for valid id
  return (id >= StoredStates.size()) ? false: (StoredStates[id]) ? true: false;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// OpenStoredState
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::OpenStoredState (int id)
{
  // check for valid stored state
  if (!IsStoredStateValid(id))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stored state ID", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }
  
  // clean stored state
  CleanStoredState(id);

  // stores ID
  OpenStoredStateID = id;

  // disable the property redundancy checking to ensure context-dependent
  // commands don't get omitted from the recording
  UTL_PROPERTY_MANAGER::SetDriverCallRedundancyCheck(false);
  	
  // Set the sequence recording flag for global stored states:
  if (StoredStates[id]->Type == UTL_STORED_STATE_GLOBAL)
    SequenceRecordingFlag = true;	
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RegisterDriver
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_STORED_STATES_MANAGER::RegisterDriver (int id, const UTL_DRIVER* driver)
{
  // check for valid stored state
  if (!IsStoredStateValid(id))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stored state ID", UTL_VOID, NO_SITES, IntS(id), __FILE__, __LINE__);
    return;
  }

  // add driver to list
  StoredStates[id]->Drivers.push_back(driver);
}

