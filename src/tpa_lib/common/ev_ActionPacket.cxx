//*********************************************************************************
// Name    Date                        Description
// -----   -----------   --------------------------------------------------------------
// alexk   Apr 3, 2002   Compiler Workshop6 interprites Volatile in the following ways:  
//		  	   volatile int * blah     (denotes a volatile pointer to blah)
//                         int * volatile blah     (denotes a pointer to volatile memory)
//			 as a result we need to move all "volatile" after the "*". 
//*********************************************************************************

#include <ev_ActionPacket.hxx>
#include <ev_TM_dps.hxx>
#include <ev_TM_cps.hxx>
#ifdef	CTMUX_UNCANCELLED
#include <ev_TM_tmuplus.hxx>
#endif

#include <cstdint>
#include <hwp.h>
#include <mtplib/mtp_endian.hxx>
#include <mtplib/HWBusSemaphore.h>

extern ev_FunctionPacket* ev_TM_SET_ACTIVE_HEAD(unsigned short Val);


extern uintptr_t ev_LBUS_Pointer; // 32 to 64 bit port

// The following defines are the base addresses for the Fusion Analog crates and TMs
#define TM_MC_ADDR  (ev_LBUS_Pointer + 0xD80000)         /* TM multicast address   */
#define TM_GL_ADDR  (ev_LBUS_Pointer + 0xD00000)         /* TM global address      */
#define TM_ADDR     (ev_LBUS_Pointer + 0xC00000)         /* TM specific address    */
#define CR_GL_ADDR  (ev_LBUS_Pointer + 0xDC0000)         /* Crate global address   */
#define CR_ADDR     (ev_LBUS_Pointer + 0xC80000)          /* Crate specific address */

// The following defines are addresses for specific registers that must be accessed
#define AP_INPUT    (TM_MC_ADDR + 0x24) /* Action packet data input fifo      */
#define AP_INPUT_TM (0x24)    			/* Same as AP_INPUT but TM specific   */
#define AP_OUTPUT   (0x1E)    			/* Action packet data output register */
#define TM_CMD_REG  (TM_MC_ADDR)        /* TM command register address        */
#define CR_CMD_REG  (CR_GL_ADDR)        /* Crate global address               */




//	------------------  ev_FunctionArgument ----------------------------


void ev_FunctionArgument::
Init(int datasize, ev_FunctionArgDataType dtype, evBASEWORD *ptr, boolean copy)	// datasize in bytes
{
	Data = (evBASEWORD *) NULL;
	Size =  0;
	IsPointer = false;
	IsCopy = copy;
	if (ptr == NULL) return;
	if (copy) {
		Data = new evBASEWORD [datasize];
		EV_ASSERT0(Data != NULL, "ev_FunctionArgument() cannot allocate more memory!");
		memcpy(Data, ptr, datasize);
	} else {
		Data = ptr;
	}
	Size = datasize /  sizeof(evBASEWORD);		// size is number of evBASEWORD
	DataType = dtype;
	IsPointer = true;
}

void ev_FunctionArgument::
Init(unsigned int data)
{
	Data = (evBASEWORD *) NULL;
	Size = (unsigned short) 0;
	IsPointer = false;
	IsCopy = false;
	Data = (evBASEWORD *) data;
	EV_ASSERT1(sizeof(signed int) <= sizeof(Data),"ev_FunctionArgument() sizeof Data is too small (%d)", sizeof(signed int));
	EV_ASSERT1(sizeof(int) <= sizeof(Data),"ev_FunctionArgument() sizeof Data is too small (%d)", sizeof(int));
	EV_ASSERT1(sizeof(float) <= sizeof(Data),"ev_FunctionArgument() sizeof Data is too small (%d)",sizeof(float));
	Size = sizeof(unsigned int) / sizeof(evBASEWORD);
	DataType = FADT_Int32;
}

ev_FunctionArgument::
ev_FunctionArgument(int datasize, ev_FunctionArgDataType dtype, evBASEWORD *ptr, boolean copy)
{
	Init(datasize, dtype, ptr, copy);
}

ev_FunctionArgument::
ev_FunctionArgument(unsigned int data)
{
	Init(data);
}

ev_FunctionArgument::
~ev_FunctionArgument()
{
	if (IsCopy && IsPointer) {
		if (Data != NULL) {
			delete [] Data;
		}
	}
	Data = NULL;
	Size = 0;
	IsPointer = false;
	IsCopy = false;
}

int ev_FunctionArgument::
Fill(evBASEWORD *ptr)
{
	if (Size) {
		evBASEWORD *from = (IsPointer ? Data : (evBASEWORD *) &Data);
		memcpy(ptr, from, Size * sizeof(evBASEWORD));

		switch( DataType ) {
		    case FADT_Preswapped:
		    case FADT_Int16:
			break;
		    case FADT_Int32:
		    case FADT_Float:
			SWAP_2_SHORTS_ARRAY( ptr, Size >> 1 );
			break;
		    case FADT_Int64:
		    case FADT_Double:
			SWAP_4_SHORTS_ARRAY( ptr, Size >> 2 );
			break;
		    case FADT_Int8:
		    case FADT_Unknown:
		    default:
			EV_ASSERT0( 0, "Error: Unsupported data type used in ev_FunctionArgument." );
			break;
		}
	}
	return Size;
}

void ev_FunctionArgument::
DebugDump()
{
	fprintf(stderr,"ev_FunctionArgument: Size = %04d IsPointer = %02d Data = %0*p", 
		Size, IsPointer, int(sizeof(evBASEWORD*)<<1), Data);

	if (IsPointer) {
		evBASEWORD *ptr = Data;
		for(int cnt = 0; cnt < Size; cnt++) {
			if (!(cnt & 0x3)) {
				fprintf(stderr," 0x");
			}
			fprintf(stderr,"%04X",*ptr++);
		}
	}

	fprintf(stderr,"\n");
}

// -------------------------------- ev_FunctionPacket --------------------------------------------

ev_FunctionPacket::
ev_FunctionPacket(int opcode, int numberofargs) : OpCode(opcode)
{
	Args = new  ev_FunctionArgument *[numberofargs];
	if (Args != NULL) {
		NumberOfArgs = numberofargs;
		for(int cnt = 0; cnt < numberofargs; cnt++) {
			Args[cnt] = NULL;
		}
	}
}

ev_FunctionPacket::
~ev_FunctionPacket()
{
	if (Args != NULL) {
		for(int cnt = 0; cnt < NumberOfArgs; cnt++) {
			if (Args[cnt] != NULL) {
				delete Args[cnt];
				Args[cnt] = NULL;
			}
		}
		delete [] Args;
	}
}
boolean ev_FunctionPacket::
Add(int location, int datasize, ev_FunctionArgDataType dtype, evBASEWORD *ptr, boolean copy)
{
	if (location >= NumberOfArgs) return FALSE;
	if (Args == NULL) return FALSE;
	if (Args[location] != NULL) return FALSE;
	Args[location] = new ev_FunctionArgument(datasize, dtype, ptr, copy);
	return((boolean) (Args[location] != NULL));
}

boolean ev_FunctionPacket::
Add(int location, unsigned int data)
{
	if (location >= NumberOfArgs) return FALSE;
	if (Args == NULL) return FALSE;
	if (Args[location] != NULL) return FALSE;
	Args[location] = new ev_FunctionArgument(data);
	return((boolean) (Args[location] != (ev_FunctionArgument *) NULL));
}

boolean ev_FunctionPacket::
Add(int location, int data)
{
	return(Add(location, *((unsigned int *) &(data)))); // have to convert the argument type without converting the content
}
boolean ev_FunctionPacket::
Add(int location, float data)
{
    return(Add(location, sizeof(float), FADT_Float, (evBASEWORD *) &data, TRUE));
}

boolean ev_FunctionPacket::
Add(int location, unsigned short data) // Hopefully this is not common
{
	return(Add(location, sizeof(short), FADT_Int16, (evBASEWORD *) &data, TRUE));
}
int ev_FunctionPacket::
SizeOf()
{
	int size = 0;
	size++;	// number of evBASEWORD
	if (Args != NULL) {
		for(int cnt = 0; cnt < NumberOfArgs; cnt++) {
			EV_ASSERT2(Args[cnt] != NULL, "Args[%d] should not be NULL 0x%02X", cnt, OpCode);
			size += Args[cnt]->SizeOf();
		}
	}
	return size;
}

int ev_FunctionPacket::
Fill(evBASEWORD *ptr)
{
	int size = 0;
	*ptr++ = (evBASEWORD) OpCode;
	size++;	// number of evBASEWORD
	if (Args != NULL) {
		for(int cnt = 0; cnt < NumberOfArgs; cnt++) {
			EV_ASSERT2(Args[cnt] != NULL, "Args[%d] should not be NULL 0x%02X", cnt, OpCode);
			int asize = Args[cnt]->Fill(ptr);
			size += asize;
			ptr += asize;
		}
	}
	return size;
}

void ev_FunctionPacket::
GetData (evBASEWORD *Buffer, int offset)
{
	Args[offset] -> Fill (Buffer);
}

void ev_FunctionPacket::
DebugDump()
{
	fprintf(stderr,"ev_FunctionPacket: OpCode = 0x%02X Number of Args = %03d Args = %p\n",
		 OpCode, NumberOfArgs, Args);

	if (NumberOfArgs && Args != NULL) {
		for(int cnt = 0; cnt < NumberOfArgs; cnt++) {
			fprintf(stderr,"  %03d : ", cnt);
			if (Args[cnt] != NULL) {
				Args[cnt]->DebugDump();
			} else {
				fprintf(stderr," NULL \n");
			}
		}
	}

}

// ---------------------------- ev_FunctionPacketList  -------------------------------------

ev_FunctionPacketList::
ev_FunctionPacketList(ev_FunctionPacket *ptr) : This(ptr), Prev(this), Next(this)
{
}


ev_FunctionPacketList::
~ev_FunctionPacketList()
{
	if (This != NULL) delete This;
	This = NULL;
	Next = NULL;
	Prev = NULL;
}


void ev_FunctionPacketList::
Add(ev_FunctionPacketList *Node)
{
	if (Node != NULL) {
		Next->Prev = Node;
		Node->Next = Next;
		Next = Node;
		Node->Prev = this;
	}
}

void ev_FunctionPacketList::
Delete()
{
	if(Next->This != NULL) {
		Next->Delete();
		delete Next;
		Next = this;
		Prev = this;
	}
}

int ev_FunctionPacketList::
SizeOf()
{
	int size = 0;
	if(Next->This != NULL) {
		size += Next->SizeOf();
	}
	if (This != NULL) {
		size += This->SizeOf();
	}
	return(size);
}

int ev_FunctionPacketList::
Fill(evBASEWORD *ptr)
{
	int size = 0;
	if(Next->This != NULL) {
		size += Next->Fill(ptr);
	}
	if (This != NULL) {
		ptr += size;
		size += This->Fill(ptr);
	}
	return(size);
}

void ev_FunctionPacketList::
DebugDump()
{
	if(Next->This != NULL) {
		Next->DebugDump();
	}
	if (This != NULL) {
		This->DebugDump();
	}
}

// ---------------------------- ev_ActionPacket -------------------------------------

ev_ActionPacket::
ev_ActionPacket() : List(NULL)
{
	Ptr = NULL;
	Size = 0;
//	Add(ev_TM_SET_ACTIVE_HEAD(1));
}


ev_ActionPacket::
ev_ActionPacket(int wordsize, evBASEWORD *ptr) : List(NULL)
{
	Ptr = NULL;
	Size = 0;
	if (ptr != NULL) {
		Ptr = new evBASEWORD[wordsize];
		if (Ptr != NULL) {
			Size = wordsize;
			memcpy(Ptr, ptr, wordsize * sizeof(evBASEWORD));
		}
	}
}

ev_ActionPacket::
~ev_ActionPacket()
{
	if (Ptr != NULL) {
		delete [] Ptr;
	}
	Ptr = NULL;
	Size = 0;

	List.Delete();
}
void ev_ActionPacket::
Add(ev_FunctionPacket *ptr)
{
	List.Add(new ev_FunctionPacketList(ptr));
}


#include <ev_stored_state.h>

enum eve_AP_PrintType {
    APP_ENDType,
    APP_SHORT,
    APP_SHORT_STRING,
    APP_LONG,
    APP_LONG_STRING,
    APP_FLOAT
};

void get_cps_func_info (unsigned short *Buf, eve_AP_PrintType *info, const char **str, char **strings) 
{
    int info_ind = 0, strings_ind = 0;
    unsigned int flags;
    if ( (Buf[0] >= DPS_EOP) && (Buf[0] <= DPS_FCT_LST_SIZE))	//	DPS ??
	{
		switch (Buf[0]) 
		{
			case PPS_CH_WORD:
				*str = "PPS_CH_WORD";
				info[info_ind++] = APP_SHORT;
				break;
			case PPS_CH_SET:
				*str = "PPS_CH_SET";
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_LONG;
				break;
			case TM_ACTIVE_SITES:
				*str = "TM_ACTIVE_SITES";
				info[info_ind++] = APP_LONG;
				break;
			case PPS_CONN_CHAN:
				*str = "PPS_CONN_CHAN";
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_SHORT;
				break;
			case PPS_CONN_GROUP:
				*str = "PPS_CONN_GROUP";
				info[info_ind++] = APP_SHORT_STRING;
				sprintf (strings[strings_ind++], "%s", Buf[1] == PPS_ON_ALL_CHAN ? "PPS_ON_ALL_CHAN" : 
					(Buf[1] == PPS_ON_CHAN ? "PPS_ON_CHAN" : "????"));
				info[info_ind++] = APP_SHORT_STRING;
				sprintf (strings[strings_ind++], "%s", Buf[2] & PPS_AS_INDEPENDENT ? "PPS_AS_INDEPENDENT" : 
					(Buf[2] & PPS_AS_PARALLEL ? "PPS_AS_PARALLEL" : "????"));
				break;
			case PPS_SET_CHAN_MVI_MODE:
				*str = "PPS_SET_CHAN_MVI_MODE";
				info[info_ind++] = APP_LONG_STRING;
				memcpy (&flags, &Buf[1], sizeof(unsigned int));
				if (flags & PPS_F_STMT_MEAS_I_MAX)
					sprintf (strings[strings_ind++], "%s", "PPS_F_STMT_MEAS_I_MAX");
				else if (flags & PPS_F_STMT_MEAS_V_MAX)
					sprintf (strings[strings_ind++], "%s", "PPS_F_STMT_MEAS_V_MAX");
				else
					sprintf (strings[strings_ind++], "%s", "????");
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_SET_CHAN_FVI_MODE:
				*str = "PPS_SET_CHAN_FVI_MODE";
				info[info_ind++] = APP_LONG;
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_LONG;
				memcpy (&flags, &Buf[1], sizeof (unsigned int));
				if (flags & PPS_F_STMT_MAX)
					info[info_ind++] = APP_FLOAT;
				if (flags & (PPS_F_STMT_MEAS_MS_MAX | PPS_F_STMT_MEAS_V_MAX))
					info[info_ind++] = APP_FLOAT;
				if (flags & PPS_F_STMT_MEAS_I_MAX)
					info[info_ind++] = APP_FLOAT;
				break;
			case PPS_MEAS_CHAN_X:
				*str = "PPS_MEAS_CHAN_X";
				info[info_ind++] = APP_SHORT;
				if (Buf[1] & PPS_MEASURE_AVERAGE)
					info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_SHORT;
				if (Buf[1] & PPS_MEASURE_AVERAGE)
					info[info_ind++] = APP_FLOAT;
				break;
			case PPS_SET_CHAN_CLAMPS:
				*str = "PPS_SET_CHAN_CLAMPS";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_SET_CHAN_V_CLAMPS:
				*str = "PPS_SET_CHAN_V_CLAMPS";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_INTERNAL_WAIT:
				*str = "PPS_INTERNAL_WAIT";
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_SET_CHAN_I_CLAMPS:
				*str = "PPS_SET_CHAN_I_CLAMPS";
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_SET_CHAN_VLOOP_WITH_CAPL:
				*str = "PPS_SET_CHAN_VLOOP_WITH_CAPL";
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_FLOAT;
				break;
			case PPS_DISCONN_CHAN:
				*str = "PPS_DISCONN_CHAN";
				break;
			case PPS_GATE_CHAN:
				*str = "PPS_GATE_CHAN";
				info[info_ind++] = APP_SHORT;
				break;
			case PPS_RD_STATUS:
				*str = "PPS_RD_STATUS";
				break;
			case TM_SET_ACTIVE_HEAD:
				*str = "TM_SET_ACTIVE_HEAD";
				info[info_ind++] = APP_SHORT;
				break;
			default:
				*str = "..";
				break;
		}
    }
    else
		*str = "...";

    info[info_ind++] = APP_ENDType;
}

void get_dps_func_info (unsigned short *Buf, eve_AP_PrintType *info, const char **str) 
{
    int info_ind = 0, ii;
    if ( (Buf[0] >= DPS_EOP) && (Buf[0] <= DPS_FCT_LST_SIZE))
	{
      	switch (Buf[0]) 
		{
			case DPS_CSET:
				*str = "DPS_CSET";
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_LONG;
				break;
			case DPS_SSET:
				*str = "DPS_SSET";
				info[info_ind++] = APP_SHORT;
				break;
			case TM_SET_ACTIVE_HEAD:
				*str = "TM_SET_ACTIVE_HEAD";
				info[info_ind++] = APP_SHORT;
				break;
			case DPS_DISCON:
				*str = "DPS_DISCON";
				info[info_ind++] = APP_SHORT;
				break;
			case DPS_CAP:
				*str = "DPS_CAP";
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_HD_CON:
				*str = "DPS_HD_CON";
				info[info_ind++] = APP_SHORT;
				break;
			case DPS_FI:
				*str = "DPS_FI";
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_FI_MX:
				*str = "DPS_FI_MX";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_FV:
				*str = "DPS_FV";
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_FV_MX:
				*str = "DPS_FV_MX";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_MS_I:
				*str = "DPS_MS_I";
				break;
			case DPS_MS_I_MX:
				*str = "DPS_MS_I_MX";
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_MS_I_LM:
				*str = "DPS_MS_I_LM";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_MS_V:
				*str = "DPS_MS_V";
				break;
			case DPS_CLAMPS:
				*str = "DPS_CLAMPS";
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				info[info_ind++] = APP_FLOAT;
				break;
			case DPS_RD_STATUS:
				*str = "DPS_RD_STATUS";
				info[info_ind++] = APP_SHORT;
				for (ii = 0; ii < Buf[1]; ii++)
					info[info_ind++] = APP_SHORT;
				break;
			case DPS_MM_VBL_AVG:
				*str = "DPS_MM_VBL_AVG";
				info[info_ind++] = APP_SHORT;
				info[info_ind++] = APP_SHORT;
				break;
			case DPS_GATE:
				*str = "DPS_GATE";
				info[info_ind++] = APP_SHORT;
				break;
			default:
				*str = "..";
				break;
		}
    }
    else
		*str = "...";

    info[info_ind++] = APP_ENDType;
}

#ifdef	CTMUX_UNCANCELLED
void get_ctmux_func_info (unsigned short *Buf, eve_AP_PrintType *info, char **str) 
{
    int info_ind = 0, ii;

    if ( (Buf[0] >= TMU_EOAP) && (Buf[0] <= LAST_TMU_OPCODE))
	{
      	switch ( Buf[ 0 ] ) 
		{
			case TMU_PLUS_INIT:
				*str = "TMU_PLUS_INIT";
				break;
			case TMU_PLUS_STATUS:
				*str = "TMU_PLUS_STATUS";
				break;
			case TMU_PLUS_INVENTORY:
				*str = "TMU_PLUS_INVENTORY";
				break;
			case TMU_PLUS_SET_DEFAULT_LEVELS:
				*str = "TMU_PLUS_SET_DEFAULT_LEVELS";
				break;
			case TMU_PLUS_START_LEVEL:
				*str = "TMU_PLUS_START_LEVEL";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_STOP_LEVEL:
				*str = "TMU_PLUS_STOP_LEVEL";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_MEAS_TIME:
				*str = "TMU_PLUS_MEAS_TIME";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_FILTER_MAX:
				*str = "TMU_PLUS_FILTER_MAX";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_FILTER_MIN:
				*str = "TMU_PLUS_FILTER_MIN";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_FILTER:
				*str = "TMU_PLUS_FILTER";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_SAMPLE_SIZE:
				*str = "TMU_PLUS_SAMPLE_SIZE";
				info[info_ind++] = APP_LONG;
				break;
			case TMU_PLUS_MEAS_STROBE_V:
				*str = "TMU_PLUS_MEAS_STROBE_V";
				break;
			case TMU_PLUS_STROBE_V_START:
				*str = "TMU_PLUS_STROBE_V_START";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_STROBE_V_STOP:
				*str = "TMU_PLUS_STROBE_V_STOP";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_STROBE_V_STEP:
				*str = "TMU_PLUS_STROBE_V_STEP";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_CHAN_ID:
				*str = "TMU_PLUS_CHAN_ID";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM_MODE:
				*str = "TMU_PLUS_ARM_MODE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM_SEQ:
				*str = "TMU_PLUS_ARM_SEQ";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM_START_CHAN:
				*str = "TMU_PLUS_ARM_START_CHAN";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM_STOP_CHAN:
				*str = "TMU_PLUS_ARM_STOP_CHAN";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM1_EDGE:
				*str = "TMU_PLUS_ARM1_EDGE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_ARM2_EDGE:
				*str = "TMU_PLUS_ARM2_EDGE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_START_COUNT:
				*str = "TMU_PLUS_START_COUNT";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_STOP_COUNT:
				*str = "TMU_PLUS_STOP_COUNT";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_STROBE_V_ARM_CHAN:
				*str = "TMU_PLUS_STROBE_V_ARM_CHAN";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_STROBE_V_ARM_EDGE:
				*str = "TMU_PLUS_STROBE_V_ARM_EDGE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_GET_SAMPLE_COUNT:
				*str = "TMU_PLUS_GET_SAMPLE_COUNT";
				break;
			case TMU_PLUS_GET_TIME_MAX:
				*str = "TMU_PLUS_GET_TIME_MAX";
				break;
			case TMU_PLUS_GET_TIME_MIN:
				*str = "TMU_PLUS_GET_TIME_MIN";
				break;
			case TMU_PLUS_GET_TIME_STD_DEV:
				*str = "TMU_PLUS_GET_TIME_STD_DEV";
				break;
			case TMU_PLUS_GET_TIME_RANGE:
				*str = "TMU_PLUS_GET_TIME_RANGE";
				break;
			case TMU_PLUS_GET_TIME_AVE:
				*str = "TMU_PLUS_GET_TIME_AVE";
				break;
			case TMU_PLUS_GET_TIME_JITTER:
				*str = "TMU_PLUS_GET_TIME_JITTER";
				break;
			case TMU_PLUS_GET_TIME_DATA:
				*str = "TMU_PLUS_GET_TIME_DATA";
				break;
			case TMU_PLUS_ARM_GATING:
				*str = "TMU_PLUS_ARM_GATING";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_GET_VOLTAGE_DATA:
				*str = "TMU_PLUS_ARM_GATING";
				break;
			case TMU_PLUS_PULSE_TYPE:
				*str = "TMU_PLUS_PULSE_TYPE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_INPUT1_HIGH_PEAK:
				*str = "TMU_PLUS_INPUT1_HIGH_PEAK";
				break;
			case TMU_PLUS_INPUT1_HIGH_FLAT:
				*str = "TMU_PLUS_INPUT1_HIGH_FLAT";
				break;
			case TMU_PLUS_INPUT1_LOW_PEAK:
				*str = "TMU_PLUS_INPUT1_LOW_PEAK";
				break;
			case TMU_PLUS_INPUT1_LOW_FLAT:
				*str = "TMU_PLUS_INPUT1_LOW_FLAT";
				break;
			case TMU_PLUS_INPUT2_HIGH_PEAK:
				*str = "TMU_PLUS_INPUT2_HIGH_PEAK";
				break;
			case TMU_PLUS_INPUT2_HIGH_FLAT:
				*str = "TMU_PLUS_INPUT2_HIGH_FLAT";
				break;
			case TMU_PLUS_INPUT2_LOW_PEAK:
				*str = "TMU_PLUS_INPUT2_LOW_PEAK";
				break;
			case TMU_PLUS_INPUT2_LOW_FLAT:
				*str = "TMU_PLUS_INPUT2_LOW_FLAT";
				break;
			case TMU_PLUS_START:
				*str = "TMU_PLUS_START";
				break;
			case TMU_PLUS_START_INT_CAL:
				*str = "TMU_PLUS_START_INT_CAL";
				break;
			case TMU_PLUS_START_EXT_CAL:
				*str = "TMU_PLUS_START_EXT_CAL";
				break;
			case TMU_PLUS_GET_INT_CAL_STS:
				*str = "TMU_PLUS_GET_INT_CAL_STS";
				break;
			case TMU_PLUS_GET_EXT_CAL_STS:
				*str = "TMU_PLUS_GET_EXT_CAL_STS";
				break;
			case TMU_PLUS_SET_TIMEOUT:
				*str = "TMU_PLUS_SET_TIMEOUT";
				info[info_ind++] = APP_FLOAT;
				break;
			case TMU_PLUS_STORE_STATE:
				*str = "TMU_PLUS_STORE_STATE";
				info[info_ind++] = APP_SHORT;
				break;
			case TMU_PLUS_LOAD_STATE:
				*str = "TMU_PLUS_LOAD_STATE";
				info[info_ind++] = APP_SHORT;
				break;
			default:
				*str = "..";
				break;
		}
    }
    else
		*str = "...";

    info[info_ind++] = APP_ENDType;

}
#endif

boolean ev_ActionPacket::
SendPrep(ev_TM_Id *tm_info, int num_info)
{
	int valid_tm = 0;
	int ii = 0; 
	for ( ii = 0; ii < num_info; ii++)
	    valid_tm |= tm_info[ii].Valid ();
	if (!valid_tm) return FALSE;

//    if (!set_tpa_processing_ap (TRUE)) return FALSE;;
	HWBusSemaphore sem;

        *(( evBASEWORD * volatile ) (CR_GL_ADDR + 0x4)) = 0x0000;    // clear all crates multicast masks

	for (ii = 0; ii < num_info; ii++)
        {
            if (tm_info[ii].Valid ()) {
                *(( evBASEWORD * volatile ) (tm_info[ii].CrateAddr + 0x4)) = tm_info[ii].EnableBit; // enable this TM for multicast
                *(( evBASEWORD * volatile ) (tm_info[ii].CrateAddr + 0x2)) = 0xFFFF;    // wake up TMs
            }
        }
        *(( evBASEWORD * volatile ) (TM_GL_ADDR + 0x4)) = 0x0000;    // clear all TMs select vector read registers
        *(( evBASEWORD * volatile ) (TM_MC_ADDR + 0x4)) = 0x0026;    // multicast to select vector read register
        *(( evBASEWORD * volatile ) (TM_GL_ADDR + 0xA)) = 0x0001;    // set all TMs vector read mode
        Done();
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
		Current_SS_Open -> Write (ev_sb_blk::TM_ActionPacket, (int) TM_ActionPacket_BLK::Prep, 
						reinterpret_cast<uintptr_t>(tm_info), num_info * EV_TM_ID_NUM_INTS, 0, 0); // 32_to_64_porting
	if (TR_DEBUG(HWP_SOFTWARE, BIT_28, 0)) {
	    fprintf (stderr, "SendPrep\n");
	    for (int aa = 0; aa < num_info; aa++)
		tm_info[aa].Print ();
	}

//    set_tpa_processing_ap (FALSE);
	return TRUE;
}

boolean ev_ActionPacket::
SendPacket(ev_TM_Id tm_info)
{
	if (!tm_info.Valid ()) return FALSE;
    
//    if (!set_tpa_processing_ap (TRUE)) return FALSE;;
	HWBusSemaphore sem;

	 evBASEWORD * volatile ptr = (evBASEWORD * volatile) (AP_INPUT_TM + tm_info.BaseAddr);
	if (Ptr != NULL) {
		*ptr = Size + 2 ;
		for(int cnt = 0; cnt < Size; cnt++) {
			*ptr = Ptr[cnt];
		}
		*ptr = DPS_EOP;
	} else {
		int size = List.SizeOf();
		evBASEWORD *Buf = new evBASEWORD[size];
		List.Fill(Buf);
		*ptr = size + 2;
		for(int cnt = 0; cnt < size; cnt++) {
			*ptr = Buf[cnt];
		}
		*ptr = DPS_EOP;
		if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	   		Current_SS_Open -> Write (ev_sb_blk::TM_ActionPacket, (int) TM_ActionPacket_BLK::DpsPacket, reinterpret_cast<uintptr_t>(&tm_info), EV_TM_ID_NUM_INTS, reinterpret_cast<uintptr_t>(Buf), size); // 32_to_64_porting
		delete [] Buf;
	}

//    set_tpa_processing_ap (FALSE);

	if (TR_DEBUG(HWP_SOFTWARE, BIT_28, 0))
	    PrintPacket (&tm_info);
	return TRUE;  
}

boolean ev_ActionPacket::
SendFinished(unsigned short *data, int num_data)
{

//    if (!set_tpa_processing_ap (TRUE)) return FALSE;;
	HWBusSemaphore sem;

	 evBASEWORD * volatile ptr = (evBASEWORD * volatile) TM_CMD_REG;// set the command register address

	*ptr = 0x40; 			// Action Packet Done
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
		Current_SS_Open -> Write (ev_sb_blk::TM_ActionPacket, (int) TM_ActionPacket_BLK::Command, 
						NULL, 0, (unsigned32 *)data, num_data);

//    set_tpa_processing_ap (FALSE);

	if (TR_DEBUG(HWP_SOFTWARE, BIT_28, 0))
	    fprintf (stderr, "SendFinished Multicast\n\n");
	return TRUE;  
}

boolean ev_ActionPacket::
Send(ev_TM_Id tm_info)// Not done yet
{
	if (!tm_info.Valid ()) return FALSE;

	if (ev_tpa_pause_flag)  // LTXun20196
	   return TRUE;
    
//    if (!set_tpa_processing_ap (TRUE)) return FALSE;;
	HWBusSemaphore sem;

	*(( evBASEWORD * volatile ) (CR_GL_ADDR + 0x4)) = 0x0000;    // clear all crates multicast masks
	*(( evBASEWORD * volatile ) (tm_info.CrateAddr + 0x4)) = tm_info.EnableBit; // enable this TM for multicast
	*(( evBASEWORD * volatile ) (tm_info.CrateAddr + 0x2)) = 0xFFFF;    // wake up TMs
	*(( evBASEWORD * volatile ) (TM_GL_ADDR + 0x4)) = 0x0000;    // clear all TMs select vector read registers
	*(( evBASEWORD * volatile ) (TM_MC_ADDR + 0x4)) = 0x0026;    // multicast to select vector read register
	*(( evBASEWORD * volatile ) (TM_GL_ADDR + 0xA)) = 0x0001;    // set all TMs vector read mode
	Done();
	
	evBASEWORD * volatile ptr = (evBASEWORD * volatile) AP_INPUT;        // set the action packet data fifo address
	if (Ptr != NULL) {
		*ptr = Size + 2 ;
		for(int cnt = 0; cnt < Size; cnt++) {
			*ptr = Ptr[cnt];
		}
		*ptr = DPS_EOP;
	} else {
		int size = List.SizeOf();
		evBASEWORD *Buf = new evBASEWORD[size];
		List.Fill(Buf);
		*ptr = size + 2;
		for(int cnt = 0; cnt < size; cnt++) {
			*ptr = Buf[cnt];
		}
		*ptr = DPS_EOP;
		if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	   		Current_SS_Open -> Write (ev_sb_blk::TM_ActionPacket, (int)TM_ActionPacket_BLK::Dps, reinterpret_cast<uintptr_t>(&tm_info), EV_TM_ID_NUM_INTS, reinterpret_cast<uintptr_t>(Buf), size); // 32_to_64_porting
		delete [] Buf;
	}
	
	ptr = (evBASEWORD *) TM_CMD_REG;// set the command register address
	*ptr = 0x40; 			// Action Packet Done

//    set_tpa_processing_ap (FALSE);

	if (TR_DEBUG(HWP_SOFTWARE, BIT_28, 0))
	    PrintPacket (&tm_info);
	return TRUE;  
}


boolean ev_ActionPacket::
Send(ev_TM_Id *tm_info, int num_info)
{


	if (ev_tpa_pause_flag)   // LTXun20196
           return TRUE;
 
	int valid_tm = 0;
	int ii = 0;
	for ( ii = 0; ii < num_info; ii++)
	    valid_tm |= tm_info[ii].Valid ();
	if (!valid_tm) return FALSE;
        
//    if (!set_tpa_processing_ap (TRUE)) return FALSE;;
	HWBusSemaphore sem;

        *(( evBASEWORD * volatile ) (CR_GL_ADDR + 0x4)) = 0x0000;    // clear all crates multicast masks

	for (ii = 0; ii < num_info; ii++)
	{
            if (tm_info[ii].Valid ()) {
                *(( evBASEWORD * volatile ) (tm_info[ii].CrateAddr + 0x4)) = tm_info[ii].EnableBit; // enable this TM for multicast
                *(( evBASEWORD * volatile ) (tm_info[ii].CrateAddr + 0x2)) = 0xFFFF;    // wake up TMs
            }
	}
        *(( evBASEWORD * volatile ) (TM_GL_ADDR + 0x4)) = 0x0000;    // clear all TMs select vector read registers
        *(( evBASEWORD * volatile ) (TM_MC_ADDR + 0x4)) = 0x0026;    // multicast to select vector read register
        *(( evBASEWORD * volatile ) (TM_GL_ADDR + 0xA)) = 0x0001;    // set all TMs vector read mode
        Done();
 
        evBASEWORD * volatile ptr = (evBASEWORD * volatile) AP_INPUT;        // set the action packet data fifo address
        if (Ptr != NULL) {
                *ptr = Size + 2 ;
                for(int cnt = 0; cnt < Size; cnt++) {
                        *ptr = Ptr[cnt];
                }
                *ptr = DPS_EOP;
        } else {
                int size = List.SizeOf();
                evBASEWORD *Buf = new evBASEWORD[size];
                List.Fill(Buf);
                *ptr = size + 2;
                for(int cnt = 0; cnt < size; cnt++) {
                        *ptr = Buf[cnt];
                }
                *ptr = DPS_EOP;

                if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	   		Current_SS_Open -> Write (ev_sb_blk::TM_ActionPacket, (int) TM_ActionPacket_BLK::Dps, reinterpret_cast<uintptr_t>(tm_info), num_info * EV_TM_ID_NUM_INTS, reinterpret_cast<uintptr_t>(Buf), size); // 32_to_64_porting
                delete [] Buf;
        }
 
        ptr = (evBASEWORD *) TM_CMD_REG;// set the command register address
        *ptr = 0x40;                    // Action Packet Done
 
//        set_tpa_processing_ap (FALSE);

	if (TR_DEBUG(HWP_SOFTWARE, BIT_28, 0)) {
	    if (TR_DEBUG(HWP_SOFTWARE, BIT_29, 0))
		for (ii = 0; ii < num_info; ii++)
		    tm_info[ii].Print ();
	    PrintPacket (&tm_info[0]);
	}
        return TRUE;
}


void ev_ActionPacket::
PrintPacket (ev_TM_Id *tm_info)
{
    int dps_used = 0;
	
    if (TR_DEBUG(HWP_SOFTWARE, BIT_29, 0))
		tm_info[0].Print ();
    if (Ptr != NULL) {
		}
    else {
		int size = List.SizeOf();
		unsigned int lstorage;
		float fstorage;
		const char *str = "";
		char str0[512], str1[512], str2[512];
		char *strings[3] = {str0, str1, str2};
		//	char strings[8][512];
		eve_AP_PrintType info[8]; /* max num arguments to a function packet */
		evBASEWORD *Buf = new evBASEWORD[size];
		List.Fill(Buf);
		fprintf( stderr, "%05d = 0x%04X Size\n", size + 2, size + 2);
		for (int ii = 0; ii < size;) {

			switch ( tm_info->tmType )
			{
#ifdef CTMUX_UNCANCELLED
				case EVi_CTMUX :
					get_ctmux_func_info (&Buf[ii], info, &str );
					break;
#endif

				case EVi_CPS :
				case EVi_ECPS :
				case EVi_PPS :
					get_cps_func_info (&Buf[ii], info, &str, strings);
					break;

				case EVi_DPS :
				default:
					get_dps_func_info (&Buf[ii], info, &str);
					break;

			}

			fprintf( stderr, "%05d = 0x%04X %s\n", Buf[ii], Buf[ii], str);
			ii += 1;
			int index = 0, cont = 1, string_ind = 0;
			while (cont) {
				switch (info[index]) {
					case APP_SHORT:
						fprintf ( stderr, "%05d = 0x%04X  %d\n", Buf[ii], Buf[ii], Buf[ii]);
						ii += 1;
						break;
					case APP_SHORT_STRING:
						fprintf ( stderr, "%05d = 0x%04X  %s (%d)\n", Buf[ii], Buf[ii], strings[string_ind++], Buf[ii]);
						ii += 1;
						break;
					case APP_LONG:
						memcpy (&lstorage, &Buf[ii], sizeof(unsigned int));
						fprintf ( stderr, "%05d = 0x%04X\n", Buf[ii], Buf[ii]);
						ii += 1;
						fprintf ( stderr, "%05d = 0x%04X  0x%08X\n", Buf[ii], Buf[ii], lstorage);
						ii += 1;
						break;
					case APP_LONG_STRING:
						memcpy (&lstorage, &Buf[ii], sizeof(unsigned int));
						fprintf ( stderr, "%05d = 0x%04X  %s\n", Buf[ii], Buf[ii], strings[string_ind++]);
						ii += 1;
						fprintf ( stderr, "%05d = 0x%04X  0x%08X\n", Buf[ii], Buf[ii], lstorage);
						ii += 1;
						break;
					case APP_FLOAT:
						memcpy (&fstorage, &Buf[ii], sizeof(float));
						fprintf ( stderr, "%05d = 0x%04X\n", Buf[ii], Buf[ii]);
						ii += 1;
						fprintf ( stderr, "%05d = 0x%04X  %2.9f\n", Buf[ii], Buf[ii], fstorage);
						ii += 1;
						break;
					case APP_ENDType:
					default:
						cont = 0;
						break;
				}
			index++;
			}
		}
		fprintf( stderr, "%05d = 0x%04X EOAP\n\n", DPS_EOP, DPS_EOP);
		delete [] Buf;
    }
}


boolean ev_ActionPacket::
Done()
{
	evBASEWORD * volatile StatusPtr = (evBASEWORD * volatile) CR_CMD_REG; // just a hack for now.
	volatile evBASEWORD Status = 0;
	int cnt = 0;
	while((Status = *StatusPtr) && !ev_tpa_pause_flag) {
		TR_DEBUG1(HWP_SOFTWARE,BIT_0, FALSE,"In Done: Waiting: %08X", Status);
		if (cnt > 10) ev_delay(1e-5);
		cnt++;
	}

	return TRUE;	// not done yet
}

