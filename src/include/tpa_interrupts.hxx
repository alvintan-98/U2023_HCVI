#ifndef TPA_INTERRUPTS_HXX
#define TPA_INTERRUPTS_HXX


// obsolete...

#ifndef TPA_MEMORY_H
#include <tpa_memory.h>
#endif
//#ifndef TESTER_CONFIG_H
//#include <tester_config.h>
//#endif

#define EPIF_BOARD_ID_ADDRESS ((unsigned int *) 0xCFB80000)

struct tester_interrupt_rec {
	volatile int tester_interrupt;
	volatile int TTSTAT_data;
	volatile int ABSTATUS_data[PINS_PER_TPA/256];
	volatile int ADGND_data[PINS_PER_TPA/256];
	volatile int PMALARM_data[PINS_PER_TPA/128];
	volatile int PSALARM_data[PINS_PER_TPA/64];
	volatile int PEINT_data[2][PINS_PER_TPA/8];
};
#endif  /* TPA_INTERRUPTS_HXX */
