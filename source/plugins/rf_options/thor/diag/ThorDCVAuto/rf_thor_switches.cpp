#include "rf_thor_switches.h"
#include "include/dev/UTLDelayManager.h"
#include <sstream>

using namespace RFS;

namespace // Local private namespace.
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  LBByte bytes_thor[16];
  //last two parameters are byte/bit position from distribution board J connection to dio port map for switches
  //ex: byte[1], 5 is J7-2 on dist board and connects to FIRSTPORTB Bit 5 on dio
  LBSwitch1to2 sw1   ("S1", &bytes_thor[0], 0);
  LBSwitch1to2 sw2   ("S2", &bytes_thor[1], 5);
  LBSwitch1to2 sw3   ("S3", &bytes_thor[4], 6);
  LBSwitch1to2 sw4   ("S4", &bytes_thor[6], 3);
  LBSwitch1to2 sw5   ("S5", &bytes_thor[9], 0);
  
};
 


void LB_THOR_SWITCHES::Init(THOR_LB_DIO& dio, LB_INFO& info)
{
    _dio = &dio;
    _info = &info;
    
    sw1 = 1; //default values for switches
    sw2 = 1; //1 is default denergized (2 is energized)
    sw3 = 1;
    sw4 = 1;
    sw5 = 1;
    
    _all_sws = {&sw1, &sw2, &sw3, &sw4, &sw5};
    
    portSwitchToSensor[0] = LBSwitchSetting(0, 0);
    portSwitchToSensor[1] = LBSwitchSetting(&sw1, 1);
    portSwitchToSensor[2] = LBSwitchSetting(&sw3, 1);
    portSwitchToSensor[3] = LBSwitchSetting(&sw4, 1);
    portSwitchToSensor[4] = LBSwitchSetting(&sw5, 1);
    portSwitchToSensor[5] = LBSwitchSetting(&sw2, 1); //extra switch needed to switch port 1 between power sensor and measure paths
    
    portSwitchToVector[0] = LBSwitchSetting(0, 0);
    portSwitchToVector[1] = LBSwitchSetting(&sw1, 2);
    portSwitchToVector[2] = LBSwitchSetting(&sw3, 2);
    portSwitchToVector[3] = LBSwitchSetting(&sw4, 2);
    portSwitchToVector[4] = LBSwitchSetting(&sw5, 2);
    portSwitchToVector[5] = LBSwitchSetting(&sw2, 1); //extra switch, see above
    
    portSwitchToMeasure   = LBSwitchSetting(&sw2, 2);
    
    
}

void LB_THOR_SWITCHES::StartConnections()
{
    _all_sws.ClearAllUsedFlags();
}

void LB_THOR_SWITCHES::Connect( unsigned portA, THOR_CAL_PATH path)
{
    ConnectTwoPorts(portA, path);
}

void LB_THOR_SWITCHES::ConnectTwoPorts(unsigned port, THOR_CAL_PATH path)
{
    if(path == RX_PATH)
    {
        if(port != 1)
            std::cout << "Thor Calibration Fixture: ERROR: Measure Cal Path is only valid for HPRF1" << std::endl;
        else
        {
            portSwitchToMeasure.Connect();
            portSwitchToSensor[port].Connect();
        }
    } 
    else if (port >= 1 && port <=4)
	{
        if(path == POWER_SENSOR)
        {
            if(port == 1)
                portSwitchToSensor[5].Connect();
                
            portSwitchToSensor[port].Connect();
        }
        else if(path == VECTOR_PATH)
        {
            if(port == 1)
                portSwitchToVector[5].Connect();
                
            portSwitchToVector[port].Connect();  
        }
     }
     else
        std::cout << "Thor Calibration Fixture: ERROR: Invalid connection port " << port << std::endl;
}

void LB_THOR_SWITCHES::EndConnections()
{
    _all_sws.UpdateSwitchCounts();

	bool changed = false;
	for (int i = 0; i < 16; ++i){
		//if (bytes_thor[i].HasChanged()) 
		//{
			changed = true;
			_dio->Write(i, bytes_thor[i].GetAndClearPrev());
			//std::cout << "Port: " << i << "  Value: " << static_cast<unsigned int>(bytes_thor[i]);
            //std::cout << std::endl;
			
		//}
            
		}
	if (changed)
		UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(100e-3);
	_all_sws.WrittenToHardware();
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_SWITCHES::LoadContactCounts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void LB_THOR_SWITCHES::LoadContactCounts()
{
  // for all switches minus the 'n1'
  for (size_t s = 0 ; s < _all_sws.size()-1 ; s++)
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
// LB_SWITCHES::StoreContactCounts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void LB_THOR_SWITCHES::StoreContactCounts()
{
  // for all switches minus the 'n1'
  for (size_t s = 0 ; s < _all_sws.size()-1 ; s++)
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
