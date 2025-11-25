#ifndef CONFIGHACK_HXX
#define CONFIGHACK_HXX

extern boolean TpatInstalled( int Instance );
extern boolean TpatRev( int Instance );
extern void SetupTesterConfig( int32 *LastPin );
extern boolean RegConfigured( const char *RegName , int inst );
#endif

