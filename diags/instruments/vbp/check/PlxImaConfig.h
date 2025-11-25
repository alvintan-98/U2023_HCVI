#ifndef _PLX_IMA_CONFIG_V1_H_
#define _PLX_IMA_CONFIG_V1_H_
/*************************************************************************\
* (c) Copyright 2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/spi/SpiEeprom.h"
#include "DCVBase.h"

/*****************************************************************************
 * PLX 8664 configuration EEPROM definition.
 *****************************************************************************/

// ALIGN_BYTE is defined in ltx_std.h
#define ALIGN_BYTEP  __attribute__ ((aligned(1), packed))

namespace LTXC
{
    namespace Phoenix {

        const unsigned int  NUM_CONFIG_REGISTERS = 1;

        // Each register definition has a 16 bit address and 32 bits data.
        class PlxConfigRegister {
            public:
                unsigned short reg_addr ALIGN_BYTEP;
                unsigned int   reg_data ALIGN_BYTEP;
        };
        typedef std::map<unsigned short,unsigned int>    regMap_t;

        // The config EEPROM contains a mfgr-defined validation signature,
        // followed by an unused byte, followed by the register byte count
        // (byte count % 6 should == 0), and then the actual register
        // definitions.
        class PlxConfigEeprom {

            // This nested class represents the actual locations of the data
            // in the PLX 8664 EEPROM, as shown in Table 6-1 of the 8664 data
            // sheet.  Don't define any class members that don't correspond to
            // actual EEPROM data (you can put other items in class
            // PlxConfigEeprom).  For the same reason, no virtual functions
            // are allowed here.
            class PlxEepromImage {
                public:
                    PlxEepromImage()   { };
                    ~PlxEepromImage()  { };
                public:
                    unsigned char     validation_signature ALIGN_BYTE;
                    unsigned char     unused_1 ALIGN_BYTE;  // must be = 0
                    unsigned short    reg_byte_count ALIGN_BYTEP;
                    PlxConfigRegister config_reg[NUM_CONFIG_REGISTERS] ALIGN_BYTE;
            } ALIGN_BYTEP;

            public:
                PlxConfigEeprom(unsigned int slot);
                ~PlxConfigEeprom(void);
                bool readConfigEeprom();
            private:
                unsigned int      m_slot;  // VTHCTL slot number
                LTXC::Core::HWContext   m_hwc;
                PlxEepromImage    eep_image;   // EEPROM data image

        };
    }
}



class TestPlxEepromConfig : public DCVBase
{

    public:
    void InitParams()               // Used to initialize Task data
    {
        // This is where you would create characterization parameters.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.
       if( DCVTrace )
          std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << std::endl;
    }

    virtual void DCVTaskExecute();

    void TaskCleanup(bool is_reset) // Cleanup hardware setup
    {
        // Undo your hardware setup here. This function will be called in case
        // of a user reset.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;
    }
    void UpdateCharParams()         // Used to update Char parameters
    {
        // This function is called when the characterization parameters are
        // modified and should be used to validate the input values for the
        // characterization parameters.
           if( DCVTrace )
              std::cout << std::endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << std::endl;
    }

    void CheckTmuDiagIn(int vthctl_slot, unsigned int flag);

};

UDSTASK_CLASS(TestPlxEepromConfig)


#endif // _PLX_IMA_CONFIG_V1_H_
