//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestDctmLibEUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2017-01-23 gmkrtchy
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "config/xseries_dctm/DCTMGlobals.h"
//#include <utl_PinML.h>
//#include <dev/PinSupport.h>

#include "manager/TesterBusIf.h"

#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/DCTM.h"

#define DUMP_DEBUG(x)  if (isDumpDebug()) printf(x)

using namespace LTXC;

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
	if (symb != NULL) 
	{
	    //          ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
            ret = ((EVO_SyncReference *) symb) -> Execute();
	}
	return ret;
    }

    // return true if DCTMx (PHX tester instrument)
    bool isDCTMx()
    {
    	static bool isDCTMx = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
    	return isDCTMx;
    }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
StringS   S   (const char* v1)                              { StringS   v;      v = v1;                                                                                 return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

PinML pinhf1;
PinML pinhf2;
PinML pinhf3;
PinML pinhf4;
PinML pinhf5;
PinML pinmh1;
PinML pinmh2;
PinML pinmh3;
PinML pinhf12;

PinML pinhf_ch1;
PinML pinhf_ch2;
PinML pinhf_ch3;
PinML pinhf_ch4;
PinML pinhf_ch5;
PinML pinmh_ch1;
PinML pinmh_ch2;
PinML pinmh_ch3;
PinML all_pins_ch;
PinML pins_ch1;
PinML pins_ch2;
PinML pins_ch3;
PinML pins_ch4;
PinML mt_pins_ac_group;
PinML mt_pins_dc_group;
PinML mt_pins_ac_group_mh;
PinML mt_pins_ac_group_ml;
PinML mt_pins_ac_group_hf;
PinML mt_pins_ac_group_lf;
PinML mt_pins_dc_group_mh;
PinML mt_pins_dc_group_ml;
PinML mt_pins_dc_group_hf;
PinML mt_pins_dc_group_lf;

PinML mt_pins;
}

void CheckResourceFunc(UTL_RESOURCE_DESCRIPTOR *pRDcr,
		LTXC::Core::ResourceManager &tbusRMgr,
		UTL_RESOURCE_MANAGER *utlRMgr)
{
	if(!pRDcr)
		return;

	if (isDumpDebug()) std::cout << "Resources count is " << pRDcr->GetResourceNum() << std::endl;
	if (isDumpDebug()) std::cout << "Channels count is " << pRDcr->GetNumChannelsPerBoard() << std::endl;
	if (isDumpDebug()) std::cout << "First resource is " << pRDcr->GetFirstResource() << std::endl;
	bool failed = false;
	int resNum = pRDcr->GetResourceNum();
	int firstRes = pRDcr->GetFirstResource();
	for(int Res = firstRes; Res < (resNum + firstRes); ++Res)
	{
		bool valid;
		int module = 0;
		int slot = -1;
		int channel = -1;
		int relativeId = -1;
		int instance = -1;
		utlRMgr->GetSlotAndChannel(Res, slot, channel);
		const char *rsrcName(utlRMgr->GetResourceName(Res));
		int hwRsrcNum(tbusRMgr.getResourceId(rsrcName).getMask().first());
		if(hwRsrcNum > 8)
			relativeId = tbusRMgr.getResourceItem(hwRsrcNum).getInstrRelativeId();
		instance = utlRMgr->GetInstance(Res);
		Core::Resource tbusRsrc(rsrcName, &valid);

		/*
		const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(tbusRsrc.getFirstResourceItem()));
		int instance(Phoenix::DCTM_MatrixDefines::calcChanId(pinSRec.GetTesterBusResourceItem().getInstrRelativeId()));
		instance += (pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * Phoenix::DCTM_MatrixDefines::ChanSize) + 1;
		*/
		if(isDCTMx()){
			//int instance = utlRMgr->GetInstance(Res);
			int instanceCheck = relativeId;
			if( ((((instanceCheck / 16) % 2) == 0) || ((instanceCheck / 160) == 1)) )
			{
				int sourceResCount = 10;
				int measureResCount = 12;
				int instanceStep = (instance - 1) / (sourceResCount + measureResCount) * 4;
				int instanceGroup = (instance - 1) % (sourceResCount + measureResCount) + 1;
				if( instanceGroup <= 10 )
				{
					int instanceMeas = (instance - 1) % sourceResCount + 1;
					instance = ((instanceMeas % 2) ? 1 : 2) + instanceStep;
				}
				else
				{
					int instanceMeas = (instance - 1) % (sourceResCount + measureResCount) + 1;
					instance = ((instanceMeas % 2) ? 3 : 4) + instanceStep;
				}
			}
			else
			{
				int sourceOrMeasureResCount = 10;
				int instanceStep = (instance - 1) / sourceOrMeasureResCount * 2;
				int instanceMeas = (instance - 1) % sourceOrMeasureResCount + 1;
				instance = ((instanceMeas % 2) ? 1 : 2) + instanceStep;
			}
		}

		if (isDumpDebug()) std::cout << "  " << rsrcName <<"  Slot: " << slot
				  << ", Channel = " << channel
				  << ", InstrRelativeId = " << relativeId
				  << ", Instance = " << instance
				  << ", TesterBus:Rsrc = "<< tbusRsrc;
		/*
		if (!valid) {
			failed = true;
			std::cout << " **NotValid";
		}
		*/
		if (isDumpDebug()) std::cout << std::endl;
	}

	/*
	if(failed)
	{
		std::cout << "Check Resources is failed." << std::endl;
	}
	*/
}

TEST(Check_Resources)
{
    // run on simulator

	bool is_phx = isDCTMx();

    printf ("\n--- Check Resources ---\n\n");

	LTXC::Core::ResourceManager &tbusRMgr(LTXC::Core::ResourceManager::Reference());
	UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
	int iDescriptorsCount = utlRMgr->GetDescriptorNum();
	if (isDumpDebug()) std::cout << "Descriptor count is " << iDescriptorsCount << std::endl;
	if(is_phx)
	{
		UTL_RESOURCE_DESCRIPTOR *pRDcrAC = NULL;
		UTL_RESOURCE_DESCRIPTOR *pRDcrDC = NULL;
		for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
		{
			UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
			if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_DCTMAC_MTX))
			{
				pRDcrAC = pTmpRDcr;
			}
			if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_DCTMDC_MTX))
			{
				pRDcrDC = pTmpRDcr;
			}
		}

		if (isDumpDebug()) std::cout << "DCTMAC_MTX" << std::endl;
		CheckResourceFunc(pRDcrAC, tbusRMgr, utlRMgr);
		if (isDumpDebug()) std::cout << "DCTMDC_MTX" << std::endl;
		CheckResourceFunc(pRDcrDC, tbusRMgr, utlRMgr);
	}
	else
	{
		UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
		for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
		{
			UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
			if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_DCTM))
			{
				pRDcr = pTmpRDcr;
			}
		}

		std::cout << "DCTM" << std::endl;
		CheckResourceFunc(pRDcr, tbusRMgr, utlRMgr);

		#if 0
		BoolS		dctm1Installed( false );
		BoolS		dctm2Installed( false );
		BoolS		dvmChcdInstalled( false );
		BoolS		boardValid( false );

		StringS1D	dctm1HWType = SYS.GetHardwareType( 3, dctm1Installed );
		StringS1D	dctm2HWType = SYS.GetHardwareType( 4, dctm2Installed );
		StringS1D	dvmHWType 	= SYS.GetHardwareType( 6, dvmChcdInstalled );
		BoardInfoStruct		boardInfo = SYS.TesterBoardInfo( TESTHEAD_CRATE, 6, boardValid );

		std::cout << "\t #### Slot 3 : installed : " << dctm1Installed 		<< " : hardware type " << dctm1HWType 	<< std::endl;
		std::cout << "\t #### Slot 4 : installed : " << dctm2Installed 		<< " : hardware type " << dctm2HWType 	<< std::endl;
		std::cout << "\t #### Slot 6 : installed : " << dvmChcdInstalled 	<< " : hardware type " << dvmHWType 	<< std::endl;
		std::cout << "\t #### Slot 6 : installed : " << boardValid 			<< " : board info    " << boardInfo.PartName 	<< std::endl;
		std::cout << std::endl;

		#endif
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  DUMP_DEBUG("##### Pins ########################################################\n");

  bool is_phx = isDCTMx();

  pinhf1 = "pinhf1";
  CHECK(pinhf1.Valid());
  pinhf2 = "pinhf2";
  CHECK(pinhf2.Valid());
  if(is_phx)
  {
	  pinhf3 = "pinhf3";
	  CHECK(pinhf3.Valid());
	  pinhf4 = "pinhf4";
	  CHECK(pinhf4.Valid());
	  pinhf5 = "pinhf5";
	  CHECK(pinhf5.Valid());
  }
  pinhf12 = pinhf1+pinhf2;
  CHECK(pinhf12.Valid());
  pinmh1 = "pinmh1";
  CHECK(pinmh1.Valid());
  pinmh2 = "pinmh2";
  CHECK(pinmh2.Valid());
  if(is_phx)
  {
	  pinmh3 = "pinmh3";
	  CHECK(pinmh3.Valid());

	  pinhf_ch1 = "pinhf_ch1";
	  CHECK(pinhf_ch1.Valid());
	  pinhf_ch2 = "pinhf_ch2";
	  CHECK(pinhf_ch2.Valid());
	  pinhf_ch3 = "pinhf_ch3";
	  CHECK(pinhf_ch3.Valid());
	  pinhf_ch4 = "pinhf_ch4";
	  CHECK(pinhf_ch4.Valid());
	  pinhf_ch5 = "pinhf_ch5";
	  CHECK(pinhf_ch5.Valid());
	  pinmh_ch1 = "pinmh_ch1";
	  CHECK(pinmh_ch1.Valid());
	  pinmh_ch2 = "pinmh_ch2";
	  CHECK(pinmh_ch2.Valid());
	  pinmh_ch3 = "pinmh_ch3";
	  CHECK(pinmh_ch3.Valid());
	  all_pins_ch = "all_pins_ch";
	  CHECK(all_pins_ch.Valid());
	  pins_ch1 = "pins_ch1";
	  CHECK(pins_ch1.Valid());
	  pins_ch2 = "pins_ch2";
	  CHECK(pins_ch2.Valid());
	  pins_ch3 = "pins_ch3";
	  CHECK(pins_ch3.Valid());
	  pins_ch4 = "pins_ch4";
	  CHECK(pins_ch4.Valid());
	  mt_pins_ac_group = "mt_pins_ac_group";
	  CHECK(mt_pins_ac_group.Valid());
	  mt_pins_dc_group = "mt_pins_dc_group";
	  CHECK(mt_pins_dc_group.Valid());
	  mt_pins_ac_group_mh = "mt_pins_ac_group_mh";
	  CHECK(mt_pins_ac_group_mh.Valid());
	  mt_pins_ac_group_ml = "mt_pins_ac_group_ml";
	  CHECK(mt_pins_ac_group_ml.Valid());
	  mt_pins_ac_group_hf = "mt_pins_ac_group_hf";
	  CHECK(mt_pins_ac_group_hf.Valid());
	  mt_pins_ac_group_lf = "mt_pins_ac_group_lf";
	  CHECK(mt_pins_ac_group_lf.Valid());
	  mt_pins_dc_group_mh = "mt_pins_dc_group_mh";
	  CHECK(mt_pins_dc_group_mh.Valid());
	  mt_pins_dc_group_ml = "mt_pins_dc_group_ml";
	  CHECK(mt_pins_dc_group_ml.Valid());
	  mt_pins_dc_group_hf = "mt_pins_dc_group_hf";
	  CHECK(mt_pins_dc_group_hf.Valid());
	  mt_pins_dc_group_lf = "mt_pins_dc_group_lf";
	  CHECK(mt_pins_dc_group_lf.Valid());

	  mt_pins= mt_pins_ac_group + mt_pins_dc_group;
	  CHECK(mt_pins_ac_group.Valid());

	  DSP.Initialize(mt_pins);
	  DSP.SetFunction(mt_pins, DSP_FUNCTION_AC);
	  DSP.SetCommonModeOffset  (mt_pins, 0.0);
	  DSP.SetFunction(mt_pins, DSP_FUNCTION_DC);
	  DSP.SetCommonModeOffset  (mt_pins, 0.0);
  }

  if(is_phx)
	  CHECK(PrepSyncTable("EUTSyncTable"));
  else
	  CHECK(PrepSyncTable("EUTSyncTable_X"));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PowerOnDefaults - power on default state; Do Not Initialize() on this test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(PowerOnDefaults)
{
    // display test
    DUMP_DEBUG("##### PowerOn Defaults ############################################\n");

	bool is_phx = isDCTMx();
	PinML temp_pinhf, temp_pinhf_mh;
	if(is_phx)
	{
		temp_pinhf = "pinhf5";
		temp_pinhf_mh = "pinmh3";
	}
	else
	{
		temp_pinhf = "pinhf1";
		temp_pinhf_mh = "pinhf1";
	}
    
    struct TEST
    {
	PinML         pin;
	DSP_FUNCTION  function;
	const char*   description;
    }
    test[] = 
	{ 
	    { pinhf1, DSP_FUNCTION_DC, "----- PowerOn Defaults DC Source ----------------------------------\n" },
	    { pinmh1, DSP_FUNCTION_DC, "----- PowerOn Defaults DC Measure ---------------------------------\n" },
	    { temp_pinhf, DSP_FUNCTION_AC, "----- PowerOn Defaults AC Source ----------------------------------\n" },
	    { temp_pinhf_mh, DSP_FUNCTION_AC, "----- PowerOn Defaults AC Measure ---------------------------------\n" },
	};

    short tests = sizeof(test) / sizeof(TEST);

    for (short i = 0; i < tests; i++)
    {
		DUMP_DEBUG(test[i].description);
		//DSP.Initialize(test[i].pin);    // this line commented out intentionally
		DSP.SetFunction(test[i].pin, test[i].function);

		CHECK_EQUAL(DSP_CONFIG_DIRECT,  DSP.GetConfiguration(test[i].pin));
		CHECK_EQUAL(DSP_DZ_LOCAL,       DSP.GetConnectDZMode(test[i].pin));
		CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_TO_ABUS));
		CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_ABUS_TO_DUT));
		CHECK_EQUAL(DSP_MODE_SE_REMOTE, DSP.GetConnectMode(test[i].pin, DSP_TO_DUT));
		CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_LOOPBACK));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_TO_ABUS));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_ABUS_TO_DUT));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_TO_DUT));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_LOOPBACK));
		CHECK_CLOSE(0.0,                DSP.GetDUTImpedance(test[i].pin),         0.000001);
		
	#if 0  // will have to get the value thru property manager
		CHECK_EQUAL(DSP_FILTER_BYPASS,  DSP.GetFilter("wavename", test[i].pin));   // cannot check; returns value from wfrmgr
		CHECK_CLOSE(0.0,                DSP.GetRange ("wavename", test[i].pin));   // cannot check; returns value from wfrmgr
	#endif

		CHECK_EQUAL(test[i].function,   DSP.GetFunction(test[i].pin));
		CHECK_CLOSE(UTL_FAIL_VALUE,     DSP.GetInvalidMeasureValue(test[i].pin),  0.000001);
		CHECK_CLOSE(0.0,                DSP.GetCommonModeOffset(test[i].pin),     0.000001);
		CHECK_EQUAL(DSP_OFFSET_GROUND,  DSP.GetOffsetMode(test[i].pin));
		CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(test[i].pin));
		CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(test[i].pin));
		CHECK_EQUAL("",                 DSP.GetSelectedPatternNames(test[i].pin));
		CHECK_CLOSE(0.0,                DSP.GetTriggerDelay(test[i].pin),         0.000001);
		CHECK_EQUAL(DSP_TRIGGER_SYNCBUS,DSP.GetTriggerSource(test[i].pin, DSP_TRIGGER_START));
		CHECK_EQUAL(DSP_TRIGGER_SYNCBUS,DSP.GetTriggerSource(test[i].pin, DSP_TRIGGER_STEP));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetTriggerConnectState(test[i].pin, DSP_TRIGGER_START));
		CHECK_EQUAL(CONNECT_OFF,        DSP.GetTriggerConnectState(test[i].pin, DSP_TRIGGER_STEP));
		CHECK_EQUAL("",                 DSP.GetTriggerSyncRef(test[i].pin, DSP_TRIGGER_START));
		CHECK_EQUAL("",                 DSP.GetTriggerSyncRef(test[i].pin, DSP_TRIGGER_STEP));
		CHECK_EQUAL(DSP_TRIGGER_RISING, DSP.GetTriggerEvent(test[i].pin, DSP_TRIGGER_START));
		CHECK_EQUAL(DSP_TRIGGER_RISING, DSP.GetTriggerEvent(test[i].pin, DSP_TRIGGER_STEP));

		if ( test[i].pin == pinmh1 )
			CHECK_EQUAL(false,          DSP.GetMeasureInvertFlag(test[i].pin));
    }

    // timeout
    CHECK_CLOSE(1.0,   DSP.GetTimeout(),  0.0000001);

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CACHE ONLY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CacheOnly)
{
  // display test
  DUMP_DEBUG("##### Cache Only ##################################################\n");

  // invalid measure value
  DSP.SetInvalidMeasureValue(pinmh1, 1.2);
  CHECK(DSP.GetInvalidMeasureValue(pinmh1) == M1D(1.2, 1.2));

  // timeout
  DSP.SetTimeout(2.2);
  CHECK(DSP.GetTimeout() == S(2.2));

  // trigger delay
  DSP.SetTriggerDelay(pinmh1, 1e-3);
  CHECK(DSP.GetTriggerDelay(pinmh1) == M1D(1e-3, 1e-3));

  // sample clock
  //DSP.SetFunction(pinhf12, DSP_FUNCTION_DC);
  //DSP.SetClockSource(pinhf12, DSP_CLOCK_INTERNAL);
  //CHECK(DSP.GetClockSource(pinmh1) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
  //DSP.SetClockSourceSyncRef(pinmh1, "sync1");
  //CHECK(DSP.GetClockSourceSyncRef(pinmh1) == S("sync1"));
  //DSP.SetFunction(pinhf12, DSP_FUNCTION_AC);
  //DSP.SetClockSource(pinmh1, DSP_CLOCK_AWG);
  //CHECK(DSP.GetClockSource(pinmh1) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_AWG, DSP_CLOCK_AWG));
  //DSP.SetClockSourceSyncRef(pinmh1, "sync2");
  //CHECK(DSP.GetClockSourceSyncRef(pinmh1) == S("sync2"));
}

namespace {
	bool findSubStr(const char *s1, const char *s2) {
		char c, match(*s2++);
		while ((c = *s1++) && (c != match));
		if (c != 0)
			while ((c = *s1++) && (match = *s2++) && (match == c));			
		return (match == 0) && (c != 0);
	}

	const std::string &findMtxRlyName(const Core::Resource &rsrc) {
		std::vector<const Core::ResourceId*> rIds;
		Core::ResourceManager::Reference().findIntersectingResources(rsrc, rIds);
		for(int i(0); i< rIds.size(); ++i)
			if (findSubStr(rIds[i]->getName().c_str(), ".MtxHw_C"))
				return rIds[i]->getName();
		return rsrc.getName();
	}

	void dumpSMTX_State(const char *name, const PinML &pins) {
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());

		if (isDumpDebug()) std::cout<<"\n "<<name<<" == "<<pins.GetName()<<" > "<<
			UTL_RESOURCE_MANAGER::instance()->GetResourceName(utl_PinSRec::Lookup(ipinRsrc.getFirstResourceItem()).GetResource())
				 <<std::endl;

		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		for(Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
			Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
			if (!rbus) {
				if (isDumpDebug()) std::cout<<" No Matrix for slot:"<<sItr.getSlotId()<<std::endl;
				continue;
			}
			Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
			unsigned int aval(0);
			for(Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
				reg.setResource(*rItr);
				unsigned int rval(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY));
				aval |= rval;
				if (rval != 0)
					if (isDumpDebug()) std::cout<<" "<<findMtxRlyName(*rItr)<<" Rid["<<rItr.getIterId()<<":"
							 <<rItr.getIterId()-rItr.getRegisterBus().getBaseRsrc()<<"]  RLY="<<std::hex<<rval<<std::dec<<std::endl;
			}
			if (aval == 0)
				if (isDumpDebug()) std::cout<<" No Matrix programming for slot:"<<sItr.getSlotId()<<" MtxRsrcs:"<<mtxRsrcs<<std::endl;
		}
		if (isDumpDebug()) std::cout<<std::endl;
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACMsrProperties)
{
  // display test
    DUMP_DEBUG("##### AC Measure Properties #######################################\n");

	bool is_phx = isDCTMx();
	int numPins = 0;
	PinML temp_pinmh;
	if(is_phx)
	{
		temp_pinmh = "pinmh3";
		numPins = pinmh3.GetNumPins();
	}
	else
	{
		temp_pinmh = "pinmh1";
		numPins = pinmh1.GetNumPins();
	}

    // Set To AC
    DSP.SetFunction(pinmh1, DSP_FUNCTION_AC); // expect fail. This is a DC-Meas only pin on DCTMx
	if(is_phx)
	{
		DSP.SetFunction(pinmh3, DSP_FUNCTION_AC);
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinmh3) );
		CHECK_EQUAL ( DSP_FUNCTION_DC, DSP.GetFunction(pinmh1) );
	}
	else
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinmh1) );
	//if (DSP.GetFunction(pinmh1) != DSP_FUNCTION_DC) 
	//	std::cout<<"\n****Error: pinmh1 (DCTMDC) set to function: "<<DSP.GetFunction(pinmh1)
	//			 <<" expected: "<<DSPFunctionM1D(1, DSP_FUNCTION_DC)<<std::endl;

    DUMP_DEBUG("----- Connect() / Disconnect() / GetConnectState() ----------------\n");    
	if(is_phx)
		dumpSMTX_State("PreConnect", temp_pinmh);
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(temp_pinmh, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinmh, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-loopback", temp_pinmh);
    DSP.Disconnect(temp_pinmh, DSP_LOOPBACK);
	if(is_phx)
		dumpSMTX_State("Disconnect ACMeas-loopback", temp_pinmh);
    DSP.Connect(temp_pinmh, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinmh, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(temp_pinmh, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-Dut-Diff", temp_pinmh);
    DSP.Disconnect(temp_pinmh, DSP_TO_DUT  );              // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinmh, DSP_TO_DUT  ));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinmh, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Disconnect ACMeas-Dut", temp_pinmh);

    DUMP_DEBUG("----- GetConectionMode () -----------------------------------------\n");    
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE),   DSP.GetConnectMode(temp_pinmh, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-DUT-SE", temp_pinmh);
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE), DSP.GetConnectMode(temp_pinmh, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-DUT-DIFF", temp_pinmh);
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE  ), DSP.GetConnectMode(temp_pinmh, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-Loopback-SE", temp_pinmh);
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF), DSP.GetConnectMode(temp_pinmh, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Connect ACMeas-Loopback-DIFF", temp_pinmh);

    DUMP_DEBUG("----- GetConectDZMode () ------------------------------------------\n");    
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL), DSP.GetConnectDZMode(pinhf1));

    DUMP_DEBUG("----- GetClockReference () ----------------------------------------\n");    
    CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));

    DUMP_DEBUG("----- SetClockSource() / GetClockSource() -------------------------\n");    
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(temp_pinmh));
    DSP.SetClockSource(temp_pinmh, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(temp_pinmh));

    DUMP_DEBUG("----- GetOffsetMode()  --------------------------------------------\n");    
    DSP.SetOffsetMode(pinhf1, DSP_OFFSET_INTERNAL);          // valid
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinhf1));
    DSP.SetOffsetMode(pinhf1, DSP_OFFSET_GROUND  );          // valid
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_GROUND  ), DSP.GetOffsetMode(pinhf1));

    DUMP_DEBUG("----- GetCommonModeOffset()  --------------------------------------\n");    
    DSP.SetCommonModeOffset(pinhf1,   9.9);		     // valid
    CHECK_CLOSE(FloatM1D(numPins,  9.9), DSP.GetCommonModeOffset(pinhf1), 0.000001);
    DSP.SetCommonModeOffset(pinhf1,  -9.9);		     // valid
    CHECK_CLOSE(FloatM1D(numPins, -9.9), DSP.GetCommonModeOffset(pinhf1), 0.000001);
    DSP.SetCommonModeOffset(pinhf1,   0.0);		     // valid
    CHECK_CLOSE(FloatM1D(numPins,  0.0), DSP.GetCommonModeOffset(pinhf1), 0.000001);

    DUMP_DEBUG("----- SetTriggerDelay() / GetTriggerDelay()------------------------\n");    
    DSP.SetTriggerDelay(temp_pinmh, 0.1);
    CHECK_CLOSE(FloatM1D(numPins, 0.1), DSP.GetTriggerDelay(temp_pinmh), 0.0000001);
    DSP.SetTriggerDelay(temp_pinmh, 0.3);
    CHECK_CLOSE(FloatM1D(numPins, 0.3), DSP.GetTriggerDelay(temp_pinmh), 0.0000001);
}


TEST(ACSrcProperties)
{
    // display test
    DUMP_DEBUG("##### AC Source  Properties #######################################\n");

	bool is_phx = isDCTMx();
	int numPins = 0;
	PinML temp_pinhf;

	if(is_phx)
	{
		numPins = pinhf5.GetNumPins();
		temp_pinhf = pinhf5;
	}
	else
	{
		numPins = pinhf1.GetNumPins();
		temp_pinhf = pinhf1;
	}

	DSP.SetFunction(pinhf1, DSP_FUNCTION_AC); // expect fail. This is a DC-Src only pin on DCTMx
	if(is_phx)
	{
		// Set To AC
		DSP.SetFunction(pinhf5, DSP_FUNCTION_AC);
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinhf5) );
		CHECK_EQUAL ( DSP_FUNCTION_DC, DSP.GetFunction(pinhf1) );
		//if (DSP.GetFunction(pinhf1) != DSP_FUNCTION_DC) 
		//	std::cout<<"\n****Error: pinhf1 (DCTMDC) set to function: "<<DSP.GetFunction(pinhf1)
		//			 <<" expected: "<<DSPFunctionM1D(1, DSP_FUNCTION_DC)<<std::endl;
	}
	else
	{
		 // Set To DC
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinhf1) );
	}

    DUMP_DEBUG("----- Connect() / Disconnect() / GetConnectState() ----------------\n");    
    DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(temp_pinhf, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinhf, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-Loop", pinhf5);
    DSP.Disconnect(temp_pinhf, DSP_LOOPBACK);
    DSP.Connect(temp_pinhf, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-DUT remote", pinhf5);
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinhf, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(temp_pinhf, DSP_TO_DUT  ));
    DSP.Disconnect(temp_pinhf, DSP_TO_DUT  );              // valid
	if(is_phx)
		dumpSMTX_State("Disconnect ACSrc-DUT", pinhf5);
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinhf, DSP_TO_DUT  ));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(temp_pinhf, DSP_LOOPBACK));

    DUMP_DEBUG("----- GetConectionMode () -----------------------------------------\n");    
    DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE),   DSP.GetConnectMode(temp_pinhf, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-DUT-SE-Rem", pinhf5);
    DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE), DSP.GetConnectMode(temp_pinhf, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-DUT-DIFF-Rem", pinhf5);
    DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE  ), DSP.GetConnectMode(temp_pinhf, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-DUT-SE (local)", pinhf5);
    DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
	if(is_phx)
		dumpSMTX_State("Connect ACSrc-DUT-DIFF (local)", pinhf5);
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF), DSP.GetConnectMode(temp_pinhf, DSP_LOOPBACK));

    DUMP_DEBUG("----- GetConectDZMode () ------------------------------------------\n");    
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL), DSP.GetConnectDZMode(temp_pinhf));

    DUMP_DEBUG("----- GetClockReference () ----------------------------------------\n");    
    CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(temp_pinhf));

    DUMP_DEBUG("----- SetClockSource() / GetClockSource() -------------------------\n");    
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(temp_pinhf));
    DSP.SetClockSource(temp_pinhf, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(temp_pinhf));

    DUMP_DEBUG("----- GetOffsetMode()  --------------------------------------------\n");    
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_GROUND), DSP.GetOffsetMode(temp_pinhf));

    DUMP_DEBUG("----- GetCommonModeOffset()  --------------------------------------\n");    
    CHECK_CLOSE(FloatM1D(numPins, 0.0), DSP.GetCommonModeOffset(temp_pinhf), 0.000001);

    DUMP_DEBUG("----- SetTriggerDelay() / GetTriggerDelay()------------------------\n");    
    DSP.SetTriggerDelay(temp_pinhf, 0.1);
    CHECK_CLOSE(FloatM1D(numPins, 0.1), DSP.GetTriggerDelay(temp_pinhf), 0.0000001);
    DSP.SetTriggerDelay(temp_pinhf, 0.3);
    CHECK_CLOSE(FloatM1D(numPins, 0.3), DSP.GetTriggerDelay(temp_pinhf), 0.0000001);
}


TEST(DCMsrProperties)
{
    // display test
    DUMP_DEBUG("##### DC Measure Properties #######################################\n");

	bool is_phx = isDCTMx();
    int   numPins = pinmh1.GetNumPins();

    // Set To DC
	if(is_phx)
	{
		DSP.SetFunction(pinmh3, DSP_FUNCTION_DC); // expect fail. This is a AC-Meas only pin on DCTMx
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinmh3) );
		//if (DSP.GetFunction(pinmh3) != DSP_FUNCTION_AC) 
		//	std::cout<<"\n****Error: pinmh3 (DCTMAC) set to function: "<<DSP.GetFunction(pinmh3)
		//			 <<" expected: "<<DSPFunctionM1D(1, DSP_FUNCTION_AC)<<std::endl;
	}
    DSP.SetFunction(pinmh1, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSP_FUNCTION_DC, DSP.GetFunction(pinmh1) );

    DUMP_DEBUG("----- Connect() / Disconnect() / GetConnectState() ----------------\n");    
    DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinmh1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Loop Diff", pinmh1);

    DSP.Disconnect(pinmh1, DSP_LOOPBACK);
    DSP.Connect(pinmh1, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Dut Diff-Remote", pinmh1);
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinmh1, DSP_TO_DUT  ));
    DSP.Disconnect(pinmh1, DSP_TO_DUT  );              // valid
	if(is_phx)
		dumpSMTX_State("Disconnect DCMeas-Dut", pinmh1);
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_TO_DUT  ));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_LOOPBACK));

    DUMP_DEBUG("----- Connect() / GetConectionMode () ----------------------------\n");    
    DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF),   DSP.GetConnectMode(pinmh1, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Dut PsuedoDiff", pinmh1);
    DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE  ),   DSP.GetConnectMode(pinmh1, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Dut SE-Remote", pinmh1);
    DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE),   DSP.GetConnectMode(pinmh1, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Dut Diff-Remote", pinmh1);

    DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // valid
	if(is_phx)
		dumpSMTX_State("Connect DCMeas-Loop Psuedo-Remote", pinmh1);
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF), DSP.GetConnectMode(pinmh1, DSP_LOOPBACK));
    DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_SE         );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE         ), DSP.GetConnectMode(pinmh1, DSP_LOOPBACK));
    DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF       ), DSP.GetConnectMode(pinmh1, DSP_LOOPBACK));

    DUMP_DEBUG("----- ConnectDZ() / GetConnectDZMode() ----------------------------\n");
    DSP.ConnectDZ(pinmh1, DSP_DZ_REMOTE);             // valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pinmh1));
    DSP.ConnectDZ(pinmh1, DSP_DZ_LOCAL);              //valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL ), DSP.GetConnectDZMode(pinmh1));

    DUMP_DEBUG("----- GetClockReference () ----------------------------------------\n");    
    CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));

    DUMP_DEBUG("----- SetClockSource() / GetClockSource() -------------------------\n");    
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinmh1));
    DSP.SetClockSource(pinmh1, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinmh1));

    DUMP_DEBUG("----- GetOffsetMode()  --------------------------------------------\n");    
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_GROUND), DSP.GetOffsetMode(pinmh1));

    DUMP_DEBUG("----- GetCommonModeOffset()  --------------------------------------\n");    
    CHECK_CLOSE(FloatM1D(numPins, 0.0), DSP.GetCommonModeOffset(pinmh1), 0.000001);

    DUMP_DEBUG("----- SetTriggerDelay() / GetTriggerDelay()------------------------\n");    
    DSP.SetTriggerDelay(pinmh1, 0.1);
    CHECK_CLOSE(FloatM1D(numPins, 0.1), DSP.GetTriggerDelay(pinmh1), 0.0000001);
    DSP.SetTriggerDelay(pinmh1, 0.3);
    CHECK_CLOSE(FloatM1D(numPins, 0.3), DSP.GetTriggerDelay(pinmh1), 0.0000001);

    DUMP_DEBUG("----- ConnectTrigger() / DisconnectTrigger()-----------------------\n");    
    DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STEP ));  
    DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_STEP );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STEP ));  

	// Leave connected for measure test loopback to function.
}


TEST(DCSrcProperties)
{
    // display test
    DUMP_DEBUG("##### DC Source  Properties #######################################\n");

	bool is_phx = isDCTMx();
    int   numPins = pinhf1.GetNumPins();

    // Set To DC
	if(is_phx)
	{
		DSP.SetFunction(pinhf5, DSP_FUNCTION_DC); // expect fail. This is a AC-Src only pin on DCTMx
		CHECK_EQUAL ( DSP_FUNCTION_AC, DSP.GetFunction(pinhf5) );
		//if (DSP.GetFunction(pinhf5) != DSP_FUNCTION_AC) 
		//	std::cout<<"\n****Error: pinhf5 (DCTMAC) set to function: "<<DSP.GetFunction(pinhf5)
		//			 <<" expected: "<<DSPFunctionM1D(1, DSP_FUNCTION_AC)<<std::endl;
	}
    DSP.SetFunction(pinhf1, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSP_FUNCTION_DC, DSP.GetFunction(pinhf1) );

    DUMP_DEBUG("----- Connect() / Disconnect() / GetConnectState() ----------------\n");    
    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinhf1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Loop Diff", pinhf1);
    DSP.Disconnect(pinhf1, DSP_LOOPBACK);
	if(is_phx)
		dumpSMTX_State("Disconnect DCSrc-Loop", pinhf1);
    DSP.Connect(pinhf1, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinhf1, DSP_TO_DUT  ));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Dut Diff-Remote", pinhf1);
    DSP.Disconnect(pinhf1, DSP_TO_DUT  );              // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_TO_DUT  ));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Disconnect DCSrc-Dut ", pinhf1);

    DUMP_DEBUG("----- GetConectionMode () -----------------------------------------\n");    
    DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE),   DSP.GetConnectMode(pinhf1, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Dut SE Remote", pinhf1);
    DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE), DSP.GetConnectMode(pinhf1, DSP_TO_DUT));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Dut Diff Remote", pinhf1);
    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE  ), DSP.GetConnectMode(pinhf1, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Loop SE local", pinhf1);
    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF), DSP.GetConnectMode(pinhf1, DSP_LOOPBACK));
	if(is_phx)
		dumpSMTX_State("Connect DCSrc-Loop Diff local", pinhf1);

    DUMP_DEBUG("----- GetConectDZMode () ------------------------------------------\n");    
    DSP.ConnectDZ(pinmh1, DSP_DZ_REMOTE);             // valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pinmh1));
    DSP.ConnectDZ(pinmh1, DSP_DZ_LOCAL);              //valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL ), DSP.GetConnectDZMode(pinmh1));

    DUMP_DEBUG("----- GetClockReference () ----------------------------------------\n");    
    CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));

    DUMP_DEBUG("----- SetClockSource() / GetClockSource() -------------------------\n");    
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinhf1));
    DSP.SetClockSource(pinhf1, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinhf1));

    DUMP_DEBUG("----- GetOffsetMode()  --------------------------------------------\n");    
    DSP.SetOffsetMode(pinhf1, DSP_OFFSET_INTERNAL);          // valid
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinhf1));
    DSP.SetOffsetMode(pinhf1, DSP_OFFSET_GROUND  );          // valid
    CHECK_EQUAL(DSPOffsetModeM1D(numPins, DSP_OFFSET_GROUND  ), DSP.GetOffsetMode(pinhf1));

    DUMP_DEBUG("----- GetCommonModeOffset()  --------------------------------------\n");    
    DSP.SetCommonModeOffset(pinhf1,  10.9);                  // valid
    CHECK_CLOSE(FloatM1D(numPins,   10.9), DSP.GetCommonModeOffset(pinhf1), 0.000001);
    DSP.SetCommonModeOffset(pinhf1, -10.9);                  // valid
    CHECK_CLOSE(FloatM1D(numPins,  -10.9), DSP.GetCommonModeOffset(pinhf1), 0.000001);
    DSP.SetCommonModeOffset(pinhf1,   0.0);                  // valid
    CHECK_CLOSE(FloatM1D(numPins,    0.0), DSP.GetCommonModeOffset(pinhf1), 0.000001);

    DUMP_DEBUG("----- SetTriggerDelay() / GetTriggerDelay()------------------------\n");    
    DSP.SetTriggerDelay(pinhf1, 0.1);
    CHECK_CLOSE(FloatM1D(numPins, 0.1), DSP.GetTriggerDelay(pinhf1), 0.0000001);
    DSP.SetTriggerDelay(pinhf1, 0.3);
    CHECK_CLOSE(FloatM1D(numPins, 0.3), DSP.GetTriggerDelay(pinhf1), 0.0000001);

    DUMP_DEBUG("----- ConnectTrigger() / DisconnectTrigger()-----------------------\n");    
    DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STEP ));  
    DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_STEP );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STEP ));  
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WAVEFORMS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Waveforms)
{
  // display test
  DUMP_DEBUG("##### Waveforms ###################################################\n");

  // source waveform
  //DSP.DefineSineWaveform("Wave1", pinhf1+pinhf2+pinhf3, 1.0, 0.1, 1e3, 0.2, 0);
  //CHECK(DSP.GetWaveformType("Wave1") == DSP_WAVEFORM_SINEWAVE);
  //DSP.SetRange("Wave1", 1.0);
  //CHECK(DSP.GetRange("Wave1", pinhf1) == M1D(1.0, 1.0));
  //DSP.DefineSineWaveform("Wave2", pinhf2+pinhf3+pinhf4, 2.0, 0.2, 10e3, 0.5, 0);
  //CHECK(DSP.GetWaveformType("Wave2") == DSP_WAVEFORM_SINEWAVE);
  //DSP.SetRange("Wave2", 2.0);
  //CHECK(DSP.GetRange("Wave2", pinhf1) == M1D(2.0, 2.0));

  // run waveform in simulation
  //DSP.Select("Wave1");
  //DSP.Prepare(pinhf1);
  //DSP.Start(pinhf1);
  //DSP.Wait(pinhf1);
  //FloatM2D sim_data(pinhf1.GetNumPins(), 100, 1.23);
  //bool simulation = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->GetSimulation();
  //UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->SetSimulation(true);
  //FloatM2D data = DSP.ReadWaveform("Wave1", pinhf1, sim_data);
  //CHECK(data == sim_data);

  // run waveform in hardware
  //DSP.Select("Wave1");
  //DSP.Prepare(pinhf1);
  //DSP.Start(pinhf1);
  //DSP.Wait(pinhf1);
  //UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->SetSimulation(false);
  //data = DSP.ReadWaveform("Wave1", pinhf1, sim_data);
  //UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->SetSimulation(simulation);

  // measure waveform
  DSP.DefineWaveform("wave", pinmh1);
  CHECK(DSP.GetWaveformType("wave") == DSP_WAVEFORM_REAL);
  CHECK(DSP.GetWaveformNames(pinmh1[0]) == S("wave"));
  DSP.SetPoints("wave", 1024);
  CHECK(DSP.GetPoints("wave") == M(1024, 1024));
  DSP.SetSamplesPerPoint("wave", 1, DSP_MEASURE_AVERAGE);
  CHECK(DSP.GetSamplesPerPoint("wave") == 1);
  DSP.Select("wave", pinmh1);
  DSP.Prepare();
  DSP.Start(pinmh1);
  DSP.GenerateInternalTriggers(pinmh1);
  DSP.Wait(pinmh1);
  FloatM2D data;
  FloatM2D sim_data(pinhf1.GetNumPins(), 100, 1.23);
  DSP.ReadWaveform("wave", pinmh1, data, sim_data);
  //CHECK(data == sim_data);
  DSP.DeleteWaveform("wave");
}

TEST(WaveformsMT)
{
	if(!isDCTMx())
		return;

  // display test
  DUMP_DEBUG("##### Waveforms MT###################################################\n");

  // measure waveform
  DSP.DefineWaveform("wave", mt_pins_dc_group_mh);
  CHECK(DSP.GetWaveformType("wave") == DSP_WAVEFORM_REAL);
  CHECK(DSP.GetWaveformNames(mt_pins_dc_group_mh[0]) == S("wave"));
  DSP.SetPoints("wave", 1024);
  CHECK(DSP.GetPoints("wave") == M(1024, 1024));
  DSP.SetSamplesPerPoint("wave", 1, DSP_MEASURE_AVERAGE);
  CHECK(DSP.GetSamplesPerPoint("wave") == 1);
  DSP.Select("wave", mt_pins_dc_group_mh);
  DSP.Prepare();
  DSP.Start(mt_pins_dc_group_mh);
  DSP.GenerateInternalTriggers(mt_pins_dc_group_mh);
  DSP.Wait(mt_pins_dc_group_mh);
  FloatM2D data;
  FloatM2D sim_data(mt_pins_dc_group_hf.GetNumPins(), 100, 1.23);
  DSP.ReadWaveform("wave", mt_pins_dc_group_mh, data, sim_data);
  //CHECK(data == sim_data);
  DSP.DeleteWaveform("wave");
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACMsrConstraints)
{
    // display test
    DUMP_DEBUG("##### AC Msr Constraints ##########################################\n");

	bool is_phx = isDCTMx();
	int numPins = 0;
	PinML temp_pinmh;
	if(is_phx)
	{
		numPins = pinmh2.GetNumPins();
		temp_pinmh = pinmh2;
	}
	else
	{
		numPins = pinmh1.GetNumPins();
		temp_pinmh = pinmh1;
	}

    unsigned idx     = 0;

    // Initialize
    DSP.Initialize(temp_pinmh);

    // Set To AC
    DSP.SetFunction(temp_pinmh, DSP_FUNCTION_AC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_AC), DSP.GetFunction(temp_pinmh) );

    // connection path
    DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
    DSP.Connect(temp_pinmh, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(temp_pinmh, DSP_DZ_LOCAL);              // not valid for AC; fault
    DSP.ConnectDZ(temp_pinmh, DSP_DZ_REMOTE);             // not valid for AC; fault
    DSP.GetConnectDZMode(temp_pinmh);                     // valid

    DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault
    DSP.Connect(temp_pinmh, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid

    DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault; updata DSP.h
    DSP.Connect(temp_pinmh, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h

    DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
    DSP.SetClockReference(temp_pinmh, DSP_CLOCK_REF_DDS1);        // not supported; should fault
    DSP.SetClockReference(temp_pinmh, DSP_CLOCK_REF_DDS2);        // not supported; should fault
    DSP.SetClockReference(temp_pinmh, DSP_CLOCK_REF_AUTO);        // valid
    DSP.GetClockReference(temp_pinmh);                            // valid

    DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
    DSP.SetClockSource(temp_pinmh, DSP_CLOCK_DUT     );           // not supported; should fault
    DSP.SetClockSource(temp_pinmh, DSP_CLOCK_EXTERNAL);           // not supported; should fault
    DSP.SetClockSource(temp_pinmh, DSP_CLOCK_INTERNAL);           // valid
    
    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 20.0);                           
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 1e6);
    DSP.Select("capture1", temp_pinmh);
    DSP.Prepare();                                           // fault; range is greater than 16V for AC

		// sine should not fault for measure because of null waveform (to be fixed)
    //DUMP_DEBUG("----- DefineSineWaveform() ---------------------------------------------\n");  
    //DSP.DefineSineWaveform("SineWave1", temp_pinmh, 1.0, 0.0, 10e3, 0.0, 256);
    //DSP.Select("SineWave1", temp_pinmh);
    //DSP.Prepare();                       // fault; SineWaveformm is not supported in AC MSR

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", temp_pinmh, 0.0, 1.0, 256);
    DSP.Select("RampWave1", temp_pinmh);
    DSP.Prepare();                       // fault; RampWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", temp_pinmh, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", temp_pinmh);
    DSP.Prepare();                       // fault; TriangleWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", temp_pinmh);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- SetSampleRate() ---------------------------------------------\n");
    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 1.001e6);
    DSP.Select("capture1", temp_pinmh);
    DSP.Prepare();                       // fault Sample rate greater than 1MHz

    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 499e3);
    DSP.Select("capture1", temp_pinmh);
    DSP.Prepare();                       // fault; Sample Rate less than 500KHz

    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 501e3);
    DSP.Select("capture1", temp_pinmh);
    DSP.Prepare();                       // valid; Sample Rate between 500KHz and 1MHz

	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(temp_pinmh, DSP_OFFSET_DUT_REF );          // fault - not valid for measure pin
	DSP.SetOffsetMode(temp_pinmh, DSP_OFFSET_DUT     );          // fault - not valid for measure pin
	DSP.SetOffsetMode(temp_pinmh, DSP_OFFSET_GROUND  );          // fault - not valid for measure pin
	DSP.SetOffsetMode(temp_pinmh, DSP_OFFSET_INTERNAL);          // fault - not valid for measure pin

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(temp_pinmh,  11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(temp_pinmh,  10.9);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(temp_pinmh, -11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(temp_pinmh, -10.9);          // fault - not valid for measure pin

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_STEP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(temp_pinmh, DSP_TRIGGER_STEP ));  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(temp_pinmh, DSP_TRIGGER_START));  // valid
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinmh, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinmh, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinmh, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(temp_pinmh, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(temp_pinmh);                         

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(temp_pinmh, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinmh, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinmh, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinmh, DSP_TRIGGER_STEP );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinmh, DSP_TRIGGER_START);  // valid

    DUMP_DEBUG("----- SetFilter() -------------------------------------------------\n");
    DSP.DeleteWaveform("capture1");
    DSP.DefineWaveform("capture1", temp_pinmh);
    DSP.SetRange("capture1", 5.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSamplesPerPoint("capture1", 1, DSP_MEASURE_AVERAGE);
    DSP.SetSampleRate("capture1", 1e6);
    DSP.SetFilter("capture1", DSP_FILTER_NOISE, 0.0);                                 // fault - not supported
    DSP.Select("capture1", temp_pinmh);                                                  
    DSP.Prepare();
    //DSP.Start(temp_pinmh);
    DSP.SetFilter("capture1", DSP_FILTER_BANDPASS, 1e6);                              // fault - not supported
    DSP.Select("capture1", temp_pinmh);                                                  
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BYPASS  , 1e6);                              // valid
    DSP.Select("capture1", temp_pinmh);                                                  
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_LOW_PASS, 1e6);                              // valid
    DSP.Select("capture1", temp_pinmh);                                                  
    DSP.Prepare();

    DSP.DeleteWaveform("capture1");
    //DSP.DeleteWaveform("SineWave1");
    DSP.DeleteWaveform("TriangleWave1");
    DSP.DeleteWaveform("RampWave1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(temp_pinmh, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(temp_pinmh, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(temp_pinmh, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(temp_pinmh, DSP_TO_DUT  );              // valid
	DSP.Disconnect(temp_pinmh, DSP_LOOPBACK);              // valid
}

/*
TEST(ACMsrConstraintsMT)
{
    // display test
    DUMP_DEBUG("##### AC Msr Constraints MT ##########################################\n");

    unsigned idx     = 0;
    int      numPins = mt_pins_ac_group_mh.GetNumPins();

    // Initialize
    DSP.Initialize(mt_pins_ac_group_mh);

    // Set To AC
    DSP.SetFunction(mt_pins_ac_group_mh, DSP_FUNCTION_AC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_AC), DSP.GetFunction(mt_pins_ac_group_mh) );

    // connection path
    DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(mt_pins_ac_group_mh, DSP_DZ_LOCAL);              // not valid for AC; fault
    DSP.ConnectDZ(mt_pins_ac_group_mh, DSP_DZ_REMOTE);             // not valid for AC; fault
    DSP.GetConnectDZMode(mt_pins_ac_group_mh);                     // valid

    DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid

    DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault; updata DSP.h
    DSP.Connect(mt_pins_ac_group_mh, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h

    DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
    DSP.SetClockReference(mt_pins_ac_group_mh, DSP_CLOCK_REF_DDS1);        // not supported; should fault
    DSP.SetClockReference(mt_pins_ac_group_mh, DSP_CLOCK_REF_DDS2);        // not supported; should fault
    DSP.SetClockReference(mt_pins_ac_group_mh, DSP_CLOCK_REF_AUTO);        // valid
    DSP.GetClockReference(mt_pins_ac_group_mh);                            // valid

    DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
    DSP.SetClockSource(mt_pins_ac_group_mh, DSP_CLOCK_DUT     );           // not supported; should fault
    DSP.SetClockSource(mt_pins_ac_group_mh, DSP_CLOCK_EXTERNAL);           // not supported; should fault
    DSP.SetClockSource(mt_pins_ac_group_mh, DSP_CLOCK_INTERNAL);           // valid
    
    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 20.0);                           
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 1e6);
    DSP.Select("capture1", mt_pins_ac_group_mh);
    DSP.Prepare();                                           // fault; range is greater than 16V for AC

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", mt_pins_ac_group_mh, 0.0, 1.0, 256);
    DSP.Select("RampWave1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // fault; RampWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", mt_pins_ac_group_mh, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // fault; TriangleWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- SetSampleRate() ---------------------------------------------\n");
    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 1.001e6);
    DSP.Select("capture1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // fault Sample rate greater than 1MHz

    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 499e3);
    DSP.Select("capture1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // fault; Sample Rate less than 500KHz

    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 16.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSampleRate("capture1", 501e3);
    DSP.Select("capture1", mt_pins_ac_group_mh);
    DSP.Prepare();                       // valid; Sample Rate between 500KHz and 1MHz

	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(mt_pins_ac_group_mh, DSP_OFFSET_DUT_REF );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_ac_group_mh, DSP_OFFSET_DUT     );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_ac_group_mh, DSP_OFFSET_GROUND  );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_ac_group_mh, DSP_OFFSET_INTERNAL);          // fault - not valid for measure pin

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(mt_pins_ac_group_mh,  11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_ac_group_mh,  10.9);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_ac_group_mh, -11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_ac_group_mh, -10.9);          // fault - not valid for measure pin

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STEP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON), DSP.GetTriggerConnectState(mt_pins_ac_group_mh, DSP_TRIGGER_STEP ));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_ac_group_mh, DSP_TRIGGER_START));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_ac_group_mh, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_ac_group_mh, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_ac_group_mh, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(mt_pins_ac_group_mh);                         

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_STEP );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_ac_group_mh, DSP_TRIGGER_START);  // valid

    DUMP_DEBUG("----- SetFilter() -------------------------------------------------\n");
    DSP.DeleteWaveform("capture1");
    DSP.DefineWaveform("capture1", mt_pins_ac_group_mh);
    DSP.SetRange("capture1", 5.0);
    DSP.SetPoints("capture1", 4096);
    DSP.SetSamplesPerPoint("capture1", 1, DSP_MEASURE_AVERAGE);
    DSP.SetSampleRate("capture1", 1e6);
    DSP.SetFilter("capture1", DSP_FILTER_NOISE, 0.0);                                 // fault - not supported
    DSP.Select("capture1", mt_pins_ac_group_mh);                                                  
    DSP.Prepare();
    //DSP.Start(mt_pins_ac_group_mh);
    DSP.SetFilter("capture1", DSP_FILTER_BANDPASS, 1e6);                              // fault - not supported
    DSP.Select("capture1", mt_pins_ac_group_mh);                                                  
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BYPASS  , 1e6);                              // valid
    DSP.Select("capture1", mt_pins_ac_group_mh);                                                  
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_LOW_PASS, 1e6);                              // valid
    DSP.Select("capture1", mt_pins_ac_group_mh);                                                  
    DSP.Prepare();

    DSP.DeleteWaveform("capture1");
    //DSP.DeleteWaveform("SineWave1");
    DSP.DeleteWaveform("TriangleWave1");
    DSP.DeleteWaveform("RampWave1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(mt_pins_ac_group_mh, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(mt_pins_ac_group_mh, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(mt_pins_ac_group_mh, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(mt_pins_ac_group_mh, DSP_TO_DUT  );              // valid
	DSP.Disconnect(mt_pins_ac_group_mh, DSP_LOOPBACK);              // valid
}
*/
TEST(ACSrcConstraints)
{
    // display test
    DUMP_DEBUG("##### AC Src Constraints ##########################################\n");

	bool is_phx = isDCTMx();
	int numPins = 0;
	PinML temp_pinhf;
	if(is_phx)
	{
		numPins = pinhf2.GetNumPins();
		temp_pinhf = pinhf2;
	}
	else
	{
		numPins = pinhf1.GetNumPins();
		temp_pinhf = pinhf1;
	}
    unsigned idx     = 0;

    // Initialize
    DSP.Initialize(temp_pinhf);

    // Set To DC
    DSP.SetFunction(temp_pinhf, DSP_FUNCTION_AC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_AC), DSP.GetFunction(temp_pinhf) );

    // connection path
	DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
	DSP.Connect(temp_pinhf, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault
	DSP.Disconnect(temp_pinhf, DSP_LOOPBACK);

	DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
	DSP.ConnectDZ(temp_pinhf, DSP_DZ_LOCAL);              // not valid for AC - fault
	DSP.ConnectDZ(temp_pinhf, DSP_DZ_REMOTE);             // not valid for AC - fault
	DSP.GetConnectDZMode(temp_pinhf);                     // valid

	DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
	DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault

    DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE),   DSP.GetConnectMode(temp_pinhf, DSP_TO_DUT));
    DSP.Connect(temp_pinhf, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE), DSP.GetConnectMode(temp_pinhf, DSP_TO_DUT));

	DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
	DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
	DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h
	DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // not supported in AC; fault;  updata DSP.h

    DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE  ), DSP.GetConnectMode(temp_pinhf, DSP_LOOPBACK));
    DSP.Connect(temp_pinhf, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF), DSP.GetConnectMode(temp_pinhf, DSP_LOOPBACK));

	DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
	DSP.SetClockReference(temp_pinhf, DSP_CLOCK_REF_DDS1);        // not supported; should fault
	DSP.SetClockReference(temp_pinhf, DSP_CLOCK_REF_DDS2);        // not supported; should fault
	DSP.SetClockReference(temp_pinhf, DSP_CLOCK_REF_AUTO);        // valid

	DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
	DSP.SetClockSource(temp_pinhf, DSP_CLOCK_DUT     );           // not supported; should fault
	DSP.SetClockSource(temp_pinhf, DSP_CLOCK_EXTERNAL);           // not supported; should fault
	DSP.SetClockSource(temp_pinhf, DSP_CLOCK_AWG     );           // not supported; valid only for AC Msr; should fault
	DSP.SetClockSource(temp_pinhf, DSP_CLOCK_INTERNAL);           // valid

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", temp_pinhf, 0.0, 1.0, 256);
    DSP.Select("RampWave1", temp_pinhf);
    DSP.Prepare();                       // fault; RampWaveform is not supported in AC SRC

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", temp_pinhf, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", temp_pinhf);
    DSP.Prepare();                       // fault; TriangleWaveform is not supported in AC SRC

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", temp_pinhf);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", temp_pinhf);
    DSP.Prepare();                       // fault; ArbitraryWaveform is not supported in AC SRC

    DUMP_DEBUG("----- DefineSineWaveform() ----------------------------------------\n");  
    DSP.DefineSineWaveform("SineWave1", temp_pinhf, 1.0, 0.0, 10e3, 0.0, 256);
    DSP.Select("SineWave1", temp_pinhf);
    DSP.Prepare();                       // valid; only SineWaveformm is ssupported in AC SRC

    DUMP_DEBUG("----- SineWaveform Amplitude --------------------------------------\n");
    DSP.DefineSineWaveform("Wave1", temp_pinhf, 12.0, 7.3, 12.5e3, 25.7, 0);
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();                                            // invalid amplitude (>11V); should fault on prepare
    
    // dc offset constraint
    DUMP_DEBUG("----- Waveform DC Offset ------------------------------------------\n");
    DSP.DeleteWaveform("Wave1");
    DSP.DefineSineWaveform("Wave1", temp_pinhf, 1.9, -11.5, 1.7e3, -13.2, 0);
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();                                           // invalid offset (>11V); should fault on prepare

    // frequency constraint
    DUMP_DEBUG("----- Waveform Frequency ------------------------------------------\n");
    DSP.DeleteWaveform("Wave1");
    DSP.DefineSineWaveform("Wave1", temp_pinhf, -3.7, 1.8, 52e3, 33.2, 0);
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();                                           // invalid tone freq (>50KHz); should fault on prepare

    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DeleteWaveform("Wave1");
    DSP.DefineSineWaveform("Wave1", temp_pinhf, 1.0, 0.1, 1e3, 0.2, 0);
    DSP.SetRange("Wave1", 12.0);
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();
    DSP.SetRange("Wave1", 11.0);
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();                                           // should be valid

	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(temp_pinhf, DSP_OFFSET_DUT_REF );          // fault
	DSP.SetOffsetMode(temp_pinhf, DSP_OFFSET_DUT     );          // fault
	DSP.SetOffsetMode(temp_pinhf, DSP_OFFSET_INTERNAL);          // valid
	DSP.SetOffsetMode(temp_pinhf, DSP_OFFSET_GROUND  );          // valid

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(temp_pinhf,  10.1);                  // fault - out of range
	DSP.SetCommonModeOffset(temp_pinhf, -10.1);		     // fault - out of range
	DSP.SetCommonModeOffset(temp_pinhf,   9.9);		     // valid
	DSP.SetCommonModeOffset(temp_pinhf,   0.0);		     // valid

	DUMP_DEBUG("----- ConnectTrigger() Trigger Type -------------------------------\n");
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_STEP,  1024, 20e-6);  // fault - not supported
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(temp_pinhf, DSP_TRIGGER_STEP ));  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(temp_pinhf, DSP_TRIGGER_START));  // valid
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinhf, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinhf, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(temp_pinhf, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(temp_pinhf, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(temp_pinhf, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinhf, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinhf, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinhf, DSP_TRIGGER_STEP );  // fault - not supported
	DSP.DisconnectTrigger(temp_pinhf, DSP_TRIGGER_START);  // valid

	DUMP_DEBUG("----- GetMeasureInvertFlag() --------------------------------------\n");
	DSP.GetMeasureInvertFlag(temp_pinhf);                  // fault - not valid for source pin

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(temp_pinhf);                     // fault - not valid for source pin

    DUMP_DEBUG("----- SetFilter() -------------------------------------------------\n");
    DSP.SetFilter("Wave1", DSP_FILTER_BYPASS  , 0.0);                              // fault - not valid for source pin
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();
    DSP.SetFilter("Wave1", DSP_FILTER_LOW_PASS, 1e6);                              // fault - not valid for source pin
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();
    DSP.SetFilter("Wave1", DSP_FILTER_BANDPASS, 1e6);                              // fault - not valid for source pin
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();
    DSP.SetFilter("Wave1", DSP_FILTER_NOISE   , 1e6);                              // fault - not valid for source pin
    DSP.Select("Wave1", temp_pinhf);
    DSP.Prepare();

    DSP.DeleteWaveform("Wave1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(temp_pinhf, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(temp_pinhf, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(temp_pinhf, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(temp_pinhf, DSP_TO_DUT  );              // valid
	DSP.Disconnect(temp_pinhf, DSP_LOOPBACK);              // valid
}

TEST(DCMsrConstraints)
{
	// display test
    DUMP_DEBUG("##### DC Msr Constraints ##########################################\n");

    unsigned idx     = 0;
    int      numPins = pinmh1.GetNumPins();

    // Initialize
    DSP.Initialize(pinmh1);

    // Set To DC
    DSP.SetFunction(pinmh1, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_DC), DSP.GetFunction(pinmh1) );

    // connection path
	DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
	DSP.Connect(pinmh1, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(pinmh1, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(pinmh1, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault

    DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinmh1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_TO_DUT  ));
    DSP.Disconnect(pinmh1, DSP_LOOPBACK);
    DSP.Connect(pinmh1, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinmh1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinmh1, DSP_TO_DUT  ));

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(pinmh1, DSP_DZ_LOCAL);              //valid
    DSP.ConnectDZ(pinmh1, DSP_DZ_REMOTE);             // valid

	DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
	DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
	DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
	DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid

	DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
	DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
	DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h
	DSP.Connect(pinmh1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid

	DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinmh1));
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_DDS1);        // not supported; should fault
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_DDS2);        // not supported; should fault
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_AUTO);        // valid
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinmh1));

	DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
	DSP.SetClockSource(pinmh1, DSP_CLOCK_DUT     );           // not supported; should fault
	DSP.SetClockSource(pinmh1, DSP_CLOCK_EXTERNAL);           // not supported; should fault
	DSP.SetClockSource(pinmh1, DSP_CLOCK_AWG     );           // only valid in AC msr; should fault
	DSP.SetClockSource(pinmh1, DSP_CLOCK_INTERNAL);           // valid

    DUMP_DEBUG("----- DefineSineWaveform() ----------------------------------------\n");  
    DSP.DefineSineWaveform("SineWave1", pinmh1, 1.0, 0.0, 10e3, 0.0, 256);
    DSP.Select("SineWave1", pinmh1);
    DSP.Prepare();                       // fault; SineWaveformm is not supported in DC MSR

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", pinmh1, 0.0, 1.0, 256);
    DSP.Select("RampWave1", pinmh1);
    DSP.Prepare();                       // fault; RampWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", pinmh1, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", pinmh1);
    DSP.Prepare();                       // fault; TriangleWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", pinmh1);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineWaveform("capture1", pinmh1);
    DSP.SetRange("capture1", 12.0);
    DSP.SetPoints("capture1", 4096);
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();                                            // invalid range (>11V); should fault

	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(pinmh1, DSP_OFFSET_DUT_REF );          // fault - not valid for measure pin
	DSP.SetOffsetMode(pinmh1, DSP_OFFSET_DUT     );          // fault - not valid for measure pin
	DSP.SetOffsetMode(pinmh1, DSP_OFFSET_GROUND  );          // fault - not valid for measure pin
	DSP.SetOffsetMode(pinmh1, DSP_OFFSET_INTERNAL);          // fault - not valid for measure pin
	DSP.GetOffsetMode(pinmh1);                               // valid

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(pinmh1,  11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(pinmh1,  10.9);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(pinmh1, -11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(pinmh1, -10.9);          // fault - not valid for measure pin
	DSP.GetCommonModeOffset(pinmh1);                 // valid

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STEP ));  // no fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_START));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_START);  // fault - not supported - Update DSP.h
	DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_STEP );  // valid

	DUMP_DEBUG("----- GetMeasureInvertFlag() --------------------------------------\n");
	DSP.GetMeasureInvertFlag(pinmh1);                  // valid - only for measure pin

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(pinmh1); 
    DSP.ReadOverrangeFlag(pinmh1, DSP_OVERRANGE_HI_POS ); 
    DSP.ReadOverrangeFlag(pinmh1, DSP_OVERRANGE_HI_NEG ); 
    DSP.ReadOverrangeFlag(pinmh1, DSP_OVERRANGE_LO_POS ); 
    DSP.ReadOverrangeFlag(pinmh1, DSP_OVERRANGE_LO_NEG ); 

    DUMP_DEBUG("----- SetFilter() -------------------------------------------------\n");
    DSP.SetFilter("capture1", DSP_FILTER_LOW_PASS, 0.0);                              // valid
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BANDPASS, 1e6);                              // fault - not supported
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BYPASS  , 1e6);                              // valid
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_NOISE   , 1e6);                              // fault - not supported
    DSP.Select("capture1", pinmh1);
    DSP.Prepare();
    DSP.DeleteWaveform("capture1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(pinmh1, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(pinmh1, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(pinmh1, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(pinmh1, DSP_TO_DUT  );              // valid
	DSP.Disconnect(pinmh1, DSP_LOOPBACK);              // valid
}

/*
TEST(DCMsrConstraintsMT)
{
	// display test
    DUMP_DEBUG("##### DC Msr Constraints MT##########################################\n");

    unsigned idx     = 0;
    int      numPins = mt_pins_dc_group_mh.GetNumPins();

    // Initialize
    DSP.Initialize(mt_pins_dc_group_mh);

    // Set To DC
    DSP.SetFunction(mt_pins_dc_group_mh, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_DC), DSP.GetFunction(mt_pins_dc_group_mh) );

    // connection path
	DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault

    DSP.Connect(mt_pins_dc_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(mt_pins_dc_group_mh, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(mt_pins_dc_group_mh, DSP_TO_DUT  ));
    DSP.Disconnect(mt_pins_dc_group_mh, DSP_LOOPBACK);
    DSP.Connect(mt_pins_dc_group_mh, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(mt_pins_dc_group_mh, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(mt_pins_dc_group_mh, DSP_TO_DUT  ));

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(mt_pins_dc_group_mh, DSP_DZ_LOCAL);              //valid
    DSP.ConnectDZ(mt_pins_dc_group_mh, DSP_DZ_REMOTE);             // valid

	DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid

	DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
	DSP.Connect(mt_pins_dc_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_mh, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
	DSP.Connect(mt_pins_dc_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h
	DSP.Connect(mt_pins_dc_group_mh, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid

	DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(mt_pins_dc_group_mh));
	DSP.SetClockReference(mt_pins_dc_group_mh, DSP_CLOCK_REF_DDS1);        // not supported; should fault
	DSP.SetClockReference(mt_pins_dc_group_mh, DSP_CLOCK_REF_DDS2);        // not supported; should fault
	DSP.SetClockReference(mt_pins_dc_group_mh, DSP_CLOCK_REF_AUTO);        // valid
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(mt_pins_dc_group_mh));

	DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
	DSP.SetClockSource(mt_pins_dc_group_mh, DSP_CLOCK_DUT     );           // not supported; should fault
	DSP.SetClockSource(mt_pins_dc_group_mh, DSP_CLOCK_EXTERNAL);           // not supported; should fault
	DSP.SetClockSource(mt_pins_dc_group_mh, DSP_CLOCK_AWG     );           // only valid in AC msr; should fault
	DSP.SetClockSource(mt_pins_dc_group_mh, DSP_CLOCK_INTERNAL);           // valid

    DUMP_DEBUG("----- DefineSineWaveform() ----------------------------------------\n");  
    DSP.DefineSineWaveform("SineWave1", mt_pins_dc_group_mh, 1.0, 0.0, 10e3, 0.0, 256);
    DSP.Select("SineWave1", mt_pins_dc_group_mh);
    DSP.Prepare();                       // fault; SineWaveformm is not supported in DC MSR

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", mt_pins_dc_group_mh, 0.0, 1.0, 256);
    DSP.Select("RampWave1", mt_pins_dc_group_mh);
    DSP.Prepare();                       // fault; RampWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", mt_pins_dc_group_mh, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", mt_pins_dc_group_mh);
    DSP.Prepare();                       // fault; TriangleWaveform is not supported in AC MSR

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", mt_pins_dc_group_mh);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineWaveform("capture1", mt_pins_dc_group_mh);
    DSP.SetRange("capture1", 12.0);
    DSP.SetPoints("capture1", 4096);
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();                                            // invalid range (>11V); should fault

	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(mt_pins_dc_group_mh, DSP_OFFSET_DUT_REF );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_dc_group_mh, DSP_OFFSET_DUT     );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_dc_group_mh, DSP_OFFSET_GROUND  );          // fault - not valid for measure pin
	DSP.SetOffsetMode(mt_pins_dc_group_mh, DSP_OFFSET_INTERNAL);          // fault - not valid for measure pin
	DSP.GetOffsetMode(mt_pins_dc_group_mh);                               // valid

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(mt_pins_dc_group_mh,  11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_dc_group_mh,  10.9);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_dc_group_mh, -11.1);          // fault - not valid for measure pin
	DSP.SetCommonModeOffset(mt_pins_dc_group_mh, -10.9);          // fault - not valid for measure pin
	DSP.GetCommonModeOffset(mt_pins_dc_group_mh);                 // valid

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(mt_pins_dc_group_mh, DSP_TRIGGER_STEP ));  // no fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_dc_group_mh, DSP_TRIGGER_START));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_dc_group_mh, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_dc_group_mh, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_dc_group_mh, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_START);  // fault - not supported - Update DSP.h
	DSP.DisconnectTrigger(mt_pins_dc_group_mh, DSP_TRIGGER_STEP );  // valid

	DUMP_DEBUG("----- GetMeasureInvertFlag() --------------------------------------\n");
	DSP.GetMeasureInvertFlag(mt_pins_dc_group_mh);                  // valid - only for measure pin

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(mt_pins_dc_group_mh); 
    DSP.ReadOverrangeFlag(mt_pins_dc_group_mh, DSP_OVERRANGE_HI_POS ); 
    DSP.ReadOverrangeFlag(mt_pins_dc_group_mh, DSP_OVERRANGE_HI_NEG ); 
    DSP.ReadOverrangeFlag(mt_pins_dc_group_mh, DSP_OVERRANGE_LO_POS ); 
    DSP.ReadOverrangeFlag(mt_pins_dc_group_mh, DSP_OVERRANGE_LO_NEG ); 

    DUMP_DEBUG("----- SetFilter() -------------------------------------------------\n");
    DSP.SetFilter("capture1", DSP_FILTER_LOW_PASS, 0.0);                              // valid
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BANDPASS, 1e6);                              // fault - not supported
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_BYPASS  , 1e6);                              // valid
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();
    DSP.SetFilter("capture1", DSP_FILTER_NOISE   , 1e6);                              // fault - not supported
    DSP.Select("capture1", mt_pins_dc_group_mh);
    DSP.Prepare();
    DSP.DeleteWaveform("capture1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(mt_pins_dc_group_mh, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(mt_pins_dc_group_mh, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(mt_pins_dc_group_mh, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(mt_pins_dc_group_mh, DSP_TO_DUT  );              // valid
	DSP.Disconnect(mt_pins_dc_group_mh, DSP_LOOPBACK);              // valid
}
*/

TEST(DCSrcConstraints)
{
    // display test
    DUMP_DEBUG("##### DC Src Constraints ##########################################\n");

    unsigned idx     = 0;
    int      numPins = pinhf1.GetNumPins();

    // Initialize
    DSP.Initialize(pinhf1);

    // Set To DC
    DSP.SetFunction(pinhf1, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_DC), DSP.GetFunction(pinhf1) );

    // connection path
	DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
	DSP.Connect(pinhf1, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(pinhf1, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(pinhf1, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault

    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinhf1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_TO_DUT  ));
    DSP.Disconnect(pinhf1, DSP_LOOPBACK);
    DSP.Connect(pinhf1, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(pinhf1, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(pinhf1, DSP_TO_DUT  ));

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(pinhf1, DSP_DZ_LOCAL);              //valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL ), DSP.GetConnectDZMode(pinhf1));
    DSP.ConnectDZ(pinhf1, DSP_DZ_REMOTE);             // valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pinhf1));

	DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
	DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
	DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
	DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault

    DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF),   DSP.GetConnectMode(pinhf1, DSP_TO_DUT));
    DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE  ),   DSP.GetConnectMode(pinhf1, DSP_TO_DUT));
    DSP.Connect(pinhf1, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE),   DSP.GetConnectMode(pinhf1, DSP_TO_DUT));

	DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
	DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
	DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h

    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // valid; updata DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF),   DSP.GetConnectMode(pinhf1, DSP_LOOPBACK));
    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE         ),   DSP.GetConnectMode(pinhf1, DSP_LOOPBACK));
    DSP.Connect(pinhf1, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF       ),   DSP.GetConnectMode(pinhf1, DSP_LOOPBACK));

	DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));
	DSP.SetClockReference(pinhf1, DSP_CLOCK_REF_DDS1);        // not supported; should fault
	DSP.SetClockReference(pinhf1, DSP_CLOCK_REF_DDS2);        // not supported; should fault
	DSP.SetClockReference(pinhf1, DSP_CLOCK_REF_AUTO);        // valid
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));

	DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
	DSP.SetClockSource(pinhf1, DSP_CLOCK_DUT     );           // not supported; should fault
	DSP.SetClockSource(pinhf1, DSP_CLOCK_EXTERNAL);           // not supported; should fault
	DSP.SetClockSource(pinhf1, DSP_CLOCK_AWG     );           // only valid in AC Msr; should fault

    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinhf1));
    DSP.SetClockSource(pinhf1, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(pinhf1));

    DUMP_DEBUG("----- DefineSineWaveform() ----------------------------------------\n");  
    DSP.DefineSineWaveform("SineWave1", pinhf1, 1.0, 0.0, 10e3, 0.0, 256);
    DSP.Select("SineWave1", pinhf1);
    DSP.Prepare();                       // fault; SineWaveformm is not supported in DC SRC

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", pinhf1, 0.0, 1.0, 256);
    DSP.Select("RampWave1", pinhf1);
    DSP.Prepare();                       // valid; ramp and triangle waveforms are supported in DC SRC

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", pinhf1, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", pinhf1);
    DSP.Prepare();                       // valid; ramp and triangle waveforms are supported in DC SRC

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", pinhf1);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", pinhf1);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- Ramp Amplitude ----------------------------------------------\n");
    DSP.DefineRampWaveform("ramp1", pinhf1, -12.0, 12.0, 4096);
    DSP.Select("ramp1", pinhf1);
    DSP.Prepare();                                            // fault - ramp(12V) is greater than max(11V)

    DUMP_DEBUG("----- Ramp Amplitude w/ SetRange() --------------------------------\n");
    DSP.DefineRampWaveform("ramp1", pinhf1, -10.0, 10.0, 4096);
    DSP.SetRange("ramp1", -11.99);
    DSP.Select("ramp1", pinhf1);
    DSP.Prepare();                                            // fault - invalid range set

    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineRampWaveform("ramp1", pinhf1, -10.0, 10.0, 4096);
    DSP.SetRange("ramp1", 5.5);
    DSP.Select("ramp1", pinhf1);
    DSP.Prepare();                                            // fault - ramp is greater than range

    DSP.SetRange("ramp1", 10.0);
    DSP.Select("ramp1", pinhf1);
    DSP.Prepare();                                            // no fault

    DUMP_DEBUG("----- Triangle StartLevel  ----------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", pinhf1, -12.1, 1.0, 1024);
    DSP.Select("tri1", pinhf1);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle StartLevel  w/ SetRange() --------------------------\n");
    DSP.DefineTriangleWaveform("tri1", pinhf1,   0.0, 1.0, 1024);
    DSP.SetRange("tri1", 12.3);
    DSP.Select("tri1", pinhf1);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle StopLevel  -----------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", pinhf1, 0.0, 12.2, 1024);
    DSP.Select("tri1", pinhf1);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle Points  --------------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", pinhf1, -1.0, 1.0, 16*1024*1024);
    DSP.Select("tri1", pinhf1);
    DSP.Prepare();
 
	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(pinhf1, DSP_OFFSET_DUT_REF );          // fault
	DSP.SetOffsetMode(pinhf1, DSP_OFFSET_DUT     );          // fault
	DSP.SetOffsetMode(pinhf1, DSP_OFFSET_INTERNAL);          // valid
	DSP.SetOffsetMode(pinhf1, DSP_OFFSET_GROUND  );          // valid

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(pinhf1,  11.1);                  // fault - out of range
	DSP.SetCommonModeOffset(pinhf1, -11.1);                  // fault - out of range
	DSP.SetCommonModeOffset(pinhf1,  10.9);                  // valid
	DSP.SetCommonModeOffset(pinhf1,   0.0);                  // valid

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported - Update DSP.h
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(pinhf1, DSP_TRIGGER_STEP ));  // no fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(pinhf1, DSP_TRIGGER_START));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinhf1, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinhf1, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(pinhf1, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(pinhf1, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(pinhf1, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(pinhf1, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(pinhf1, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(pinhf1, DSP_TRIGGER_START);  // fault - not supported
	DSP.DisconnectTrigger(pinhf1, DSP_TRIGGER_STEP );  // valid

	DUMP_DEBUG("----- GetMeasureInvertFlag() --------------------------------------\n");
	DSP.GetMeasureInvertFlag(pinhf1);                              // fault - not valid for source pin

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(pinhf1);                              // fault - not valid for source pin

    DSP.DeleteWaveform("ramp1");
    DSP.DeleteWaveform("tri1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(pinhf1, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(pinhf1, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(pinhf1, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(pinhf1, DSP_TO_DUT  );              // valid
	DSP.Disconnect(pinhf1, DSP_LOOPBACK);              // valid
}

TEST(DCSrcConstraintsMT)
{
	if(!isDCTMx())
		return;

    // display test
    DUMP_DEBUG("##### DC Src Constraints MT##########################################\n");

    unsigned idx     = 0;
    int      numPins = mt_pins_dc_group_hf.GetNumPins();

    // Initialize
    DSP.Initialize(mt_pins_dc_group_hf);

    // Set To DC
    DSP.SetFunction(mt_pins_dc_group_hf, DSP_FUNCTION_DC);
    CHECK_EQUAL ( DSPFunctionM1D(numPins, DSP_FUNCTION_DC), DSP.GetFunction(mt_pins_dc_group_hf) );

    // connection path
	DUMP_DEBUG("----- Connection Path ---------------------------------------------\n");
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_COAX1, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_COAX2, DSP_MODE_DIFF);  // not supported; fault
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_COAX3, DSP_MODE_DIFF);  // not supported; fault

    DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(mt_pins_dc_group_hf, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(mt_pins_dc_group_hf, DSP_TO_DUT  ));
    DSP.Disconnect(mt_pins_dc_group_hf, DSP_LOOPBACK);
    DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT,   DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetConnectState(mt_pins_dc_group_hf, DSP_LOOPBACK));
    CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetConnectState(mt_pins_dc_group_hf, DSP_TO_DUT  ));

    DUMP_DEBUG("----- ConnectDZ() -------------------------------------------------\n");
    DSP.ConnectDZ(mt_pins_dc_group_hf, DSP_DZ_LOCAL);              //valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_LOCAL ), DSP.GetConnectDZMode(mt_pins_dc_group_hf));
    DSP.ConnectDZ(mt_pins_dc_group_hf, DSP_DZ_REMOTE);             // valid
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins, DSP_DZ_REMOTE), DSP.GetConnectDZMode(mt_pins_dc_group_hf));

	DUMP_DEBUG("----- Connection Mode (DSP_TO_DUT) --------------------------------\n");
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_SE         );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_DIFF       );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_DIFF_AC    );  // not supported; fault

    DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_TO_DUT));
    DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_SE_REMOTE  );  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE_REMOTE  ),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_TO_DUT));
    DSP.Connect(mt_pins_dc_group_hf, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);  // valid
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF_REMOTE),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_TO_DUT));

	DUMP_DEBUG("----- Connection Mode (DSP_LOOPBACK) ------------------------------\n");
	DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_DIFF_AC    );  // not supported; fault
	DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_SE_REMOTE  );  // not supported; fault; update DSP.h
	DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_DIFF_REMOTE);  // not supported; fault; update DSP.h

    DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_PSEUDO_DIFF);  // valid; updata DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_PSEUDO_DIFF),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_LOOPBACK));
    DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_SE         );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_SE         ),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_LOOPBACK));
    DSP.Connect(mt_pins_dc_group_hf, DSP_LOOPBACK, DSP_MODE_DIFF       );  // valid; update DSP.h
    CHECK_EQUAL(DSPConnectModeM1D(numPins, DSP_MODE_DIFF       ),   DSP.GetConnectMode(mt_pins_dc_group_hf, DSP_LOOPBACK));

	DUMP_DEBUG("----- SetClockReference() -----------------------------------------\n");
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(mt_pins_dc_group_hf));
	DSP.SetClockReference(mt_pins_dc_group_hf, DSP_CLOCK_REF_DDS1);        // not supported; should fault
	DSP.SetClockReference(mt_pins_dc_group_hf, DSP_CLOCK_REF_DDS2);        // not supported; should fault
	DSP.SetClockReference(mt_pins_dc_group_hf, DSP_CLOCK_REF_AUTO);        // valid
	CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(mt_pins_dc_group_hf));

	DUMP_DEBUG("----- SetClockSource() --------------------------------------------\n");
	DSP.SetClockSource(mt_pins_dc_group_hf, DSP_CLOCK_DUT     );           // not supported; should fault
	DSP.SetClockSource(mt_pins_dc_group_hf, DSP_CLOCK_EXTERNAL);           // not supported; should fault
	DSP.SetClockSource(mt_pins_dc_group_hf, DSP_CLOCK_AWG     );           // only valid in AC Msr; should fault

    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(mt_pins_dc_group_hf));
    DSP.SetClockSource(mt_pins_dc_group_hf, DSP_CLOCK_INTERNAL);           // valid
    CHECK_EQUAL(DSPClockSourceM1D(numPins, DSP_CLOCK_INTERNAL), DSP.GetClockSource(mt_pins_dc_group_hf));

    DUMP_DEBUG("----- DefineSineWaveform() ----------------------------------------\n");  
    DSP.DefineSineWaveform("SineWave1", mt_pins_dc_group_hf, 1.0, 0.0, 10e3, 0.0, 256);
    DSP.Select("SineWave1", mt_pins_dc_group_hf);
    DSP.Prepare();                       // fault; SineWaveformm is not supported in DC SRC

    DUMP_DEBUG("----- DefineRampWaveform() ----------------------------------------\n");  
    DSP.DefineRampWaveform("RampWave1", mt_pins_dc_group_hf, 0.0, 1.0, 256);
    DSP.Select("RampWave1", mt_pins_dc_group_hf);
    DSP.Prepare();                       // valid; ramp and triangle waveforms are supported in DC SRC

    DUMP_DEBUG("----- DefineTriangleWaveform() ------------------------------------\n");  
    DSP.DefineTriangleWaveform("TriangleWave1", mt_pins_dc_group_hf, 0.0, 1.0, 256);
    DSP.Select("TriangleWave1", mt_pins_dc_group_hf);
    DSP.Prepare();                       // valid; ramp and triangle waveforms are supported in DC SRC

    DUMP_DEBUG("----- DefineWaveform() --------------------------------------------\n");  
    DSP.DefineWaveform("capture1", mt_pins_dc_group_hf);
    DSP.SetRange("capture1", 1.0);
    DSP.SetPoints("capture1", 256);
    DSP.SetSampleRate("capture1", 1.00e6);
    DSP.Select("capture1", mt_pins_dc_group_hf);
    DSP.Prepare();                       // valid; only valid waveform type, arbitrary, for AC MSR

    DUMP_DEBUG("----- Ramp Amplitude ----------------------------------------------\n");
    DSP.DefineRampWaveform("ramp1", mt_pins_dc_group_hf, -12.0, 12.0, 4096);
    DSP.Select("ramp1", mt_pins_dc_group_hf);
    DSP.Prepare();                                            // fault - ramp(12V) is greater than max(11V)

    DUMP_DEBUG("----- Ramp Amplitude w/ SetRange() --------------------------------\n");
    DSP.DefineRampWaveform("ramp1", mt_pins_dc_group_hf, -10.0, 10.0, 4096);
    DSP.SetRange("ramp1", -11.99);
    DSP.Select("ramp1", mt_pins_dc_group_hf);
    DSP.Prepare();                                            // fault - invalid range set

    DUMP_DEBUG("----- SetRange() --------------------------------------------------\n");
    DSP.DefineRampWaveform("ramp1", mt_pins_dc_group_hf, -10.0, 10.0, 4096);
    DSP.SetRange("ramp1", 5.5);
    DSP.Select("ramp1", mt_pins_dc_group_hf);
    DSP.Prepare();                                            // fault - ramp is greater than range

    DSP.SetRange("ramp1", 10.0);
    DSP.Select("ramp1", mt_pins_dc_group_hf);
    DSP.Prepare();                                            // no fault

    DUMP_DEBUG("----- Triangle StartLevel  ----------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", mt_pins_dc_group_hf, -12.1, 1.0, 1024);
    DSP.Select("tri1", mt_pins_dc_group_hf);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle StartLevel  w/ SetRange() --------------------------\n");
    DSP.DefineTriangleWaveform("tri1", mt_pins_dc_group_hf,   0.0, 1.0, 1024);
    DSP.SetRange("tri1", 12.3);
    DSP.Select("tri1", mt_pins_dc_group_hf);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle StopLevel  -----------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", mt_pins_dc_group_hf, 0.0, 12.2, 1024);
    DSP.Select("tri1", mt_pins_dc_group_hf);
    DSP.Prepare();

    DUMP_DEBUG("----- Triangle Points  --------------------------------------------\n");
    DSP.DefineTriangleWaveform("tri1", mt_pins_dc_group_hf, -1.0, 1.0, 16*1024*1024);
    DSP.Select("tri1", mt_pins_dc_group_hf);
    DSP.Prepare();
 
	DUMP_DEBUG("----- SetOffsetMode() ---------------------------------------------\n");
	DSP.SetOffsetMode(mt_pins_dc_group_hf, DSP_OFFSET_DUT_REF );          // fault
	DSP.SetOffsetMode(mt_pins_dc_group_hf, DSP_OFFSET_DUT     );          // fault
	DSP.SetOffsetMode(mt_pins_dc_group_hf, DSP_OFFSET_INTERNAL);          // valid
	DSP.SetOffsetMode(mt_pins_dc_group_hf, DSP_OFFSET_GROUND  );          // valid

	DUMP_DEBUG("----- SetCommonModeOffset() ---------------------------------------\n");
	DSP.SetCommonModeOffset(mt_pins_dc_group_hf,  11.1);                  // fault - out of range
	DSP.SetCommonModeOffset(mt_pins_dc_group_hf, -11.1);                  // fault - out of range
	DSP.SetCommonModeOffset(mt_pins_dc_group_hf,  10.9);                  // valid
	DSP.SetCommonModeOffset(mt_pins_dc_group_hf,   0.0);                  // valid

	DUMP_DEBUG("----- ConnectTrigger() --------------------------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_GATE,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_NEXT,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STOP,  1024, 20e-6);  // fault - not supported
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_START, 1024, 20e-6);  // fault - not supported - Update DSP.h
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STEP,  1024, 20e-6);  // valid
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_ON ), DSP.GetTriggerConnectState(mt_pins_dc_group_hf, DSP_TRIGGER_STEP ));  // no fault
	CHECK_EQUAL(ConnectStateM1D(numPins, CONNECT_OFF), DSP.GetTriggerConnectState(mt_pins_dc_group_hf, DSP_TRIGGER_START));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(mt_pins_dc_group_hf, DSP_TRIGGER_STOP ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(mt_pins_dc_group_hf, DSP_TRIGGER_NEXT ));  // fault
	CHECK_EQUAL((int)UTL_VOID_VALUE, DSP.GetTriggerConnectState(mt_pins_dc_group_hf, DSP_TRIGGER_GATE ));  // fault

	DUMP_DEBUG("----- ConnectTrigger() Num Triggers -------------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STEP,  (2*1024*1024)+1, 20e-6);  // fault - numTriggers greater than 2M

	DUMP_DEBUG("----- ConnectTrigger() Trigger Period -----------------------------\n");
	DSP.ConnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STEP,  1024,  1.001);            // fault - period greater than 1.0s

	DUMP_DEBUG("----- DisconnectTrigger() -----------------------------------------\n");
	DSP.DisconnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_GATE );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_NEXT );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STOP );  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_START);  // fault - not supported
	DSP.DisconnectTrigger(mt_pins_dc_group_hf, DSP_TRIGGER_STEP );  // valid

	DUMP_DEBUG("----- GetMeasureInvertFlag() --------------------------------------\n");
	DSP.GetMeasureInvertFlag(mt_pins_dc_group_hf);                              // fault - not valid for source pin

    DUMP_DEBUG("----- ReadOverrangeFlag() -----------------------------------------\n");
    DSP.ReadOverrangeFlag(mt_pins_dc_group_hf);                              // fault - not valid for source pin

    DSP.DeleteWaveform("ramp1");
    DSP.DeleteWaveform("tri1");

	DUMP_DEBUG("----- Disconnect() ------------------------------------------------\n");
	DSP.Disconnect(mt_pins_dc_group_hf, DSP_TO_COAX1);              // should fault
	DSP.Disconnect(mt_pins_dc_group_hf, DSP_TO_COAX2);              // should fault
	DSP.Disconnect(mt_pins_dc_group_hf, DSP_TO_COAX3);              // should fault
	DSP.Disconnect(mt_pins_dc_group_hf, DSP_TO_DUT  );              // valid
	DSP.Disconnect(mt_pins_dc_group_hf, DSP_LOOPBACK);              // valid
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NOT SUPPORTED
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(OnlyGetIsSupported)
{
    // display test
    DUMP_DEBUG("##### Only Get is Supported #######################################\n");

    int numPins;
    
    DSP.SetFunction(pinmh1, DSP_FUNCTION_DC);
    numPins = pinhf1.GetNumPins();

    DUMP_DEBUG("----- GetClockReference() always returns DSP_CLOCK_REF_AUTO -------\n");
    CHECK_EQUAL(DSPClockRefM1D(numPins, DSP_CLOCK_REF_AUTO), DSP.GetClockReference(pinhf1));

    DUMP_DEBUG("----- GetLowPrecisionMode() always returns 'false'-----------------\n");
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));
    DSP.EnableLowPrecisionMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));
    DSP.DisableLowPrecisionMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));

    DUMP_DEBUG("----- GetLowSamplingMode() always returns 'false'------------------\n");
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));
    DSP.EnableLowSamplingMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));
    DSP.DisableLowSamplingMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetLowPrecisionMode(pinhf1));

    DUMP_DEBUG("----- GetInterpolationMode() always returns 'false' ---------------\n");
    DSP.EnableInterpolationMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetInterpolationMode(pinhf1));
    DSP.DisableInterpolationMode(pinhf1);
    CHECK_EQUAL(BoolM1D(numPins, false), DSP.GetInterpolationMode(pinhf1));

    DUMP_DEBUG("----- GetInterpolationRatio() always returns 1 --------------------\n");
    DSP.DefineRampWaveform("123", pinhf1, 0.0, 1.0, 16);
    DSP.SetInterpolationRatio("123", UnsignedM(4));
    CHECK_EQUAL(UnsignedM1D(numPins, 1), DSP.GetInterpolationRatio(pinhf1));

    DUMP_DEBUG("----- GetDecimationRatio() always returns 1 -----------------------\n");
    CHECK_EQUAL(UnsignedM1D(numPins, 1), DSP.GetDecimationRatio(pinhf1));

    DUMP_DEBUG("----- GetDUTImpedance() always returns Cache ----------------------\n");
    CHECK(DSP.GetDUTImpedance(pinhf1) == M1D(0.0, 0.0));
    DSP.SetDUTImpedance(pinhf1, 50.0);
    CHECK(DSP.GetDUTImpedance(pinhf1) == M1D(50.0, 50.0));

	if(isDCTMx())
		DUMP_DEBUG("----- GetResolution() always returns DSP_RESOLUTION_HR ------------\n");
	else
		DUMP_DEBUG("----- GetResolution() always returns DSP_RESOLUTION_HS ------------\n");
    CHECK_EQUAL(DSPResolutionM1D(numPins, DSP_RESOLUTION_HR), DSP.GetResolution(pinhf1));
    DSP.SetResolution(pinhf1, DSP_RESOLUTION_HS);
    CHECK_EQUAL(DSPResolutionM1D(numPins, DSP_RESOLUTION_HR), DSP.GetResolution(pinhf1));

    DUMP_DEBUG("----- GetBand RejectFilter() always returns DSP_FILTER_BYPASS -----\n");
    DSP.Select("123", pinhf1);
    DSP.Prepare();
	//CHECK_EQUAL(UTL_VOID, DSP.GetBandRejectFilter("123", pinhf1));	//it comes from Xseriaes, but is it true?
    CHECK_EQUAL(DSPFilterTypeM1D(numPins, DSP_FILTER_BYPASS), DSP.GetBandRejectFilter("123", pinhf1));
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidPropertiesFaults)
{
	// display test
	DUMP_DEBUG("##### Invalid Properties with Fault ###############################\n");

	DUMP_DEBUG("----- Set Clock Reference -----------------------------------------\n");
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_AUTO);                     // no fault
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_DDS1);                     // fault
	DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_DDS2);                     // fault
	CHECK_EQUAL(DSPClockRefM1D(pinmh1.GetNumPins(), DSP_CLOCK_REF_AUTO),
							DSP.GetClockReference(pinmh1));                            // no fault

	DUMP_DEBUG("----- Set Clock Source Syncref ------------------------------------\n");
	DSP.SetClockSourceSyncRef(pinhf1, "syncref2");
	DUMP_DEBUG("----- Get Clock Source Syncref ------------------------------------\n");
	DSP.GetClockSourceSyncRef(pinhf1);
	if(!isDCTMx())
		DUMP_DEBUG("------ Set Output Clock -------------------------------------------\n");
	//     This syntax no longer exists.  See CLOCK.Set etc.
	//	DUMP_DEBUG("----- Set Output Clock --------------------------------------------\n");
	//	DSP.SetOutputClock(pinhf1, DSPClockModeS(DSP_CLOCK_MODE_OFF), FloatM1D(pinhf1.GetNumPins(), 25e6));
	//	DUMP_DEBUG("----- Get Output Clock Mode ---------------------------------------\n");
	//	DSP.GetOutputClockMode(pinhf1);
	//	DUMP_DEBUG("----- Set Output Clock Frequency ----------------------------------\n");
	//	DSP.GetOutputClockFrequency(pinhf1);
	DUMP_DEBUG("----- Set Gain ----------------------------------------------------\n");
	DSP.SetGain(pinmh1, 0.5);
	DSP.SetGain(pinmh1, 0.5, DSP_ANALOG_GAIN);
	DSP.SetGain(pinmh1, 0.5, DSP_DIGITAL_GAIN);
	DUMP_DEBUG("----- Get Gain ----------------------------------------------------\n");
	DSP.GetGain(pinmh1, DSP_ANALOG_GAIN);
	DSP.GetGain(pinmh1, DSP_DIGITAL_GAIN);
	DUMP_DEBUG("----- Enable Upconversion Mode  -----------------------------------\n");
	DSP.EnableUpconversionMode(pinhf1, FloatM(1e6), DSPQInversionM(DSP_Q_NORMAL));
	DUMP_DEBUG("----- Disable Upconversion Mode  ----------------------------------\n");
	DSP.DisableUpconversionMode(pinhf1);
	DUMP_DEBUG("----- Get Upconversion Mode  --------------------------------------\n");
	DSP.GetUpconversionMode(pinhf1);
	DUMP_DEBUG("----- Get Q Inversion  --------------------------------------------\n");
	DSP.GetQInversion(pinhf1);
	DUMP_DEBUG("----- Enable Downconversion Mode ----------------------------------\n");
	DSP.EnableDownconversionMode(pinmh1, 200e6, 1.1e6);
	DUMP_DEBUG("----- Disable Downconversion Mode ---------------------------------\n");
	DSP.DisableDownconversionMode(pinmh1);
	DUMP_DEBUG("----- Get Downconversion Mode   -----------------------------------\n");
	DSP.GetDownconversionMode(pinmh1);
	DUMP_DEBUG("----- Get Carrier   -----------------------------------------------\n");
	DSP.GetCarrier(pinmh1);
	DUMP_DEBUG("----- Get LO Frequency  -------------------------------------------\n");
	DSP.GetLOFrequency(pinmh1);
	DUMP_DEBUG("----- Get IF  -----------------------------------------------------\n");
	DSP.GetIF(pinmh1);
	DUMP_DEBUG("----- Connect DUT Trigger -----------------------------------------\n");
	DSP.ConnectDUTTrigger(pinmh1, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
	DUMP_DEBUG("----- Set Sequencer Jump ------------------------------------------\n");
	DSP.SetSequencerJump(pinhf1, StringM1D(pinhf1.GetNumPins(), "label1"));
	DUMP_DEBUG("----- Set Sequencer Flag ------------------------------------------\n");
	DSP.SetSequencerFlag(pinhf1, DSP_SEQUENCER_FLAG_1, BoolM1D(pinhf1.GetNumPins(), true));
	DUMP_DEBUG("----- Read Sequencer Flag -----------------------------------------\n");
	DSP.ReadSequencerFlag(pinhf1, DSPSequencerFlagM1D(pinhf1.GetNumPins(), DSP_SEQUENCER_FLAG_1));
	DUMP_DEBUG("----- Read All Sequencer Flags ------------------------------------\n");
	DSP.ReadAllSequencerFlags(pinhf1);
	DUMP_DEBUG("----- Wait For Sequencer Flag  ------------------------------------\n");
	DSP.WaitForSequencerFlag(pinhf1, DSP_SEQUENCER_FLAG_1, BoolM1D(pinhf1.GetNumPins(), true));
	DUMP_DEBUG("----- Enable Marker  ----------------------------------------------\n");
	DSP.EnableMarker(pinhf1, DSP_MARKER_ALL);
	DUMP_DEBUG("----- Disable Marker  ---------------------------------------------\n");
	DSP.DisableMarker(pinhf1, DSP_MARKER_ALL);
	DUMP_DEBUG("----- Disable Marker  ---------------------------------------------\n");
	DSP.DisableMarker(pinhf1, DSP_MARKER_ALL);																	 
	DUMP_DEBUG("----- Get Marker State --------------------------------------------\n");
	DSP.GetMarkerState(pinhf1, DSP_MARKER_1);
	DUMP_DEBUG("----- Load Markers ------------------------------------------------\n");
	DSP.DefineWaveform("wave2", pinhf1);
	DSP.LoadMarkers("wave2", pinhf1, FloatM2D(pinhf1.GetNumPins(), 1));
	DUMP_DEBUG("----- Read Markers ------------------------------------------------\n");
	UnsignedM2D markerData(pinhf1.GetNumPins(), 1);
	UnsignedM2D simData(pinhf1.GetNumPins(), 1);
	DSP.ReadMarkers("wave2", pinhf1, markerData, simData);
	DUMP_DEBUG("----- Clear Marker ------------------------------------------------\n");
	DSP.ClearMarker("wave2", pinhf1, DSP_MARKER_ALL);
	DUMP_DEBUG("----- Set Static DC On Stop   -------------------------------------\n");
	DSP.SetStaticDCOutputOnStop(pinhf1, FloatM1D(pinhf1.GetNumPins(), 0.4));
	DUMP_DEBUG("----- Define Complex Waveform   -----------------------------------\n");
	DSP.DefineComplexWaveform("complexWave", pinhf1);
	DSP.SetPoints("complexWave", 256);
	DSP.Select("complexWave", pinhf1);
	DSP.Prepare();
	DUMP_DEBUG("----- Define Sequence: UPDATE DSP.h   -----------------------------\n");
	DSP.DefineSequence("seq", pinhf1);
	DSP.Select("seq", pinhf1);
	DSP.Prepare();
	SYS.Connect(pinhf1, SYS_PATH_RIPPLE, SYS_DSP_MODE_SE, pinhf1, SYS_PATH_RIPPLE, SYS_DSP_MODE_SE);
	SYS.Connect(pinhf1, SYS_PATH_DUT, SYS_DSP_MODE_DIFF_SHORTED, pinhf1, SYS_PATH_DUT, SYS_DSP_MODE_DIFF_SHORTED);
	DUMP_DEBUG("----- ReadWaveform for Sequence   ---------------------------------\n");
	DSP.DefineSequence("seq2", pinhf1);
	FloatM2D data2(pinhf1.GetNumPins(), 100, 1.23);
	FloatM2D sim_data2(pinhf1.GetNumPins(), 100, 1.23);
	DSP.ReadWaveform("seq2", pinhf1, data2, sim_data2);
}

TEST(InvalidPropertiesNOOP)
{
	// display test
	DUMP_DEBUG("##### Invalid Properties NOOP (silent) ############################\n");

	DUMP_DEBUG("----- Enable Low Precision Mode -----------------------------------\n");
	DSP.EnableLowPrecisionMode(pinmh1);
	DUMP_DEBUG("----- Disable Low Precision Mode ----------------------------------\n");
	DSP.DisableLowPrecisionMode(pinmh1);
	DUMP_DEBUG("----- Enable Low Sampling Mode ------------------------------------\n");
	DSP.EnableLowSamplingMode(pinmh1);
	DUMP_DEBUG("----- Disable Low Sampling Mode -----------------------------------\n");
	DSP.DisableLowSamplingMode(pinmh1);
	DUMP_DEBUG("----- Enable Interpolation Mode -----------------------------------\n");
	DSP.EnableInterpolationMode(pinhf1);
	DUMP_DEBUG("----- Disable Interpolation Mode ----------------------------------\n");
	DSP.DisableInterpolationMode(pinhf1);
	DUMP_DEBUG("----- Set Interpolation Ratio -------------------------------------\n");
	DSP.DefineWaveform("wave1", pinhf1);
	DSP.SetInterpolationRatio("wave1", UnsignedM(4));
	DUMP_DEBUG("----- Set DUT Impedance  ------------------------------------------\n");
	DSP.SetDUTImpedance(pinmh1, 50.0);
	CHECK_CLOSE(FloatM1D(pinmh1.GetNumPins(), 50.0), DSP.GetDUTImpedance(pinmh1), 1.0);
	DUMP_DEBUG("----- Set Band Reject Filter --------------------------------------\n");
	DSP.SetBandRejectFilter("wave1", DSP_FILTER_BYPASS);
	DSP.SetBandRejectFilter("wave1", DSP_FILTER_BAND_REJECT);
	DUMP_DEBUG("----- Load Normalized Waveform   ----------------------------------\n");
	FloatM1D data(pinhf1.GetNumPins(), 1);
	DSP.LoadNormalizedWaveform("wave2", data);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Initialize - cache should revert back to power on default values
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
    // display test
    DUMP_DEBUG("##### Initialize ##################################################\n");

	bool is_phx = isDCTMx();
	PinML temp_pin_hf, temp_pin_mh_hf;
	if(is_phx)
	{
		temp_pin_hf    = "pinhf2";
		temp_pin_mh_hf = "pinmh2";
	}
	else
	{
		temp_pin_hf    = "pinhf1";
		temp_pin_mh_hf = "pinhf1";
	}
    
    struct TEST
    {
	PinML         pin;
	DSP_FUNCTION  function;
	const char*   description;
    }
    test[] = 
	{ 
	    { pinhf1, DSP_FUNCTION_DC, "----- Initialize DC Source ----------------------------------------\n" },
	    { pinmh1, DSP_FUNCTION_DC, "----- Initialize DC Measure ---------------------------------------\n" },
	    { temp_pin_hf, DSP_FUNCTION_AC, "----- Initialize AC Source ----------------------------------------\n" },
	    { temp_pin_mh_hf, DSP_FUNCTION_AC, "----- Initialize AC Measure ---------------------------------------\n" },
	};

    short tests = sizeof(test) / sizeof(TEST);

    for (short i = 0; i < tests; i++)
    {
	DUMP_DEBUG(test[i].description);
	DSP.Initialize(test[i].pin);
	DSP.SetFunction(test[i].pin, test[i].function);

	CHECK_EQUAL(DSP_CONFIG_DIRECT,  DSP.GetConfiguration(test[i].pin));
	CHECK_EQUAL(DSP_DZ_LOCAL,       DSP.GetConnectDZMode(test[i].pin));
	CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_TO_ABUS));
	CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_ABUS_TO_DUT));
	CHECK_EQUAL(DSP_MODE_SE_REMOTE, DSP.GetConnectMode(test[i].pin, DSP_TO_DUT));
	CHECK_EQUAL(DSP_MODE_SE,        DSP.GetConnectMode(test[i].pin, DSP_LOOPBACK));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_TO_ABUS));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_ABUS_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetConnectState(test[i].pin, DSP_LOOPBACK));
	CHECK_CLOSE(0.0,                DSP.GetDUTImpedance(test[i].pin),         0.000001);
	
#if 0  // will have to get the value thru property manager
	CHECK_EQUAL(DSP_FILTER_BYPASS,  DSP.GetFilter("wavename", test[i].pin));   // cannot check; returns value from wfrmgr
	CHECK_CLOSE(0.0,                DSP.GetRange ("wavename", test[i].pin));   // cannot check; returns value from wfrmgr
#endif

	CHECK_EQUAL(test[i].function,   DSP.GetFunction(test[i].pin));
	CHECK_CLOSE(UTL_FAIL_VALUE,     DSP.GetInvalidMeasureValue(test[i].pin),  0.000001);
	CHECK_CLOSE(0.0,                DSP.GetCommonModeOffset(test[i].pin),     0.000001);
	CHECK_EQUAL(DSP_OFFSET_GROUND,  DSP.GetOffsetMode(test[i].pin));
	CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(test[i].pin));
	CHECK_EQUAL(DSP_CLOCK_INTERNAL, DSP.GetClockSource(test[i].pin));
	CHECK_EQUAL("",                 DSP.GetSelectedPatternNames(test[i].pin));
	CHECK_CLOSE(0.0,                DSP.GetTriggerDelay(test[i].pin),         0.000001);
	CHECK_EQUAL(DSP_TRIGGER_SYNCBUS,DSP.GetTriggerSource(test[i].pin, DSP_TRIGGER_START));
	CHECK_EQUAL(DSP_TRIGGER_SYNCBUS,DSP.GetTriggerSource(test[i].pin, DSP_TRIGGER_STEP));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetTriggerConnectState(test[i].pin, DSP_TRIGGER_START));
	CHECK_EQUAL(CONNECT_OFF,        DSP.GetTriggerConnectState(test[i].pin, DSP_TRIGGER_STEP));
	CHECK_EQUAL("",                 DSP.GetTriggerSyncRef(test[i].pin, DSP_TRIGGER_START));
	CHECK_EQUAL("",                 DSP.GetTriggerSyncRef(test[i].pin, DSP_TRIGGER_STEP));
	CHECK_EQUAL(DSP_TRIGGER_RISING, DSP.GetTriggerEvent(test[i].pin, DSP_TRIGGER_START));
	CHECK_EQUAL(DSP_TRIGGER_RISING, DSP.GetTriggerEvent(test[i].pin, DSP_TRIGGER_STEP));

	if ( test[i].pin == pinmh1 )
		CHECK_EQUAL(false,          DSP.GetMeasureInvertFlag(test[i].pin));
    }

    // timeout
    CHECK_CLOSE(1.0,   DSP.GetTimeout(),  0.0000001);
}

#if 0
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Dump)
{
  // display test
  DUMP_DEBUG("##### Dump Properties #######################################\n");

  // get pin
  PinML pinhf1 = "pinhf1";

  // dump properties
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, pinhf1);
}
#endif

TEST(SPR151071)
{
	if(isDCTMx())
		return;

	DUMP_DEBUG("##### SPR 151071 ##################################################\n");

	// dc src
	DSP.SetFunction(pinhf1, DSP_FUNCTION_DC);
  DSP.DefineRampWaveform("ds", pinhf1, -4.0, 4.0, 4096); 
  DSP.SetRange("ds", 4.0);
  DSP.Select("ds", pinhf1);
  DSP.Prepare();                                       
  CHECK_EQUAL(5.5, DSP.GetRange("ds", pinhf1));
	DSP.SetRange("ds", 8.0);
	DSP.Select("ds", pinhf1);
	DSP.Prepare();                                       
	CHECK_EQUAL(11.0, DSP.GetRange("ds", pinhf1));

	// dc msr
	DSP.SetFunction(pinmh1, DSP_FUNCTION_DC);
  DSP.DefineWaveform("dm", pinmh1);
  DSP.SetPoints("dm", 4096);                         
  DSP.SetRange("dm", 4.0);
  DSP.Select("dm", pinmh1);
  DSP.Prepare();                                       
	CHECK_EQUAL(11.0, DSP.GetRange("dm", pinmh1));

	// ac src
	DSP.SetFunction(pinhf1, DSP_FUNCTION_AC);
  DSP.DefineSineWaveform("as", pinhf1, 2.0, 0.0, 10e3, 0.0, 4096); 
  DSP.SetRange("as", 2.0);
  DSP.Select("as", pinhf1);
	DSP.Prepare();                                      
	CHECK_EQUAL(2.75, DSP.GetRange("as", pinhf1));
	DSP.SetRange("as", 4.0);
	DSP.Select("as", pinhf1);
	DSP.Prepare();                                      
	CHECK_EQUAL(5.5, DSP.GetRange("as", pinhf1));

	// ac msr
	DSP.SetFunction(pinmh1, DSP_FUNCTION_AC);
  DSP.DefineWaveform("am", pinmh1);
  DSP.SetPoints("am", 4096);
	DSP.SetSampleRate("am", 500e3);
  DSP.SetRange("am", 4.0);
  DSP.Select("am", pinmh1);
  DSP.Prepare();
	CHECK_EQUAL(16.0, DSP.GetRange("am", pinmh1));
}

TEST(Check_Cache)
{
	if(!isDCTMx())
		return;

	// display test
	DUMP_DEBUG("##### Check_Cache #################################################\n");

    // run on simulator

    int numPins1 = pins_ch1.GetNumPins();
    int numPins2 = pins_ch2.GetNumPins();
    int numPins3 = pins_ch3.GetNumPins();
    int numPins4 = pins_ch4.GetNumPins();

    int numPinsHF1 = pinhf_ch1.GetNumPins();
    int numPinsHF2 = pinhf_ch2.GetNumPins();
    int numPinsHF3 = pinhf_ch3.GetNumPins();
    int numPinsHF4 = pinhf_ch4.GetNumPins();
    int numPinsHF5 = pinhf_ch5.GetNumPins();
    int numPinsMH1 = pinmh_ch1.GetNumPins();
    int numPinsMH2 = pinmh_ch2.GetNumPins();
    int numPinsMH3 = pinmh_ch3.GetNumPins();

		DUMP_DEBUG("----- SetFunction and GetFunction ---------------------------------\n");
    DSP.SetFunction(pins_ch1, DSP_FUNCTION_AC);
    DSP.SetFunction(pins_ch2, DSP_FUNCTION_DC);
    DSP.SetFunction(pins_ch3, DSP_FUNCTION_AC);
    CHECK_EQUAL(DSP_FUNCTION_AC,   DSP.GetFunction(pins_ch1));
    CHECK_EQUAL(DSP_FUNCTION_DC,   DSP.GetFunction(pins_ch2));
    CHECK_EQUAL(DSP_FUNCTION_AC,   DSP.GetFunction(pins_ch3));

		DUMP_DEBUG("----- SetInvalidMeasureValue and GetInvalidMeasureValue -----------\n");
    DSP.SetInvalidMeasureValue(pins_ch1, 1.2);
    DSP.SetInvalidMeasureValue(pins_ch2, 1.5);
    DSP.SetInvalidMeasureValue(pins_ch4, 1.5);
    CHECK(DSP.GetInvalidMeasureValue(pins_ch1) == 1.2);
    CHECK(DSP.GetInvalidMeasureValue(pins_ch2) == 1.5);
    CHECK(DSP.GetInvalidMeasureValue(pins_ch4) == 1.5);

		DUMP_DEBUG("----- SetTriggerDelay and GetTriggerDelay -------------------------\n");
    DSP.SetTriggerDelay(pinhf_ch1, 1e-3);
    DSP.SetTriggerDelay(pinhf_ch2, 1e-3);
    DSP.SetTriggerDelay(pinhf_ch3, 1e-5);
    DSP.SetTriggerDelay(pinhf_ch4, 1e-5);
    DSP.SetTriggerDelay(pinhf_ch5, 1e-3);
    DSP.SetTriggerDelay(pinmh_ch2, 1e-5);
    DSP.SetTriggerDelay(pinmh_ch3, 1e-5);
    CHECK(DSP.GetTriggerDelay(pinhf_ch1) == M1D(1e-3, 1e-3));
    CHECK(DSP.GetTriggerDelay(pinhf_ch2) == M1D(1e-3, 1e-3));
    CHECK(DSP.GetTriggerDelay(pinhf_ch3) == M1D(1e-5, 1e-5));
    CHECK(DSP.GetTriggerDelay(pinhf_ch4) == M1D(1e-5, 1e-5));
    CHECK(DSP.GetTriggerDelay(pinhf_ch5) == M1D(1e-3, 1e-3));
    CHECK(DSP.GetTriggerDelay(pinmh_ch2) == M1D(1e-5, 1e-5));
    CHECK(DSP.GetTriggerDelay(pinmh_ch3) == M1D(1e-5, 1e-5));

		DUMP_DEBUG("----- ConnectDZ and GetConnectDZMode ------------------------------\n");
#if 0
    DSP.ConnectDZ(pins_ch1, DSP_DZ_REMOTE);
    DSP.ConnectDZ(pins_ch2, DSP_DZ_LOCAL);
    DSP.ConnectDZ(pins_ch3, DSP_DZ_REMOTE);
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins1, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pins_ch1));
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins2, DSP_DZ_LOCAL), DSP.GetConnectDZMode(pins_ch2));
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins3, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pins_ch3));
#else
    DSP.ConnectDZ(pins_ch1, DSP_DZ_REMOTE);
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins1, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pins_ch1));
    DSP.ConnectDZ(pins_ch2, DSP_DZ_LOCAL);
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins2, DSP_DZ_LOCAL), DSP.GetConnectDZMode(pins_ch2));
    DSP.ConnectDZ(pins_ch3, DSP_DZ_REMOTE);
    CHECK_EQUAL(DSPConnectDZModeM1D(numPins3, DSP_DZ_REMOTE), DSP.GetConnectDZMode(pins_ch3));
#endif

		DUMP_DEBUG("----- SetDUTImpedance and GetDUTImpedance -------------------------\n");
    DSP.SetDUTImpedance(pinhf_ch1, 50.0);
    DSP.SetDUTImpedance(pinhf_ch2, 50.0);
    DSP.SetDUTImpedance(pinhf_ch3, 55.0);
    DSP.SetDUTImpedance(pinhf_ch4, 55.0);
    DSP.SetDUTImpedance(pinhf_ch5, 50.0);
    DSP.SetDUTImpedance(pinmh_ch2, 55.0);
    DSP.SetDUTImpedance(pinmh_ch3, 55.0);
    CHECK(DSP.GetDUTImpedance(pinhf_ch1) == M1D(50.0, 50.0));
    CHECK(DSP.GetDUTImpedance(pinhf_ch2) == M1D(50.0, 50.0));
    CHECK(DSP.GetDUTImpedance(pinhf_ch3) == M1D(55.0, 55.0));
    CHECK(DSP.GetDUTImpedance(pinhf_ch4) == M1D(55.0, 55.0));
    CHECK(DSP.GetDUTImpedance(pinhf_ch5) == M1D(50.0, 50.0));
    CHECK(DSP.GetDUTImpedance(pinmh_ch2) == M1D(55.0, 55.0));
    CHECK(DSP.GetDUTImpedance(pinmh_ch3) == M1D(55.0, 55.0));

		DUMP_DEBUG("----- SetClockReference and GetDUTImpedance -----------------------\n");
    DSP.SetClockReference(pinhf_ch1, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinhf_ch2, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinhf_ch3, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinhf_ch4, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinhf_ch5, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinmh_ch1, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinmh_ch2, DSP_CLOCK_REF_AUTO);
    DSP.SetClockReference(pinmh_ch3, DSP_CLOCK_REF_AUTO);
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinhf_ch1));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinhf_ch2));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinhf_ch3));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinhf_ch4));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinhf_ch5));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinmh_ch1));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinmh_ch2));
    CHECK_EQUAL(DSP_CLOCK_REF_AUTO, DSP.GetClockReference(pinmh_ch3));
}
