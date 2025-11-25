/* awav_sts.h - contains status codes and messages for awav file syntax errors
 */
#define AWAV_VERSION                 (AWAV_STS + 0x0001)
#define AWAV_VERSION_M               "AWAV Syntax: 'version' statement expected (ltx/awt)"
#define AWAV_AWAV                    (AWAV_STS + 0x0002)
#define AWAV_AWAV_M                  "AWAV Syntax: 'awav' statement expected (ltx/awt)"
#define AWAV_VERSION_NUMBER          (AWAV_STS + 0x0003)
#define AWAV_VERSION_NUMBER_M        "AWAV Syntax: Version Number in NN NN NN format expected (ltx/awt)"
#define AWAV_SEMICOLUMN              (AWAV_STS + 0x0004)
#define AWAV_SEMICOLUMN_M            "AWAV Syntax: ';' expected at end of statement line (ltx/awt)"
#define AWAV_DATE                    (AWAV_STS + 0x0005)
#define AWAV_DATE_M                  "AWAV Syntax: 'date' statement expected (ltx/awt)"
#define AWAV_DATE_FORMAT             (AWAV_STS + 0x0006)
#define AWAV_DATE_FORMAT_M           "AWAV Syntax: Date in NN NN NNNN format expected (ltx/awt)"
#define AWAV_TIME                    (AWAV_STS + 0x0007)
#define AWAV_TIME_M                  "AWAV Syntax: 'time' statement expected (ltx/awt)"
#define AWAV_TIME_FORMAT             (AWAV_STS + 0x0008)
#define AWAV_TIME_FORMAT_M           "AWAV Syntax: Date in NN NN NNNN format expected (ltx/awt)"
#define AWAV_NAME                    (AWAV_STS + 0x0009)
#define AWAV_NAME_M                  "AWAV Syntax: 'name' statement expected (ltx/awt)"
#define AWAV_EQUAL_SIGN              (AWAV_STS + 0x000a)
#define AWAV_EQUAL_SIGN_M            "AWAV Syntax: '=' expected (ltx/awt)"
#define AWAV_QUATE                   (AWAV_STS + 0x000b)
#define AWAV_QUATE_M                 "AWAV Syntax: \" expected (ltx/awt)"
#define AWAV_TYPE                    (AWAV_STS + 0x000c)
#define AWAV_TYPE_M                  "AWAV Syntax: 'type' statement expected (ltx/awt)"
#define AWAV_RRECT                   (AWAV_STS + 0x000d)
#define AWAV_RRECT_M                 "AWAV Syntax: only rectangular coordinates are supported (ltx/awt)"
#define AWAV_SIZE                    (AWAV_STS + 0x000e)
#define AWAV_SIZE_M                  "AWAV Syntax: 'size' statement expected (ltx/awt)"
#define AWAV_SIZE_VALUE              (AWAV_STS + 0x000f)
#define AWAV_SIZE_VALUE_M            "AWAV Syntax: Waveform size expected (ltx/awt)"
#define AWAV_SAMPLE_INTERVAL         (AWAV_STS + 0x0010)
#define AWAV_SAMPLE_INTERVAL_M       "AWAV Syntax: 'sample_interval' statement expected (ltx/awt)"
#define AWAV_SAMPLE_RATE_VALUE       (AWAV_STS + 0x0011)
#define AWAV_SAMPLE_RATE_VALUE_M     "AWAV Syntax: Sample rate data type mismatch (ltx/awt)"
#define AWAV_OFFSET                  (AWAV_STS + 0x0012)
#define AWAV_OFFSET_M                "AWAV Syntax: 'offset' statement expected (ltx/awt)"
#define AWAV_OFFSET_VALUE            (AWAV_STS + 0x0013)
#define AWAV_OFFSET_VALUE_M          "AWAV Syntax: offset value expected  (ltx/awt)"
#define AWAV_X_UNITS                 (AWAV_STS + 0x0014)
#define AWAV_X_UNITS_M               "AWAV Syntax: 'x_units' statement expected (ltx/awt)"
#define AWAV_Y_UNITS                 (AWAV_STS + 0x0015)
#define AWAV_Y_UNITS_M               "AWAV Syntax: 'y_units' statement expected (ltx/awt)"
#define AWAV_PATTERN                 (AWAV_STS + 0x0016)
#define AWAV_PATTERN_M               "AWAV Syntax: 'pattern' statement expected (ltx/awt)"
#define AWAV_EXCL                    (AWAV_STS + 0x0017)
#define AWAV_EXCL_M                  "AWAV Syntax: '!' expected (ltx/awt)"
#define AWAV_VALUE                   (AWAV_STS + 0x0018)
#define AWAV_VALUE_M                 "AWAV Syntax: 'Value' statement expected (ltx/awt)"
#define AWAV_INVALID_DATA            (AWAV_STS + 0x0019)
#define AWAV_INVALID_DATA_M          "AWAV Syntax: Invalid waveform data (ltx/awt)"
#define AWAV_ROW_NUMBER              (AWAV_STS + 0x001a)
#define AWAV_ROW_NUMBER_M            "AWAV Syntax: Row number expected (ltx/awt)"
#define AWAV_PATTERN_END             (AWAV_STS + 0x001b)
#define AWAV_PATTERN_END_M           "AWAV Syntax: 'pattern_end' statement expected (ltx/awt)"

