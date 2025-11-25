#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/*! @file
 *
 *  BaseClasses for Sensor / SensorMgr interface.
 *
*/
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/bitmask/BitMask.h"
#include <memory>
#include <string>
#include <map>
#include <mutex>
#include <vector>

namespace LTXC {
  namespace Core {
    class HWContext;
    class InstrumentBusSM;

    enum SensorType : int { // index to BitMask types
      Temperature = 0,
      Humidity    = 1,
    };

//! Base class representing a sensor device that may provide 1 or many readings.
/** It implements common behaviors of a sensor such as init, readback.
 *  There is no knowlegde of the bus the sensor is using.
 */
class Sensor
{
  friend std::ostream &operator<<(std::ostream &stm, Sensor const &self);

public:
  //! ctor with unique swId, name; maximum conversion Time for a reading of all values; bitfield types defaulted to Temperature
  Sensor(unsigned swId, std::string const &name, double conversionTime, bool isThreaded = false, Cosmos::BitMask const &types = Cosmos::BitMask("0"));
  virtual ~Sensor();

  virtual bool isAvailable(HWContext &hwc) const = 0; //!< true if available, false otherwise (no responce)
  virtual void init(HWContext &hwc) = 0; //!< one time initialization of the sensor
  double read(HWContext &hwc, int type = SensorType::Temperature); //!< read sensor value for a type
  void blockRead(HWContext &hwc, Cosmos::ArrayOfDouble &values); //!< read sensor value of all types

  unsigned constexpr swId() const { return _swId; } //!< returns the unique id
  std::string const &name() const { return _name; } //!<  returns the name
  double constexpr conversionTime() const { return _conversionTime; } //!< returns the maximum conversion Time
  bool constexpr isThreaded() const { return _isThreaded; } //!< returns true if Sensor is to be read in background thread
  Cosmos::BitMask const &types() const { return _types; } //!< returns the bitfield types

  void threadBlockRead(HWContext &hwc); //!< thread read sensor value of all types

protected:
  virtual double readHw(HWContext &hwc, int type = SensorType::Temperature) = 0; //!< read sensor value for a type

private:
  unsigned const _swId;
  std::string const _name;
  double const _conversionTime;
  Cosmos::BitMask const _types;

  // variables for threadable sensor (read sensor on background thread, not advised for sensor using RegisterBus as it slows down CPI regbus)
  bool const _isThreaded;
  std::recursive_mutex valueMtx;
  Cosmos::ArrayOfDouble valuesByType;

  // disallow copies of any kind (sensor are unique by swId).
  Sensor(Sensor const &) = delete;
  Sensor &operator=(Sensor const &) = delete;
};
using SensorUptr = std::unique_ptr<Sensor>;


//! Base class for the sensors manager.
/** It stores a list of registered Sensors and delegates readback of sensor's value(s) to the Sensor.
*/
class SensorMgr
{
  friend std::ostream &operator<<(std::ostream &stm, SensorMgr const &self);

public:
  SensorMgr();
  virtual ~SensorMgr();

  //! one time registration of all sensors in registerSensors(): derived class fills sensors with emplace()
  virtual void registerSensors(HWContext &hwc, Core::InstrumentBusSM const &bus) = 0;
  //! one time finalize after all sensors are registered in registerSensors(): fills sensorsByType and starts reader thread as needed
  void finalize();

  // read access (gives opportunity for SensorMgr to change Sensor read behavior)
  virtual double read(unsigned swId, HWContext &hwc, int type = SensorType::Temperature) const; //!< read sensor value for an index
  virtual void blockRead(HWContext &hwc, Cosmos::ArrayOfDouble &values, int type = SensorType::Temperature) const; //!< read all sensor values of a type
  virtual double readAverage(HWContext &hwc, int type = SensorType::Temperature) const; //!< read average value of all sensors of a type

  Cosmos::BitMask const &types() const { return _types; } //!< returns the bitfield types
  void swIds(Cosmos::ArrayOfInt &swIds, int type = SensorType::Temperature) const; //!< returns all sensor swIds
  void names(Cosmos::ArrayOfString &names, int type = SensorType::Temperature) const; //!< returns all sensor names
  void ids(Cosmos::ArrayOfInt &swIds, Cosmos::ArrayOfString &names, int type = SensorType::Temperature) const; //!< returns all sensor swIds and names
  bool isSensorAvailable(unsigned swId) const; //!< true if sensor is available for the swId, false otherwise (no sensor)

protected:
  bool isRegistered; //!< registerSensors() checks, finalize() sets to true to prevent caller configFinalize() (executed many times) to reregister

  //! one time finalize after all sensors are registered in registerSensors(): fills sensors
  void emplace(Core::SensorUptr &sensor);

private:
  using SensorMap = std::map<unsigned, SensorUptr>; // [swId]=SensorUptr storage
  SensorMap sensors;
  using SensorList = std::vector<Sensor *>; // reference to sensors in SensorMap
  std::vector<SensorList> sensorsByType; // [typeIndex]=list of Sensors
  Cosmos::BitMask _types;

  // disallow copies of any kind.
  SensorMgr(SensorMgr const &) = delete;
  SensorMgr &operator=(SensorMgr const &) = delete;
};
using SensorMgrUptr = std::unique_ptr<SensorMgr>;

class NullSensorMgr : public SensorMgr
  {
  public:
    NullSensorMgr() : SensorMgr() {}
    ~NullSensorMgr() {}
    void registerSensors(HWContext &, InstrumentBusSM const &) {}

  private: // disallow copies of any kind.
    NullSensorMgr(NullSensorMgr const &) = delete;
    NullSensorMgr &operator=(NullSensorMgr const &) = delete;
  };

  }
}
