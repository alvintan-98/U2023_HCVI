//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//
//   file:   CSCSInterlotAcCalInterface.h
//
//-----------------------------------------------------------------------------

#if !defined( _CSC_INTER_SLOT_AC_CAL_INTERFACE_H__)
#define _CSC_INTER_SLOT_AC_CAL_INTERFACE_H__

#include <string>
#include <map>
#include <vector>

class CSCInterSlotAcCalInterface {

 public:
    virtual ~CSCInterSlotAcCalInterface() {}

    typedef std::map<int /* slot */, double /* calValue */>   InterSlotCalValuesMap;
    typedef std::map<int /* module */, InterSlotCalValuesMap> AllModuleInterSlotCalMap;

 public:
    static CSCInterSlotAcCalInterface* getInstance ( );

    virtual void getAllInterSlotCalValues ( AllModuleInterSlotCalMap& moduleSlotCal ) const = 0;

   void unload();

};

#endif // _CSC_INTER_SLOT_AC_CAL_INTERFACE_H__
