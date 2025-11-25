// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved

#pragma once
#include "thor_driver/Thor/thor.h"




class HPRF_DI_RFChkEVM : public LTXC::DCVAPI::DcvTaskBase
{
    void InitParams(const utl_IPinML& pins);            // Used to initialize Task data

    void TaskSetup(const utl_IPinML&);                  // Hardware setup

    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task

    void TaskCleanup(const utl_IPinML& iPins);          // Cleanup hardware setup

    void UpdateCharParams(const utl_IPinML& iPins);     // Used to update Char parameters

    void CheckEVM(LTXC::ThorRF& THORRF);

    FloatS MeasureEvm(LTXC::ThorRF& THORRF, const ThorPortS& sourcePort, const ThorPortS& measurePort, FloatM1D& iDataM1D, FloatM1D& qDataM1D, FloatM1D& refDataM1D, double srcLevel, double msrLevel, double timeSkew, double phaseSkew, double amplitudeSkew, bool doPlot);

    BoolS ReadDataFile(FloatM1D& dataM1D, StringS const& dataFileNameS);

    void SkewIQ(FloatM1D const& i_ary, FloatM1D& q_ary, FloatM const& sample_rate, FloatM const& skew_seconds);

    void QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg);

};




