// file CDmdMultiNvmCtrl.cpp

#include <memory>
#include "CDmdMultiNvmCtrl.h"
#include "NVMS.h"
#include "DPIN96CardImp.h"
#include "CNvmBase.h"


class NVM_EEPROM;
class NVM_FILE;
class CSCDPIN96CardImp;

using namespace std;

//-------------------------------------------------------------------
CDmdMultiNvmCtrl::CDmdMultiNvmCtrl(CSCDPIN96CardImp * _dpin)
        : CMultiNvmCtrl(), dpin(_dpin)
{
      // create NVM_EEPROM and NVM_FILE NVMs
      nvm_ee = unique_ptr<NVM_EEPROM>(new NVM_EEPROM(dpin));
      nvm_file = unique_ptr<NVM_FILE>(new NVM_FILE(dpin));
      // add NVM_EEPROM as default EEPROM_SIMULATOR
      NvmRead.clear(); NvmRead.add((CNvmBase *)nvm_ee.get());
      NvmWrite.clear(); NvmWrite.add((CNvmBase *)nvm_ee.get());
      // add using the extra NVM_FILE NVM
      use_add_file();
}

//-------------------------------------------------------------------
void CDmdMultiNvmCtrl::use_add_file() 
{
      NvmRead.add((CNvmBase *)nvm_file.get());
      NvmWrite.add((CNvmBase *)nvm_file.get());
}

