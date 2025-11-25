
#include <stdio.h>
#include <force_trap.h>
#include <BootProm.hxx>
#include <string.h>

static int
clk1_set(float *time, unsigned long **ret)
{
	CLK1_Flag = 0;
	PCCchip2Ptr->CounterControl = PCCchip2Ptr->CounterControl & 0xFFFFFCFFul;  /* stop the timer first */
	PCCchip2Ptr->Counter2 = 0;	/* clear the counter */
	PCCchip2Ptr->Compare2 = (unsigned long) (*time * (float) 1.0e6);
	PCCchip2Ptr->CounterControl = PCCchip2Ptr->CounterControl | 0x00000500ul;  /* restart the counter */
	if (ret != NULL) { /* counter return value required */
		*ret = (unsigned long *) &CLK1_Flag;
	}
	return(1);		
}


static int
clk1_read(void *, float *ret)
{
	/* Using PCCchip2's Counter #2 as clk1. The values are in 1us */
	if (ret != NULL) {
		*ret = (float) ((float) (PCCchip2Ptr->Counter2) / (float) 1.0e6);
	}
	return(1);
}

static int
clk1_stop(void *, unsigned long *ret)
{
	PCCchip2Ptr->CounterControl = PCCchip2Ptr->CounterControl & 0xFFFFFCFFul;  /* stop the timer first */
	CLK1_Flag = 1;
	if (ret != NULL) {
		*ret = (unsigned long) ((float) (PCCchip2Ptr->Counter2) / (float) 1.0e6);
	}
	return(1);
}

static int
read_clock(void *, float *ret)
{
	unsigned long val1, val2;
	float temp;

	val1 = SYSTEM_count;
	temp = ((float) VMEChip2Ptr->Timer1Counter / (float) 1.0e6);
	val2 = SYSTEM_count;
	if (val1 != val2) { /* timer rolled */
		temp = ((float) VMEChip2Ptr->Timer1Counter / (float) 1.0e6);
	}

	if (ret != NULL) {
		*ret = ( ( (float) val1 / 10.0 ) + temp );
	}
	return(1);
}


static int
clockd_read(void *, double *ret)
{
        unsigned long val1, val2;
        double temp;

        val1 = SYSTEM_count;
        temp = ((double) VMEChip2Ptr->Timer1Counter / (double) 1.0e6);
        val2 = SYSTEM_count;
        if (val1 != val2) { /* timer rolled */
                temp = ((double) VMEChip2Ptr->Timer1Counter / (double) 1.0e6);
        }

        if (ret != NULL) {
                *ret = ( ( (double) val1 / 10.0 ) + temp );
        }
        return(1);
}


static int
user_config_read(long *index, char *ret)
{
        if (*index >= 0 && *index < sizeof(SRAM_ConfMemoryPtr->ConfigData)) {
		CheckSRAM();
		*ret = SRAM_ConfMemoryPtr->ConfigData[*index];
		return(1);
        } else {
		printf("user_config_read :: Index too big %d > %d \n", *index, sizeof(SRAM_ConfMemoryPtr->ConfigData));
		*ret = 0;
		return(0);
	}
}

static int
user_config_write(long *index, char *data)
{
        if (*index >= 0 && *index < sizeof(SRAM_ConfMemoryPtr->ConfigData)) {
		CheckSRAM();
		SRAM_ConfMemoryPtr->ConfigData[*index] = *data;
		SRAM_MemoryPtr->CheckSum = SRAM_CHECKSUM;
		return(1);
			
        } else {
		printf("user_config_read :: Index too big %d > %d \n", *index, sizeof(SRAM_ConfMemoryPtr->ConfigData));
		return(0);
	}
}


static int
tpa_config(void *, void *data) 
{
	if (data != NULL) {
		ev_tpacpu_config *ptr = (ev_tpacpu_config *) data;	/* fill it with configuration info */
		ptr->slot = GetVMESlot();
		ptr->bootprom_revision = atof(BootPromRelease);
		strcpy(ptr->Message, "MOTOROLA MVME166");
	}
	return(1);
}

static int
cache_enable(void *, void *) 
{
	SetupCache(1);	/* turn cache on */
	return(1);
}

static int
cache_disable(void *, void *)
{
	SetupCache(0);
	return(1);
}


static int
vsb_peek(long *address, long *result) 
{
	if (address != (long *) 0 && result != (long *) 0) {
		if (memory_peek((void *) *address)) {
			*result = 0;
		} else {
			*result = -1;
		}
	} 
	return((int) *result);
}

static int
set_pat_entry(unsigned long *, long *)
{
	/* this does not do anything on this CPU. It is 88k specific */
	return(0);
}

static int
cksum_blk(unsigned long *addr, unsigned long *ret)
{
	if (ret == NULL) {
		return(0);
	}
	unsigned long Sum = CheckSum(addr, (int) *ret);
	*ret = Sum;
	return(1);
}



extern "C" {
int _INCHRW();
int _OUTCHR(char c);
};


static int
write_char(unsigned char *c, void *)
{
	if (c == NULL) {
		return(0);
	}
	_OUTCHR(*c);
	return(1);
}

static int
read_char(void *, unsigned char *ret)
{
	if (ret == NULL) {
		return(0);
	}
	*ret = _INCHRW();
	return(1);
}

static int
vme_interrupt(unsigned char *arg, void *)
{ /* generate a vme interrupt with arg[0] being the level and arg[1] being the level */
fprintf(stderr,"vme_interrupt level %d vector %02X\n", arg[0], arg[1]);
	if (arg[0] <= 7 && arg[0] >= 1) { /* valid vector range */
		unsigned long word = ((arg[0] << 24) & 0xFF000000) | ((arg[1] << 16) & 0x00FF0000);
		VMEChip2Ptr->MiscControl = word;
	}
	return(0); //shut up the compiler
}

typedef struct boot_rout_struct {
        int (*function)(void *, void *);
} boot_rout_type;

boot_rout_type boot_function[] = {
        { (int (*)(void *, void *)) read_clock},
        { (int (*)(void *, void *)) clk1_set },
        { (int (*)(void *, void *)) clk1_stop },
        { (int (*)(void *, void *)) clk1_read },
	{ (int (*)(void *, void *)) user_config_read},
	{ (int (*)(void *, void *)) user_config_write},
	{ (int (*)(void *, void *)) tpa_config},
	{ (int (*)(void *, void *)) cache_enable},
	{ (int (*)(void *, void *)) cache_disable},
	{ (int (*)(void *, void *)) vsb_peek},
	{ (int (*)(void *, void *)) set_pat_entry},
	{ (int (*)(void *, void *)) cksum_blk},
	{ (int (*)(void *, void *)) read_char},
	{ (int (*)(void *, void *)) write_char},
	{ (int (*)(void *, void *)) vme_interrupt},
        { (int (*)(void *, void *)) clockd_read},
};


#define SIZEOF_BOOT_ROUT_TABLE	(sizeof(boot_function)/sizeof(boot_rout_type))

int boot_routine(long routine_id, void *arg, void *ret)
{
        int result = 0;
	if (routine_id < SIZEOF_BOOT_ROUT_TABLE) {
		result = boot_function[routine_id].function(arg,ret);
	} else {
		printf("YEEK ! bad boot_routine number %d\n",routine_id);
	}
        return(result);
}

