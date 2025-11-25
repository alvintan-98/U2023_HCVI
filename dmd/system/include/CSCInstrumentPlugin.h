#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "services/CInstrumentType.h"

class CSCInstrumentPlugin
{
public:
  CSCInstrumentPlugin(csc::teInstrumentType type_id) : m_typeId(type_id) {}
  virtual ~CSCInstrumentPlugin() {}

  const csc::teInstrumentType getTypeId() { return m_typeId; }
  virtual CSCInstrumentType *getTypeObject(CSCRM_ResMapInterface *resmap) = 0;
  virtual void release() = 0;

private:
  csc::teInstrumentType m_typeId;
};

// singleton because there can only be one InstrType object per system
template <typename InstrType>
class CSCInstrumentPluginT : public CSCInstrumentPlugin
{
public:
  static CSCInstrumentPlugin *instance(csc::teInstrumentType typeId){
    static CSCInstrumentPlugin *instance = new CSCInstrumentPluginT<InstrType>(typeId);
    return instance;
  }

  ~CSCInstrumentPluginT() {}

  CSCInstrumentType *getTypeObject(CSCRM_ResMapInterface *lresmap) {
    if (!typePtr || resmap != lresmap) {
      // do not delete typePtr here since it's owned by CSCInstrumentManager
      // CSCInstrumentManager should have called release() and deleted previous typePtr already when switching resmap
      typePtr = new InstrType(lresmap);
      resmap = lresmap;
    }
    return typePtr;
  }

  void release() {
    // do not delete typePtr and resmap here since they are owned by CSCInstrumentManager
    typePtr = 0;
    resmap = 0;
  }

private:
  CSCInstrumentType *typePtr; // do not delete, it's owned by caller
  CSCRM_ResMapInterface *resmap; // do not delete, it's owned by caller

  CSCInstrumentPluginT(csc::teInstrumentType typeId) :
    CSCInstrumentPlugin(typeId),
    typePtr(0), resmap(0) {
  }
};
