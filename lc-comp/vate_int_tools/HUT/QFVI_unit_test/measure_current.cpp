//==============================================================================
// measure_current.cpp (User function)
//
//	void measure_current_user_init(test_function& func)
//	void measure_current(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_current.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_current_user_init(test_function& func)
{
	measure_current_params *ours;
	ours = (measure_current_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_current(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_current_params *ours;
	ours = (measure_current_params *)func.params;

	hw.vi->disable_alarm_checking();
   hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	msDouble meas1(pin.sense_h);
	msDouble force_volt_smart(pin.force_h);
	msDouble force_current_smart(pin.force_h);
	double meas_pulse_holdoff = 0.01;
	double clearance = 0.25;
	double current_ranges[7]= {5e-6,5e-5,5e-4,5e-3,0.05,0.5,5};
	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	t_UNITS scale = POWER_UNIT;
	for (int meas_I_range =0; meas_I_range < 7; meas_I_range++)
	{
		int test_number = meas_I_range+1;

		force_volt_smart= 60;
		hw.vi->set_dc(pin.force_h,60,60,current_ranges[meas_I_range],current_ranges[meas_I_range]);
		hw.vi->measure_current(pin.sense_h, meas1, meas_pulse_holdoff,current_ranges[meas_I_range]);
		for(int site =1; site < 5; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,site,1,current_ranges[meas_I_range]*(1- clearance),current_ranges[meas_I_range]*(1+ clearance));
				switch (test_number)
				{
				case 1:  
				case 2: 
				case 3: UF.DataLog.SetSubtestLimitScale(test_number,site,POWER_MICRO); scale = POWER_MICRO; break;
				case 4: 
				case 5: UF.DataLog.SetSubtestLimitScale(test_number,site,POWER_MILLI);scale = POWER_MILLI; break;
				case 6: 
				case 7: 
					UF.DataLog.SetSubtestLimitScale(test_number,site,POWER_MILLI);
					scale = POWER_MILLI;
					UF.DataLog.SetSubtestLimitMinMaxDouble(test_number,site,1,5e-2*(1- clearance - 0.1),5e-2*(1+ clearance + 0.1));
					break;
				}
			}
		}

		smartDatalog(meas1, scale,test_number, pin.sense_h);
	}

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
}
