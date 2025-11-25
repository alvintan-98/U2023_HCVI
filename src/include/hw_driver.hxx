#ifndef HW_DRIVER_HXX
#define HW_DRIVER_HXX

#include <tr_typedefs.h>
#include <sun_dvma.h>
#ifndef PHASE_TPA
#include <sys/types.h>
#endif

/**************************************************************************************************
                Definitions of the types of TPA CPU boards we have currently
 **************************************************************************************************/
enum evTPA_CPU_TYPE {
        NONE_TPA = 0,
        FORCE88K_TPA,
        MVM166_TPA
};

void close_hardware_drivers(int tpa_num);
boolean CheckTpaErrorFlag(int tpa_num);
dvma_data *GetSunDVMA_Pointer(int tpa_num);
dvma_data *GetSunDVMA_Address(int tpa_num);
void SetTpaErrorFlag(void *ptr, int Value);
int boot_prom_is_alive(int tpa_num);
int boot_prom_state(int tpa_num);
int boot_prom_go_program(int tpa_num);
int boot_prom_reset(int tpa_num);
int boot_prom_stop(int tpa_num);
char * boot_prom_sccs(int tpa_num);
void boot_prom_test_clk(int tpa_num);
unsigned int boot_prom_read(int tpa_num, unsigned int addr);
unsigned int boot_prom_sread(int tpa_num, signed int index);
unsigned int boot_prom_write(int tpa_num, unsigned int addr, unsigned int data);
unsigned int boot_prom_swrite(int tpa_num, signed int index, unsigned int data);

#ifndef PHASE_TPA
int sync_dvt_for_cpu(int tpa_num, off_t offset, u_int length);
int sync_dvt_for_dev(int tpa_num, off_t offset, u_int length);
#endif


int boot_prom_do_vector (int tpa_num);



 

#endif
