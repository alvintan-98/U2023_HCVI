// define stubs for FX etics

#ifdef WIN32
#error VX driver cannot be compiled under Windows
#else
#define MSD_FX1_ETIC_API(f) f { return MSD_UNSUPPORTED_HW; }
#define MSDI_FX1_ETIC_API(f) f { return DMSD_UNSUPPORTED_HW; }
#endif


