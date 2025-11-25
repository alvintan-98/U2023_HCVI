#pragma once
/*! @file
 *
 *  Xseries Software JTAG interface 
 *
*/
#include "instrument_generic/jtag/JTagPort.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{

     namespace Core{
        class JTagMaster;
     }

     namespace Xseries {

         class SoftwareJTAG : public LTXC::Core::JTagPort
         {
            LTXC::Core::RegisterBus &_regBus;
            unsigned int _readData;

         public:
              SoftwareJTAG(LTXC::Core::JTagMaster &jTagMaster, int id, const std::string &name, LTXC::Core::RegisterBus&);
              ~SoftwareJTAG();

              int init (LTXC::Core::HWContext&);//Returns MHz speed capability
              void disable (LTXC::Core::HWContext&);//Tri-States the CPU controlled JTAG signals

              void write(LTXC::Core::HWContext&, unsigned int data, bool fastFlg=false);
              unsigned int read(LTXC::Core::HWContext&, int numBits) const;

         private: // Disallow copies of any kind.
              SoftwareJTAG(const SoftwareJTAG&);
              SoftwareJTAG &operator=(const SoftwareJTAG&);
         };
     }
}
