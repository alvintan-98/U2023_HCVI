/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/


/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_cal.cpp
/// \brief    VIS72 VI Calibration
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include "testerbus/resource/SlotRsrcIter.h"
#include "vis72_vi_cal.h"
#include "VIS72CalData.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>

// include GNU scientific library for matrix calculations
#include <gsl/gsl_multifit.h>

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;

namespace {
    static std::map<int,int> g_CalibrationFailStatus;
}

VIS72_VI_cal::VIS72_VI_cal():
        m_Param_TN_START(0),
        m_Param_TN_END(0),
        m_Param_CAL_TARGETS(0),
        m_Param_CAL_FORCE_SAVE(false)
{
}

VIS72_VI_cal::~VIS72_VI_cal() 
{
}

/**
 * RunTask is the function that is mandatory to implement by the vis72 diagnostic tasks.
 * This function is the new 'meat' of your diagnostic task.
 */
LTXC::DCVAPI::DiagStatus VIS72_VI_cal::RunTask()
{
    PinML allpins;
    LTXC::DCVAPI::DiagStatus test_result = DIAGSTATUS_NO_STATUS;

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(allpins);
    
    // manditory parameters
    if(     (!DiagSupportAPI::GetCharParameter("TN_START", m_Param_TN_START)) ||
            (!DiagSupportAPI::GetCharParameter("TN_END", m_Param_TN_END)))
    {
        DLOG::DLogFailMessage( (*allpins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
    }
    
    // optional parameters
    if(!DiagSupportAPI::GetCharParameter("CAL_TARGET", m_Param_CAL_TARGETS))
    {
        m_Param_CAL_TARGETS = CAL_EVERYTHING;
    }
    
    if(!DiagSupportAPI::GetCharParameter("FORCE_SAVE", m_Param_CAL_FORCE_SAVE))
    {
        m_Param_CAL_FORCE_SAVE = false;
    }
    
    if(!DiagSupportAPI::GetCharParameter("CAL_MI_CMRR", m_Param_CAL_MI_CMRR))
    {
        m_Param_CAL_MI_CMRR = true;
    }
    
    // write cal to the hardware
    VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins));
    
    switch(m_Param_CAL_TARGETS)
    {
        case CAL_PVM:
        {   
            // SW based cal factors
            // start doing actual calibration stuff
            test_result = Calibrate_PVM_MV();
            break;
        } 
        case CAL_RESISTORS:
        {   
            // calibrate resistors
            test_result = Calibrate_Resistors();
            break;
        }            
        case CAL_DPS_FVMV:
        {   
            // load default cal for the FV
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_FV);
            // load default cal for the iclamps as well incase of a broken calfile
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CL);
            // calibrate FVMV
            test_result = Calibrate_DPS_FVMV();
            // FV is AD5560 based cal correction
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_FV);
            break;
        }            
        case CAL_DPS_FVMI:
        {   
            // SW based cal factors
            // Calibrate MI
            test_result = Calibrate_DPS_FVMI();
            break;
        }
        case CAL_DPS_ICLAMPS:
        {
            // load default cal for the iclamps
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CL);
            // Calibrate IClamp
            test_result = Calibrate_DPS_ICLAMP();
            // IClamp is AD5560 based cal correction
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CL);
            break;
        }
        case CAL_DPS_CPOV:
        {
            // load default cal for the voltage comparators
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CPV);
            // Calibrate voltage comparators
            test_result = Calibrate_DPS_CPOV();
            // CPOL and CPOH is AD5560 based cal correction
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CPV);
            break;
        }
        case CAL_DPS_CPOI:
        {
            // load default cal for the current comparators
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CPI);
            // Calibrate current comparators
            test_result = Calibrate_DPS_CPOI();
            // CPOL and CPOH is AD5560 based cal correction
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_DPS_CPI);
            break;
        }
        case CAL_PCL_SIMI:
        {
            // load default cal for the PCL
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_PCL_SI);
            // load default cal for the PCL Open Voltage
            VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_PCL_OV);
            // Calibrate S(F)IMI
            test_result = Calibrate_PCL_SIMI();
            // PCL SI is firmware based cal correction
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_PCL_SI);
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(allpins), VIS72::CAL::CAL_STRUCT_PCL_OV);
            break;
        }
        case CAL_INIT:
        {
            // write default cal to hardware
            DLOG::DLogTestTitle("PMVI Initialize Calibration", m_Param_TN_START, m_Param_TN_END);

            // enable writing to the calibration file
            SetCalMode(LTXC::Core::InstrCal::FIELD_CAL);
            
            // clear calibration status   
            g_CalibrationFailStatus.clear();

            PinML pins;
            DCVSelectMode(SELECT_PER_BOARD);
            DCVSelectFirstPins(pins);

            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) 
            {
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel();
                // add calstatus 0 by default for all slots
                g_CalibrationFailStatus.insert(std::pair<int,int>(slot, 0));
                
                DLOG::DLogPassMessage(
                            slot,
                            chan, 
                            TN_OFFSET_INIT,
                            "Loaded default calibration values","");
            }
            break;
        }
        case CAL_WRITE_HW:
        {   
            // write cal to hardware
            VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid())));
            
            PinML pins;
            DCVSelectMode(SELECT_PER_BOARD);
            DCVSelectFirstPins(pins);

            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) 
            {
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel();
                DLOG::DLogPassMessage(
                            slot,
                            chan, 
                            TN_OFFSET_INIT,
                            "Loaded calibration values to hardware","");
            }
            
            break;
        }
        case CAL_SAVE_FILE:
        {
            // call a full initialize to leave the system in a known safe state
            FullInitialize();
            
            // write cal to file
            DLOG::DLogTestTitle("PMVI Save Calibration to file", m_Param_TN_START, m_Param_TN_END);
            PinML pins;
            DCVSelectMode(SELECT_PER_BOARD);
            DCVSelectFirstPins(pins);

            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) 
            {
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel();
                int calstatus = GetCal_Status(slot);

                if((0 == calstatus) || m_Param_CAL_FORCE_SAVE)
                {
                    try
                    {
                        VIS72_VI_CAL_SUPPORT::SaveCalValues(slot);
                        if(!m_Param_CAL_FORCE_SAVE)
                        {
                            DLOG::DLogPassMessage(
                                    slot,
                                    chan, 
                                    TN_OFFSET_FINI,
                                    "Calibration passed, calibration values stored.", "");
                            test_result = DIAGSTATUS_PASS;
                        }
                        else
                        {
                            DLOG::DLogPassMessage(
                                slot,
                                chan, 
                                TN_OFFSET_FINI,
                                "Calibration failed, calibration values stored anyway because FORCE_SAVE was set to true.", "");
                            test_result = DIAGSTATUS_FAIL;
                        }
                    }
                    catch(Cosmos::BaseException &e)
                    {
                        DLOG::DLogFailMessage(
                                slot,
                                chan, 
                                TN_OFFSET_FINI,
                                "Calibration file save error", "");
                        test_result = DIAGSTATUS_FAIL;
                        std::cout << e.what() << std::endl;
                    }
                }
                else
                {
                    DLOG::DLogFailMessage(
                                slot,
                                chan, 
                                TN_OFFSET_FINI,
                                "Calibration failed, calibration values not stored.","");
                    test_result = DIAGSTATUS_FAIL;
                }
            }
            
            SetCalMode(LTXC::Core::InstrCal::READONLY_CAL, true);
            break;
        }
        default:
            break;
    }
    
    return test_result;
}

void VIS72_VI_cal::SetCal_Fail(int slot, int calmode)
{
    std::map<int,int>::iterator itmap;
    itmap = g_CalibrationFailStatus.find(slot);
    
    if(g_CalibrationFailStatus.end() != itmap)
    {
        itmap->second |= calmode;
    }
    else
    {
        g_CalibrationFailStatus.insert(std::pair<int,int>(slot, calmode));
    }    
}

int VIS72_VI_cal::GetCal_Status(int slot)
{
    std::map<int,int>::iterator itmap;
    
    itmap = g_CalibrationFailStatus.find(slot);
    
    if(g_CalibrationFailStatus.end() != itmap)
    {
        return itmap->second;
    }
    return CAL_EVERYTHING + 1;
}

void VIS72_VI_cal::SetCalMode(int calMode, bool force)
{
    for (Core::SlotRsrcIter slotItr(DCVTaskPins().GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr)
    {
        LTXC::PHX_VIS72::VIS72CalData::reference(slotItr.getInstrInfo(), calMode, force);
    }
}

//3rd order Polynomial calculation for the MI of the AD5560
//vector arguments must contain 4 data points
// gsl library used. More information on the gsl library can be found here: 
// link: http://www.gnu.org/software/gsl/manual/html_node/
int VIS72_VI_cal::CalculatePolyCoef(std::vector<double> &meas1D, std::vector<double> &expect1D, std::vector<double> &calfactors1D) 
{ 
   const int kthOrder = 3; 
   const int numCoef = kthOrder + 1; 
   int ii = 0, xx = 0; 
   double xi, yi, ei, chisq; 
   gsl_matrix *X, *cov; 
   gsl_vector *y, *w, *c; 

   const int numPts = meas1D.size();//number of data points 
   if (numPts < numCoef)
   {
       return 1; 
   }

   calfactors1D.clear(); 

   X = gsl_matrix_alloc(numPts, numCoef); 
   y = gsl_vector_alloc(numPts); 
   w = gsl_vector_alloc(numPts); 
   c = gsl_vector_alloc(numCoef); 
   cov = gsl_matrix_alloc(numCoef, numCoef); 


   for (ii = 0; ii < numPts; ii++)//loop through samples 
   { 
      xi = meas1D[ii]; 
      yi = expect1D[ii]; 

      ei = 0.1;//standard deviation in y 

      gsl_matrix_set(X, ii, 0, 1.0); 
      gsl_matrix_set(X, ii, 1, xi); 
      gsl_matrix_set(X, ii, 2, xi * xi); 
      gsl_matrix_set(X, ii, 3, xi * xi * xi); 

      gsl_vector_set(y, ii, yi); 
      gsl_vector_set(w, ii, 1.0 / (ei * ei)); 
   } 

   gsl_multifit_linear_workspace *work = gsl_multifit_linear_alloc(numPts, numCoef); 
   gsl_multifit_wlinear(X, w, y, c, cov, &chisq, work); 
   gsl_multifit_linear_free(work); 

   for( xx = 0; xx < numCoef; xx++ ){ 
      calfactors1D.push_back(gsl_vector_get(c, xx)); 
   } 

   gsl_matrix_free(X); 
   gsl_vector_free(y); 
   gsl_vector_free(w); 
   gsl_vector_free(c); 
   gsl_matrix_free(cov); 

   return 0; 
} 

void VIS72_VI_cal::SetADCConfig(PinML pins, bool setdefault)
{
    if(setdefault)
    {
        // restore the PVm settings
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_SETTLING_DELAY, 
                VIS72::VI::PVM_SETTLING_DELAY_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_SETTLING_DELAY_VAL_WE);
       VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_MEASURE_CONFIG,
                VIS72::VI::PVM_MEASURE_CONFIG_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE );

        
        // restore the DPS ADC settings to default
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_SETTLING_DELAY, 
                VIS72::VI::DPS_SETTLING_DELAY_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_SETTLING_DELAY_DELAY_WE);
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_MEASURE_CONFIG, 
                VIS72::VI::DPS_MEASURE_CONFIG_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE);        
        
        // restore the PCL ADC settings to default
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_SETTLING_DELAY, 
                VIS72::VI::PCL_SETTLING_DELAY_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_SETTLING_DELAY_VAL_WE);
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_MEASURE_CONFIG, 
                VIS72::VI::PCL_MEASURE_CONFIG_DEFAULT | 
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE);        
    }
    else
    {
        // set the PVm settings
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_SETTLING_DELAY, 
                0x6 | 
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_SETTLING_DELAY_VAL_WE);
       VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_MEASURE_CONFIG,
                0x9 | 
                LTXC::PHX_VIS72::SEG1::HAWK::PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE );

        
        // set the DPS ADC settings
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_SETTLING_DELAY, 
                0xA | 
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_SETTLING_DELAY_DELAY_WE);
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_MEASURE_CONFIG, 
                0x7 | 
                LTXC::PHX_VIS72::SEG1::HAWK::DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE);        
        
        // set the PCL ADC settings
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_SETTLING_DELAY, 
                0xA | 
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_SETTLING_DELAY_VAL_WE);
        VI_DIAGS().RegWrite(
                pins,
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_MEASURE_CONFIG, 
                0x7 | 
                LTXC::PHX_VIS72::SEG1::HAWK::PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE);        
    }
} 
