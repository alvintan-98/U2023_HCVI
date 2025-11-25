// ***************************************************************************** 
// UTLTmuSupport.cpp- implements the constructors for TMU property support.
// Created by Niraj Rangwala - Nov 1, 2017
//// ***************************************************************************** 
#include <dev/UTLTmuSupport.h>
#include "ExternalVarSupport.h"

using namespace UTL;

// ---------------------------------------------------------------------------

UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT::UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task,  const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, FloatM1D& iResultsM1D) :
    Task(task), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), DelayDirection(UTL_VOID), ResultsM1D(iResultsM1D)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(ResultsM1D);
}

UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT::UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task,  const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, const TMUDelayDirectionS& iDirection, FloatM1D& iResultsM1D) :
    Task(task), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), DelayDirection(iDirection), ResultsM1D(iResultsM1D)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(ResultsM1D);
}

// ---------------------------------------------------------------------------

UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT::UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, FloatM2D& iResultsM2D) :
    Task(task), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), DelayDirection(UTL_VOID), ResultsM2D(iResultsM2D)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(ResultsM2D);
}

UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT::UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, const TMUDelayDirectionS& iDirection, FloatM2D& iResultsM2D) :
    Task(task), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), DelayDirection(iDirection), ResultsM2D(iResultsM2D)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(ResultsM2D);
}

// ---------------------------------------------------------------------------

UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT::UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform) :
    Task(task), DataSampleRate(iDataSampleRate), Waveform(iWaveform)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(Waveform);
}

// ---------------------------------------------------------------------------

UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT::UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform) :
    Task(task), DataSampleRate(iDataSampleRate), Waveform(iWaveform)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(Waveform);
}

// ---------------------------------------------------------------------------

UTL_TMU_PATH_DELAY_STRUCT::UTL_TMU_PATH_DELAY_STRUCT (const UTL::StringS& path, UTL::FloatM1D& rValue):
    Path(path), RValue(rValue)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(RValue);
}

// ---------------------------------------------------------------------------
