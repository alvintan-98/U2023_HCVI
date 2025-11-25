#ifndef __ACCAL_EEPROM_H__
#define __ACCAL_EEPROM_H__

#include "LoadBoardAccalEeprom.h"

// class to support loadboard ID prom programming
class AccalEeprom : public LoadBoardAccalEeprom {

public:
   AccalEeprom();
   ~AccalEeprom();
   void accal_eeprom(int argc, char** argv);

private:
   enum AccalType {Native, FT, Probe, D40, Dash20};
   void displayEeprom();
   void initEepromData(LdbdEeprom);
   bool isAccalLdbd();
   AccalType whatAccalLdbd();
   void loadFromCommandLine(char *partNumber, char *serialNumber, char *revision);
   void loadFromXmlFile(char *filename, char*serialNumber);
};

#endif
