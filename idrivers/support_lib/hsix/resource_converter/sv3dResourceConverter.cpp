/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "sv3dResourceConverter.h" // First include to assure standalone complie
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"

using namespace LTXC;
using Helios::SV3DResourceConverter;
using Helios::SV3DSiteLaneConverter;

namespace {
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
SV3DResourceConverter::SV3DResourceConverter(const Core::Resource &rsrc)
  : SitelessHwResource(rsrc)
{
  _rsrcMask &= rsrc.getSiteRsrcs(); // Mask to rsrc SiteMask before conversion. If rsrc is siteless this is a noop.
  convertRsrcMask();
}

SV3DResourceConverter::SV3DResourceConverter(const SV3DResourceConverter &rsrc)
  : SitelessHwResource(rsrc)
{ // Nothing to do here, simple needed to handle type mapping correctly
}

SV3DResourceConverter &SV3DResourceConverter::operator=(const Resource &rsrc)
{
  *((Core::SitelessHwResource*)this) = rsrc;
  _rsrcMask &= rsrc.getSiteRsrcs(); // Mask to rsrc SiteMask before conversion. If rsrc is siteless this is a noop.
  convertRsrcMask();
  return *this;
}

SV3DResourceConverter &SV3DResourceConverter::operator=(const SV3DResourceConverter &rsrc)
{
  if (this != &rsrc)
    *((Core::SitelessHwResource*)this) = rsrc;

  return *this;
}

void SV3DResourceConverter::convertRsrcMask()
{
  static Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
  static const Core::ResourceId &hsiSv3d (rmgr.getResourceId("Helios_SV3D"));
  static const Core::ResourceId &hsiRsrcs(rmgr.getResourceId("HSI_COMMON"));

  Cosmos::BitMask sv3dMsk(_rsrcMask);
  sv3dMsk   &= hsiSv3d.getMask(); // Maintain Sv3d selection so we support nested conversions.

  _rsrcMask &= hsiRsrcs.getMask(); // Assure we are only looking at HSI Adapterboard pins for conversion
  if (!_rsrcMask.empty()) {
    // Grab 64bit chunks with both TX/R channels, then fold 
    union {
      unsigned int itbl[2]; // 2 - 32bit values.
      unsigned long long whole; // Whole 64bit value
    } splitter;
    Cosmos::BitMask iMsk;
    while(!_rsrcMask.empty()) {  // Support multiple HSI instruments.
      const Core::InstrumentInfo &iInfo(rmgr.getResourceItem(_rsrcMask.first()).getInstrInfo());
      int baseRsrc(iInfo.getBaseRsrc()); // Base resource of this instrument
      splitter.whole  = _rsrcMask.extract(baseRsrc); // p-rsrcs or'd with n-rsrcs
      splitter.whole |= _rsrcMask.extract(baseRsrc+64);
      unsigned int msk(splitter.itbl[0]); // then or the tx / rx 32 lane halves.
      msk |= splitter.itbl[1]; 
      iMsk.insert(baseRsrc+128,msk); // Build up Sv3D mask for each instrument.
      sv3dMsk |= iMsk; 
      _rsrcMask -= iInfo.getRsrcId().getMask(); // Knock out current instrument channels.
    }
  }
  _rsrcMask = sv3dMsk; // Update our rsrcMask to the HSI Lanes (HSI1x and HSI2x).
}

//---------------------------------------------------------------------------------
SV3DSiteLaneConverter::SV3DSiteLaneConverter(const Core::Resource &lanes)
  : Resource(lanes)
{
    convertRsrcMask();
}

SV3DSiteLaneConverter & SV3DSiteLaneConverter::operator=(const Core::Resource &lanes)
{
    *((Core::Resource*)this) = lanes;
    convertRsrcMask();

    return *this;
}

void SV3DSiteLaneConverter::convertRsrcMask()
{
    Cosmos::BitMask laneMsk(_rsrcMask); // Our mask is lanes.
    // Rem Lanes are Rsrc 128-159.
    laneMsk.shift(-32);
    _rsrcMask  = laneMsk;  // rsrcMask       = RX_N pins (96-127)
    laneMsk.shift(-32);
    _rsrcMask |= laneMsk;   // rsrcMask or In = TX_N pins (64-95)
    laneMsk.shift(-32);
    _rsrcMask |= laneMsk;   // rsrcMask or In = RX_P pins (32-63)
    laneMsk.shift(-32);
    _rsrcMask |= laneMsk;   // rsrcMask or In = TX_P pins (0-31)
}
