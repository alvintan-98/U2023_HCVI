#ifndef   _XSERIES_ID_TRANSLATOR_H_
#define   _XSERIES_ID_TRANSLATOR_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
// Copied from
//   gvimdiff ../../dmd_system/databus/DmdIdTranslator.h XseriesIdTranslator.h
/*! @file
 *  Xseries Id to TesterBus IdEeprom translator.
 *   Reads   Xseries ConfigEeprom and updates InstrumentId.
 *   Updates Xseries ConfigEeprom from an InstrumentId.
 *
*/
#include "instrument_generic/generic/IdEeprom.h"

namespace LTXC
{
  namespace Xseries {

    // BigBus register addresss on the TesterBus
    const unsigned int BOARD_ID_REG = 0; /*register 0 = board ID register      */
    const unsigned int EEPROM_REG   = 1; /*register 1 = eeprom and temperature */

    // XseriesIdTranslator reads and writes to the ID eeprom,
    // converting the hardware content to and from the standard format
    // The hardware format is StiFlashHeader
    // The standard format is Core::InstrumentId.
    //
    // Also converts a Core::InstrumentID
    // to an instrument type, e.g. LTXC_Xseries_SSBA"
    //
    // See InstrumentIdEeprom.cpp for the actual hardware content

    class XseriesIdTranslator : public Core::IdEeprom {

    private:
      Core::InstrumentId const &_simParentId; // used for faking the adapted eeprom

      // This the real format of an Xseries EEprom
      class StiHeaderCore
      {
      protected:
        enum {
          HEADERCORE_STRINGSIZE  =  8,
          HEADERCORE_STAMPSIZE   = 18,
          HEADERCORE_VERSIONSIZE =  2
        };

      public:
        //-------------------- 'get' or 'set' functions--------------
        std::string  GetCompany (void) const;
        void         SetCompany (const char* in)       {strncpy (m_key, in, HEADERCORE_STRINGSIZE);}
        std::string  GetSerialNumber (void) const;
        void         SetSerialNumber (const char* in)  {strncpy (m_serialNumber, in, HEADERCORE_STRINGSIZE);}
        std::string  GetPartNumber (void) const;
        void         SetPartNumber (const char* in)    {strncpy (m_partNumber, in, HEADERCORE_STRINGSIZE);}
        std::string  GetBoardVersion (void) const;
        void         SetBoardVersion (const char* in)  {strncpy (m_boardVersion, in, HEADERCORE_VERSIONSIZE);}
        std::string  GetBoardRevision (void) const;
        void         SetBoardRevision (const char* in) {strncpy (m_boardRevision, in, HEADERCORE_VERSIONSIZE);}
        std::string  GetTimeStamp (void) const;

        void         SetTimeStamp (const char* in)     {strncpy (m_timeStamp, in, HEADERCORE_STAMPSIZE);}
        void         SetCheckSum ()                    {m_checkSum = computeCheckSum();};
        bool         CheckSumOk() const                {return (m_checkSum == computeCheckSum());};
        void Init() { memset(this, 0, sizeof(*this));
          strncpy (m_key,           "LTXC",     HEADERCORE_STRINGSIZE );
          strncpy (m_serialNumber,  "00000000", HEADERCORE_STRINGSIZE );
          strncpy (m_partNumber,    "000-0000", HEADERCORE_STRINGSIZE );
          strncpy (m_boardVersion,  "00",       HEADERCORE_VERSIONSIZE);
          strncpy (m_boardRevision, "00",       HEADERCORE_VERSIONSIZE);
          m_format = 0x0100;
        };
        StiHeaderCore () { Init(); };
        ~StiHeaderCore () {};
      private:
        unsigned short m_format;       // for versions of serial EEProm format.
        char           m_key[HEADERCORE_STRINGSIZE];
        unsigned short m_padding0;     // Provides zero termination.
        char           m_partNumber[HEADERCORE_STRINGSIZE];
        unsigned short m_padding1;     // Provides zero termination.
        char           m_boardVersion[HEADERCORE_VERSIONSIZE];
        unsigned short m_padding2;
        char           m_boardRevision[HEADERCORE_VERSIONSIZE];
        unsigned short m_padding3;
        char           m_serialNumber[HEADERCORE_STRINGSIZE];
        unsigned short m_padding4; 
        char           m_timeStamp[HEADERCORE_STAMPSIZE];
        unsigned short m_padding5;
        char           m_serialAlpha[HEADERCORE_VERSIONSIZE]; // Filler for compatibility; was for HF
        unsigned short m_checkSum; // For compatibilty when eeprom is taken back to R15.X
        unsigned short computeCheckSum() const;
      }; // end StiHeaderCore

    public:

      // XseriesIdTranslator constructor:
      XseriesIdTranslator(Core::Eeprom *eeprom, Core::InstrumentId const &simParentId);
      ~XseriesIdTranslator();

      // Read the hweeprom into the InstrumentId
      bool updateInstrId(Core::HWContext&);

      // Write the InstrumentId into the hweeprom
      void updateEepromInfo(Core::HWContext&, const Core::InstrumentId&);

      // Convert part numbers (Xseries only!) to names like "LTXC_OVI"
      static std::string lookupTypeName(const Core::InstrumentId&, unsigned int cageCount=0);

      // Convert testhead names like "EX_TESTHEAD_FX1" to system names like "EX"
      static const std::string &systemTypeName(const Core::InstrumentId&, unsigned int cageCount);

      // Convert the PHX adapter ID to a simulated instrument ID.
      // (not usable on a real Xseries tester)
      static bool parentIdToChildId(const Core::InstrumentId &parentID, Core::InstrumentId &childId);

    private: // Disallow copies of any kind.
      XseriesIdTranslator(const XseriesIdTranslator&);
      XseriesIdTranslator &operator=(const XseriesIdTranslator&);
    }; // end class XseriesIdTranslator

    class ChickletTranslator : public XseriesIdTranslator 
    {
      // This the real format of a Chicklet Eeprom
      class ChickletHeader
      {
      protected:
        enum {
          CHICKLET_PARTNUMSIZE = 8,
          CHICKLET_VERSIONSIZE = 2
        };

      public:
        std::string  GetPartNumber (void) const;
        void         SetPartNumber (const std::string in);
        std::string  GetBoardVersion (void) const;
        void         SetBoardVersion (const std::string in);
        std::string  GetBoardRevision (void) const;
        void         SetBoardRevision (const std::string in);
        void Init() { memset(this, 0, sizeof(*this));
          strncpy (m_partNumber,    "000-0000", CHICKLET_PARTNUMSIZE );
          strncpy (m_boardVersion,  "00",       CHICKLET_VERSIONSIZE);
          strncpy (m_boardRevision, "00",       CHICKLET_VERSIONSIZE);
        };
        ChickletHeader () { Init(); };
        ~ChickletHeader () {};
      private:
        char           m_partNumber[CHICKLET_PARTNUMSIZE];
        char           m_boardVersion[CHICKLET_VERSIONSIZE];
        char           m_boardRevision[CHICKLET_VERSIONSIZE];
      }; // end ChickletHeader

    public:

      // ChickletTranslator constructor/destructor:
      ChickletTranslator(Core::Eeprom *eeprom, Core::InstrumentId const &simParentId);
      ~ChickletTranslator();

      // Read the hweeprom into the InstrumentId
      bool updateInstrId(Core::HWContext&);

      // Write the InstrumentId into the hweeprom
      void updateEepromInfo(Core::HWContext&, const Core::InstrumentId&);
    private: // Override the unwanted methods and disallow access:
      static const std::string &systemTypeName(const Core::InstrumentId&, unsigned int cageCount);

    private: // Disallow copies of any kind.
      ChickletTranslator(const ChickletTranslator&);
      ChickletTranslator &operator=(const ChickletTranslator&);
    }; // end class ChickletTranslator

  }; // end namespace Xseries
}
#endif /* _XSERIES_ID_TRANSLATOR_H_ */
