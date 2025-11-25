/************************************************************************************************
	extm_driver.c	-	Driver code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

	Driver code needs to be implemented for each function automatically created by Cadence Syntax Parser.
*************************************************************************************************/

#include "qfvi/extm_wrapper_auto.h"
#include "qfvi/extm_status_code_auto.h"
/*	add files to be included here if needed	*/

#include "IDrivers.h"
#include "InitTester.h"
#include "extm_qfvi.h"
#include "Qfvi/QfviBoardEnums.h"

#include "tester_resource.h"

#define SLOT(x)   ((UINT)(qfvi_map[x-1].slot))
#define PIN(x)    ((UINT)(qfvi_map[x-1].pin)) // switch to 0-based pins for all driver calls
#define RESOURCE(x) ((QFVI1 + x - 1))
/*	Function for clear_qfvi_temp_ - non PC version	*/

//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  qfvi_map[QFVI_MAX_CHANS];

/*	Following extern functions for clear_qfvi_sample must be implemented in the driver code	*/

int clear_qfvi_sample_s(const unsigned short *chan, const unsigned short cnt, const FP_clear_qfvi_sample *fp_clear_qfvi_sample)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i;
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{	
				if (qfvi->ClearSampleMemory(slot, pin)!=STISTATUS_OK)
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}


int clear_qfvi_temp__s(const unsigned short *chan, const unsigned short cnt, const FP_clear_qfvi_temp_ *fp_clear_qfvi_temp_)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (!(fp_clear_qfvi_temp_->flags & flag_clear_qfvi_temp__gate)) 
					qfvi->ClearClampAlarms(slot, pin);

				if (!(fp_clear_qfvi_temp_->flags & flag_clear_qfvi_temp__clamp)) 
					qfvi->ClearGateAlarms(slot, pin);
			}
		}
	}

    return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// CONNECT QFVI
//------------------------------------------------------------------------------------------------------------------------------------
// connect qfvi <wslppl>  |remote    | 
// 			                 |local     |                 
//                			 |vm        |                                     

int connect_qfvi_con_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qfvi_con *fp_connect_qfvi_con)
{
	int sts = QFVI_DRIVER_ERROR_STS;
	STISTATUS status;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
		
	QFVI_CONNECTION_MODE mode;
			
	if (fp_connect_qfvi_con->flags & flag_connect_qfvi_con_remote)
		mode = QFVI_REMOTE;
	if (fp_connect_qfvi_con->flags & flag_connect_qfvi_con_local_)
		mode = QFVI_LOCAL;
	if (fp_connect_qfvi_con->flags & flag_connect_qfvi_con_vm)
		mode = QFVI_VM;
	
	if (STISTATUS_OK == qfvi->ConnectM(chan, cnt, mode))
		sts = EXTM_PASS;
	

    return sts;
}

/*
// connect qfvi <wslppl> measure sense
int connect_qfvi_con_meas_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qfvi_con_meas *fp_connect_qfvi_con_meas)
{
	int sts = QFVI_DRIVER_ERROR_STS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				qfvi->ConnectMeasureSense (slot, pin);
				// write your code here
				sts = EXTM_PASS;
			}
		}
	}

    return sts;
}
*/
// connect qfvi <wslppl> ripple bus to  dut bus 

int connect_qfvi_con_ripple_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_qfvi_con_ripple *fp_connect_qfvi_con_ripple)
{
	int sts = QFVI_DRIVER_ERROR_STS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		if (STISTATUS_OK==qfvi->ConnectModulation (slot, pin))
			sts = EXTM_PASS;
	}

    return sts;
}

int disconnect_qfvi_disconnect_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_qfvi_disconnect *fp_disconnect_qfvi_disconnect)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	STISTATUS status;
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
		
	status = qfvi->ConnectM(chan, cnt, QFVI_DISCONNECTED);
	
	if (status!=STISTATUS_OK)
		sts = QFVI_DRIVER_ERROR_STS;
		
	return sts;
}

int disconnect_qfvi_disc_ripple_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_qfvi_disc_ripple *fp_disconnect_qfvi_disc_ripple)
{
	int sts = QFVI_DRIVER_ERROR_STS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);
		if (STISTATUS_OK==qfvi->DisconnectModulation (slot, pin))
			sts = EXTM_PASS;
	}

    return sts;
}

int gate_qfvi_g_s(const unsigned short *chan, const unsigned short cnt, const FP_gate_qfvi_g *fp_gate_qfvi_g)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (fp_gate_qfvi_g->flags & flag_gate_qfvi_g_on)
				{
					qfvi->GateOn(slot,pin);
				}
				else if (fp_gate_qfvi_g->flags & flag_gate_qfvi_g_off) {
					if (fp_gate_qfvi_g->flags & flag_gate_qfvi_g_hiz) {
						qfvi->GateOff(slot,pin, QFVI_GATEOFF_HIGH_Z);
					}
					else 
						qfvi->GateOff(slot,pin, QFVI_GATEOFF_LOW_Z);
				}
				else 
					// shouldn't be  here
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

//------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE QFVI
//------------------------------------------------------------------------------------------------------------------------------------
// initialize qfvi [<wslppl>]


int initialize_qfvi_hardware_s(const unsigned short *chan, const unsigned short cnt, const FP_initialize_qfvi_hardware *fp_initialize_qfvi_hardware)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	STISTATUS stiStatus;

	if(cnt == 0) //no chans are specified, init all boards
	{
		stiStatus = qfvi->AllBoardInit();
		if (stiStatus == STISTATUS_ERROR)
			sts = QFVI_DRIVER_ERROR_STS;
	}
	else
		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			BOOL slotUnique = TRUE;
			for (int j = 0; j<i; j++) 
				 if (slot == SLOT (chan[j])) 
					 slotUnique = FALSE;
			if (slotUnique) {
				stiStatus = qfvi->BoardInit (slot);
				if (stiStatus == STISTATUS_ERROR)
				{
					sts = QFVI_DRIVER_ERROR_STS;
					break;
				}
			}
		}

    return sts;
}

class LtxQfviWrapperException{
public:
	int returnStatus;
	LtxQfviWrapperException(int status, char* message)
	{
		returnStatus = status;
	}
};

int measure_qfvi_on__s(const unsigned short *chan, const unsigned short cnt, const FP_measure_qfvi_on_ *fp_measure_qfvi_on_)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	int *slots = (int*) malloc (sizeof(int) * cnt);
	int *pins = (int*) malloc (sizeof(int) * cnt);

	if (slots == NULL || pins == NULL) 
		return QFVI_MEMORY_ALLOCATION_STS;

	memset (slots, 0, sizeof (int) * cnt);
	memset (pins, 0, sizeof (int) * cnt);

	try {

		if (!qfvi)
			throw LtxQfviWrapperException(QFVI_DRIVER_PTR_ERROR_STS, "Driver pointer is NULL");

		int samples=1;
		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__for_w) 
			samples = fp_measure_qfvi_on_->for_w;
		else
			if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__for_i) 
				samples = fp_measure_qfvi_on_->for_i;

			if ( samples == 0 || samples > QFVI_FIFO_SIZE )
			{
				// user made an error
				throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Invalid number of samples");
				//return (QFVI_DRIVER_ERROR_STS);
			}

	for (i = 0 ; i < cnt ; i++)
	{
		slots[i] = SLOT (chan[i]);
		pins[i] = PIN (chan[i]);
	}

	for (i = 0 ; i < cnt ; i++)
	{
		float period=SAMPLE_PERIOD_MINIMUM;
		BOOL keepFifo = FALSE;
		SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED; 

		QFVI_MEASURE_MODE mode = QFVI_INTERNAL;

		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__samples_every) 
			period = fp_measure_qfvi_on_->samples_every;

		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__keep_previous) 
			keepFifo = TRUE;

		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__trig_on) 
		{
			mode = QFVI_ASYNC_TRIGGER;
			switch (fp_measure_qfvi_on_->trig_on) {
				case sync1:
					line = SYNCBUS_LINE_1;
					break;
				case sync2:
					line = SYNCBUS_LINE_2;
					break;
				case sync3:
					line = SYNCBUS_LINE_3;
					break;
				case sync4:
					line = SYNCBUS_LINE_4;
					break;
				case sync5:
					line = SYNCBUS_LINE_5;
					break;
				case sync6:
					line = SYNCBUS_LINE_6;
					break;
				case sync7:
					line = SYNCBUS_LINE_7;
					break;
				case sync8:
					line = SYNCBUS_LINE_8;
					break;
				default:
					throw LtxQfviWrapperException(QFVI_INVALID_SYNCBUS_STS, "Incorrect syncbus line");
					break;
				}
		}
		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__trig_on_sync) 
		{
			mode = QFVI_ASYNC_TRIGGER;
			line = (SYNCBUS_LINE)(SYNCBUS_LINE_1 - 1 + fp_measure_qfvi_on_->trig_on_sync);
            		if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)             
		                throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Incorrect syncbus line");			
		}

		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__trig_on_syncref) 
		{
			mode = QFVI_ASYNC_TRIGGER;
            line = SYNCBUS_LINE_1;
            		if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)             
		                throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Incorrect syncbus line");			
		}
		
		
		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__samples_multi) 
			mode = QFVI_SYNC;

		if (qfvi->MeasureSetup(slots[i],pins[i], mode, samples, period, line, !keepFifo) != STISTATUS_OK)
			throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Measure setup error. See Dataviewer for details.");
	}


	if ((fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__into) || (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__into_arr) ) 
	{
		if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__into){
 		 if ((sts = PUSH_START (cnt * sizeof(float))) |= EXTM_PASS)
			throw LtxQfviWrapperException(sts, "Error in PUSH_START()");
				//return sts;
		}
		else {
			if ((sts = PUSH_START (cnt * samples * sizeof(float))) |= EXTM_PASS)
				throw LtxQfviWrapperException(sts, "Error in PUSH_START()");
				//return sts;
		}

	  if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__averaged) 
	  {


		for (i = 0 ; i < cnt ; i++)
		{
			double* result = (double *) malloc (sizeof (double) * samples);
			if (result == NULL) 
				throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");
			memset (result, 0, sizeof (double) * samples);
			try 
			{
				result[0] = qfvi->ReadMeasuredAverage(slots[i], pins[i], samples);

				if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__into)
					PUSH_FLOAT ((float) result[0]);
				else
					for (int j = 0 ; j < samples ; j++)
						PUSH_FLOAT ((float) result[j]);

			} catch ( LtxQfviWrapperException e ) {
				free (result);
				throw e;
			}
			free (result);
		}
	  }
	  else {

		 double** results = (double**)malloc (sizeof (double*) * cnt);
		 if (results == NULL) 
			 throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");
		 memset (results, 0, sizeof (double*) * cnt);
		 int* samplesArr = (int*)malloc (sizeof (double*) * cnt);
		 if (samplesArr == NULL) 
			 throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");

		 try{
			 for (i = 0 ; i < cnt ; i++)
			 {
				 samplesArr[i] = samples;
				 results[i] = (double *) malloc (sizeof (double) * samples);
				 if (results[i] == NULL) 
					 throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");
				 memset (results[i], 0, sizeof (double) * samples);
			 }
			 qfvi->ReadMeasuredM(chan, cnt, results, samplesArr);

			 for (i = 0 ; i < cnt ; i++)
			 {
				 if (fp_measure_qfvi_on_->flags & flag_measure_qfvi_on__into)
					 PUSH_FLOAT ((float) results[i][0]);
				 else
				 {
					 if (samplesArr[i]<samples)
						 throw LtxQfviWrapperException(QFVI_EMPTY_FIFO_STS, "Attempt to read an empty FIFO");
					 for (int j = 0 ; j < samples ; j++)
						 PUSH_FLOAT ((float) results[i][j]);
				 }
			 }

		 }
		 catch( LtxQfviWrapperException e ) {
			 int k;
			 for (k=0;k<cnt;k++) 
				 if (results[k])
					 free(results[k]);
				free (results);
				free (samplesArr);
				throw e;
			}
		 for (i=0; i<cnt;i++) 
			 if (results[i])
				 free(results[i]);
			free (results);
			free (samplesArr);	
	  }

 	 if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;
	 }
	} // try
	catch (LtxQfviWrapperException e)
	{
		free (slots);
		free (pins);
		return e.returnStatus;
	}
	free (slots);
	free (pins);
    return sts;
}

int read_qfvi_for__s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_for_ *fp_read_qfvi_for_)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int samples_to_push, samples_to_read;
	BOOL readBufferEmpty = FALSE;

	int i, k; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__for_) 
		samples_to_read = fp_read_qfvi_for_->for_;
	else
	if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__for_i) 
		samples_to_read = fp_read_qfvi_for_->for_i;
	else 
		samples_to_read = 1;

         
        if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__average) 
        {
            if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__count) 
                return QFVI_INVALID_SYNTAX_STS;

            int size = 0;
            size = cnt * sizeof(float);
            
            if ((sts = PUSH_START (size)) |= EXTM_PASS)
		 return (sts);

            double result;
            
            for (i = 0 ; i < cnt ; i++)
            {
                    UINT slot  = SLOT (chan[i]);
                    UINT pin  = PIN (chan[i]);
                    result = qfvi->ReadMeasuredAverage(slot, pin, samples_to_read);
                    PUSH_FLOAT ((float) result);
            }
            if ((sts = PUSH_END ()) |= EXTM_PASS)
                return (sts);
            
            return (sts);
        }
        
	int* samplesCount = (int *) malloc (sizeof (int) * cnt);
	if (samplesCount == NULL) 
		return QFVI_MEMORY_ALLOCATION_STS;
//		throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");
	double ** results = (double **) malloc (sizeof (double*) * cnt );
	if (results == NULL) 
		return QFVI_MEMORY_ALLOCATION_STS;

	try{
 	 memset (samplesCount, 0, sizeof (int) * cnt);
	 memset (results, 0, sizeof (double*) * cnt);

	 for (k = 0 ; k < cnt ; k++)
	 {
		UINT slot = SLOT (chan[k]);
		UINT pin = PIN (chan[k]);
		samplesCount[k] = samples_to_read;
		results[k] = (double *) malloc (sizeof (double) * samples_to_read);
		if (results[k] == NULL) 
			throw LtxQfviWrapperException(QFVI_MEMORY_ALLOCATION_STS, "Can't allocate memory");
		memset (results[k], 0, sizeof (double) * samples_to_read);
	 }

	 try{
	 int size = 0;
	 size = cnt * (samples_to_read) * sizeof(float);

	 if ((sts = PUSH_START (size)) |= EXTM_PASS)
		 throw LtxQfviWrapperException(sts, "Error in PUSH_START()");
 
	 qfvi->ReadMeasuredM(chan, cnt, results, samplesCount);

	 for (i = 0 ; i < cnt ; i++)
	 {
		if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_)
			PUSH_FLOAT ((float) results[i][0]);
		else
			if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_arr)
				for (k = 0 ; k < samples_to_read ; k++)
				{
					if (k < samplesCount[i]) 
						PUSH_FLOAT ((float) results[i][k]);
					else
					{
						readBufferEmpty = TRUE;
						PUSH_FLOAT ((float) 0.0);
					}
				}
					
 	 }

	 if ((sts = PUSH_END ()) |= EXTM_PASS) 
		 throw LtxQfviWrapperException(sts, "Error in PUSH_END()");

	 if ((fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_w) ||
		 (fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_i) 
		 ) 
	 {	
		 if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_w)
			 size = cnt * sizeof(unsigned short);
		 if (fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_i) 
			 size = cnt * sizeof(int);

		 if ((sts = PUSH_START (size)) |= EXTM_PASS)
			 throw LtxQfviWrapperException(sts, "Error in PUSH_START()");

 		 for (i = 0 ; i < cnt ; i++)
		 {
          if ((fp_read_qfvi_for_->flags & flag_read_qfvi_for__into_w)) 
					 PUSH_WORD((unsigned short)samplesCount[i]);
		  else	
					 PUSH_INT(samplesCount[i]);
		 } 
		 if ((sts = PUSH_END ()) |= EXTM_PASS)
			 throw LtxQfviWrapperException(sts, "Error in PUSH_END()");
	 }
	 else
	 if (readBufferEmpty)
		throw LtxQfviWrapperException(QFVI_EMPTY_FIFO_STS, "Reading an empty buffer");

	}// try
	catch( LtxQfviWrapperException e ) {
		int k;
		for (k=0;k<cnt;k++) 
			if (results[k])
				free(results[k]);
		   throw e;
	   }
	} //try
	catch (LtxQfviWrapperException e)
	{
		free (results);
		free (samplesCount);
		return e.returnStatus;
	}

	for (k=0;k<cnt;k++) 
		if (results[k])
			free(results[k]);

	free (results);
 	free (samplesCount);

	return sts;
}

int read_qfvi_sample_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_sample *fp_read_qfvi_sample)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	if ((fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_w) || (fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_warr)) {
		if ((sts = PUSH_START (cnt * sizeof(WORD))) |= EXTM_PASS)
			return sts;
	}
	else
	if ((fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_i) || (fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_iarr)) {
			if ((sts = PUSH_START (cnt * sizeof(int))) |= EXTM_PASS)
				return sts;
		}

	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				unsigned short samples = qfvi->ReadSampleCount(slot,pin);
				if ((fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_w) || (fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_warr)) 
					PUSH_WORD(samples);
				else	
				if ((fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_i) || (fp_read_qfvi_sample->flags & flag_read_qfvi_sample_into_iarr)) 
					PUSH_INT((int)samples);
			}
		}
	}
	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;

	return sts;
}

//read alarms

int read_qfvi_temp__s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_temp_ *fp_read_qfvi_temp_)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	BOOL alarm = FALSE;
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	if ((sts = PUSH_START (cnt * sizeof(extm_boolean))) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				alarm = FALSE;
				if ((fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__gate)
					|| (fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__cycle))
				{
					QFVI_GATE_ALARM_STATE gate_state = qfvi->GateAlarms(slot, pin);
					if ((fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__gate) && 
						(gate_state == QFVI_ALARM_GATE)) 
							alarm = TRUE;
					if ((fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__cycle) && 
						(gate_state == QFVI_ALARM_DUTY)) 
							alarm = TRUE;
					if (gate_state == QFVI_GATE_ALARM_BOTH) 
							alarm = TRUE;
				}
				else
				if (fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__clamp) {
					QFVI_CLAMP_ALARM_STATE clamp_state = qfvi -> ClampAlarms  (slot, pin);
					if (!(fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__neg) &&
						(clamp_state == QFVI_ALARM_POSITIVE)) 
							alarm = TRUE;					

					if (!(fp_read_qfvi_temp_->flags & flag_read_qfvi_temp__pos) &&
						(clamp_state == QFVI_ALARM_NEGATIVE)) 
							alarm = TRUE;					

					if (clamp_state == QFVI_CLAMP_ALARM_BOTH) 
							alarm = TRUE;
				}
				else
					// read all alarms
					alarm = (qfvi->GateAlarms(slot, pin)!=QFVI_GATE_ALARM_NONE) || (qfvi->ClampAlarms(slot, pin)!=QFVI_CLAMP_ALARM_NONE);

				PUSH_BOOL(alarm);
			}
		}
	}

	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;

    return sts;
}
/*
int set_qfvi_fv_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fv *fp_set_qfvi_fv)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float voltage;
				if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_to_fv)
					voltage = fp_set_qfvi_fv->to_fv;
				else
					return QFVI_DRIVER_ERROR_STS;
				
				double range;
				if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_float)
					range = fp_set_qfvi_fv->max_float;
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r60v)
					range = 60;
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r25v)
					range = 25;
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r10v)
					range = 10;
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r5v)
					range = 5;
				// independent only mode
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r2p5v)
					range = 2.5;
				// interconnected mode only
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r120v)
					range = 120;
				else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r20v)
					range = 20;
				else
					// auto range
					range = TR_NO_FLOAT;

				BOOL ammComp = FALSE;
				if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_amm_comp)
					ammComp = TRUE;
                			
				if (STISTATUS_ERROR==qfvi->SetVoltage(slot, pin, voltage, range, ammComp))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}
*/

int set_qfvi_fv_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fv *fp_set_qfvi_fv)
{
	int sts = EXTM_PASS;
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	double* force = (double*)malloc (sizeof(double) * cnt);
	double* range = (double*)malloc (sizeof(double) * cnt);
	BOOL* compensation = (BOOL*)malloc (sizeof(BOOL) * cnt);
	BOOL* voltageSupplyMode = NULL;

	if (!force || !range || !compensation) 
		return QFVI_MEMORY_ALLOCATION_STS;

	// I expect that all pins are either in vs mode or not and therefore will only check the status of chan 0
	if (cnt > 0) {
		if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_vs_mode) {
			voltageSupplyMode = (BOOL*)malloc (sizeof(BOOL) * cnt);
			if (!voltageSupplyMode) 
				return QFVI_MEMORY_ALLOCATION_STS;
		}
	}

	try {
	 for (i = 0 ; i < cnt ; i++)
	 {
		 UINT slot = SLOT (chan[i]);
		 UINT pin = PIN (chan[i]);

		 if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_vs_mode) 
			 voltageSupplyMode[i] = TRUE;


		if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_to_fv)
			force[i] = fp_set_qfvi_fv->to_fv;
		else
			throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Qfvi internal wrapper error");

		BOOL setRails = FALSE;
		double minV = TR_NO_FLOAT;
		double maxV = TR_NO_FLOAT;

		if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_min_float)
		{
			setRails = TRUE;
			minV = fp_set_qfvi_fv->min_float;
		}

		if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_float)
		{
			setRails = TRUE;
			maxV = fp_set_qfvi_fv->max_float;
			range[i] = fp_set_qfvi_fv->max_float;
		}
		else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r60v)
		{
			range[i] = 60;
			setRails = TRUE;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r25v)
		{
			range[i] = 25;
			setRails = TRUE;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r10v)
		{
			range[i] = 10;
			setRails = TRUE;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r5v)
		{
			range[i] = 5;
			setRails = TRUE;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_max_r2p5v)
		{
			range[i] = 2.5;
			setRails = TRUE;
			maxV = range[i];
		}
		else
			// auto range
			range[i] = TR_NO_FLOAT;

		if (fp_set_qfvi_fv->flags & flag_set_qfvi_fv_amm_comp)
			compensation[i] = TRUE;
		else
			compensation[i] = FALSE;

		if (minV != TR_NO_FLOAT) 
			range[i] = max(-minV, maxV);

		if (setRails) 
		{
			if (minV == TR_NO_FLOAT) 
				minV = min(0.0, force[i]);

			if (maxV == TR_NO_FLOAT) 
				maxV = max(0.0, force[i]);

			if (force[i] < minV*1.01 || force[i] > maxV*1.01) 
				throw LtxQfviWrapperException(QFVI_INVALID_RANGE_STS, "Voltage range is invalid");

			if (STISTATUS_ERROR==qfvi->SetPowerRailsRegion(slot, pin, minV, maxV))
				throw LtxQfviWrapperException(QFVI_INVALID_RANGE_STS, "Voltage range is invalid");
		}
//				if (STISTATUS_ERROR==qfvi->SetVoltage(slot, pin, voltage, range, ammComp))
//					sts = QFVI_DRIVER_ERROR_STS;
	}


	 if (STISTATUS_ERROR==qfvi->SetForceM(chan, cnt, QFVI_MODE_VOLTAGE, force, range, compensation, voltageSupplyMode))
			sts = QFVI_DRIVER_ERROR_STS;

	 free (force);
	 free (range);
	 free(compensation);
	 if (voltageSupplyMode) 
		 free(voltageSupplyMode);

	} 	catch (LtxQfviWrapperException e)
	{
		free (force);
		free (range);
		free(compensation);
		if (voltageSupplyMode) 
			free(voltageSupplyMode);

		return e.returnStatus;
	}

    return sts;
}

int set_qfvi_fv_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fv fp_set_qfvi_fv[])
{
	int sts = EXTM_PASS;
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	double* force = (double*)malloc (sizeof(double) * cnt);
	double* range = (double*)malloc (sizeof(double) * cnt);
	BOOL* compensation = (BOOL*)malloc (sizeof(BOOL) * cnt);
	BOOL* voltageSupplyMode = NULL;

	if (!force || !range || !compensation) 
		return QFVI_MEMORY_ALLOCATION_STS;

	// I expect that all pins are either in vs mode or not and therefore will only check the status of chan 0
	if (cnt > 0) {
		if (fp_set_qfvi_fv[0].flags & flag_set_qfvi_fv_vs_mode) {
			voltageSupplyMode = (BOOL*)malloc (sizeof(BOOL) * cnt);
			if (!voltageSupplyMode) 
				return QFVI_MEMORY_ALLOCATION_STS;
		}
	}


	try {
	 for (i = 0 ; i < cnt ; i++)
	 {
		 UINT slot = SLOT (chan[i]);
		 UINT pin = PIN (chan[i]);

		 // I expect that all pins are either in vs mode or not and therefore will only check the status of chan 0
		 if (fp_set_qfvi_fv[0].flags & flag_set_qfvi_fv_vs_mode) 
			 voltageSupplyMode[i] = TRUE;

		if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_to_fv)
			force[i] = fp_set_qfvi_fv[i].to_fv;
		else
			throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Qfvi internal wrapper error");

		BOOL setRails = FALSE;
		double minV = TR_NO_FLOAT;
		double maxV = TR_NO_FLOAT;

		if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_min_float)
		{
			setRails = TRUE;
			minV = fp_set_qfvi_fv[i].min_float;
		}

		if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_float)
		{
			setRails = TRUE;
			range[i] = fp_set_qfvi_fv[i].max_float;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r60v)
		{
			setRails = TRUE;
			range[i] = 60;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r25v)
		{
			setRails = TRUE;
			range[i] = 25;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r10v)
		{
			setRails = TRUE;
			range[i] = 10;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r5v)
		{
			setRails = TRUE;
			range[i] = 5;
			maxV = range[i];
		}
		else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r2p5v)
		{
			setRails = TRUE;
			range[i] = 2.5;
			maxV = range[i];
		}
		else
			// auto range
			range[i] = TR_NO_FLOAT;

		if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_amm_comp)
			compensation[i] = TRUE;
		else
			compensation[i] = FALSE;

		if (minV != TR_NO_FLOAT) 
			range[i] = max(-minV, maxV);

		if (setRails) 
		{
			if (minV == TR_NO_FLOAT) 
				minV = min(0.0, force[i]);

			if (maxV == TR_NO_FLOAT) 
				maxV = max(0.0, force[i]);

			if (force[i] < minV*1.01 || force[i] > maxV*1.01) 
				throw LtxQfviWrapperException(QFVI_INVALID_RANGE_STS, "Voltage range is invalid");

			if (STISTATUS_ERROR==qfvi->SetPowerRailsRegion(slot, pin, minV, maxV))
				throw LtxQfviWrapperException(QFVI_INVALID_RANGE_STS, "Voltage range is invalid");
		}
//				if (STISTATUS_ERROR==qfvi->SetVoltage(slot, pin, voltage, range, ammComp))
//					sts = QFVI_DRIVER_ERROR_STS;
	}


	 if (STISTATUS_ERROR==qfvi->SetForceM(chan, cnt, QFVI_MODE_VOLTAGE, force, range, compensation, voltageSupplyMode))
			sts = QFVI_DRIVER_ERROR_STS;

	 free (force);
	 free (range);
	 free(compensation);
	 if (voltageSupplyMode) 
		 free(voltageSupplyMode);

	} 	catch (LtxQfviWrapperException e)
	{
		free (force);
		free (range);
		free(compensation);
		if (voltageSupplyMode) 
			free(voltageSupplyMode);

		return e.returnStatus;
	}

    return sts;
}

/*
int set_qfvi_fv_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fv fp_set_qfvi_fv[])
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float voltage;
				if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_to_fv)
					voltage = fp_set_qfvi_fv[i].to_fv;
				else
					return QFVI_DRIVER_ERROR_STS;

				double range;
				if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_float)
					range = fp_set_qfvi_fv[i].max_float;
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r60v)
					range = 60;
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r25v)
					range = 25;
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r10v)
					range = 10;
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r5v)
					range = 5;
				// independent only mode
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r2p5v)
					range = 2.5;
				// interconnected mode only
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r120v)
					range = 120;
				else if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_max_r20v)
					range = 20;
				else
					// auto range
					range = TR_NO_FLOAT;

				BOOL ammComp = FALSE;
				if (fp_set_qfvi_fv[i].flags & flag_set_qfvi_fv_amm_comp)
					ammComp = TRUE;

				if (STISTATUS_ERROR==qfvi->SetVoltage(slot, pin, voltage, range, ammComp))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}
*/
/*
int set_qfvi_fi_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fi *fp_set_qfvi_fi)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float current;
				if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_to_fi)
					current = fp_set_qfvi_fi->to_fi;
				else
					return QFVI_DRIVER_ERROR_STS;
				
				double range;
				if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_float)
					range = fp_set_qfvi_fi->max_float;
				// independent mode only
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5a)
					range = 5;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r500ma)
					range = 0.5;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r50ma)
					range = 0.05;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5ma)
					range = 0.005;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r500ua)
					range = 0.0005;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r50ua)
					range = 0.00005;
				else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5ua)
					range = 0.000005;
				else
					// TODO - interconnected mode!
					// autorange
					range = TR_NO_FLOAT;

				BOOL ammComp = FALSE;
				if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_amm_comp)
					ammComp = TRUE;
                			
				if (STISTATUS_ERROR==qfvi->SetCurrent(slot, pin, current, range, ammComp))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}
*/
int set_qfvi_fi_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fi *fp_set_qfvi_fi)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	double* force = (double*)malloc (sizeof(double) * cnt);
	double* range = (double*)malloc (sizeof(double) * cnt);
	BOOL* compensation = (BOOL*)malloc (sizeof(BOOL) * cnt);

	if (!force || !range || !compensation) 
		return QFVI_MEMORY_ALLOCATION_STS;

	try
	{
 	 for (i = 0 ; i < cnt ; i++)
	 {
		 UINT slot = SLOT (chan[i]);
		 UINT pin = PIN (chan[i]);

		if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_to_fi)
			force[i] = fp_set_qfvi_fi->to_fi;
		else
			throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Qfvi internal wrapper error");

		if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_float)
			range[i] = fp_set_qfvi_fi->max_float;
				// independent mode only
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5a)
			range[i] = 5;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r500ma)
			range[i] = 0.5;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r50ma)
			range[i] = 0.05;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5ma)
			range[i] = 0.005;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r500ua)
			range[i] = 0.0005;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r50ua)
			range[i] = 0.00005;
		else if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_max_r5ua)
			range[i] = 0.000005;
		else
			// TODO - interconnected mode!
			// autorange
			range[i] = TR_NO_FLOAT;

		if (fp_set_qfvi_fi->flags & flag_set_qfvi_fi_amm_comp)
			compensation[i] = TRUE;
		else
			compensation[i] = FALSE;

//				if (STISTATUS_ERROR==qfvi->SetCurrent(slot, pin, current, range, ammComp))
//					sts = QFVI_DRIVER_ERROR_STS;
	 }
	 if (STISTATUS_ERROR==qfvi->SetForceM(chan, cnt, QFVI_MODE_CURRENT, force, range, compensation))
		   sts = QFVI_DRIVER_ERROR_STS;

	 free (force);
	 free (range);
	 free(compensation);

    } 	catch (LtxQfviWrapperException e)
    {
	   free (force);
	   free (range);
	   free(compensation);
	   return e.returnStatus;
    }
    return sts;
}

int set_qfvi_fi_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fi fp_set_qfvi_fi[])
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	double* force = (double*)malloc (sizeof(double) * cnt);
	double* range = (double*)malloc (sizeof(double) * cnt);
	BOOL* compensation = (BOOL*)malloc (sizeof(BOOL) * cnt);

	if (!force || !range || !compensation) 
		return QFVI_MEMORY_ALLOCATION_STS;

	try
	{
 	 for (i = 0 ; i < cnt ; i++)
	 {
		 UINT slot = SLOT (chan[i]);
		 UINT pin = PIN (chan[i]);

		if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_to_fi)
			force[i] = fp_set_qfvi_fi[i].to_fi;
		else
			throw LtxQfviWrapperException(QFVI_DRIVER_ERROR_STS, "Qfvi internal wrapper error");

		if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_float)
			range[i] = fp_set_qfvi_fi[i].max_float;
				// independent mode only
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5a)
			range[i] = 5;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r500ma)
			range[i] = 0.5;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r50ma)
			range[i] = 0.05;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5ma)
			range[i] = 0.005;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r500ua)
			range[i] = 0.0005;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r50ua)
			range[i] = 0.00005;
		else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5ua)
			range[i] = 0.000005;
		else
			// TODO - interconnected mode!
			// autorange
			range[i] = TR_NO_FLOAT;

		if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_amm_comp)
			compensation[i] = TRUE;
		else
			compensation[i] = FALSE;

//				if (STISTATUS_ERROR==qfvi->SetCurrent(slot, pin, current, range, ammComp))
//					sts = QFVI_DRIVER_ERROR_STS;
	 }
	 if (STISTATUS_ERROR==qfvi->SetForceM(chan, cnt, QFVI_MODE_CURRENT, force, range, compensation))
		   sts = QFVI_DRIVER_ERROR_STS;

	 free (force);
	 free (range);
	 free(compensation);

    } 	catch (LtxQfviWrapperException e)
    {
	   free (force);
	   free (range);
	   free(compensation);
	   return e.returnStatus;
    }
    return sts;
}

/*
int set_qfvi_fi_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_fi fp_set_qfvi_fi[])
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float current;
				if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_to_fi)
					current = fp_set_qfvi_fi[i].to_fi;
				else
					return QFVI_DRIVER_ERROR_STS;

				double range;
				if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_float)
					range = fp_set_qfvi_fi[i].max_float;
				// independent mode only
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5a)
					range = 5;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r500ma)
					range = 0.5;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r50ma)
					range = 0.05;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5ma)
					range = 0.005;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r500ua)
					range = 0.0005;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r50ua)
					range = 0.00005;
				else if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_max_r5ua)
					range = 0.000005;
				else
					// TODO - interconnected mode!
					// autorange
					range = TR_NO_FLOAT;

				BOOL ammComp = FALSE;
				if (fp_set_qfvi_fi[i].flags & flag_set_qfvi_fi_amm_comp)
					ammComp = TRUE;

				if (STISTATUS_ERROR==qfvi->SetCurrent(slot, pin, current, range, ammComp))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}
*/
int set_qfvi_range_v_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_range_v *fp_set_qfvi_range_v)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (!(fp_set_qfvi_range_v->flags & (flag_set_qfvi_range_v_vmax + flag_set_qfvi_range_v_vmin))) 
					// we shoudn't be here
					return QFVI_DRIVER_ERROR_STS;

				float clampRange;

				if (fp_set_qfvi_range_v->flags & flag_set_qfvi_range_v_to_float)
					clampRange = fp_set_qfvi_range_v->to_float;
				else if (fp_set_qfvi_range_v->flags & flag_set_qfvi_range_v_to_r60v)
					clampRange = 60;
				else
					clampRange = 60;

				if (STISTATUS_OK!=qfvi->SetVClamps(slot, pin, fp_set_qfvi_range_v->vmax, fp_set_qfvi_range_v->vmin, clampRange))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int set_qfvi_range_i_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_range_i *fp_set_qfvi_range_i)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (!(fp_set_qfvi_range_i->flags & (flag_set_qfvi_range_i_imax + flag_set_qfvi_range_i_imin))) 
					// we shoudn't be here
					return QFVI_DRIVER_ERROR_STS;

				float clampRange;

				if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_float)
					clampRange = fp_set_qfvi_range_i->max_float;
				// independent mode only
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r5a)
					clampRange = 5;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r500ma)
					clampRange = 0.5;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r50ma)
					clampRange = 0.05;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r5ma)
					clampRange = 0.005;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r500ua)
					clampRange = 0.0005;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r50ua)
					clampRange = 0.00005;
				else if (fp_set_qfvi_range_i->flags & flag_set_qfvi_range_i_max_r5ua)
					clampRange = 0.000005;
				else
					// TODO - interconnected mode!
					// we shouldn't be here
					return QFVI_DRIVER_ERROR_STS;

				if (STISTATUS_OK!=qfvi->SetIClamps(slot, pin, fp_set_qfvi_range_i->imax, fp_set_qfvi_range_i->imin, clampRange))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int set_qfvi_gate_pulse_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_gate_pulse *fp_set_qfvi_gate_pulse)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++)
	{
		UINT slot = SLOT (chan[i]);
		UINT pin = PIN (chan[i]);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			SYNCBUS_LINE line;
		
			if (fp_set_qfvi_gate_pulse->flags & flag_set_qfvi_gate_pulse_trigger_on) 
			{
			
				switch (fp_set_qfvi_gate_pulse->trigger_on) 
				{
					case sync1:
						line = SYNCBUS_LINE_1;
						break;
					case sync2:
						line = SYNCBUS_LINE_2;
						break;
					case sync3:
						line = SYNCBUS_LINE_3;
						break;
					case sync4:
						line = SYNCBUS_LINE_4;
						break;
					case sync5:
						line = SYNCBUS_LINE_5;
						break;
					case sync6:
						line = SYNCBUS_LINE_6;
						break;
					case sync7:
						line = SYNCBUS_LINE_7;
						break;
					case sync8:
						line = SYNCBUS_LINE_8;
						break;
					default:
						return QFVI_INVALID_SYNCBUS_STS;
				}
			}
		
			if (fp_set_qfvi_gate_pulse->flags & flag_set_qfvi_gate_pulse_trig_on_sync) 
			{
				line = (SYNCBUS_LINE)(SYNCBUS_LINE_1 - 1 + fp_set_qfvi_gate_pulse->trig_on_sync);
	            		if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)             
			                return EXTM_FAULT;
			}
	
			if (fp_set_qfvi_gate_pulse->flags & flag_set_qfvi_gate_pulse_trig_on_syncref) 
			{
				line = SYNCBUS_LINE_1;
	            	if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)             
			                return EXTM_FAULT;
			}
		
			if (qfvi->PulseSetup(slot, pin, fp_set_qfvi_gate_pulse->gate_pulse, QFVI_SYNCBUS, QFVI_EDGE, line)!=STISTATUS_OK)
				sts = QFVI_DRIVER_ERROR_STS;				
						
						
		}
	}

    return sts;
}

int set_qfvi_inter_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_inter *fp_set_qfvi_inter)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (fp_set_qfvi_inter->flags & flag_set_qfvi_inter_independent)
				{
					if (qfvi->SetInterconnectMode(slot, pin, 0.0, 0.0)!=STISTATUS_OK) //independent mode
						sts = QFVI_DRIVER_ERROR_STS;				
				}
				else 
				{
					if (fp_set_qfvi_inter->flags & (flag_set_qfvi_inter_ganged+flag_set_qfvi_inter_vmax+flag_set_qfvi_inter_imax))
					{
						if (qfvi->SetInterconnectMode(slot,pin, fp_set_qfvi_inter->vmax, fp_set_qfvi_inter->imax)!=STISTATUS_OK)
							sts = QFVI_DRIVER_ERROR_STS;				
					}
					else
						sts = QFVI_DRIVER_ERROR_STS; // we shouldn't be here			
				}
			}
		}
	}

    return sts;
}

int set_qfvi_measure_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_measure *fp_set_qfvi_measure)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_i) {
					STISTATUS status;
					if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_meas_filter_on) 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_CURRENT, TR_NO_FLOAT, TRUE);
					else if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_meas_filter_off) 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_CURRENT, TR_NO_FLOAT, FALSE);
					else 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_CURRENT);

					if (STISTATUS_OK!=status)
						sts = QFVI_DRIVER_ERROR_STS;
				}
				else if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_v) {
					STISTATUS status;

					if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_meas_filter_on) 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_VOLTAGE,fp_set_qfvi_measure->v,TRUE);
					else if (fp_set_qfvi_measure->flags & flag_set_qfvi_measure_meas_filter_off) 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_VOLTAGE,fp_set_qfvi_measure->v, FALSE);
					else 
						status = qfvi->SetMeasure(slot,pin,QFVI_MODE_VOLTAGE,fp_set_qfvi_measure->v);

					if (STISTATUS_OK!=status)
						sts = QFVI_DRIVER_ERROR_STS;
				}
				else
					// we shouldn't be here 
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}
    return sts;
}

int wait_qfvi_pulse_ready_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_qfvi_pulse_ready *fp_wait_qfvi_pulse_ready)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (STISTATUS_OK!=qfvi->WaitForPulseReady(slot,pin))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int wait_qfvi_rails_ready_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_qfvi_rails_ready *fp_wait_qfvi_rails_ready)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (STISTATUS_OK!=qfvi->WaitForRailsReady(slot,pin))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int set_qfvi_rails_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_rails *fp_set_qfvi_rails)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				if (fp_set_qfvi_rails->flags & flag_set_qfvi_rails_rails_auto) {
					if (qfvi->SetPowerRails(slot,pin, TR_NO_FLOAT, TR_NO_FLOAT)!=STISTATUS_OK)
						sts = QFVI_DRIVER_ERROR_STS;				
				}
				else if (fp_set_qfvi_rails->flags & (flag_set_qfvi_rails_rails_min + flag_set_qfvi_rails_rails_max)) 
				{
					QFVI_POWER_RAIL switch_mode = QFVI_RAIL_AUTO;
					if (fp_set_qfvi_rails->flags & flag_set_qfvi_rails_positive) 
						switch_mode = QFVI_RAIL_POS;
					if (fp_set_qfvi_rails->flags & flag_set_qfvi_rails_negative) 
						switch_mode = QFVI_RAIL_NEG;
					if (fp_set_qfvi_rails->flags & flag_set_qfvi_rails_balanced) 
						switch_mode = QFVI_RAIL_ZERO;
					if (qfvi->SetPowerRails(slot,pin, fp_set_qfvi_rails->rails_min, fp_set_qfvi_rails->rails_max, switch_mode)!=STISTATUS_OK)
						sts = QFVI_DRIVER_ERROR_STS;				
				}
				else
					// we shouldn't be here
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

	return sts;

}

int read_qfvi_vrange_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_vrange *fp_read_qfvi_vrange)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	int size;
	BOOL readClamps = FALSE;

	if ((fp_read_qfvi_vrange->flags & flag_read_qfvi_vrange_vmax) || 
		 (fp_read_qfvi_vrange->flags & flag_read_qfvi_vrange_vmax_arr))
	{
//		size = cnt * sizeof(float) * 3;
		readClamps = TRUE;
	}
//	else
	size = cnt * sizeof(float);

	if ((sts = PUSH_START (size)) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++)
	{
		UINT slot = SLOT (chan[i]);
		UINT pin = PIN (chan[i]);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

		double value = qfvi->GetVClampRange(slot, pin);
		//double value = qfvi->RangeMaximum(hs->channelStatus[pin-1].m_vClampRange);
		PUSH_FLOAT(value);
	}
	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;


	if (readClamps) {
		if ((sts = PUSH_START (size)) |= EXTM_PASS)
			return sts;

		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			UINT pin = PIN (chan[i]);

			double value = qfvi->GetVClampMax(slot, pin);
			//	double value = hs->channelStatus[pin-1].m_clampVHiDac;
					PUSH_FLOAT(value);
		}
		if ((sts = PUSH_END ()) |= EXTM_PASS)
			return sts;

		if ((sts = PUSH_START (size)) |= EXTM_PASS)
			return sts;

		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			UINT pin = PIN (chan[i]);

			double value = qfvi->GetVClampMin(slot, pin);
			//double value = hs->channelStatus[pin-1].m_clampVLoDac;
			PUSH_FLOAT(value);
		}
		if ((sts = PUSH_END ()) |= EXTM_PASS)
			return sts;

	}
    return sts;
}


int read_qfvi_irange_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_irange *fp_read_qfvi_irange)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	int size;
	BOOL readClamps = FALSE;
	
	if ((fp_read_qfvi_irange->flags & flag_read_qfvi_irange_imax) || 
		 (fp_read_qfvi_irange->flags & flag_read_qfvi_irange_imax_arr))
	{
	//	size = cnt * sizeof(float) * 3;
		readClamps = TRUE;
	}
	//else
	size = cnt * sizeof(float);

	if ((sts = PUSH_START (size)) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++)
	{
		UINT slot = SLOT (chan[i]);
		UINT pin = PIN (chan[i]);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

			double value = qfvi->GetIClampRange(slot, pin);
			//double value = qfvi->RangeMaximum(hs->channelStatus[pin-1].m_iClampRange);
			PUSH_FLOAT(value);
	}
	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;


	if (readClamps) {

		if ((sts = PUSH_START (size)) |= EXTM_PASS)
			return sts;

		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			UINT pin = PIN (chan[i]);

			double value = qfvi->GetIClampMax(slot, pin);
//					double value = hs->channelStatus[pin-1].m_clampIHiDac;
					PUSH_FLOAT(value);
		}
		if ((sts = PUSH_END ()) |= EXTM_PASS)
			return sts;

		if ((sts = PUSH_START (size)) |= EXTM_PASS)
			return sts;

		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			UINT pin = PIN (chan[i]);

			double value = qfvi->GetIClampMin(slot, pin);
//				double value = hs->channelStatus[pin-1].m_clampILoDac;
			PUSH_FLOAT(value);
		}
		if ((sts = PUSH_END ()) |= EXTM_PASS)
			return sts;


	}

    return sts;
}

////////

int read_qfvi_band_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_band *fp_read_qfvi_band)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	int size;
	BOOL readGain = FALSE;
	
	if ((fp_read_qfvi_band->flags & flag_read_qfvi_band_gain) || 
		 (fp_read_qfvi_band->flags & flag_read_qfvi_band_gain_arr))
	{
	//	size = cnt * sizeof(float) * 3;
		readGain = TRUE;
	}
	//else
	size = cnt * sizeof(float);

	if ((sts = PUSH_START (size)) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++)
	{
		UINT slot = SLOT (chan[i]);
		UINT pin = PIN (chan[i]);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				double value = hs->channelStatus[pin-1].m_bandwidth;
				PUSH_FLOAT(value);
			}
		}
	}
	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;


	if (readGain) {

		if ((sts = PUSH_START (size)) |= EXTM_PASS)
			return sts;

		for (i = 0 ; i < cnt ; i++)
		{
			UINT slot = SLOT (chan[i]);
			UINT pin = PIN (chan[i]);

			board = qfvi->GetBoard(slot);
			if (board)
			{
				hs = board->GetHs();
				if(hs)
				{
					double value = hs->channelStatus[pin-1].m_loopGain;
					PUSH_FLOAT(value);
				}
			}
		}
		if ((sts = PUSH_END ()) |= EXTM_PASS)
			return sts;
	}
    return sts;
}

int read_qfvi_duty_cycle_credit_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_duty_cycle_credit *fp_read_qfvi_duty_cycle_credit)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	int size;
	
	size = cnt * sizeof(float);

	if ((sts = PUSH_START (size)) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++)
	{
		UINT slot = SLOT (chan[i]);
		UINT pin = PIN (chan[i]);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

		double value = qfvi->ReadDutyCycleCredit(slot, pin);
		PUSH_FLOAT(value);
	}
	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;

    return sts;
}
/////////

int read_qfvi_fv_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_fv *fp_read_qfvi_fv)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	if ((sts = PUSH_START (cnt * sizeof(float))) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				QFVI_CHANNEL_MODE mode = hs->channelStatus[pin-1].m_mode;

				if (mode != QFVI_MODE_VOLTAGE)
					return QFVI_INVALID_SYNTAX_STS; // channel is not forcing voltage
				double value = hs->channelStatus[pin-1].m_ic_forceDac;
				PUSH_FLOAT(value);
			}
		}
	}

	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;

    return sts;
}

int read_qfvi_fi_s(const unsigned short *chan, const unsigned short cnt, const FP_read_qfvi_fi *fp_read_qfvi_fi)
{
	int sts = EXTM_PASS;
	StiQfviBoard       *board = NULL; 
	QfviHardwareStatus *hs = NULL;
	int i; 
	StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;

	if ((sts = PUSH_START (cnt * sizeof(float))) |= EXTM_PASS)
		return sts;

	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		if (pin < 1 || pin > 4) 
			return QFVI_DRIVER_ERROR_STS;

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				QFVI_CHANNEL_MODE mode = hs->channelStatus[pin-1].m_mode;

				if (mode != QFVI_MODE_CURRENT)
					return QFVI_INVALID_SYNTAX_STS; // channel is not forcing current
				double value = hs->channelStatus[pin-1].m_ic_forceDac;

				PUSH_FLOAT(value);
			}
		}
	}

	if ((sts = PUSH_END ()) |= EXTM_PASS)
		return sts;

    return sts;
}

int set_qfvi_band_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_band *fp_set_qfvi_band)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float bandWidth;
				float gain = 0;

				if (fp_set_qfvi_band->flags & flag_set_qfvi_band_band_to)
					bandWidth = fp_set_qfvi_band->band_to;
				else
					return QFVI_DRIVER_ERROR_STS;

				if (fp_set_qfvi_band->flags & flag_set_qfvi_band_gain_to)
					gain = fp_set_qfvi_band->gain_to;

				if (STISTATUS_ERROR==qfvi->SetBandWidth(slot, pin, bandWidth, gain))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int set_qfvi_band_m(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_band fp_set_qfvi_band[])
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			hs = board->GetHs();
			if(hs)
			{
				float bandWidth;
				float gain = 0;
				if (fp_set_qfvi_band[i].flags & flag_set_qfvi_band_band_to)
					bandWidth = fp_set_qfvi_band[i].band_to;
				else
					return QFVI_DRIVER_ERROR_STS;

				if (fp_set_qfvi_band[i].flags & flag_set_qfvi_band_gain_to)
					gain = fp_set_qfvi_band[i].gain_to;

				if (STISTATUS_ERROR==qfvi->SetBandWidth(slot, pin, bandWidth, gain))
					sts = QFVI_DRIVER_ERROR_STS;
			}
		}
	}

    return sts;
}

int set_qfvi_duty_cycle_s(const unsigned short *chan, const unsigned short cnt, const FP_set_qfvi_duty_cycle* fp_set_qfvi_duty_cycle)
{
	int sts = EXTM_PASS;
	QfviHardwareStatus *hs = NULL;
	StiQfviBoard       *board = NULL; 
	int i; StiQfvi* qfvi = (StiQfvi *)GetIDriverPointer(TH_SLOT_QFVI);
	if (!qfvi)
		return QFVI_DRIVER_PTR_ERROR_STS;
	for (i = 0 ; i < cnt ; i++, chan++)
	{
		UINT slot = SLOT (*chan);
		UINT pin = PIN (*chan);

		board = qfvi->GetBoard(slot);
		if (board)
		{
			if (fp_set_qfvi_duty_cycle->flags & flag_set_qfvi_duty_cycle_auto)
				board->ModShadow().SetDutyCycleModeOverride(pin-1, TRUE);
			else
				board->ModShadow().SetDutyCycleModeOverride(pin-1, FALSE);
		}
	}

    return sts;
}

