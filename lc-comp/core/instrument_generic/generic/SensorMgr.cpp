/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "SensorMgr.h" // assure can compile standalone
#include "InstrumentBusSM.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "testerbus/hwaccess/HWContext.h"
#include <string>

//#define SENSORMGR_DEBUG
#ifdef SENSORMGR_DEBUG
#include "cap/worker/server/CapServer.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#endif

using namespace LTXC;
using SensorType = LTXC::Core::SensorType;
using Sensor = LTXC::Core::Sensor;
using SensorMgr = LTXC::Core::SensorMgr;

namespace {
  class NullSensor : public Sensor
  {
  public:
    NullSensor() : Sensor(0, "NullSensor", 0.0) {}
    ~NullSensor() {}

    bool isAvailable(Core::HWContext &) const { return false; } // should never be called
    void init(Core::HWContext &) {} // should never be called

protected:
    double readHw(Core::HWContext &, int) { return -273.15; } // absolute zero in C

  private:
    // disallow copies of any kind
    NullSensor(NullSensor const &) = delete;
    NullSensor &operator=(NullSensor const &) = delete;
  };
  NullSensor nullSensor;

  // singleton unique thread to read threaded sensors in a loop
  class SensorReader : public Cosmos::BasicThread
  {
    friend std::ostream &operator<<(std::ostream &stm, SensorReader const &self);

  public:
    static SensorReader &getInstance() {
      static SensorReader *instance(new SensorReader());
      return *instance;
    }

    SensorReader() : Cosmos::BasicThread("SensorReader"), convTimeMax(50e-6) {}
    ~SensorReader();

    void add(Sensor *sensor); // add sensor to the list
    void startup(); // starts unique thread if any threaded sensors

  private:
    std::recursive_mutex readerMtx;
    double convTimeMax; // max(sensors conversionTime)
    using SensorList = std::list<Sensor *>;
    SensorList sensors; // list of sensors to read in the unique thread

    void Exec(); // thread control method that reads the list of sensors

    // disallow copies of any kind
    SensorReader(SensorReader const &) = delete;
    SensorReader &operator=(SensorReader const &) = delete;
  };
}

Sensor::Sensor(unsigned swId, std::string const &name, double conversionTime, bool isThreaded, Cosmos::BitMask const &types) :
  _swId(swId), _name(name), _conversionTime(conversionTime), _types(types),
  _isThreaded(isThreaded), valuesByType(types.numBits())
{
}

Sensor::~Sensor()
{
}

double Sensor::read(Core::HWContext &hwc, int type)
{
  if (!_isThreaded)
    return readHw(hwc, type);

  std::lock_guard<std::recursive_mutex> lock(const_cast<Sensor *>(this)->valueMtx);
  return valuesByType[_types.deltaBits(0, type)];
}

void Sensor::blockRead(Core::HWContext &hwc, Cosmos::ArrayOfDouble &values)
{
  if (!_isThreaded) {
    values.resize(_types.numBits());
    int idx(-1);
    for (auto ttr(_types.begin()), tEnd(_types.end()); ttr != tEnd; ++ttr)
      values[++idx] = readHw(hwc, *ttr);
  }
  else {
    std::lock_guard<std::recursive_mutex> lock(const_cast<Sensor *>(this)->valueMtx);
    values = valuesByType;
  }
}

void Sensor::threadBlockRead(Core::HWContext &hwc)
{
  int idx(-1);
  std::lock_guard<std::recursive_mutex> lock(valueMtx);
  for (auto ttr(_types.begin()), tEnd(_types.end()); ttr != tEnd; ++ttr)
    valuesByType[++idx] = readHw(hwc, *ttr);
}

SensorMgr::SensorMgr() :
  isRegistered(false)
{
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::SensorMgr(), " << this << ", serverMode,0x" << std::hex << Cosmos::CapServer::getServerMode() << std::dec << std::endl;
#endif
}

SensorMgr::~SensorMgr()
{
  sensors.clear();
  sensorsByType.clear();
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::~SensorMgr(), " << this << ", serverMode,0x" << std::hex << Cosmos::CapServer::getServerMode() << std::dec << ',' << (*this) << std::endl;
#endif
}

void SensorMgr::emplace(Core::SensorUptr &sensor)
{
  auto res(sensors.try_emplace(sensor->swId(), std::move(sensor)));
  _types |= res.first->second.get()->types();
}

void SensorMgr::finalize()
{
  if (!_types.empty()) {
    // TODO is session leader (non and instancing)
    int const numTypes(_types.last() + 1);
    sensorsByType.resize(numTypes);
    SensorReader &reader(SensorReader::getInstance());
    for (auto const &[swId, sensor] : sensors) {
      for (auto ttr(sensor->types().begin()), tEnd(sensor->types().end()); ttr != tEnd; ++ttr)
        sensorsByType[*ttr].emplace_back(sensor.get());
      if (sensor->isThreaded())
        reader.add(sensor.get());
    }
    reader.startup(); // does not start if empty list of threaded sensors
  }
  isRegistered = true;
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::finalize(), " << this << ',' << (*this) << std::endl;
#endif
}

double SensorMgr::read(unsigned swId, Core::HWContext &hwc, int type) const
{
  auto const &itr(sensors.find(swId));
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::read(" << swId << ", " << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
  return (sensors.end() == itr || !itr->second->types()[type]) ? nullSensor.read(hwc, type) : itr->second->read(hwc, type);
}

void SensorMgr::blockRead(Core::HWContext &hwc, Cosmos::ArrayOfDouble &values, int type) const
{
  if (type >= sensorsByType.size())
    return;

  SensorList const &lsensorsByType(sensorsByType[type]);
  values.resize(lsensorsByType.size());
  int idx(-1);
  for (Sensor *sensor : lsensorsByType)
    values[++idx] = sensor->read(hwc, type);
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::blockRead(" << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
}

double SensorMgr::readAverage(Core::HWContext &hwc, int type) const
{
  if (type >= sensorsByType.size())
    return nullSensor.read(hwc, type);

  double value(0.0);
  SensorList const &lsensorsByType(sensorsByType[type]);
  for (Sensor *sensor : lsensorsByType)
    value += sensor->read(hwc, type);
  int const len(lsensorsByType.size());
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::readAverage(" << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
  return (!len) ? value : (value / len);
}

void SensorMgr::swIds(Cosmos::ArrayOfInt &swIds, int type) const
{
  if (type >= sensorsByType.size())
    return;

  SensorList const &lsensorsByType(sensorsByType[type]);
  int const len(lsensorsByType.size());
  swIds.resize(len);
  int idx(-1);
  for (Sensor const *sensor : lsensorsByType) {
    swIds[++idx] = sensor->swId();
  }
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::swIds(" << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
}

void SensorMgr::names(Cosmos::ArrayOfString &names, int type) const
{
  if (type >= sensorsByType.size())
    return;

  SensorList const &lsensorsByType(sensorsByType[type]);
  int const len(lsensorsByType.size());
  names.resize(len);
  int idx(-1);
  for (Sensor const *sensor : lsensorsByType) {
    names[++idx] = sensor->name();
  }
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::names(" << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
}

void SensorMgr::ids(Cosmos::ArrayOfInt &swIds, Cosmos::ArrayOfString &names, int type) const
{
  if (type >= sensorsByType.size())
    return;

  SensorList const &lsensorsByType(sensorsByType[type]);
  int const len(lsensorsByType.size());
  swIds.resize(len);
  names.resize(len);
  int idx(-1);
  for (Sensor const *sensor : lsensorsByType) {
    swIds[++idx] = sensor->swId();
    names[  idx] = sensor->name();
  }
#ifdef SENSORMGR_DEBUG
  Cosmos::ThreadTagger() << "SensorMgr::ids(" << static_cast<SensorType>(type) << "), " << this << ',' << (*this) << std::endl;
#endif
}

bool SensorMgr::isSensorAvailable(unsigned swId) const
{
  return sensors.count(swId);
}

SensorReader::~SensorReader()
{
  shutdown(); // assure thread shutdown before our object data is disposed
  std::lock_guard<std::recursive_mutex> lock(readerMtx);
  sensors.clear();
}

void SensorReader::startup()
{
  bool isAnySensor(false);
  {
    std::lock_guard<std::recursive_mutex> lock(readerMtx);
    isAnySensor = !sensors.empty();
  }
  if (isAnySensor)
    BasicThread::startup(); // smart not to restart if started
}

void SensorReader::add(Sensor *sensor)
{
  if (!sensor)
    return;
  std::lock_guard<std::recursive_mutex> lock(readerMtx);
  sensors.emplace_back(sensor);
  if (sensor->conversionTime() > convTimeMax)
    convTimeMax = sensor->conversionTime();
}

void SensorReader::Exec()
{
  // thread is started if (!sensors.empty())
  Core::HWContext hwc; // create a standalone context we will live in (for now hwc not used in I2C sensors)
  Cosmos::MicroSecDelay usDelay;
  while (!isInShutdown()) {
    double waitTime;
    SensorList lsensors;
    {
      std::lock_guard<std::recursive_mutex> lock(readerMtx);
      waitTime = convTimeMax;
      lsensors = sensors;
    }
    usDelay = waitTime * 1e6;
    for (Sensor *sensor : lsensors)
      sensor->threadBlockRead(hwc);
    usDelay.wait();
  }
}

namespace LTXC {
  namespace Core {
    std::ostream &operator<<(std::ostream &stm, SensorType const &self) {
      switch (self) {
      case Temperature: stm << 'T'; break;
      case Humidity:    stm << 'H'; break;
      default:          stm << static_cast<int>(self); break;
      }
      return stm;
    }

    std::ostream &operator<<(std::ostream &stm, Sensor const &self) {
      return stm << "Sensor {id," << self.swId() << ", " << self.name() << ", types," << self.types() << ", convTime," << self.conversionTime() << '}';
    }

    std::ostream &operator<<(std::ostream &stm, SensorMgr const &self) {
      int len(self.sensors.size());
      stm << "SensorMgr{sensors[" << len << "]{";
      for (auto const &[key, value] : self.sensors)
        stm << "\n  [" << key << "]," << (*value);
      if (len) stm << "\n";
      len = self.sensorsByType.size();
      stm << "}, sensorsByType[" << len << "]{";
      int type(-1);
      for (auto const &value : self.sensorsByType) {
        ++type;
        if (value.empty())
          continue;
        stm << "\n  [" << static_cast<SensorType>(type) << "]";
        for (auto const &val : value)
          stm << "," << val->swId();
      }
      if (len) stm << "\n";
      stm << "}}";
      SensorReader &reader(SensorReader::getInstance());
      if (reader.isRunning())
        stm << "\n" << reader;
      return stm;
    }
  }
}
namespace {
  std::ostream &operator<<(std::ostream &stm, SensorReader const &self) {
    double lconvTimeMax;
    SensorReader::SensorList lsensors;
    {
      std::lock_guard<std::recursive_mutex> lock(const_cast<SensorReader &>(self).readerMtx);
      lconvTimeMax = self.convTimeMax;
      lsensors = self.sensors;
    }
    stm << "SensorReader {convTimeMax," << lconvTimeMax << ", sensors[" << lsensors.size() << "]";
    for (Sensor const *sensor : lsensors)
      stm << "," << sensor->swId();
    return stm << "}";
  }
}
