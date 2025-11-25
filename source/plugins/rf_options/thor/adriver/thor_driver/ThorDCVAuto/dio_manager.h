#pragma once

//This class is needed to distinguish the thor interconnect dio from the autocal dio. 
//Both are exactly the same and can only be distinguish by walking the usb tree connection structure
//The thor interconnect board should always be a primary hub to the autocal

#include <map>
#include <linux/hiddev.h>
#include <string>



struct devHandle
{
    int    descriptor;
    __u32  device_num;
    int    path_length;
    std::string hidName;
};

class DIO_MANAGER
{
    public:
        DIO_MANAGER() : m_autocal_lb("NODEVICE"), m_thor_interconnect("NODEVICE") {}
        ~DIO_MANAGER() {};
        
        void AssignDios(const int maxDios);
        void CloseDevices();
        
        std::string GetAutoCalHandle()  { return m_autocal_lb; } 
        std::string GetThorInterConnect() {return m_thor_interconnect; }
        
    private:
        
        std::string m_autocal_lb;
        std::string m_thor_interconnect;
        int m_descriptor;
        std::map<int, devHandle> m_dio_list;
        
        void FindConnectedDevices(const int maxDios);
        void InspectDevice(std::string d_name);
        void CompareDevices();
        
};
    
