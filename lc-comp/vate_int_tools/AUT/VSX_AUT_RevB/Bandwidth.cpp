//==============================================================================
// Bandwidth.cpp (User function)
//
//	void Bandwidth_user_init(test_function& func)
//	void Bandwidth(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Bandwidth.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Bandwidth_user_init(test_function& func)
{
	Bandwidth_params *ours;
	ours = (Bandwidth_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Bandwidth(test_function& func)
{

// The two lines below must be the first two in the function.
	Bandwidth_params *ours;
	ours = (Bandwidth_params *)func.params;
	int test_no = 10000;
	int i,k,Loop_Count = 0;
	double result_mV;

	msDouble meas_v_hf(pin.VSX1_F_A, 1);
	msDouble BW_Calc(pin.VSX1_F_A,1);	
	msBool	 vsx_status_a (pin.VSX1_F_A,1);	
	msDouble vh_array_1600(pin.VSX1_F_A,(int)(ours->Number_Samples+1)); 
	msDouble vh_array_800(pin.VSX1_F_A,(int)(ours->Number_Samples+1));
	msDouble vh_array_400(pin.VSX1_F_A,(int)(ours->Number_Samples+1));
	msDouble vh_array_meas(pin.VSX1_F_A,(int)(ours->Number_Samples+1)); 

	hw.VSX->initialize(alias.Slot_17_VSX);

	vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	k = 1; 
	for( Loop_Count = 1; Loop_Count <= 4; Loop_Count = Loop_Count++)
	{
	hw.vi->set_bandwidth(pin.VSX1_F_A, k*ours->Intial_BW); // set bandwidth
	hw.vi->force_v(pin.VSX1_F_A, ours->Inital_Force_V, ours->Final_Force_V);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A,vh_array_meas,0.0,ours->Final_Force_V); // dummy measurement
	hw.vi->force_v(pin.VSX1_F_A, ours->Final_Force_V, ours->Final_Force_V);
	hw.vi->measure_voltage(pin.VSX1_F_A,vh_array_meas,0.0e-6,ours->Final_Force_V);
	hw.vi->force_v(pin.VSX1_F_A, 0.0, ours->Final_Force_V);
	UF.Timer.Delay(ours->delay);
	k = 2*k; 
	UF.Timer.Delay(ours->delay*2);
	msDouble vl_detect_val(pin.VSX1_F_A);
	msDouble vh_detect_val(pin.VSX1_F_A);
	msDouble vl_detect_index(pin.VSX1_F_A);
	msDouble vh_detect_index(pin.VSX1_F_A);
	msInt	low_found(pin.VSX1_F_A);
	msInt	hi_found(pin.VSX1_F_A);
	int lfound = 0;
	int hfound = 0;
	
	for( i = 0 ; i <= ours->Number_Samples+1; i ++) 	
	{
		START_SERIALIZATION
			vh_array_meas.get_site_pin_sample_value(SiteI,pin.VSX1_F_A,i,&result_mV);
			low_found.get_site_pin_sample_value(SiteI,pin.VSX1_F_A,0,&lfound);
			hi_found.get_site_pin_sample_value(SiteI,pin.VSX1_F_A,0,&hfound);

			if ((result_mV >= ours->Inital_Force_V + ours->Final_Force_V*0.20) & (lfound == false)){
				vl_detect_val.set_site_value(SiteI,result_mV);
				vl_detect_index.set_site_value(SiteI,i);
				low_found.set_site_value(SiteI,true);
			}

			if ((result_mV >=ours->Final_Force_V*0.8) & (hfound == false)){
				vh_detect_val.set_site_value(SiteI,result_mV);
				vh_detect_index.set_site_value(SiteI,i);
				hi_found.set_site_value(SiteI,true);
			}			  
	
		  END_SERIALIZATION
	}
	
	BW_Calc = 2.2*(vh_detect_val - vl_detect_val)/(vh_detect_index-vl_detect_index)*5.0*1000;// time per sample , V Per S
	smartDatalog(BW_Calc, POWER_UNIT, Loop_Count, pin.VSX1_F_A) ;
	} //eot
	
    HVSX_EOT(pin_group.ALL_FA,pin_group.ALL_MA,pin_group.ALL_CBITS); // Sets PINS to 0V, Checks, Disconnects and Opens CBITS   		
}
