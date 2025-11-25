#ifdef FLEXLM_VERSION_6
#include "lmclient.h"
#else
#include "lm_client.h"
#endif

#include "lm_code.h"
#include "lm_attr.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <mtplib/ev_iostream.hxx>
#include <memory.h>

#include "AuthKeys.hxx"

// Global FlexLm Stuff

#ifdef FLEXLM_VERSION_6
LM_CODE(code, ENCRYPTION_SEED1, ENCRYPTION_SEED2, VENDOR_KEY1, VENDOR_KEY2, 
					VENDOR_KEY3, VENDOR_KEY4, VENDOR_KEY5);
#else
LM_CODE(code, ENCRYPTION_CODE_1, ENCRYPTION_CODE_2, VENDOR_KEY1, VENDOR_KEY2, 
					VENDOR_KEY3, VENDOR_KEY4, VENDOR_KEY5);
#endif

static LM_HANDLE *lm_job = NULL;

#include "LicCoPolicy.hxx"

void DefaultErrorHandler()
{
    cerr << "\n\nYour license request was denied.\nPlease contact your System Administrator.\n\n";
}


main( int argc , char **argv  )
{
    { // Establish contact with the LTXD daemon
        int LTX_status = 0; 
        LTX_status     = lc_init((LM_HANDLE *)0, VENDOR_NAME, &code, &lm_job);
        if ( LTX_status != 0 )
        { // Can't talk to license daemon at all, tell user to talk to license admin.
            DefaultErrorHandler();
            return -1;
        }
    } // If we get past here we can talk to the LTXD process

    char *ltx_path = ":/opt/LTXflexlm/license.dat";
    int len = strlen( ltx_path ) + 1;
    char *lm_license_file = getenv("LM_LICENSE_FILE");
    if ( lm_license_file )
       len += strlen( lm_license_file );
    char *lic_file = new char[ len ];
    memset( lic_file , 0 , len );
    if ( lm_license_file != NULL )
       strcpy( lic_file , lm_license_file );
    else
       ltx_path++;
    strcat( lic_file , ltx_path );
    lc_set_attr( lm_job, LM_A_LICENSE_FILE_PTR, (LM_A_VAL_TYPE)lic_file);
    lc_set_attr( lm_job, LM_A_DISABLE_ENV, (LM_A_VAL_TYPE) 1);

    int LM_status = 0; 
    LM_status     = lc_checkout(lm_job,
                            "Test_Method" , // Feature Name
                            "1.0",      // Rev
                            1,          // Number of licenses
                            LM_CO_NOWAIT,
                            &code, 
                            CHECKOUT_MODE );
    if ( LM_status != 0 )
    {
        // Failed to get license
        lc_perror(lm_job, "Checkout for Test_Method license failed");
        //cerr << lc_errstring(lm_job) << endl;
        cerr << "Please contact your System Administrator.\n\n\n";
        return -1;
    }

    if ( argc < 2 )
    {
        cerr << "Usage: tmauth evtc\n";
        return -1;
    }
    if ( argv[1] == NULL )
        return -1;
    len       = strlen( argv[1] ) + 5;
    char *NewFile = new char [ len ];
    char *OldFile = new char [ len ]; 
    memset( NewFile ,0 , len );
    strcpy( NewFile , argv[1] );
    strcat( NewFile , ".new" );
    memset( OldFile ,0 , len );
    strcpy( OldFile , argv[1] );
    strcat( OldFile , ".old" );

    FILE *IFile = fopen( argv[1] , "r");
    FILE *OFile = fopen( NewFile , "w" );
    if (!IFile || !OFile)
        {
        perror("fopen() failed");
        return -1;
        }
    
    char read_ptr;
    unsigned int Buffer[5] = {0, 0, 0, 0, 0};
    unsigned int *MatchBuffer = &Buffer[4];
    char *OutChar            = (char*)MatchBuffer;
    int Count                = 0;

    while ( fread ( &read_ptr, sizeof(char) , sizeof(char) , IFile ) )
    {      
        // Save the current value of MatchBuffer for use later
        Buffer[0] = Buffer[1];
        Buffer[1] = Buffer[2];
        Buffer[2] = Buffer[3];
        Buffer[3] = *MatchBuffer;
        
        memcpy( ((char*)MatchBuffer) ,((char*)MatchBuffer) + 1 , 1);
        memcpy( ((char*)MatchBuffer) + 1 ,((char*)MatchBuffer) + 2 , 1);
        memcpy( ((char*)MatchBuffer) + 2 ,((char*)MatchBuffer) + 3 , 1);
        memcpy( ((char*)MatchBuffer) + 3 , &read_ptr , 1);
            
        //Important: we only want to change 0xdeadbeef belonging to AuthKey[16] variable.
        //           Leave other 0xdeafbeef values unchanged.
        if ( *MatchBuffer == 0xdeadbeef && Buffer[0] == AuthKey[15] )
        {
            //fprintf(stderr, "** found AuthKey[16] = 0xdeadbeef!\n");
            *MatchBuffer = 0; 
        }

        if ( Count >  2 )
            fwrite ( OutChar , sizeof(char) , sizeof(char) , OFile );
        Count++;
    }

    memcpy( ((char*)MatchBuffer) ,((char*)MatchBuffer) + 1 , 1);
    memcpy( ((char*)MatchBuffer) + 1 ,((char*)MatchBuffer) + 2 , 1);
    memcpy( ((char*)MatchBuffer) + 2 ,((char*)MatchBuffer) + 3 , 1);
    fwrite ( OutChar , sizeof(char) , sizeof(char) , OFile );
    memcpy( ((char*)MatchBuffer) ,((char*)MatchBuffer) + 1 , 1);
    memcpy( ((char*)MatchBuffer) + 1 ,((char*)MatchBuffer) + 2 , 1);
    fwrite ( OutChar , sizeof(char) , sizeof(char) , OFile );
    memcpy( ((char*)MatchBuffer) ,((char*)MatchBuffer) + 1 , 1);
    fwrite ( OutChar , sizeof(char) , sizeof(char) , OFile );
    fclose( IFile );
    fclose( OFile );
    char cmd[256];
    // move old one
    memset( cmd ,0 , sizeof(cmd) );
    sprintf( cmd , "/bin/rm -f %s ; /bin/mv %s %s " , OldFile, NewFile ,argv[1] );
    system( cmd );
    return 0;
}

