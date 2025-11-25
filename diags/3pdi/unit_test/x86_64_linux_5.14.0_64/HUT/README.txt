**************************************************************************
NOTE: This HUT is not intended to be part of the SQA regression Suite it
is present in the build to for debug purposes
**************************************************************************


This HUT should be run on DiamondX  tester.

For testing 3rd party ppmu and meter wrapper class methods
thctl instrument is chosen.
3 thctl diag test's is ported to this HUT and ppmu, meter original calls is 
replaced by wrapper calls.

1)
In "DC Force Current Cal" test
	those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		force
		close_relay_cal_bus
		gate_on
		gate_off
		open_relay_cal_bus
		measure_average

	meter wrapper class members are
		DVMPresent
		set_meter_config
		make_meter_measurement
		SetInputResistance
		GetInputResistance

2) In "DC Force Voltage Cal" test		
	those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		force
		close_relay_cal_bus
		gate_on
		gate_off

	meter wrapper class members are
		DVMPresent
		set_meter_config
		make_meter_measurement
		ConnectDVMVoltage
		DisconnectDVMVoltage
3)
In "Cal Bus Relay Test"	test	
	those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		measure
