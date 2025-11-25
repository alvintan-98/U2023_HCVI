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
    @brief Property base classes for M1D-type values and pin-based properties. 
    @ingroup Drivers */
#include "dev/UTLProperty.h"
#include "dev/UTLStoredStatesManager.h"
#include "dev/UTLDelayManager.h"
#include "dev/UTLDriverCommon.h"
#include "dev/UTLProperty.h"
#include "dev/UTLCacheUpdate.h"
#include "dev/UnisonResourceManager.h"
#include "dev/PinSupport.h"

// @cond INTERNAL
//
//------------------------------------------------------------------------------
//
//	Interface for UIMA
//

extern	bool	IsIMA		  		( void );
extern	bool	IsIMAHost	  		( void );
extern	bool	IsIMATesthead 		( void );
extern	int		GetIMATesthead		( void );
extern	int		GetIMATestheadCount	( void );
//extern	int		GetIMASlotsPerTesthead( void );

extern bool LtxSoftwareUnitTest;
// @endcond

/// Base property class for M1D values and pin-based properties with cache.
/** The cache is on a per resource instance (channel) basis. There is a cache
    dirty flag for each instance. */
template <typename Tvalue, typename Tcache, typename Tvalid, typename Tfund, typename Tenum>
class UTL_PROPERTY_PM1D : public UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid>
// Tvalue   M1D (also used  constraints)
// Tcache   S1D
// Tvalid   M   (hardware type validation)
// Tfund    f   (cache)
// Tenum    enum type
{
  protected:
// @cond INTERNAL
    static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
// @endcond
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
    UTL_PROPERTY_PM1D (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, int instance_num, Tenum init, 
					   const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid>(property_id, value_type, description), InitValue(init), Instances(idxer.GetNumInstances(instance_num)), CacheDirty(0), Indexer(idxer)
    {
      // null cache data pointer
      Cache = NULL;

      // if has cache
      if (this->HasCache())
      {
		if ( IsIMA() )
		{
			int	numTestHeads = GetIMATestheadCount();
			//	printf( "\t#####  Instances %5d : num heads %d : reset instances to ", Instances, numTestHeads );
			if ( numTestHeads > 1 )
			{
				Instances *= numTestHeads;		//	expand the number of resources for all heads
			}
			//	printf( "%d\n", Instances );
		}
		else 
		{
		    Instances *= UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
		}

        // allocate cache data
        Cache = new Tfund[Instances+1];
    
        // allocate cache dirty data
        CacheDirty = new bool[Instances+1];
    
        // initializes cache
        InitializeCache();
      }
    }

    /// Destructor - deletes the allocated memory if the cache is enabled.
    ~UTL_PROPERTY_PM1D()
    {
      // if has cache
      if (this->HasCache())
      {
        // free cache data
        if (Cache)
          delete [] Cache;

        // free cache dirty data
        if (CacheDirty)
          delete [] CacheDirty;
      }

      // null cache data pointer
      Cache = NULL;
    }

    const UTL_PROPERTY_PINBASE_INDEXER &GetIndexer() const {
      return Indexer;
    }

    /// Returns a value from the cache if enabled, otherwise calls Read() to read from hardware.
    /** If the Read method does't exist, it returns the initial value. */
    virtual void Get(const utl_IPinML& pins, Tvalue& value)
    {
      // if has cache return value from it
      if (this->HasCache())
      {
        Tfund* cache = Cache;
        utl_IPinMLIter ipin;
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          *ivalue = cache[Indexer.GetPinInstance(*ipin)];
      }

      // if no cache and read available return value from hardware
      else if (this->HasRead()) {
        // check if the property is supported in sequences
        UTL_PROPERTY_MANAGER* propman = this->GetDriver()->GetPropertyManager();
        if (propman->InvalidContext(this))
            return;
        this->Read(pins, value);
      }

      // if no cache and no read return initial value
      else {
        utl_IPinMLIter ipin;
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ++ipin)
          *ivalue = InitValue;
      }
    }

    /// Retrieves the cache for the given instance if it's enabled, otherwise returns the initial value.
    virtual Tenum GetCache(int instance) const
    {
      // if has cache return value from it
      if (this->HasCache())
        return (Tenum)(Cache[instance]);
    
      // if no cache return init value
      return InitValue;
    }
  
    /// Returns the cache dirty flags if the cache is enabled, otherwise returns false.
    virtual void GetCacheDirty(const utl_IPinML& pins, UTL::BoolM1D& dirty)
    {
      // make cahce not dirty
      dirty = false;

      // if has cache
      if (this->HasCache())
      {
        // store cache dirty info
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          dirty[(*ipin).GetSite()][(*ipin).GetPinIndex()] = CacheDirty[Indexer.GetPinInstance(*ipin)];
      }
    }
    typedef UTL_PROPERTY_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_GetCacheDirtyIPinBoolM; // Redefine implementer of GetCacheDirty as self

    /// Returns the initial value
    Tenum GetInitValue() const
    { 
      return InitValue; 
    }

    /// Returns the value from the cache (if enabled) and detects if it's scalar.
    /** True is returned if the values are the same for the given pins and sites.
        If the cache is not enabled, the Read method is used to obtain the value.*/
    virtual bool GetScalar(const utl_IPinML& pins, Tvalue& value)
    {
      // check size
      if (value.GetSize() > 0)
      {
        // report error
      }

      // assume not scalar
      bool scalar = false;

      // if has cache
      if (this->HasCache())
      {
        // check for scalar
        scalar = true;
        bool first = true;
        Tfund first_value(0);
        Tfund* cache = Cache;
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
          // if first value save it
          if (first)
          {
            first_value = cache[Indexer.GetPinInstance(*ipin)];
            first = false;
          }

          // check value against first
          else if (cache[Indexer.GetPinInstance(*ipin)] != first_value)
          {
            scalar = false;
            break;
          }
        }
  
  		if (first) 
        {
          // This means the loop is empty, i.e. IPinML has a resource for
          // this driver, but not in the active sites. Let's return a
          // value the driver could iterate through and force it to do so
          // by saying it's not a scalar. This way the driver will just exit
          // the pin iterator loop and do nothing. 	
          value.Resize(pins.GetNumPins(), InitValue, UTL::SV_CONTENT_LOSE);
          return false;  
        }    

        // if scalar
        if (scalar)
        {
          // create new scalar structured variable
          Tvalue scalar_value(pins.GetNumPins(), (Tenum)first_value);
          value.LoadedSitesAssign(scalar_value);
        }
  
        // if not scalar
        else
        {
          // resize value
          value.Resize(pins.GetNumPins());

          // assign value
          Tfund* cache = Cache;
          utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
            *ivalue = cache[Indexer.GetPinInstance(*ipin)];
        }
      }

      // if no cache read from hardware
      else
      {
        // resize value
        value.Resize(pins.GetNumPins());

        // read from hardware
        this->Read(pins, value);
      }

      // return true if scalar
      return scalar;
    }

    /// Returns a textual representation for the value obtained with the Get method.
    virtual UTL::StringS GetText(const utl_IPinML& pins)
    {
      Tvalue value(pins.GetNumPins()); 
      Get(pins, (Tvalue&)value); 
      return value.GetText(); 
    }
    typedef UTL_PROPERTY_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_GetTextIPin; // Redefine implementer of GetText as self

    /// Initializes the cache with the initial value and sets the dirty flags.
    virtual void InitializeCache(const int instance = -1)
    {
      // if has cache
      if (this->HasCache())
      {
				// if entire cache
				if (instance == -1)
				{
					// copy init value
					for (short j = 0 ; j <= Instances ; j++)
						Cache[j] = InitValue;
			
					// make cache dirty
					for (short i = 0 ; i <= Instances ; i++)
						CacheDirty[i] = true;
				}

				// if single instance (1-based)
				else
				{
					// copy init value
					Cache[instance] = InitValue;

					// make cache dirty
					CacheDirty[instance] = true;
				}
      }
    }
    typedef UTL_PROPERTY_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_InitCacheI; // Redefine implementer of InitCache as self

    /// Initializes all the cache with the given value.
    virtual void InitializeAllCache(const Tfund value)
    {
      // if has cache
      if (this->HasCache())
      {
                                // set value
                                for (short j = 0 ; j <= Instances ; j++)
                                        Cache[j] = value;
                
                                // make cache dirty
                                for (short i = 0 ; i <= Instances ; i++)
                                        CacheDirty[i] = true;
      }
    }

    /// Returns true only if the cache is enabled, it's not dirty, the specified value is equal to it, and a sequence is not being recorded.
    virtual bool IsRedundant(int instance, const Tfund& value) const
      {
        // if data redundant return true
        if (this->HasCache())
          if (!CacheDirty[instance])
//            if (this->GetDriver()->GetPropertyManager()->GetDriverCallRedundancyCheck())
              if (value == Cache[instance])
                if(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() == false)
                return true;

        // otherwise return false
              return false;
      }

    /// Restores the cache to the specified value. It's intended for use by the stored states manager.
    virtual void RestoreCache(const Tcache& cache)
    {
      // save value
      for (short i = 0 ; i <= Instances ; i++)
        Cache[i] = (Tfund)(cache[i]);
    }

    /// Saves the value into the cache if it's enabled and clears the dirty flags.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
  	virtual void SetCache(const utl_IPinML& pins, const Tvalue& value)
    {
      // if has cache
      if (this->HasCache())
      {
        // if open stored state
        UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
        UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
        if (type != UTL_STORED_STATE_UNKNOWN)
        {
          if (type != UTL_STORED_STATE_ORIGINAL)
          {
            // report error if invalid stored state type
            if (!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
                (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL)))
            {
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	          return;
    	    }

            // create cache updates for both the original and the new value
	        utl_IPinMLIter ipin;
    	    utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
            for (ipin = pins.Begin() ; !ipin.End() ; ++ipin)
            {
              int instance = Indexer.GetPinInstance(*ipin);
          	  ssm->RegisterCacheOriginal(*this, instance, Cache[instance]);
              ssm->RegisterCacheUpdate(*this, instance, (const Tfund&)(*ivalue));
            }
      	  }
          else
		  {
            // create cache updates only for the original
	        utl_IPinMLIter ipin;
            for (ipin = pins.Begin() ; !ipin.End() ; ++ipin)
            {
              int instance = Indexer.GetPinInstance(*ipin);
          	  ssm->RegisterCacheOriginal(*this, instance, Cache[instance]);
            }
          }  
        }

        // Save value. It must be separate from the cache update above to ensure 
        // shared pins are handled properly, i.e. we can't put the new value
        // into the cache until cache updates are produced for all instances.
        utl_IPinMLIter ipin;
        utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
          int instance = Indexer.GetPinInstance(*ipin);
          Cache[instance] = (const Tfund&)(*ivalue);
          CacheDirty[instance] = false;
        }  
      }
    }
  
    /// Saves the value for the given instance into the cache if it's enabled and clears the dirty flag.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
    virtual void SetCache(int instance, const Tfund value)
    {
      // if has cache
      if (this->HasCache())
      {
        // if open stored state
        UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
        UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
        if (type != UTL_STORED_STATE_UNKNOWN)
        {
          if (type != UTL_STORED_STATE_ORIGINAL)
          {
            // report error if invalid stored state type
            if (!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
                (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL)))
            {
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return;
            }

            // otherwise register cache update
            ssm->RegisterCacheUpdate(*this, instance, value);
          }  

          // register the original cache value
          ssm->RegisterCacheOriginal(*this, instance, Cache[instance]);
        }

        // save value
        Cache[instance] = value;

          // mark cache as not dirty
          CacheDirty[instance] = false;
      }  
    }

    /// Sets the cache dirty flags for the given pins if the cache is enabled.
    virtual void SetCacheDirty(const utl_IPinML& pins)
    {
      // if has cache
      if (this->HasCache())
      {
        // make cache dirty
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          CacheDirty[Indexer.GetPinInstance(*ipin)] = true;
      }
    }
    typedef UTL_PROPERTY_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_SetCacheDirtyIPin; // Redefine implementer of SetCacheDirty as self

    /// Sets the cache dirty flags for the given instance if the cache is enabled.
    virtual void SetCacheDirty(int instance)
    {
      if (this->HasCache())
        CacheDirty[instance] = true;
    }

    /// Saves the cache into the current stored state or it reports an error if there is no open stored state.
    /** This method is in support of stored states local to the instrument. 
        The property description needs to have the corresponding bit set, otherwise
        an error will be reported to indicate that the property does not support
        local stored states. */
    virtual void StoreCache()
    {
      // report error if there is an open stored state
      UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
      if (ssm->GetOpenStoredStateID() == UTL_INVALID_STORED_STATE)
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No opened stored state", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return;
      }

      // report error if inconsistent stored state type
      UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
      if (type != UTL_STORED_STATE_ORIGINAL &&
      		(!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
            (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL))))
      {
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in stored states", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return;
      }

      // otherwise register cache update
      ssm->RegisterCacheUpdate(*this, (const Tcache&)Cache);
    }

  private:
    // Cache for the property
    Tfund* Cache;

    // Initialization value
    Tenum InitValue;

    // # of instances
    int Instances;

    // Cache dirty flag
    bool* CacheDirty;

	const UTL_PROPERTY_PINBASE_INDEXER &Indexer;
};


/// Base property class for M1D values and pin-based properties with muxed cache.
/** The cache is per group of resource instances. There is a cache dirty flag for each instance. */
template <typename Tvalue, typename Tcache, typename Tvalid, typename Tfund, typename Tenum>
class UTL_PROPERTY_MUX_PM1D : public UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid>
// Tvalue   M1D (also used  constraints)
// Tcache   S1D
// Tvalid   M   (hardware type validation)
// Tfund    f   (cache)
// Tenum    enum type
{
  protected:
// @cond INTERNAL
    static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
// @endcond
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to support. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode an ddivided by the number of mux paths per channel. */
    UTL_PROPERTY_MUX_PM1D (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, 
                       UTL_PROPERTY_DESCRIPTION description, int instance_num, Tenum init, 
					   unsigned mux_paths_num) :
        UTL_PROPERTY_PIN_BASE<Tvalue, Tvalid>(property_id, value_type, description), 
        InitValue(init), Instances(instance_num/mux_paths_num), 
        CacheDirty(0), MuxPathsNum(mux_paths_num)
    {
      // null cache data pointer
      Cache = NULL;

      // if has cache
      if (this->HasCache())
      {
		if ( IsIMA() )
		{
			int	numTestHeads = GetIMATestheadCount();
			//	printf( "\t#####  Instances %5d : num heads %d : reset instances to ", Instances, numTestHeads );
			if ( numTestHeads > 1 )
			{
				Instances *= numTestHeads;		//	expand the number of resources for all heads
			}
			//	printf( "%d\n", Instances );
		}
		else 
		{
		    Instances *= UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
		}

        // allocate cache data
        Cache = new Tfund[Instances+1];
    
        // allocate cache dirty data
        CacheDirty = new bool[Instances+1];
    
        // initializes cache
        InitializeCache();
      }
    }

    /// Destructor - deletes the allocated memory if the cache is enabled.
    ~UTL_PROPERTY_MUX_PM1D()
    {
      // if has cache
      if (this->HasCache())
      {
        // free cache data
        if (Cache)
          delete [] Cache;

        // free cache dirty data
        if (CacheDirty)
          delete [] CacheDirty;
      }

      // null cache data pointer
      Cache = NULL;
    }

    const unsigned GetMuxPathsNum() const {
      return MuxPathsNum;
    }

    /// Returns a value from the cache if enabled, otherwise calls Read() to read from hardware.
    /** If the Read method does't exist, it returns the initial value. */
    virtual void Get(const utl_IPinML& pins, Tvalue& value)
    {
      // if has cache return value from it
      if (this->HasCache())
      {
        Tfund* cache = Cache;
        utl_IPinMLIter ipin;
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          *ivalue = cache[(*ipin).GetInstance() / MuxPathsNum];
      }

      // if no cache and read available return value from hardware
      else if (this->HasRead()) {
        // check if the property is supported in sequences
        UTL_PROPERTY_MANAGER* propman = this->GetDriver()->GetPropertyManager();
        if (propman->InvalidContext(this))
            return;
        this->Read(pins, value);
      }

      // if no cache and no read return initial value
      else {
        utl_IPinMLIter ipin;
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ++ipin)
          *ivalue = InitValue;
      }
    }

    /// Retrieves the cache for the given instance if it's enabled, otherwise returns the initial value.
    virtual Tenum GetCache(int instance) const
    {
      // if has cache return value from it
      if (this->HasCache())
        return (Tenum)(Cache[instance / MuxPathsNum]);
    
      // if no cache return init value
      return InitValue;
    }
  
    /// Returns the cache dirty flags if the cache is enabled, otherwise returns false.
    virtual void GetCacheDirty(const utl_IPinML& pins, UTL::BoolM1D& dirty)
    {
      // make cahce not dirty
      dirty = false;

      // if has cache
      if (this->HasCache())
      {
        // store cache dirty info
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          dirty[(*ipin).GetSite()][(*ipin).GetPinIndex()] = CacheDirty[(*ipin).GetInstance() / MuxPathsNum];
      }
    }
    typedef UTL_PROPERTY_MUX_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_GetCacheDirtyIPinBoolM; // Redefine implementer of GetCacheDirty as self

    /// Returns the initial value
    Tenum GetInitValue() const
    { 
      return InitValue; 
    }

    /// Returns the value from the cache (if enabled) and detects if it's scalar.
    /** True is returned if the values are the same for the given pins and sites.
        If the cache is not enabled, the Read method is used to obtain the value.*/
    virtual bool GetScalar(const utl_IPinML& pins, Tvalue& value)
    {
      // check size
      if (value.GetSize() > 0)
      {
        // report error
      }

      // assume not scalar
      bool scalar = false;

      // if has cache
      if (this->HasCache())
      {
        // check for scalar
        scalar = true;
        bool first = true;
        Tfund first_value(0);
        Tfund* cache = Cache;
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
          // if first value save it
          if (first)
          {
            first_value = cache[(*ipin).GetInstance() / MuxPathsNum];
            first = false;
          }

          // check value against first
          else if (cache[(*ipin).GetInstance() / MuxPathsNum] != first_value)
          {
            scalar = false;
            break;
          }
        }
  
  		if (first) 
        {
          // This means the loop is empty, i.e. IPinML has a resource for
          // this driver, but not in the active sites. Let's return a
          // value the driver could iterate through and force it to do so
          // by saying it's not a scalar. This way the driver will just exit
          // the pin iterator loop and do nothing. 	
          value.Resize(pins.GetNumPins(), InitValue, UTL::SV_CONTENT_LOSE);
          return false;  
        }    

        // if scalar
        if (scalar)
        {
          // create new scalar structured variable
          Tvalue scalar_value(pins.GetNumPins(), (Tenum)first_value);
          value.LoadedSitesAssign(scalar_value);
        }
  
        // if not scalar
        else
        {
          // resize value
          value.Resize(pins.GetNumPins());

          // assign value
          Tfund* cache = Cache;
          utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
            *ivalue = cache[(*ipin).GetInstance() / MuxPathsNum];
        }
      }

      // if no cache read from hardware
      else
      {
        // resize value
        value.Resize(pins.GetNumPins());

        // read from hardware
        this->Read(pins, value);
      }

      // return true if scalar
      return scalar;
    }

    /// Returns a textual representation for the value obtained with the Get method.
    virtual UTL::StringS GetText(const utl_IPinML& pins)
    {
      Tvalue value(pins.GetNumPins()); 
      Get(pins, (Tvalue&)value); 
      return value.GetText(); 
    }
    typedef UTL_PROPERTY_MUX_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_GetTextIPin; // Redefine implementer of GetText as self

    /// Initializes the cache with the initial value and sets the dirty flags.
    virtual void InitializeCache(const int instance = -1)
    {
      // if has cache
      if (this->HasCache())
      {
				// if entire cache
				if (instance == -1)
				{
					// copy init value
					for (short j = 0 ; j <= Instances ; ++j)
					{
						Cache[j] = InitValue;
						CacheDirty[j] = true;
                    }
				}

				// if single instance (1-based)
				else
				{
					// copy init value
					int inst = instance / MuxPathsNum; 
					Cache[inst] = InitValue;

					// make cache dirty
					CacheDirty[inst] = true;
				}
      }
    }
    typedef UTL_PROPERTY_MUX_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_InitCacheI; // Redefine implementer of InitCache as self

    /// Initializes all the cache with the given value.
    virtual void InitializeAllCache(const Tfund value)
    {
      // if has cache
      if (this->HasCache())
      {
        // set value
        for (short j = 0 ; j <= Instances ; ++j)
        {
                Cache[j] = value;
                CacheDirty[j] = true;
        }        
}
    }

    /// Returns true only if the cache is enabled, it's not dirty, the specified value is equal to it, and a sequence is not being recorded.
    virtual bool IsRedundant(int instance, const Tfund& value) const
      {
        // if data redundant return true
        if (this->HasCache())
          if (!CacheDirty[instance /= MuxPathsNum])
//            if (this->GetDriver()->GetPropertyManager()->GetDriverCallRedundancyCheck())
              if (value == Cache[instance])
                if(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() == false)
                  return true;

        // otherwise return false
              return false;
      }

    /// Restores the cache to the specified value. It's intended for use by the stored states manager.
    virtual void RestoreCache(const Tcache& cache)
    {
      // save value
      for (short i = 0 ; i <= Instances ; ++i)
        Cache[i] = (Tfund)(cache[i]);
    }

    /// Saves the value into the cache if it's enabled and clears the dirty flags.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
  	virtual void SetCache(const utl_IPinML& pins, const Tvalue& value)
    {
      // if has cache
      if (this->HasCache())
      {
        // if open stored state
        UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
        UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
        if (type != UTL_STORED_STATE_UNKNOWN)
        {
          if (type != UTL_STORED_STATE_ORIGINAL)
          {
            // report error if invalid stored state type
            if (!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
                (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL)))
            {
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	          return;
    	    }

            // create cache updates for both the original and the new value
	        utl_IPinMLIter ipin;
    	    utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
            for (ipin = pins.Begin() ; !ipin.End() ; ++ipin)
            {
              int instance = (*ipin).GetInstance();
              int mux_instance = instance / MuxPathsNum;
              ssm->RegisterCacheOriginal(*this, instance, mux_instance, Cache[mux_instance]);
              ssm->RegisterCacheUpdate(*this, instance, mux_instance, (const Tfund&)(*ivalue));
            }
      	  }
          else
		  {
            // create cache updates only for the original
	        utl_IPinMLIter ipin;
            for (ipin = pins.Begin() ; !ipin.End() ; ++ipin)
            {
              int instance = (*ipin).GetInstance();
              int mux_instance = instance / MuxPathsNum;
              ssm->RegisterCacheOriginal(*this, instance, mux_instance, Cache[mux_instance]);
            }
          }  
        }

        // Save value. It must be separate from the cache update above to ensure 
        // shared pins are handled properly, i.e. we can't put the new value
        // into the cache until cache updates are produced for all instances.
        utl_IPinMLIter ipin;
        utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
          int mux_instance = (*ipin).GetInstance() / MuxPathsNum;
          Cache[mux_instance] = (const Tfund&)(*ivalue);
          CacheDirty[mux_instance] = false;
        }  
      }
    }
  
    /// Saves the value for the given instance into the cache if it's enabled and clears the dirty flag.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
    virtual void SetCache(int instance, const Tfund value)
    {
      int mux_instance = instance / MuxPathsNum;
      // if has cache
      if (this->HasCache())
      {
        // if open stored state
        UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
        UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
        if (type != UTL_STORED_STATE_UNKNOWN)
        {
          if (type != UTL_STORED_STATE_ORIGINAL)
          {
            // report error if invalid stored state type
            if (!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
                (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL)))
            {
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return;
            }

            // otherwise register cache update
            ssm->RegisterCacheUpdate(*this, instance, mux_instance, value);
          }  

          // register the original cache value
          ssm->RegisterCacheOriginal(*this, instance, mux_instance, Cache[mux_instance]);
        }

        // save value
        Cache[mux_instance] = value;

        // mark cache as not dirty
        CacheDirty[mux_instance] = false;
      }  
    }

    /// Sets the cache dirty flags for the given pins if the cache is enabled.
    virtual void SetCacheDirty(const utl_IPinML& pins)
    {
      // if has cache
      if (this->HasCache())
      {
        // make cache dirty
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          CacheDirty[(*ipin).GetInstance() / MuxPathsNum] = true;
      }
    }
    typedef UTL_PROPERTY_MUX_PM1D<Tvalue,Tcache,Tvalid,Tfund,Tenum> Impl_SetCacheDirtyIPin; // Redefine implementer of SetCacheDirty as self

    /// Sets the cache dirty flags for the given instance if the cache is enabled.
    virtual void SetCacheDirty(int instance)
    {
      if (this->HasCache())
        CacheDirty[instance / MuxPathsNum] = true;
    }

    /// Saves the cache into the current stored state or it reports an error if there is no open stored state.
    /** This method is in support of stored states local to the instrument. 
        The property description needs to have the corresponding bit set, otherwise
        an error will be reported to indicate that the property does not support
        local stored states. */
    virtual void StoreCache()
    {
      // report error if there is an open stored state
      UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
      if (ssm->GetOpenStoredStateID() == UTL_INVALID_STORED_STATE)
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No opened stored state", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return;
      }

      // report error if inconsistent stored state type
      UTL_STORED_STATE_TYPE type = ssm->GetOpenStoredStateType();
      if (type != UTL_STORED_STATE_ORIGINAL &&
      		(!((this->HasLocalStoredStateSupport() && type == UTL_STORED_STATE_LOCAL && ssm->IsDriverValid(this->GetDriver())) || 
            (this->HasGlobalStoredStateSupport() && type == UTL_STORED_STATE_GLOBAL))))
      {
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in stored states", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return;
      }

      // otherwise register cache update
      ssm->RegisterCacheUpdate(*this, (const Tcache&)Cache);
    }

  private:
    // Cache for the property
    Tfund* Cache;

    // Initialization value
    Tenum InitValue;

    // # of instances
    int Instances;

    // Cache dirty flag
    bool* CacheDirty;

	unsigned MuxPathsNum;
};


/// Base property class for numeric M1D values and pin-based properties with cache.
template <typename Tbase, typename Tvalue, typename Tcache, typename Tvalid, typename Tfund, typename Tenum, typename Tidxer>
class UTL_PROPERTY_NUM_PM1D : public Tbase
// Tvalue   M1D (also for constraints)
// Tcache   S1D
// Tvalid   M   (hardware validation)
// Tfund    f   (constant constraints and single value)
// Tenum    enum type
{
  protected:
// @cond INTERNAL
    static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
// @endcond
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
    UTL_PROPERTY_NUM_PM1D (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, int instance_num, Tfund init,
						   Tidxer idxer) :
        Tbase(property_id, value_type, description, instance_num, init, idxer) 
    {
    }

    /// Validates the value using a GetConstraints method for the given pins. Returns true on success.
    /** For properties that have been registered in the generic driver with a pin 
        type constraint type, the user constraints are superimposed onto the hardware
        constraints obtaind with a GetConstraints method. */
    virtual bool Validate(const utl_IPinML& pins, const Tvalue& value) const
    {
      // Test against pin type constraints if available:
      if (!LtxSoftwareUnitTest && 
          this->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D)
      {
      	UTL_PROPERTY_MANAGER*   propman = this->GetDriver()->GetPropertyManager();
      	UTL::PINTYPE_CONSTRAINT_TYPE cs_type = 
          propman->GetPropertyConstraintType(this->GetID());
        if (cs_type >= 0) // i.e. if a constraint type has been registered
        {
       	  UTL::FloatM cs_min, cs_max;
          if (propman->GetCurrentPins()->GetConstraints(cs_type, 
          												 cs_min, cs_max))
          {                                               
          // Test for scalar value:
          if (value.GetDataConfig() == UTL::SV_SCALAR_S)
          {
            double single_value = value.GetScalarValue();    
            // Test for scalar constraints:
            if (cs_min.GetDataConfig() == UTL::SV_SCALAR_S && 
        	    cs_max.GetDataConfig() == UTL::SV_SCALAR_S) 
            {    
              if (single_value < cs_min.GetScalarValue() ||
                  single_value > cs_max.GetScalarValue())
              {
                this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
                  *(propman->GetCurrentPins()), UTL::NO_SITES, 
                  "Property", this->GetName(), "Value", value, 
                  "Min", cs_min, "Max", cs_max, __FILE__, __LINE__);
                return false;
              }
            }
            else // constraints not scalar  
              if (cs_min > single_value || 
                  cs_max < single_value)
              {
                this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range",
                  *(propman->GetCurrentPins()), UTL::NO_SITES, 
                  "Property", this->GetName(), "Value", value, 
                  "Min", cs_min, "Max", cs_max, __FILE__, __LINE__);
                return false;
              }
          }
          // If not scalars
          else
          {
            Tvalid pvalue(UTL_VOID);
            int pindex = 0;
            for (PinMLIter piter = propman->GetCurrentPins()->Begin(); 
                !piter.End(); ++piter, ++pindex)
              if ((*piter).GetConstraints(cs_type, cs_min, cs_max))
              {
                pvalue = value[pindex];
                if (pvalue < cs_min || pvalue > cs_max)
                {
                    
                    this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", 
                      (*piter), UTL::NO_SITES, "Property", this->GetName(), 
                      "Value", value, "Min", cs_min, "Max", cs_max, __FILE__, __LINE__);
                return false;
              }  
            }
          }
		  // Testing against the pin type constraints is sufficient if the 
          // property doesn't have mode-dependent constraints:
		  if (this->HasConstantConstraints())	
          	return true;
		  }	
        }   
      }	
    
      // if has constant constraints
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental variables
        Tfund mini, maxi;
        GetConstraints(mini, maxi);

        // if single value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tfund single_value = value.GetScalarValue();

          // check value against constraints and return false if not valid
          if (single_value < mini || single_value > maxi)
          {
            this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
              *(UTL_PROPERTY::GetDriver()->GetPropertyManager()->GetCurrentPins()), 
              UTL::NO_SITES, "Property", this->GetName(), "Value", value, 
              "Min", (Tvalid)mini, "Max", (Tvalid)maxi, __FILE__, __LINE__);
            return false;
          }
        }

        // if not single value
        else
        {
          // check value against constraints and return false if not valid
          utl_IPinMLIter ipin;
          utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
            if (*ivalue < mini || *ivalue > maxi)
            {
              this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                (*ipin), "Property", this->GetName(), "Value", value, 
                "Min", (Tvalid)mini, "Max", (Tvalid)maxi, __FILE__, __LINE__);
              return false;
            }
        }
      }

      // if has variable constraints
      else
      {
        // get constraints
        Tvalue mini(value.GetSize()), maxi(value.GetSize());
        GetConstraints(pins, mini, maxi);

        utl_IPinMLIter ipin;
        utl_IRDataM1DIter<ITER_SVTYPE> min_iter((Tvalue&)mini, ipin);
        utl_IRDataM1DIter<ITER_SVTYPE> max_iter((Tvalue&)maxi, ipin);
        // check value against constraints and return false if not valid
        // if single value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tfund single_value = value.GetScalarValue();
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
            if (single_value < *min_iter || single_value > *max_iter)
          	{
            	this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            	UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
            		(*ipin), "Property", this->GetName(), 
            		"Value", value, "Min", mini, "Max", maxi, __FILE__, __LINE__);
            		return false;
          	}
		}
        else
        {
        	utl_IRDataM1DIter<ITER_SVTYPE> ivalue((Tvalue&)value, ipin);
        	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          		if (*ivalue < *min_iter || *ivalue > *max_iter)
          		{
            		this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", 
            			(*ipin), "Property", this->GetName(), 
            			"Value", value, "Min", mini, "Max", maxi, __FILE__, __LINE__);
            		return false;
          		}
        }    
      }

      // if good value
      return true;
    }

    /// Validates the value using the GetConstraints method for the hardware type. 
    /** Returns true on success.
        This method is used for extended validation against instruments that are not
        installed. */
    virtual bool Validate(int hardware_type_id, const Tvalid& value) const
    {
      // get fundamental constraints
      Tfund mini, maxi;
      if (this->HasConstantConstraints())
        GetConstraints(mini, maxi);
      else
        GetConstraints(hardware_type_id, mini, maxi);

      // check value against constraints for each site
      for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)
        if (value[*site] < mini || value[*site] > maxi)
        {
          Tvalue valuesv(1, value);
          this->SetUnitsIfUndefined(valuesv, this->GetUnits());
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL::UTL_VOID, *site, "Property", this->GetName(), "Value", valuesv, "Min", (Tvalid)mini, "Max", (Tvalid)maxi, __FILE__, __LINE__);
          return false;
        }

      // if good value
      return true;
    }

    /// Returns min and max constraint values for the given pins. 
    /** Needs to be implemented in case the constraints are not constant, i.e.
        they are dependent on the mode the instrument is in. */
    virtual void GetConstraints(const utl_IPinML& pins, Tvalue& mini, Tvalue& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values in case the constraints are constant. 
    /** Needs to be implemented in derived properties with constant constraints. */
    virtual void GetConstraints(Tfund& mini, Tfund& maxi) const
    { 
      this->NeedImplementation("GetConstraints(Tfund&, Tfund&)"); 
    }

    /// Returns min and max constraint values for the given hardware type. 
    /** Needs to be implemented in case the constraints are not constant, i.e.
        they are dependent on the mode the instrument is in. 
        This specific method is used for extended validation against instruments
        that are not installed. The widest possible constraints should be returned
        since the instrument mode cannot be known. 
        This method is also required for properties that have been registered 
        in the generic driver with a pin type constraint type (e.g. VI force
        and measure ranges, digital Voh, Vol, etc. levels). The system uses
        it to determine the default pin type constraints. */
    virtual void GetConstraints(int hardware_type_id, Tfund& mini, Tfund& maxi) const
    { 
      this->NeedImplementation("GetConstraints(int, Tfund&, Tfund&)"); 
    }

protected:
  typedef Tfund TFund;
};



/// Base property class for structure and pin-based properties without cache.
class UTL_PROPERTY_STRUCT_PINML : public UTL_PROPERTY_PIN_BASE<UTL_GENERIC_STRUCT, UTL_GENERIC_STRUCT>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_STRUCT_PINML (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PIN_BASE<UTL_GENERIC_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, description) 
    {
    }

    /// Validates the structure against the constraints for a given hardware type. Needs to be implemented in derived classes.
    /** This method is called for one pin/hardware type at a time and the pin_index
        argument should be used to index the arrays in the structure (if any). */
    virtual bool Validate(int hardware_type_id, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      return this->NeedImplementation("Validate(int hardware_type_id, int pin_index, const UTL_GENERIC_STRUCT& value)");
    }

    /// Validates the structure against the constraints for the given pins. Needs to be implemented in derived classes.
    using UTL_PROPERTY_PIN_BASE<UTL_GENERIC_STRUCT, UTL_GENERIC_STRUCT>::Validate;
};

/// Base property class for an int value and pin-based properties without cache.
class UTL_PROPERTY_INT_PINML : public UTL_PROPERTY_PIN_BASE<int, int>
{
  public:
    /// Constructor - saves the arguments.
  	UTL_PROPERTY_INT_PINML (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_PIN_BASE<int, int> (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML, description) 
    {
    }

    /// Validates the value against the constraints for a given hardware type. Needs to be implemented in derived classes.
    /** The pin_index argument should be ignored.. */
    virtual bool Validate(int hardware_type_id, int pin_index, const int& value) const
    {
      return this->NeedImplementation("Validate(int hardware_type_id, int pin_index, const int& value)");
    }

    /// Validates the value against the constraints for the given pins. Needs to be implemented in derived classes.
    using UTL_PROPERTY_PIN_BASE<int, int>::Validate;
};



/// Base property class for BoolM1D values and pin-based properties with cache.
class UTL_PROPERTY_BOOL_PM1D : public UTL_PROPERTY_PM1D<UTL::BoolM1D, UTL::BoolS1D, UTL::BoolM, bool, bool>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
  	UTL_PROPERTY_BOOL_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, bool init,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_PM1D<UTL::BoolM1D, UTL::BoolS1D, UTL::BoolM, bool, bool> (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D, description, instance_num, init, idxer) 
    {
    }
};

/// Base property class for BoolM1D values and pin-based properties with multiplexed cache.
class UTL_PROPERTY_BOOL_MUX_PM1D : public UTL_PROPERTY_MUX_PM1D<UTL::BoolM1D, UTL::BoolS1D, UTL::BoolM, bool, bool>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
  	UTL_PROPERTY_BOOL_MUX_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, bool init,
							    unsigned mux_paths_num) :
    UTL_PROPERTY_MUX_PM1D<UTL::BoolM1D, UTL::BoolS1D, UTL::BoolM, bool, bool> (
        property_id, UTL_PROPERTY_VALUE_BOOL_PM1D, description, instance_num, init, mux_paths_num) 
    {
    }
};

/// Base property class for StringM1D values and pin-based properties with cache.
class UTL_PROPERTY_STRING_PM1D : public UTL_PROPERTY_PM1D<UTL::StringM1D, UTL::StringS1D, UTL::StringM, UTL::StringS, UTL::StringS>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
  	UTL_PROPERTY_STRING_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, UTL::StringS init,
							  const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_PM1D<UTL::StringM1D, UTL::StringS1D, UTL::StringM, UTL::StringS, UTL::StringS> (property_id, UTL_PROPERTY_VALUE_STRING_PM1D, description, instance_num, init, idxer) 
    {
    }
};

/// Base property class for StringM1D values and pin-based properties with multiplexed cache.
class UTL_PROPERTY_STRING_MUX_PM1D : public UTL_PROPERTY_MUX_PM1D<UTL::StringM1D, UTL::StringS1D, UTL::StringM, UTL::StringS, UTL::StringS>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
  	UTL_PROPERTY_STRING_MUX_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, UTL::StringS init,
							     unsigned mux_paths_num) :
    UTL_PROPERTY_MUX_PM1D<UTL::StringM1D, UTL::StringS1D, UTL::StringM, UTL::StringS, UTL::StringS> (
        property_id, UTL_PROPERTY_VALUE_STRING_PM1D, description, instance_num, init, mux_paths_num) 
    {
    }
};

/// Base property template class for EnumM1D values and pin-based properties with cache.
template <typename Tbase, typename Tenum, typename Tindexer>
class UTL_PROPERTY_ENUM_BASE_PM1D : public Tbase
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
    UTL_PROPERTY_ENUM_BASE_PM1D(int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, Tenum init,
							Tindexer idxer, std::vector<Tenum> const &constraints) :
      Tbase (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, description, instance_num, init, idxer),
      Constraints(constraints) {
    }

    /// Adds a valid value as a constraint.
    void AddConstraint(Tenum value)
    {
      Constraints.push_back(value);
    }

    /// Validates using the valid values added with AddConstraint. Returns true on success.
    bool Validate(const utl_IPinML& pins, const UTL::EnumM1D<Tenum>& value) const
    {
      // check constant constraints flag
      if (this->HasConstantConstraints())
      {
        // report error if empty list
        if (Constraints.size() == 0)
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Empty list of constraints", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // if scalar value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tenum single_value = value.GetScalarValue();

          // check value against list and return false if not found
          bool found = false;
          typename std::vector<Tenum>::const_iterator iconstraints;
          for (iconstraints = Constraints.begin() ; iconstraints!= Constraints.end() ; iconstraints++)
            if (*iconstraints == single_value)
            {
              found = true;
              break;
            }
          if (!found)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return false;
          }
        }

        // if not scalar value
        else
        {
          // loop pins
          utl_IPinMLIter ipin;
          utl_IRWEnumM1DIter ivalue((UTL::EnumM1D<Tenum>&)value, ipin);
          for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
          {
            // check value against list and return false if not found
            bool found = false;
            typename std::vector<Tenum>::const_iterator iconstraints;
            for (iconstraints = Constraints.begin() ; iconstraints!= Constraints.end() ; iconstraints++)
              if (*iconstraints == *ivalue)
              {
                found = true;
                break;
              }
            if (!found)
            {
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return false;
            }
          }
        }
      }
      else
      {
        this->NeedImplementation("Validate");
        return false;
      }

      return true;
    }

    /// Validates using the valid values added with AddConstraint - extended validation version. Returns true on success.
    bool Validate(int hardware_type_id, const UTL::EnumM<Tenum>& value) const
    {
      // check value against list for each site
      for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)
      {
        bool found = false;
        typename std::vector<Tenum>::const_iterator iconstraints;
        for (iconstraints = Constraints.begin() ; iconstraints!= Constraints.end() ; iconstraints++)
          if (*iconstraints == value[*site])
          {
            found = true;
            break;
          }
        if (!found)
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL::UTL_VOID, *site, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }
      }

      // if good value
      return true;
    }

  private:
    std::vector <Tenum> Constraints;
};


template <typename Tenum>
class UTL_PROPERTY_ENUM_PM1D : public UTL_PROPERTY_ENUM_BASE_PM1D<UTL_PROPERTY_PM1D<UTL::EnumM1D<Tenum>, UTL::EnumS1D<Tenum>, UTL::EnumM<Tenum>, int, Tenum>, Tenum, const UTL_PROPERTY_PINBASE_INDEXER &>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
    UTL_PROPERTY_ENUM_PM1D(int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, Tenum init,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(),
							std::vector<Tenum> const &constraints = std::vector<Tenum>()) :
      UTL_PROPERTY_ENUM_BASE_PM1D<UTL_PROPERTY_PM1D<UTL::EnumM1D<Tenum>, UTL::EnumS1D<Tenum>, UTL::EnumM<Tenum>, int, Tenum>, Tenum, const UTL_PROPERTY_PINBASE_INDEXER &> (
            property_id, description, instance_num, init, idxer, constraints)
    {
    }
};


template <typename Tenum>
class UTL_PROPERTY_ENUM_MUX_PM1D : public UTL_PROPERTY_ENUM_BASE_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::EnumM1D<Tenum>, UTL::EnumS1D<Tenum>, UTL::EnumM<Tenum>, int, Tenum>, Tenum, unsigned>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
    UTL_PROPERTY_ENUM_MUX_PM1D(int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, Tenum init,
							unsigned mux_paths_num, std::vector<Tenum> const &constraints = std::vector<Tenum>()) :
      UTL_PROPERTY_ENUM_BASE_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::EnumM1D<Tenum>, UTL::EnumS1D<Tenum>, UTL::EnumM<Tenum>, int, Tenum>, Tenum, unsigned> (
            property_id, description, instance_num, init, mux_paths_num, constraints)
    {
    }
};


/// Base property class for IntM1D values and pin-based properties with cache.
class UTL_PROPERTY_INT_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int>,
                                                           UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int,
                                                           const UTL_PROPERTY_PINBASE_INDEXER &>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
  	UTL_PROPERTY_INT_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, int init,
						   const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int>, 
                          UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int, const UTL_PROPERTY_PINBASE_INDEXER &> (
                              property_id, UTL_PROPERTY_VALUE_INT_PM1D, description, instance_num, init, idxer) 
    {
    }
};


/// Base property class for IntM1D values and pin-based properties with multiplexed cache.
class UTL_PROPERTY_INT_MUX_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int>,
                                                           UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int, unsigned>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
  	UTL_PROPERTY_INT_MUX_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, int init,
						       unsigned mux_paths_num) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int>, 
                          UTL::IntM1D, UTL::IntS1D, UTL::IntM, int, int, unsigned> (
                              property_id, UTL_PROPERTY_VALUE_INT_PM1D, description, instance_num, init, mux_paths_num) 
    {
    }
};


/// Base property class for UnsignedM1D values and pin-based properties with cache.
class UTL_PROPERTY_UNSIGNED_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned>,
                                                                UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned,
                                                                const UTL_PROPERTY_PINBASE_INDEXER &>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
  	UTL_PROPERTY_UNSIGNED_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned int init,
								const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned int, unsigned int>, 
                          UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned,
                          const UTL_PROPERTY_PINBASE_INDEXER &> (
                            property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, description, instance_num, init, idxer) 
    {
    }
};


/// Base property class for UnsignedM1D values and pin-based properties with multiplexed cache.
class UTL_PROPERTY_UNSIGNED_MUX_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned>,
                                                                UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned,
                                                                unsigned>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
  	UTL_PROPERTY_UNSIGNED_MUX_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned int init,
								    unsigned mux_paths_num) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned int, unsigned int>, 
                          UTL::UnsignedM1D, UTL::UnsignedS1D, UTL::UnsignedM, unsigned, unsigned, unsigned> (
                             property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, description, instance_num, init, mux_paths_num) 
    {
    }
};


/// Base property class for FloatM1D values and pin-based properties with cache.
class UTL_PROPERTY_FLOAT_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>,
                                                             UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double,
                                                             const UTL_PROPERTY_PINBASE_INDEXER &>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode. */
  	UTL_PROPERTY_FLOAT_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, double init,
							 const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>,
                          UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double,
                          const UTL_PROPERTY_PINBASE_INDEXER &> (
                          property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D, description, instance_num, init, idxer) 
    {
    }
};

/// Base property class for FloatM1D values and pin-based properties with multiplexed cache.
class UTL_PROPERTY_FLOAT_MUX_PM1D : public UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>,
                                                             UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double, unsigned>
{
  public:
    /// Constructor - saves the arguments and it allocates and initializes the cache (if enabled) with the init value.
    /** The instance_num argument indicates the number of resource instances (channels)
        the cache needs to hold. In reality the cache size is multiplied by the number of
        IMA cages in MIMA mode and divided by mux_paths_num. */
  	UTL_PROPERTY_FLOAT_MUX_PM1D (int property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, double init,
							     unsigned mux_paths_num) :
    UTL_PROPERTY_NUM_PM1D<UTL_PROPERTY_MUX_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>,
                          UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double, unsigned> (
                          property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D, description, instance_num, init, mux_paths_num) 
    {
    }
};

