/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "helperMethods.h" // First include to assure standalone complie

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using Helios::HelperMethods;
using Helios::HwValConverter;
using Helios::TXOffsetConverter;
using Helios::SV3DResourceConverter;
using Helios::SV3DSiteLaneConverter;

namespace {
}

//-------------------------------------------------------------------------------
// Helper methods:
void HelperMethods::doHwWrite(const utl_IPinML& wpins, const UTL::FloatM1D& val, int hwAddr, 
                              const Helios::HwValConverter &cvt)
{
    utl_IPinML pins(wpins); // Make local copy so caller iPinML is not affected.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if (val.GetDataConfig() == UTL::SV_SCALAR_S) {
        int hwVal(cvt.getHwVal(val.GetScalarValue()));
        SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
        for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(hwAddr, hwVal);
        }
        return;
    } 

    utl_IPinMLIter pinIter; // Individual values, push into a RsrcMem object.
    utl_IRFloatM1DIter valIter(val, pinIter);
    Helios::UIntLaneMem laneMem;
    for(pinIter=pins.Begin(); !pinIter.End(); ++pinIter)
        laneMem.assign(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), cvt.getHwVal(*valIter));

    SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, lanes);
    writeUIntRMem(hwc, laneMem, hwAddr);
}

//-------------------------------------------------------------------------------
void HelperMethods::doHwWrite(const utl_IPinML& wpins, const UTL::IntM1D& val, int hwAddr)
{
    utl_IPinML pins(wpins); // Make local copy so caller iPinML is not affected.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if (val.GetDataConfig() == UTL::SV_SCALAR_S) {
        SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
        for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(hwAddr, val.GetScalarValue());
        }
        return;
    } 

    utl_IPinMLIter pinIter; // Individual values, push into a RsrcMem object.
    utl_IRIntM1DIter valIter(val, pinIter);
    Helios::UIntLaneMem laneMem;
    for(pinIter=pins.Begin(); !pinIter.End(); ++pinIter)
        laneMem.assign(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), *valIter);

    SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, lanes);
    writeUIntRMem(hwc, laneMem, hwAddr);
}

namespace {
    bool isByteRegister(unsigned int hwAddr) {
        using namespace HELIOS::SV3D;
        switch (hwAddr) {
        case RX_POL_INV:
        case RX_CDR_PATH:
        case RX_EQ_DCGAIN:
        case RX_EQ_CTRL:
        case TX_POL_INV:
        case BRT_CMP_MODE:
            return true;

        default:
            return false;
        }
    }
}

void HelperMethods::writeUIntRMem(Core::HWContext &hwc, const Helios::UIntLaneMem &rmem, unsigned int hwAddr, bool individualWrites)
{
    Core::Register &reg(hwc.getRegister());
    Cosmos::ArrayOfInt hwVals(Helios::LANES_PER_SEGMENT);
    SV3DResourceConverter lanes(hwc.getResource());
    for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
        UIntLaneMem::iterator vitr(rmem.findPerValue(*segLaneItr));
        if (vitr.atEnd()) continue; // Nothing on this segment to write.

        UIntLaneMem::iterator itr2x(vitr);
        ++itr2x;
        ++itr2x;
        if (itr2x.atEnd()) { // Two or less values, do individual reg writes.
            for (; !vitr.atEnd(); ++vitr) {
                reg.setResource(vitr.getResource());
                reg.write(hwAddr, vitr.data()); // Write value.
            }
        }
        // Three or more values get a per-RsrcItem iter and build array.
        else {
            Core::Resource progRsrc;
            if (individualWrites) {
                for(UIntLaneMem::iterator rLaneItr(rmem.find(*segLaneItr)); !rLaneItr.atEnd(); ++rLaneItr) {
                    const Core::ResourceItem &ritem(rLaneItr.getResource().getFirstResourceItem());
                    progRsrc = ritem;                   // Get resource with data.
                    reg.setResource(progRsrc);          // Point to resource.
                    reg.write(hwAddr, rLaneItr.data()); // Write value.
                }
            }
            else {

                memset(hwVals.getBuffer(), 0, hwVals.size()*sizeof(unsigned int));
                if (!progRsrc.isSimMode() && isByteRegister(hwAddr)) { 
                    // Byte Registers build into byteArray for DMA, but still need to send all 16 32bit words.
                    unsigned char* byteArr((unsigned char *)hwVals.getBuffer());
                    for(UIntLaneMem::iterator rLaneItr(rmem.find(*segLaneItr)); !rLaneItr.atEnd(); ++rLaneItr) {
                        // Stuff values in hwArray at location based on Segement Lane0-15 id.
                        const Core::ResourceItem &ritem(rLaneItr.getResource().getFirstResourceItem());
                        byteArr[(ritem.getInstrRelativeId()%Helios::LANES_PER_SEGMENT)^0x3] = rLaneItr.data();
                        progRsrc += ritem; // Build resources with data in array.
                    }
                }
                else 
                    for(UIntLaneMem::iterator rLaneItr(rmem.find(*segLaneItr)); !rLaneItr.atEnd(); ++rLaneItr) {
                        // Stuff values in hwArray at location based on Segement Lane0-15 id.
                        const Core::ResourceItem &ritem(rLaneItr.getResource().getFirstResourceItem());
                        hwVals[ritem.getInstrRelativeId()%Helios::LANES_PER_SEGMENT] = rLaneItr.data();
                        progRsrc += ritem; // Build resources with data in array.
                    }
                
                reg.setResource(progRsrc); // Point to all resources with a value.
                reg.dmaWrite(hwAddr, hwVals); // Write array.
            }
        }
    }
}


void HelperMethods::hwRead(const utl_IPinML& rpins, UTL::UnsignedM1D& val, int hwAddr,
                           const HwValConverter &cvt)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter pinIter;
    utl_IRWUnsignedM1DIter valIter(val, pinIter);

    utl_IPinML pins(rpins); // Make modifiable local iPinML
    // Need local copy of Resource also, since iPinML is remapped to each segment.
    Core::Resource filtRsrc(pins.GetFilteredTesterBusResource());
    Cosmos::ArrayOfInt rdVals(Helios::LANES_PER_SEGMENT*cvt.dmaInc());
    SV3DResourceConverter filtLanes(filtRsrc);
    for(Core::SegmentRsrcIter segLaneItr(filtLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const SV3DResourceConverter segLanes(*segLaneItr);
        reg.setResource(segLanes); // Set Resource to select segLanes.
        if (segLanes.isSingle() && (cvt.dmaInc() == 1)) {
            int laneId(segLanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            rdVals[laneId] = reg.read(hwAddr);
        }
        else 
            reg.dmaRead(hwAddr, rdVals); // Hw puts in rdVals[laneId(0-15)], non-selected return 0.
        
        // Extract data from rdVals for return.
        SV3DSiteLaneConverter segRsrcs(segLanes);
        pins.FilterToTesterBusRsrc(segRsrcs); // Limit segment pins, valiter will track.
        for(pinIter=pins.Begin(); !pinIter.End(); ++pinIter) {
            SV3DResourceConverter lanes(pinIter->GetTesterBusResourceItem());
            int laneId(lanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            *valIter = cvt.getUserInt(&rdVals[laneId*cvt.dmaInc()]);
        }
    }
}

void HelperMethods::hwRead(const utl_IPinML& rpins, UTL::UnsignedM2D& val, int hwAddr, int d2x,
                           const HwValConverter &cvt)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter pinIter;
    utl_IPinML pins(rpins); // Make modifiable local iPinML
    // Need local copy of Resource also, since iPinML is remapped to each segment.
    Core::Resource filtRsrc(pins.GetFilteredTesterBusResource());
    Cosmos::ArrayOfInt rdVals(Helios::LANES_PER_SEGMENT*cvt.dmaInc());
    SV3DResourceConverter filtLanes(filtRsrc);
    for(Core::SegmentRsrcIter segLaneItr(filtLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const SV3DResourceConverter segLanes(*segLaneItr);
        reg.setResource(segLanes); // Set Resource to select segLanes.
        if (segLanes.isSingle() && (cvt.dmaInc() == 1)) {
            int laneId(segLanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            rdVals[laneId] = reg.read(hwAddr);
        }
        else 
            reg.dmaRead(hwAddr, rdVals); // Hw puts in rdVals[laneId(0-15)], non-selected return 0.
        
        // Extract data from rdVals for return.
        SV3DSiteLaneConverter segRsrcs(segLanes);
        pins.FilterToTesterBusRsrc(segRsrcs); // Limit segment pins
        for(pinIter=pins.Begin(); !pinIter.End(); ++pinIter) {
            SV3DResourceConverter lanes(pinIter->GetTesterBusResourceItem());
            int laneId(lanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            val[pinIter->GetSite()][pinIter->GetPinIndex()][d2x] = cvt.getUserInt(&rdVals[laneId*cvt.dmaInc()]);
        }
    }
}

void HelperMethods::hwRead(const utl_IPinML& rpins, UTL::FloatM1D& val, int hwAddr, 
                           const Helios::HwValConverter &cvt)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valIter(val, pinIter);

    utl_IPinML pins(rpins); // Make modifiable local iPinML
    // Need local copy of Resource also, since iPinML is remapped to each segment.
    Core::Resource filtRsrc(pins.GetFilteredTesterBusResource());
    Cosmos::ArrayOfInt rdVals(Helios::LANES_PER_SEGMENT*cvt.dmaInc());
    SV3DResourceConverter filtLanes(filtRsrc);
    for(Core::SegmentRsrcIter segLaneItr(filtLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const SV3DResourceConverter segLanes(*segLaneItr);
        reg.setResource(segLanes); // Set Resource to select segLanes.
        if (segLanes.isSingle() && (cvt.dmaInc() == 1)) {
            int laneId(segLanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            rdVals[laneId] = reg.read(hwAddr);
        }
        else 
            reg.dmaRead(hwAddr, rdVals); // Hw puts in rdVals[laneId(0-15)], non-selected return 0.
        
        // Extract data from rdVals for return.
        SV3DSiteLaneConverter segRsrcs(segLanes);
        pins.FilterToTesterBusRsrc(segRsrcs); // Limit segment pins, valiter will track.
        for(pinIter=pins.Begin(); !pinIter.End(); ++pinIter) {
            SV3DResourceConverter lanes(pinIter->GetTesterBusResourceItem());
            int laneId(lanes.getFirstResourceItem().getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
            *valIter = cvt.getUserDbl(&rdVals[laneId*cvt.dmaInc()]);
        }
    }
}

void HelperMethods::hwRead(Core::HWContext &hwc, Helios::UIntLaneMem &laneMem, unsigned int hwAddr,
                           const HwValConverter &cvt)
{
    Core::Register &reg(hwc.getRegister());
    Cosmos::ArrayOfInt rdVals(Helios::LANES_PER_SEGMENT*cvt.dmaInc());
    SV3DResourceConverter lanes(hwc.getResource());
    for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Set target pointer.
        if (segLanes.isSingle() && (cvt.dmaInc() == 1)) {
            rdVals[0] = reg.read(hwAddr);
            laneMem.assign(segLanes, cvt.getUserInt(&rdVals[0]));
        }
        else { // Dma read the segment for selected resources (lanes)
            reg.dmaRead(hwAddr, rdVals); // Hw puts in rdVals[laneId(0-15)], non-selected return 0.
            for(Core::RsrcItemIter rItr(segLanes); !rItr.atEnd(); ++rItr) {
                int laneId(rItr.getInstrRelativeId()%Helios::LANES_PER_SEGMENT);
                laneMem.assign(*rItr, cvt.getUserInt(&rdVals[laneId*cvt.dmaInc()]));
            }
        }
    }
}

//---------------------------------------------------------------------------------
namespace {
    typedef std::vector<const Core::ResourceId*> TxGroupTbl;
    const TxGroupTbl *constructGroupTbl() {
        TxGroupTbl *tbl(new TxGroupTbl);
        Core::ResourceManager &mgr(Core::ResourceManager::Reference());
        tbl->push_back(mgr.findResourceId("HSI_TxGrp1"));
        tbl->push_back(mgr.findResourceId("HSI_TxGrp2"));
        tbl->push_back(mgr.findResourceId("HSI_TxGrp3"));
        tbl->push_back(mgr.findResourceId("HSI_TxGrp4"));

        // Assure all entries have a valid ResourceId.
        for(unsigned int i(0); i < tbl->size(); ++i) 
            if (!(*tbl)[i])
                (*tbl)[i] = &mgr.getNullResourceGroup();

        return tbl;
    }
    const TxGroupTbl &getTxGroupTbl() {
        static const TxGroupTbl *self(constructGroupTbl()); // Compiler assures 1time thread safe construction.
        return *self;
    }

    Core::NestedRsrcIter::RsrcIdNest *constructTxGroupNest(const Core::Resource & rsrc) {
        Core::NestedRsrcIter::RsrcIdNest *nest(new Core::NestedRsrcIter::RsrcIdNest);

        HELIOS_DRIVER *heliosDrv = HeliosDriverMrg::getInstance()->getHeliosDriver(rsrc);
        if (heliosDrv != NULL) {

            Core::NestedRsrcIter::RsrcIdSet segIds;
        Core::SitelessHwResource lanes(Core::Resource("Helios_SV3D"));
        for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
            segIds.insert(&segLaneItr.getRegisterBus().getRsrcId());
        
            if (!segIds.empty()) {
                nest->push_back(segIds); // Top-level iter is by segment.

                Core::NestedRsrcIter::RsrcIdSet groupIds;
                const TxGroupTbl &tbl(getTxGroupTbl());
            for(unsigned int i(0); i < tbl.size(); ++i) 
                    groupIds.insert(tbl[i]);
                nest->push_back(groupIds); // Iter by group within the segment.
            }
        }
        return nest;
    }

    const Core::NestedRsrcIter::RsrcIdNest &getTxGroupNest(const Core::Resource & rsrc) {
        static Core::NestedRsrcIter::RsrcIdNest *self(constructTxGroupNest(rsrc)); // Compiler assures 1time thread safe construction.
        return *self;
    }
}

Helios::TxGroupLaneIter::TxGroupLaneIter(const Core::Resource &rsrc):
    NestedRsrcIter(rsrc, getTxGroupNest(rsrc))
{
    _groupId = _findGroupId();
}

Helios::TxGroupLaneIter::~TxGroupLaneIter()
{
}

const Core::NestedRsrcIter::RsrcIdNest &Helios::TxGroupLaneIter::getIdNest(const Core::Resource &rsrc)
{
  return getTxGroupNest(rsrc);
}

Helios::TxGroupLaneIter::TxGroupLaneIter(const Helios::TxGroupLaneIter &rhs):
    Core::NestedRsrcIter(rhs), _groupId(rhs._groupId)
{
}

Helios::TxGroupLaneIter &Helios::TxGroupLaneIter::operator=(const Helios::TxGroupLaneIter &rhs)
{
    if (this != &rhs) {
        *((Core::NestedRsrcIter*)this) = rhs;
        _groupId = rhs._groupId;
    }
    return *this;
}

int Helios::TxGroupLaneIter::_findGroupId() 
{
    if (_currIndex >= 0) {
        const TxGroupTbl &tbl(getTxGroupTbl());
        for(unsigned int i(0); i < tbl.size(); ++i) 
            if (tbl[i]->getMask()[_firstRsrc])
                return i; // return group Id (0-3)
    }
    return -1; // No match.
}

void Helios::TxGroupLaneIter::_setBegin() 
{
    NestedRsrcIter::_setBegin();
    _groupId = _findGroupId();
}

void Helios::TxGroupLaneIter::_setEnd() 
{
    NestedRsrcIter::_setEnd();
    _groupId = _findGroupId();
}

void Helios::TxGroupLaneIter::_next(int delta) 
{
    NestedRsrcIter::_next(delta);
    _groupId = _findGroupId();
}

const Core::Resource &Helios::TxGroupLaneIter::_getResource()
{
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	if (_groupId >= 0) {
        int rsrcNum(getRegisterBus().getBaseRsrc() + _groupId);

        // Group resource is individual rsrc so SiteMask does not apply.
        // It is rsrc 0-3 of the selected segment.
		_sitelessRsrc = rmgr.getResourceItem(rsrcNum);
	}
	else						// Return NullRsrc group.
		_sitelessRsrc = rmgr.getNullResourceItem();

	_setIndex(_currIndex);
	return _sitelessRsrc;
}

void Helios::TxGroupLaneIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_groupId >= 0) {
        const TxGroupTbl &tbl(getTxGroupTbl());
        rsrc  = getRegisterBus().getRsrcId();
        rsrc &= *(tbl[_groupId]);
    }
    else rsrc.clear(); // No match.
}
