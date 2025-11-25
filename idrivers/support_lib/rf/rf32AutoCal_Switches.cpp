//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_lb_switches.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2018-05-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf32AutoCal_Switches.h"
#include "include/dev/UTLDelayManager.h"
#include <sstream>
#include <map>

using namespace RFS;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// local private NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  LBByte bytes[16];
  LBByte dummyByte;
  LBSwitch1to2 s1   ("S1", &bytes[0], 0);
  LBSwitch1to6 s2   ("S2", &bytes[0], 1, &bytes[0], 2, &bytes[0], 3, &bytes[0], 4, &bytes[0], 5, &bytes[0], 6);
  LBSwitch1to6 s3   ("S3",&bytes[0], 7,&bytes[1], 0, &bytes[1], 1, &bytes[1], 2, &bytes[1], 3, &bytes[1], 4);
  LBSwitch1to2 s4   ("S4", &bytes[1], 5);
  LBSwitchAtoB s5   ("S5", &bytes[1], 6);
  LBSwitchAtoB s6   ("S6", &bytes[1], 7);
  LBSwitch1to6 s78  ("S7and8", &bytes[2], 0, &bytes[2], 1, &bytes[2], 2, &bytes[2], 3, &bytes[3], 0, &bytes[3], 1);
  LBSwitch1to6 s9   ("S9", &bytes[3], 2,  &bytes[3], 3, &dummyByte, 0,  &bytes[4], 0,  &bytes[4], 1, &dummyByte, 0);
  LBSwitch1to6 s10  ("S10", &bytes[4], 2, &bytes[4], 3, &dummyByte, 0, &bytes[4], 4, &bytes[4], 5, &dummyByte, 0);
  LBSwitch1to2 s11  ("S11",&bytes[4], 6);
  LBSwitch1to6 s12  ("S12",&bytes[4], 7,&bytes[5], 0,&bytes[5], 1,&bytes[5], 2,&bytes[5], 3,&bytes[5], 4);
  LBSwitch1to6 s13  ("S13",&bytes[5], 5,&bytes[5], 6,&bytes[5], 7,&bytes[6], 0,&bytes[6], 1,&bytes[6], 2);
  LBSwitch1to2 s14  ("S14",&bytes[6], 3);
  LBSwitchAtoB s15  ("S15",&bytes[7], 0);
  LBSwitchAtoB s16  ("S16",&bytes[7], 1);
  LBSwitch1to6 s1718("S17and18",&bytes[7], 2,&bytes[7], 3,&bytes[9], 4,&bytes[9], 5,&bytes[9], 2,&bytes[9], 3);
  LBSwitch1to6 s19  ("S19",&bytes[8], 0,&bytes[8], 1,&dummyByte, 0,&bytes[9], 6,&bytes[9], 7,&dummyByte, 0);
  LBSwitch1to6 s20  ("S20",&bytes[11], 0,&bytes[11], 1,&dummyByte, 0,&bytes[10], 2,&bytes[10], 3,&dummyByte, 0);
  LBSwitch1to2 s21  ("S21",&bytes[9], 0);
  LBSwitch1to2 s22  ("S22",&bytes[9], 1);
  LBSwitchNoise n1  ("N1",&bytes[11], 2);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LBBit methods needing access to private dummyByte default parameter.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
LBBit::LBBit(void) :
    _byte(&dummyByte), _bit(0), _invert(false) // Assure _byte is always valid.
{
}
  
LBBit::LBBit(LBByte *byte, unsigned bit, bool invert) :
    _byte(byte), _bit(bit), _invert(invert)
{
    if ((!_byte) || (_bit > 7)) {
        _byte = &dummyByte; // Assure _byte is always valid.
        _bit = 0;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// static Helper object methods 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const char* LBInt::Find(const std::vector<LBInt> &theList, int theInt)
{
    for(auto itr(theList.begin()), etr(theList.end()); itr != etr; ++itr)
        if (itr->_int == theInt)
            return itr->GetChars();
    return "UNKNOWN";
}

bool LBKeyedIntList::Find(const std::vector<LBKeyedIntList> &theList, int portA, int portB)
{
    for(auto oItr(theList.begin()), oEtr(theList.end()); oItr != oEtr; ++oItr) { // Outer loop
        if (oItr->Key() == portA) {
            for (auto iItr(oItr->_list.begin()), iEtr(oItr->_list.end()); iItr != iEtr; ++iItr)
                if ((*iItr) == portB) return true;
        }
        else if (oItr->Key() == portB) {
            for (auto iItr(oItr->_list.begin()), iEtr(oItr->_list.end()); iItr != iEtr; ++iItr)
                if ((*iItr) == portA) return true;
        }
    }
    if (getenv("RF32_DEBUG_AUTOCAL_DIO"))
        printf(" \n \n  LBKeyedIntList::Find portA = %d  portB =  %d   \n  \n  ", portA, portB  );
    return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::Connect
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::Connect(UTL::RF_AUTOCAL_CONNECT_MODE mode, int portA, int portB)
{
  if (mode == UTL::RF_AUTOCAL_OPEN)
    ConnectToTermination(portA, rf32CalFixtureOpen);
  else if (mode == UTL::RF_AUTOCAL_SHORT)
    ConnectToTermination(portA, rf32CalFixtureShort);
  else if (mode == UTL::RF_AUTOCAL_50OHM)
    ConnectToTermination(portA, rf32CalFixture50ohms);
  else if (mode == UTL::RF_AUTOCAL_75OHM)
    ConnectToTermination(portA, rf32CalFixture75ohms);
  else if (mode == UTL::RF_AUTOCAL_THRU)
    ConnectTwoPorts(portA, portB, false);
  else if (mode == UTL::RF_AUTOCAL_THRU_10DB)
    ConnectTwoPorts(portA, portB, true);
  else if (mode == UTL::RF_AUTOCAL_POWER_SENSOR)
    ConnectToTermination(portA, rf32CalFixturePowerSensor);
  else if (mode == UTL::RF_AUTOCAL_NOISE_SOURCE)
    ConnectToTermination(portA, rf32CalFixtureNoiseSource);
  else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE)
    ConnectToTermination(portA, rf32CalFixtureExternalSource);
  else if (mode == UTL::RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR)
  {
    unsigned ix;
    for (ix = 0; ix < 8; ++ix)
    {
      if ((portA == ((ix * 4) + 1)) || (portA == ((ix * 4) + 2)))
      {
        ExternalSourceToPowerSensor1.Connect();
        break;
      }
      else if ((portA == ((ix * 4) + 3)) || (portA == ((ix * 4) + 4)))
      {
        ExternalSourceToPowerSensor2.Connect();
        break;
      }
    }
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::LoadContactCounts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::LoadContactCounts()
{
  // for all switches minus the 'n1'
  for (int s = 0 ; s < _all_sws.size()-1 ; s++)
  {
    std::string sw(_all_sws[s]->GetChars());
    for (int c = 1; c <= _all_sws[s]->NumContacts(); ++c)
    {
      std::stringstream ss;
      ss << sw << "_" << c;
      std::string sn = _info->Get(ss.str().c_str());
      int n = atoi(sn.c_str());
      _all_sws[s]->ContactCounts(c, n);
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::StoreContactCounts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::StoreContactCounts()
{
  // for all switches minus the 'n1'
  if (!_all_sws.size()) return;
  for (int s = 0 ; s < _all_sws.size()-1 ; s++)
  {
    std::string sw(_all_sws[s]->GetChars());
    for (int c = 1; c <= _all_sws[s]->NumContacts(); ++c)
    {
      std::stringstream ss;
      ss << sw << "_" << c;
      std::string valstr(std::to_string(_all_sws[s]->ContactCounts(c)));
      _info->Set(ss.str(), valstr);
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::EndConnections()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::EndConnections(void)
{
	if (!s9.WasTouched())
		s9 = 5;
	if (!s19.WasTouched())
		s19 = 5;
	//TerminateS9andS19();
	_all_sws.UpdateSwitchCounts();
	//_dio->WriteAll();
	bool changed = false;
	for (int i = 0; i < 16; ++i)
		if (bytes[i].HasChanged())
		{
			changed = true;
			_dio->Write(i, bytes[i].GetAndClearPrev());
		}
	if (changed)
		UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(100e-3);
	_all_sws.WrittenToHardware();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::Init
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::Init(LB_DIO& dio, LB_INFO& info)
{
  _dio = &dio;
  _info = &info;

	// set a default position for every switch until it is set by the user
	s1 = 1; // port 1
	s2 = 1; // port 17
	s3 = 1; // port 2
	s4 = 1; // port 22
	s5 = 'A';
	s6 = 'A';
	s78 = 3; // 50 ohm load
	s9 = 1; // to power sensor
	s10 = 1; // to power sensor
	s11 = 1; // port 3
	s12 = 1; // port 19
	s13 = 1; // port 4
	s14 = 1; // port 24
	s15 = 'A';
	s16 = 'A';
	s1718 = 3; // 50 ohm load
	s19 = 1; // to power sensor
	s20 = 1; // to power sensor
	s21 = 1; // noise to left side
	s22 = 1; // external source to left side
	n1 = false; // noise source off

  // list of all switches
  _all_sws = {&s1,&s2,&s3,&s4,&s5,&s6,&s78,&s9,&s10,&s11,&s12,&s13,&s14,&s15,&s16,&s1718,&s19,&s20,&s21,&s22,&n1};
  
	// switches that connect port switches to s78 and s10 on the left, and s1718 and s20 on the right
	_sws_to_sws = {{ {  &s1, {{{ &s5,'b'}         }},   &s78 },
                   {  &s1, {{{ &s5,'b'}         }},   &s78 }, 
                   {  &s2, {{{ &s5,'a'}         }},   &s78 },
                   {  &s3, {{{ &s6,'a'}         }},   &s78 },
                   {  &s4, {{{ &s6,'b'}         }},   &s78 },
                   {  &s1, {{{ &s5,'a'},{ &s9,1}}},   &s10 },
                   {  &s2, {{{ &s5,'b'},{ &s9,1}}},   &s10 },
                   {  &s3, {{{ &s6,'b'},{ &s9,2}}},   &s10 },
                   {  &s4, {{{ &s6,'a'},{ &s9,2}}},   &s10 },
                   { &s11, {{{&s15,'b'}         }}, &s1718 },
                   { &s12, {{{&s15,'a'}         }}, &s1718 },
                   { &s13, {{{&s16,'a'}         }}, &s1718 },
                   { &s14, {{{&s16,'b'}         }}, &s1718 },
                   { &s11, {{{&s15,'a'},{&s19,1}}},   &s20 },
                   { &s12, {{{&s15,'b'},{&s19,1}}},   &s20 },
                   { &s13, {{{&s16,'b'},{&s19,2}}},   &s20 },
                   { &s14, {{{&s16,'a'},{&s19,2}}},   &s20 } }};

	// switch settings
	s78To10db = {{&s78,1}};
	s78ToThru = {{&s78,2}};
	s78To50ohms = {{&s78,3}};
	s78To75ohms = {{&s78,4}};
	s78ToOpen = {{&s78,5}};
	s78ToShort = {{&s78,6}};
	s10ToPowerSensor = {{&s10,1}};
	s10ToNoiseSource = {{{&s10,5},{&s21,1}}};
	s10ToExternalSource = {{{&s10,2},{&s20,2},{&s19,4},{&s22,2}}};
	s10ToS20via10db = {{{&s10,4},{&s20,4}}};
	s10ToS20viaThru = {{{&s10,2},{&s20,2}}};
	s1718To10db = {{&s1718,1}};
	s1718ToThru = {{&s1718,2}};
	s1718To50ohms = {{&s1718,3}};
	s1718To75ohms = {{&s1718,4}};
	s1718ToOpen = {{&s1718,5}};
	s1718ToShort = {{&s1718,6}};
	s20ToPowerSensor = {{&s20,1}};
	s20ToNoiseSource = {{{&s20,5},{&s21,2}}};
	s20ToExternalSource = {{{&s20,2},{&s10,2},{&s9,4},{&s22,1}}};
	ExternalSourceToPowerSensor1 = {{{&s22, 1},{&s9,4},{&s10,1}}};
	ExternalSourceToPowerSensor2 = {{{&s22, 2},{&s19,4},{&s20,1}}};

  _illegal_pairs = { LBKeyedIntList( 1,{ 9, 5,13,17,21,25,29}),
                     LBKeyedIntList( 3,{ 7,11,15,19,23,27,31}),
                     LBKeyedIntList( 9,{ 1, 5,13,17,21,25,29}),
                     LBKeyedIntList(11,{ 3, 7,15,19,23,27,31}),
                     LBKeyedIntList(22,{ 2, 6,10,14,18,26,30}),
                     LBKeyedIntList(24,{ 4, 8,11,16,20,28,32}),
                     LBKeyedIntList(30,{ 2, 6,10,14,18,22,26}),
                     LBKeyedIntList(32,{ 4, 8,11,16,20,24,28}) };

  portSwitches[0]  = LBSwitchSetting(   0, 0); // 0 NOT VALID
  portSwitches[1]  = LBSwitchSetting( &s1, 1); // 1
  portSwitches[2]  = LBSwitchSetting( &s3, 1); // 2
  portSwitches[3]  = LBSwitchSetting(&s11, 1); // 3
  portSwitches[4]  = LBSwitchSetting(&s13, 1); // 4
  portSwitches[5]  = LBSwitchSetting( &s2, 3); // 5
  portSwitches[6]  = LBSwitchSetting( &s3, 5); // 6
  portSwitches[7]  = LBSwitchSetting(&s12, 3); // 7
  portSwitches[8]  = LBSwitchSetting(&s13, 5); // 8
  portSwitches[9]  = LBSwitchSetting( &s1, 2); // 9
  portSwitches[10] = LBSwitchSetting( &s3, 2); // 10
  portSwitches[11] = LBSwitchSetting(&s11, 2); // 11
  portSwitches[12] = LBSwitchSetting(&s13, 2); // 12
  portSwitches[13] = LBSwitchSetting( &s2, 4); // 13
  portSwitches[14] = LBSwitchSetting( &s3, 6); // 14
  portSwitches[15] = LBSwitchSetting(&s12, 4); // 15
  portSwitches[16] = LBSwitchSetting(&s13, 6); // 16
  portSwitches[17] = LBSwitchSetting( &s2, 1); // 17
  portSwitches[18] = LBSwitchSetting( &s3, 3); // 18
  portSwitches[19] = LBSwitchSetting(&s12, 1); // 19
  portSwitches[20] = LBSwitchSetting(&s13, 3); // 20
  portSwitches[21] = LBSwitchSetting( &s2, 5); // 21
  portSwitches[22] = LBSwitchSetting( &s4, 1); // 22
  portSwitches[23] = LBSwitchSetting(&s12, 5); // 23
  portSwitches[24] = LBSwitchSetting(&s14, 1); // 24
  portSwitches[25] = LBSwitchSetting( &s2, 2); // 25
  portSwitches[26] = LBSwitchSetting( &s3, 4); // 26
  portSwitches[27] = LBSwitchSetting(&s12, 2); // 27
  portSwitches[28] = LBSwitchSetting(&s13, 4); // 28
  portSwitches[29] = LBSwitchSetting( &s2, 6); // 29
  portSwitches[30] = LBSwitchSetting( &s4, 2); // 30
  portSwitches[31] = LBSwitchSetting(&s12, 6); // 31
  portSwitches[32] = LBSwitchSetting(&s14, 2); // 32
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::IsValid
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32AutoCal_Switches::IsValid(int port1, int port2)
{
	return !LBKeyedIntList::Find(_illegal_pairs, port1, port2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::SetNoisePower
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::SetNoisePower(bool noisePowerOn)
{
	_all_sws.ClearAllUsedFlags();
	n1 = noisePowerOn;
	_all_sws.UpdateSwitchCounts();
	//_dio->WriteAll();
	bool changed = false;
	for (int i = 0; i < 16; ++i)
		if (bytes[i].HasChanged())
		{
			changed = true;
			_dio->Write(i, bytes[i].GetAndClearPrev());
		}
	if (changed)
		UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(100e-3);
	_all_sws.WrittenToHardware();
	UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(20e-3);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::StartConnections
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::StartConnections(void)
{
	_all_sws.ClearAllUsedFlags();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::Transitions()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::vector<int> RF32AutoCal_Switches::Transitions()
{
  /*FIX*/ return {};
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches private methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::ConnectToTermination
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::ConnectToTermination(unsigned port, RF32AutoCal_Switches::terminations term)
{
    int portIdx = (port > 32? port - 32 : port);

	if (port >= 1 && port <= 64)
	{
    portSwitches[portIdx].Connect();
    if ((term == rf32CalFixtureOpen) || (term == rf32CalFixtureShort) || (term == rf32CalFixture50ohms) || (term == rf32CalFixture75ohms))
      if (_sws_to_sws.CanConnect(portSwitches[portIdx].Switch(), &s78))
      {
        _sws_to_sws.Connect(portSwitches[portIdx].Switch(), &s78);
        if (term == rf32CalFixtureOpen) 
          s78ToOpen.Connect();
        else if (term == rf32CalFixtureShort)
          s78ToShort.Connect();
        else if (term == rf32CalFixture50ohms)
          s78To50ohms.Connect();
        else if (term == rf32CalFixture75ohms)
          s78To75ohms.Connect();
        else
          std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port/termination (" << port << "/" << (int)term << ")" << std::endl;
      }
      else if (_sws_to_sws.CanConnect(portSwitches[portIdx].Switch(), &s1718))
      {
        _sws_to_sws.Connect(portSwitches[portIdx].Switch(), &s1718);
        if (term == rf32CalFixtureOpen) 
          s1718ToOpen.Connect();
        else if (term == rf32CalFixtureShort)
          s1718ToShort.Connect();
        else if (term == rf32CalFixture50ohms)
          s1718To50ohms.Connect();
        else if (term == rf32CalFixture75ohms)
          s1718To75ohms.Connect();
        else
          std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port/termination (" << port << "/" << (int)term << ")" << std::endl;
      }
      else
        std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port (" << port << ")" << std::endl;
    else
      if (_sws_to_sws.CanConnect(portSwitches[portIdx].Switch(), &s10))
      {
        _sws_to_sws.Connect(portSwitches[portIdx].Switch(), &s10);
        if (term == rf32CalFixturePowerSensor) 
          s10ToPowerSensor.Connect();
        else if (term == rf32CalFixtureExternalSource)
          s10ToExternalSource.Connect();
        else if (term == rf32CalFixtureNoiseSource)
          s10ToNoiseSource.Connect();
        else
          std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port/termination (" << port << "/" << (int)term << ")" << std::endl;
      }
      else if (_sws_to_sws.CanConnect(portSwitches[portIdx].Switch(), &s20))
      {
        _sws_to_sws.Connect(portSwitches[portIdx].Switch(), &s20);
        if (term == rf32CalFixturePowerSensor) 
          s20ToPowerSensor.Connect();
        else if (term == rf32CalFixtureExternalSource)
          s20ToExternalSource.Connect();
        else if (term == rf32CalFixtureNoiseSource)
          s20ToNoiseSource.Connect();
        else
          std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port/termination (" << port << "/" << (int)term << ")" << std::endl;
      }
      else
        std::cout << "RF Calibration Fixture: ERROR: Invalid connection for port (" << port << ")" << std::endl;
  }
  else
    std::cout << "RF Calibration Fixture: ERROR: Invalid connection port (" << port << ")" << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::ConnectTwoPorts
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::ConnectTwoPorts(unsigned port1, unsigned port2, bool use10db)
{ 
    int portIdx1 = (port1 > 32? port1 - 32 : port1);
    int portIdx2 = (port2 > 32? port2 - 32 : port2);

	if (port1 >= 1 && port1 <=64 && port2 >= 1 && port2 <= 64)
	{
    portSwitches[portIdx1].Connect();
    portSwitches[portIdx2].Connect();
    if (_sws_to_sws.CanConnect(portSwitches[portIdx1].Switch(), &s78))
    {
      if (_sws_to_sws.CanConnect(portSwitches[portIdx2].Switch(), &s78))
      {
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s78);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s78);
        if (use10db)
          s78To10db.Connect();
        else
          s78ToThru.Connect();
      }
      else
      {
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s10);
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s20);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s10);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s20);
        if (use10db)
          s10ToS20via10db.Connect();
        else
          s10ToS20viaThru.Connect();
      }
    }
    else if (_sws_to_sws.CanConnect(portSwitches[portIdx1].Switch(), &s1718))
    {
      if (_sws_to_sws.CanConnect(portSwitches[portIdx2].Switch(), &s1718))
      {
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s1718);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s1718);
        if (use10db)
          s1718To10db.Connect();
        else
          s1718ToThru.Connect();
      }
      else
      {
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s10);
        _sws_to_sws.Connect(portSwitches[portIdx1].Switch(), &s20);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s10);
        _sws_to_sws.Connect(portSwitches[portIdx2].Switch(), &s20);
        if (use10db)
          s10ToS20via10db.Connect();
        else
          s10ToS20viaThru.Connect();
      }
    }
    else
      std::cout << "RF Calibration Fixture: ERROR: Invalid connection for ports " << port1 << "/" << port2 << "." << std::endl;
  }
  else
    std::cout << "RF Calibration Fixture: ERROR: Invalid connection ports " << port1 << "/" << port2 << "." << std::endl;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32AutoCal_Switches::PrepareToZeroMeters()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32AutoCal_Switches::PrepareToZeroMeters()
{
    //legacy: connect J1 to J3 when zeroing meters
    Connect(UTL::RF_AUTOCAL_THRU, 1,3);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PORTEXPAutoCal_Switches::Init
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PORTEXPAutoCal_Switches::Init(LB_DIO& dio, LB_INFO& info)
{
    // call parent Init for all the basic switch states / allowed connections, then override portSwitches 
    // with PORTEXP mapping
    RF32AutoCal_Switches::Init(dio, info);

    //used when zero'ing power meters
	s9AndS19Terminate = {{{&s9,5},{&s19,5}}};

    //ports 33 to 64 (index = port - 32)
    portSwitches[0]  = LBSwitchSetting(   0, 0); // 0 NOT VALID
    portSwitches[1]  = LBSwitchSetting( &s2, 1); // 33
    portSwitches[2]  = LBSwitchSetting( &s4, 2); // 34
    portSwitches[3]  = LBSwitchSetting(&s11, 1); // 35
    portSwitches[4]  = LBSwitchSetting(&s13, 4); // 36
    portSwitches[5]  = LBSwitchSetting( &s2, 3); // 37
    portSwitches[6]  = LBSwitchSetting( &s3, 4); // 38
    portSwitches[7]  = LBSwitchSetting(&s12, 1); // 39
    portSwitches[8]  = LBSwitchSetting(&s13, 6); // 40
    portSwitches[9]  = LBSwitchSetting( &s2, 6); // 41
    portSwitches[10] = LBSwitchSetting( &s4, 1); // 42
    portSwitches[11] = LBSwitchSetting(&s11, 2); // 43
    portSwitches[12] = LBSwitchSetting(&s13, 3); // 44
    portSwitches[13] = LBSwitchSetting( &s2, 2); // 45
    portSwitches[14] = LBSwitchSetting( &s3, 5); // 46
    portSwitches[15] = LBSwitchSetting(&s12, 2); // 47
    portSwitches[16] = LBSwitchSetting(&s13, 5); // 48
    portSwitches[17] = LBSwitchSetting( &s2, 5); // 49
    portSwitches[18] = LBSwitchSetting( &s3, 2); // 50
    portSwitches[19] = LBSwitchSetting(&s12, 5); // 51
    portSwitches[20] = LBSwitchSetting(&s13, 2); // 52
    portSwitches[21] = LBSwitchSetting( &s1, 1); // 53
    portSwitches[22] = LBSwitchSetting( &s3, 6); // 54
    portSwitches[23] = LBSwitchSetting(&s12, 3); // 55
    portSwitches[24] = LBSwitchSetting(&s14, 2); // 56
    portSwitches[25] = LBSwitchSetting( &s2, 4); // 57
    portSwitches[26] = LBSwitchSetting( &s3, 3); // 58
    portSwitches[27] = LBSwitchSetting(&s12, 6); // 59
    portSwitches[28] = LBSwitchSetting(&s13, 1); // 60
    portSwitches[29] = LBSwitchSetting( &s1, 2); // 61
    portSwitches[30] = LBSwitchSetting( &s3, 1); // 62
    portSwitches[31] = LBSwitchSetting(&s12, 4); // 63
    portSwitches[32] = LBSwitchSetting(&s14, 1); // 64
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PORTEXPAutoCal_Switches::IsValid
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PORTEXPAutoCal_Switches::IsValid(int port1, int port2)
{
    // PORTEXP ALB has same illegal pairs as RF32 ALB if you subtract 32
	return RF32AutoCal_Switches::IsValid(port1 - 32, port2 - 32);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PORTEXPAutoCal_Switches::PrepareToZeroMeters()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PORTEXPAutoCal_Switches::PrepareToZeroMeters()
{
    //PORTEXP ALB - put S9 and S19 into pos 5 (terminate) when zero'ing meter
    s9AndS19Terminate.Connect();
}
