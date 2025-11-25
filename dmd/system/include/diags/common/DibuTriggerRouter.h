#pragma once


#include "DIBUCardImp.h"


class DibuTriggerRouter {
 public:
    typedef std::vector<csc::Slot> SlotList;
    typedef std::pair<int,int>  SlotEventPair;

    static bool isStarBPM ( );

    static void setOneInstTriggerSyncMode(unsigned int destSlot);

    static void routeOneInstTrigger(unsigned int sourceSlot,
				       unsigned int destSlot,
				       unsigned int delayCount = 14);

    void static routeThmbOneInstTrigger(unsigned int sourceSlot, unsigned int destSlot, unsigned int slotDelay);

    static void routeOneInstTrigger(unsigned int sourceSlot,
				       unsigned int destSlot,
				       bool         useThmb,
				       unsigned int slotDelay = 10);

    static void routeTriggers(unsigned int sourceSlot, SlotList const &destSlots);

    static void routePfailAndSfail(unsigned int sourceModule, SlotList const &destSlots);

    static void setPfailSyncMode(SlotList const &destSlots);


    static void setOneInstPfailSyncMode(unsigned int destSlot);

    static void setUpPfailAndSfailEvents(unsigned int sourceSlot, SlotList const &destSlots);

    static void setupLogicalEvent ( unsigned int                       module,
				    unsigned int                       logicalEventNumber,
				    const std::vector<SlotEventPair>&  orSourceEvents );

    static void configureEventLinesForPatternBurst(unsigned int sourceSlot, SlotList const &destSlots);


    static CSC::Services::BPMSpiInterfaceImp* getBpmSpiInterface ( );

    static CSC::Services::Dibu::BPMI2cInterfaceImp* getBpmI2cInterface ( );

    static bool areInstrumentsInMultipleBuckets(SlotList const &destSlots);

 private:

    static CSC::Services::BPMSpiInterfaceImp*       s_bpmSpiInterface;

    static CSC::Services::Dibu::BPMI2cInterfaceImp* s_bpmI2cInterface;

    static CSC::Services::Dibu::DIBUCardImp*        s_dibuCardImp;

};
