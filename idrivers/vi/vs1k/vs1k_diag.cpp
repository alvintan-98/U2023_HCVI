//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// vs1k_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-10-20 hbenson
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
//#include "VI.h"
//#include "vi_driver.h"
#include "vs1k.h"
#include "vs1kcaldata.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hardware object pointer

static VS1K_HARDWARE *VS1Khdw()
{
	static VS1K_HARDWARE *instance = new VS1K_HARDWARE();

	return instance;
}

// cal object
extern VS1K_CALDATA *VS1KCalData;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_BULK_SUPPLY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_BULK_SUPPLY : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_BULK_SUPPLY(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_BULK_SUPPLY_STRUCT& st = (const UTL_VI_BULK_SUPPLY_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {

                case UTL_VI_BULK_SUPPLY_SET_TASK:
                    st.Status = VS1Khdw()->SetBulk(st.Slot, st.Vprog, st.Iprog);
					break;
	
                case UTL_VI_BULK_SUPPLY_POWER_TASK:
                    VS1Khdw()->PowerBulk(st.Slot, st.Power);
					break;
	
                case UTL_VI_BULK_SUPPLY_MEASURE_TASK:
                    VS1Khdw()->MeasureBulk(st.Slot, (double&)st.Vprog, (double&)st.Iprog, (double&)st.Vmon, (double&)st.Imon, (double&)st.Reference);
					break;
	
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_ISINK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_ISINK : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_ISINK(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CAL_ISINK_STRUCT& st = (const UTL_VI_CAL_ISINK_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {

                case UTL_VI_CAL_ISINK_SET_TASK:
                    st.Status = VS1Khdw()->SetCalISink(st.Slot, st.Value, st.Range);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CHANNEL_DAC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CHANNEL_DAC : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CHANNEL_DAC(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CHANNEL_DAC_STRUCT& st = (const UTL_VI_CHANNEL_DAC_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {

                case UTL_VI_CHANNEL_DAC_READ_RAW_TASK:
                    st.RawValue = VS1Khdw()->ReadChannelDACRaw(st.Slot, st.Channel, st.ISinkDAC);
					break;
	
                case UTL_VI_CHANNEL_DAC_WRITE_TASK:
                    st.Status = VS1Khdw()->WriteChannelDAC(st.Slot, st.Channel, st.ISinkDAC, st.Value, st.Range);
					break;
	
                case UTL_VI_CHANNEL_DAC_WRITE_RAW_TASK:
                    st.Status = VS1Khdw()->WriteChannelDACRaw(st.Slot, st.Channel, st.ISinkDAC, st.RawValue);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_DEBUG : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_DEBUG(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_DEBUG_STRUCT& st = (const UTL_VI_DEBUG_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_DEBUG_SET_TASK:
                    VS1Khdw()->Debug(st.Value, st.On);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_REGISTER(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_REGISTER_STRUCT& st = (const UTL_VI_REGISTER_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_REGISTER_WRITE_TASK:
                    VS1Khdw()->WriteReg(st.Slot, st.Channel, st.Address, st.Value);
					break;
	
                case UTL_VI_REGISTER_READ_TASK:
					st.Value = VS1Khdw()->ReadReg(st.Slot, st.Channel, st.Address);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_RESET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_RESET : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_RESET(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_RESET_STRUCT& st = (const UTL_VI_RESET_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_RESET_SLOT_TASK:
                    VS1Khdw()->ResetSlot(st.Slot, st.ProgramISink, st.ISinkOn);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_SERIAL_NUM
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_SERIAL_NUM : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_SERIAL_NUM(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_SERIAL_NUM_STRUCT& st = (const UTL_VI_SERIAL_NUM_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_SERIAL_NUM_READ_TASK:
                    st.SerialNum = (StringS)(VS1K_DRIVER::GetSerialNumber(st.Slot).c_str());
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_TEMPERATURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_TEMPERATURE : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_TEMPERATURE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_TEMPERATURE_STRUCT& st = (const UTL_VI_TEMPERATURE_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_TEMPERATURE_INIT_SENSORS_TASK:
                    st.Status = VS1Khdw()->InitTemperatureSensors(st.Slot, st.Tmin, st.Tmax);
					break;
	
                case UTL_VI_TEMPERATURE_SET_ALARM_TEMP_TASK:
                    VS1Khdw()->SetAlarmTemperature(st.Slot, st.Channel, st.Tmin, st.Tmax);
					break;
	
                case UTL_VI_TEMPERATURE_READ_BOARD_TEMP_TASK:
                    // Channel = 0 returns board temperature
                    st.Temperature = VS1Khdw()->ReadTemperature(st.Slot, 0);
					break;
	
                case UTL_VI_TEMPERATURE_READ_CHANNEL_TEMP_TASK:
                    st.Temperature = VS1Khdw()->ReadTemperature(st.Slot, st.Channel);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_VOLTMETER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_VOLTMETER : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_VOLTMETER(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_VOLTMETER_STRUCT& st = (const UTL_VI_VOLTMETER_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_VOLTMETER_CONNECT_INTERNAL_TASK:
                    VS1Khdw()->ConnectVMInternal(st.Slot, st.Channel, st.PosInput, st.NegInput);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_VFORCE_CHANNEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_VFORCE_CHANNEL : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_VFORCE_CHANNEL(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_FORCEV_CHANNEL_STRUCT& st = (const UTL_VI_FORCEV_CHANNEL_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_FORCEV_CHANNEL_TASK:
                    VS1Khdw()->ForceV(st.Slot, st.Channel, st.Vforce, st.Vrange);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_COMPENSATION_CHANNEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_COMPENSATION_CHANNEL : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_COMPENSATION_CHANNEL(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_COMPENSATION_CHANNEL_STRUCT& st = (const UTL_VI_COMPENSATION_CHANNEL_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_COMPENSATION_CHANNEL_TASK:
                    VS1Khdw()->SetCompensation(st.Slot, st.Channel, st.CompType);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_BANDWIDTH_CHANNEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_BANDWIDTH_CHANNEL : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_BANDWIDTH_CHANNEL(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_BANDWIDTH_CHANNEL_STRUCT& st = (const UTL_VI_BANDWIDTH_CHANNEL_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_BANDWIDTH_CHANNEL_TASK:
                    VS1Khdw()->SetBandwidth(st.Slot, st.Channel, st.Bandwidth);
					break;
	
			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_ENERGY_THRESHOLD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_MEASURE_ENERGY_SETUP : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_MEASURE_ENERGY_SETUP(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_MEASURE_ENERGY_SETUP_STRUCT& st = (const UTL_VI_MEASURE_ENERGY_SETUP_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_ENERGY_THRESHOLD_TASK:
                    st.Status = VS1Khdw()->SetEnergyThreshold(st.Slot, st.Threshold);
                    break;

                case UTL_VI_WAIT_FOR_ENERGY_TASK:
                    st.Timedout = VS1Khdw()->WaitForEnergy(st.Slot, st.Channel, st.Timeout);
                    break;

                case UTL_VI_READ_ENERGY_LEVEL_TASK:
                    st.Level = VS1Khdw()->ReadEnergyLevel(st.Slot, st.Channel);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_MEASURE_SETUP_CHANNEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_MEASURE_SETUP_CHANNEL : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_MEASURE_SETUP_CHANNEL(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT& st = (const UTL_VI_MEASURE_SETUP_CHANNEL_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_MEASURE_FILTER_CHANNEL_TASK:
                    if (st.Slot == UTL_VOID)
                    {
                        const unsigned *slots, *channels, *dummy;
                        st.Slots.GetPointers(slots, dummy);
                        st.Channels.GetPointers(channels, dummy);
                        VS1Khdw()->SetMeasureFilter(slots, channels, st.Channels.GetSize(), st.Filter);  
                    }
                    else
                        VS1Khdw()->SetMeasureFilter(st.Slot, st.Channel, st.Filter);
                    break;

                case UTL_VI_MEASURE_VOLTAGE_CHANNEL_TASK:
                    VS1Khdw()->SetMeasureV(st.Slot, st.Channel, st.Range, st.Samples);
                    break;

                case UTL_VI_MEASURE_CURRENT_CHANNEL_TASK:
                    VS1Khdw()->SetMeasureI(st.Slot, st.Channel, st.Range, st.Samples);
                    break;

                case UTL_VI_MEASURE_START_CHANNEL_TASK:
                    if (st.Slot == UTL_VOID)
                    {
                        const unsigned *slots, *channels, *samplesArray, *dummy;
                        st.Slots.GetPointers(slots, dummy);
                        st.Channels.GetPointers(channels, dummy);
                        st.SamplesArray.GetPointers(samplesArray, dummy);
                        VS1Khdw()->StartMeasure(slots, channels, samplesArray, st.Channels.GetSize(), st.MeasType);  
                    }
                    else
                        VS1Khdw()->StartMeasure1(st.Slot, st.Channel, st.Samples, st.MeasType);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_WAIT_FOR_MEASURE_DONE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_WAIT_FOR_MEASURE_DONE : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_WAIT_FOR_MEASURE_DONE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT& st = (const UTL_VI_WAIT_FOR_MEASURE_DONE_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_WAIT_FOR_MEASURE_DONE_TASK:
                    if (st.Slot == UTL_VOID)
                    {
                        const unsigned *slots, *channels, *dummy;
                        st.Slots.GetPointers(slots, dummy);
                        st.Channels.GetPointers(channels, dummy);
                        st.Timedout = VS1Khdw()->WaitForMeasureDone(slots, channels, st.Channels.GetSize(), st.MeasType, st.Timeout);  
                    }
                    else
                        st.Timedout = VS1Khdw()->WaitForMeasureDone(st.Slot, st.Channel, st.MeasType, st.Timeout);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_READ_MEASURE_CHANNEL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_READ_MEASURE_CHANNEL : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_READ_MEASURE_CHANNEL(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_READ_MEASURE_CHANNEL_STRUCT& st = (const UTL_VI_READ_MEASURE_CHANNEL_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_READ_MEASURE_AVERAGE_CHANNEL_TASK:
                    st.Value = VS1Khdw()->ReadMeasureAverage(st.Slot, st.Channel, st.MeasType, st.Samples, st.Range);
                    break;

                case UTL_VI_READ_MEASURE_SAMPLES_CHANNEL_TASK:
                    const unsigned int arraySize = st.Samples;
                    st.Data.Resize(arraySize);
                    double data[arraySize];
                    VS1Khdw()->ReadMeasureSamples(st.Slot, st.Channel, st.MeasType, st.Samples, st.Range, data);
                    for(unsigned int idx = 0; idx < arraySize; idx++)
                    {
                        st.Data[idx] = data[idx];
                    }
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_VOLTAGE_ALARMS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_VOLTAGE_ALARMS : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_VOLTAGE_ALARMS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_VOLTAGE_ALARMS_STRUCT& st = (const UTL_VI_VOLTAGE_ALARMS_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_VOLTAGE_ALARMS_TASK:
                    st.OverUnderStatus = VS1Khdw()->ReadMeasureVoltageAlarms(st.Slot);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_INITIALIZE_SLOT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_INITIALIZE_SLOT : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_INITIALIZE_SLOT(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_INITIALIZE_SLOT_STRUCT& st = (const UTL_VI_INITIALIZE_SLOT_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_INITIALIZE_SLOT_TASK:
                    st.Status = VS1Khdw()->Initialize(st.Slot);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_SET_FACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_SET_FACTORS : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_SET_FACTORS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_SET_CAL_FACTORS_STRUCT& st = (const UTL_VI_SET_CAL_FACTORS_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_SET_CAL_FORCE_VOLTAGE_TASK:
                    {
                        const unsigned int fvArraySize = VS1K_NUM_CHANNELS * VS1K_NUM_FV_RANGES;
                        if(st.GainsFV.GetSize() == fvArraySize && st.OffsetsFV.GetSize() == fvArraySize)
                        {
                            const double *fvgain, *fvoffset, *dummy;
                            st.GainsFV.GetPointers(fvgain, dummy);
                            st.OffsetsFV.GetPointers(fvoffset, dummy);
                            VS1KCalData->SetFV(st.Slot, fvgain, fvoffset); 
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid array size", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                            return;
                        }
                    }
                    break;

                case UTL_VI_SET_CAL_MEASURE_VOLTAGE_TASK:
                    {
                        const unsigned int mvArraySize = VS1K_NUM_CHANNELS * VS1K_NUM_MV_RANGES;
                        if(st.GainspMV.GetSize() == mvArraySize && st.OffsetspMV.GetSize() == mvArraySize && st.GainsmMV.GetSize() == mvArraySize && st.OffsetsmMV.GetSize() == mvArraySize)
                        {
                            const double *mvgainp, *mvoffsetp, *mvgainm, *mvoffsetm, *dummy;
                            st.GainspMV.GetPointers(mvgainp, dummy);
                            st.OffsetspMV.GetPointers(mvoffsetp, dummy);
                            st.GainsmMV.GetPointers(mvgainm, dummy);
                            st.OffsetsmMV.GetPointers(mvoffsetm, dummy);
                            VS1KCalData->SetMV(st.Slot, mvgainp, mvoffsetp, mvgainm, mvoffsetm); 
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid array size", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                            return;
                        }
                    }
                    break;

                case UTL_VI_SET_CAL_MEASURE_CURRENT_TASK:
                    {
                        const unsigned int miArraySize = VS1K_NUM_CHANNELS * VS1K_NUM_MI_RANGES;
                        if(st.GainsMI.GetSize() == miArraySize && st.OffsetsMI.GetSize() == miArraySize)
                        {
                            const double *migain, *mioffset, *dummy;
                            st.GainsMI.GetPointers(migain, dummy);
                            st.OffsetsMI.GetPointers(mioffset, dummy);
                            VS1KCalData->SetMI(st.Slot, migain, mioffset);
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid array size", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                            return;
                        }
                    }
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_VALID
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_VALID : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_VALID(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CAL_VALID_STRUCT& st = (const UTL_VI_CAL_VALID_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_SET_CAL_VALID_FV_TASK:
                    VS1KCalData->SetValidFV(st.Slot, st.Valid);
                    break;

                case UTL_VI_GET_CAL_VALID_FV_TASK:
                    st.Status = VS1KCalData->GetValidFV(st.Slot);
                    break;

                case UTL_VI_SET_CAL_VALID_MV_TASK:
                    VS1KCalData->SetValidMV(st.Slot, st.Valid);
                    break;

                case UTL_VI_GET_CAL_VALID_MV_TASK:
                    st.Status = VS1KCalData->GetValidMV(st.Slot);
                    break;

                case UTL_VI_SET_CAL_VALID_MI_TASK:
                    VS1KCalData->SetValidMI(st.Slot, st.Valid);
                    break;

                case UTL_VI_GET_CAL_VALID_MI_TASK:
                    st.Status = VS1KCalData->GetValidMI(st.Slot);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_IDENTITY_NUM
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_IDENTITY_NUM : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_IDENTITY_NUM(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CAL_IDENTITY_NUM_STRUCT& st = (const UTL_VI_CAL_IDENTITY_NUM_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_SET_CAL_PART_NUM_TASK:
                    VS1KCalData->SetPartNumber(st.Slot, (const char*)st.SetNumString);
                    break;

                case UTL_VI_GET_CAL_PART_NUM_TASK:
                    st.GetNumString = (StringS)(VS1KCalData->GetPartNumber(st.Slot).c_str());
                    break;

                case UTL_VI_SET_CAL_SERIAL_NUM_TASK:
                    VS1KCalData->SetSerialNumber(st.Slot, (const char*)st.SetNumString);
                    break;

                case UTL_VI_GET_CAL_SERIAL_NUM_TASK:
                    st.GetNumString = (StringS)(VS1KCalData->GetSerialNumber(st.Slot).c_str());
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_APPLY_FACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_APPLY_FACTORS : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_APPLY_FACTORS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_APPLY_CAL_FACTORS_STRUCT& st = (const UTL_VI_APPLY_CAL_FACTORS_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_APPLY_CAL_FORCE_VOLTAGE_TASK:
                    st.CalValue = VS1KCalData->ApplyCalFactorsFV(st.Slot, st.Channel, st.Value, st.Range);
                    break;

                case UTL_VI_APPLY_CAL_MEASURE_VOLTAGE_TASK:
                    st.CalValue = VS1KCalData->ApplyCalFactorsMV(st.Slot, st.Channel, st.IsSenseP, st.Value, st.Range);
                    break;

                case UTL_VI_APPLY_CAL_MEASURE_CURRENT_TASK:
                    st.CalValue = VS1KCalData->ApplyCalFactorsMI(st.Slot, st.Channel, st.Value, st.Range);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_CAL_FILE_READ_WRITE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_FILE_READ_WRITE : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_FILE_READ_WRITE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CAL_FILE_READ_WRITE_STRUCT& st = (const UTL_VI_CAL_FILE_READ_WRITE_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_CAL_FILE_READ_TASK:
                    st.Status = VS1KCalData->ReadCalFile(st.Slot);
                    break;

                case UTL_VI_CAL_FILE_WRITE_TASK:
                    st.Status = VS1KCalData->WriteCalFile(st.Slot);
                    break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_PR_TEMPERATURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class VS1K_PR_CAL_TEMPERATURE : public UTL_PROPERTY_STRUCT
{
    public:
	
        // constructor
        VS1K_PR_CAL_TEMPERATURE(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
            UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
            //			if (VS1KDebugActive) VS1K_DEBUG("UTL_VS1K_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_VI_CAL_TEMPERATURE_STRUCT& st = (const UTL_VI_CAL_TEMPERATURE_STRUCT&)value;
            
			// check task
			switch (st.Task)
            {
                case UTL_VI_SET_CAL_TEMPERATURE_BOARD_TASK:
                    VS1KCalData->SetBoardTemperature(st.Slot, st.SetTemperature);
					break;
	
                case UTL_VI_GET_CAL_TEMPERATURE_BOARD_TASK:
                    st.GetTemperature = VS1KCalData->GetBoardTemperature(st.Slot);
					break;
	
                case UTL_VI_SET_CAL_TEMPERATURE_CHANNEL_TASK:
                    VS1KCalData->SetChannelTemperature(st.Slot, st.Channel, st.SetTemperature);
					break;
	
                case UTL_VI_GET_CAL_TEMPERATURE_CHANNEL_TASK:
                    st.GetTemperature = VS1KCalData->GetChannelTemperature(st.Slot, st.Channel);
					break;

			// debug
            //            if (VS1KDebugActive) VS1K_DEBUG();
            }  // switch
        }  //Write
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VS1K_DRIVER::RegisterDiagProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void VS1K_DRIVER::RegisterDiagProperties (int maxChannels)
{
	// debug
    //	if (VS1KDebugActive) VS1K_DEBUG("RegisterDiagProperties()");

	// register properties
    RegisterProperty (new VS1K_PR_INITIALIZE_SLOT           (VI_PR_INITIALIZE_SLOT,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_BULK_SUPPLY               (VI_PR_BULK_SUPPLY,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_CAL_ISINK                 (VI_PR_CAL_ISINK,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_CHANNEL_DAC               (VI_PR_CHANNEL_DAC,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_DEBUG                     (VI_PR_DEBUG,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_REGISTER                  (VI_PR_REGISTER,                (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_RESET                     (VI_PR_RESET,                   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_SERIAL_NUM                (VI_PR_SERIAL_NUM,              (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_TEMPERATURE               (VI_PR_TEMPERATURE,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
                                                            
    RegisterProperty (new VS1K_PR_VOLTMETER                 (VI_PR_VOLTMETER,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_VFORCE_CHANNEL            (VI_PR_VFORCE_CHANNEL,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_COMPENSATION_CHANNEL      (VI_PR_COMPENSATION_CHANNEL,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_BANDWIDTH_CHANNEL         (VI_PR_BANDWIDTH_CHANNEL,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_MEASURE_ENERGY_SETUP      (VI_PR_MEASURE_ENERGY_SETUP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_MEASURE_SETUP_CHANNEL     (VI_PR_MEASURE_SETUP_CHANNEL,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_WAIT_FOR_MEASURE_DONE     (VI_PR_WAIT_FOR_MEASURE_DONE,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_READ_MEASURE_CHANNEL      (VI_PR_READ_MEASURE_CHANNEL,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_VOLTAGE_ALARMS            (VI_PR_VOLTAGE_ALARMS,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    // Calibration Support
    RegisterProperty (new VS1K_PR_CAL_SET_FACTORS           (VI_PR_CAL_SET_FACTORS,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_CAL_VALID                 (VI_PR_CAL_VALID,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_CAL_IDENTITY_NUM          (VI_PR_CAL_IDENTITY_NUM,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_CAL_APPLY_FACTORS         (VI_PR_CAL_APPLY_FACTORS,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_CAL_FILE_READ_WRITE       (VI_PR_CAL_FILE_READ_WRITE,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

    RegisterProperty (new VS1K_PR_CAL_TEMPERATURE           (VI_PR_CAL_TEMPERATURE,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));


	// debug
    //	if (VS1KDebugActive) VS1K_DEBUG();
}


