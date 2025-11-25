/*
 *    Copyright (c) Tektronix Inc, 1989, All Rights Reserved
 *    Copyright (c) 1991 Credence Systems Corp.
 *
 *    Initial Version 08-10-89
 */

#define	adifNewAdif() (Adif_ptr )calloc(1,sizeof(Adif))
#define	adifNewLabel(length) (char *)calloc(1,(length)+1)
#define	adifNewString(length) (char *)calloc(1,(length)+1)
#define	adifNewNumeric() (Numeric) calloc(1,sizeof(Num))
#define	adifNewCurve() (Curve_ptr) calloc(1,sizeof(Curve))
#define	adifNewData() (Data_ptr) calloc(1,sizeof(Data))
#define	adifNewDate() (Date_ptr) calloc(1,sizeof(Date))
#define	adifNewTime() (Time_ptr) calloc(1,sizeof(Time))
#define	adifNewDelta() (Delta_ptr) calloc(1,sizeof(Delta))
#define	adifNewDeltaDimension() (DeltaDimension_ptr) calloc(1,sizeof(DeltaDimension))
#define	adifNewDimension() (Dimension_ptr) calloc(1,sizeof(Dimension))
#define	adifNewDependent() (Dependent_ptr) calloc(1,sizeof(Dependent))
#define	adifNewIndependent() (Independent_ptr) calloc(1,sizeof(Independent))
#define	adifNewEncode() (Encode_ptr) calloc(1,sizeof(Encode))
#define	adifNewIdentify() (Identify_ptr) calloc(1,sizeof(Identify))
#define	adifNewLocation() (Location_ptr) calloc(1,sizeof(Location))
#define	adifNewMeasurements() (Measurements_ptr) calloc(1,sizeof(Measurements))
#define	adifNewNoteValue() (NoteValue_ptr) calloc(1,sizeof(NoteValue))
#define	adifNewOrder() (Order_ptr) calloc(1,sizeof(Order))
#define	adifNewPulse() (Pulse_ptr) calloc(1,sizeof(Pulse))
#define	adifNewRemark() (Remark_ptr) calloc(1,sizeof(Remark))
#define	adifNewSine() (Sine_ptr) calloc(1,sizeof(Sine))
#define	adifNewStatistics() (Statistics_ptr) calloc(1,sizeof(Statistics))
#define	adifNewStd() (Std_ptr) calloc(1,sizeof(Std))
#define	adifNewString32() (String32_ptr) calloc(1,sizeof(String32))
#define	adifNewTrace() (Trace_ptr) calloc(1,sizeof(Trace))
#define	adifNewValues() (Values_ptr) calloc(1,sizeof(Values))
#define	adifNewView() (View_ptr) calloc(1,sizeof(View))
