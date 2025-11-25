#include "dio_manager.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <iostream>
#include <utility>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <fstream>



namespace DIO_MAN
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  const int NUM_DIO_PORTS = 16;
  const int DIO_DIR_OUT = 0x00;
  const int MAX_HIDDEV  = 128;
  const int DIO_VID  = 0x09DB;
  const int DIO_PID = 0x0095;
  const int DCONFIG = 0x01;
  const int DOUT = 0x04;
  
};
using namespace DIO_MAN;

static const char usb_devices_location[] = "/sys/bus/usb/devices";


void DIO_MANAGER::AssignDios(const int maxDios)
{
    FindConnectedDevices(maxDios);
    CompareDevices();
    CloseDevices();
}

void DIO_MANAGER::FindConnectedDevices(const int maxDios)
{
  m_dio_list.clear();
  for (int i = 0; i < MAX_HIDDEV; i++)
  {
        char device[256];
        sprintf(device, "/dev/usb/hiddev%d", i);
        m_descriptor = open(device, O_RDONLY);
        if (m_descriptor >= 0)
        {
              hiddev_devinfo info;
              if (ioctl(m_descriptor, HIDIOCGDEVINFO, &info) >= 0)
              {
                    if (info.vendor == DIO_VID && info.product == DIO_PID)
                    {
                      m_dio_list[info.devnum]= {m_descriptor, info.devnum, 0, device};
                      std::cout << "RF Calibration Fixture: DIO card found." << std::endl;
                      if(m_dio_list.size() >= static_cast<unsigned int>(maxDios))
                            return;
                    }
                    else
                    {
                        close(m_descriptor);
                        m_descriptor = -1;
                    }
              }
              else
              {
                    close(m_descriptor);
                    m_descriptor = -1;
              }
        }
  }
}

void DIO_MANAGER::InspectDevice(std::string d_name)
{
	if (d_name[0] == '.' && (!d_name[1] || (d_name[1] == '.' && !d_name[2])))
		return;
	if (isdigit(d_name[0]) && !strchr(d_name.c_str() , ':') ) {
        std::string devicePath = std::string(usb_devices_location) + "/" + d_name;
		    DIR *deviceDirectory = opendir(devicePath.c_str());
        if(deviceDirectory)
        {
            bool dioVendor = false;
            bool dioProductID = false;
            std::string path;
            std::string usbID;
            
            struct dirent *de;
            while ((de = readdir(deviceDirectory)))
            {
                std::string devField(de->d_name);
                std::string devFieldPath = devicePath + "/" + devField;
                if ( devField == "idVendor" )
                {
                    std::ifstream vFile;
                    std::string vendor;
                    vFile.open(devFieldPath);
                    if (vFile.is_open()){
                        getline(vFile, vendor);
                    //std::cout << "DIO_VID  = " << std::dec << DIO_VID << std::endl;
                   // std::cout << devField << " = " << std::hex<< vendor << std::endl;
                    if (std::stoi(vendor, 0, 16) == DIO_VID)
                        dioVendor = true;
                        }
                        
                    vFile.close();
                 }
                 else if (devField == "idProduct")
                 {
                    std::ifstream pFile;
                    std::string product;
                    pFile.open(devFieldPath);
                    if (pFile.is_open()){
                        getline(pFile, product);
                    //std::cout << devField << " = " << product << std::endl;
                    if (std::stoi(product, 0, 16) == DIO_PID)
                        dioProductID = true;
                        }
                        
                    pFile.close();
                  }
                  else if (devField == "devpath")
                  {
                    std::ifstream pFile;
                    pFile.open(devFieldPath);
                    if (pFile.is_open()){
                        getline(pFile, path);
                    //std::cout << devField << " = " << path << std::endl;
                    }
                    pFile.close();
                  }
                  else if (devField == "devnum")
                  {
                    std::ifstream dFile;
                    dFile.open(devFieldPath);
                    if (dFile.is_open()){
                        getline(dFile, usbID);
                    //std::cout << devField << " = " << usbID << std::endl;
                    }
                    dFile.close();
                  }
            }
            
            if ( dioVendor && dioProductID )
            {
                //std::cout << "DIO Vendor" << " = " << dioVendor << " and DIO Product ID = " << dioProductID << std::endl;
                //std::cout << "USB ID  " <<  usbID << std::endl;
                devHandle dev = m_dio_list.at(std::stoi(usbID));
                std::cout << dev.descriptor << "  " << dev.device_num << "  " << dev.path_length << std::endl;
                dev.path_length = path.size();
                m_dio_list[std::stoi(usbID)] = dev;
            }
        }
	} //else
		//std::cerr << "ignoring " <<  d_name << "\n";
}

void DIO_MANAGER::CompareDevices()
{
    DIR *usbDir = opendir(usb_devices_location);
    if( usbDir )
    {
        struct dirent *de;
        while ((de = readdir(usbDir)))
            InspectDevice(de->d_name);
    }
 
    if ( m_dio_list.size() == 1 )
    {
        devHandle dev1 = (*(m_dio_list.begin())).second;
        m_autocal_lb = dev1.hidName;
    }
    else if ( m_dio_list.size() == 2 )
    {
        devHandle prevDev{0, 0, 0};
        for (std::map<int, devHandle>::iterator it=m_dio_list.begin(); it != m_dio_list.end(); ++it)
        {
           devHandle dev = (*it).second;
           if (dev.path_length > prevDev.path_length)
           {
                m_autocal_lb = dev.hidName;
                m_thor_interconnect = prevDev.hidName;
           }
           else
           {
                m_thor_interconnect = dev.hidName; 
                m_autocal_lb = prevDev.hidName; 
           }
           prevDev = dev;

        }
    }
      
}

void DIO_MANAGER::CloseDevices()
{
    for (std::map<int, devHandle>::iterator it =m_dio_list.begin(); it != m_dio_list.end(); ++it)
    {
        devHandle dev = (*it).second;
        close(dev.descriptor);
        dev.descriptor = -1;
        (*it).second = dev;
    }
}

