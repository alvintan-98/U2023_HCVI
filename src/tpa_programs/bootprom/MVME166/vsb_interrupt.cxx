#include <stdio.h>
#include <force_trap.h>
#include <boot_io.h>

EXTERN_FUNCTION( void vsb_intr, ());

void
vsb_intr()
{
	long sum = EV_VSB_VECTOR_SIZE;
	boot_routine(CKSUM_BLK, TPA_VSB_VECTOR, &sum);
	if (sum == TPA_VSB_VECTOR->checksum) { 
		TPA_VSB_VECTOR->VSB_vector_routine();
	} else {
		printf("VSB interrupt received\n");
	}
}
