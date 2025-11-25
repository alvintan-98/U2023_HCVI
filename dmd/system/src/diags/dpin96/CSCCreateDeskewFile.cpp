// Mawangi Kanyi
// 
// 
// Save New Deskew Values to file
// 
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <math.h>
#include <map>
#include <set>
#include "CSCCreateDeskewFile.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif    

using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace dpin96;

static const string& tag_DrvH         = "DrvH";
static const string& tag_DrvL         = "DrvL";
static const string& tag_DrvHL        = "DrvHL";
static const string& tag_DrvHiz       = "DrvHiz";
static const string& tag_StrbH        = "StrbH";
static const string& tag_StrbL        = "StrbL";
static const string& tag_StrbZ        = "StrbZ";
static const string& tag_StrbLZ       = "StrbLZ";
static const string& tag_StrbLV       = "StrbLV";
static const string& tag_StrbV        = "StrbV";
static const string& tag_StrbHZ       = "StrbHZ";
static const string& tag_StrbHV       = "StrbHV";
static const string& tag_OPENW        = "OpenW";

CSCCreateDeskewFile::CSCCreateDeskewFile(CSCDPIN96CardImp *dpin, int slot)
{
    m_slot   = static_cast<unsigned int>(slot);
    m_dpin = dpin;
    dpin->getNvm()->getDeskewDriveCalData(drvcal);
    dpin->getNvm()->getDeskewExpectCalData(expcal);
}

CSCCreateDeskewFile::~CSCCreateDeskewFile ( )
{
}

int CSCCreateDeskewFile::write_cal_file( )
{//void write_cal_file
    ofstream fout;
    vector<unsigned long int> channelNum;
    vector<unsigned long int> fileSlotNum;
    const string& header = "<?xml version=\"1.0\" ?>";
    const string& head_comment = "<!-- This is the cal file for a Dpin96 Instrument -->";
    const string& stylesheet = "<?xml-stylesheet type=\"text/css\" href=\"Dpin96Cal.css\"?>";
    const string& cal_comment = "<!-- The cal values are in pico seconds -->";
    const string& tag_Dpin96Cal = "Dpin96Cal";
    const string& tag_Timing   = "TimingAcCal";
    const string& tag_Channel  = "Channel";
    char  calDate[100];
    time_t t = drvcal.drvhs.getTimeDate();
    ctime_r(&t, calDate);
    const string& attr_serial  = " serialNumber=\"";
    const string& attr_calDate = " calDate=\"";
    const string& attr_cal_rev = " Rev=\"";
    const string& attr_number  = " number=\"";
    const string& indent = "  ";
    const string& tag_begin = "<";
    const string& tag_end = "</";
    const string& file = "/Dpin96AcCal";
    const string& tmp_file = "/tmp/Dpin96AcCal";
    const string& file_ext = ".xml";
    const string& rev_num = "0.01";
    const string& serial_num = m_dpin->getFeature()->getSerialNumber();
    bool initFile = TRUE;
    string filename;
    string filedir;
    ostringstream slot_s;  

    fout.precision(5);
    fout.width(5);
    int result = keTR_PASSED;
    
    for ( unsigned int ch = 0; ch < dpin96::NUM_OF_CHNLS_PER_BRD; ch++ ) 
	{//for ( unsigned int ch = 0
	    
	    if (initFile){ // iterate thru sig names get no of file
		initFile  = FALSE;
		
		if (fout.is_open()){ // if its open then you must be done
		    // TimingAcCal end
		    fout << indent
			 << tag_end
			 << tag_Timing
			 << ">" << endl;
		    
		    // Dpin96Cal end
		    fout << tag_end 
			 << tag_Dpin96Cal
			 << ">" << endl;
		    fout.close();
		}
		
		slot_s << m_slot;
		getCalDir(filedir);
		filename = filedir + file + "_S_" + slot_s.str() + file_ext;
		if (!fout.is_open()) {
		    //cout << "Saving file: " << filename << endl;
		    fout.open(filename.data());		    
		    // save in cal dir if can't then local dir
		    if (!fout.is_open()){
			//cout << "Couldn't open file: " << filename << endl;
			fout.close();
			filename = tmp_file + "_M_0" + "_S_" + slot_s.str() + file_ext;
			fout.open(filename.data());
			if (!fout.is_open()){
			    fout.close();
			  //  cout << "Couldn't open file: " << filename << endl;
			    result = keTR_FAILED;
			    return result;
			}
			//cout << "Saving file in /tmp: " << filename << endl;
		    }
		}
		slot_s.str(""); // clear 
		
		fout << header << endl;
		fout << head_comment << endl;
		fout << stylesheet << endl;
		
		// Dpin96Cal begin
		fout << tag_begin 
		     << tag_Dpin96Cal
		     << attr_serial << serial_num
		     << "\""
		     << attr_calDate << calDate
		     << "\">"
		     << endl;
		
		// TimingAcCal begin
		fout << indent
		     << tag_begin
		     << tag_Timing
		     << attr_cal_rev << rev_num
		     << "\">"
		     << endl;
		
		fout << indent << indent
		     << cal_comment << endl;
	    }
	    
	    // Channel begin
	    fout << indent << indent
		 << tag_begin
		 << tag_Channel
		 << attr_number << ch
		 << "\">"
		 << endl;
	    
	    // Tg 1
	    writeOutOneChnlTgCal ( fout, ch, 0 );
	    // Tg 2
	    writeOutOneChnlTgCal ( fout, ch, 1 );
	    // Tg 3
	    writeOutOneChnlTgCal ( fout, ch, 2 );
	    // Tg 3
	    writeOutOneChnlTgCal ( fout, ch, 3 );
	    
	    
	    // Channel end
	    fout << indent << indent
		 << tag_end
		 << tag_Channel
		 << ">" << endl;
	} //for ( unsigned int ch = 0
    
    // TimingAcCal end
    fout << indent
	 << tag_end
	 << tag_Timing
	 << ">" << endl;
    
    // Dpin96Cal end
    fout << tag_end 
	 << tag_Dpin96Cal
	 << ">" << endl;
    
    fout.close();
    return result;
}

void
CSCCreateDeskewFile::writeOutOneEdgeTypeCalValues ( ofstream&     fout,
						    const string& tg_tag_Name,
						    unsigned int  tgCalValue )
{
    const string& indent = "  ";
    const string& tag_begin = "<";
    const string& tag_end = "</";
    
    fout << indent << indent << indent << indent
	 << tag_begin
	 << tg_tag_Name
	 << ">"
	 << tgCalValue
	 << tag_end
	 << tg_tag_Name
	 << ">" << endl;
}

void
CSCCreateDeskewFile::writeOutOneChnlTgCal ( ofstream&           fout,
					    unsigned int        ch,
					    unsigned int        tgNum )
{		   
    const string& indent       = "  ";
    const string& tag_begin    = "<";
    const string& tag_end      = "</";
    const string& attr_number  = " number=\"";

    const string& tag_Tg       = "Tg";

    // Tg begin
    fout << indent << indent << indent
	 << tag_begin
	 << tag_Tg
	 << attr_number << tgNum
	 << "\">"
	 << endl;

    writeOutOneEdgeTypeCalValues ( fout, tag_DrvHiz, drvcal.drvzs.getDrvZ().calValues[ch][tgNum] );
    writeOutOneEdgeTypeCalValues ( fout, tag_DrvH,   drvcal.drvhs.getDrvH().calValues[ch][tgNum] );
    writeOutOneEdgeTypeCalValues ( fout, tag_DrvL,   drvcal.drvls.getDrvL().calValues[ch][tgNum] );
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbH,  expcal.ehs.cm0.getDeskewCompTimeT2().getExpH().calValues[ch][tgNum] );
    writeOutOneEdgeTypeCalValues ( fout, tag_StrbL,  expcal.els.cm1.getDeskewCompTimeT2().getExpL().calValues[ch][tgNum] );
    writeOutOneEdgeTypeCalValues ( fout, tag_OPENW,  expcal.ows.getOW().calValues[ch][tgNum] );

    // Tg end
    fout << indent << indent << indent
	 << tag_end
	 << tag_Tg
	 << ">" << endl;
}

void
CSCCreateDeskewFile::getCalDir(string &dir_str)
{

    ostringstream str;
    const int STRLEN = 255;
    char host[STRLEN] = "";
    if (gethostname(host, STRLEN) !=0) strcpy (host, "unknownhost");
    if (getenv("DMD") == 0) {
        str << "/usr/dmd/current/system";
    } else {
        str << getenv("DMD");
    }
    str << "/cal";
    str << "/" << host;
    dir_str = str.str();
}
