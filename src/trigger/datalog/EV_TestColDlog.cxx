//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski (based on the novel of the same name by Mike Carney)
// EV_TestColDlog.cxx  --
//
// 09-20-02 JT. Initialized ColTitle to NULL and ColNumber to 0 and check before
//              delete pointer//////////////////////////////////////////////////////////////////////

#include <dlog/EV_TestColDlog.hxx>
#include <mutex>

static char DefaultColTitle[] = "Unknown Test Column";

char* EV_TestColDlog::ActiveColTitle = NULL;
int EV_TestColDlog::ActiveColNumber = 0;
char* EV_TestColDlog::LastColTitle = NULL;
int EV_TestColDlog::LastColNumber = 0;

static std::mutex Key1, Key2;

EV_TestColDlog::
EV_TestColDlog(const char *title, const int number, boolean immediate)
  : EV_DlogBase(EV_DLNoType),
    ColTitle( DefaultColTitle ),
    ColNumber( 0 )
{
    if (title)
        ColTitle = dlog_strcpy(title);
    ColNumber = number;

    {
    	std::unique_lock<std::mutex> lock(Key1);
    	LastColTitle = ColTitle;
    	LastColNumber = number;
    }

    // update the static members for any immediate-mode formatters...
    if(immediate)
      {
        LinkObject();
        Execute();
      }
    else
      DlogImmediateFormats();
}


EV_TestColDlog::
~EV_TestColDlog()
{
    if( ColTitle )
    {
        if (ActiveColTitle == ColTitle)
        {
    	    std::unique_lock<std::mutex> lock(Key2);
            ActiveColTitle = DefaultColTitle;
            ActiveColNumber = 0;
        }
	if (ColTitle != DefaultColTitle) {
            free(ColTitle);
	    ColTitle = NULL;
	}
    }
}


boolean EV_TestColDlog::
DoUserDlog(unsigned32, boolean)
{
    return TRUE;
}

void EV_TestColDlog::
Execute()
{
    std::unique_lock<std::mutex> lock(Key2);
    ActiveColTitle = ColTitle;
    ActiveColNumber = ColNumber;
}


// Deal with various ways to format the data
void EV_TestColDlog::
Format(evm_BaseDlogMethod*, FILE*, boolean)
{
    Execute();
}


void EV_TestColDlog::
DebugDump()
{
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

