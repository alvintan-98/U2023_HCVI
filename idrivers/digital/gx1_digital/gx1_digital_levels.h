//  High voltage 50MHz
#define VIH_MIN -1.0
#define VIH_MAX 5.7

#define VIL_MIN -1.0
#define VIL_MAX 5.7

#define VOH_MIN -1.2
#define VOH_MAX 5.7

#define VOL_MIN -1.2
#define VOL_MAX 5.7

#define VREF_MIN -1.0
#define VREF_MAX 5.7

// High speed 200MHz
#define LEVEL_MIN_HS 0.0  // for VIH,VIL,VREF
#define LEVEL_MAX_HS 3.0

// Super speed or Fast Edge
// minimum fast edge level is same as minimum High speed level
#define LEVEL_MIN_FE LEVEL_MIN_HS
#define LEVEL_MAX_FE 2.6 // for VIH,VIL,VREF
