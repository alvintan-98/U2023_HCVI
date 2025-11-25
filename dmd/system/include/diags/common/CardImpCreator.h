#pragma once

#include <string>
#include "DPIN96CardImp.h"
#include "DIBUCardImp.h"


class CardImpCreator {
public:
  static CSC::Services::Dibu::DIBUCardImp *getNewDibuCard(unsigned int slot);
  static CSCDPIN96CardImp *getNewDpin96Card(unsigned int slot);


private:
  static CSCCardImpBase *getNewCardImp(unsigned int slot, csc::teInstrumentType instrumentType);

};
