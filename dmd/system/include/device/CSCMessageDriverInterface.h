#pragma once

#include "CSCTHConfigMap.h"

// CSCMessageDriverInterface:: A legacy interface.
//   HW access replaced by TesterBus::Resource / Register objects.
// 
//  Object is simply a wrapper to the THConfigMap.
//  It should be eliminated at some point, being replaced by direct THConfigMap access.

class CSCMessageDriverInterface
{
	CSCTHConfigMap &_thCfg;

 public:

   static CSCMessageDriverInterface *getInstance();

   const CSCTHConfigMap::SlotConfigTable &getTestHeadConfig() {
	   return _thCfg.getConfigTable(); }

   void getTestHeadConfig(CSCTHConfigMap::SlotConfigTable &utbl) {
	   utbl = _thCfg.getConfigTable(); }

   const CSCTHConfigMap::SlotConfigMap& getSlotConfig(int slot) {
	   return _thCfg.getSlotConfig(slot); }

   const LTXC::Core::InstrumentInfo *getInstInfoObj(int slot) {
	   return getSlotConfig(slot).get_m_instInfoPtr(); }

   //-------------------------------------------------------
   // Generic read/write interface.
   void writeData(int slot, int offset, unsigned int data);
   unsigned int readData(int slot, int offset);
   unsigned int readData(int slot, int offset, int page);

   //-------------------------------------------------------

 private:
   CSCMessageDriverInterface();
   ~CSCMessageDriverInterface();

   // Disallow copies of any kind.
   CSCMessageDriverInterface(const CSCMessageDriverInterface&);
   CSCMessageDriverInterface &operator=(const CSCMessageDriverInterface&);
};
