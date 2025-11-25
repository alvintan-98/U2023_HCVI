//==============================================================================
// LL_write_read_pattern_data.cpp (User function)
//
//	void LL_write_read_pattern_data_user_init(test_function& func)
//	void LL_write_read_pattern_data(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "LL_write_read_pattern_data.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void LL_write_read_pattern_data_user_init(test_function& func)
{
	LL_write_read_pattern_data_params *ours;
	ours = (LL_write_read_pattern_data_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void LL_write_read_pattern_data(test_function& func)
{
	// The two lines below must be the first two in the function.
	LL_write_read_pattern_data_params *ours;
	ours = (LL_write_read_pattern_data_params *)func.params;
///1.write test data "data=address",
////2. Read test data,
////3. Ensure that read data is the same as the loaded 
	bool is_ok = true;
	int ACS_OUT_PIN = pin.ACS_OUT;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
//1.write test data "data=address"
	 for(WORD address =0; address < ACS_MAX_BUFFER_SIZE; address++)
	 {
		 hw.ACS->write_pattern_data(alias.ACS_5,address,1,&address);
		 hw.ACS->write_pattern_data(alias.ACS_15,address,1,&address);

	 }
	 int site_count =0;
	UF.Site.GetSiteCount(site_count);
//2. Read test data,
	 for(WORD address =0; address < ACS_MAX_BUFFER_SIZE; address++)
	 {
		 WORD data5 =0;
		 WORD data6 =0;
		 hw.ACS->read_pattern_data(alias.ACS_5,address,1,&data5);
		 hw.ACS->read_pattern_data(alias.ACS_15,address,1,&data6);
//////3. Ensure that read data is the same as the loaded 
		 for (int site = 1; site <= site_count; site++)
		 {
			 WORD data =0;
			 if (UF.Site.IsSiteActive(site))
			 {
				 if (site == 1)
					 data = data5;
				 else
					 data = data6;
				 is_ok = true;
				 if((address) != data)//&0xfff
					 is_ok = false;
				 simpleDatalog((unsigned short)is_ok,POWER_UNIT,1,site);
			 }

		 }
	 }
}
