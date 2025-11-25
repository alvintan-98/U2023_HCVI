#include <stdio.h>
#include <string>
//


#define DEBUG_GEN 18

#define show_details    false

#define USER_GEN  0
#define SRCA_ODD  1
#define SRCA_EVEN 2
#define SRCB_ODD  3
#define SRCB_EVEN 4
#define LO_GEN    5

#define SRCA_ADDR 11
#define SRCB_ADDR 13
#define LO_ADDR   15

#define SINGLE_SRC  0
#define SIDE1_SRC   1
#define SIDE2_SRC   2

#define HZ  0
#define KHZ 1
#define MHZ 2
#define GHZ 3

#define ALC_AUTO 0
#define ALC_ON   1
#define ALC_OFF  2

#define DBM             0
#define VOLT            1

#define GPIB_STATUS_OK  0

#define ATT_FIXED       1
#define ATT_NOT_FIXED   0

#define REF_INTERNAL    0
#define REF_EXTERNAL    1

#define MAX_STRING_LEN  255

#define GPIB_ERR_HNDL   -1
#define GPIB_ERR_CLEAR  -2
#define GPIB_ERR_WRITE  -3
#define GPIB_ERR_READ   -4


int     gpibGen_get_response(int addr, char *replyString);
int     gpibGen_get_attenuators(int addr, int side, int *state, char *upperRange,  char *lowerRange);
int     gpibGen_set_attenuators(int addr, int side, int state,   char *upperRange,  char *lowerRange);
int     gpibGen_servo_power(int addr, int side);
int     gpibGen_set_alc_mode(int addr, int side, int mode);
int     gpibGen_set_ref_mode(int addr,   int mode);
int     gpibGen_get_alc_mode(int addr, int side);
int     gpibGen_get_ref_mode(int addr);
int     gpibGen_get_frequency(int addr, int side,  char *freqString);
int     gpibGen_get_level(int addr, int side, char *levelString);
void    gpibGen_Preset(int addr, int side);
int     gpibGen_send_level_string(int addr, int side, const char *levelString, unsigned string_len, unsigned unit);
int     gpibGen_send_freq_string(int addr, int side, const char *freqString, unsigned string_len, unsigned unit);
int     gpibGen_send_command(int addr, const char *sendCommand, unsigned commandLength);
void    gpibGen_set_modulation_state(int addr, int side, int onoff);
int     gpibGen_is_modulation_enabled(int addr, int side);
void    gpibGen_set_rf_state(int addr, int side, int onoff);
int     gpibGen_is_rf_enabled(int addr, int side);
void    gpibGen_set_level_freq ( int addr, int side ,  double freqdouble,  double leveldouble, unsigned unit, int onoff );

void    init_meter(int addr);
double  measure_v_with_meter(int addr, unsigned avgs);
double  string_to_double( const char *string_val);
void    initurv5(int addr);
double  measure_dbm_with_urv5(int addr, unsigned avgs);
