/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/** @file 
    @brief Property cache update classes
    @ingroup Drivers */

#include "dev/PinSupport.h"

/// Cache update type. Reserved for use in the future.
enum UTL_CACHE_UPDATE_TYPE
{
  /// Anonymous cache update type
  UTL_CACHE_UPDATE_NO_TYPE,
  UTL_CACHE_UPDATE_PER_CHANNEL // SPR 161669
};


/// This is the base cache update type.
/** The cache update objects are used by driver properties with cache to register
    cache changes with the stored states manager in the case there is an active
    stored state recording. That's typically the scenario when a bus sequence is being 
    recorded and the the hardware won't be updated until the sequence is executed.
    The cache updates are recorded by the stored states manager and the redundancies
    are removed. Then the cache changes are rolled back and applied after the 
    sequence execution. This is performed by the stored states manager interacting
    with the driver properties. The driver developer needs to add a new cache
    update type only if they need to develop a type of cache that is not supported
    by the property infrastructure and this cache has to be used in user APIs
    that need to be supported in a bus sequence. */
class UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the type.
    UTL_CACHE_UPDATE (UTL_CACHE_UPDATE_TYPE type)
    { 
      Type = type; 
    }

    virtual ~UTL_CACHE_UPDATE() {}

    /// Returns cache the update type. 
    UTL_CACHE_UPDATE_TYPE GetType() const
    { 
      return Type; 
    }

    /// Checks if the cache update is redundant. Should be implemented by the derived classes. Interface to stored states manager.
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update) = 0;

    /// Executes the cache update. Should be implemented by derived classes. Interface for stored states manager.
    virtual void Execute () = 0;

  public: //  private: // SPR 161669

    // Type
    UTL_CACHE_UPDATE_TYPE Type;
};

/// Template class for non-pin cache updates
/** Covers the following case:
    - The property is not pin-based.
    - The whole cache needs to be updated (S, S1D, S2D, M, M1D, or M2D value). */
template <class Tproperty, class Tcache>
class UTL_CACHE_UPDATE_NON_PIN : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the property reference and cache value.
  	UTL_CACHE_UPDATE_NON_PIN (Tproperty& property, const Tcache& cache) : 
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_NO_TYPE) , Property(property), Cache(cache)
    {
    }

    /// Checks if the cache update is redundant to another by comparing the properties.
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      if (Type != cache_update.Type) // SPR 161669
        return false;

      // not redundant if different property
      if (&(((UTL_CACHE_UPDATE_NON_PIN<Tproperty, Tcache>&)cache_update).Property) != &Property)
        return false;

      return true;
    }

    /// Executes the cache update by calling RestoreCache() of the property and passing the stored cache value.
    virtual void Execute ()
    { 
      Property.RestoreCache(Cache); 
    }

  private:

    // Reference to property.
    Tproperty& Property;

    // Copy of cache update value.
    const Tcache Cache;
};

/// Template class for site cache updates
/** Covers the following case:
    - The property is multisite and not pin-based.
    - The cache for one site needs to be updated. */
template <class Tproperty, class Tcache>
class UTL_CACHE_UPDATE_SITE : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the property reference, site, and cache value.
  	UTL_CACHE_UPDATE_SITE (Tproperty& property, UTL::SITE site, const Tcache& cache) : 
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_NO_TYPE) , Property(property), Site(site), Cache(cache)
    {
    }

    /// Checks if the cache update is redundant to another by comparing the properties and the sites.
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      if (Type != cache_update.Type) // SPR 161669
        return false;

      // not redundant if different property
      if (&(((UTL_CACHE_UPDATE_SITE<Tproperty, Tcache>&)cache_update).Property) != (&Property))
        return false;
    
      // return false if differents site
      return ((UTL_CACHE_UPDATE_SITE<Tproperty, Tcache>&)cache_update).Site == Site;
    }

    /// Executes the cache update by calling SetCache() of the property and passing the stored cache value.
    virtual void Execute ()
    { 
      Property.SetCache(Site, Cache);
    }

  private:
    // Reference to property.
    Tproperty& Property;

    // site
    UTL::SITE Site;

    // Copy of cache update value.
    const Tcache Cache;
};

/// Template class for pin cache updates
/** It covers the following case:
    - The property is pin-based.
    - The cache for multiple pins and sites needs to be updated. */
template <class Tproperty, class Tcache>
class UTL_CACHE_UPDATE_PIN : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the property reference, pins, and cache value (M1D).
  	UTL_CACHE_UPDATE_PIN (Tproperty& property, const utl_IPinML& pins, const Tcache& cache) : 
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_NO_TYPE), Property(property), Pins(pins), Cache(cache)
    {
    }

    /// Checks if the cache update is redundant to another by comparing the properties and the pins. 
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      if (Type != cache_update.Type) // SPR 161669
        return false;

      // return false if different property
      if (&(((UTL_CACHE_UPDATE_PIN<Tproperty, Tcache>&)cache_update).Property) != &Property)
        return false;
    
      // return false if different pins
      return ((UTL_CACHE_UPDATE_PIN<Tproperty, Tcache>&)cache_update).Pins == Pins;
    }

    /// Executes the cache update by calling SetCache() of the property and passing the stored cache value.
    virtual void Execute ()
    { 
      Property.SetCache(Pins, Cache);
    }

  private:

    // Reference to property.
    Tproperty& Property;

    // Copy of pin container.
    const utl_IPinML Pins;

    // Copy of cache update value.
    const Tcache Cache;
};

/// Template class for instance cache updates
/** It covers the following case:
    - The property is pin-based.
    - The cache for one resource instance needs to be updated. */
template <class Tproperty, class Tcache>
class UTL_CACHE_UPDATE_INSTANCE : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the property reference, instance, and cache value.
  	UTL_CACHE_UPDATE_INSTANCE (Tproperty& property, int instance, const Tcache& cache) : 
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_NO_TYPE), Property(property), Instance(instance), Cache(cache)
    {
    }

    /// Checks if the cache update is redundant to another by comparing the properties and the instances. 
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      if (Type != cache_update.Type) // SPR 161669
        return false;

      // return false if different property
      if (&(((UTL_CACHE_UPDATE_INSTANCE<Tproperty, Tcache>&)cache_update).Property) != &Property)
        return false;
    
      // return false if different instance
      return ((UTL_CACHE_UPDATE_INSTANCE<Tproperty, Tcache>&)cache_update).Instance == Instance;
    }

    /// Executes the cache update by calling SetCache() of the property and passing the stored cache value.
    virtual void Execute ()
    { 
      Property.SetCache(Instance, (Tcache&)Cache); 
    }

  private:

    // Reference to property.
    Tproperty& Property;

    // Instance
    int Instance;

    // Copy of cache update value.
    const Tcache Cache;
};


/// Template class for mux-based instance cache updates
//  Based on UTL_CACHE_UPDATE_INSTANCE but with an additional MuxInstance for IsRedundant() comparison
/** It covers the following case:
    - The property is pin-based and mux-based.
    - The cache for one mux instance needs to be updated. */
template <class Tproperty, class Tcache>
class UTL_CACHE_UPDATE_MUX_INSTANCE : public UTL_CACHE_UPDATE
{
  public:

    /// Instantiates the class and saves the property reference, instance, and cache value.
  	UTL_CACHE_UPDATE_MUX_INSTANCE (Tproperty& property, int instance, int mux_instance, const Tcache& cache) : 
    UTL_CACHE_UPDATE(UTL_CACHE_UPDATE_NO_TYPE), Property(property), Instance(instance), MuxInstance(mux_instance), Cache(cache)
    {
    }

    /// Checks if the cache update is redundant to another by comparing the properties and the instances. 
    virtual bool IsRedundant (const UTL_CACHE_UPDATE& cache_update)
    {
      if (Type != cache_update.Type) // SPR 161669
        return false;

      // return false if different property
      if (&(((UTL_CACHE_UPDATE_MUX_INSTANCE<Tproperty, Tcache>&)cache_update).Property) != &Property)
        return false;
    
      // return false if different mux-instance
      // compare against mux-based instance instead of regular instance (different than UTL_CACHE_UPDATE_INSTANCE)
      return ((UTL_CACHE_UPDATE_MUX_INSTANCE<Tproperty, Tcache>&)cache_update).MuxInstance == MuxInstance;
    }

    /// Executes the cache update by calling SetCache() of the property and passing the stored cache value.
    virtual void Execute ()
    { 
      Property.SetCache(Instance, (Tcache&)Cache); 
    }

  private:

    // Reference to property.
    Tproperty& Property;

    // Instance
    int Instance;

    // Mux-based Instance
    int MuxInstance;

    // Copy of cache update value.
    const Tcache Cache;
};
