// Container class for the Instancing bifs.

#pragma once

#include "UnisonVars.h"
#include <memory>

namespace UTL
{
    /** @file 
    @brief Defines @ref INSTANCEAPIs "INSTANCE.*" built-in Unison Session Instance functions */
    /** @brief Class for @ref INSTANCEAPIs "INSTANCE.*" built-in Unison Session Instance functions */
    class UTL_INSTANCE
    {
    public:

    /** @defgroup INSTANCEAPIs Instance
    @{
    @ingroup BIFS
    @par Instance Overview

    The Instance APIs are used for Unison Software Instancing where multiple Unison Instances are running through a common controller. If only one Unison session is running, these APIs will still execute, but essentially do nothing.

    The Instance APIs may be used to synchronize Unison sessions for noise purposes or to have only one Instance take sole control over system resources to set up loadboard-related features.
    */

    /**
    @par Synopsis

    - INSTANCE.Align("PreTrimAlignPoint");

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ I }
         @cell{ Unique string name of alignment point. }
      @endrow
    @endtable

    @par Description

    Align causes all Unison Instances to wait here until all are at this point or end-of-test. Afterwards, all Instances at this alignment point will be released.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A single-site String containing a unique identifier for this alignment point. Do not reuse identifier in other Instance APIs calls. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    Flow and execution must be setup such that Instances do not try to align at different points concurrently.
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Label is empty
    - An error will occur if all Instances do not reach end-of-test or an alignment type after one hits an alignment type (see @ref Align(), @ref BeginSerialization(), @ref BeginSingleExecution()) within the timeout value (see @ref SetTimeout() )
    - An error will occur if the Instances reach different labels or different alignment types (see @ref BeginSerialization(), @ref BeginSingleExecution() ) while waiting
    @par Examples

    @code
    // noisy digital testing
    INSTANCE.Align("PreLowNoiseTestsAlign");
    // now perform precision low-noise testing
    @endcode 
    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    */
        static void Align(const StringS& Label);

    /**
    @par Synopsis

    - INSTANCE.BeginSerialization("SerializeDACTrim");

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ I }
         @cell{ String name of serialization alignment point. }
      @endrow
    @endtable

    @par Description

    BeginSerialization causes all Unison Instances to wait here until all are at this point or end-of-test. Afterwards, one Instance at this point will be released until the matching @ref EndSerialization() is reached at which point that Instance waits at @ref EndSerialization() and the next Instance is released from the BeginSerialization point. This continues until all reach the @ref EndSerialization() and all Instances are then released from there simultaneously.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A single-site String containing a unique identifier for this serialization alignment point. This same identifier MUST be used in the matching @ref EndSerialization() and not in any other Instance API calls. }
         @cell{ SerialMap }
         @cell{ Optional single-site String containing the name of a SerialMap for ordering the Instance activations by the Site iteration mapping. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    Flow and execution must be setup such that Instances do not try to align at different points concurrently.
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Label is empty
    - An error will occur if all Instances do not reach end-of-test or an alignment type after one hits an alignment type (see @ref Align(), @ref BeginSerialization(), @ref BeginSingleExecution()) within the timeout value (see @ref SetTimeout() )
    - An error will occur if the Instances reach different labels or different alignment types (see @ref Align(), @ref BeginSingleExecution() ) while waiting
    @par Examples

    @code
    // To perform a completely single site-loop even across Instances
    INSTANCE.BeginSerialization("MyUniqueInstanceSiteLoop");
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        // perform normal site-related functions
    }
    INSTANCE.EndSerialization("MyUniqueInstanceSiteLoop");
    @endcode

    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    - EndSerialization() - End the Instance Serialization loop
    */
        static void BeginSerialization(const StringS& Label);
        /** See @ref BeginSerialization */
        static void BeginSerialization(const StringS& Label, const StringS& SerialMap);

    /**
    @par Synopsis

    - INSTANCE.EndSerialization("SerializeDACTrim");

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ I }
         @cell{ String name of serialization alignment point. }
      @endrow
    @endtable

    @par Description

    EndSerialization works with @ref BeginSerialization() to end the Instance serialization loop. When an Instance reaches EndSerialization, if others are still at @ref BeginSerialization(), it will wait until all others have reached EndSerialization when all will be released together to execute in parallel.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A single-site String containing a unique identifier for this serialization alignment point. This same label MUST be used in the matching @ref BeginSerialization() and not in any other Instance APIs calls. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    Flow and execution must be setup such that Instances do not try to align at different points concurrently.
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Label is empty
    - An error will occur if all Instances do not reach end-of-test or an alignment type after one hits an alignment type (see @ref Align(), @ref BeginSerialization(), @ref BeginSingleExecution()) within the timeout value (see @ref SetTimeout() )
    - An error will occur if the Instances reach different labels or different alignment types (see @ref Align(), @ref BeginSingleExecution() ) while waiting
    @par Examples

    @code
    // To perform a completely single site-loop even across Instances
    INSTANCE.BeginSerialization("MyUniqueInstanceSiteLoop");
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        // perform normal site-related functions
    }
    INSTANCE.EndSerialization("MyUniqueInstanceSiteLoop");
    @endcode

    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    - BeginSerialization() - Begin the Instance Serialization loop
    */
        static void EndSerialization(const StringS& Label);

    /**
    @par Synopsis

    - BoolS = INSTANCE.BeginSingleExecution("SetLoadboardForTrim");

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ I }
         @cell{ String name of single execution alignment point. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ BoolS }
         @cell{ O }
         @cell{ Boolean to signify if this Instance is the one to perform single-Instance execution code. }
    @endtable

    @par Description

    BeginSingleExecution causes all Unison Instances to wait here until all are at this point or end-of-test. Afterwards, one Instance at this point will be released with a return value of true. When the executing Instance runs the @ref EndSingleExecution(), all Instances waiting at BeginSingleExecution are released with a return value of false.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A single-site String containing a unique identifier for this single instance execution alignment point. This same label MUST be used in the matching @ref EndSingleExecution() and not in any other Instance API calls. }
      @endrow
      @startrow
         @cell{ Return }
         @startcell
           BoolS value signifying:
            - true = This Instance was released to execute the single-execution code
            - false = This Instance was released due to another Instance running the single-execution code and should not execute it
         @endcell
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    Flow and execution must be setup such that Instances do not try to align at different points concurrently.
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Label is empty
    - An error will occur if all Instances do not reach end-of-test or an alignment type after one hits an alignment type (see @ref Align(), @ref BeginSerialization(), @ref BeginSingleExecution()) within the timeout value (see @ref SetTimeout() )
    - An error will occur if the Instances reach different labels or different alignment types (see @ref Align(), @ref BeginSerialization() ) while waiting
    @par Examples

    @code
    // To perform a loadboard register setup on a shared bus
    if (INSTANCE.BeginSingleExecution("SetLoadboardForTrim")) {
        // perform setup that will only occur once using one Instance
        // ...

        // Operations are done, release Instances at BeginSingleExecution 
        INSTANCE.EndSingleExecution("SetLoadboardForTrim");
    }
    @endcode
 
    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    - EndSingleExecution() - End the Instance Single Execution
    */
        static BoolS BeginSingleExecution(const StringS& Label);

        /**
    @par Synopsis

    - INSTANCE.EndSingleExecution("SetLoadboardForTrim");

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ I }
         @cell{ String name of single execution alignment point. }
      @endrow
    @endtable

    @par Description

    EndSingleExecution releases all Unison Instances waiting at @ref BeginSingleExecution() by having BeginSingleExecution return false.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A single-site String containing a unique identifier for this single Instance execution alignment point. This same label MUST be used in the matching @ref BeginSingleExecution() and not in any other Instance API calls. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    Flow and execution must be setup such that Instances do not try to align at different points concurrently.
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Label is empty
    - An error will occur if all Instances do not reach end-of-test or an alignment type after one hits an alignment type (see @ref Align(), @ref BeginSerialization(), @ref BeginSingleExecution()) within the timeout value (see @ref SetTimeout() )
    - An error will occur if the Instances reach different labels or different alignment types (see @ref Align(), @ref BeginSerialization() ) while waiting
    @par Examples

    @code
    // To perform a loadboard register setup on a shared bus
    if (INSTANCE.BeginSingleExecution("SetLoadboardForTrim"))
    {
        // perform setup that will only occur once using one Instance
        // ...

        // Operations are done, release Instances at BeginSingleExecution 
        INSTANCE.EndSingleExecution("SetLoadboardForTrim");
    }
    @endcode

    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    - BeginSingleExecution() - Execute code on only one Instance
    */
        static void EndSingleExecution(const StringS& Label);

        /**
    @par Synopsis

    - INSTANCE.SetTimeout(2.5s);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ FloatS }
         @cell{ I }
         @cell{ Float value of new Instance synchronization timeout. }
      @endrow
    @endtable

    @par Description

    SetTimeout changes the synchronization timeout for Unison Instances. This API is intended to be called once per 
    program, not repeatedly for each API call. The default timeout is 5.0 seconds.
    When an alignment-type operation is encountered, via Align(), BeginSingleExecution(), or BeginSerialization(),
    a synchronization timer starts, unless one is already active due to another Instance waiting. If all participating Instances
    do not reach a synchronization point (alignment, reset, or end-of-test) within the configured timeout period, a timeout
    error will occur.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ timeout }
         @cell{ A single-site Float containing the new timeout value for Instance alignment. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    None
    @par Errors
    - ERR_PARAMETER_OUT_OF_RANGE  will occur if Timeout is negative.
    @par Examples

    @code
    INSTANCE.SetTimeout(5.0s);
    @endcode 

    @par See also
    - Align() - Force Instances to wait until all reach this point.
    */
        static void SetTimeout(const FloatS& Timeout);

        /**
    @par Synopsis

    - FloatS INSTANCE.GetTimeout();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
      @endrow
      @startrow
        @cell{ FloatS }
        @cell{ O }
        @cell{ Float value of Instance synchronization timeout. }
      @endrow
    @endtable

    @par Description

    GetTimeout returns the current Instance synchronization timeout value. The default timeout value is 5 seconds. GetTimeout
    only returns a valid value when called from the top level of an Instanced session. If called during a non-Instanced 
    session or while connected to a single Instance within an Instanced session, it will return 0.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
         @cell{ Float value of Instance synchronization timeout. }
      @endrow
    @endtable
    @par Context
    Returns 0 if Unison is not running in Instancing mode.
    @par Restrictions
    None
    @par Examples

    @code
    FloatS timeout = INSTANCE.GetTimeout();
    @endcode 

    @par See also
    - Align() - Force Instances to wait until all reach this point.
    */
        static FloatS GetTimeout();

        /** @} INSTANCE */
        UTL_INSTANCE();
        ~UTL_INSTANCE();
    };

    extern UTL_INSTANCE INSTANCE;          /**< Instantiated class for @ref INSTANCEAPIs "INSTANCE.*" built-in INSTANCE functions */

    /** 
    * Enum of hardware types which can be locked using OwnershipContext
    */
    enum OwnershipResourceType {
        OwnershipResourceGPIB          = 0x0001,
        OwnershipResourceSDUPower      = 0x0002,
        OwnershipResourceDUTBus        = 0x0004,
        OwnershipResourceDMM           = 0x0008,
        OwnershipResourceEEPROM        = 0x0010,
        OwnershipResourceAnalogCalBus  = 0x0020
    };

    class OwnershipContextLockHolder; // helper class for internal use only


    /** @defgroup OWNERSHIPCONTEXT OwnershipContext
        @ingroup INSTANCEAPIs
    @{
    @par OwnershipContext Overview
    In an Instance setup, it is required to get an exclusive lock on shared system resources before accessing them.
    The OwnershipContext class is the mechanism for getting that lock. The constructor for the class will request access to the resource and
    wait until access is granted. The destructor for the class will release the lock enabling other Unison Instances to get it.
    */
    /**
    @par Synopsis

    - OwnershipContext(OwnershipResourceType type);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ OwnershipResourceType }
         @cell{ I }
         @cell{ Hardware resources to acquire. }
      @endrow
    @endtable

    @par Description

    In an Instance setup, it is required to get an exclusive lock on shared system resources before accessing them.
    This class is the mechanism for getting that lock. The constructor for the class will request access to the resource and
    wait until access is granted. The destructor for the class will release the lock enabling other Unison Instances to get it.
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ type }
         @cell{ The hardware resources to acquire a lock for. This is a bitwise enum, so multiple resources can be requested at the same time by combining them using a bitwise OR operator }
      @endrow
    @endtable
    @par Context
    This class has no effect if Unison is not running in Instancing mode.
    @par Restrictions
    
    @par Errors
    - A timeout error will occur if access to the resource is not acquired before the elapsed timeout time.
    @par Examples

    @code
    {
        // Define the Ownership type by selecting one or multiple resource types
        // Ownership is granted for the selected resource(s) upon constructing "MyOwnership"
        OwnershipContext MyOwnership (OwnershipResourceGPIB | OwnershipResourceDUTBus);

        // Code that requires ownership of (GPIB | DUTBus) executes here
        ...

    }   // "MyOwnership" goes out of scope here, releasing ownership
    @endcode
 
    @par See also
    - SetTimeout() - Set Instance timeout value before error occurs.
    */
    class OwnershipContext {
    public:
        OwnershipContext(OwnershipResourceType type);
        ~OwnershipContext();

    private:
        OwnershipResourceType m_type;
        std::unique_ptr<OwnershipContextLockHolder> lock;
    };
    // @} end of ownership context group
}
