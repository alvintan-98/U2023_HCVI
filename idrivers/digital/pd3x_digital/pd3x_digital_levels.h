// default values initialized by config
#define DEF_CURRENT 10e-6    //  10uA
#define DEF_IOH -DEF_CURRENT // -10uA
#define DEF_IOL  DEF_CURRENT //  10uA
#define DEF_VOH -12.5        // -12.5V
#define DEF_VOL -12.5        // -12.5V
#define DEF_VREF 0.0         //  0V
#define DEF_RLV  252000.0    //  252K Ohms

// TODO: put back this line and remove the next line when FW supports power consumption
//#define IOH_MIN -0.004 // -4mA
#define IOH_MIN -0.002 // -2mA
#define IOH_MAX  0.000

#define IOL_MIN  0.000
// TODO: put back this line and remove the next line when FW supports power consumption
//#define IOL_MAX  0.004 // +4mA
#define IOL_MAX  0.002 // +2mA

#define IOH_IOL_RANGE  0.004 // +4mA

#define RLV_MIN 50.0     // 50 ohm
#define RLV_MAX 252000.0 // 252K ohm

// compliance mode dependent levels
#define VOH_MIN_MODE_12p5V -15.0 // -15V
#define VOH_MAX_MODE_12p5V +15.0 // +15V
#define VOL_MIN_MODE_12p5V -15.0 // -15V
#define VOL_MAX_MODE_12p5V +15.0 // +15V

#define VOH_MIN_MODE_25V  0.0 // 0V
#define VOH_MAX_MODE_25V 25.0 // 25V
#define VOL_MIN_MODE_25V  0.0 // 0V
#define VOL_MAX_MODE_25V 25.0 // 25V

#define VREF_MIN_MODE_12p5V -12.5 // -12.5V
#define VREF_MAX_MODE_12p5V +12.5 // +12.5V
#define VREF_MIN_MODE_25V 0.0 // 0V
#define VREF_MAX_MODE_25V 25.0 // 25V
