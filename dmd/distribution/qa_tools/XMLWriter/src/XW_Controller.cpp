#include <string>
#include <fstream>
#include <pwd.h>
#include <sys/types.h>

#include "XW_Controller.h"

XERCES_CPP_NAMESPACE_USE
using namespace std;

//************************
//
// constructors and destructors
//
//***********************
XW_Controller::XW_Controller( char *text1, char *text2, char * hostapplication )
{
	char storage[ STORAGE_SIZE + 1 ];

	m_impl			= NULL;
	m_doc			= NULL;
	m_docElem		= NULL;
	m_exeElem		= NULL;
	m_configElem		= NULL;
	m_connsElem		= NULL;
	m_dataElem		= NULL;
	m_nameElem		= NULL;
    m_curSet		= NULL;
	m_writer		= NULL;
	m_appName	       = NULL;

	XMLPlatformUtils::Initialize();
	m_impl = DOMImplementation::getImplementation();
	m_writer = (( DOMImplementationLS * )m_impl )->createDOMWriter();

	m_doc = m_impl->createDocument( NULL, charToUC( "Test-Doc" ), NULL );
	m_docElem = m_doc->getDocumentElement();
    m_docElem->setAttribute( charToUC( "xmlns:xsi" ), charToUC( "http://www.w3.org/2001/XMLSchema-instance" ));
    m_docElem->setAttribute( charToUC( "xsi:noNamespaceSchemaLocation" ), charToUC( "bmlog.xsd" ));

    

	m_exeElem = m_doc->createElement( charToUC( "Test-Execution" ) );
	m_docElem->appendChild( m_exeElem );
	if( getTesterMode( storage ) == true )
	{
		m_exeElem->setAttribute( charToUC( "isOnline" ), charToUC( storage ));
	}
	if( getDate( storage ) == true )
	{
		m_exeElem->setAttribute( charToUC( "StartDate" ), charToUC( storage ));
	}

	appBlock(hostapplication);
	userBlock();
	configBlock();

	m_dataElem = m_doc->createElement( charToUC( "dataSection" ) );
	m_exeElem->appendChild( m_dataElem );
}

XW_Controller::XW_Controller() 
{
}

XW_Controller::~XW_Controller()
{
	m_writer->release();
	m_doc->release();
}
//**************************
//
// Public methods
//
//*************************
void 
XW_Controller::BenchmarkValue( const char *value )
{
	DOMElement *benElem = m_doc->createElement( charToUC( "benchmarkValue" ));
	m_exeElem->appendChild( benElem );
	benElem->setAttribute( charToUC( "v" ), charToUC( value ));

	return;
}
DOMElement * 
XW_Controller::DataSetName( const char *name )
{
    char storage[ STORAGE_SIZE + 1 ];
	//
	// data set node
	//
	m_curSet = m_doc->createElement( charToUC( "dataSet" ));
	m_dataElem->appendChild( m_curSet );


	//
	// data name
	//
	DOMElement *nameElem = m_doc->createElement( charToUC( "Name" ));
	m_curSet->appendChild( nameElem );
	DOMCDATASection *nameText = m_doc->createCDATASection( charToUC( name ) );
	nameElem->appendChild( nameText );
	
	return m_curSet;
}

void 
XW_Controller::DataSetComments( const char *comments, DOMElement *  hDataset )
{
	//
	// comments
	//, 
	DOMElement *comElem = m_doc->createElement( charToUC( "Condition" ));
    ((NULL== hDataset)?m_curSet:hDataset)->appendChild( comElem );
	DOMCDATASection *comText = m_doc->createCDATASection( charToUC( comments ) );

	comElem->appendChild( comText );

	return;
}

void 
XW_Controller::DataSetValue( const char * value,DOMElement *  hDataset )
{
	// 
	// add value
	//
	DOMElement *valElem = m_doc->createElement( charToUC( "Value" ));
	((NULL== hDataset)?m_curSet:hDataset)->appendChild( valElem );
	valElem->setAttribute( charToUC( "v" ), charToUC( value ));

	return;
}

void 
XW_Controller::ExitCondition( const char *condition )
{
	DOMElement *exitElem = m_doc->createElement( charToUC( "exitCondition" ));
	m_exeElem->appendChild( exitElem );
	exitElem->setAttribute( charToUC( "v" ), charToUC( condition ));

	return;
}

void
XW_Controller::Write( const char *fileName )
{
	char myStorage[ STORAGE_SIZE + 1 ];

    	if( getAppName( myStorage ) == true )
    	{
    		DOMText *nameText = m_doc->createTextNode( charToUC( myStorage ));
    		m_nameElem->appendChild( nameText );
    	}

	//
	// write the file
	//
	XMLFormatTarget *file = new LocalFileFormatTarget( fileName );
	m_writer->setFeature( charToUC( "format-pretty-print" ), true );
	m_writer->writeNode( file,  *m_doc );

	//
	// clean up
	//
	delete( file );

	return;
}

//**********************
//
// block level calls
//
//*************************
void 
XW_Controller::appBlock(char * hostapplication)
{
	char storage[ STORAGE_SIZE + 1 ];

	//
	// create application node
	//
	DOMElement *appElem = m_doc->createElement( charToUC( "Application" ));
	m_exeElem->appendChild( appElem );

	//
	// application name
	//
	//DOMElement *nameElem = m_doc->createElement( charToUC( "name" ));
	m_nameElem = m_doc->createElement( charToUC( "name" ));
	appElem->appendChild( m_nameElem );
    
	if(NULL == hostapplication)
    	{
    		//if( getAppName( storage ) == true )
    		//{
    			//DOMText *nameText = m_doc->createTextNode( charToUC( storage ));
    			//nameElem->appendChild( nameText );
    		//}
	    }
    	else
    	{
            // From begining the log's name was written in this function 
       	
            //DOMText *nameText = m_doc->createTextNode( charToUC( hostapplication ));
        	//m_nameElem->appendChild( nameText );
             
		// the log's name could be written by to ways 
		//	SetAppName 
		//	and 3'rd argument of constructor

		//this function is changed to  not write the log file name two times (see the commented xml write code above) 
		//and added SetAppName  function call to set the log file name here - so the constructor's 3 argument will be set as a log's name , 
            //if the application uses the constructor's 3 argument
            //and in case it isn't used the user should call SetAppName from the benchmark application itself.
            
            SetAppName(hostapplication);

    	}
	//
	// application rev
	//
	DOMElement *revElem = m_doc->createElement( charToUC( "rev" ));
	appElem->appendChild( revElem );
	if( getAppRev( storage )== true )
	{
		DOMText *revText = m_doc->createTextNode( charToUC( storage ));
		revElem->appendChild( revText );
	}

	//
	// dmd sw rev
	//
	DOMElement *dmdElem = m_doc->createElement( charToUC( "dmd_sw_rev" ));
	appElem->appendChild( dmdElem );
	if( getSWRev( storage ) == true )
	{
		DOMText *dmdText = m_doc->createTextNode( charToUC( storage ));
		dmdElem->appendChild( dmdText );
	}
    // get current view


    if(RunCommand("cleartool pwv -setview",DATA_FILE));
    {// read the contents of the DATA_FILE
        char strViewName[100];
        char buffer[40];
        //
        // open the connections text file
        // Cannot open then return
        //
        ifstream finput( DATA_FILE );
        if( finput.is_open() == false )
        {
            strcpy(strViewName,"Unknown view name");
        }
        else
        {
        
            finput.getline( storage, STORAGE_SIZE, '\n' );
            
            if(1 != sscanf( storage, "Set view:  %s",  strViewName ))
                strcpy(strViewName,"sscanf failed");
            printf("%s   %s    %s\n",storage,buffer, strViewName);
        }


        DOMElement *viewElem = m_doc->createElement( charToUC( "ViewName" ));
        appElem->appendChild( viewElem );
        DOMCDATASection *viewnameText = m_doc->createCDATASection( charToUC( strViewName ) );
        viewElem->appendChild( viewnameText );

    }


    //get working directory view
    if(RunCommand("cleartool pwv -wdview",DATA_FILE));
    {// read the contents of the DATA_FILE
        char str_wdName[100];
        char buffer[40];
        //
        // open the connections text file
        // Cannot open then return
        //
        ifstream finput( DATA_FILE );
        if( finput.is_open() == false )
        {
            strcpy(str_wdName,"Unknown view name");
        }
        else
        {
            finput.getline( storage, STORAGE_SIZE, '\n' );
            if(1 != sscanf( storage, "Working directory view: %s",str_wdName ))
                strcpy(str_wdName,"sscanf failed");

            printf("%s   %s    %s\n",storage,buffer, str_wdName);
        }


        DOMElement *wdElem = m_doc->createElement( charToUC( "WorkingDirectoryName" ));
        appElem->appendChild( wdElem );
        DOMCDATASection *wdText = m_doc->createCDATASection( charToUC( str_wdName ) );
        wdElem->appendChild( wdText );
    
    }


	return;
}

void 
XW_Controller::userBlock()
{
	char storage[ STORAGE_SIZE + 1 ];

	//
	// user
	//
	DOMElement *userElem = m_doc->createElement( charToUC( "user" ));
	m_exeElem->appendChild( userElem );
	
	//
	// user name
	//
	DOMElement *userNameElem = m_doc->createElement( charToUC( "name" ));
	userElem->appendChild( userNameElem );
	if( !getUserName( storage ) ) strcpy(storage,"UserUnknown");
	
    DOMText *userNameText = m_doc->createTextNode( charToUC( storage ));
    userNameElem->appendChild( userNameText );
	
	
	//
	// user e-mail
	//
	DOMElement *emailElem = m_doc->createElement( charToUC( "e-mail" ));
	userElem->appendChild( emailElem );
	if( getEMail( storage ) == true )
	{
		DOMText *emailText = m_doc->createTextNode( charToUC( storage ));
		emailElem->appendChild( emailText );
	}

	return;
}

void 
XW_Controller::configBlock()
{
	char storage[ STORAGE_SIZE + 1 ];

	//
	// create configuration node
	//
	m_configElem = m_doc->createElement( charToUC( "configuration" ));
	m_exeElem->appendChild( m_configElem );

	//
	// host name
	//
	DOMElement *hostElem = m_doc->createElement( charToUC( "hostName" ));
	m_configElem->appendChild( hostElem );
	if( getHost( storage ) == true )
	{
		DOMText *hostText = m_doc->createTextNode( charToUC( storage ));
		hostElem->appendChild( hostText );
	}

	//
	// test bench ID
	//
	DOMElement *benchElem = m_doc->createElement( charToUC( "testBenchID" ));
	m_configElem->appendChild( benchElem );
	if( getBench( storage ) == true )
	{
		DOMText *benchText = m_doc->createTextNode( charToUC( storage ));
		benchElem->appendChild( benchText );
	}

	//
	// run the executable that writes the configuration file
	// only do the rest of configuration if it runs successfully
	//
	if( createConfigFile() == true )
	{
		connsBlock();
	}

	return;
}

void 
XW_Controller::connsBlock()
{
	m_connsElem = m_doc->createElement( charToUC( "connections" ));
	m_configElem->appendChild( m_connsElem );

	connBlock();
	return;
}
	 
void 
XW_Controller::connBlock()
{
	const int data_size = 100;
	int	numInstr	= -1;
	int instr		= -1;

	char storage[ STORAGE_SIZE + 1 ];
	char numOfInst[ data_size ];
	char cnt[ data_size ];
	char mod[ data_size ];
	char slot[ data_size ];
	char vendor[ data_size ];
	char deviceID[ data_size ];
	char iType[ data_size ];
	char iRev[ data_size ];
	char act[ data_size ];
	char drv[ data_size ];
	char port[ data_size ];


	//
	// open the connections text file
	// Cannot open then return
	//
	ifstream finput( CONFIG_FILE );
	if( finput.is_open() == false )
	{
		return;
	}

	//
	// determine number of instruments
	//
	finput.getline( storage, STORAGE_SIZE, '\n' );
	while( strncmp( storage, "size of THConfigMap is", strlen( "size of THConfigMap is" )) != 0 )
	{
		finput.getline( storage, STORAGE_SIZE, '\n' );
	}
	sscanf( storage, "%s %s %s %s %s", cnt, mod, slot, vendor, numOfInst );
	numInstr = atoi( numOfInst );

	if( numInstr <= 0 )
	{
		//
		// close file and return
		//
		finput.close();
		return;
	}

	//
	// advance to first instrument
	//
	finput.getline( storage, STORAGE_SIZE, '\n' );
	finput.getline( storage, STORAGE_SIZE, '\n' );

	//
	// loop through all instruments
	//
	for( instr=0 ; instr<numInstr ; instr++ )
	{
		//
		// get line from file
		//
		finput.getline( storage, STORAGE_SIZE, '\n' );
		sscanf( storage, "%s %s %s %s %s %s %s %s %s", 
			cnt, mod, slot, vendor, deviceID, iType, iRev, act, drv );

		//
		// create connection block
		//
		DOMElement *connElem = m_doc->createElement( charToUC( "connection" ));
		m_connsElem->appendChild( connElem );


		//
		// port
		//
		

		DOMElement *portElem = m_doc->createElement( charToUC( "port" ));
		connElem->appendChild( portElem );

        strcpy( port, "Mod:" );
        strcat( port, mod );
        strcat( port, "-Slot:" );
        strcat( port, slot );

		DOMText *portText = m_doc->createTextNode( charToUC( port ));
		portElem->appendChild( portText );

        
        if(mod[0]!='0')
        {
            strcpy( port, mod );
            strcat( port, slot );
        }
        else
            strcpy( port, slot );

        portElem->setAttribute( charToUC( "index" ), charToUC( port ));
		//
		// instrument
		//
		DOMElement *instrElem = m_doc->createElement( charToUC( "instrument" ));
		connElem->appendChild( instrElem );

		//
		// vendor ID
		//
		DOMElement *vendorElem = m_doc->createElement( charToUC( "vendorID" ));
		instrElem->appendChild( vendorElem );
		DOMText *vendorText = m_doc->createTextNode( charToUC( vendor ));
		vendorElem->appendChild( vendorText );

		//
		// device ID
		//
		DOMElement *deviceElem = m_doc->createElement( charToUC( "deviceID" ));
		instrElem->appendChild( deviceElem );
		DOMText *deviceText = m_doc->createTextNode( charToUC( deviceID ));
		deviceElem->appendChild( deviceText );

		//
		// card number
		//
		DOMElement *cardElem = m_doc->createElement( charToUC( "cardNum" ));
		instrElem->appendChild( cardElem );
		DOMText *cardText = m_doc->createTextNode( charToUC( cnt ));
		cardElem->appendChild( cardText );

		//
		// instrument type
		//
		DOMElement *typeElem = m_doc->createElement( charToUC( "InstrumentTypeName" ));
		instrElem->appendChild( typeElem );
		DOMText *typeText = m_doc->createTextNode( charToUC( iType ));
		typeElem->appendChild( typeText );

		//
		// instrument rev
		//
		DOMElement *revElem = m_doc->createElement( charToUC( "instrumentRev" ));
		instrElem->appendChild( revElem );
		DOMText *revText = m_doc->createTextNode( charToUC( iRev ));
		revElem->appendChild( revText );

		//
		// is active
		//
		DOMElement *actElem = m_doc->createElement( charToUC( "isActive" ));
		instrElem->appendChild( actElem );
		DOMText *actText = m_doc->createTextNode( charToUC( act ));
		actElem->appendChild( actText );

		//
		// device driver info
		//
		DOMElement *drvElem = m_doc->createElement( charToUC( "deviceDriverInfo" ));
		instrElem->appendChild( drvElem );
		DOMText *drvText = m_doc->createTextNode( charToUC( drv ));
		drvElem->appendChild( drvText );
	}

	//
	// close file
	//
	finput.close();

	return;
}
// will execute command and will save output in to the file provided as second argument
bool XW_Controller::RunCommand(const char * command,const char* fileName)
{
	int status = 0;
	char storage[ STORAGE_SIZE + 1 ];

	strcpy( storage, command);
    strcat( storage, " > " );
	strcat( storage, fileName );

	status = system( storage );
	if( status != 0 )
	{
		cout << "Could not run" << command  << __FILE__ << __LINE__ << endl;
		return( false );
	}
	
	//
	// use system() to run the executable gathering the 
	// configuration data and creating the connections file
	//
	return( true );

}


//******************************
//
// intermediate calls
//
//*******************************
bool XW_Controller::createConfigFile()
{
	int status = 0;
	char storage[ STORAGE_SIZE + 1 ];

	strcpy( storage, "$DMD/bin/UT_THConfigMap > " );
	strcat( storage, CONFIG_FILE );

	status = system( storage );
	if( status != 0 )
	{
		cout << "Could not run configuration tool: " << __FILE__ << __LINE__ << endl;
		return( false );
	}
	
	//
	// use system() to run the executable gathering the 
	// configuration data and creating the connections file
	//
	return( true );
}

//****************************************
//
// low level get's
//
//**********************************
bool
XW_Controller::getTesterMode( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}
	char  *szMode;
	if (((szMode=getenv("DMD_TESTER_MODE")) != NULL))  
	{
      	if (strcmp(szMode, "online") == 0)  
		{
            	strcpy(storage,"yes");
	      }
      	else if (strcmp(szMode, "offline") == 0)  
		{
      	      strcpy(storage,"no");
		}
	       else if (strcmp(szMode, "simulation") == 0)  
		{
            	strcpy(storage,"no");
		}
		else
		{
			return( false );
		}
	}
	else
	{
		return( false );
	}
	return( true );
}

bool
XW_Controller::getDate( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get date here
	//

    time_t timeVal;
    struct tm * pTM=NULL;
    
    (void)time(&timeVal);
    pTM = localtime(&timeVal);

    sprintf(storage,"%04d-%02d-%02dT%02d:%02d:%02d",pTM->tm_year+1900,
                                                pTM->tm_mon+1,
                                                pTM->tm_mday,
                                                pTM->tm_hour,
                                                pTM->tm_min,
                                                pTM->tm_sec);
/*    printf("local time in will be %s \n",storage);
    char * strTime = ctime(&timeVal);
    strcpy(storage,strTime);
    printf("time in will be %s \n",storage);*/
	
	return( true );
}

bool 
XW_Controller::getAppName( char *storage )
{ 
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get app name here
	//
	if( m_appName == NULL )
	{
		if( strlen( "Working app" ) > STORAGE_SIZE )
		{
			return( false );
		}
		strcpy( storage, "Working app" );
	}
	else
	{
		if( strlen( m_appName ) > STORAGE_SIZE )
		{
			return( false );
		}
		strcpy( storage, m_appName );
	}

	return( true );
}

bool 
XW_Controller::getAppRev( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get app rev here
	//
	if( strlen( "1" ) > STORAGE_SIZE )
	{
		return( false );
	}

	strcpy( storage, "1" );
	return( true );
}

bool 
XW_Controller::getSWRev( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get sw rev here
	//
	if( strlen( "1" ) > STORAGE_SIZE )
	{
		return( false );
	}

	strcpy( storage, "1" );
	return( true );
}

bool 
XW_Controller::getUserName( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get user name here
	//
	struct passwd * pPswrd = getpwuid(geteuid());
	if(NULL == pPswrd )
	{
		return( false );
	}
	if( strlen( pPswrd->pw_name) > STORAGE_SIZE )
	{
		return( false );
	}
	strcpy( storage,pPswrd->pw_name);
	return( true );
}

bool 
XW_Controller::getEMail( char *storage )
{
	if( storage == NULL )
	{
		return( false );
	}

	//
	// get email here
	//
	if( strlen( "pls set the email" ) > STORAGE_SIZE )
	{
		return( false );
	}

	strcpy( storage, "pls set the email" );
	return( true );
}

bool 
XW_Controller::getHost( char *storage )
{
	//
	// get host name here
	//
    
    if(-1 == gethostname(storage,STORAGE_SIZE))
    {
		return( false );
	}
    return( true );
}

bool 
XW_Controller::getBench( char *storage )
{
	//
	// get bench ID
	//
	strcpy( storage, "please set the bench name" );

	return( true );
}

void
XW_Controller::SetAppName( const char *name )
{
        if( m_appName != NULL )
        {
                delete[]( m_appName );
        }

        m_appName = new( char[ strlen( name ) + 1 ]);
        strcpy( m_appName, name );

        return;
}

