/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiFpga.h" // Assure can compile standalone
#include "instrument_generic/spi/SpiFlashX25.h"
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "valgrind/memcheck.h"

#include <iomanip>

using namespace LTXC;
using Phoenix::CpiFpga;

//-----------------------------------------------------------------------------
CpiFpga::CpiFpga(const Core::InstrumentInfo &i, const std::string &n, Core::SpiFlash &f, LoadPort &p):
	SpiFlashFpga(i, n, f, &p)
{
}

CpiFpga::~CpiFpga()
{
}

namespace {
    int elSize(Cosmos::EnvAccess::getInt("CPI_OTP_EXTENDSIZE",0));

    int extractOTPName(const unsigned char *buf, int size, std::string &name) {
        name.clear();
        int i(0);
        for(; i<size && buf[i] == 0; ++i); // Skip blank bytes.
        if (i>=size) return 0;

        int start(i), c;
        for(; i<size && ((c = buf[i]) != 0xff); ++i)
            if (!isgraph(c)) return 0; // Non printable character, name is not valid.

        for(int j(start); j<i; ++j)
            name += buf[j];    // Append characters to name.
		return i;
    }

    std::string makePrintable(const unsigned char *buf, int size) {
        std::stringstream sstr;
        sstr<<std::hex<<std::setfill('0');
        int trim(0);
        for(int i(0); i<size; ++i) {
            sstr<<std::setw(2)<<((int)(buf[i]));
            if (buf[i] != 0xff) trim = 0;
            else trim++;
        }
        sstr<<std::dec<<std::setfill(' ');
        if (trim < 6) return sstr.str();
        std::string str = sstr.str();
        str.resize(str.size()-(trim*2));
        str += "FF..";
        return str;
    }
}

// Read OTP flash space looking for our CpiType name.
void CpiFpga::findOTPName(Core::HWContext &hwc)
{
    if (!_otpName.empty())
        return;                 // Already read, do not do again.

    unsigned char buff[64];
    if (!getProgFlash().readOTP(hwc,0,buff,sizeof(buff))) // Read existing name info in flash.
        return;  // OTP space does not exist.

    extractOTPName(buff, sizeof(buff), _otpName);

    if (elSize) {
        hwc.getCOut()<<instrInfo().getIndexName()<<" CpiFpga: findOTP baseName="<<baseName()
                     <<" otpName="<<_otpName;
        Core::SPI_FlashX25 *x25Dev(dynamic_cast<Core::SPI_FlashX25*>(&getProgFlash()));
        if (x25Dev)
            hwc.getCOut()<<" Flash-DevId:"<<std::hex<<x25Dev->getDeviceId()<<std::dec;
        hwc.getCOut()<<"\n  OTP="<<makePrintable(buff,sizeof(buff))
                     <<std::endl;
    }
}

// Program OTP flash space with baseName, used to assist CPI image recovery.
void CpiFpga::updateOTPName(Core::HWContext &hwc)
{
    if (_otpName == baseName()) 
        return; // Already programmed, do not redo.

    unsigned char buff[65]; // Include read of OTP lock-out (buff[64] bit0 = 0)
    if (!getProgFlash().readOTP(hwc,0,buff,sizeof(buff))) // Read existing name info in flash.
        return;  // OTP space does not exist.

    VALGRIND_MAKE_MEM_DEFINED(buff, 65);
    int usedSize(extractOTPName(buff, sizeof(buff)-1, _otpName));
    if (elSize) {
        hwc.getCOut()<<instrInfo().getIndexName()<<" CpiFpga: updateOTP baseName="<<baseName()
                     <<" otpName="<<_otpName;
        Core::SPI_FlashX25 *x25Dev(dynamic_cast<Core::SPI_FlashX25*>(&getProgFlash()));
        if (x25Dev)
            hwc.getCOut()<<" Flash-DevId:"<<std::hex<<x25Dev->getDeviceId()<<std::dec;
        std::string otpVal(makePrintable(buff,sizeof(buff)));
        hwc.getCOut()<<(otpVal.size()>32?"\n   OTP=":" OTP=")<<otpVal
                     <<std::endl;
    }

    if (_otpName == baseName()) {
		bool hardLocked(buff[64] == 0xfe); // If loc64 is fe, the OTP area is hard-locked.
		if (!hardLocked && (usedSize > 59) && (elSize == 65)) {
			// setenv CPI_OTP_EXTENDSIZE 65 == perform lock on devices that have valid data 
			//                                 but have come close to consuming all OTP space.
			unsigned char lock(0xfe); // Manual Lock mode for OTP areas that have been over-written multiple times.
			getProgFlash().writeOTP(hwc,64,&lock,1); // Write OTP lock bit to keep from being totally destroyed.
		}
        return; // Nothing to do already programmed.
	}
    if (buff[0] != 0xff) { // If programmed data found, try re-read.
        unsigned char buf2[sizeof(buff)-1];
        getProgFlash().readOTP(hwc,0,buf2,sizeof(buf2)); // Retry read one more time. 
        extractOTPName(buf2, sizeof(buf2), _otpName);
        if (_otpName == baseName())
            return; // Nothing to do already programmed.

        if (memcmp(buff, buf2, sizeof(buf2)) != 0) {
            hwc.getCOut()<<"**** Error: "<<instrInfo().getIndexName()
                     <<":CpiFpga: Diff in OneTimeProgram space read, skipping OTP programming."
                     <<"\n  Try1="<<makePrintable(buff,sizeof(buff))
                     <<"\n  Try2="<<makePrintable(buf2,sizeof(buf2))
                     <<std::endl;
            _otpName = baseName(); // Keep from redoing.
            return; //  Do not program unless we have a stable environment.
        }
    }

    unsigned int psize(elSize); 
    if (elSize < 0) psize = 20;
    if (psize < 20) psize = 20; // Limit to 20 bytes for auto load.
    unsigned char pbuf[psize];
    unsigned int i(0), j(0), c;
    for(; i<psize && buff[i]!=0xff; ++i)
        pbuf[i] =0; // Zero out already programmed bytes.
    for(; i<sizeof(pbuf) && j<baseName().size(); ++j, ++i) {
        c = pbuf[i] = baseName()[j];
        if (!isgraph(c)) {
            hwc.getCOut()<<"**** Error: "<<instrInfo().getIndexName()
                     <<":CpiFpga: Non printable chacter defined in FpgaName, idx["
                     <<j<<"], Name="<<baseName()<<std::endl;

            _otpName = baseName(); // Keep from redoing.
            return; //  Never program illegal name into OTP area.
        }
    }
    if (j == baseName().size()) {
        getProgFlash().writeOTP(hwc,0,pbuf,i); // Write OTP with baseName

        hwc.getCOut()<<" "<<instrInfo().getIndexName()<<":CpiFpga-name:"
                 <<baseName()<<" programmed into SpiFlash OneTimeProgram area.";
        if (buff[0] != 0xff) {
            hwc.getCOut()<<" Prior name="<<_otpName<<"\n  PriorDat="<<makePrintable(buff,i)
                         <<"\n  New Data="<<makePrintable(pbuf,i);

            unsigned char buf3[sizeof(buff)];
            getProgFlash().readOTP(hwc,0,buf3,sizeof(buf3)); // Re-read written data. 
            std::string wrName;
            extractOTPName(buf3, sizeof(buf3), wrName);
            if (wrName != baseName())
                hwc.getCOut()<<"\n**** Error: extractedName:"<<wrName<<" != "<<baseName()
                             <<"\n  ReadData="<<makePrintable(buf3,sizeof(buf3));
        }
        hwc.getCOut()<<std::endl;
    }
    else if (elSize && !hwc.isSimMode()) {
        hwc.getCOut()<<"**** Error: "<<instrInfo().getIndexName()
                 <<":CpiFpga-"<<baseName()<<" OneTimeProgram space exceeded on SpiFlash device."
                 <<" Name:"<<baseName()<<" not programmed.";
        if (buff[0] != 0xff) hwc.getCOut()<<" Prior name="<<_otpName<<"\n  PriorDat="<<makePrintable(buff,sizeof(buff));
        hwc.getCOut()<<std::endl;
    }
    _otpName = baseName(); // Set otpName to baseName.
}

//-----------------------------------------------------------------------------
