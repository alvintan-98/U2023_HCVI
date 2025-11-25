
//
// CSCIncidentEdgeCal.cpp
// November 21, 2011
// Kurt R. Bunce
// 
// On Diamond Systems, incident edge timing calibration was paerformed 
// during the same task as slot calibration.  The Load board on Phoenix
// systems makes this impossible.  We need to move that code to a
// separate task that runs without a load board.
//
#include "CSCIncidentEdgeCal.h"


#include "TestIDRegistry_cal.h"
#include "temp_datalog2.h" // for setDCInterface
#include "CSCDPIN96LoggingTdrEngine.h"

using namespace CSC::Diag;
using namespace Dpin96;

CSCIncidentEdgeCal::CSCIncidentEdgeCal (void)
{
}
CSCIncidentEdgeCal::~CSCIncidentEdgeCal (void)
{
}
void CSCIncidentEdgeCal::registerTask(void)
{
}
int CSCIncidentEdgeCal::runTask(void)
{
    std::vector<int> vSlot;

    DiagSupportLib::GetTargetLocation(vSlot);

    if(vSlot.size() < 1)
    {
        // React on missing slot information (theoretically, this cannot happen)
        m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
        m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
        return keTR_ABORTED;
    }

    m_dlog->useRegistry(localRegistry);
    const char* taskName = "AC Temperature Compensation";
    m_dlog->DLogTestTitle(taskName);
    for (int i = 0; i < vSlot.size();++ i) 
        {
        int iSlot = vSlot[i];

            DiagSupportLib::SetSlotNumber(iSlot);
            setDCInterface(this) ;
            try {
               Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
               initForAlltestRuns(false);
               // UpdateCharParams();
               runSlot();
               Diag_cleanup();
            } 
            catch (CSCErrorException  &e)  { // THROW_FORMAT 
              cerr << e.getMessage().c_str();
              cerr << e.getInternalMessage().c_str();
              return keTR_ABORTED;
            }
            catch (exception  &e)  { // run-time library
              cerr << e.what() << endl;
              return keTR_ABORTED;
            }
            catch (teTaskResult tr) // User aborts
            {
                cleanup();
                return tr;
            }
        } // slot loop
               return keTR_PASSED;
}

void CSCIncidentEdgeCal::runSlot (void)
{
    double 
        LoTincLimit = -10.0e-9,
        HiTincLimit = 10.0e-9,
        incidentValues[N_BOARD_CHNL];

    CSCDPIN96LoggingTdrEngine 
        tdr (pDPIN96, this, HiTincLimit, LoTincLimit);

    pDPIN96->disableTincidentCorrection();
    pDPIN96->suspendVernierTemperatureCompensation();
    pDPIN96->setAcTempCompCal();  //Tell CardImp we're running AC temperature compensation cal.
    pDPIN96->loadAcCal();

    // Measure position of incident edge under same conditions as were used when
    // incident edge position was recorded during baseline calibration 
    //m_DCInterface->m_dlog->DLogTestMessage(1, "incident edge measurements");
    tdr.measure_both
        (NULL, incidentValues, CSCDPIN96TdrEngine::TdrForwardEdge, 2.0, 0);
    if (keCalDiagPass == tdr.result())
    {
        Slot2SlotCalStruct cal;
        float flt[N_BOARD_CHNL];
        CSCSDPIN96Nvm &nvm = *pDPIN96->getNvm();

        nvm.getSlot2SlotCalData(cal);
        std::copy(incidentValues, &incidentValues[N_BOARD_CHNL], flt);
        cal.setSlotCalIncident(flt);
        nvm.setSlot2SlotCalData(cal);
        nvm.saveAcCalibrationData();
    }
    else 
        m_dlog->DLogTestMessage
            (1, "\n  WARNING: Due to fail status slot cal data was NOT saved to eeprom\n");

    pDPIN96->reinstateVernierTemperatureCompensation();
    pDPIN96->enableTincidentCorrection();
}
