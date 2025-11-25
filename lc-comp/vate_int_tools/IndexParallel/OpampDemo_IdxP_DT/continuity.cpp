//==============================================================================
// continuity.cpp (User function)
//
//	void continuity_user_init(test_function& func)
//	void continuity(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "continuity.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void continuity_user_init(test_function& func)
{
	continuity_params *ours;
	ours = (continuity_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void continuity(test_function& func)
{
	// The two lines below must be the first two in the function.
	continuity_params *ours;
	ours = (continuity_params *)func.params;

	int				TNum		= 1;
	double			IRange		= 200e-6;
	double			SettleTime	= 5e-3;
	double			HoldTime	= 1e-3;

	msDouble		DUT_Out_V_pin1(pin.A_OP_LOAD_S);//op amp a out
	msDouble		DUT_Out_V_pin7(pin.B_OP_LOAD_S);//op amp b out
	msDouble		DUT_IN_V_pin2 (pin.B_OP_LOAD_S);//op amp a -
	msDouble		DUT_IN_V_pin3 (pin.A_OP_LOAD_S);//op amp a +
	msDouble		DUT_IN_V_pin5 (pin.A_OP_LOAD_S);//op amp b +
	msDouble		DUT_IN_V_pin6 (pin.B_OP_LOAD_S);//op amp b -

	//set dut supplies
	hw.vi->set_dc(pin.VPSN_F,0,VPSN_RNG);
	hw.vi->set_dc(pin.VPSP_F,0,1,100e-6,200e-6);
	hw.vi->set_dc(pin.VPSN_F,0,1,100e-6,200e-6);
	hw.vi->connect(pin_group.VPS_PINS);

	//set dut output pin
	hw.vi->clear_alarm_status(pin_group.OP_LOAD);//dvi13
	hw.vi->set_dc(pin.A_OP_LOAD_F,0,1e-6);
	hw.vi->set_dc(pin.B_OP_LOAD_F,0,1e-6);
	hw.vi->connect(pin_group.OP_LOAD);//dvi13

	////////////////////////////////////////////////////////
	//LM358 Op Amp A output pin 1////////////////////
	////////////////////////////////////////////////////////
	hw.relay->close(pin.A_OP_LOAD_CON_F);			//mux1_1 dvi13F
	hw.relay->close(pin.A_OUT_CON_F);				//mux1_4 dvi13F -> op amp pin1
	hw.vi->set_dc(pin_group.OP_LOAD, -2.0, 2.0,  100e-6, IRange);//dvi13
	UF.Timer.Delay(SettleTime);

	hw.vi->measure_voltage(pin.A_OP_LOAD_S, DUT_Out_V_pin1, HoldTime);//dvi13
	
	hw.vi->set_dc(pin_group.OP_LOAD, 0.0, 1.0,  1.0e-6, IRange);//dvi13
	hw.relay->open(pin.A_OP_LOAD_CON_F);			//mux1_1 dvi13F
	hw.relay->open(pin.A_OUT_CON_F);				//mux1_4 op amp pin1
	smartDatalog(DUT_Out_V_pin1, POWER_UNIT, TNum++, pin.A_OP_LOAD_S, DATALOG_AVG);
	
	////////////////////////////////////////////////////////
	//LM358 Op Amp B output pin 7////////////////////
	////////////////////////////////////////////////////////
	hw.relay->close(pin.B_OP_LOAD_CON_F);			//mux3_1 dvi13F
	hw.relay->close(pin.B_OUT_CON_F);				//mux3_4 dvi13F -> op amp pin7
	hw.vi->set_dc(pin_group.OP_LOAD, -2.0, 2.0,  100e-6, IRange);//dvi13
	UF.Timer.Delay(SettleTime);

	hw.vi->measure_voltage(pin.B_OP_LOAD_S, DUT_Out_V_pin7, HoldTime);//dvi13

	hw.vi->set_dc(pin_group.OP_LOAD, 0.0, 1.0,  1.0e-6, IRange);//dvi13
	hw.relay->open(pin.B_OP_LOAD_CON_F);			//mux3_1
	hw.relay->open(pin.B_OUT_CON_F);				//mux3_4
	smartDatalog(DUT_Out_V_pin7, POWER_UNIT, TNum++, pin.B_OP_LOAD_S, DATALOG_AVG);

	////////////////////////////////////////////////////////
	//LM358 Op Amp A POS & NEG input pins 3 & 2//////
	////////////////////////////////////////////////////////
	//DUT POS 
	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->close_relay(alias.OAL1, OAL_DUT_POS_OUT);
			hw.MUX->close_relay(alias.MUX,  MUX_BANK_1_2);	//dvi13_s -> op amp a + (dvi13s->mux_bank_1_2->mux1_1->OAL8_DUT_POS_OUT)
		}else{
			hw.OAL->close_relay(alias.OAL2, OAL_DUT_POS_OUT);
			hw.MUX->close_relay(alias.MUX2, MUX_BANK_1_2);	//dvi13_s -> op amp a + 
		}
	END_SITE_LOOP

	hw.relay->close(pin.A_OP_LOAD_CON_F);			//mux1_1 op amp a + (dvi13F->mux1_1)
	hw.relay->close(pin.A_INP_CON_F);				//mux1_2 op amp a + (dvi13F->mux1_1->mux1_2->OAL8_DUT_POS_OUT)
	hw.relay->close(pin.A_OP_LOAD_CON_S);			//mux2_1 op amp a + (dvi13S->mux2_1)
	hw.vi->set_dc(pin.A_OP_LOAD_F, -2.0, 2.0,  40e-6, IRange);//op amp a +
	
	//DUT NEG
	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->close_relay(alias.OAL1, OAL_DUT_NEG_OUT);
			hw.MUX->close_relay(alias.MUX,   MUX_BANK_3_4);	//dvi13_s -> op amp a - (dvi13s->mux_bank_1_2->mux1_1->OAL8_DUT_POS_OUT)
		}else{
			hw.OAL->close_relay(alias.OAL2, OAL_DUT_NEG_OUT);
			hw.MUX->close_relay(alias.MUX2,  MUX_BANK_3_4);	//dvi13_s -> op amp a - (dvi13s->mux_bank_1_2->mux1_1->OAL8_DUT_POS_OUT)
		}
	END_SITE_LOOP

	hw.relay->close(pin.B_OP_LOAD_CON_F);			//mux3_1 op amp a - (dvi13F->mux3_1)
	hw.relay->close(pin.A_INN_CON_F);				//mux3_2 op amp a - (dvi13F->mux3_1->mux3_2->OAL8_DUT_NEG_OUT)
	hw.relay->close(pin.B_OP_LOAD_CON_S);			//mux4_1 op amp a -
	hw.vi->set_dc(pin.B_OP_LOAD_F, -2.0, 2.0,  40e-6, IRange);//op amp a -

	UF.Timer.Delay(SettleTime);

	hw.vi->measure_voltage(pin.A_OP_LOAD_S, DUT_IN_V_pin3, HoldTime);//op amp a +
	hw.vi->measure_voltage(pin.B_OP_LOAD_S, DUT_IN_V_pin2, HoldTime);//op amp a -

	smartDatalog(DUT_IN_V_pin3, POWER_UNIT, TNum++, pin.A_OP_LOAD_S, DATALOG_AVG);
	smartDatalog(DUT_IN_V_pin2, POWER_UNIT, TNum++, pin.B_OP_LOAD_S, DATALOG_AVG);

	//REMOVE DUT POS  
	//REMOVE DUT NEG
	hw.vi->set_dc(pin_group.OP_LOAD, 0.0, 1.0,  40e-6, IRange);//dvi13
	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->open_relay(alias.OAL1, OAL_DUT_POS_OUT);
			hw.OAL->open_relay(alias.OAL1, OAL_DUT_NEG_OUT);
		}else{
			hw.OAL->open_relay(alias.OAL2, OAL_DUT_POS_OUT);
			hw.OAL->open_relay(alias.OAL2, OAL_DUT_NEG_OUT);
		}
	END_SITE_LOOP

	hw.relay->open(pin.A_INP_CON_F);				//mux1_2 op amp a
	hw.relay->open(pin.A_INN_CON_F);				//mux3_2 op amp b

	////////////////////////////////////////////////////////
	//LM358 Op Amp B POS & NEG input pins 5 & 6//////
	////////////////////////////////////////////////////////
	//DUT POS 
	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->close_relay(alias.OAL1, OAL_CH1_POS_OUT);
		}else{
			hw.OAL->close_relay(alias.OAL2, OAL_CH1_POS_OUT);
		}
	END_SITE_LOOP
	hw.relay->close(pin.B_INP_CON_F);				//mux1_3 op amp b + (dvi13F->mux1_3)
	hw.vi->set_dc(pin.A_OP_LOAD_F, -2.0, 2.0,  40e-6, IRange);//op amp b +
	
	//DUT NEG 
	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->close_relay(alias.OAL1, OAL_CH1_NEG_OUT);
		}else{
			hw.OAL->close_relay(alias.OAL2, OAL_CH1_NEG_OUT);
		}
	END_SITE_LOOP
	hw.relay->close(pin.B_INN_CON_F);				//mux3_3 op amp b -		(dvi13F->mux3_1->mux3_3->OAL8_CH1_NEG_OUT)
	hw.vi->set_dc(pin.B_OP_LOAD_F, -2.0, 2.0,  40e-6, IRange);//op amp b -
	UF.Timer.Delay(SettleTime);

	hw.vi->measure_voltage(pin.A_OP_LOAD_S, DUT_IN_V_pin5, HoldTime);//op amp b +
	hw.vi->measure_voltage(pin.B_OP_LOAD_S, DUT_IN_V_pin6, HoldTime);//op amp b -

	smartDatalog(DUT_IN_V_pin5, POWER_UNIT, TNum++, pin.A_OP_LOAD_S, DATALOG_AVG);
	smartDatalog(DUT_IN_V_pin6, POWER_UNIT, TNum++, pin.B_OP_LOAD_S, DATALOG_AVG);

	//wrap it up
	hw.vi->set_dc(pin_group.OP_LOAD, 0.0, 1.0,  40e-6, IRange);//dvi13

	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->open_relay(alias.OAL1, OAL_CH1_POS_OUT);
			hw.MUX->open_relay(alias.MUX,  MUX_BANK_1_2);	//dvi13_s -> op amp b + 
		}else{
			hw.OAL->open_relay(alias.OAL2, OAL_CH1_POS_OUT);
			hw.MUX->open_relay(alias.MUX2, MUX_BANK_1_2);	//dvi13_s -> op amp b + 
		}
	END_SITE_LOOP

	hw.relay->open(pin.B_INP_CON_F);				//mux1_3 op amp b +
	hw.relay->open(pin.A_OP_LOAD_CON_F);			//mux1_1 op amp b +
	hw.relay->open(pin.A_OP_LOAD_CON_S);			//mux2_1 op amp b +

	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->open_relay(alias.OAL1, OAL_CH1_NEG_OUT);
			hw.MUX->open_relay(alias.MUX,  MUX_BANK_3_4);	//dvi13_s -> op amp b -
		}else{
			hw.OAL->open_relay(alias.OAL2, OAL_CH1_NEG_OUT);
			hw.MUX->open_relay(alias.MUX2, MUX_BANK_3_4);	//dvi13_s -> op amp b -
		}
	END_SITE_LOOP

	hw.relay->open(pin.B_INN_CON_F);				//mux3_3 op amp b -
	hw.relay->open(pin.B_OP_LOAD_CON_F);			//mux3_1 op amp b -
	hw.relay->open(pin.B_OP_LOAD_CON_S);			//mux4_1 op amp b -

	hw.vi->set_dc(pin_group.OP_LOAD, 0.0, 1.0,  1.0e-6, IRange);//dvi13
	hw.vi->disconnect(pin_group.OP_LOAD);

	//Power Down DUT  
	hw.vi->set_dc(pin.VPSP_F, 0.0, VPSP_RNG);//dut pos supply volt & curr
	hw.vi->set_dc(pin.VPSN_F, 0.0, VPSN_RNG);//dut neg supply volt & curr
	hw.vi->disconnect(pin_group.VPS_PINS);
	UF.Timer.Delay(1e-3);
}
