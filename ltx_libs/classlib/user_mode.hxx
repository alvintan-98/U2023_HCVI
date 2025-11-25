#ifndef EV_USER_MODE_HXX
#define EV_USER_MODE_HXX

#define MAXERRLEN    255

typedef enum { // Indicates the "privilege" level of the present operator.
    evu_NormalMode  = 0x00,	// Default - No special privileges.
    evu_Operator    = 0x01,	// Production Operator.
    evu_DeviceEngr  = 0x02,	// Customer Device Engineer (uses tools; doesn't
                            //  write C++).
    evu_TestEngr    = 0x04,	// Customer Test Engineer (uses tools; writes C++).
    evu_Maintenance = 0x08,	// Customer Maintenance Engineer (runs Cal & Diags
                            //   - replaces boards).
    evu_FieldEngr   = 0x10,	// Field service engineer (e.g. LTX employee).
    evu_AppsEngr    = 0x20,	// enVision applications engineer (e.g. LTX
                            //   employee).
    evu_EnvisionDeveloper = 0x40 // An enVision developer (e.g. LTX employee).
} evu_UserMode;

   
evu_UserMode evu_GetUserMode ();
int evAccessValidate(char* password);

extern char Passwd_Err_Str[];

#endif 		/* #ifndef EV_USER_MODE_HXX */
