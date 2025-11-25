/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "VIS72PvmInstrumentModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"


using namespace LTXC;
using PHX_VIS72::VIS72PvmInstrumentModule;

//--------------------------------------------------------------------------
namespace
{
    //lint -e{849}
    enum
    {
        EepRawSize = 8192, // 24C64 is default device in AGILE
        ScratchStart =0,   // Put scratch first incase over-written.
        ScratchSize  =256, // Put scratch first incase over-written.
        IdStart = ScratchSize, // Id follows scratch space.
        IdSize  = 512,  // Id is given 512 bytes.
        SpareStart = IdStart + IdSize
    };

    // Make / hard code module name.
    //  Assure name is unique for instrument.
    std::string determineName(const std::string &base, const int modNum)
    {
        char nameChar[30];
        snprintf(nameChar, 30, "%s%d", base.c_str(), modNum);

        std::string nameString(nameChar);

        return nameString;
    }
}

//--------------------------------------------------------------------------
VIS72PvmInstrumentModule::VIS72PvmInstrumentModule(const Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c, int modNum):
    InstrumentModule(iInfo, determineName("PVM", modNum)),
    _eep(iInfo, Core::InstrumentModule::getName(), i2c, ((modNum+1)*2), EepRawSize, 32),
    _idEp(new Core::EepromSection(_eep, _eep.getName()+"-Id", IdStart, IdSize)),
    _iBus(i2c),
    _tempSensor0(modNum<<1    , "PVM 0", i2c, ((modNum+1)*2) + 0 ),
    _tempSensor1((modNum<<1)+1, "PVM 1", i2c, ((modNum+1)*2) + 1 )
{
    _idEp.registerId(_modId);
}

VIS72PvmInstrumentModule::~VIS72PvmInstrumentModule()
{
}

Core::Eeprom *VIS72PvmInstrumentModule::findEeprom(const std::string &name, std::string *nameList)
{
//    std::cout << "VIS72PvmInstrumentModule::findEeprom:" << name << "nameList" << nameList << std::endl;
    Cosmos::Token tok(name.c_str()); // Convert to token to make case-insensitive.
    if (tok == "Id")
    {
        return &_eep;
    }
    if ((nameList!=NULL) && name.empty())
    {
        *nameList = "Id";
    }
    return NULL;
}

bool VIS72PvmInstrumentModule::validId(Core::HWContext &hwc)
{
//    std::cout << "VIS72PvmInstrumentModule::validId" << std::endl;
    return _eep.isAvailable(hwc);
}

bool VIS72PvmInstrumentModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
//    std::cout << getName() << "->IS72PvmInstrumentModule::isAlive" << std::endl;
    bool alive(true); //_eep.isAvailable(hwc));
    if (str!=NULL)
    {
        *str << getStateString(alive);
    }
    return alive; // || hwc.isSimMode(); TODO: FIX!
}

void VIS72PvmInstrumentModule::hwProbe(Core::HWContext &hwc)
{
//    std::cout << getName() << "->VIS72PvmInstrumentModule::hwProbe" << std::endl;
    if (!validId(hwc))
    {
        _state = NonExistent;
    }
    else if (_state < Configured)
    {
        _state = Configured;

        // eeprom space not used so commented out.
        // Register our eeprom scratch space for diag/debug usage, spare is for iDriver usage.
//        getInstrInfo().getInstr().registerEeprom
//            (*new Core::EepromSection(_eep, _eep.getName()+"-Scratch", ScratchStart, ScratchSize));
//        getInstrInfo().getInstr().registerEeprom
//            (*new Core::EepromSection(_eep, _eep.getName()+"-Spare", SpareStart, (unsigned)(_eep.getSize() - SpareStart)));
    }
}

void VIS72PvmInstrumentModule::configFinalize(Core::HWContext &hwc, const Core::InstrumentConfig::ConfigMode cmode)
{
//    std::cout << "VIS72PvmInstrumentModule::configFinalize" << std::endl;
    if (!doesExist())
    {
        return; // Do not redo if not existent.
    }

    _state = IsAlive;
    if (_idEp.updateInstrId(hwc))
    {
        return;
    }

    _state = ConfigError; // Error reading ModuleID.
}

//--------------------------------------------------------------------------
