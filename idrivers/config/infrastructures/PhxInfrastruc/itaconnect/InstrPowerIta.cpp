/*************************************************************************\
* (c) Copyright 2011-2025, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "InstrPowerIta.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/itacap/ItaDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::ItaConnect::InstrPowerIta;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _iPwrCapPath  ("hw.Phoenix.Power");

	Cosmos::CapImpl::DriverDesc _iPwrDescription("\
Phoenix::InstrPower:  Provides access to Instrument power control and sensor capabilites.");

	Cosmos::CapImpl::CallbackToken tSwFrq("SwitcherFreq", "Switcher frequency");
	Cosmos::CapImpl::CallbackToken tSensorType("SensorType", "sensor type, setI sets the type of sensor to read, getI returns the type (defaulted to 0=Temperature), getIArray returns all supported types, getSArray returns all supported type names");
	Cosmos::CapImpl::CallbackToken tSensor("Sensor", "Get board sensor info for a type, getD returns the average, getDarray reurns all sensor values, getIArray returns sensor ids, getSArray returns sensor names");
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrPowerIta::Factory::Factory(Core::InstrumentTypeInfo &tInfo):
	ItaFactory(_iPwrCapPath.str(), tInfo)
{
	add(new Core::ItaDriverDCallback<InstrPowerIta,Factory>(tSwFrq,this,&InstrPowerIta::setSwitchFreq,&InstrPowerIta::getSwitchFreq));

	Core::ItaDriverAnyCallback<InstrPowerIta,Factory> *sensorTypeCb;
	add(sensorTypeCb = new Core::ItaDriverAnyCallback<InstrPowerIta,Factory>(tSensorType, this));
	sensorTypeCb->addI(&InstrPowerIta::setSensorType, &InstrPowerIta::getSensorType, 0, &InstrPowerIta::getSensorTypes);
	sensorTypeCb->addS(0/*&InstrPowerIta::setSensorType*/, 0, 0, &InstrPowerIta::getSensorTypeNames);

	Core::ItaDriverAnyCallback<InstrPowerIta,Factory> *anySensorCb;
	add(anySensorCb = new Core::ItaDriverAnyCallback<InstrPowerIta,Factory>(tSensor, this));
	anySensorCb->addD(0, &InstrPowerIta::getSensorValueAvg, 0, &InstrPowerIta::getSensorValues);
	anySensorCb->addI(0, 0, 0, &InstrPowerIta::getSensorSwIds);
	anySensorCb->addS(0, 0, 0, &InstrPowerIta::getSensorNames);
}

InstrPowerIta::Factory::~Factory()
{
}

void InstrPowerIta::Factory::initSwitcherFreq(Core::HWContext &hwc)
{
    Cosmos::CapContext ccxt;
    Core::ItaContext icxt(ccxt);
    Core::HWContext::ResourcePusher pusher(icxt.getHWContext(), hwc.getResource());
    doReset(icxt);
}

void InstrPowerIta::Factory::doInit(Core::ItaContext &cxt)
{
	doReset(cxt);
}

void InstrPowerIta::Factory::doReset(Core::ItaContext &cxt) 
{
	driverTokenHandler(cxt,0)->setSwitchFreq(Cosmos::Token::emptyToken(), 0, cxt, false);
}

const Cosmos::CapImpl::DriverDesc &InstrPowerIta::Factory::getDescription() const 
{
	return _iPwrDescription;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrPowerIta::InstrPowerIta(InstrPowerIta::Factory &p) :
	ItaDriver(p), type(Core::SensorType::Temperature)
{
}

InstrPowerIta::~InstrPowerIta()
{
}

void InstrPowerIta::setSensorType(const Cosmos::Token&, int val, Core::ItaContext &, bool)
{
	type = val;
}

void InstrPowerIta::getSensorType(const Cosmos::Token&, int &val, Core::ItaContext &)
{
	val = type;
}

void InstrPowerIta::getSensorTypes(const Cosmos::Token&, Cosmos::ArrayOfInt &types, int index, int length, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	auto sensorType = sensorMgr.types();
	types.resize(sensorType.numBits());
	int idx(-1);
	for (auto ttr(sensorType.begin()), tEnd(sensorType.end()); ttr != tEnd; ++ttr) {
		types[++idx] = *ttr;
	}
}

void InstrPowerIta::getSensorTypeNames(const Cosmos::Token&, Cosmos::ArrayOfString &types, int index, int length, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	auto t = sensorMgr.types();
	types.resize(t.numBits());
	int idx(-1);
	for (auto ttr(t.begin()), tEnd(t.end()); ttr != tEnd; ++ttr) {
		switch (*ttr) {
			case 0: types[++idx] = "Temperature"; break;
			case 1: types[++idx] = "Humidity"; break;
		}
	}
}

void InstrPowerIta::getSensorValueAvg(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	val = sensorMgr.readAverage(hwc, type);
}

void InstrPowerIta::getSensorValues(const Cosmos::Token&, Cosmos::ArrayOfDouble &arr, int index, int length, Core::ItaContext &cxt)
{
	// for now ignore int arguments index & length, can enhance if desired
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	sensorMgr.blockRead(hwc, arr, type);
}

void InstrPowerIta::getSensorSwIds(const Cosmos::Token&, Cosmos::ArrayOfInt &swIds, int index, int length, Core::ItaContext &cxt)
{
	// for now ignore int arguments index & length, can enhance if desired
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	sensorMgr.swIds(swIds, type);
}

void InstrPowerIta::getSensorNames(const Cosmos::Token&, Cosmos::ArrayOfString &names, int index, int length, Core::ItaContext &cxt)
{
	// for now ignore int arguments index & length, can enhance if desired
	Core::HWContext &hwc(cxt.getHWContext());
	Core::SensorMgr const &sensorMgr(hwc.getResource().getFirstResourceItem().getInstrument().getBus().getSensorMgr());
	sensorMgr.names(names, type);
}
//-----------------------------------------------------------------------------
