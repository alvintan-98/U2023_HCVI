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
    @brief Property base classes for S-type values 
    @ingroup Drivers */

#include "dev/UTLProperty.h"
#include "dev/UTLStoredStatesManager.h"
#include "dev/UTLDelayManager.h"
#include "dev/UTLDriverCommon.h"
#include "dev/UTLProperty.h"
#include "dev/UTLCacheUpdate.h"
#include "dev/UnisonResourceManager.h"
#include "dev/PinSupport.h"


/// Base property class for numeric S-type values without cache.
template <typename Tvalue, typename Tconstr, typename Tfund>
class UTL_PROPERTY_NUM_S_BASIC : public UTL_PROPERTY_BASIC<Tvalue>
// Tvalue  S1D/S2D
// Tconstr S       (constraints)
// Tfund   f       (constant constraints)
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_NUM_S_BASIC (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_BASIC<Tvalue> (property_id, value_type, description)
    {
    }

    /// Validates the value using the GetConstraints method. Returns true on success.
    virtual bool Validate(const Tvalue& value) const
    {
      // check for constant constraints
      Tfund mini, maxi;
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental
        GetConstraints(mini, maxi);
      }
      else
      {
        // get constraints as structured variables
        Tconstr sv_min, sv_max;
        GetConstraints(sv_min, sv_max);
    
        // convert them to fundamental
        mini = (Tfund)sv_min;
        maxi = (Tfund)sv_max;
      }
    
      // check value against constraints and return false if not valid
      if (!(value >= mini && value <= maxi))
      {
        Tvalue minisv; minisv = mini;
        Tvalue maxisv; maxisv = maxi;
        this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value, "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
        return false;
      }
    
      // if good value
      return true;
    }

    /// Returns min and max constraint values as structured variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tconstr& mini, Tconstr& maxi) const
    { 
      this->NeedImplementation("GetConstraints(<type>S& mini, <type>S& maxi"); 
    }

    /// Returns min and max constraint values as fundamental variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tfund& mini, Tfund& maxi) const
    { 
      this->NeedImplementation("GetConstraints(<fundamental>& mini, <fundamental>&maxi)"); 
    }
};



/// Base property class for S-type values with cache
template <typename Tvalue, typename Tfund>
class UTL_PROPERTY_S : public UTL_PROPERTY_BASIC<Tvalue>
// Tvalue S
// Tfund  f
{
  public:

    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_S (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, Tfund init) :
    UTL_PROPERTY_BASIC<Tvalue> (property_id, value_type, description), InitValue(init)
    {
      if (this->HasCache())
      {
        if ( this->HasConcurrentCache() )
        {
          // allocate cache -- Cache[0] holds end of sections value
          Cache = new Tvalue[UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1];
          CacheDirty = new UTL::BoolS[UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1];
        }
        else
        {
          Cache = new Tvalue[1];            // Intentionally allocated array of size 1, so as destructor can use the delete [] operator
          CacheDirty = new UTL::BoolS[1];   // Intentionally allocated array of size 1, so as destructor can use the delete [] operator
        }
      }
      // just init cache
      InitializeCache();
    }
  
    /// Destructor
    virtual ~UTL_PROPERTY_S()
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
      else if (this->HasRead())
        this->Read(value);

      // if no cache and no read return init value
      else
        value = InitValue;
    }

    /// Retrieves the cache if it's enabled, otherwise returns the initial value.
    virtual Tfund GetCache()
    {
      // if has cache return value from it
      if (this->HasCache())
        return Cache[getSectionNum()];
    
      // otherwise return init value
      return InitValue;
    }

    /// Returns the cache dirty flag if the cache is enabled, otherwise returns false.
    virtual void GetCacheDirty(UTL::BoolS& dirty)
    {
      // by default return not dirty
      dirty = false;
    
      // if has cache return cache dirty flag
      if (this->HasCache())
         dirty = CacheDirty[getSectionNum()];
    }
    typedef UTL_PROPERTY_S<Tvalue,Tfund> Impl_GetCacheDirtyBoolS; // Redefine implementer of GetCacheDirty as self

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
    typedef UTL_PROPERTY_S<Tvalue,Tfund> Impl_InitCacheI; // Redefine implementer of InitCache as self

    /// Initializes the concurent test section caches with current cache value (section 0).
    virtual void InitConcurrentPropertyCache( void )
    {
      Tvalue value_0 = Cache[0];
      UTL::BoolS cache_dirty_0 = CacheDirty[0];
      for (int i = 1; i < UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1; ++i) 
      {
        Cache[i] = value_0;
        CacheDirty[i] = cache_dirty_0;
      }
    }
    typedef UTL_PROPERTY_S<Tvalue,Tfund> Impl_InitConcPropCacheE; // Redefine implementer of InitConcPropCache as self

    /// Returns true only if the cache is enabled, it's not dirty, and the specified value is equal to it.
    virtual bool IsRedundant(const Tvalue& value) const
    {
      // if redundant value return true
      if (this->HasCache())
      {
        int sectionNum = getSectionNum();
        if (CacheDirty[sectionNum] == false &&
            UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck())
            if (value == Cache[sectionNum])
              return true;
      }
      // otherwise return false
      return false;
    }

    /// Restores the cache to the specified value. It's intended for use by the stored states manager.
    virtual void RestoreCache(const Tvalue& cache)
    {
      // saves value in cache
      int sectionNum = getSectionNum();
      Cache[sectionNum] = cache;
      if (sectionNum != 0)
      {
        Cache[0] = cache;
      }
    }

    /// Saves the value into the cache if it's enabled and clears the dirty flag.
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

        // save it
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

    /// Same as the other SetCache method, except that it takes a fundamental type.
    virtual void SetCache(const Tfund& value)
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

        // save it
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

    /// Sets the cache dirty flag if the cache is enabled.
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
    typedef UTL_PROPERTY_S<Tvalue,Tfund> Impl_SetCacheDirtyE; // Redefine implementer of SetCacheDirty as self

    /// Saves the cache into the current stored state or it reports an error if there is no open stored state.
    /** This method is in support of stored states local to the instrument. 
        The property description needs to have the corresponding bit set, otherwise
        an error will be reported to indicate that the property does not support
        local stored states. */
    virtual void StoreCache()
    {
      // report error if open stored state
      UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
      if (ssm->GetOpenStoredStateID() == UTL_INVALID_STORED_STATE)
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No opened stored state", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return;
      }

      // report error if invalid stored state type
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
    Tfund InitValue;

    // Cache dirty flag
    UTL::BoolS* CacheDirty;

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



/// Base property class for numeric S-type values with cache.
template <typename Tvalue, typename Tfund>
class UTL_PROPERTY_NUM_S : public UTL_PROPERTY_S<Tvalue, Tfund>
// Tvalue  S
// Tfund   f
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_NUM_S (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description, Tfund init) : 
    UTL_PROPERTY_S<Tvalue, Tfund> (property_id, value_type, description, init) 
    {
    }

    /// Validates the value using the GetConstraints method.
    virtual bool Validate(const Tvalue& value) const
    {
      // check for constant constraints
      Tfund mini, maxi;
      if (this->HasConstantConstraints())
      {
        // get constraints as fundamental
        GetConstraints(mini, maxi);
      }
      else
      {
        // get constraints as structured variables (same type as value)
        Tvalue sv_min, sv_max;
        GetConstraints(sv_min, sv_max);

        // convert them to fundamental
        mini = (Tfund)sv_min;
        maxi = (Tfund)sv_max;
      }

      // checks value against constraints and return false if not valid
      if (!(value >= mini && value <= maxi))
      {
        this->SetUnitsIfUndefined((Tvalue&)value, this->GetUnits());
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), "Value", value, "Min", Tvalue(mini), "Max", Tvalue(maxi), 
                        __FILE__, __LINE__);
        return false;
      }

      // if good value
      return true;
    }

    /// Returns min and max constraint values as structured variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tvalue& mini, Tvalue& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }

    /// Returns min and max constraint values as fundamental variables. Needs to be implemented in derived classes, unless the property is read-only.
    virtual void GetConstraints(Tfund& mini, Tfund& maxi) const
    { 
      this->NeedImplementation("GetConstraints"); 
    }
};



/// Base class for structure-based properties without cache.
class UTL_PROPERTY_STRUCT : public UTL_PROPERTY_BASE<UTL_GENERIC_STRUCT>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_STRUCT (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASE<UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, description) 
    {
    }
};

/// Base property class for int values without cache.
class UTL_PROPERTY_INT : public UTL_PROPERTY_BASE<int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_INT (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASE<int> (property_id, UTL_PROPERTY_VALUE_INT_GENERIC, description) 
    {
    }
};

/// Base property class for BoolS1D values without cache.
class UTL_PROPERTY_BOOL_S1D : public UTL_PROPERTY_BASIC<UTL::BoolS1D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_BOOL_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::BoolS1D> (property_id, UTL_PROPERTY_VALUE_BOOL_S1D, description) 
    {
    }
};

/// Base property class for BoolS2D values without cache.
class UTL_PROPERTY_BOOL_S2D : public UTL_PROPERTY_BASIC<UTL::BoolS2D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_BOOL_S2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::BoolS2D> (property_id, UTL_PROPERTY_VALUE_BOOL_S2D, description) 
    {
    }
};

/// Base property class for StringS1D values without cache.
class UTL_PROPERTY_STRING_S1D : public UTL_PROPERTY_BASIC<UTL::StringS1D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_STRING_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::StringS1D> (property_id, UTL_PROPERTY_VALUE_STRING_S1D, description) 
    {
    }
};

/// Base property class for StringS2D values without cache.
class UTL_PROPERTY_STRING_S2D : public UTL_PROPERTY_BASIC<UTL::StringS2D>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_STRING_S2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::StringS2D> (property_id, UTL_PROPERTY_VALUE_STRING_S2D, description) 
    {
    }
};

/// Base property template class for EnumS1D values with cache.
template <typename Te>
class UTL_PROPERTY_ENUM_S1D : public UTL_PROPERTY_BASIC<UTL::EnumS1D<Te> >
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_ENUM_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::EnumS1D<Te> > (property_id, UTL_PROPERTY_VALUE_ENUM_S1D, description) {}

    /// Adds a valid value as a constraint.
    void AddConstraint(Te value)
    {
      enum_list.push_back(value);
    }

    /// Validates using the valid values added with AddConstraint. Returns true on success.
    bool Validate(const UTL::EnumS1D<Te>& value) const
    {
      // check constant constraints flag
      if (this->HasConstantConstraints())
      {
        // report error if empty list
        if (enum_list.size() == 0)
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Empty list of constraints", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName() , __FILE__, __LINE__);
          return false;
        }

        // check value against list
        bool found = false;
        typename std::vector<Te>::const_iterator penum;
        for (penum = enum_list.begin() ; penum!= enum_list.end() ; penum++)
          if (*penum == value)
          {
            found = true;
            break;
          }
        return found;
      }
      else
        this->NeedImplementation("Validate");

      return false;
    }

  private:
    std::vector <Te> enum_list;
};

/// Base property class for PinM values without cache.
class UTL_PROPERTY_PIN_M : public UTL_PROPERTY_BASIC<UTL::PinM>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_PIN_M (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::PinM> (property_id, UTL_PROPERTY_VALUE_PIN_M, description) 
    {
    }
};

/// Base property class for PinML values without cache.
class UTL_PROPERTY_PIN_ML : public UTL_PROPERTY_BASIC<UTL::PinML>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_PIN_ML (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::PinML> (property_id, UTL_PROPERTY_VALUE_PIN_ML, description) 
    {
    }
};

/// Base property class for BasicVar values without cache.
class UTL_PROPERTY_BASICVAR_S : public UTL_PROPERTY_BASIC<UTL::BasicVar>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_BASICVAR_S (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASIC<UTL::BasicVar> (property_id, UTL_PROPERTY_VALUE_BASICVAR_S, description) 
    {
    }
};

/// Base property class for IntS1D values without cache.
class UTL_PROPERTY_INT_S1D : public UTL_PROPERTY_NUM_S_BASIC<UTL::IntS1D, UTL::IntS, int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_INT_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::IntS1D, UTL::IntS, int> (property_id, UTL_PROPERTY_VALUE_INT_S1D, description) 
    {
    }
};

/// Base property class for IntS2D values without cache.
class UTL_PROPERTY_INT_S2D : public UTL_PROPERTY_NUM_S_BASIC<UTL::IntS2D, UTL::IntS, int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_INT_S2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::IntS2D, UTL::IntS, int> (property_id, UTL_PROPERTY_VALUE_INT_S2D, description) 
    {
    }
};

/// Base property class for UnsignedS1D values without cache.
class UTL_PROPERTY_UNSIGNED_S1D : public UTL_PROPERTY_NUM_S_BASIC<UTL::UnsignedS1D, UTL::UnsignedS, unsigned int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_UNSIGNED_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::UnsignedS1D, UTL::UnsignedS, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S1D, description) 
    {
    }
};

/// Base property class for UnsignedS2D values without cache.
class UTL_PROPERTY_UNSIGNED_S2D : public UTL_PROPERTY_NUM_S_BASIC<UTL::UnsignedS2D, UTL::UnsignedS, unsigned int>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_UNSIGNED_S2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::UnsignedS2D, UTL::UnsignedS, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S2D, description) 
    {
    }
};

/// Base property class for FloatS1D values without cache.
class UTL_PROPERTY_FLOAT_S1D : public UTL_PROPERTY_NUM_S_BASIC<UTL::FloatS1D, UTL::FloatS, double>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_FLOAT_S1D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::FloatS1D, UTL::FloatS, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_S1D, description) 
    {
    }
};

/// Base property class for FloatS2D values without cache.
class UTL_PROPERTY_FLOAT_S2D : public UTL_PROPERTY_NUM_S_BASIC<UTL::FloatS2D, UTL::FloatS, double>
{
  public:
    /// Constructor - saves the arguments.
    UTL_PROPERTY_FLOAT_S2D (int property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_NUM_S_BASIC<UTL::FloatS2D, UTL::FloatS, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_S2D, description) 
    {
    }
};



/// Base property class for BoolS values with cache.
class UTL_PROPERTY_BOOL_S : public UTL_PROPERTY_S<UTL::BoolS, bool>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_BOOL_S (int property_id, UTL_PROPERTY_DESCRIPTION description, bool init) :
    UTL_PROPERTY_S<UTL::BoolS, bool> (property_id, UTL_PROPERTY_VALUE_BOOL_S, description, init) 
    {
    }
};

/// Base property class for StringS values with cache.
class UTL_PROPERTY_STRING_S : public UTL_PROPERTY_S<UTL::StringS, const char*>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_STRING_S (int property_id, UTL_PROPERTY_DESCRIPTION description, const char* init) :
    UTL_PROPERTY_S<UTL::StringS, const char*> (property_id, UTL_PROPERTY_VALUE_STRING_S, description, init) 
    {
    }
};

/// Base property template class for EnumS values with cache.
template <typename Te>
class UTL_PROPERTY_ENUM_S : public UTL_PROPERTY_S<UTL::EnumS<Te>, Te>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_ENUM_S (int property_id, UTL_PROPERTY_DESCRIPTION description, Te init) :
    UTL_PROPERTY_S<UTL::EnumS<Te>, Te> (property_id, UTL_PROPERTY_VALUE_ENUM_S, description, init) 
    {
    }

    /// Adds a valid value as a constraint.
    void AddConstraint(Te value)
    {
      enum_list.push_back(value);
    }

    /// Validates using the valid values added with AddConstraint. Returns true on success.
    bool Validate(const UTL::EnumS<Te>& value) const
    {
      // check constant constraints flag
      if (this->HasConstantConstraints())
      {
        // report error if empty list
        if (enum_list.size() == 0)
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Empty list of constraints", UTL::UTL_VOID, UTL::NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return false;
        }

        // check value against list
        bool found = false;
        typename std::vector<Te>::const_iterator penum;
        for (penum = enum_list.begin() ; penum!= enum_list.end() ; penum++)
          if (*penum == value)
          {
            found = true;
            break;
          }
        return found;
      }
      else
        this->NeedImplementation("Validate");

      return false;
    }

  private:
    std::vector <Te> enum_list;
};



/// Base property class for IntS values with cache.
class UTL_PROPERTY_INT_S : public UTL_PROPERTY_NUM_S<UTL::IntS, int>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_INT_S (int property_id, UTL_PROPERTY_DESCRIPTION description, int init) :
    UTL_PROPERTY_NUM_S<UTL::IntS, int> (property_id, UTL_PROPERTY_VALUE_INT_S, description, init) 
    {
    }
};

/// Base property class for UnsignedS values with cache.
class UTL_PROPERTY_UNSIGNED_S : public UTL_PROPERTY_NUM_S<UTL::UnsignedS, unsigned int>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_UNSIGNED_S (int property_id, UTL_PROPERTY_DESCRIPTION description, unsigned int init) :
    UTL_PROPERTY_NUM_S<UTL::UnsignedS, unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S, description, init) 
    {
    }
};

/// Base property class for FloatS values with cache.
class UTL_PROPERTY_FLOAT_S : public UTL_PROPERTY_NUM_S<UTL::FloatS, double>
{
  public:
    /// Constructor - saves the arguments and initializes the cache (if enabled) with the init value.
    UTL_PROPERTY_FLOAT_S (int property_id, UTL_PROPERTY_DESCRIPTION description, double init) :
    UTL_PROPERTY_NUM_S<UTL::FloatS, double> (property_id, UTL_PROPERTY_VALUE_FLOAT_S, description, init) 
    {
    }
};

