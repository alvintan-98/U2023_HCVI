#pragma once

namespace LTXC {
  int const MAX_BOARDS_X(48); // Total of 48 DCTM boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_QTMP(4);
  int const MAX_RESOURCES_PER_BOARD_QTMP(12);

  int const RESOURCES_PER_SMART_MATRIX_QTMP(6); // A, B, C, D, AltA, AltB
  int const MAX_RESOURCES_PER_BOARD_QTMP_SMART_MATRIX(MAX_RESOURCES_PER_BOARD_QTMP * RESOURCES_PER_SMART_MATRIX_QTMP);


  char const *const UTL_HWTYPE_QTMP = "QTMP";
  char const *const UTL_HWTYPE_QTMU = "QTMU";

  char const IU_NAME_QTMU[] = "qtmu";
}

////////////////////////////////////////////////////////////////////////////////
// Globals:

#define UTL_QTMP_MAX_INPUT_CHANNELS_PER_BOARD  8
#define UTL_QTMP_MAX_CHANNELS                 384

#define QTMP_MIN_VOLTAGE                      -15.0
#define QTMP_MAX_VOLTAGE                      100.0
#define QTMP_MIN_DIR_PATH_VOLTAGE              -2.5
#define QTMP_MAX_DIR_PATH_VOLTAGE               2.5
#define QTMP_MIN_BUFF_PATH_25V_VOLTAGE         -5.0
#define QTMP_MAX_BUFF_PATH_25V_VOLTAGE         25.0
#define QTMP_MIN_BUFF_PATH_100V_VOLTAGE       -15.0
#define QTMP_MAX_BUFF_PATH_100V_VOLTAGE       100.0
#define QTMP_MIN_DIR_PATH_HYST                  0.02
#define QTMP_MAX_DIR_PATH_HYST                  0.1
#define QTMP_MIN_BUFF_PATH_25V_HYST             0.1
#define QTMP_MAX_BUFF_PATH_25V_HYST             0.5
#define QTMP_MIN_BUFF_PATH_100V_HYST            0.4
#define QTMP_MAX_BUFF_PATH_100V_HYST            2.0
#define QTMP_MIN_FILTER_FREQ                    0.0
#define QTMP_MAX_FILTER_FREQ                   10.0e6
#define QTMP_MIN_TRIGGER_TIME_DELAY            25.0e-9
#define QTMP_MAX_TRIGGER_TIME_DELAY             1.677
#define QTMP_MIN_TRIGGER_EVENT_DELAY            0
#define QTMP_MAX_TRIGGER_EVENT_DELAY   0xffffffff
#define QTMP_MAX_PERIODS                  8388606        // 2^23 - 2
#define QTMP_MAX_PERIODS_DUTY_CYCLE_QTMP  2097152        // TODO: 2^23 - 2    ???
#define QTMP_MAX_PERIODS_DUTY_CYCLE_QTMU     1000        // TODO: 2^23 - 2    ???
#define QTMP_MAX_DIGITIZE_EVENTS          4194304        // TODO: 2^23 - 2    ???
#define QTMP_MAX_SAMPLES                  4194303        //      (2^23 - 2) / 2
#define QTMP_MIN_EXP_FREQ                       0.769    // limited to 1 period
#define QTMP_MAX_EXP_FREQ_QTMP                180.0e6    // limited to 30 periods. Utilizes internal FIFO
#define QTMP_MAX_EXP_FREQ_QTMU                 20.0e6
#define QTMP_MAX_EXP_FREQ_TED                 160.0e6    // when utilizing 160 Msps TED mode
#define QTMP_MAX_EVENTS                   4194304
#define QTMP_SYNCBUS_LINE_MIN                   0
#define QTMP_SYNCBUS_LINE_MAX                   7
#define QTMP_INVALID_MEASURE_VALUE              UTL_FAIL_VALUE
