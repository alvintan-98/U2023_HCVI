//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MTPerformance/TestPerfLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifdef DoCallGrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/callgrind.h"
#else
#define CALLGRIND_STOP_INSTRUMENTATION
#define CALLGRIND_START_INSTRUMENTATION
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "unit_test/LtxUtso.h"
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/LoopTimer.h"
#include "gperf.h"
#include <iomanip>

using namespace LTXC;

// AdapterBoard1:  8sites / 24pins each.  Each site on a separate instrument segment.
// AdapterBoard2:  8sites / 24pins each.  Each site shares all 8 segments
//  Difference expected to show issues in StructuredVariable handling of site/indexing.
namespace {
	double doDmyFuncA(Core::HWContext &hwc, Core::Register &xrg, const Core::Resource &rsrc, double x=-1.0) {
		double dval(GPerf.testDataTbl[rsrc.getFirstResourceItem().getRsrcNum()]);
		GPerf.tag();
		return x < 0 ? dval : x;
	}
	double doDmyFuncB(Core::HWContext &hwc, Core::Register &xrg, const Core::Resource &rsrc, double x=-1.0) {
		double dval(GPerf.testDataTbl[hwc.getResource().getFirstResourceItem().getRsrcNum()]);
		GPerf.tag();
		return x<0 ? dval : x;
	}
	double doDmyFuncC(Core::HWContext &hwc, Core::Register &xrg, const Core::Resource &rsrc, double x=-1.0) {
		xrg.setResource(rsrc);
		double dval(GPerf.testDataTbl[rsrc.getFirstResourceItem().getRsrcNum()]);
		GPerf.tag();
		return x<0 ? dval : x;
	}
	double doDmyFuncD(Core::HWContext &hwc, Core::Register &xrg, const Core::Resource &rsrc, double x=-1.0) {
		hwc.getRegister().setResource(hwc.getResource());
		double dval(GPerf.testDataTbl[hwc.getResource().getFirstResourceItem().getRsrcNum()]);
		GPerf.tag();
		return x<0 ? dval : x;
	}
	FloatM1D& VarigateFloatM1D(FloatM1D& v) {
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
			SITE site = (*siter);
			for (int i = 0; i < v.GetSize(); ++i)
				v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
		}
		return v;
	}
	FloatM1D& VarigateFloatBySiteM1D(FloatM1D& v) {
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
			SITE site = (*siter);
            v[site] += float(site) / 10.0;
		}
		return v;
	}
}

TEST(DirectIteration)
{
	// This performs a series of iterations to measure the raw performance

	std::cout << "DirectIteration test..." << std::endl;

	Cosmos::CpuTickTime preTimeA;
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	const Core::Resource emptyRsrc;

    const PinML pins("all_pins");
	FloatM1D svData(pins.GetNumPins());
	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	Core::Resource allRsrcs(ipins.GetInternalTesterBusResourceId());
	//Core::Resource allRsrcs("PHX_HDVI");
	Core::ResourceMemory<double> cachedData;
	Cosmos::CpuTickTime preTimeB;

	//Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::ExtraRaw);
	Cosmos::MicroSecDelay::wait(300000); // Pause to let IO finish.

	// Do not Time First run to get everything in activeSet.
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr)
		for(Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			doDmyFuncA(hwc, reg, *rItr);
			cachedData.assign(*rItr, (rItr.getResourceItem().getRsrcNum() & 0xf));
		}
	cachedData.clear();
	Cosmos::CpuTickTime preTimeC;
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			*iv = doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem());
	}
	Cosmos::CpuTickTime preTimeD;
	{
		utl_IPinMLIter ip;
		utl_IRFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem(), *iv);
	}
	Cosmos::CpuTickTime preTimeE;

	// Begin timing run.
	Cosmos::CpuTickTime sTime1A;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
		doDmyFuncA(hwc, reg, *segItr);
	}
	Cosmos::CpuTickTime sTime1B;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
		Core::HWContext::ResourcePusher push(hwc, *segItr);
		doDmyFuncB(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime1C;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
		doDmyFuncC(hwc, reg, *segItr);
	}
	Cosmos::CpuTickTime sTime1D;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
		Core::HWContext::ResourcePusher push(hwc, *segItr);
		doDmyFuncD(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime1E;

	Cosmos::CpuTickTime sTime2A;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr)
		for(Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			doDmyFuncA(hwc, reg, *rItr);
		}
	Cosmos::CpuTickTime sTime2B;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr)
		for(Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(hwc, *rItr);
			doDmyFuncB(hwc, reg, emptyRsrc);
		}
	Cosmos::CpuTickTime sTime2C;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) 
		for(Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			doDmyFuncC(hwc, reg, *rItr);
		}
	Cosmos::CpuTickTime sTime2D;
	for(Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr)
		for(Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(hwc, *rItr);
			doDmyFuncD(hwc, reg, emptyRsrc);
		}
	Cosmos::CpuTickTime sTime2E;

	Cosmos::CpuTickTime sTime3A;
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		doDmyFuncA(hwc, reg, *rItr);
	}
	Cosmos::CpuTickTime sTime3B;
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		doDmyFuncB(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime3C;
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		doDmyFuncC(hwc, reg, *rItr);
	}
	Cosmos::CpuTickTime sTime3D;
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		doDmyFuncD(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime3E;

    CALLGRIND_START_INSTRUMENTATION;
	Core::Resource tmpRsrc;
	Cosmos::CpuTickTime sTime5A;
    for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
		doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem());
	}
	Cosmos::CpuTickTime sTime5B;
    for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
		tmpRsrc = ip->GetTesterBusResourceItem();
		Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
		doDmyFuncB(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime5C;
    for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
		doDmyFuncC(hwc, reg, ip->GetTesterBusResourceItem());
	}
	Cosmos::CpuTickTime sTime5D;
    for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
		tmpRsrc = ip->GetTesterBusResourceItem();
		Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
		doDmyFuncD(hwc, reg, emptyRsrc);
	}
	Cosmos::CpuTickTime sTime5E;
    int cntF(0);
    double tmp5f(0);
    for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip, ++cntF) {
        tmp5f += (*ip).GetInstance();
	}
	Cosmos::CpuTickTime sTime5F;

	Cosmos::CpuTickTime sTime6A;
	{
		utl_IPinMLIter ip;
		utl_IRFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem(), *iv);
	}
	Cosmos::CpuTickTime sTime6B;
	{
		utl_IPinMLIter ip;
		utl_IRFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) {
			tmpRsrc = ip->GetTesterBusResourceItem();
			Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
			doDmyFuncB(hwc, reg, emptyRsrc, *iv);
		}
	}
	Cosmos::CpuTickTime sTime6C;
	{
		utl_IPinMLIter ip;
		utl_IRFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			doDmyFuncC(hwc, reg, ip->GetTesterBusResourceItem(), *iv);
	}
	Cosmos::CpuTickTime sTime6D;
	{
		utl_IPinMLIter ip;
		utl_IRFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) {
			tmpRsrc = ip->GetTesterBusResourceItem();
			Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
			doDmyFuncD(hwc, reg, emptyRsrc, *iv);
		}
	}
	Cosmos::CpuTickTime sTime6E;
    {
        double tmp6f(0);
        utl_IPinMLIter ip;
        utl_IRFloatM1DIter iv(svData, ip);
        for(ip = ipins.Begin(); !ip.End(); ++ip) {
            tmp6f += *iv;
        }
    }
	Cosmos::CpuTickTime sTime6F;

	Cosmos::CpuTickTime sTime7A;
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			*iv = doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem());
	}
	Cosmos::CpuTickTime sTime7B;
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) {
			tmpRsrc = ip->GetTesterBusResourceItem();
			Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
			*iv = doDmyFuncB(hwc, reg, emptyRsrc);
		}
	}
	Cosmos::CpuTickTime sTime7C;
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) 
			*iv = doDmyFuncC(hwc, reg, ip->GetTesterBusResourceItem());
	}
	Cosmos::CpuTickTime sTime7D;
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip) {
			tmpRsrc = ip->GetTesterBusResourceItem();
			Core::HWContext::ResourcePusher push(hwc, tmpRsrc);
			*iv = doDmyFuncD(hwc, reg, emptyRsrc);
		}
	}
	Cosmos::CpuTickTime sTime7E;
    {
        double tmp7f(0);
        utl_IPinMLIter ip;
        utl_IRWFloatM1DIter iv(svData, ip);
        for(ip = ipins.Begin(); !ip.End(); ++ip) {
            tmp7f += (*ip).GetInstance();
            *iv = tmp7f;
        }
    }
	Cosmos::CpuTickTime sTime7F;
    CALLGRIND_STOP_INSTRUMENTATION;

	cachedData.clear();
	Cosmos::CpuTickTime sTime4A; int cntA(0);
	GPerf.init();
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr, ++cntA) {
		doDmyFuncA(hwc, reg, *rItr);
		cachedData.assign(*rItr, (rItr.getResourceItem().getRsrcNum() & 0xf));
	}
	Cosmos::CpuTickTime sTime4B; int cntB(0);
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr, ++cntB) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		doDmyFuncB(hwc, reg, emptyRsrc);
		cachedData.assign(*rItr, (rItr.getResourceItem().getRsrcNum() & 0xf));
	}
	Cosmos::CpuTickTime sTime4C; int cntC(0);
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr, ++cntC) {
		doDmyFuncC(hwc, reg, *rItr);
		cachedData.assign(*rItr, (rItr.getResourceItem().getRsrcNum() & 0xf));
	}
	Cosmos::CpuTickTime sTime4D; int cntD(0);
	for(Core::RsrcItemIter rItr(allRsrcs); !rItr.atEnd(); ++rItr, ++cntD) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		doDmyFuncD(hwc, reg, emptyRsrc);
		cachedData.assign(*rItr, (rItr.getResourceItem().getRsrcNum() & 0xf));
	}
	Cosmos::CpuTickTime sTime4E;
	//cachedData.print(std::cout);
	cachedData.clear();

	std::cout<<" TestTimes: "<<allRsrcs<<std::endl;
	std::cout<<"   Init   "<<Cosmos::SecondsValue(preTimeE.time(preTimeA))
			 <<" = "<<Cosmos::SecondsValue(preTimeB.time(preTimeA))
			 <<" + "<<Cosmos::SecondsValue(preTimeC.time(preTimeB))
			 <<" + "<<Cosmos::SecondsValue(preTimeD.time(preTimeC))
			 <<" + "<<Cosmos::SecondsValue(preTimeE.time(preTimeD))
			 <<std::endl;
	std::cout<<"                    "
			 <<std::left
			 <<std::setw(12)<<"SegIter "
			 <<std::setw(12)<<"Seg+Rsrc "
			 <<std::setw(12)<<"RsrcIter "
			 <<std::setw(12)<<"iPinMLIter "
			 <<std::setw(12)<<"iP+svRItr "
			 <<std::setw(12)<<"iP+svRWItr "
			 <<std::setw(12)<<"RsrcMem   (perItem)"
			 <<std::right
			 <<std::endl;
	std::cout<<"   TestA: n="<<cntA<<"  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1B.time(sTime1A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2B.time(sTime2A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime3B.time(sTime3A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime5B.time(sTime5A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime6B.time(sTime6A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime7B.time(sTime7A))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime4B.time(sTime4A))<<" ("
			 <<Cosmos::SecondsValue((sTime4B.time(sTime4A) - sTime3B.time(sTime3A))/cntA)<<")  "
			 <<std::endl;
	std::cout<<"   TestB: n="<<cntB<<"  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1C.time(sTime1B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2C.time(sTime2B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime3C.time(sTime3B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime5C.time(sTime5B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime6C.time(sTime6B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime7C.time(sTime7B))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime4C.time(sTime4B))<<" ("
			 <<Cosmos::SecondsValue((sTime4C.time(sTime4B) - sTime3C.time(sTime3B))/cntB)<<")  "
			 <<std::endl;
	std::cout<<"   TestC: n="<<cntC<<"  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1D.time(sTime1C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2D.time(sTime2C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime3D.time(sTime3C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime5D.time(sTime5C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime6D.time(sTime6C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime7D.time(sTime7C))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime4D.time(sTime4C))<<" ("
			 <<Cosmos::SecondsValue((sTime4D.time(sTime4C) - sTime3D.time(sTime3C))/cntC)<<")  "
			 <<std::endl;
	std::cout<<"   TestD: n="<<cntD<<"  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1E.time(sTime1D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2E.time(sTime2D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime3E.time(sTime3D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime5E.time(sTime5D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime6E.time(sTime6D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime7E.time(sTime7D))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime4E.time(sTime4D))<<" ("
			 <<Cosmos::SecondsValue((sTime4E.time(sTime4D) - sTime3E.time(sTime3D))/cntD)<<")  "
			 <<std::endl;
	std::cout<<"   TestF: n="<<cntF<<"  "
			 <<std::setw(12)<<" "
			 <<std::setw(12)<<" "
			 <<std::setw(12)<<" "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime5F.time(sTime5E))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime6F.time(sTime6E))
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime7F.time(sTime7E))
			 <<std::endl;
}

namespace {
    bool checkM2DResults(const UTL::PinML &pins, UTL::FloatM2D &mSamples, bool print) {
        utl_IPinML ipins(UTL_GetInternalPinML(pins));
        utl_IPinMLIter piter;
        bool err(false);
        int nsmpls = mSamples.GetSize(1);
        int checked(0);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
			SITE site = (*siter);
            FloatS2DRef s2d = mSamples[site];
            for (piter = ipins.Begin(*siter); !piter.End(); ++piter) {
            	FloatS1DRef s1d = s2d[piter->GetPinIndex()];
                unsigned int expVal(0);
                expVal |= piter->GetBoardSlot()    << 24;
                expVal |= piter->GetBoardChannel() << 16;
                expVal |= *siter << 10;
                for (int i(0); i< nsmpls; ++i) {
                    unsigned long long mval(s1d[i]);
                    checked++;
                    if ((mval & 0x00ffffffffLL) != (expVal + i)) {
                        err = true;
                        std::cout <<"  M2D check failed. Expected: "<<std::hex<<(expVal+i)<<" Act: "<<mval
                                  <<" site:"<<*siter<<" idx:"<<piter->GetPinIndex()
                                  <<" slot"<<piter->GetBoardSlot()<<" chan:"<<piter->GetBoardChannel()
                                  <<std::endl;
                        break;
                    }
                }
            }
        }
        if (err || print)
            std::cout<<" Samples: "<<mSamples.GetSize(0)<<" "<<mSamples.GetSize(1)
                     <<" "<<mSamples.GetSize(2)<<" "<<mSamples.GetSize(3)
                     <<" Checked="<<checked<<std::endl;
        return err;
    }
}

TEST(GPerfDoit)
{
	std::cout << "Generic IDriver Performance:" << std::endl;

	Cosmos::CpuTickTime preTimeA;
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
    const PinML pins("all_pins");
	FloatM1D svData(pins.GetNumPins());
	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	Cosmos::CpuTickTime preTimeB;
	int numPins(0);
	{
		utl_IPinMLIter ip;
		utl_IRWFloatM1DIter iv(svData, ip);
		for(ip = ipins.Begin(); !ip.End(); ++ip, ++numPins) 
			*iv = doDmyFuncA(hwc, reg, ip->GetTesterBusResourceItem());
	}
    UTL_GPerf::GPerfEnumAM1D svEDat(pins.GetNumPins(), UTL_GPerf::GPerf_EnumA_OFF);

    GPerf.WritePM1D_RIt(pins, svData);
    GPerf.WriteTPM1D_RIt(pins, svData);
	Cosmos::CpuTickTime preTimeC;

	// Startup priming to get all objects in L2 cache / MMU active set.
	ipins.GetFilteredTesterBusResource();

    // no threading noop / tagging basic overhead:
    GPerf.WritePM1D_Noop(pins, svData);
	Cosmos::CpuTickTime sTimeNW1;
    GPerf.WritePM1D_Noop(pins, svData);
	Cosmos::CpuTickTime sTimeNW2;
    GPerf.WritePM1D_Noop(pins, svData);
	Cosmos::CpuTickTime sTimeNW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WritePM1D_Noop(pins, svData);
	UTL_GPerf::PerfResults countNW2(GPerf.getResults());

    FloatM1D rn1pvData = GPerf.ReadPM1D_Noop(pins);
    Cosmos::CpuTickTime sTimeNR1;
    FloatM1D rn2pvData = GPerf.ReadPM1D_Noop(pins);
    Cosmos::CpuTickTime sTimeNR2;
    FloatM1D rn3pvData = GPerf.ReadPM1D_Noop(pins);
    Cosmos::CpuTickTime sTimeNR3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    FloatM1D rn4pvData = GPerf.ReadPM1D_Noop(pins);
	UTL_GPerf::PerfResults countNR2(GPerf.getResults());
    Cosmos::LoopTimer sloopNW(" nonthreaded NoopWr     ");
    Cosmos::LoopTimer sloopNR(" nonthreaded NoopRd     ");
	while(sloopNW.loopTag(20)) 
        GPerf.WritePM1D_Noop(pins, svData);
	while(sloopNR.loopTag(20)) 
        FloatM1D rnxdate = GPerf.ReadPM1D_Noop(pins);

    GPerf.WritePM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime sTimeTW1;
    GPerf.WritePM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime sTimeTW2;
    GPerf.WritePM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime sTimeTW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WritePM1D_TOnly(pins, svData);
	UTL_GPerf::PerfResults countTW2(GPerf.getResults());

    // Now do with an enum.
    GPerf.WritePM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime sTimeEW1;
    GPerf.WritePM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime sTimeEW2;
    GPerf.WritePM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime sTimeEW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WritePM1D_EnumA(pins, svEDat);
	UTL_GPerf::PerfResults countEW2(GPerf.getResults());

    GPerf.WritePM1D_EnumA(pins, UTL_GPerf::GPerf_EnumA_OFF);
	Cosmos::CpuTickTime sTimeFW1;
    GPerf.WritePM1D_EnumA(pins, UTL_GPerf::GPerf_EnumA_LOW);
	Cosmos::CpuTickTime sTimeFW2;
    GPerf.WritePM1D_EnumA(pins, UTL_GPerf::GPerf_EnumA_HIGH);
	Cosmos::CpuTickTime sTimeFW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WritePM1D_EnumA(pins, UTL_GPerf::GPerf_EnumA_OFF);
	UTL_GPerf::PerfResults countFW2(GPerf.getResults());

    // Now do with validation enabled.
    GPerf.WritePM1D_TOval(pins, svData);
	Cosmos::CpuTickTime sTimeVW1;
    GPerf.WritePM1D_TOval(pins, svData);
	Cosmos::CpuTickTime sTimeVW2;
    GPerf.WritePM1D_TOval(pins, svData);
	Cosmos::CpuTickTime sTimeVW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WritePM1D_TOval(pins, svData);
	UTL_GPerf::PerfResults countVW2(GPerf.getResults());

    FloatM1D ro1pvData = GPerf.ReadPM1D_TOnly(pins);
    Cosmos::CpuTickTime sTimeTR1;
    FloatM1D ro2pvData = GPerf.ReadPM1D_TOnly(pins);
    Cosmos::CpuTickTime sTimeTR2;
    FloatM1D ro3pvData = GPerf.ReadPM1D_TOnly(pins);
    Cosmos::CpuTickTime sTimeTR3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    FloatM1D ro4pvData = GPerf.ReadPM1D_TOnly(pins);
	UTL_GPerf::PerfResults countTR2(GPerf.getResults());
    Cosmos::LoopTimer sloopTW(" nonthreaded TagOnlyWr  ");
    Cosmos::LoopTimer sloopTR(" nonthreaded TagOnlyRd  ");
	while(sloopTW.loopTag(20)) 
        GPerf.WritePM1D_TOnly(pins, svData);
	while(sloopTR.loopTag(20)) 
        FloatM1D rtxdate = GPerf.ReadPM1D_TOnly(pins);
        
    // with threading noop / tagging basic overhead:
    GPerf.WriteTPM1D_Noop(pins, svData);
	Cosmos::CpuTickTime tTimeNW1;
    GPerf.WriteTPM1D_Noop(pins, svData);
	Cosmos::CpuTickTime tTimeNW2;
    GPerf.WriteTPM1D_Noop(pins, svData);
	Cosmos::CpuTickTime tTimeNW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WriteTPM1D_Noop(pins, svData);
	UTL_GPerf::PerfResults tcountNW2(GPerf.getResults());

    FloatM1D trn1pvData = GPerf.ReadTPM1D_Noop(pins);
    Cosmos::CpuTickTime tTimeNR1;
    FloatM1D trn2pvData = GPerf.ReadTPM1D_Noop(pins);
    Cosmos::CpuTickTime tTimeNR2;
    FloatM1D trn3pvData = GPerf.ReadTPM1D_Noop(pins);
    Cosmos::CpuTickTime tTimeNR3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    FloatM1D trn4pvData = GPerf.ReadTPM1D_Noop(pins);
	UTL_GPerf::PerfResults tcountNR2(GPerf.getResults());
    Cosmos::LoopTimer tloopNW(" threaded    NoopWr     ");
    Cosmos::LoopTimer tloopNR(" threaded    NoopRd     ");
	while(tloopNW.loopTag(20)) 
        GPerf.WriteTPM1D_Noop(pins, svData);
	while(tloopNR.loopTag(20)) 
        FloatM1D trnxdate = GPerf.ReadTPM1D_Noop(pins);

    GPerf.WriteTPM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime tTimeTW1;
    GPerf.WriteTPM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime tTimeTW2;
    GPerf.WriteTPM1D_TOnly(pins, svData);
	Cosmos::CpuTickTime tTimeTW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WriteTPM1D_TOnly(pins, svData);
	UTL_GPerf::PerfResults tcountTW2(GPerf.getResults());

    // Now do with an enum.
    GPerf.WriteTPM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime tTimeEW1;
    GPerf.WriteTPM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime tTimeEW2;
    GPerf.WriteTPM1D_EnumA(pins, svEDat);
	Cosmos::CpuTickTime tTimeEW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WriteTPM1D_EnumA(pins, svEDat);
	UTL_GPerf::PerfResults tcountEW2(GPerf.getResults());

    // Now do with validation enabled.
    GPerf.WriteTPM1D_TOval(pins, svData);
	Cosmos::CpuTickTime tTimeVW1;
    GPerf.WriteTPM1D_TOval(pins, svData);
	Cosmos::CpuTickTime tTimeVW2;
    GPerf.WriteTPM1D_TOval(pins, svData);
	Cosmos::CpuTickTime tTimeVW3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    GPerf.WriteTPM1D_TOval(pins, svData);
	UTL_GPerf::PerfResults tcountVW2(GPerf.getResults());

    FloatM1D trt1pvData = GPerf.ReadTPM1D_TOnly(pins);
    Cosmos::CpuTickTime tTimeTR1;
    FloatM1D trt2pvData = GPerf.ReadTPM1D_TOnly(pins);
    Cosmos::CpuTickTime tTimeTR2;
    FloatM1D trt3pvData = GPerf.ReadTPM1D_TOnly(pins);
    Cosmos::CpuTickTime tTimeTR3;
	GPerf.init(); // Do a run and capture the counters without timing the clear/capture time
    FloatM1D trt4pvData = GPerf.ReadTPM1D_TOnly(pins);
	UTL_GPerf::PerfResults tcountTR2(GPerf.getResults());
    Cosmos::LoopTimer tloopTW(" threaded    TagOnlyWr  ");
    Cosmos::LoopTimer tloopTR(" threaded    TagOnlyRd  ");
	while(tloopTW.loopTag(20)) 
        GPerf.WriteTPM1D_TOnly(pins, svData);
	while(tloopTR.loopTag(20)) 
        FloatM1D trtxdate = GPerf.ReadTPM1D_TOnly(pins);

	GPerf.init();
	Cosmos::CpuTickTime sTimeR1;
	for(Core::RsrcItemIter rItr(ipins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
		int hwval = rItr.getIterId();
		GPerf.testDataTbl[hwval] = hwval;
		GPerf.tag();
	}
	Cosmos::CpuTickTime sTimeR1e;
	UTL_GPerf::PerfResults countR1(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTimeR2;
	for(utl_IPinMLIter ip(ipins.Begin()); !ip.End(); ++ip) {
		int hwval = ip->GetTesterBusResourceItem().getRsrcNum();
		GPerf.testDataTbl[hwval] = 0;
		GPerf.tag();
	}
	Cosmos::CpuTickTime sTimeR2e;
	UTL_GPerf::PerfResults countR2(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTimeR3;
    GPerf.WritePM1D_RIt(pins, svData);
	Cosmos::CpuTickTime sTimeR3e;
	UTL_GPerf::PerfResults countR3(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTimeR4;
    GPerf.WriteTPM1D_RIt(pins, svData);
	Cosmos::CpuTickTime sTimeR4e;
	UTL_GPerf::PerfResults countR4(GPerf.getResults());

    CALLGRIND_START_INSTRUMENTATION;
	// Begin timing run without threading.
	GPerf.init();
	Cosmos::CpuTickTime sTime1A;
    GPerf.WritePM1D_RIt(pins, svData);
	Cosmos::CpuTickTime sTime1Ae;
	UTL_GPerf::PerfResults countA(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1B;
    GPerf.WritePM1D_IPIt(pins, svData);
	Cosmos::CpuTickTime sTime1Be;
	UTL_GPerf::PerfResults countB(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1C;
    GPerf.WritePM1D_IPVIt(pins, svData);
	Cosmos::CpuTickTime sTime1Ce;
	UTL_GPerf::PerfResults countC(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1D;
    GPerf.WritePM1D_SVIt(pins, svData);
	Cosmos::CpuTickTime sTime1De;
	UTL_GPerf::PerfResults countD(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1E;
    //FIXME GPerf.WritePM1D_SVCIt(pins, svData);
	Cosmos::CpuTickTime sTime1Ee;
	UTL_GPerf::PerfResults countE(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1F; 
    GPerf.Write(pins, 14.131e-5); // Includes a SV build.
	Cosmos::CpuTickTime sTime1Fe; 
	UTL_GPerf::PerfResults countF(GPerf.getResults());

	GPerf.init();
	Cosmos::CpuTickTime sTime1G;
	FloatM1D rd1pvData = GPerf.ReadPM1D_IPVIt(pins);
	Cosmos::CpuTickTime sTime1Ge;
	UTL_GPerf::PerfResults countG(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1H;
	FloatM1D rd1svData = GPerf.ReadPM1D_SVIt(pins);
	Cosmos::CpuTickTime sTime1He;
	UTL_GPerf::PerfResults countH(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1I;
	//FIXME FloatM1D rd1scData = GPerf.ReadPM1D_SVCIt(pins);
	Cosmos::CpuTickTime sTime1Ie;
	UTL_GPerf::PerfResults countI(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1J;
    GPerf.WritePM1D_HV1(pins, svData);
	Cosmos::CpuTickTime sTime1Je;
	UTL_GPerf::PerfResults countJ(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime1K;
	FloatM1D rd1hvData = GPerf.ReadPM1D_HV1(pins);
	Cosmos::CpuTickTime sTime1Ke;
	UTL_GPerf::PerfResults countK(GPerf.getResults());
	GPerf.init();
    FloatM2D nt_mSamples(pins.GetNumPins(), 256);
	Cosmos::CpuTickTime sTime1L;
    GPerf.ReadPM2D_HV  (pins, nt_mSamples);
	Cosmos::CpuTickTime sTime1Le;
    CHECK(checkM2DResults(pins, nt_mSamples,1) == false);
	UTL_GPerf::PerfResults countL(GPerf.getResults());
    CALLGRIND_STOP_INSTRUMENTATION;

	// Begin timing run with threading.
	GPerf.init();
	Cosmos::CpuTickTime sTime2A;
    GPerf.WriteTPM1D_RIt(pins, svData);
	Cosmos::CpuTickTime sTime2Ae;
	UTL_GPerf::PerfResults countAt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2B;
    GPerf.WriteTPM1D_IPIt(pins, svData);
	Cosmos::CpuTickTime sTime2Be;
	UTL_GPerf::PerfResults countBt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2C;
    GPerf.WriteTPM1D_IPVIt(pins, svData);
	Cosmos::CpuTickTime sTime2Ce;
	UTL_GPerf::PerfResults countCt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2D;
    GPerf.WriteTPM1D_SVIt(pins, svData);
	Cosmos::CpuTickTime sTime2De;
	UTL_GPerf::PerfResults countDt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2E;
    //FIXME GPerf.WriteTPM1D_SVCIt(pins, svData);
	Cosmos::CpuTickTime sTime2Ee;
	UTL_GPerf::PerfResults countEt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2F; 
    //No threaded version:  GPerf.Write(pins, 14.131e-5);
	Cosmos::CpuTickTime sTime2Fe; 
	UTL_GPerf::PerfResults countFt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2G;
	FloatM1D rt1pvData = GPerf.ReadTPM1D_IPVIt(pins);
	Cosmos::CpuTickTime sTime2Ge;
	UTL_GPerf::PerfResults countGt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2H;
	FloatM1D rt1svData = GPerf.ReadTPM1D_SVIt(pins);
	Cosmos::CpuTickTime sTime2He;
	UTL_GPerf::PerfResults countHt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2I;
	//FIXME FloatM1D rt1scData = GPerf.ReadTPM1D_SVCIt(pins);
	Cosmos::CpuTickTime sTime2Ie;
	UTL_GPerf::PerfResults countIt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2J;
    GPerf.WriteTPM1D_HV1(pins, svData);
	Cosmos::CpuTickTime sTime2Je;
	UTL_GPerf::PerfResults countJt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2K;
	FloatM1D rd2hvData = GPerf.ReadTPM1D_HV1(pins);
	Cosmos::CpuTickTime sTime2Ke;
	UTL_GPerf::PerfResults countKt(GPerf.getResults());
	GPerf.init();
    FloatM2D mt_mSamples(pins.GetNumPins(), 256);
	Cosmos::CpuTickTime sTime2L;
    GPerf.ReadTPM2D_HV  (pins, mt_mSamples);
	Cosmos::CpuTickTime sTime2Le;
    //FIXME:  CHECK(checkM2DResults(pins, nt_mSamples,1) == false);
	UTL_GPerf::PerfResults countLt(GPerf.getResults());

	GPerf.init();
	Cosmos::CpuTickTime sTime2M;
    GPerf.WriteTPM1D_HVNC_BW(pins, svData);
	Cosmos::CpuTickTime sTime2Me;
	UTL_GPerf::PerfResults countMt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2N;
    GPerf.WriteTPM1D_HVNC_BR(pins, svData);
	Cosmos::CpuTickTime sTime2Ne;
	UTL_GPerf::PerfResults countNt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2O;
    GPerf.WriteTPM1D_HVNC_BT(pins, svData);
	Cosmos::CpuTickTime sTime2Oe;
	UTL_GPerf::PerfResults countOt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2P;
	FloatM1D rd2nbwData = GPerf.ReadTPM1D_HVNC_BW(pins);
	Cosmos::CpuTickTime sTime2Pe;
	UTL_GPerf::PerfResults countPt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2Q;
	FloatM1D rd2nbrData = GPerf.ReadTPM1D_HVNC_BR(pins);
	Cosmos::CpuTickTime sTime2Qe;
	UTL_GPerf::PerfResults countQt(GPerf.getResults());
	GPerf.init();
	Cosmos::CpuTickTime sTime2R;
	FloatM1D rd2nbtData = GPerf.ReadTPM1D_HVNC_BT(pins);
	Cosmos::CpuTickTime sTime2Re;
	UTL_GPerf::PerfResults countRt(GPerf.getResults());

	std::cout<<" TestTimes: "<<ipins.GetFilteredTesterBusResource()<<std::endl;
	std::cout<<"   Init   "<<Cosmos::SecondsValue(preTimeC.time(preTimeA))<<std::endl;
	std::cout<<"   Ref1 NoopWrite:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeNW2.time(sTimeNW1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeNW2.time(tTimeNW1))
			 <<std::endl;
	std::cout<<"   Ref2 NoopWrite:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeNW3.time(sTimeNW2))<<" "<<countNW2
			 <<std::setw(19)<<Cosmos::SecondsValue(tTimeNW3.time(tTimeNW2))<<" "<<tcountNW2
			 <<std::endl;
	std::cout<<"   Ref1 NoopRead: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeNR2.time(sTimeNR1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeNR2.time(tTimeNR1))
			 <<std::endl;
	std::cout<<"   Ref2 NoopRead: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeNR3.time(sTimeNR2))<<" "<<countNR2
			 <<std::setw(19)<<Cosmos::SecondsValue(tTimeNR3.time(tTimeNR2))<<" "<<tcountNR2
			 <<std::endl;

	std::cout<<"   Ref1 TOnlyWr:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeTW2.time(sTimeTW1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeTW2.time(tTimeTW1))
			 <<std::endl;
	std::cout<<"   Ref2 TOnlyWr:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeTW3.time(sTimeTW2))<<" "<<countTW2
			 <<std::setw(16)<<Cosmos::SecondsValue(tTimeTW3.time(tTimeTW2))<<" "<<tcountTW2
			 <<std::endl;
	std::cout<<"   Ref1 EnumWr:   "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeEW2.time(sTimeEW1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeEW2.time(tTimeEW1))
			 <<std::endl;
	std::cout<<"   Ref2 EnumWr:   "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeEW3.time(sTimeEW2))<<" "<<countEW2
			 <<std::setw(16)<<Cosmos::SecondsValue(tTimeEW3.time(tTimeEW2))<<" "<<tcountEW2
			 <<std::endl;
	std::cout<<"   Ref1 EnumWrex: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeFW2.time(sTimeFW1))
			 <<std::endl;
	std::cout<<"   Ref2 EnumWrex: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeFW3.time(sTimeFW2))<<" "<<countFW2
			 <<std::endl;
	std::cout<<"   Ref1 TOValWr:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeVW2.time(sTimeVW1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeVW2.time(tTimeVW1))
			 <<std::endl;
	std::cout<<"   Ref2 TOValWr:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeVW3.time(sTimeVW2))<<" "<<countVW2
			 <<std::setw(16)<<Cosmos::SecondsValue(tTimeVW3.time(tTimeVW2))<<" "<<tcountVW2
			 <<std::endl;
	std::cout<<"   Ref1 TOnlyRd:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeTR2.time(sTimeTR1))
			 <<std::setw(25)<<Cosmos::SecondsValue(tTimeTR2.time(tTimeTR1))
			 <<std::endl;
	std::cout<<"   Ref2 TOnlyRd:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeTR3.time(sTimeTR2))<<" "<<countTR2
			 <<std::setw(16)<<Cosmos::SecondsValue(tTimeTR3.time(tTimeTR2))<<" "<<tcountTR2
			 <<std::endl<<std::endl;
    std::cout<<sloopNW<<std::endl;
    std::cout<<sloopTW<<std::endl;
    std::cout<<tloopNW<<std::endl;
    std::cout<<tloopTW<<std::endl;
    std::cout<<sloopNR<<std::endl;
    std::cout<<sloopTR<<std::endl;
    std::cout<<tloopNR<<std::endl;
    std::cout<<tloopTR<<std::endl<<std::endl;
    
	std::cout<<"   Ref1 RsrcIter: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeR1e.time(sTimeR1))<<" "<<countR1
			 <<std::endl;
	std::cout<<"   Ref2 IPinIter: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeR2e.time(sTimeR2))<<" "<<countR2
			 <<std::endl;
	std::cout<<"   Ref3 RsrcIter: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeR3e.time(sTimeR3))<<" "<<countR3
			 <<std::setw(12)<<Cosmos::SecondsValue(sTimeR4e.time(sTimeR4))<<" "<<countR4
			 <<std::endl;
	std::cout<<"   TestA RsrcIter:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ae.time(sTime1A))<<" "<<countA
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Ae.time(sTime2A))<<" "<<countAt
			 <<std::endl;
	std::cout<<"   TestB IPinIter:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Be.time(sTime1B))<<" "<<countB
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Be.time(sTime2B))<<" "<<countBt
			 <<std::endl;
	std::cout<<"   TestC IPVIter: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ce.time(sTime1C))<<" "<<countC
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Ce.time(sTime2C))<<" "<<countCt
			 <<std::endl;
	std::cout<<"   TestD IPSVIter:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1De.time(sTime1D))<<" "<<countD
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2De.time(sTime2D))<<" "<<countDt
			 <<std::endl;
	std::cout<<"   TestE IPSVCItr:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ee.time(sTime1E))<<" "<<countE
			 <<std::setw(19)<<Cosmos::SecondsValue(sTime2Ee.time(sTime2E))<<" "<<countEt
			 <<std::endl;
	std::cout<<"   TestF: FloatM: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Fe.time(sTime1F))<<" "<<countF
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Fe.time(sTime2F))<<" "<<countFt
			 <<std::endl;
	std::cout<<"   TestG: IPVRead:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ge.time(sTime1G))<<" "<<countG
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Ge.time(sTime2G))<<" "<<countGt
			 <<std::endl;
	std::cout<<"   TestH: SVRead: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1He.time(sTime1H))<<" "<<countH
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2He.time(sTime2H))<<" "<<countHt
			 <<std::endl;
	std::cout<<"   TestI: SVCRead:"
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ie.time(sTime1I))<<" "<<countI
			 <<std::setw(19)<<Cosmos::SecondsValue(sTime2Ie.time(sTime2I))<<" "<<countIt
			 <<std::endl;
	std::cout<<"   TestJ: HV1Wr:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Je.time(sTime1J))<<" "<<countJ
			 <<std::setw(16)<<Cosmos::SecondsValue(sTime2Je.time(sTime2J))<<" "<<countJt
			 <<std::endl;
	std::cout<<"   TestK: HV1Rd:  "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Ke.time(sTime1K))<<" "<<countK
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Ke.time(sTime2K))<<" "<<countKt
			 <<std::endl;
	std::cout<<"   TestL: M2D_Rd: "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime1Le.time(sTime1L))<<" "<<countL
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Le.time(sTime2L))<<" "<<countLt
			 <<std::endl;
	std::cout<<"   TestM: HVBW-Wr:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Me.time(sTime2M))<<" "<<countMt
			 <<std::endl;
	std::cout<<"   TestN: HVBR-Wr:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Ne.time(sTime2N))<<" "<<countNt
			 <<std::endl;
	std::cout<<"   TestO: HVBT-Wr:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Oe.time(sTime2O))<<" "<<countOt
			 <<std::endl;
	std::cout<<"   TestP: HVBW-Rd:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Pe.time(sTime2P))<<" "<<countPt
			 <<std::endl;
	std::cout<<"   TestQ: HVBR-Rd:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Qe.time(sTime2Q))<<" "<<countQt
			 <<std::endl;
	std::cout<<"   TestR: HVBT-Rd:"
			 <<std::setw(12)<<" "<<"             "
			 <<std::setw(12)<<Cosmos::SecondsValue(sTime2Re.time(sTime2R))<<" "<<countRt
			 <<std::endl;
}


namespace {
	std::vector<std::pair<const char*, double> > _tagTable;
	class TimeCapture {
		Cosmos::CpuTickTime start;
		const char *_name;
	public:
		TimeCapture(const char *n): _name(n) {}
		~TimeCapture() {
			Cosmos::CpuTickTime stop;
			_tagTable.push_back(std::pair<const char*, double>(_name,stop.time(start)));
		}
	private: // Disallow copies of any kind.
		TimeCapture(const TimeCapture&);
		TimeCapture &operator=(const TimeCapture&);
	};
	const bool doWait(true);
	const bool doVarigate(false);
	double firstRef(0);
}

TEST(LoopNoThread_HWVal)
{
	std::cout << "Generic IDriver LoopPerformance:" << std::endl;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const PinML pins("all_pins");
	FloatM1D hv1a(pins.GetNumPins(), 1.5);
	FloatM1D hv2a(pins.GetNumPins(), 0.4);
	FloatM1D hv3a(pins.GetNumPins(), 1.8);
	FloatM1D hv1b(pins.GetNumPins(), 2.5);
	FloatM1D hv2b(pins.GetNumPins(), 0.9);
	FloatM1D hv3b(pins.GetNumPins(), 2.3);
	if (doVarigate) {
		VarigateFloatM1D(hv1a);
		VarigateFloatM1D(hv2a);
		VarigateFloatM1D(hv3a);
		VarigateFloatM1D(hv1b);
		VarigateFloatM1D(hv2b);
		VarigateFloatM1D(hv3b);
	}

	_tagTable.clear();
	{
		TimeCapture tag("nt-LoopLevels:setting1");
		GPerf.WritePM1D_HV1  (pins, hv1a);
		GPerf.WritePM1D_HV2  (pins, hv2a);
		GPerf.WritePM1D_HV3  (pins, hv3a);
		if (doWait) hwc.usDelay().wait();
	}
	{
		TimeCapture tag("nt-LoopLevels:setting2");
		GPerf.WritePM1D_HV1  (pins, hv1b);
		GPerf.WritePM1D_HV2  (pins, hv2b);
		GPerf.WritePM1D_HV3  (pins, hv3b);
		if (doWait) hwc.usDelay().wait();
	}
	double firstTag = _tagTable.back().second;
	firstRef = firstTag;
	Cosmos::MicroSecDelay dmyTime;
	Cosmos::MicroSecDelay testTime(10000000); // Run for 10 seconds.
	for (int i(50); (--i > 0) && !testTime.isDone(); ) {
		{
			TimeCapture tag("nt-LoopLevels:setting1");
			GPerf.WritePM1D_HV1  (pins, hv1a);
			GPerf.WritePM1D_HV2  (pins, hv2a);
			GPerf.WritePM1D_HV3  (pins, hv3a);
			if (doWait) hwc.usDelay().wait();
			hwc.usDelay() |= dmyTime;
		}
		{
			TimeCapture tag("nt-LoopLevels:setting2");
			GPerf.WritePM1D_HV1  (pins, hv1b);
			GPerf.WritePM1D_HV2  (pins, hv2b);
			GPerf.WritePM1D_HV3  (pins, hv3b);
			if (doWait) hwc.usDelay().wait();
		}
		{
            FloatM2D mSamples(pins.GetNumPins(), 256);
            {
                TimeCapture tag("nt-LoopM2D Read");
                GPerf.ReadPM2D_HV  (pins, mSamples);
            }
            {
                TimeCapture tag("nt-LoopM2D Check");
                CHECK(checkM2DResults(pins, mSamples, 0) == false);
            }
        }
	}
	double lastTag = _tagTable.back().second;

	std::cout<<"\n Non-Threaded: TagTimer Table: "<<std::endl;
    int i(0);
	for( ; i< 10 && i < _tagTable.size(); i++) 
		std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
	//for( ; i< _tagTable.size() -8; i+=8) 
    //std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
    std::cout<<"  ..."<<std::endl;
    if (i < (_tagTable.size() -8)) i = _tagTable.size() -8;
	for( ; i< _tagTable.size(); i++) 
		std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
	std::cout<<"  First / last delta= "<<Cosmos::SecondsValue(lastTag-firstTag)
			 <<" "<<_tagTable.size()<<" entries: "
			 <<(doWait?"withWait":"noWait")<<" "
			 <<(doVarigate?"multiValue":"singleValue")<<std::endl;
	std::cout<<std::endl;
}

TEST(LoopThreaded_HWVal)
{
	std::cout << "Generic IDriver Thread Performance:" << std::endl;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const PinML pins("all_pins");
	FloatM1D hv1a(pins.GetNumPins(), 1.5);
	FloatM1D hv2a(pins.GetNumPins(), 0.4);
	FloatM1D hv3a(pins.GetNumPins(), 1.8);
	FloatM1D hv1b(pins.GetNumPins(), 2.5);
	FloatM1D hv2b(pins.GetNumPins(), 0.9);
	FloatM1D hv3b(pins.GetNumPins(), 2.3);
	if (doVarigate) {
		VarigateFloatM1D(hv1a);
		VarigateFloatM1D(hv2a);
		VarigateFloatM1D(hv3a);
		VarigateFloatM1D(hv1b);
		VarigateFloatM1D(hv2b);
		VarigateFloatM1D(hv3b);
	}

	_tagTable.clear();
	{
		TimeCapture tag("MT-LoopLevels:setting1");
		GPerf.WriteTPM1D_HV1  (pins, hv1a);
		GPerf.WriteTPM1D_HV2  (pins, hv2a);
		GPerf.WriteTPM1D_HV3  (pins, hv3a);
		if (doWait) hwc.usDelay().wait();
	}
	{
		TimeCapture tag("MT-LoopLevels:setting2");
		GPerf.WriteTPM1D_HV1  (pins, hv1b);
		GPerf.WriteTPM1D_HV2  (pins, hv2b);
		GPerf.WriteTPM1D_HV3  (pins, hv3b);
		if (doWait) hwc.usDelay().wait();
	}
	double firstTag = _tagTable.back().second;
	Cosmos::MicroSecDelay testTime(10000000); // Run for 10 seconds.
	for (int i(50); (--i > 0) && !testTime.isDone(); ) {
		{
			TimeCapture tag("MT-LoopLevels:setting1");
			GPerf.WriteTPM1D_HV1  (pins, hv1a);
			GPerf.WriteTPM1D_HV2  (pins, hv2a);
			GPerf.WriteTPM1D_HV3  (pins, hv3a);
			if (doWait) hwc.usDelay().wait();
		}
		{
			TimeCapture tag("MT-LoopLevels:setting2");
			GPerf.WriteTPM1D_HV1  (pins, hv1b);
			GPerf.WriteTPM1D_HV2  (pins, hv2b);
			GPerf.WriteTPM1D_HV3  (pins, hv3b);
			if (doWait) hwc.usDelay().wait();
		}
		{
            FloatM2D mSamples(pins.GetNumPins(), 256);
            {
                TimeCapture tag("MT-LoopM2D Read");
                GPerf.ReadTPM2D_HV  (pins, mSamples);
            }
            {
                TimeCapture tag("MT-LoopM2D Check");
                //FIXME:  checkM2DResults(pins, mSamples, 0);
            }
        }
	}
	double lastTag = _tagTable.back().second;


	std::cout<<"\n Threaded: TagTimer Table: "<<std::endl;
    int i(0);
	for( ; i< 10 && i < _tagTable.size(); i++) 
		std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
	//for( ; i< _tagTable.size() -8; i+=8) 
    //std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
    std::cout<<"  ..."<<std::endl;
    if (i < (_tagTable.size() -8)) i = _tagTable.size() -8;
	for( ; i< _tagTable.size(); i++) 
		std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
	std::cout<<"  First / last delta= "<<Cosmos::SecondsValue(lastTag-firstTag)
			 <<" "<<_tagTable.size()<<" entries: "
			 <<(doWait?"withWait":"noWait")<<" "
			 <<(doVarigate?"multiValue":"singleValue")<<std::endl;
	std::cout<<"  Ref   / last delta= "<<Cosmos::SecondsValue(lastTag-firstRef)<<std::endl;
	std::cout<<std::endl;
}

TEST(TriggerThreaded_UTErr)
{
	char *envVal(getenv("MThread_Error_TestCondition"));
	if (!envVal) {
		std::cout << "Skipping Thread err generation. setenv MThread_Error_TestCondition [0,1,2]" << std::endl;
		return;
	}
	int envCode(atoi(envVal));
	
	std::cout << "Generic IDriver Thread UTErr generation: "<< envCode << std::endl;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const PinML pins("all_pins");
	FloatM1D errCode_n1 (pins.GetNumPins(), -2.0);
	FloatM1D errCode_p1 (pins.GetNumPins(),  2.0);
	FloatM1D errCode_0  (pins.GetNumPins(),  0.0);

	GPerf.WriteTPM1D_UTErr (pins, errCode_n1);
	FloatM1D err1 = GPerf.ReadTPM1D_UTErr (pins);

	GPerf.WriteTPM1D_UTErr (pins, errCode_p1);
	FloatM1D err2 = GPerf.ReadTPM1D_UTErr (pins);

	if (envCode > 1) { // This will crash the current support scheme. SPR
		GPerf.WriteTPM1D_UTErr (pins, errCode_0);
		FloatM1D err3 = GPerf.ReadTPM1D_UTErr (pins);
	}
}

namespace {
    bool checkPinValues(Core::HWContext &hwc, utl_IPinML &pins, int regAddr, int code) {
        // Use the resource Cache so the SiteMask is applied so "hasIntersect" is valid.
        const Core::ResourceCache &filtRsrc(pins.GetFilteredTesterBusResource());
        std::cout << " Filtered= "<<filtRsrc<<std::endl;
        const char *sep = " ";
        std::cout<<std::hex<<std::setfill('0');
        int i(0), priorSite(-1);
        unsigned int testVal;
        Core::Register &reg(hwc.getRegister());
        bool err(false);
        for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);
            unsigned int rval(reg.read(regAddr));
            std::cout<<sep<<std::setw(8)<<rval;
            sep = (++i % 12) ? " " : "\n ";
            if (filtRsrc.hasIntersect(rItr.getResourceItem())) {
                if (priorSite == -1)
                    priorSite = rItr.getSiteId();
                else if (code == 0)
                    err |= (testVal != rval);
                else if (code == 2)
                    err |= (testVal == rval);
                else if (priorSite == rItr.getSiteId()) 
                    err |= (testVal != rval);
                else {
                    priorSite = rItr.getSiteId();
                    err |= (testVal == rval);
                }
                testVal = rval;
            }
        }
        std::cout<<std::hex<<"\n";
        if (err) std::cout<<" **** Error in expected values "<<(code==0 ? "" : code==1 ? "by site" : " by pin");
        std::cout<<std::endl;
        return err;
    }
}

TEST(CheckPinML_RegWrite)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!hwc.isSimMode()) return;

	std::cout << "Generic IDriver CheckPinML regWrite by site: "<< std::endl;
    Sites savedSites = ActiveSites;

    const PinML pins("all_pins");
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    Core::SitelessHwResource sitelessRsrcs(ipins.GetInternalTesterBusResourceId());
    Core::Resource allRsrcs(ipins.GetInternalTesterBusResourceId());
    Core::HWContext::ResourcePusher pusher(hwc, sitelessRsrcs);

    std::cout << " Siteless= "<< sitelessRsrcs<<std::endl;
    for(Core::SiteRsrcIter sItr(sitelessRsrcs); !sItr.atEnd(); ++sItr)
        std::cout << " Site: "<<*sItr<<std::endl;

	FloatM1D hv1d(pins.GetNumPins(), 0.0);
	FloatM1D hv1c(pins.GetNumPins(), 2.7);
	FloatM1D hv1b(pins.GetNumPins(), 0.9);
	FloatM1D hv1a(pins.GetNumPins(), 2.5);
    VarigateFloatM1D(hv1a);
    VarigateFloatBySiteM1D(hv1b);

    std::cout<<" Sites=" << savedSites << std::endl;
    GPerf.WritePM1D_HV1(pins, hv1c);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 0));

    GPerf.WritePM1D_HV1(pins, hv1a);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 2));

    GPerf.WritePM1D_HV1(pins, hv1b);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 1));

    GPerf.WritePM1D_HV1(pins, hv1d);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 0));

    RunTime.SetActiveSites(SITE_1 + SITE_3 + SITE_4);

    Sites curSites = ActiveSites;
    std::cout<<" Sites=" << curSites << std::endl;
    GPerf.WritePM1D_HV1(pins, hv1c);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 0));

    GPerf.WritePM1D_HV1(pins, hv1a);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 2));

    GPerf.WritePM1D_HV1(pins, hv1b);
    CHECK(!checkPinValues(hwc, ipins, 0x1ff0, 1));

    RunTime.SetActiveSites(savedSites);
}

TEST(M2D_MultiThread_DriverAccess)
{
    const PinML pins("all_pins");
	std::cout<<"Performing M2D multi-thread update check: "
             <<"\n Running hard loop test, 500 times, 8 samples: "<<std::endl;
    bool err = false;
    for(int x(500); --x > 0; ) {
        FloatM2D mSamples(pins.GetNumPins(), 8);
        GPerf.ReadTPM2D_HV  (pins, mSamples);
        err |= checkM2DResults(pins, mSamples, 0);
    }

	std::cout<<"\n Running hard loop test, 500 times, 4 samples: "<<std::endl;
    for(int x(500); --x > 0; ) {
        FloatM2D mSamples(pins.GetNumPins(), 4);
        GPerf.ReadTPM2D_HV  (pins, mSamples);
        err |= checkM2DResults(pins, mSamples, 0);
    }

	std::cout<<"\n Running hard loop test, 500 times, 16 samples: "<<std::endl;
    for(int x(500); --x > 0; ) {
        FloatM2D mSamples(pins.GetNumPins(), 16);
        GPerf.ReadTPM2D_HV  (pins, mSamples);
        err |= checkM2DResults(pins, mSamples, 0);
    }

	std::cout<<"\n Running hard loop test, 500 times, 64 samples: "<<std::endl;
    for(int x(500); --x > 0; ) {
        FloatM2D mSamples(pins.GetNumPins(), 64);
        GPerf.ReadTPM2D_HV  (pins, mSamples);
        err |= checkM2DResults(pins, mSamples, 0);
    }
    if (err) 
        std::cout<<" ****** Multi-threaded Structured variable update error detected."<<std::endl;
    // FIXME: This needs to pass.  CHECK(err==false);
}

