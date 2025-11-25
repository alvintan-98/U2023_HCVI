//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_lb_switches.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2018-05-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf_lb_main.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LB support classes
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBInt
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBInt
  {
    public:
  
      LBInt(int theInt = 0) : _int(theInt)
      {
      }
      
      LBInt(const char* name, int theInt) : _name(name), _int(theInt)
      {
      }
  
      LBInt(const LBInt& value) : _name(value.GetChars()), _int(value.Int())
      {
      }
      
      LBInt& operator = (const LBInt& value)
      {
        _name = value.GetChars();
        _int = value.Int();
        return *this;
      }
      
      operator int()
      {
        return _int;
      }
      
      static const char* Find(const std::vector<LBInt> &theList, int theInt);
      
      int Int() const
      {
        return _int;
      }
      
      const char* GetChars() const
      {
        return _name.c_str();
      }
  
    private:
    
      int _int;
      std::string _name;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBKeyedIntList
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBKeyedIntList
  {
    public:
  
      LBKeyedIntList(int key, const std::vector<int>& list)
      {
        _key = key;
        _list.insert(_list.end(),list.begin(),list.end());
      }
  
      static bool Find(const std::vector<LBKeyedIntList> &theList, int portA, int portB);
      
      int Key() const
      { 
        return _key; 
      }
      
      std::vector<int> List() const
      { 
        return _list; 
      }
      
    private:
  
      int _key;
      std::vector<int> _list;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBByte
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBByte
  {
    public:
  
      LBByte(void) : _readback(0), _prev(0x100), _value(0)
      {
      }
  
  //    LBByte(const char *name) : _name(name), _readback(0), _prev(0x100), _value(0)
  //    {
  //    }
  
      operator int(void)
      {
        return _value;
      }
  
      void SetBitValue(unsigned bit, bool setTheBit)
      {
        if (bit > 7)
          return;
        unsigned temp = (1 << bit);
        if (setTheBit)
          _value |= temp;
        else
        {
          temp ^= 0xff;
          _value &= temp;
        }
      }
  
      bool BitIsSet(unsigned bit)
      {
        if (bit > 7)
          return 0;
        return ((1 << bit) & _value) ? true : false;
      }
  
      unsigned GetReadback(void)
      {
        return _readback;
      }
  
      bool ReadbackBitIsSet(unsigned bit)
      {
        if (bit > 7)
          return false;
        return ((1 << bit) & _readback) ? true : false;
      }
  
      void SetReadback(unsigned value)
      {
        _readback = value & 0xff;
      }
  
      bool HasChanged(void)
      {
        return _value != _prev;
      }
  
      unsigned GetAndClearPrev(void)
      {
        _prev = _value;
        return _value;
      }
  
  //    const char* GetChars() const
  //    {
  //      return _name.c_str();
  //    }
  
    private:
    
      unsigned _readback;
      unsigned _prev;
      unsigned _value;
      //std::string _name;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBBit
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBBit
  {
    public:
  
      LBBit(void);
      LBBit(LBByte *byte, unsigned bit, bool invert = false);
  
      LBBit& operator = (bool setTheBit)
      {
        _byte->SetBitValue(_bit, setTheBit ? !_invert : _invert);
        return *this;
      }
  
      bool BitIsSet(void)
      {
        return (_invert ? !_byte->BitIsSet(_bit) : _byte->BitIsSet(_bit));
      }
  
      unsigned RawBitValue(void)
      {
        return _byte->BitIsSet(_bit) ? 1 : 0;
      }
  
      bool ReadbackBitIsSet(void)
      {
        return (_byte->ReadbackBitIsSet(_bit) ? !_invert : _invert);
      }
  
  
    private:
  
      LBByte* _byte;
      unsigned _bit;
      bool _invert;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitch
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitch
  {
    public:
  
      LBSwitch()
      {
        ConstructorGuts();
      }
  
      LBSwitch(const char* name) : _name(name)
      {
        ConstructorGuts();
      }
  
      void ClearTouchedFlag(void)
      {
        _touched = false;
      }
  
      bool WasTouched(void)
      {
        return _touched;
      }
  
      void WrittenToHardware(void)
      {
        _previousValue = _value;
        _everWritten = true;
      }
  
      virtual LBSwitch& operator= (unsigned value)
      {
        _touched = true;
        _value = value;
        return *this;
      }
  
      virtual void UpdateSwitchCounts(void)
      {
        if ((!_everWritten) || (_previousValue != _value))
          if (_value <= (unsigned)_numContacts)
            ++_contactCounts[_value];
      }
  
      int NumContacts()
      {
        return _numContacts;
      }
      
      void ContactCounts(int index, int num)
      {
        _contactCounts[index] = num;
      }
      
      int ContactCounts(int index)
      {
        return _contactCounts[index];
      }
  
      const char* GetChars()
      {
        return _name.c_str();
      }
      
    protected:
  
      unsigned _invertTheBits;
      unsigned _value;
      unsigned _previousValue;
      bool _touched;
      bool _everWritten;
      int _numContacts;
      int _contactCounts[10];
      std::string _name;
  
  
    private:
  
      void ConstructorGuts(void)
      {
        _invertTheBits = 0;
        _value = 0;
        _previousValue = 0x100;
        _touched = false;
        _everWritten = false;
        _numContacts = 0;
        for (int ix = 0; ix < 10; ++ix)
          _contactCounts[ix] = 0;
      }
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchList
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitchList : public std::vector<LBSwitch*>
  {
    public:
  
      LBSwitchList(void)
      {
      }
  
      LBSwitchList(const std::vector<LBSwitch*>& list)
      {
        this->insert(this->end(),list.begin(),list.end());
      }
  
      LBSwitchList& operator = (const std::vector<LBSwitch*>& list)
      {
        this->insert(this->end(),list.begin(),list.end());
        return *this;
      }
  
      void ClearAllUsedFlags(void)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          this->at(i)->ClearTouchedFlag();
      }
  
      void WrittenToHardware(void)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          this->at(i)->WrittenToHardware();
      }
  
      virtual void UpdateSwitchCounts(void)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          this->at(i)->UpdateSwitchCounts();
      }
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitch1to2
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitch1to2 : public LBSwitch
  {
    public:
  
      LBSwitch1to2(const char* name, LBByte* byte, unsigned bit, bool setBitForPosition2 = true) : LBSwitch(name), _bit(byte, bit, !setBitForPosition2)
      {
        _numContacts = 2;
        operator = (1);
      }
  
      LBSwitch& operator = (unsigned value1or2)
      {
        if (value1or2 && (value1or2 < 3))
        {
          _bit = (value1or2 == 2);
          LBSwitch::operator = (value1or2);
        }
        return *this;
      }
  
      unsigned GetReadback(void)
      {
        return _bit.ReadbackBitIsSet() ? 2 : 1;
      }
  
  
    private:
    
      LBBit _bit;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchAtoB
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitchAtoB : public LBSwitch1to2
  {
    public:
  
      LBSwitchAtoB(const char* name, LBByte* byte, unsigned bit, bool setBitForB = true) : LBSwitch1to2(name, byte, bit, setBitForB)
      {
        _numContacts = 2;
        operator = ('A');
      }
  
      LBSwitch& operator= (unsigned valueAorB)
      {
        if (valueAorB == 'a')
          valueAorB = 'A';
        if (valueAorB == 'b')
          valueAorB = 'B';
        if ((valueAorB == 'A') || (valueAorB == 'B'))
        {
          LBSwitch1to2::operator = (valueAorB + 1 - 'A');
          LBSwitch::operator= (valueAorB);
        }
        return *this;
      }
  
      unsigned GetReadback(void)
      {
        return (LBSwitch1to2::GetReadback() == 1) ? 'A' : 'B';
      }

      void UpdateSwitchCounts(void)
      {
        if ((!_everWritten) || (_previousValue != _value))
        {
          unsigned value1or2 = _value + 1 - 'A';
          if (value1or2 <= (unsigned)_numContacts)
            ++_contactCounts[value1or2];
        }   
      }
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitch1to6
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitch1to6 : public LBSwitch
  {
    public:
  
      LBSwitch1to6(const char* name, LBByte *byte1, unsigned bit1, LBByte *byte2, unsigned bit2, LBByte *byte3, unsigned bit3, LBByte *byte4, unsigned bit4, LBByte *byte5, 
                     unsigned bit5, LBByte *byte6, unsigned bit6, bool invertBits = false) : LBSwitch(name)
      {
        _numContacts = 6;
        _bits[0] = LBBit(byte1, bit1, invertBits);
        _bits[1] = LBBit(byte2, bit2, invertBits);
        _bits[2] = LBBit(byte3, bit3, invertBits);
        _bits[3] = LBBit(byte4, bit4, invertBits);
        _bits[4] = LBBit(byte5, bit5, invertBits);
        _bits[5] = LBBit(byte6, bit6, invertBits);
        operator = (1);
      }
  
      LBSwitch& operator = (unsigned value)
      {
        if (value && (value < 7))
        {
          unsigned ix;
          unsigned mask = 1 << (value - 1);
          unsigned test = 1;
          for (ix = 0; ix < 6; ++ix)
          {
            _bits[ix] = (mask & test);
            test <<= 1;
          }
          LBSwitch::operator= (value);
        }
        return *this;
      }
  
      unsigned GetReadback()
      {
        unsigned ix;
        unsigned value = 1;
        for (ix = 0; ix < 7; ++ix)
        {
          if (_bits[ix].ReadbackBitIsSet())
            return value;
          value += 1;
        }
        return 0;
      }
  
  
    private:
  
      LBBit _bits[6];
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchNoise
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitchNoise : public LBSwitch
  {
    public:
  
      LBSwitchNoise(const char* name, LBByte* byte, unsigned bit, bool setBitForOn = true) : LBSwitch(name), _bit(byte, bit, !setBitForOn)
      {
        _numContacts = 2;
        operator = (false);
      }
  
      LBSwitch& operator= (bool powerOn)
      {
        _bit = powerOn;
        LBSwitch::operator = (powerOn ? 1 : 0);
        return *this;
      }
  
      bool GetReadback(void)
      {
        return _bit.ReadbackBitIsSet();
      }
  
  
    private:
  
      LBBit _bit;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchSetting
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitchSetting : public std::pair<LBSwitch*,unsigned>
  {
    public:
  
      LBSwitchSetting(void)
      {
        this->first = NULL;
        this->second = 0;
      }
  
      LBSwitchSetting(LBSwitch *theSwitch, unsigned setting)
      {
        this->first = theSwitch;
        this->second = setting;
      }
  
      void Connect(void)
      {
        *(this->first) = this->second;
      }
  
      LBSwitch* Switch()
      {
        return this->first;
      }
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchSettingList
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class LBSwitchSettingList : public std::vector<LBSwitchSetting>
  {
    public:
  
      LBSwitchSettingList(void) : std::vector<LBSwitchSetting>()
      {
      }
  
      LBSwitchSettingList (const LBSwitchSetting& value)
      {
        this->push_back(value);
      }
  
      LBSwitchSettingList(const std::vector<LBSwitchSetting>& list)
      {
        this->insert(this->end(),list.begin(),list.end());
      }
  
      void Connect(void)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          this->at(i).Connect();
      }
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LBSwitchesToSwitches
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  struct LBSwitchToSwitch
  {
    LBSwitch* switch1;
    LBSwitchSettingList setting;
    LBSwitch* switch2;
  };
  
  class LBSwitchesToSwitches : public std::vector<LBSwitchToSwitch>
  {
    public:
    
      LBSwitchesToSwitches() : std::vector<LBSwitchToSwitch> {}
      {
      }
      
      LBSwitchesToSwitches(const std::vector<LBSwitchToSwitch>& list)
      {
        this->insert(this->end(),list.begin(),list.end());
      }
      
      bool CanConnect(LBSwitch* switch1, LBSwitch* switch2)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          if ((this->at(i).switch1 == switch1) && (this->at(i).switch2 == switch2))
            return true;
        return false;
      }
  
      bool Connect(LBSwitch* switch1, LBSwitch* switch2)
      {
        for(unsigned i = 0 ; i < this->size() ; i++)
          if ((this->at(i).switch1 == switch1) && (this->at(i).switch2 == switch2))
          {
            this->at(i).setting.Connect();
            return true;
          }
        return false;
      }
  };
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LB_SWITCHES class
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32AutoCal_Switches : public LB_SWITCHES
  {	
  
    enum terminations
    {
      rf32CalFixtureOpen,
      rf32CalFixtureShort,
      rf32CalFixture50ohms,
      rf32CalFixture75ohms,
      rf32CalFixturePowerSensor,
      rf32CalFixtureExternalSource,
      rf32CalFixtureNoiseSource
    };

      void _forceCompileErrorIfNotDefined() {}
    public:
      
      RF32AutoCal_Switches() { s20ToS10via10db = s10ToS20via10db; s20ToS10viaThru = s10ToS20viaThru; } // ???
      ~RF32AutoCal_Switches() {}
      void Connect(UTL::RF_AUTOCAL_CONNECT_MODE mode, int portA, int portB = 0);
      void LoadContactCounts();
      void StoreContactCounts();
      void EndConnections();
      void Init(LB_DIO& dio, LB_INFO& info);
      bool IsValid(int portA, int portB);
      void SetNoisePower(bool noisePowerOn);
      void StartConnections();
      std::vector<int> Transitions();
      void PrepareToZeroMeters();
      
      RF32AutoCal_Switches(const RF32AutoCal_Switches&) = delete;
      RF32AutoCal_Switches &operator=(const RF32AutoCal_Switches&) = delete;

    protected:
        LBSwitchSetting portSwitches[33];
    
    private:
    
      void ConnectToTermination(unsigned port1, terminations term);
      void ConnectTwoPorts(unsigned port1, unsigned port2, bool use10db);

      LB_DIO* _dio;
      LB_INFO* _info;
      
      
      
      LBSwitchSettingList s78To10db;
      LBSwitchSettingList s78ToThru;
      LBSwitchSettingList s78To50ohms;
      LBSwitchSettingList s78To75ohms;
      LBSwitchSettingList s78ToOpen;
      LBSwitchSettingList s78ToShort;
      LBSwitchSettingList s10ToPowerSensor;
      LBSwitchSettingList s10ToNoiseSource;
      LBSwitchSettingList s10ToExternalSource;
      LBSwitchSettingList s10ToS20via10db;
      LBSwitchSettingList s20ToS10via10db;
      LBSwitchSettingList s10ToS20viaThru;
      LBSwitchSettingList s20ToS10viaThru;
      LBSwitchSettingList s1718To10db;
      LBSwitchSettingList s1718ToThru;
      LBSwitchSettingList s1718To50ohms;
      LBSwitchSettingList s1718To75ohms;
      LBSwitchSettingList s1718ToOpen;
      LBSwitchSettingList s1718ToShort;
      LBSwitchSettingList s20ToPowerSensor;
      LBSwitchSettingList s20ToNoiseSource;
      LBSwitchSettingList s20ToExternalSource;
      LBSwitchSettingList ExternalSourceToPowerSensor1;
      LBSwitchSettingList ExternalSourceToPowerSensor2;

      std::vector<LBKeyedIntList> _illegal_pairs;
      LBSwitchList _all_sws;
      LBSwitchesToSwitches _sws_to_sws;
    };

  // [1979-2030-21] PORTEXP Autocal, used to calibrate PORTEXP pins RF33-64. Functionally very similar to RF32 version, 
  // and same set of RF pin pairs are supported (simply adding + 32 to RF32 numbers- ex. RF1,RF3 and RF33,RF35)
  // Ports are configured differently in the DUT, however (RF1 position(J1) is NOT RF33 position),
  // so need custom mapping of portSwitches list, which determines which switch/switch position connects a given RF port
  class PORTEXPAutoCal_Switches : public RF32AutoCal_Switches
  {
  LBSwitchSettingList s9AndS19Terminate; //to terminate S9 and S19 when zero'ing power meters
  public:
      void Init(LB_DIO&, LB_INFO&);
      bool IsValid(int portA, int portB);
      void PrepareToZeroMeters();
  };

};
