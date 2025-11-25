#include "SoftwareJTAG.h"
#include "FX1Regs.h"
#include <sstream>

using namespace LTXC;
using Xseries::SoftwareJTAG;

//-----------------------------------------------------------------------------
SoftwareJTAG::SoftwareJTAG(LTXC::Core::JTagMaster &jTagMaster, int id, const std::string &name, LTXC::Core::RegisterBus &bus) : 
 JTagPort(jTagMaster, id, name), _regBus(bus)
{
     registerPort();
}
SoftwareJTAG::~SoftwareJTAG()
{
}

int SoftwareJTAG::init(LTXC::Core::HWContext &hwc)
{
     Core::Register &reg(hwc.getRegister());
     reg.setRegisterBus(_regBus);

     using namespace XSeries_FX1::BIG::FX1;
     reg.write(BI_JTAG_PROM, 0x00); //Clear all bits
     reg.write(BI_JTAG_PROM, 0x08); //Enable JTAG Output

     _readData = 0;

     return 1;

};//end init

void SoftwareJTAG::disable(LTXC::Core::HWContext &hwc)
{
     Core::Register &reg(hwc.getRegister());
     reg.setRegisterBus(_regBus);

     using namespace XSeries_FX1::BIG::FX1;
     reg.write(BI_JTAG_PROM, 0x00); //Clear all bits (Tristate the output for cable loading)

};//end disable


void SoftwareJTAG::write(LTXC::Core::HWContext &hwc, unsigned int data, bool fastFlg)
{

     Core::Register &reg(hwc.getRegister());
     reg.setRegisterBus(_regBus);
     using namespace XSeries_FX1::BIG::FX1;

     for(int numBits((data & 0xf0000) >> 16); (--numBits >= 0);  data >>= 1) {
          int wdat(0); 
          if (data & 0x0100) wdat |= 2;  // TMS data.
          if (data & 0x0001) wdat |= 4;  // TDI data.
          wdat |= 8; //Enable Output
          reg.write(BI_JTAG_PROM, wdat); // Send out data.
          reg.write(BI_JTAG_PROM, wdat | 1); // Or in Clk.  _/
          int rdat(reg.read(BI_JTAG_PROM)); // Read TDO output

          // shift tdo into MSB of readData value.
          _readData >>= 1;
          _readData &= 0x7fffffff;
          if (rdat & 0x10) _readData |= 0x80000000;
     } 
}

unsigned int SoftwareJTAG::read(LTXC::Core::HWContext &hwc, int numBits) const
{
     unsigned int rval(_readData);
     rval >>= 32 - numBits; // Right justify the bits read.
     return rval;
     
}; // end read()

//-----------------------------------------------------------------------------
