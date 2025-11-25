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
    @brief Sync reference services for use in generic drivers 
    @ingroup Drivers */

#include <dev/PinSupport.h>
#include <UnisonDriver.h>
#include <dev/UTLCommonPatTypes.h>




/// Returns the destination sync lines allocated for the given sync reference and pins.
bool UTL_GetSyncRefDestinationLine(const UTL::StringS& syncref, const UTL::PinML& pins, UTL::IntM1D& line);

/// Returns the source sync lines allocated for the given sync reference and pins.
bool UTL_GetSyncRefSourceLine(const UTL::StringS& syncref, const UTL::PinML& pins, UTL::IntM1D& line);

/// Returns the system backplane sync lines allocated for the given sync reference.
bool UTL_GetSyncRefBackplaneLine(const StringS& syncref, IntM& line);

/// Returns the actual crates and virtual lines allocated to connect the given sync reference and pins.
/// On DMDx the crates will be assigned a value of -1
bool UTL_GetSyncRefGDTLine(const UTL::StringS& syncref, const UTL::PinML& pins, UTL::IntM1D& crates, UTL::IntM1D& lines);

/// Returns the actual crate and  virtual pattern trigger source line allocated for the given sync reference and site.
/// On DMDx the crate will be assigned a value of -1
bool UTL_GetSyncRefGDTSourceLineForPatternTrigger(const StringS& syncref, UTL::SITE site, IntS& crate, IntS& patTrigLine);

/// Returns the pattern trigger resources and source sync line allocated to them for the current burst.
/** This information is used by the instrument driver to make the connection between the pattern trigger 
  * resources to their corresponding system backplane sync lines. The return results will be filtered by 
  * hwTypes. Only resources which are allocated to the given hwTypes will be returned. Returns false 
  * if no burst is currently connected. 
 */
bool UTL_GetSyncRefPatternTriggerAndSyncLine(utl_HWAttr hwTypes, std::vector<UTL_PatternTrigger> &triggers, std::vector<int> &lines, std::vector<std::string> &syncRefs);

/// Returns the substiture DIG or AWG pins for a given sync referece, RF pins, RF context ID and transaction count.
/** The sync reference resolver needs this information in order to identify and allocate
    sync lines for the RF AWG and DIG instruments. The RF setup manager increases
    the transaction count for every change the user makes to the RF setup, which 
    forces the sync resolver to resolve again. */
bool UTL_ReportRFTriggerPins(const UTL::StringS& syncref, const UTL::PinML& pins, const UTL::PinML& sub_pins, const bool is_source, const int context_id, const int transaction_count);

/// Resolves the sync resources for the RF pins in the active sync table.
/** RF pins for which substitute DIG and AWG pins have not been reported won't be
    resolved until that happens and this call is made again. */
bool UTL_ResolveRFTriggers();

/// Indicates to the sync reference resolver that an RF setup is being deleted.
/** That will cause any sync information to be deleted as well. */
void UTL_ReportDeletedRFSetup(const int context_id);

