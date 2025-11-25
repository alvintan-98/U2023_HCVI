#include "services/CInstrumentManager.h"

void UTL_DMDInit()
{
  static CSCInstrumentManager *pIM(0);
  //TODO need to be thread safe
  if (!pIM) {
    try {
      // close BPM power relays
      // init BPM trigger
      // init BPM
      // reset THMB
      pIM = CSCInstrumentManager::getIMInstance();
      pIM->initIM();
      pIM->initInstruments();
      pIM->initCleanup();
    }
    // for now convert DMD exception into Cosmos exception and not UTL error
    // to avoid depending on envision libraries
    catch (CSCFatalException &exc)
      COSMOS_THROW(LTXC::Cosmos::AbortException, exc.getMessage(), "")
    catch (CSCErrorException &exc)
      COSMOS_THROW(LTXC::Cosmos::RuntimeError,   exc.getMessage(), "")
    catch (CSCException &exc)
      COSMOS_THROW(LTXC::Cosmos::BaseException,  exc.getMessage(), "")
    // other exceptions will be caught in upper callee
  }
}
