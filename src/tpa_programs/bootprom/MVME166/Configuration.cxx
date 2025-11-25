#define CONFIGURATION_CXX_SCCS = "@(#) 2/24/95 8.11 Configuration.cxx LTX";
#include <stdio.h>
#include <BootProm.hxx>
#include <force_trap.h>
#include <tr_typedefs.h>


void
ConfigBoard(int slot)
{
	ConfigVMEChip2(slot);
	ConfigPCCchip2();
	ConfigVSBchip2();
}

void
unConfigBoard()
{
	unConfigVMEChip2();
	unConfigVSBchip2();
	unConfigPCCchip2();
}

void
GreenLED_Off()
{
	unsigned long val = 0x00022000ul;
	VMEChip2Ptr->IOControl |= val;
}

void
GreenLED_On()
{
	unsigned long val = 0xFFFFDFFFul;
	VMEChip2Ptr->IOControl &= val;
}

//LTXun19181 void
//LTXun19181 BlinkGreenLED()
//LTXun19181 {
//LTXun19181 	unsigned long word = VMEChip2Ptr->IOControl;
//LTXun19181 	if (word & 0x00002000) { /* is the GPIOO0 on? */
//LTXun19181 		word = 0xFFFFDFFFul;
//LTXun19181 		VMEChip2Ptr->IOControl &= word;
//LTXun19181 	} else {
//LTXun19181 		word = 0x00022000ul;
//LTXun19181 		VMEChip2Ptr->IOControl |= word;
//LTXun19181 	}
//LTXun19181 }

void
YellowLED_Off()
{
	unsigned long val = 0x00030000ul;
	PCCchip2Ptr->IntControl |= val;
}

void
YellowLED_On()
{
	unsigned long val = 0x00020000ul;
	PCCchip2Ptr->IntControl |= val;
	val = 0xFFFEFFFFul;
	PCCchip2Ptr->IntControl &= val;
}

void
BlinkYellowLED()
{
	unsigned long word = PCCchip2Ptr->IntControl;
	if (word & 0x00010000) { /* is the PCC GPO on? */
		word = 0xFFFEFFFFul;
		PCCchip2Ptr->IntControl &= word;
	} else {
		word = 0x00030000ul;
		PCCchip2Ptr->IntControl |= word;
	}
}

void 
ConfigVMEChip2(int slot)
{
	printf("In ConfigVMEChip2 slot = %d\n", slot);
	/* Before configuring the VMEChip2 we need to grap the VMEbus to make sure */
	/* other masters are not accessing the memory */
	unsigned long val = 0x00002000ul; /* Set DWB to high */
	VMEChip2Ptr->Control2 = VMEChip2Ptr->Control2 | val;
	GreenLED_On();
	YellowLED_On();
	val = 0x00004000ul;
	while ( !(VMEChip2Ptr->Control2 & val ) ) { /* if we do not have the bus , then wait */
		BlinkYellowLED();
		DumpString("Waiting...");
		DumpString("Waiting...");
		DumpString("Waiting...");
	}
	GreenLED_Off();
	YellowLED_Off();

	/* Turn off interface first */
	VMEChip2Ptr->SlaveControl = 0x0ul;

	/* Address start at 8X00 end at 8XFF (16Mb) */
	VMEChip2Ptr->Slave1 = 0x80FF8000ul | (( slot & 0xF) << 24) | ((slot & 0xF) << 8);
	VMEChip2Ptr->SlaveTrans1 = 0x0000FF00ul;	/* map to address 0 (DRAM) 16Mb window */

	VMEChip2Ptr->Slave2 = 0x00000000ul;
	VMEChip2Ptr->SlaveTrans2 = 0x00000000ul;

	/* enable snooping for slave 1 (write-invalidate) and enable all except A24 */
	VMEChip2Ptr->SlaveControl = 0x000005EFul;

	/* Turn off interface first */
	val = 0xFFF0FFFFul;
	VMEChip2Ptr->Control = VMEChip2Ptr->Control & val;

	/* Setup address ranges visible to the 040 */
	/* End of DRAM to A24 space */
	VMEChip2Ptr->Master1 = 0xCEFF0200ul;
	/* A24 VME */
	VMEChip2Ptr->Master2 = 0xCFFFCF00ul;
	/* TPAT */
	VMEChip2Ptr->Master3 = 0;
	/* unused */
	VMEChip2Ptr->Master4 = 0;

	/* 4-None, 3-None , 2-Standard Sup Data, 1-Extended Sup Data */
	VMEChip2Ptr->MasterControl = 0x00003d0d;

	/* GCSR Address = 0xCC Board = slot enable master 0111 (all except 4) */
	val = 0xFFFFul;
	VMEChip2Ptr->Control = ((0xCC03ul | ((slot & 0xF) << 4)) << 16) | (VMEChip2Ptr->Control & val);
	
	/* release the VMEBus */
	VMEChip2Ptr->Control2 = VMEChip2Ptr->Control2 & 0xFFFFDFFF; /* Set DWB to low */


	/* Round robin, Fair mode, Release on request, VMEBus request level 3 */
	val = 0x8B00ul;
	VMEChip2Ptr->Control2 = (VMEChip2Ptr->Control2 & 0xFFFF00FFul) | val;
	
	/* turn off RESET and and turn off timer 1 */
	VMEChip2Ptr->BoardControl = 0x01000002ul;

	VMEChip2Ptr->Timer1Counter = 0;	/* clear count */
	VMEChip2Ptr->Timer2Counter = 0;	/* clear count */
	VMEChip2Ptr->Timer1Compare = 0x186A0ul;	/* timer 1 will be the ticking 100ms system clock */
					/* reset watchdog is here make sure this system clock */
					/* is less than the watchdog below */
	val = 0xC00ul;
	VMEChip2Ptr->DMATimeControl = (VMEChip2Ptr->DMATimeControl & 0xFFFF0FF) | val; /* watchdog in 4seconds */

	/* enable ACFail, Abort, SYSFAIL, Timer1, Timer2 */
	/* enable GCSR SIG0-3 and disable all software and VME*/
	VMEChip2Ptr->LocalInterEnable = 0xE33C0000ul;
	/* Give the ACFail, Abort,level 7, SYSFail is ignored , Timers level 6 and 5 */
	VMEChip2Ptr->InterLevel1 = 0x77000065ul;
	/* Give Extern interrupts SIG3-0 from 3 to 0 */
	VMEChip2Ptr->InterLevel2 = 0x00321000ul;
	/* VBR0 = 6 VBR1 = 7 in charts it means X=6 Y=7 */
	VMEChip2Ptr->IOControl = ( VMEChip2Ptr->IOControl & 0x00FFFFFF ) | 0x67000000;
	/* Disable sending SYSFAIL out the VMEbus */
	VMEChip2Ptr->GCSR.GPControl0 = 0x00000040;
	/* RESET switch is enabled, enable timer 1 and watchdog */
	val = 0x00000006ul;
	VMEChip2Ptr->BoardControl = VMEChip2Ptr->BoardControl | val;
	val = 0x00000001ul;
	VMEChip2Ptr->BoardControl = VMEChip2Ptr->BoardControl | val;
	val = 0x00030000ul;
	VMEChip2Ptr->BoardControl = VMEChip2Ptr->BoardControl | val;
	
	printf("Done ...\n");
}

int
GetVMESlot() /* by jumpers on the J1 GPI4-GPI6 is the (VME slot number - 2) */
{
	return((VMEChip2Ptr->IOControl & 0x70)>>4);
}

void
unConfigVMEChip2()
{
	/* turn off RESET and and turn off timer 1 */
	VMEChip2Ptr->BoardControl = 0x01000002ul;
}

void
ConfigPCCchip2()
{
	/* first disable both counters */
	PCCchip2Ptr->CounterControl = PCCchip2Ptr->CounterControl & 0xFFFFFCFCul;
	/* make clock1 free running 71.6 minute run time */
	PCCchip2Ptr->Compare1 = 0;	/* clear the compare register */ 
	PCCchip2Ptr->Counter1 = 0; 	/* clear count */
	PCCchip2Ptr->Compare2 = 0;	/* clear the compare register */ 
	PCCchip2Ptr->Counter2 = 0; 	/* clear count */

	/* Clear the counter interrupts and disable them */
	unsigned long val = 0x00000808;
	PCCchip2Ptr->IntControl = (PCCchip2Ptr->IntControl & 0xFFFFEFEFul) | val;

	/* Setup Timer2 to be the delay timer */
	val = 0x00001300;
	PCCchip2Ptr->IntControl = (PCCchip2Ptr->IntControl & 0xFFFF00FFul) | val;

	/* Set VBR to $50 */
	val = 0x50ul;
	PCCchip2Ptr->Control = (PCCchip2Ptr->Control & 0xFFFFFF00) | val;

	/* enable enterrupts */
	val = 0x0400ul;
	PCCchip2Ptr->Control = (PCCchip2Ptr->Control) | val;

	/* clear overflow and enable counter 1 */
	val = 0x00000005ul;
	PCCchip2Ptr->CounterControl = PCCchip2Ptr->CounterControl | val;

	/* Set up the Serial CD2401 */
	PCCchip2Ptr->SCCreceive = 0x19;	/* enable interrupts */
        *((char *) 0xFFF45016) = 0x82;	/* enable special character matching */
        *((char *) 0xFFF4501D) = 0x03;	/* set to ^C */

}


void
unConfigPCCchip2()
{
        /* Clear the counter interrupts and disable them */
	unsigned long val = 0x00000808;
        PCCchip2Ptr->IntControl = (PCCchip2Ptr->IntControl & 0xFFFFEFEFul) | val;
}

void
ConfigVSBchip2()
{
	/* disable  VSB interrupt */
	VSBchip2Ptr->InterruptControl = 0;
	/* Set VSB interrupt level to 2 */
	unsigned long val = 0x00020000;
	VSBchip2Ptr->InterruptLevel = (VSBchip2Ptr->InterruptLevel & 0xFFF8FFFF) | val;
	
	/* first disable VSB interface and no bounce mode */
	VSBchip2Ptr->Slave1Control = VSBchip2Ptr->Slave1Control & 0xFFFF3F7F;
	VSBchip2Ptr->Slave2Control = VSBchip2Ptr->Slave2Control & 0xFFFF3F7F;
	VSBchip2Ptr->Slave3Control = VSBchip2Ptr->Slave3Control & 0xFFFF3F7F;
	VSBchip2Ptr->Slave4Control = VSBchip2Ptr->Slave4Control & 0xFFFF3F7F;

	/* Set acess time out to 64us */
	VSBchip2Ptr->TimerControl = VSBchip2Ptr->TimerControl & 0xFCFFFFFF | 0x01000000;

	/* Set Address */
	VSBchip2Ptr->Slave1 = 0xD7FFD000ul;
	VSBchip2Ptr->Slave2 = 0xDFFFD800ul;
	VSBchip2Ptr->Slave3 = 0xE7FFE000ul;
	VSBchip2Ptr->Slave4 = 0xEFFFE800ul;
	
	/* enable addresses */
	val = 0x0000C000;
	VSBchip2Ptr->Slave1Control = VSBchip2Ptr->Slave1Control | val;
	val = 0x0000C000;
	VSBchip2Ptr->Slave2Control = VSBchip2Ptr->Slave2Control | val;
	val = 0x0000C000;
	VSBchip2Ptr->Slave3Control = VSBchip2Ptr->Slave3Control | val;
	val = 0x0000C000;
	VSBchip2Ptr->Slave4Control = VSBchip2Ptr->Slave4Control | val;

	/* set VBR of VSB interrupts to $90 */
	val = 0x90;
	VSBchip2Ptr->Control = (VSBchip2Ptr->Control & 0xFFFFFF0F) | val;


	VSBchip2BCSRPtr->VSBInter = VSBchip2BCSRPtr->VSBInter | 0x1000800;

	/* before enabling the VSB interrupts. One must read the status */
	/* register of the TPAT1 to clear the VSB interrupts */
	unsigned long *junkptr = ((unsigned long *) 0xD10080B4);
	unsigned long return_flag = 0;
	boot_routine(VSB_PEEK,&junkptr, &return_flag);
	if (return_flag) {
		return_flag = *junkptr;
	}
	junkptr = ((unsigned long *) 0xD10083B4);	/* write to the reset register */
	boot_routine(VSB_PEEK,&junkptr, &return_flag);
	junkptr = ((unsigned long *) 0xD1008274);	/* write to the reset register */
	boot_routine(VSB_PEEK,&junkptr, &return_flag);
	
	val = 0x9000;
	VSBchip2Ptr->InterruptControl = VSBchip2Ptr->InterruptControl | val;
}

void
unConfigVSBchip2()
{
	/* disable VSB interrupt */
	VSBchip2Ptr->InterruptControl = VSBchip2Ptr->InterruptControl & 0xFFFF6FFF;
}
void
DisplayConfig()
{
	printf("\tTPA #%d ", GetVMESlot());
	printf("GCSR address = %03XX", ((VMEChip2Ptr->Control & 0xFFF00000) >> 20));
	printf("\n");

	unsigned long val = 0xFFFF;
	if (VMEChip2Ptr->SlaveControl & 1) {
		printf("\tAddress 1: %04X0000-%04X0000 ", (VMEChip2Ptr->Slave1 & val),
			((VMEChip2Ptr->Slave1 >> 16) & val));
		printf("Maps to local %04X0000", (VMEChip2Ptr->SlaveTrans1 >> 16) & val);
		printf("(%s %s %s %s)\n", EV_NS((VMEChip2Ptr->SlaveControl & 0x20? "A32":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x10? "A24":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x40? "USR":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x80? "SUP":"")));
	} else printf("\tAddress 1: OFF\n");
	if (VMEChip2Ptr->SlaveControl & 0x10000) {
		printf("\tAddress 2: %04X0000-%04X0000 ", (VMEChip2Ptr->Slave2 & val),
			((VMEChip2Ptr->Slave2 >> 16) & val));
		printf("Maps to local %04X0000", (VMEChip2Ptr->SlaveTrans2 >> 16) & val);
		printf("(%s %s %s %s)\n", EV_NS((VMEChip2Ptr->SlaveControl&0x200000? "A32":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x100000? "A24":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x400000? "USR":"")),
			EV_NS((VMEChip2Ptr->SlaveControl&0x800000? "SUP":"")));
	} else printf("\tAddress 2: OFF\n");

	if (VMEChip2Ptr->Control & 0x10000) { 
		val = 0xFFFF;
		printf("\tVME Range 1: %04X0000-%04X0000 ", (VMEChip2Ptr->Master1 & val),
			((VMEChip2Ptr->Master1 >> 16) & val));
		val = 0x3F;
		printf(" (%02X)\n", VMEChip2Ptr->MasterControl & val);
	} else printf("\tVME Range 1: OFF\n");

	if (VMEChip2Ptr->Control & 0x20000) { 
		val = 0xFFFF;
		printf("\tVME Range 2: %04X0000-%04X0000 ", (VMEChip2Ptr->Master2 & val),
			((VMEChip2Ptr->Master2 >> 16) & val));
		val = 0x3F00;
		printf(" (%02X)\n", (VMEChip2Ptr->MasterControl & val) >> 8);
	} else printf("\tVME Range 2: OFF\n");

	if (VMEChip2Ptr->Control & 0x40000) { 
		val = 0xFFFF;
		printf("\tVME Range 3: %04X0000-%04X0000 ", (VMEChip2Ptr->Master3 & val),
			((VMEChip2Ptr->Master3 >> 16) & val));
		val = 0x3F0000;
		printf(" (%02X)\n", (VMEChip2Ptr->MasterControl & val)>> 16);
	} else printf("\tVME Range 3: OFF\n");

	if (VMEChip2Ptr->Control & 0x80000) { 
		val = 0xFFFF;
		printf("\tVME Range 4: %04X0000-%04X0000 ", (VMEChip2Ptr->Master4 & val),
			((VMEChip2Ptr->Master4 >> 16) & val));
		val = 0x3F000000;
		printf(" (%02X)\n", (VMEChip2Ptr->MasterControl & val)>> 24);
	} else printf("\tVME Range 4: OFF\n");
	
	printf("\tSystem Clock ticking at %dms (VMEChip2 Timer 1)\n", VMEChip2Ptr->Timer1Compare / 1000);
	val = 0x0000C000;
	unsigned long val1 = 0x00000030;
	unsigned long val2 = 0xFFFF;
	unsigned long val3 = 0xFFFF0000;
	if (VSBchip2Ptr->Slave1Control & val) {
		printf("\tVSB Range 1: %04X0000-%04X0000 (%d)\n",
			(VSBchip2Ptr->Slave1 & val2),
			(VSBchip2Ptr->Slave1 & val3) >> 16,
			(VSBchip2Ptr->Slave1Control & val) >> 4);
	} else printf("\tVSB Range1: OFF\n");
	val = 0x0000C000;
	if (VSBchip2Ptr->Slave2Control & val) {
		printf("\tVSB Range 2: %04X0000-%04X0000 (%d)\n",
			(VSBchip2Ptr->Slave2 & val2),
			(VSBchip2Ptr->Slave2 & val3) >> 16,
			(VSBchip2Ptr->Slave2Control & val1) >> 4);
	} else printf("\tVSB Range2: OFF\n");
	if (VSBchip2Ptr->Slave3Control & val) {
		printf("\tVSB Range 3: %04X0000-%04X0000 (%d)\n",
			(VSBchip2Ptr->Slave3 & val2),
			(VSBchip2Ptr->Slave3 & val3) >> 16,
			(VSBchip2Ptr->Slave3Control & val1) >> 4);
	} else printf("\tVSB Range3: OFF\n");
	if (VSBchip2Ptr->Slave4Control & val) {
		printf("\tVSB Range 4: %04X0000-%04X0000 (%d)\n",
			(VSBchip2Ptr->Slave4 & val2),
			(VSBchip2Ptr->Slave4 & val3) >> 16,
			(VSBchip2Ptr->Slave4Control & val1) >> 4);
	} else printf("\tVSB Range4: OFF\n");

	printf("\tSRAM BootProm Revision = %s(%d) CheckSum = 0x%08X\n", 
		EV_NS((char *)SRAM_MemoryPtr->Version),
		SRAM_ConfMemoryPtr->NumberOfBootProm, SRAM_MemoryPtr->CheckSum);
	printf("\t     Date Last Programmed = %02x/%02x/%02x %02x:%02x:%02x\n", 
		SRAM_ConfMemoryPtr->LastDate[1],
		SRAM_ConfMemoryPtr->LastDate[2],
		SRAM_ConfMemoryPtr->LastDate[0],
		SRAM_ConfMemoryPtr->LastDate[4],
		SRAM_ConfMemoryPtr->LastDate[5],
		SRAM_ConfMemoryPtr->LastDate[6]);
}

