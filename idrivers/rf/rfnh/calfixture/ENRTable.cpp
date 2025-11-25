#include <math.h>
#include <algorithm>
#include <assert.h>
#include "ENRTable.h"
#include "LoadBoard.h"
#include "AutoCalLoadBoard.h"

extern StiTesterApi* tester;

const char CENRTable::m_strSNprefix[] = "SN:";

bool CENRTable::OpenFile( FILE **f, const char* path, bool isAutoRfLoadBoard ) const
{
    do {
        *f = fopen( path, "r" );

        if ( !(*f) )
        {
            if(!isAutoRfLoadBoard)
            {
                string msg("Unable to load noise diode ENR table from \"");
                msg += string( path ) + "\"\nPlease create the file and press \"Ok\" to retry or \"Cancel\" to abort the program.";
            
                if ( tester->PromptBox( msg.c_str(), PB_OKCANCEL ) != PBR_OK )
                    return false;
            }
            else
            {
                tester->DLogTestMessage(1, string("Unable to load noise diode ENR table from \"") + path + "\"");
                return false;
            }
        }
    } while ( !(*f) );

    return true;
}


void CENRTable::ReadAllSNs( FILE *f, const char* path, StrArr &strArr ) const
{
    const unsigned int buf_sz = 128;
    char buf[buf_sz];

    strArr.clear();

    for ( unsigned int line_num = 1;  fgets(buf, buf_sz, f);  line_num++ )
    {
        char *pstr = strstr( buf, m_strSNprefix );
        if ( pstr )
        {
            pstr = &pstr[strlen(m_strSNprefix)];
            size_t indx = strspn( pstr, " \t\r\n" );

            if ( indx >= strlen(pstr) )
            {
                char nbuf[32];
                snprintf( nbuf, sizeof(nbuf), "%d", line_num );
                tester->DLogTestMessage(1, string("No serial number of noise diode specified in \"") + path + "\":" + nbuf );
                continue;
            }

            pstr = &pstr[indx];
            indx = strcspn( pstr, " \t\r\n" );

            if ( indx < strlen(pstr) )
                pstr[indx] = 0;

            strArr.push_back( pstr );
        }
    }
}




void CENRTable::Load( FILE *f, const char* sn )
{
    const unsigned int buf_sz = 128;
    char buf[buf_sz];
    double freq, enr;
    bool bDoRead = false;

    assert( f );
    rewind( f );

    while ( fgets(buf, buf_sz, f) )
    {
        char *pstr = strstr( buf, m_strSNprefix );
        if ( pstr )
        {
            if ( bDoRead )
                break;

            pstr = &pstr[strlen(m_strSNprefix)];
            size_t indx = strspn( pstr, " \t" );

            if ( indx < strlen(pstr)  &&  strstr(&pstr[indx], sn) )
            {
                clear();
                m_strSN = sn;
                bDoRead = true;
            }
        }

        if ( bDoRead  &&  sscanf(buf, "%lf %lf", &freq, &enr ) == 2 )
            AddPair( freq, enr );
    }

    fclose ( f );
}


static unsigned int MultiChoiceMenu( const string &msg, const StrArr &choices )
{
	char buf[64];
	unsigned int res = 0, n = 0;
	string prompt(msg);
	
	for ( StrArr::const_iterator i = choices.begin();  i != choices.end();  i++ )
	{
		snprintf( buf, sizeof(buf), "\t%d. ", ++n );
		prompt += buf + *i + "\n";
	}

#if (defined(WIN32) || defined(PSEUDO_TESTSCAPE))
	prompt += "\nIs it option #";
	
	for ( int ans = PBR_NO;  ans != PBR_YES; )
	{
		res++;
		res = (res-1) % choices.size() + 1;
		sprintf( buf, "%d", res );
		string prompt2 = prompt + buf + "?\n";
		ans = tester->PromptBox( prompt2.c_str(), PB_YESNOCANCEL );

		if ( ans == PBR_CANCEL )
			return 0;
	}
#else	// !WIN32
	snprintf( buf, sizeof(buf), "%d", n );
	prompt += string("\nSelect one option from the list above [1-") + buf + "]: ";

	do {
		const char *strRes = tester->QuestionBox( prompt.c_str() );
		res = atoi( strRes );

		if ( res < 1  ||  res > n )
			prompt = string("Invalid answer. Enter positive integer from 1 to ") + buf + ": ";
	} while ( res < 1  ||  res > n );
#endif	// WIN32

	return res;
}


bool CENRTable::LoadGuts(const char* directory, bool isAutoRfLoadBoard, bool show_message)
{
    FILE *f = 0;
    StrArr SNarr;
    char path[512];
    unsigned int nSN = 0;
    bool bRepeat = false, bCnfrm = false;

    tester->GetSysPath( "NoiseDiode.cal", path );
    if (isAutoRfLoadBoard)
    {
        char basePath[256];
        bool foundOne = false;

        if (directory && strlen(directory))
        {
            strcpy(basePath, directory);
            foundOne = true;
        }
        else if (GetUsbPath(basePath,sizeof(basePath)))
        {
            foundOne = true;
        }

        if (foundOne)
        {
            snprintf(path, sizeof(path), "%sNoiseDiode.cal.txt", basePath);
        }
    }
    string strAddTbl = string("Add noise diode serial number and its ENR table in \"") + path + "\" if neccessary.\nPress \"Ok\" to reread the file or \"Cancel\" to abort the program: ";

    do {
        do {
            if ( !OpenFile(&f, path) )
                return false;

            ReadAllSNs( f, path, SNarr );
            bRepeat = false;

            if ( SNarr.size() <= 0 )
            {
                string msg("No \"");
                msg += string(m_strSNprefix) + "\" line found in \"" + path + "\" to prefix serial number of noise diode.\n\n" + strAddTbl;
                    
                if ( tester->PromptBox( msg.c_str(), PB_OKCANCEL ) != PBR_OK )
                    return false;

                fclose( f );
                bRepeat = true;
            } else if ( SNarr.size() == 1 )
            {
                nSN = 0;
        if (show_message)
          tester->DLogTestMessage(1, string("ENR table of noise diode with serial number ") + SNarr[0] + " found in \"" + path + "\"" );
            } else
            {
                string msg("ENR tables of the following noise diodes found in \"");
                msg += string( path ) + "\" by their serial numbers:\n\n";
                SNarr.push_back( "None of the above." );
                nSN = MultiChoiceMenu( msg, SNarr ) - 1;

                if ( nSN + 1 == SNarr.size() )
                {
                    if ( tester->PromptBox( strAddTbl.c_str(), PB_OKCANCEL ) != PBR_OK )
                        return false;

                    fclose( f );
                    bRepeat = true;
                }
            }
        } while ( bRepeat );

        Load( f, SNarr[nSN].c_str() );

        bCnfrm = Confirm(isAutoRfLoadBoard);

        if ( !bCnfrm )
            if ( tester->PromptBox( strAddTbl.c_str(), PB_OKCANCEL ) != PBR_OK )
                return false;
    } while ( !bCnfrm );

    return true;
} // LoadGuts




bool CENRTable::LoadAutoCal(const char* directory, bool show_message)
{
    return LoadGuts(directory, true, show_message);
}




bool CENRTable::Load(bool isAutoRfLoadBoard, bool show_message)
{
    return LoadGuts("", isAutoRfLoadBoard, show_message);
}




void CENRTable::AddPair( double freq, double nf )
{
    push_back( CFreqEnrPair(freq, nf) );
}


static double dB2Ratio( double x_dB )
{
    return pow( 10.0, x_dB*0.1 );
}


#if 0
// unused static function has been commented out to suppress compiler
// warnings.
static double Ratio2dB( double ratio )
{
    return 10*log10( ratio );
}
#endif


double CENRTable::GetENR( double freq ) const
{
    unsigned int a, b;
    double enr = 0.0;

    find_span_by_freq( *this, freq, a, b );

    if ( a == b )
        enr = (*this)[a].GetENR();
    else
    {
        double enr1 = (*this)[a].GetENR(), enr2 = (*this)[b].GetENR(),
                f1 = (*this)[a].GetFreq(), f2 = (*this)[b].GetFreq();

        /*enr1 = dB2Ratio( enr1 );
        enr2 = dB2Ratio( enr2 );*/

        enr = enr1 + (freq-f1)*(enr2-enr1)/(f2-f1);
        //enr = Ratio2dB( enr );
    }

    enr = dB2Ratio( enr );

    return enr;
}


bool CENRTable::Confirm(bool isAutoRfLoadBoard) const
{
    const char strParam[] = "UseFirstNoiseDiode";
    bool bUseFirstND = tester->GParmExists( strParam )  &&  tester->GetGParmBool( strParam );
    string    strHdr("The following ENR table is loaded:"),
            strNDsn = string("Noise diode serial number: ") + m_strSN,
            strTblHdr("F, MHz\tENR, dB");

    if ( bUseFirstND )
    {
        tester->DLogTestMessage(1, strHdr );
        tester->DLogTestMessage(1, strNDsn );
        tester->DLogTestMessage(1, strTblHdr );
    }

    string msg = strHdr + "\n" + strNDsn + "\n" + strTblHdr + "\n";
    char buf[128];

    for ( const_iterator i = begin();  i != end();  i++ )
    {
        snprintf( buf, sizeof(buf), "%6.1lf\t%5.2lf", i->GetFreq()/1e6, i->GetENR() );

        if ( bUseFirstND )
            tester->DLogTestMessage(1, buf );
        else
            msg += string( buf ) + "\n";
    }

    if ( bUseFirstND )
        return true;

    msg += string("\nProceed with this data?" );

    // Don't do this if the AutoCal loadboard is installed
    if(!isAutoRfLoadBoard)
    {
        if ( tester->PromptBox( msg.c_str(), PB_YESNO ) != PBR_YES )
            return false;
        else
            return true;
    }
    else
        return true;
}
