// dctm_write.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison

// dctm
#include "dctm_properties.h"

// IDrivers
#include "Dctm/Dctm.h"

#include "testerbus/resource/ResourceMemory.h"
#include "XDB/Phoenix/derived/registers/DCTM.h"

#include "PhxXAdapterUtils.h"

#include <fstream>

// All our code is LTXC.
using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
extern DCTM_DRIVER* DCTMDRV;

// idriver object
extern Dctm* DCTMIDRV;

// pointer to waveform manager object
extern UTL_WAVEFORM_MANAGER* DCTMWM;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MACROS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define DCTM_SET_CACHE_2(property, instance, value) ( \
		{ property->SetCache( (instance & 0xfffffffe),     value); \
		  property->SetCache( (instance & 0xfffffffe) + 1, value); } )


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WRITE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_ABUS_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_ABUS_CONNECT_SETUP::Write()");

	// get reference to struct
	const UTL_ABUS_CONNECT_SETUP_STRUCT& st = (const UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

	// determine function
	DCTMFunction->IsAC(pins);
	
	// check task
	switch (st.Task)
	{
		case UTL_ABUS_CONNECT_TASK    : WriteConnect(pins, value);    break;
		case UTL_ABUS_DISCONNECT_TASK : WriteDisconnect(pins, value); break;
	}
}

void UTL_DCTM_PR_ABUS_CONNECT_SETUP::WriteConnect (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_ABUS_CONNECT_SETUP::WriteConnect()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// get reference to struct
	const UTL_ABUS_CONNECT_SETUP_STRUCT& st = (const UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

	// convert SYS mode to DSP mode
	DSP_CONNECT_MODE modes[] = {DSP_MODE_SE, DSP_MODE_SE_SHORTED, DSP_MODE_DIFF, DSP_MODE_DIFF_SHORTED, DSP_MODE_DIFF_AC, (DSP_CONNECT_MODE)-1, DSP_MODE_PSEUDO_DIFF};
	DSP_CONNECT_MODE mode = modes[st.Mode];

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	bool	changedConnection = false;		//	detect if a connection is actually changed
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);
		
		PhxXAdapterUtils::controlXAdapterAbusRelays(slot,
				true,
				true,
				true,
				true);


		// check for AC SRC channel
		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			DCTM_ASRC_CONN_OUT asrc_conn = DCTM_ASRC_CONN_UNKNOWN;
			if ( (st.Path == SYS_PATH_DUT) && ! ( DCTMConnectModeDUTABUSAC->IsRedundant(instance, mode) && DCTMConnectStateDUTABUSAC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					asrc_conn = ( ((instance % 2) == 0) ? DCTM_ASRC_CONN_DUT_ABUS_SE_POS : DCTM_ASRC_CONN_DUT_ABUS_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					asrc_conn = ( ((instance % 2) == 0) ? DCTM_ASRC_CONN_DUT_ABUS_SE_POS_SHORT : DCTM_ASRC_CONN_DUT_ABUS_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					asrc_conn = DCTM_ASRC_CONN_DUT_ABUS_DIFF;
			}
			else if ( (st.Path == SYS_PATH_INSTRUMENT) && ! ( DCTMConnectModeABUSAC->IsRedundant(instance, mode) && DCTMConnectStateABUSAC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					asrc_conn = DCTM_ASRC_CONN_ABUS_SE_POS;
				if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					asrc_conn = DCTM_ASRC_CONN_ABUS_SE_POS_SHORT;
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					asrc_conn = DCTM_ASRC_CONN_ABUS_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					asrc_conn = DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF;
			}
			if (asrc_conn != DCTM_ASRC_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetACSrcConnection(slot, channel, asrc_conn) != STISTATUS_OK)
					return;
		}
		}
		// check for AC MSR channel
		else if (DCTMFunction->IsACMsr(instanceCheck) )
		{
			DCTM_AMSR_CONN amsr_conn = DCTM_AMSR_CONN_UNKNOWN;
			if ( (st.Path == SYS_PATH_DUT) && ! ( DCTMConnectModeDUTABUSAC->IsRedundant(instance, mode) && DCTMConnectStateDUTABUSAC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					amsr_conn = ( ((instance % 2) == 0) ? DCTM_AMSR_CONN_DUT_ABUS_SE_POS : DCTM_AMSR_CONN_DUT_ABUS_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					amsr_conn = ( ((instance % 2) == 0) ? DCTM_AMSR_CONN_DUT_ABUS_SE_POS_SHORT : DCTM_AMSR_CONN_DUT_ABUS_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					amsr_conn = DCTM_AMSR_CONN_DUT_ABUS_DIFF;
			}
			else if ( (st.Path == SYS_PATH_INSTRUMENT) && ! ( DCTMConnectModeABUSAC->IsRedundant(instance, mode) && DCTMConnectStateABUSAC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					amsr_conn = DCTM_AMSR_CONN_ABUS_SE_POS;
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					amsr_conn = DCTM_AMSR_CONN_ABUS_SE_POS_SHORT;
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					amsr_conn = DCTM_AMSR_CONN_ABUS_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					amsr_conn = DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF;
			}
			if (amsr_conn != DCTM_AMSR_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetACMsrConnection(slot, channel, amsr_conn) != STISTATUS_OK)
					return;
		}
		}
		// check for DC SRC channel
		else if (DCTMFunction->IsDCSrc(instanceCheck))
		{
			DCTM_DSRC_CONN dsrc_conn = DCTM_DSRC_CONN_UNKNOWN;
			if ( (st.Path == SYS_PATH_DUT) && ! ( DCTMConnectModeDUTABUSDC->IsRedundant(instance, mode) && DCTMConnectStateDUTABUSDC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_AB_SE_POS : DCTM_DSRC_CONN_AB_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_AB_SE_POS_SHORT : DCTM_DSRC_CONN_AB_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_AB_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_AB_PSEUDO_DIFF;
			}
			else if ( (st.Path == SYS_PATH_INSTRUMENT) && ! ( DCTMConnectModeABUSDC->IsRedundant(instance, mode) && DCTMConnectStateABUSDC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_AB_SE_POS : DCTM_DSRC_CONN_AB_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_AB_SE_POS_SHORT : DCTM_DSRC_CONN_AB_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_AB_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_AB_PSEUDO_DIFF;
			}
			if (dsrc_conn != DCTM_DSRC_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCSrcConnection(slot, channel, dsrc_conn) != STISTATUS_OK)
					return;
		}
		}
		// check for DC MSR channel
		else if (DCTMFunction->IsDCMsr(instanceCheck))
		{
			DCTM_DMSR_CONN dmsr_conn = DCTM_DMSR_CONN_UNKNOWN;
			if ( (st.Path == SYS_PATH_DUT) && ! ( DCTMConnectModeDUTABUSDC->IsRedundant(instance, mode) && DCTMConnectStateDUTABUSDC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_AB_SE_POS : DCTM_DMSR_CONN_AB_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_AB_SE_POS_SHORT : DCTM_DMSR_CONN_AB_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_AB_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_AB_PSEUDO_DIFF;
			}
			else if ( (st.Path == SYS_PATH_INSTRUMENT) && ! ( DCTMConnectModeABUSDC->IsRedundant(instance, mode) && DCTMConnectStateABUSDC->IsRedundant(instance, CONNECT_ON) ) )
			{
				if (st.Mode == SYS_DSP_MODE_SE)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_AB_SE_POS : DCTM_DMSR_CONN_AB_SE_NEG);
				else if (st.Mode == SYS_DSP_MODE_SE_SHORTED)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_AB_SE_POS_SHORT : DCTM_DMSR_CONN_AB_SE_NEG_SHORT);
				else if (st.Mode == SYS_DSP_MODE_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_AB_DIFF;
				else if (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_AB_PSEUDO_DIFF;
			}
			if (dmsr_conn != DCTM_DMSR_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCMsrConnection(slot, channel, dmsr_conn) != STISTATUS_OK)
					return;
		}
		}

		// save to cache
		if (st.Path == SYS_PATH_DUT)
		{
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectStateDUTABUSAC, instance, CONNECT_ON) : DCTM_SET_CACHE_2(DCTMConnectStateDUTABUSDC, instance, CONNECT_ON);
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectModeDUTABUSAC, instance, mode) : DCTM_SET_CACHE_2(DCTMConnectModeDUTABUSDC, instance, mode);
		}
		else if (st.Path == SYS_PATH_INSTRUMENT)
		{
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectStateABUSAC, instance, CONNECT_ON) : DCTM_SET_CACHE_2(DCTMConnectStateABUSDC, instance, CONNECT_ON);
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectModeABUSAC, instance, mode) : DCTM_SET_CACHE_2(DCTMConnectModeABUSDC, instance, mode);
		}
	}

	// post delay
	if ( changedConnection )
	{
		UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(500e-6);
	}
}

void UTL_DCTM_PR_ABUS_CONNECT_SETUP::WriteDisconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_ABUS_CONNECT_SETUP::WriteDisconnect()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// get reference to struct
	const UTL_ABUS_CONNECT_SETUP_STRUCT& st =(const UTL_ABUS_CONNECT_SETUP_STRUCT&) value;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT channel = mapToDctmBoardChannel(ipin);
		UINT slot    = (*ipin).GetBoardSlot();
		PhxXAdapterUtils::controlXAdapterAbusRelays(slot,
				false,
				false,
				false,
				false);

		// check for AC SRC channel
		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			if (DCTMIDRV->SetACSrcConnection(slot, channel, DCTM_ASRC_CONN_NONE) != STISTATUS_OK)
				return;
		}

		// check for AC MSR channel
		else if (DCTMFunction->IsACMsr(instanceCheck))
		{
			if (DCTMIDRV->SetACMsrConnection(slot, channel, DCTM_AMSR_CONN_NONE) != STISTATUS_OK)
				return;
		}

		// check for DC SRC channel
		else if (DCTMFunction->IsDCSrc(instanceCheck))
		{
			if (DCTMIDRV->SetDCSrcConnection(slot, channel, DCTM_DSRC_CONN_NONE) != STISTATUS_OK)
				return;
		}

		// check for DC MSR channel
		else if (DCTMFunction->IsDCMsr(instanceCheck))
		{
			if (DCTMIDRV->SetDCMsrConnection(slot, channel, DCTM_DMSR_CONN_NONE) != STISTATUS_OK)
				return;
		}

		// save to cache
		if (st.Path == SYS_PATH_DUT)
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectStateDUTABUSAC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateDUTABUSDC, instance, CONNECT_OFF);
		else if (st.Path == SYS_PATH_INSTRUMENT)
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMConnectStateABUSAC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateABUSDC, instance, CONNECT_OFF);
	}

	// post delay
	UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(500e-6);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONFIGURATION::Write(const utl_IPinML& pins, const DSPConfigM1D& config)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONFIGURATION::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins and data
	utl_IPinMLIter ipin;
	utl_IREnumM1DIter iconfig (config, ipin);
	for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		UINT slot = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// AC
		if (DCTMFunction->IsAC())
		{
			// check for redundancy
			if (!DCTMConfigurationAC->IsRedundant (instance, *iconfig))
			{
				// set configuration
				if (DCTMIDRV->SetACMsrMode(slot, channel, *iconfig == DSP_CONFIG_NULL ? DCTM_AMSR_MODE_NULL : DCTM_AMSR_MODE_DIRECT) != STISTATUS_OK)
					return;

				// save to cache
				DCTM_SET_CACHE_2(DCTMConfigurationAC, instance, *iconfig);

				// adjust amplitude based on mode
				double amplitude = DCTMAmplitude->GetCache(instance) * (*iconfig == DSP_CONFIG_NULL ? 1.1 : 1.0/1.1);

				// set range
				double range;
				if (DCTMIDRV->SetACSrcRange(slot, channel, fabs(amplitude), &range, true) != STISTATUS_OK)
					return;
				DCTM_SET_CACHE_2(DCTMRangeAC, instance, range);

				// set amplitude
				if (DCTMIDRV->SetACSrcAmplitude(slot, channel, amplitude) != STISTATUS_OK)
					return;
				DCTM_SET_CACHE_2(DCTMAmplitude, instance, amplitude);
			}
		}

		// DC
		else
		{
			// check for redundancy
			//if (!DCTMConfigurationDC->IsRedundant (instance, *iconfig))
			{
				// set configuration
				if (DCTMIDRV->SetDCMsrMode((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), *iconfig == DSP_CONFIG_NULL ? DCTM_DMSR_MODE_NULL : DCTM_DMSR_MODE_DIRECT) != STISTATUS_OK)
					return;

				// save to cache
				DCTM_SET_CACHE_2(DCTMConfigurationDC, instance, *iconfig);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT::Write()");

	// get reference to struct
	const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

	// check task
	switch (st.Task)
	{
		case UTL_DSP_CONNECT_TASK    : WriteConnect(pins, value);    break;
		case UTL_DSP_DISCONNECT_TASK : WriteDisconnect(pins, value); break;
	}
}

void UTL_DCTM_PR_CONNECT::WriteConnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT::WriteConnect()");

	// get reference to struct
	const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

	// convert path from M1D to S
	DSP_CONNECT_PATH path = st.Path[*(ActiveSites.Begin())][0];

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

	// ac or dc
	DCTMFunction->IsAC(pins);

	Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), as built from the sitedUserSelection.
	Core::SitelessHwResource snsRsrcs; //  Sense relays
	Core::SitelessHwResource tmpRsrc;
	bool mtxSenseTrack(true); //  Sense tracks (if Remote mode).
	typedef Core::SitelessResourceMemory<int> MatrixRelayData;
	MatrixRelayData mtxRelayData; // Organize data by unique values.
	if (!st.InstrToMatrixOnly && DCTM_DRIVER::HasSmartMatrixCap()) { // SmartMatrix capability.   PHX DCTM instruments.

		bool doDiff(false);  // Differential mode (add adjacent Lo to Hi Pins (or Hi to Lo pins).
		switch (st.Mode) {
		case DSP_MODE_PSEUDO_DIFF:
		case DSP_MODE_DIFF_REMOTE: doDiff = true;  mtxSenseTrack = true; break;
		case DSP_MODE_SE_REMOTE:   doDiff = false; mtxSenseTrack = true; break;

		case DSP_MODE_DIFF_SHORTED: ///< differential, non-Kelvin
		case DSP_MODE_DIFF_AC:
		case DSP_MODE_DIFF:        doDiff = true;  mtxSenseTrack = false; break;

		case DSP_MODE_SE_SHORTED: ///< single-ended, non-Kelvin
		case DSP_MODE_SE:
		default:        doDiff = false; mtxSenseTrack = false; break;
		}
		Core::SitelessHwResource dfClr, dsClr; // Diff resources to clear.

		// Calculate SmartMatrix program table.
		Core::Resource processedPins;
		Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
        for (utl_IPinMLIter pItr = pins.Begin(); !pItr.atEnd(); ++pItr)  {
            const Core::ResourceItem &rItem(pItr->GetTesterBusResourceItem());
            if (processedPins.contains(rItem)) continue;
            processedPins |= rItem; // Keep shared (Identical user channel) usage from triggering error.
            int insRelId(rItem.getInstrRelativeId());
            int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItem.getInstrInfo().getBaseRsrc());
            //int diffId(Phoenix::DCTM_MatrixDefines::calcDiffId(mtxHwId));
            int diffId(mtxHwId ^ 4);
            int aRelId(-1);
            const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
            tmpRsrc   = mtxRItem;

            if (mtxRsrcs.hasIntersect(mtxRItem)) 
                aRelId = Phoenix::DCTM_MatrixDefines::calcInstrRelId((mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc()),
                                                        mtxRelayData.find(mtxRItem).data());
            const Core::ResourceItem &diffRItem(rMgr.getResourceItem(diffId));

            if (doDiff) { // Include diff pin pair in setup.
                tmpRsrc |= diffRItem;
                if (mtxRsrcs.hasIntersect(diffRItem))  // Check diff for collision.
                    aRelId = Phoenix::DCTM_MatrixDefines::calcInstrRelId((diffId - mtxRItem.getInstrInfo().getBaseRsrc()),
                                                         mtxRelayData.find(mtxRItem).data());
            }
            else
                dfClr |= diffRItem;
            //std::cout << "pinName = " << pItr->GetPinName() << " site = " << pItr->GetSite() << " doDiff = " << doDiff << " mtxSenseTrack = " << mtxSenseTrack << " insRelId = " << insRelId << " mtxHwId = " << mtxHwId << " aRelId = " << aRelId << " diffId(mtxHwId^4) = " << diffId << std::endl;
            if (aRelId >= 0) { // Already assigned collision detected.
                const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc()));;
                const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
                const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
                std::stringstream detail;
                detail<<"Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
                if (rsrcName != 0)
                    detail<<", Resource: "<<rsrcName;
                const utl_PinSRec &psRec(*pItr);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Multiple pin assignment detected.",
                                 psRec, StringS(detail.str().c_str()), __FILE__, __LINE__);
                return;
			}

			if (Phoenix::DCTM_MatrixDefines::hasSense(insRelId)) { // Include sense rsrc when needed.
				const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs));
				snsRsrcs |= snsRItem;
				tmpRsrc  |= snsRItem;

				const Core::ResourceItem &dsRItem(rMgr.getResourceItem(diffId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs));
				if (doDiff) { // Include diff pin pair in setup.
					snsRsrcs |= dsRItem;
					tmpRsrc  |= dsRItem;
				}
				else 
					dsClr |= dsRItem;
			}
			int rlyData (Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
			mtxRelayData.assign(tmpRsrc,rlyData);
			mtxRsrcs |= tmpRsrc; // mtxRsrcs is both force & sense.
		}

		// Open "other" Matrix paths prior to connecting Instrument to Matrix.
		//  If Path != DUT, open all relays to eliminate any stub paths / noise sources.
		Core::SitelessHwResource nsRsrc;
		Core::Register &reg(hwc.getRegister()); 
        for(Core::SegmentRsrcIter segItr(dsClr); !segItr.atEnd(); ++segItr) { 
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
			reg.setResource(nsRsrc); // Point to un-used Diff sense resources to disconnect.
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays.
        }
        for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) { // Open sense first. 
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
				reg.setResource(valItr.getResource()); // Point to sense resources that will be written to this value.
				int openSense(0xff00); // Local / non-dut mode = Open all sense relays.
				if ((path == DSP_TO_DUT) && mtxSenseTrack) openSense &= ~valItr.data(); // Remote = Open other ports sense path.
                reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, openSense); // Open sense relays.
            }
            reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // After last rsrc, Trigger wait (HW will determine if needed).
        }
        for(Core::SegmentRsrcIter segItr(dfClr); !segItr.atEnd(); ++segItr) { 
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
			reg.setResource(nsRsrc); // Point to un-used Diff force resources to disconnect.
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // Open force relays.
        }
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) { // Then open force. 
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
				reg.setResource(valItr.getResource()); // Point to force resources that will be written to this value.
				int openRlys(0xff00); // Loopback mode = OpenData is all relays.
				if (path == DSP_TO_DUT) openRlys &= ~valItr.data(); // OpenData = invert of program control with data = 0.
                reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, openRlys); // Open force relays.
			}
			Core::HwStatus::TagPtr tag(reg.getTag(0));
			tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
			hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
		}

		// Wait for SmartMatrix Relays to open before changing instrument setting. 
		hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
	}
	bool	changedConnection = false;		//	detect if a connection is actually changed

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// check for AC SRC channel
		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			DCTM_ASRC_CONN_OUT asrc_conn = DCTM_ASRC_CONN_UNKNOWN;
			if (path == DSP_TO_DUT && !(DCTMConnectStateDUTAC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeDUTAC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE_REMOTE)
					asrc_conn = DCTM_ASRC_CONN_DUT_SE_POS;
				else if (st.Mode == DSP_MODE_DIFF_REMOTE)
					asrc_conn = DCTM_ASRC_CONN_DUT_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					asrc_conn = DCTM_ASRC_CONN_DUT_PSEUDO_DIFF;
			}
			else if (path == DSP_LOOPBACK && !(DCTMConnectStateLoopbackAC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeLoopbackAC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE)
					asrc_conn = DCTM_ASRC_CONN_ABUS_SE_POS_LOOP;
				else if (st.Mode == DSP_MODE_DIFF)
					asrc_conn = DCTM_ASRC_CONN_ABUS_DIFF_LOOP;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					asrc_conn = DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP;
			}
			if (asrc_conn != DCTM_ASRC_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetACSrcConnection(slot, channel, asrc_conn) != STISTATUS_OK)
					return;
				if (path == DSP_TO_DUT)
				{
					DCTM_SET_CACHE_2(DCTMConnectModeDUTAC, instance, st.Mode);
					DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_OFF);
				}
				else if (path == DSP_LOOPBACK)
				{
					DCTM_SET_CACHE_2(DCTMConnectModeLoopbackAC, instance, st.Mode);
					DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_OFF);
				}
			}
		}

		// check for AC MSR channel
		else if (DCTMFunction->IsACMsr(instanceCheck) && !(DCTMConnectStateDUTAC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeDUTAC->IsRedundant(instance, st.Mode)))
		{
			DCTM_AMSR_CONN amsr_conn = DCTM_AMSR_CONN_UNKNOWN;
			if (path == DSP_TO_DUT)
			{
				if (st.Mode == DSP_MODE_SE_REMOTE)
					amsr_conn = DCTM_AMSR_CONN_DUT_SE_POS;
				else if (st.Mode == DSP_MODE_DIFF_REMOTE)
					amsr_conn = DCTM_AMSR_CONN_DUT_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					amsr_conn = DCTM_AMSR_CONN_DUT_PSEUDO_DIFF;
			}
			else if (path == DSP_LOOPBACK && !(DCTMConnectStateLoopbackAC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeLoopbackAC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE)
					amsr_conn = DCTM_AMSR_CONN_ABUS_SE_POS_LOOP;
				else if (st.Mode == DSP_MODE_DIFF)
					amsr_conn = DCTM_AMSR_CONN_ABUS_DIFF_LOOP;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					amsr_conn = DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF_LOOP;
			}
			if (amsr_conn != DCTM_AMSR_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetACMsrConnection(slot, channel, amsr_conn) != STISTATUS_OK)
					return;
				if (path == DSP_TO_DUT)
				{
					DCTM_SET_CACHE_2(DCTMConnectModeDUTAC, instance, st.Mode);
					DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_OFF);
				}
				else if (path == DSP_LOOPBACK)
				{
					DCTM_SET_CACHE_2(DCTMConnectModeLoopbackAC, instance, st.Mode);
					DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_OFF);
				}
			}
		}

		// check for DC SRC channel
		else if (DCTMFunction->IsDCSrc(instanceCheck))
		{
			DCTM_DSRC_CONN dsrc_conn = DCTM_DSRC_CONN_UNKNOWN;
			if (path == DSP_TO_DUT && !(DCTMConnectStateDUTDC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeDUTDC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE_REMOTE)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_DUT_SE_POS : DCTM_DSRC_CONN_DUT_SE_NEG);
				else if (st.Mode == DSP_MODE_DIFF_REMOTE)
					dsrc_conn = DCTM_DSRC_CONN_DUT_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_DUT_PSEUDO_DIFF;
				DCTM_SET_CACHE_2(DCTMConnectModeDUTDC, instance, st.Mode);
				DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_ON);
				DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_OFF);
			}
			else if (path == DSP_LOOPBACK && !(DCTMConnectStateLoopbackDC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeLoopbackDC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE)
					dsrc_conn = ( ((instance % 2) == 0) ? DCTM_DSRC_CONN_LOOP_SE_POS : DCTM_DSRC_CONN_LOOP_SE_NEG);
				else if (st.Mode == DSP_MODE_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_LOOP_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					dsrc_conn = DCTM_DSRC_CONN_LOOP_PSEUDO_DIFF;
				DCTM_SET_CACHE_2(DCTMConnectModeLoopbackDC, instance, st.Mode);
				DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_ON);
				DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_OFF);
			}
			if (dsrc_conn != DCTM_DSRC_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCSrcConnection(slot, channel, dsrc_conn) != STISTATUS_OK)
					return;
			}
		}

		// check for DC MSR channel
		else if (DCTMFunction->IsDCMsr(instanceCheck))
		{
			DCTM_DMSR_CONN dmsr_conn = DCTM_DMSR_CONN_UNKNOWN;
			if (path == DSP_TO_DUT && !(DCTMConnectStateDUTDC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeDUTDC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE_REMOTE)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_DUT_SE_POS : DCTM_DMSR_CONN_DUT_SE_NEG);
				else if (st.Mode == DSP_MODE_DIFF_REMOTE)
					dmsr_conn = DCTM_DMSR_CONN_DUT_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_DUT_PSEUDO_DIFF;
				DCTM_SET_CACHE_2(DCTMConnectModeDUTDC, instance, st.Mode);
				DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_ON);
				DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_OFF);
			}
			else if (path == DSP_LOOPBACK && !(DCTMConnectStateLoopbackDC->IsRedundant(instance, CONNECT_ON) && DCTMConnectModeLoopbackDC->IsRedundant(instance, st.Mode)))
			{
				if (st.Mode == DSP_MODE_SE)
					dmsr_conn = ( ((instance % 2) == 0) ? DCTM_DMSR_CONN_LOOP_SE_POS : DCTM_DMSR_CONN_LOOP_SE_NEG);
				else if (st.Mode == DSP_MODE_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_LOOP_DIFF;
				else if (st.Mode == DSP_MODE_PSEUDO_DIFF)
					dmsr_conn = DCTM_DMSR_CONN_LOOP_PSEUDO_DIFF;
				DCTM_SET_CACHE_2(DCTMConnectModeLoopbackDC, instance, st.Mode);
				DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_ON);
				DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_OFF);
			}
			if (dmsr_conn != DCTM_DMSR_CONN_UNKNOWN)
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCMsrConnection(slot, channel, dmsr_conn) != STISTATUS_OK)
					return;
			}
		}
	}

	if ((path != DSP_TO_DUT) || mtxRsrcs.empty()) {// If Xseries or Matrix not affected, use DelayManager.
		if (changedConnection) 
			UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(500e-6); // post delay
	}
	else {
		Core::SitelessHwResource nsRsrc;
		Core::Register &reg(hwc.getRegister());

		if (changedConnection) 
			for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.
				reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
			}

		// Close Matrix paths, Assure force path connection is complete prior to closing sense path.
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) { 
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            tmpRsrc = nsRsrc;
            tmpRsrc -= snsRsrcs; // Point to Force only.
            for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
				reg.setResource(valItr.getResource()); // Point to force resources that will be written to this value.
                reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data());
			}
            if (mtxSenseTrack && nsRsrc.hasIntersect(snsRsrcs))
                reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // After last rsrc for segment, Trigger wait (HW will determine if needed).
            else {
                // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
        }
		if (mtxSenseTrack)
			for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) { // Then Close sense. 
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
					reg.setResource(valItr.getResource()); // Point to sense resources that will be written to this value.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data());
				}
				// Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
				Core::HwStatus::TagPtr tag(reg.getTag(0));
				tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
				hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
			}
	}
}

void UTL_DCTM_PR_CONNECT::WriteDisconnect(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT::WriteDisconnect()");

	// get reference to struct
	const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

	// convert path from M1D to S
	DSP_CONNECT_PATH path = st.Path[*(ActiveSites.Begin())][0];

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

	// ac or dc
	DCTMFunction->IsAC(pins);

	// RelayRsrcs to open all relays on. Disregard mode, relays always opened, no stubs / noise sources.
	Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), as built from the sitedUserSelection.
	if (!st.InstrToMatrixOnly && DCTM_DRIVER::HasSmartMatrixCap()) { // SmartMatrix capability.   PHX DCTM instruments.
		Core::SitelessHwResource snsRsrcs; //  Sense specific rsrcs.

		// Find SmartMatrix Nodes (rsrcs) to disconnect.  Always disconnect the differential pair.
		Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
		for(utl_IPinMLIter pItr = pins.Begin(); !pItr.atEnd(); ++pItr) {
            const Core::ResourceItem &rItem(pItr->GetTesterBusResourceItem());
			int insRelId(rItem.getInstrRelativeId());
			int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItem.getInstrInfo().getBaseRsrc());
			//int diffId(Phoenix::DCTM_MatrixDefines::calcDiffId(mtxHwId));
			int diffId(mtxHwId ^ 4);
				
			mtxRsrcs |= rMgr.getResourceItem(mtxHwId);
			mtxRsrcs |= rMgr.getResourceItem(diffId);
			if (Phoenix::DCTM_MatrixDefines::hasSense(insRelId)) {
				snsRsrcs |= rMgr.getResourceItem(mtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs);
				snsRsrcs |= rMgr.getResourceItem(diffId  + Phoenix::DCTM_MatrixDefines::FSRsrcOffs);
			}
		}
		mtxRsrcs |= snsRsrcs;

		// Open "sense" Matrix paths prior to Disconnecting the instrument and force paths.
		Core::SitelessHwResource nsRsrc;
		Core::Register &reg(hwc.getRegister());   // Open sense first.
		for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
			reg.setResource(nsRsrc); // Point to sense resources.
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // Disconnect opens entire sense node.
			Core::HwStatus::TagPtr tag(reg.getTag(0));
			tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
			hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
		}
		// Wait for sense Relays to open before changing instrument setting. 
		hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
	}

	// loop pins
	bool	changedConnection = false;		//	detect if a connection is actually changed
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT channel = mapToDctmBoardChannel(ipin);
		UINT slot    = (*ipin).GetBoardSlot();

		// check for AC SRC channel
		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			if ((path == DSP_TO_DUT && DCTMConnectStateDUTAC->GetCache(instance) == CONNECT_ON) || (path == DSP_LOOPBACK && DCTMConnectStateLoopbackAC->GetCache(instance) == CONNECT_ON))
			{
				changedConnection = true;
				if (DCTMIDRV->SetACSrcConnection(slot, channel, DCTM_ASRC_CONN_NONE) != STISTATUS_OK)
					return;
				path == DSP_TO_DUT ? DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_OFF);
			}
		}

		// check for AC MSR channel
		else if (DCTMFunction->IsACMsr(instanceCheck))
		{
			if ((path == DSP_TO_DUT && DCTMConnectStateDUTAC->GetCache(instance) == CONNECT_ON) || (path == DSP_LOOPBACK && DCTMConnectStateLoopbackAC->GetCache(instance) == CONNECT_ON))
			{
				changedConnection = true;
				if (DCTMIDRV->SetACMsrConnection(slot, channel, DCTM_AMSR_CONN_NONE) != STISTATUS_OK)
					return;
				path == DSP_TO_DUT ? DCTM_SET_CACHE_2(DCTMConnectStateDUTAC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateLoopbackAC, instance, CONNECT_OFF);
			}
		}

		// check for DC SRC channel
		else if (DCTMFunction->IsDCSrc(instanceCheck))
		{
			if ((path == DSP_TO_DUT && DCTMConnectStateDUTDC->GetCache(instance) == CONNECT_ON) || (path == DSP_LOOPBACK && DCTMConnectStateLoopbackDC->GetCache(instance) == CONNECT_ON))
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCSrcConnection(slot, channel, DCTM_DSRC_CONN_NONE) != STISTATUS_OK)
					return;
				path == DSP_TO_DUT ? DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_OFF);
			}
		}

		// check for DC MSR channel
		else if (DCTMFunction->IsDCMsr(instanceCheck))
		{
			if ((path == DSP_TO_DUT && DCTMConnectStateDUTDC->GetCache(instance) == CONNECT_ON) || (path == DSP_LOOPBACK && DCTMConnectStateLoopbackDC->GetCache(instance) == CONNECT_ON))
			{
				changedConnection = true;
				if (DCTMIDRV->SetDCMsrConnection(slot, channel, DCTM_DMSR_CONN_NONE) != STISTATUS_OK)
					return;
				path == DSP_TO_DUT ? DCTM_SET_CACHE_2(DCTMConnectStateDUTDC, instance, CONNECT_OFF) : DCTM_SET_CACHE_2(DCTMConnectStateLoopbackDC, instance, CONNECT_OFF);
			}
		}
	}

	if (mtxRsrcs.empty()) { // If Xseries or Matrix not affected, use DelayManager.
		if (changedConnection) 
			UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(500e-6); // post delay
	}
	else { // Complete SmartMatrix disconnect.
		Core::SitelessHwResource nsRsrc;
		Core::Register &reg(hwc.getRegister());
		if (changedConnection) 
			for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
				reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.
				reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
			}
		for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
			reg.setResource(nsRsrc); // Point to the selected resources on this SmartMatrix FPGA.
			reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait for prior settling.
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // OpenData = all paths, enable = All, data = 0.
			Core::HwStatus::TagPtr tag(reg.getTag(0));
			tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
			hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_DZ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_DZ::Write(const utl_IPinML& pins, const DSPConnectDZModeM1D& dz)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT_DZ::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// determine function
	DCTMFunction->IsAC(pins);
	
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteless). PinSRec loop handles sites for buildup.
	typedef Core::SitelessResourceMemory<int> MatrixRelayData;
	MatrixRelayData mtxRelayData; // Organize data by unique values.
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

	// loop pins and data
	utl_IPinMLIter ipin;
	utl_IREnumM1DIter idz (dz, ipin);
	for (ipin = pins.Begin(); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT channel = mapToDctmBoardChannel(ipin);
		UINT slot    = (*ipin).GetBoardSlot();

		bool isRemote(*idz == DSP_DZ_REMOTE);

		if (DCTM_DRIVER::HasSmartMatrixCap()) { // SmartMatrix capability.   PHX DCTM instruments.
			const Core::ResourceItem &rItem(ipin->GetTesterBusResourceItem());
			int insRelId(rItem.getInstrRelativeId());
			int dzRelId(Phoenix::DCTM_MatrixDefines::calcDzId(insRelId));
			if (dzRelId >= 0) {
				const Core::ResourceItem &dzRItem(rMgr.getResourceItem(rItem.getInstrInfo().getBaseRsrc() + dzRelId));
				int rlyData(Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
				mtxRelayData.assign(dzRItem, isRemote? rlyData : 0xff00);
				mtxRsrcs |= dzRItem;
			}
		}
		// check for redundancy
		//if (IsRedundant (instance, *idz))
		//	continue;

		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			// connect relays
			if (DCTMIDRV->ConnectAC(slot, channel, *idz == DSP_DZ_REMOTE ? DCTM_AC_CONN_DZ_DZB : DCTM_AC_CONN_DZ_GND) != STISTATUS_OK)
				return;

			// disconnect relays
			if (DCTMIDRV->DisconnectAC(slot, channel, *idz == DSP_DZ_REMOTE ? DCTM_AC_CONN_DZ_GND : DCTM_AC_CONN_DZ_DZB) != STISTATUS_OK)
				return;
		}
		else if (!DCTMFunction->IsAC())
		{
			// connect relays
			if (DCTMIDRV->ConnectDC(slot, channel, *idz == DSP_DZ_REMOTE ? DCTM_DC_CONN_RELAY_DSDZ_BDZ : DCTM_DC_CONN_RELAY_DSDZ_GND) != STISTATUS_OK)
				return;

			// disconnect relays
			if (DCTMIDRV->DisconnectDC(slot, channel, *idz == DSP_DZ_REMOTE ? DCTM_DC_CONN_RELAY_DSDZ_GND : DCTM_DC_CONN_RELAY_DSDZ_BDZ) != STISTATUS_OK)
				return;
		}

		// save to cache
		if (DCTMDRV->IsPHX())
			(DCTMFunction->IsAC()) ? DCTM_SET_CACHE_2(DCTMConnectDzAC, instance, *idz) : DCTM_SET_CACHE_2(DCTMConnectDzDC, instance, *idz);
		else
			DCTM_SET_CACHE_2(this, instance, *idz);
	}

	if (mtxRsrcs.any()) {
		Core::SitelessHwResource nsRsrc;
		Core::Register &reg(hwc.getRegister()); 
		for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
				reg.setResource(valItr.getResource()); // Point to resources that will be written to this value.
				reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, (~valItr.data() & 0xff00)); // Disconnect prior selection.
                reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait for prior settling.
				reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data()); // Write data.
			}
			Core::HwStatus::TagPtr tag(reg.getTag(0));
			tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
			hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_GENERATE_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_GENERATE_TRIGGERS::Write (const utl_IPinML& pins, const int& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_GENERATE_TRIGGERS::Write()");

	SEQ.BeginRecording("GenerateDCSelfTestTriggers"); // SPR180821

	// loop pins and generate triggers
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++) {
		if (DCTMIDRV->GenerateDCSelfTestTriggers((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin)) != STISTATUS_OK) {
			SEQ.EndRecording();
			return;
		}
	}

	SEQ.EndRecording();
	SEQ.Start("GenerateDCSelfTestTriggers");
	if (SEQ.Wait())
		SEQ.Stop();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_INITIALIZE::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;


	// turn off debug
	DCTMIDRV->SetDebug(DCTM_DEBUG_OFF);

	// ac or dc
	if (DCTMDRV->IsPHX())
		DCTMFunction->IsAC(pins);

#if 0
	printf ( "\t ########### Initialize \n" );
	for ( int idx = 0; idx < 32; idx++ )
	{
		printf ( "\t\t  Instance %4d :: IsAC / IsMsr / IsACSrc / IsACMsr / IsDCSrc / IsDCMsr : %3d %3d %3d %3d %3d %3d\n",
				idx,
				DCTMFunction->IsAC   ( idx ), DCTMFunction->IsMsr  ( idx ), 
				DCTMFunction->IsACSrc( idx ), DCTMFunction->IsACMsr( idx ), 
				DCTMFunction->IsDCSrc( idx ), DCTMFunction->IsDCMsr( idx ) );
	}
#endif

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// intialize AC
		if (DCTMIDRV->SetACDefault((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin)) != STISTATUS_OK)
			return;

		// intialize DC
		if (DCTMIDRV->SetDCDefault((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin)) != STISTATUS_OK)
			return;

		// initialize cache of all properties
		DCTMDRV->InitializeEntirePropertyCache(dctmIndexer->GetPinInstance( *ipin ));
	}

	// additional sync'ing with hardware is needed
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		int  instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT slot     = (*ipin).GetBoardSlot();
		UINT chan     = mapToDctmBoardChannel(ipin);

		// force to ac
		DCTM_SET_CACHE_2(DCTMFunction, instance, DSP_FUNCTION_AC);

		// Ranges are left at 0.0V (unison cache) and 1.375V & 16V  (actual hardware setting) for ac
		// Needs to set it to highest range setting (per Manual) and sync Unison cache and hw
		if (DCTMFunction->IsACMsr(instance))
		{
			DCTMIDRV->SetACMsrRange(slot, chan, 16.0);
			DCTM_SET_CACHE_2(DCTMRangeAC, instance, 16.0);  // just to be sure
		}
		else
		{
			DCTMIDRV->SetACSrcRange(slot, chan, 11.0);
			DCTM_SET_CACHE_2(DCTMRangeAC, instance, 11.0);  // just to be sure
		}

		// force back to dc
		DCTM_SET_CACHE_2(DCTMFunction, instance, DSP_FUNCTION_DC);

		// Ranges are left at 0.0V (unison cache) and 1.375V & 11V  (actual hardware setting) for dc
		// Needs to set it to highest range setting (per Manual) and sync Unison cache and hw
		if (DCTMFunction->IsDCMsr(instance))
			DCTMIDRV->SetDCMsrRange(slot, chan, 11.0);
		else
			DCTMIDRV->SetDCSrcRange(slot, chan, 11.0);
		DCTM_SET_CACHE_2(DCTMRangeDC, instance, 11.0);  // just to be sure

		// DC filter is left at DCTM_DMSR_FILTER_LOWPASS_200KHZ after SetDCDefault(); needs to set it to BYPASS
		DCTMIDRV->SetDCMsrFilter(slot, chan, DCTM_DMSR_FILTER_BYPASS);
		DCTM_SET_CACHE_2(DCTMFilterDC, instance, DSP_FILTER_BYPASS); // just to be sure

	}

	// put DZ back to local
	DCTMConnectDz->Write(pins, DSPConnectDZModeM1D(pins.GetNumPins(), DSP_DZ_LOCAL));

	// turn debug on if applicable
	if (getenv("DCTM_DEBUG"))
		DCTMIDRV->SetDebug(DCTM_DEBUG_DATA);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_OFFSET::Write(const utl_IPinML& pins, const FloatM1D& offset)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_OFFSET::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// loop pins
	utl_IPinMLIter ipin;
	utl_IRFloatM1DIter ioffset(offset, ipin);
	for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );

		// AC
		if (DCTMFunction->IsAC())
		{
			// set dc source range
			if (DCTMIDRV->SetACSrcOffset((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), *ioffset) != STISTATUS_OK)
				return;

			// save to cache
			DCTM_SET_CACHE_2(DCTMOffsetAC, instance, *ioffset);
		}
		// DC
		else
		{
			// set dc source range
			if (DCTMIDRV->SetDCSrcOffset((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), *ioffset) != STISTATUS_OK)
				return;

			// save to cache
			DCTM_SET_CACHE_2(DCTMOffsetDC, instance, *ioffset);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_OFFSET_MODE::Write(const utl_IPinML& pins, const DSPOffsetModeM1D& mode)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_OFFSET_MODE::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	utl_IPinMLIter ipin;
	utl_IREnumM1DIter imode(mode, ipin);
	for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );

		// AC
		if (DCTMFunction->IsAC())
		{
			// save to cache
			DCTM_SET_CACHE_2(DCTMOffsetModeAC, instance, *imode);
		}
		// DC
		else
		{
			// offset ground
			if (*imode == DSP_OFFSET_GROUND)
			{
				// set dc source offset to ground
				if (DCTMIDRV->SetDCSrcOffsetToGround((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin)) != STISTATUS_OK)
					return;
			}

			// offset internal
			else
			{
				// set dc source offset to last value saved
				if (DCTMIDRV->SetDCSrcOffset((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), DCTMOffsetDC->GetCache(instance)) != STISTATUS_OK)
					return;
			}

			// save to cache
			DCTM_SET_CACHE_2(DCTMOffsetModeDC, instance, *imode);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_PREPARE::Write (const utl_IPinML& pins, const int& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// waveform iterator
	UTL_CONST_WAVEFORM_ITERATOR iwave;

	// get first selected waveform
	UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(DCTMWM->GetFirstSelectedWaveform(iwave));

	// loop all waveforms
	while(waveform)
	{
		// get pins, convert to internal and filter by hardware type
		utl_IPinML mypins = UTL_GetInternalPinML(waveform->GetSelectedPins());

		// ac or dc
		DCTMFunction->IsAC(mypins);

		// filter by hardware type
		if (DCTMDRV->IsPHX())
			mypins.SetFilter(DCTMFunction->IsAC() ? utl_HWAttr(DCTMDRV->HWTypeDCTMACMTX) : utl_HWAttr(DCTMDRV->HWTypeDCTMDCMTX));
		else
			mypins.SetFilter(utl_HWAttr(DCTMDRV->HWTypeDCTM));

		// check waveform type and function
		if (DCTMFunction->IsAC() && waveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
			WriteACSource(mypins, waveform);
		else if (DCTMFunction->IsAC() && waveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY)
			WriteACMeasure(mypins, waveform);
		else if (!DCTMFunction->IsAC() && (waveform->GetType() == UTL_WAVEFORM_TYPE_RAMP || waveform->GetType() == UTL_WAVEFORM_TYPE_TRIANGLE))
			WriteDCSource(mypins, waveform);
		else if (!DCTMFunction->IsAC() && waveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY)
			WriteDCMeasure(mypins, waveform);

		// get next waveform
		waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(DCTMWM->GetNextSelectedWaveform(iwave));
	}
}

void UTL_DCTM_PR_PREPARE::WriteACSource(utl_IPinML& pins, UTL_DSP_WAVEFORM* dspWaveform)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::WriteACSource()");

	UTL_DSP_SINE_WAVEFORM* waveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM*>(dspWaveform));

	// loop all pins and prepare waveform
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		SITE site = (*ipin).GetSite();
		int instance = dctmIndexer->GetPinInstance( *ipin );
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// check for null waveform (passed as measure pin)
		bool null = DCTMFunction->IsMsr(CONVERT_INSTANCE(*ipin));

		// calculate amplitude based on configuration
		double amplitude = waveform->GetAmplitude()[site] * (DCTMConfigurationAC->GetCache(instance) == DSP_CONFIG_DIRECT ? 1.0 : 1.1);

		// calculate range (based on amplitude or explicitly set by user)
		double range = fabs(amplitude);
		FloatM range_set = waveform->GetRange();
		if (range_set != UTL_VOID)
		{
			range_set *= (DCTMConfigurationAC->GetCache(instance) == DSP_CONFIG_DIRECT ? 1.0 : 1.1);
			if (range_set[site] >= range)
				range = range_set[site];
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid range for waveform settings", UTL_VOID, NO_SITES, "Property", this->GetName(), "Range", range_set, __FILE__, __LINE__);
				return;
			}
		}

		// set range and cache it (adjust instance for null wave)
		if (DCTMIDRV->SetACSrcRange(slot, channel, range, &range) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMRangeAC, instance - (null ? 2 : 0), range);

		// program sinewave
		double frequency = waveform->GetFrequency()[site];
		double phase = waveform->GetPhase()[site];
		double dc_offset = waveform->GetOffset()[site];
		if (DCTMIDRV->SetACSrcFundamental(slot, channel, frequency, amplitude, phase, dc_offset) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMAmplitude, instance - (null ? 2 : 0), amplitude);

		// start it if null waveform
		if (null && amplitude == 0.0)
			if (DCTMIDRV->StartACSrc(slot, channel, SYNCBUS_LINE_DISABLED) != STISTATUS_OK)
				return;
	}

	// in the case of shared pins mark all pins/sites prepared
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
		waveform->SetStatus((*ipin).GetPgid(), (*ipin).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
}

void UTL_DCTM_PR_PREPARE::WriteACMeasure(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::WriteACMeasure()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// loop all pins and prepare waveform
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		SITE site = (*ipin).GetSite();
		UINT slot = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// set filter
		DSP_FILTER_TYPE filter = waveform->GetFilter();
		filter = (filter == DSP_FILTER_LOW_PASS && waveform->GetFilterFrequency() > 200e3 ? DSP_FILTER_BYPASS : filter);
		if (DCTMIDRV->SetACMsrFilter(slot, channel, filter == DSP_FILTER_BYPASS ? DCTM_AMSR_FILTER_BYPASS : DCTM_AMSR_FILTER_LOWPASS_200KHZ) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMFilterAC, instance, filter);

		// set range   
		double range = (double)waveform->GetRange()[site] * (DCTMConfigurationAC->GetCache(instance) == DSP_CONFIG_DIRECT ? 1.0 : 10.0);
		if (DCTMIDRV->SetACMsrRange(slot, channel, range, &range) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMRangeAC, instance, range);

		// set clock
		DSP_CLOCK_SOURCE clock = DCTMSampleClockSourceAC->GetCache(instance);
		if (DCTMIDRV->SetACMsrClock(slot, channel, clock == DSP_CLOCK_INTERNAL ? DCTM_AMSR_CLOCK_MEASURE : DCTM_AMSR_CLOCK_SOURCE, clock == DSP_CLOCK_AWG_ALIGNED) != STISTATUS_OK)
			return;

		// set capture
		unsigned int points = waveform->GetPoints()[site];
		unsigned int utp_average = waveform->GetUTPAverages()[site];
		if (DCTMIDRV->SetACMsrCapture(slot, channel, points, 1e3, utp_average) != STISTATUS_OK)
			return;

		// set sample rate (if internal) and cache it
		double sample_rate = waveform->GetSampleRate()[site]; 
		if (clock == DSP_CLOCK_INTERNAL)
			if (DCTMIDRV->SetACMsrSampleRate(slot, sample_rate) != STISTATUS_OK)
				return;

			DCTM_SET_CACHE_2(DCTMSampleRateAC, instance, clock == DSP_CLOCK_INTERNAL ? sample_rate : 192e3);
	}

	// in the case of shared pins mark all pins/sites prepared
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
		waveform->SetStatus((*ipin).GetPgid(), (*ipin).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
}

void UTL_DCTM_PR_PREPARE::WriteDCSource(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::WriteDCSource()");

	UTL_DSP_RAMP_WAVEFORM    * rampWaveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM*>(waveform));
	UTL_DSP_TRIANGLE_WAVEFORM* triWaveform (dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM*>(waveform));

	int stepsDenominator(rampWaveform != NULL ? 1 : 2);

	// loop all pins and prepare waveform
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		SITE site = (*ipin).GetSite();
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// calculate range
		double start = (rampWaveform != NULL ? rampWaveform->GetStartLevel()[site] : triWaveform->GetStartLevel()[site]);
		double stop  = (rampWaveform != NULL ? rampWaveform->GetStopLevel()[site]  : triWaveform->GetPeakLevel()[site]);
		unsigned int steps = (unsigned int)(waveform->GetPoints()[site]/stepsDenominator);
		double step = (stop - start) / steps;
		double range = fabs(start) > fabs(stop) ? start : stop;
		FloatM range_set = waveform->GetRange();
		if (range_set != UTL_VOID)
			if (range_set[site] >= range)
				range = range_set[site];
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid range for waveform settings", UTL_VOID, NO_SITES, "Property", this->GetName(), "Range", range_set, __FILE__, __LINE__);
				return;
			}

		// set range and cache it
		if (DCTMIDRV->SetDCSrcRange(slot, channel, range, &range) != STISTATUS_OK)
			return;
		int instance = dctmIndexer->GetPinInstance( *ipin );
		DCTM_SET_CACHE_2(DCTMRangeDC, instance, range);

		// program ramp
		if (DCTMIDRV->SetDCSrcSignalGenerator(slot, channel, rampWaveform != NULL ? DCTM_DSRC_WAVEFORM_RAMP : DCTM_DSRC_WAVEFORM_TRIANGLE, start,  steps, step) != STISTATUS_OK)
			return;
	}

	// in the case of shared pins mark all pins/sites prepared
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
		waveform->SetStatus((*ipin).GetPgid(), (*ipin).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
}

void UTL_DCTM_PR_PREPARE::WriteDCMeasure(utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::WriteDCMeasure()");

	// loop all pins and prepare waveform
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		SITE site = (*ipin).GetSite();
		UINT slot = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);
		int instanceCheck = CONVERT_INSTANCE(*ipin);

		// set capture
		unsigned int points = waveform->GetPoints()[site];
		unsigned int samples = waveform->GetSamplesPerPoint();
		DSPMeasureModeS mode = waveform->GetMeasureMode();
		double delay = 0.0;
		if (DCTMDRV->IsPHX())
			delay = (DCTMFunction->IsAC()) ? DCTMTriggerDelayAC->GetCache(instance) : DCTMTriggerDelayDC->GetCache(instance);
		else
			delay = DCTMTriggerDelay->GetCache(instance);
		if (DCTMIDRV->SetDCMsrCapture(slot, channel, points, mode == DSP_MEASURE_AVERAGE ? DCTM_DMSR_CAPTURE_MODE_AVERAGE : DCTM_DMSR_CAPTURE_MODE_ACQUIRE, samples, delay) != STISTATUS_OK)
			return;

		// set range and cache it
		double range = (waveform->GetRange() == UTL_VOID ? DCTMRangeDC->GetCache(instance) : (double)waveform->GetRange()[site]);
		if (DCTMIDRV->SetDCMsrRange(slot, channel, range, &range) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMRangeDC, instance, range);

		// set filter
		DSP_FILTER_TYPE filter = waveform->GetFilter();
		filter = (filter == DSP_FILTER_LOW_PASS && waveform->GetFilterFrequency() > 200e3 ? DSP_FILTER_BYPASS : filter);
		if (DCTMIDRV->SetDCMsrFilter(slot, channel, filter == DSP_FILTER_BYPASS ? DCTM_DMSR_FILTER_BYPASS : DCTM_DMSR_FILTER_LOWPASS_200KHZ) != STISTATUS_OK)
			return;
		DCTM_SET_CACHE_2(DCTMFilterDC, instance, filter);
	}

	// in the case of shared pins mark all pins/sites prepared
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
		waveform->SetStatus((*ipin).GetPgid(), (*ipin).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_SAMPLE_CLOCK::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_SAMPLE_CLOCK::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// get reference to struct
	const UTL_DSP_SAMPLE_CLOCK_STRUCT& st = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

	// loop pins and save to cache
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		if (st.Task == UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK)
		{
			if (DCTMDRV->IsPHX())
				DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMSampleClockReferenceAC, instance, st.Reference) : DCTM_SET_CACHE_2(DCTMSampleClockReferenceDC, instance, st.Reference);
			else
				DCTM_SET_CACHE_2(DCTMSampleClockReference, instance, st.Reference);
		}
		else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK)
			DCTMFunction->IsAC() ? DCTM_SET_CACHE_2(DCTMSampleClockSourceAC, instance, st.Source) : DCTM_SET_CACHE_2(DCTMSampleClockSourceDC, instance, st.Source);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SELECTED_PATTERN_NAME
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_SELECTED_PATTERN_NAME::Write (const utl_IPinML& pins, const StringM1D& name) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_SELECTED_PATTERN_NAME::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		SITE site = (*ipin).GetSite();
		int pin_index = (*ipin).GetPinIndex();

		// check for AC SRC channel
		if (DCTMFunction->IsAC())
		{
			// special case for null waveform (chache it as source instead)
			if (DCTMFunction->IsACMsr(instanceCheck))
			{
				UTL_WAVEFORM* waveform = DCTMWM->FindWaveform(name[site][pin_index]);
				if (waveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
					instance -= 2;
			}

			DCTM_SET_CACHE_2(DCTMSelectedPatternNameAC, instance, name[site][pin_index]);
		}
		else
			DCTM_SET_CACHE_2(DCTMSelectedPatternNameDC, instance, name[site][pin_index]);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_START::Write (const utl_IPinML& pins, const int& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_START::Write()");

	// create local list of instances
	//bool my_instances[maxResources+1];
	//for (short instance = 0 ; instance <= maxResources ; instance++)
	//	my_instances[instance] = false;

	// loop all pins and save instance
	//for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	//	my_instances[mapToDctmInstance(ipin)] = true;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop all pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// get trigger type sync line
		SYNCBUS_LINE syncbus_line = SYNCBUS_LINE_DISABLED;

		// start ac source
		if (DCTMFunction->IsACSrc(instanceCheck))
		{
			if (DCTMDRV->IsPHX()){
				if (DCTMTriggerStatusStartAC->GetCache(instance) == CONNECT_ON)
					syncbus_line = (SYNCBUS_LINE)(DCTMTriggerSyncLineStartAC->GetCache(instance));
			} else {
				if (DCTMTriggerStatusStart->GetCache(instance) == CONNECT_ON)
					syncbus_line = (SYNCBUS_LINE)(DCTMTriggerSyncLineStart->GetCache(instance));
			}
			if (DCTMIDRV->StartACSrc(slot, channel, syncbus_line) != STISTATUS_OK)
				return;
		}

		// start ac measure
		else if (DCTMFunction->IsACMsr(instanceCheck))
		{
			if (DCTMDRV->IsPHX()){
				if (DCTMTriggerStatusStartAC->GetCache(instance) == CONNECT_ON)
					syncbus_line = (SYNCBUS_LINE)(DCTMTriggerSyncLineStartAC->GetCache(instance));
			} else {
				if (DCTMTriggerStatusStart->GetCache(instance) == CONNECT_ON)
					syncbus_line = (SYNCBUS_LINE)(DCTMTriggerSyncLineStart->GetCache(instance));
			}
double delay = 0.0;
		if (DCTMDRV->IsPHX())
			delay = DCTMTriggerDelayAC->GetCache(instance);
else
delay = DCTMTriggerDelay->GetCache(instance);
			if (DCTMIDRV->StartACMsr(slot, channel, syncbus_line, delay) != STISTATUS_OK)
				return;
		}

		// start dc
		else
		{
			if (DCTMTriggerStatusStep->GetCache(instance) == CONNECT_ON && DCTMTriggerSourceStep->GetCache(instance) == DSP_TRIGGER_SYNCBUS)
				syncbus_line = (SYNCBUS_LINE)(DCTMTriggerSyncLineStep->GetCache(instance));

			// get triggers and period
			unsigned int triggers = DCTMTriggerCountStep->GetCache(instance);
			double period = DCTMTriggerPeriodStep->GetCache(instance);

			// start dc source
			if (DCTMFunction->IsDCSrc(instanceCheck))
			{
				if (DCTMIDRV->StartDCSrc(slot, channel, syncbus_line, triggers ? triggers : 0xFFFFFFFF, period) != STISTATUS_OK)
					return;
			}

			// start dc measure
			else if (DCTMFunction->IsDCMsr(instanceCheck))
			{
				if (DCTMIDRV->StartDCMsr(slot, channel, syncbus_line, triggers, period) != STISTATUS_OK)
					return;

				// clear data read flag
				DCTMWaveformRead->m_read = NULL;
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STATIC_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_STATIC_DC::Write(const utl_IPinML& pins, const FloatM1D& static_dc)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_STATIC_DC::Write()");

	// loop pins
	utl_IPinMLIter ipin;
	utl_IRFloatM1DIter istatic_dc(static_dc, ipin);
	for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		UINT channel = mapToDctmBoardChannel(ipin);
		UINT slot    = (*ipin).GetBoardSlot();

		// set dc source range
		if (DCTMIDRV->SetDCSrcRange(slot, channel, *istatic_dc) != STISTATUS_OK)
			return;

		// set dc source output
		if (DCTMIDRV->SetDCSrcOutput(slot, channel, *istatic_dc) != STISTATUS_OK)
			return;

		// save to cache
		DCTM_SET_CACHE_2(this, instance, *istatic_dc);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_STOP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_STOP::Write()");

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance = CONVERT_INSTANCE(*ipin);
		UINT slot    = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);

		// stop ac source
		if (DCTMFunction->IsACSrc(instance))
		{
			if (DCTMIDRV->StopACSrc(slot, channel) != STISTATUS_OK)
				return;
		}

		// stop ac measure
		else if (DCTMFunction->IsACMsr(instance))
		{
			if (DCTMIDRV->StopACMsr(slot, channel) != STISTATUS_OK)
				return;
		}

		// stop dc source
		else if (DCTMFunction->IsDCSrc(instance))
		{
			if (DCTMIDRV->StopDCSrc(slot, channel) != STISTATUS_OK)
				return;
		}

		// stop dc measure
		else if (DCTMFunction->IsDCMsr(instance))
		{
			if (DCTMIDRV->StopDCMsr(slot, channel) != STISTATUS_OK)
				return;
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_TRIGGER_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_TRIGGER_CONNECT::Write()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// get reference to struct
	const UTL_DSP_TRIGGER_CONNECT_STRUCT& st =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

	// loop pins
	bool redundant = true;
	utl_IPinMLIter ipin;
	utl_IRIntM1DIter vsyncline(st.SyncLine, ipin);
	for (ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );

		// task UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK
		if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
		{
			// cache values
			DCTM_SET_CACHE_2(DCTMTriggerSourceStep, instance, DSP_TRIGGER_INTERNAL);
			DCTM_SET_CACHE_2(DCTMTriggerStatusStep, instance, CONNECT_ON);
			DCTM_SET_CACHE_2(DCTMTriggerCountStep, instance, st.Count);
			DCTM_SET_CACHE_2(DCTMTriggerPeriodStep, instance, st.Period);
		}

		// task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
		else if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
		{
			// start trigger
			if (st.Type == DSP_TRIGGER_START)
			{
				// cache values
				if (DCTMDRV->IsPHX()) // PHX tester
				{
					DCTM_SET_CACHE_2(DCTMTriggerStatusStartAC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMTriggerSyncLineStartAC, instance, *vsyncline);
					DCTM_SET_CACHE_2(DCTMTriggerStatusStartDC, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMTriggerSyncLineStartDC, instance, *vsyncline);
					DCTM_SET_CACHE_2(DCTMTriggerSyncRefStart, instance, st.SyncRef);
				}
				else
				{
					DCTM_SET_CACHE_2(DCTMTriggerStatusStart, instance, CONNECT_ON);
					DCTM_SET_CACHE_2(DCTMTriggerSyncRefStart, instance, st.SyncRef);
					DCTM_SET_CACHE_2(DCTMTriggerSyncLineStart, instance, *vsyncline);
				}
				DCTM_SET_CACHE_2(DCTMTriggerStatusStep, instance, CONNECT_OFF);
			}

			// step trigger
			else
			{
				// cache values
				DCTM_SET_CACHE_2(DCTMTriggerSourceStep, instance, DSP_TRIGGER_SYNCBUS);
				DCTM_SET_CACHE_2(DCTMTriggerStatusStep, instance, CONNECT_ON);
				DCTM_SET_CACHE_2(DCTMTriggerSyncRefStep, instance, st.SyncRef);
				DCTM_SET_CACHE_2(DCTMTriggerSyncLineStep, instance, *vsyncline);
			}
		}

		// task UTL_DSP_TRIGGER_DISCONNECT_TASK
		else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
		{
			if (DCTMDRV->IsPHX()) // PHX tester
			{
				// start trigger
				if (st.Type == DSP_TRIGGER_START)
				{
					DCTM_SET_CACHE_2(DCTMTriggerStatusStartAC, instance, CONNECT_OFF);
					DCTM_SET_CACHE_2(DCTMTriggerStatusStartDC, instance, CONNECT_OFF);
				}
				// step trigger
				else
				{
					DCTM_SET_CACHE_2(DCTMTriggerStatusStep, instance, CONNECT_OFF);
				}
			}
			else
			{
			// start trigger
			if (st.Type == DSP_TRIGGER_START)
				DCTM_SET_CACHE_2(DCTMTriggerStatusStart, instance, CONNECT_OFF);
			// step trigger
			else
				DCTM_SET_CACHE_2(DCTMTriggerStatusStep, instance, CONNECT_OFF);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_WAVEFORM_READ::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_READ::Write()");

	// save struct
	m_read = (UTL_DSP_WAVEFORM_READ_STRUCT*)&value;
}
