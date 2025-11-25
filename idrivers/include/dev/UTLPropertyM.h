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
    @brief Property base classes for M-type values 
    @ingroup Drivers */

#include "dev/UTLProperty.h"
#include "dev/UTLStoredStatesManager.h"
#include "dev/UTLDelayManager.h"
#include "dev/UTLDriverCommon.h"
#include "dev/UTLProperty.h"
#include "dev/UTLCacheUpdate.h"
#include "dev/UnisonResourceManager.h"
#include "dev/PinSupport.h"


/// Base property class for numeric M-type values without cache.
template <typename Tvalue, typename Tconstr, typename Tinit>
class UTL_PROPERTY_NUM_M_BASIC : public UTL_PROPERTY_BASIC<Tvalue>
// Tvalue  M/M1D/M2D
// Tconstr M
// Tinit   f
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_NUM_M_BASIC (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<Tvalue> (property_id, value_type, description) 
    {
    }

    /// Validates the value using the GetConstraints method. Returns true on success.
    virtual bool Validate(const Tvalue& value) const
    {
      // check for constant constraints
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental variables
        Tinit mini, maxi;
        GetConstraints(mini, maxi);

        // if single value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tinit single_value = value.GetScalarValue();

          // check value against constraints and return false if not valid
          if (single_value < mini || single_value > maxi)
          {
            Tvalue valuesv; valuesv = single_value;
            this->SetUnitsIfUndefined(valuesv, this->GetUnits());
            Tvalue minisv; minisv = mini;
            Tvalue maxisv; maxisv = maxi;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", valuesv, "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
            return false;
          }
        }

        // if not single value
        else
        {
          // check each value per site against constraints and return false if not valid
          for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)  
            if (value[*site] < mini || value[*site] > maxi)
            {
              Tvalue minisv; minisv = mini;
              Tvalue maxisv; maxisv = maxi;
              this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value[*site], "Min", minisv, "Max", maxisv, 
                              __FILE__, __LINE__);
              return false;
            }
        }
      }
      else
      {
        // get constraints as structured variables
        Tconstr mini, maxi;
        GetConstraints(mini, maxi);

        // check each value per site against constraints and return false if not valid
        for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)  
          if (value[*site] < mini[*site] || value[*site] > maxi[*site])
          {
            this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, *site, "Property", this->GetName(), "Value", value[*site], "Min", mini, "Max", maxi, __FILE__, __LINE__);
            return false;
          }
      }

      // if good value
      return true;
    }

    /// Returns min and max constraint values as structured variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tconstr& mini, Tconstr& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values as fundamental variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tinit& mini, Tinit& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }
};


/// Base property class for M-type values with cache
template <typename Tvalue, typename Tinit>
class UTL_PROPERTY_M : public UTL_PROPERTY_BASIC<Tvalue>
// Tvalue M/M1D/M2D
// Tinit  f
{
  public:
  
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_M (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, Tinit init) :
    UTL_PROPERTY_BASIC<Tvalue>(property_id, value_type, description), InitValue(init)
    {
      if (this->HasCache())
      {
        if (this->HasConcurrentCache())
        {
          // allocate cache -- Cache[0] holds end of sections value
          Cache = new Tvalue[UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1];
          CacheDirty = new UTL::BoolM[UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1];
        }
        else
        {
          Cache = new Tvalue[1];            // Intentionally allocated array of size 1, so as destructor can use the delete [] operator
          CacheDirty = new UTL::BoolM[1];   // Intentionally allocated array of size 1, so as destructor can use the delete [] operator
        }
      }
      // just init cache
      InitializeCache();
    }

    /// Destructor
    virtual ~UTL_PROPERTY_M()
    {
      if ( this->HasCache() )
      {
        if (Cache)
        {
          delete[] Cache;
          Cache = 0;
        }
        if (CacheDirty)
        {
          delete[] CacheDirty;
          CacheDirty = 0;
        }
      }
    }

    /// Returns a value from the cache if enabled, otherwise calls Read() to read from hardware.
    /** If the Read method does't exist, it returns the initial value. */
    virtual void Get(Tvalue& value)
    {
      // if has cache and it's not dirty or it's dirty but no read return value from cache
      if (this->HasCache())
        value = Cache[getSectionNum()];

      // if has read return value from hardware
      else if (this->HasRead()) {
        // check if the property is supported in sequences
        UTL_PROPERTY_MANAGER* propman = this->GetDriver()->GetPropertyManager();
        if (propman->InvalidContext(this))
          return;
        this->Read(value);
      }

      // if no cache and no read return init value
      else
        value = InitValue;
    }

    /// Retrieves the cache for a particular site if the cache is enabled, otherwise returns the initial value.
    virtual Tinit GetCache(UTL::SITE site)
    {
      // if has cache return value from it
      if (this->HasCache())
        return (Tinit) (Cache[getSectionNum()][site]);

      // otherwise return init value
      return InitValue;
    }
  
    /// Returns the cache dirty flags if the cache is enabled, otherwise returns false.
    virtual void GetCacheDirty(UTL::BoolM& dirty)
    {
      // make cache not dirty
      dirty = false;

      // if has cache return dirty flag
      if (this->HasCache())
        dirty = CacheDirty[getSectionNum()];
    }
    typedef UTL_PROPERTY_M<Tvalue,Tinit> Impl_GetCacheDirtyBoolM; // Redefine implementer of GetCacheDirty as self

    /// Initializes the cache with the initial value.
    virtual void InitializeCache(const int instance = -1)
    {
      // if has cache
      if (this->HasCache())
      {
        // copy init value
        Cache[0] = InitValue;

        // make cache dirty
        CacheDirty[0] = true;

        if (this->HasConcurrentCache()) 
        {
          for (int i = 1; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1; ++i) 
          {
            Cache[i] = InitValue;
            CacheDirty[i] = true;
          }
        }
      }
    }
    typedef UTL_PROPERTY_M<Tvalue,Tinit> Impl_InitCacheI; // Redefine implementer of InitCache as self

    /// Initializes the concurrent test section caches with current cache value (section 0).
    virtual void InitConcurrentPropertyCache( void )
    {
      Tvalue value_0 = Cache[0];
      UTL::BoolM cache_dirty_0 = CacheDirty[0];
      for (int i = 1; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1; ++i) 
      {
        Cache[i] = value_0;
        CacheDirty[i] = cache_dirty_0;
      }
    }
    typedef UTL_PROPERTY_M<Tvalue,Tinit> Impl_InitConcPropCacheE; // Redefine implementer of InitConcPropCache as self

    /// Returns true only if the cache is enabled, it's not dirty, the specified value is equal to it, and a sequence is not being recorded.
    virtual bool IsRedundant(const Tvalue& value) const
    {
      // if redundant data return true
      if (this->HasCache()) 
      {
        int sectionNum = getSectionNum();
        if (CacheDirty[sectionNum] == false &&
           UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck())
            if ( value == Cache[sectionNum] )
              if(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() == false)
                return true;
      }
      // otherwise return false
      return false;
    }

    /// Restores the cache to the specified value. It's intended for use by the stored states manager.
    virtual void RestoreCache(const Tvalue& cache)
    {
      // save value
      int sectionNum = getSectionNum();
      Cache[sectionNum] = cache;
      if (sectionNum != 0)
      {
        Cache[0] = cache;
      }
    }

    /// Saves the value into the cache if it's enabled and clears the dirty flags.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
    virtual void SetCache(const Tvalue& value)
    {
      // if has cache
      if (this->HasCache())
      {
        int sectionNum = getSectionNum();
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
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return;
            }

            // otherwise register cache update
            ssm->RegisterCacheUpdate(*this, value);
          }  

          // register the original cache value
          ssm->RegisterCacheOriginal(*this, Cache[sectionNum]);
        }

        // save value
        Cache[sectionNum] = value;

        // make cache not dirty
        CacheDirty[sectionNum] = false;

        if (sectionNum != 0)
        {
          Cache[0] = value;
          CacheDirty[0] = false;
        }
      }
    }
  
    /// Saves the value for the given site into the cache if it's enabled and clears the corresponding dirty flag.
    /** If there is a bus sequence open for recording and the property description
        indicates that the property supports global stored states, a cache update
        object (see UTL_CACHE_UPDATE) will be registered with the stored states
        manager (UTL_STORED_STATES_MANAGER), otherwise an error will be reported
        to indicate that the property does not support global stored states. 
        Typically properties whose Write method needs to read from the hardware
        cannot support such bus sequences. */ 
    virtual void SetCache(UTL::SITE site, const Tinit& value)
    {
      // if has cache
      if (this->HasCache())
      {
        int sectionNum = getSectionNum();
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
              UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Property not supported in bus sequences", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
              return;
            }

            // otherwise register cache update
            ssm->RegisterCacheUpdate(*this, site, value);
          }  

          // register the original cache value
          ssm->RegisterCacheOriginal(*this, site, (const Tinit&)Cache[sectionNum][site]);
        }

        // save value
        Cache[sectionNum][site] = value;

        // make cache not dirty
        CacheDirty[sectionNum][site] = false;

        if (sectionNum != 0)
        {
          Cache[0][site] = value;
          CacheDirty[0][site] = false;
        }
      }
    }

    /// Sets the cache dirty flags if the cache is enabled.
    virtual void SetCacheDirty()
    {
      // if has cache make it dirty
      if (this->HasCache())
      {
        int sectionNum = getSectionNum();
        CacheDirty[sectionNum] = true;
        if (sectionNum != 0)
        {
          CacheDirty[0] = true;
        }
      }
    }
    typedef UTL_PROPERTY_M<Tvalue,Tinit> Impl_SetCacheDirtyE; // Redefine implementer of SetCacheDirty as self

    /// Saves the cache into the current stored state or it reports an error if there is no open stored state.
    /** This method is in support of stored states local to the instrument. 
        The property description needs to have the corresponding bit set, otherwise
        an error will be reported to indicate that the property does not support
        local stored states. */
    virtual void StoreCache()
    {
      // report error if stored state open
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
      ssm->RegisterCacheUpdate(*this, (const Tvalue&) Cache[getSectionNum()]);
    }

  private:
    // Cache for the property
    Tvalue* Cache;

    // Init value
    Tinit InitValue;

    // Cache dirty flag
    UTL::BoolM*  CacheDirty;

    // accessor for system section number
    int getSectionNum( void ) const
    {
      if ( ! this->HasConcurrentCache() ) 
      {
        return 0;
      }
      return (UTL_PROPERTY::GetSectionNum() + 1);
    }
};



/// Base property class for numeric M-type values with cache.
template <typename Tvalue, typename Tconstr, typename Tinit>
class UTL_PROPERTY_NUM_M : public UTL_PROPERTY_M<Tvalue, Tinit>
// Tvalue  M/M1D/M2D
// Tconstr M
// Tinit   f
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_NUM_M (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, Tinit init) :
    UTL_PROPERTY_M<Tvalue, Tinit> (property_id, value_type, description, init) 
    {
    }

    /// Validates the value using the GetConstraints method.
    virtual bool Validate(const Tvalue& value) const
    {
      // check for constant constraints
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental variables
        Tinit mini, maxi;
        GetConstraints(mini, maxi);

        // if single value
        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {
          // get single value
          Tinit single_value = value.GetScalarValue();

          // check value against constraints and return false if not valid
          if (single_value < mini || single_value > maxi)
          {
            Tvalue value(single_value); 
            this->SetUnitsIfUndefined(value, this->GetUnits());
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value, "Min", Tvalue(mini), "Max", Tvalue(maxi), 
                            __FILE__, __LINE__);
            return false;
          }
        }

        // if not single value
        else
          // check value against constraints and return false if not valid
          for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)  
            if (value[*site] < mini || value[*site] > maxi)
            {
              this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value[*site], "Min", Tvalue(mini), "Max", Tvalue(maxi), 
                              __FILE__, __LINE__);
              return false;
            }
      }
      else
      {
        // get constraints as structured variables
        Tconstr mini, maxi;
        GetConstraints(mini, maxi);

          // check value against constraints and return false if not valid
          for (UTL::SiteIter site = UTL::ActiveSites.Begin() ; !site.End() ; ++site)  
            if (value[*site] < mini[*site] || value[*site] > maxi[*site])
            {
              this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
              UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, *site, "Property", this->GetName(), "Value", value, "Min", mini, "Max", maxi, __FILE__, __LINE__);
              return false;
            }
      }


      // if good value
      return true;
    }

    /// Returns min and max constraint values as structured variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tconstr& mini, Tconstr& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values as fundamental variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tinit& mini, Tinit& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }
};



/// Base property class for BoolM1D values without cache.
class UTL_PROPERTY_BOOL_M1D : public UTL_PROPERTY_BASIC<UTL::BoolM1D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_BOOL_M1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::BoolM1D> (property_id, UTL_PROPERTY_VALUE_BOOL_M1D, description) 
    {
    }
};

/// Base property class for BoolM2D values without cache.
class UTL_PROPERTY_BOOL_M2D : public UTL_PROPERTY_BASIC<UTL::BoolM2D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_BOOL_M2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::BoolM2D> (property_id, UTL_PROPERTY_VALUE_BOOL_M2D, description) 
    {
    }
};

/// Base property class for StringM1D values without cache.
class UTL_PROPERTY_STRING_M1D : public UTL_PROPERTY_BASIC<UTL::StringM1D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_STRING_M1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::StringM1D> (property_id, UTL_PROPERTY_VALUE_STRING_M1D, description) 
    {
    }
};

/// Base property class for StringM2D values without cache.
class UTL_PROPERTY_STRING_M2D : public UTL_PROPERTY_BASIC<UTL::StringM2D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_STRING_M2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::StringM2D> (property_id, UTL_PROPERTY_VALUE_STRING_M2D, description) 
    {
    }
};


/// Base property class for IntM1D values without cache.
class UTL_PROPERTY_INT_M1D : public UTL_PROPERTY_NUM_M_BASIC<UTL::IntM1D, UTL::IntM, int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_INT_M1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::IntM1D, UTL::IntM, int> (property_id, UTL_PROPERTY_VALUE_INT_M1D, description) 
    {
    }
};

/// Base property class for IntM2D values without cache.
class UTL_PROPERTY_INT_M2D : public UTL_PROPERTY_NUM_M_BASIC<UTL::IntM2D, UTL::IntM, int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_INT_M2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::IntM2D, UTL::IntM, int> (property_id, UTL_PROPERTY_VALUE_INT_M2D, description) 
    {
    }
};

/// Base property class for UnsignedM1D values without cache.
class UTL_PROPERTY_UNSIGNED_M1D : public UTL_PROPERTY_NUM_M_BASIC<UTL::UnsignedM1D, UTL::UnsignedM, unsigned int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_UNSIGNED_M1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::UnsignedM1D, UTL::UnsignedM, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M1D, description) 
    {
    }
};

/// Base property class for UnsignedM2D values without cache.
class UTL_PROPERTY_UNSIGNED_M2D : public UTL_PROPERTY_NUM_M_BASIC<UTL::UnsignedM2D, UTL::UnsignedM, unsigned int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_UNSIGNED_M2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::UnsignedM2D, UTL::UnsignedM, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M2D, description) 
    {
    }
};

/// Base property class for FloatM1D values without cache.
class UTL_PROPERTY_FLOAT_M1D : public UTL_PROPERTY_NUM_M_BASIC<UTL::FloatM1D, UTL::FloatM, double>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_FLOAT_M1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::FloatM1D, UTL::FloatM, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_M1D, description) 
    {
    }
};

/// Base property class for FloatM2D values without cache.
class UTL_PROPERTY_FLOAT_M2D : public UTL_PROPERTY_NUM_M_BASIC<UTL::FloatM2D, UTL::FloatM, double>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_FLOAT_M2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_M_BASIC<UTL::FloatM2D, UTL::FloatM, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_M2D, description) 
    {
    }
};


/// Base property class for BoolM values with cache.
class UTL_PROPERTY_BOOL_M : public UTL_PROPERTY_M<UTL::BoolM, bool>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_BOOL_M (int property_id, UTL_PROPERTY_DESCRIPTION description, bool init) :
    UTL_PROPERTY_M<UTL::BoolM, bool> (property_id, UTL_PROPERTY_VALUE_BOOL_M, description, init) 
    {
    }
};

/// Base property class for StringM values with cache.
class UTL_PROPERTY_STRING_M : public UTL_PROPERTY_M<UTL::StringM, const char*>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_STRING_M (int property_id, UTL_PROPERTY_DESCRIPTION description, const char* init) :
    UTL_PROPERTY_M<UTL::StringM, const char*> (property_id, UTL_PROPERTY_VALUE_STRING_M, description, init) 
    {
    }
};

/// Base property template class for EnumM values with cache.
template <typename Tenum>
class UTL_PROPERTY_ENUM_M : public UTL_PROPERTY_M<UTL::EnumM<Tenum>, Tenum>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_ENUM_M (int property_id, UTL_PROPERTY_DESCRIPTION description, Tenum init) : 
    UTL_PROPERTY_M<UTL::EnumM<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_M, description, init) 
    {
    }
};


/// Base property class for IntM values with cache.
class UTL_PROPERTY_INT_M : public UTL_PROPERTY_NUM_M<UTL::IntM, UTL::IntM, int>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_INT_M (int property_id, UTL_PROPERTY_DESCRIPTION description, int init) :
    UTL_PROPERTY_NUM_M<UTL::IntM, UTL::IntM, int> (property_id, UTL_PROPERTY_VALUE_INT_M, description, init) 
    {
    }
};

/// Base property class for UnsignedM values with cache.
class UTL_PROPERTY_UNSIGNED_M : public UTL_PROPERTY_NUM_M<UTL::UnsignedM, UTL::UnsignedM, unsigned int>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_UNSIGNED_M (int property_id, UTL_PROPERTY_DESCRIPTION description, unsigned int init) :
    UTL_PROPERTY_NUM_M<UTL::UnsignedM, UTL::UnsignedM, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M, description, init) 
    {
    }
};

/// Base property class for FloatM values with cache.
class UTL_PROPERTY_FLOAT_M : public UTL_PROPERTY_NUM_M<UTL::FloatM, UTL::FloatM, double>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_FLOAT_M (int property_id, UTL_PROPERTY_DESCRIPTION description, double init) :
    UTL_PROPERTY_NUM_M<UTL::FloatM, UTL::FloatM, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_M, description, init) 
    {
    }
};

