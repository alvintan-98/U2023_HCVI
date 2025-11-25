/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      SignalHeader.cxx

   Created:
      3/10/93

   Purpose:
      Definition of the 4gl SignalHeader Object. 

   History:
      7/14/93     GLT   Created
      3/1/1999    GLT   added support for scan patterns.
      10/25/99     JT   Change back to using the GetName() of Pgid which
                        should get back the name of the pin and not the
                        connection name

 ***************************************************************************/


#include <ctype.h>
#include <TIPattern.hxx>

#if !defined(STAND_ALONE)
extern int ev_i_am_object_mgr;

#endif

using namespace std;


/* #define do_SEMAPHORE_CHECKS */

#ifdef do_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

char EVO_SignalHeaderWhiteSpace[256] = {
0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 
};

/* ------------------------------------- BaseSignalHeaderRec Class functions ------------------------------------------- */


    /****************************************************************************/
    /*      Constructor                                                         */
    /****************************************************************************/
BaseSignalHeaderRec::
BaseSignalHeaderRec(ev_signal_header_type type, const char* name, int data_ratio):
  BaseSharedObject(), 
  signal_name(name, BASE_SHARED_SHMINFO),  
  usage_count(1), 
  display_info(0), 
  cache_hex_size(0), 
  cache_display_size(-1),
  DataRatio(data_ratio),
  signal_type(type)

{
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"ENTER BaseSignalHeaderRec()");

	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT BaseSignalHeaderRec()");
}

    /****************************************************************************/
    /*      Destructor                                                          */
    /****************************************************************************/
BaseSignalHeaderRec::
~BaseSignalHeaderRec()

{
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"ENTER ~BaseSignalHeaderRec()");
    if (signal_name.dref() != NULL)
        signal_name.free();
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT ~BaseSignalHeaderRec()");
}

    /****************************************************************************/
    /*     Copy Constructor                                                     */
    /****************************************************************************/
BaseSignalHeaderRec:: 
BaseSignalHeaderRec( const BaseSignalHeaderRec &obj):
  BaseSharedObject(obj), 
  signal_name(obj.GetSignalName(), BASE_SHARED_SHMINFO), 
  usage_count(obj.usage_count), 
  display_info(obj.display_info), 
  ws_index(obj.ws_index) ,
  cache_hex_size(obj.cache_hex_size), 
  cache_display_size(obj.cache_display_size),
  DataRatio(obj.DataRatio),
  signal_type(obj.signal_type)
{
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"ENTER BaseSignalHeaderRec(copy constructor)");
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT BaseSignalHeaderRec(copy constructor)");
}

    /****************************************************************************/
    /*     Operator =                                                            */
    /****************************************************************************/
BaseSignalHeaderRec &BaseSignalHeaderRec:: 
operator=(const BaseSignalHeaderRec &obj)

{
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"ENTER operator=()");
    signal_name.strcpy(obj.GetSignalName(), BASE_SHARED_SHMINFO);
    display_info = obj.display_info;
    ws_index	 = obj.ws_index;
    DataRatio    = obj.DataRatio;
	//TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT operator=()");
    return *this;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int BaseSignalHeaderRec:: 
IncrementUsageCount()

{
  //    tr_assert(usage_count < 255);
    usage_count++;
    return usage_count;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int BaseSignalHeaderRec:: 
DecrementUsageCount()

{
  //    tr_assert(usage_count > 0);
    usage_count--;
    return usage_count;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
const char *BaseSignalHeaderRec::
GetSignalName() const

{
    return signal_name.dref();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int BaseSignalHeaderRec:: 
GetDisplaySize__vtl(int &hex_size) 

{
    if (SignalHidden()) return 0;
    int size = DataRatio;
    hex_size = 0;
    return size;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int BaseSignalHeaderRec::
GetDisplaySize(int &hex_size, int include_separator) 
    
{
    int offset = 0;
    if (include_separator && ContainsSeparator())
        offset = 1;

#if !defined (STAND_ALONE)
    SetVPtr();
#endif // !defined (STAND_ALONE)

    cache_display_size = GetDisplaySize__vtl(hex_size);
    cache_hex_size     = hex_size;
    return cache_display_size + offset;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void BaseSignalHeaderRec:: 
SetDisplayRadix__vtl(int radix)

{
    display_info = (display_info & DISPLAY_BITS_MINUS_RADIX) | radix;
    InitCacheSizes();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void BaseSignalHeaderRec::
SetDisplayRadix(int radix)
    
{
#if !defined (STAND_ALONE)
    SetVPtr();
#endif // !defined (STAND_ALONE)

    SetDisplayRadix__vtl(radix);
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void BaseSignalHeaderRec:: 
DebugDump__vtl(FILE *file, int indent) const

{
    fprintf (file, "%sBaseSignalHeaderRec Debug dump \n", EV_NS(Indent(indent)));
    fprintf (file, "%ssignal_name = '%s'\n",EV_NS(Indent(indent+1)), EV_NS(signal_name.dref()));
    fprintf (file, "%stype        = %s\n", EV_NS(Indent(indent+1)), EV_NS(GetTypeStr()));
    fprintf (file, "%sdisplayinfo = %X\n", EV_NS(Indent(indent+1)), display_info);
    fprintf (file, "%sws_index      = %d\n", EV_NS(Indent(indent+1)), ws_index);
    fprintf (file, "%susage_count = %d\n", EV_NS(Indent(indent+1)), usage_count);
    fprintf (file, "%sDataRatio = %d\n", EV_NS(Indent(indent+1)), DataRatio);
}

void BaseSignalHeaderRec::
Clear__vtl()
{
}

#if !defined (STAND_ALONE)
void BaseSignalHeaderRec:: 
DebugDump(FILE *file, int indent) const

{
  SetVPtr();

  DebugDump__vtl(file, indent);
}

#endif // !defined (STAND_ALONE)

void BaseSignalHeaderRec::Destruct()
{
#if !defined (STAND_ALONE)
  SetVPtr();
#endif // !defined (STAND_ALONE)
  delete this;
}

void BaseSignalHeaderRec::
Clear() 
{
#if !defined (STAND_ALONE)
    SetVPtr();
#endif // !defined (STAND_ALONE)
    Clear__vtl();
}


static const char *SignalHeaderTypeNames[] =
{
  "EV_SIGNAL_HEADER_NOTHING",
  "EV_SIGNAL_HEADER_PIN_REC",
  "EV_SIGNAL_HEADER_BUS_REC",
  "EV_SIGNAL_HEADER_SCAN_REC"
};

const char *BaseSignalHeaderRec::GetTypeStr(ev_signal_header_type sig_type)
{
  return SignalHeaderTypeNames[sig_type];
}

const char *BaseSignalHeaderRec::GetTypeStr() const
{
  return GetTypeStr(signal_type);
}

void BaseSignalHeaderRec::SetSignalName(const char* name)
{ 
  signal_name.strcpy(name, BASE_SHARED_SHMINFO); 
}

/* ------------------------------------- SignalHeaderPinRec Class functions ------------------------------------------- */

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderPinRec::
SignalHeaderPinRec(const char* name, EV_Pgid pin_id, int separator, int data_ratio): 
    BaseSignalHeaderRec(EV_SIGNAL_HEADER_PIN_REC, name, data_ratio)

{
    ws_index	 = (int)pin_id;
    if (separator)
        display_info = DISPLAY_SIGNAL_SEPARATOR; // set separator bit, not hidden, radix = 0; 
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderPinRec::
~SignalHeaderPinRec()

{
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderPinRec::
SignalHeaderPinRec( const SignalHeaderPinRec &obj): BaseSignalHeaderRec(obj)

{
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderPinRec &SignalHeaderPinRec::
operator=(const SignalHeaderPinRec &obj)

{
    return (SignalHeaderPinRec&) BaseSignalHeaderRec::operator=(obj);
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void SignalHeaderPinRec::
DebugDump__vtl(FILE *file, int indent) const

{
    fprintf (file, "%sSignalHeaderPinRec Debug dump \n", EV_NS(Indent(indent)));
    BaseSignalHeaderRec::DebugDump__vtl(file,indent);
    fprintf (file, "\n");
}

/* ------------------------------------- SignalHeaderBusRec Class functions ------------------------------------------- */

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderBusRec::
SignalHeaderBusRec(const char* name, int disp_radix, EV_Pgid group_id, int separator, int data_ratio): 
    BaseSignalHeaderRec(EV_SIGNAL_HEADER_BUS_REC, name, data_ratio), 
    pgid(group_id),
    bits_per_pin(1)

{
    SetDisplayRadix__vtl(disp_radix);    // set radix bits 
    int num_pins = 0;
    int* pins	 = group_id.GetPinList(num_pins);
    ws_index	 = pins[0];
    if (separator)
        display_info = DISPLAY_SIGNAL_SEPARATOR | (display_info & DISPLAY_RADIX_BITS); // add separator bit
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderBusRec::
~SignalHeaderBusRec()

{
    pgid.Deallocate();   // Need to free buses to aviod pgid allocation growth
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderBusRec::
SignalHeaderBusRec( const SignalHeaderBusRec &obj) : BaseSignalHeaderRec(obj),
pgid(obj.pgid), bits_per_char(obj.bits_per_char), bits_per_pin(obj.bits_per_pin)

{
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderBusRec &SignalHeaderBusRec::
operator=(const SignalHeaderBusRec &obj)

{
    (void) BaseSignalHeaderRec::operator=(obj);
    pgid = obj.pgid;
    bits_per_char = obj.bits_per_char;
    bits_per_pin = obj.bits_per_pin;
    return *this;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int SignalHeaderBusRec::
GetDisplaySize__vtl(int &hex_size) 
{
    if (SignalHidden()) return 0;
    int size = 1;
    int num_pins = pgid.NumPins();
    if (GetDisplayRadix() > 1)
	{
	hex_size = ((num_pins-1) / bits_per_char + 1) * bits_per_pin;
	size = hex_size + 1;
	}
    else
	{
	    size = num_pins; // * GetDataRatio();
	hex_size = size;
	}
    
    return size;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void SignalHeaderBusRec::
SetDisplayRadix__vtl(int radix)

{
    int lradix = radix;
    display_info  = (display_info & DISPLAY_BITS_MINUS_RADIX) | radix;
    bits_per_char = 0;
    while (radix >= 2)
        {
        bits_per_char++;
        radix = radix /2;
        }
    if (lradix < 2)
	bits_per_char = 1;
    InitCacheSizes();
}

void SignalHeaderBusRec::
Clear__vtl()
{
    pgid = EV_Pgid();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void SignalHeaderBusRec::
DebugDump__vtl(FILE *file, int indent) const

{
    fprintf (file, "%sSignalHeaderBusRec Debug dump \n", EV_NS(Indent(indent)));
    BaseSignalHeaderRec::DebugDump__vtl(file,indent);
    fprintf (file, "%spin group id info:\n", EV_NS(Indent(indent)));
    pgid.DebugDump(file, indent+1);
    fprintf (file, "%sbits_per_char = %d\n", EV_NS(Indent(indent+1)), bits_per_char);
    fprintf (file, "%sbits_per_pin  = %d\n", EV_NS(Indent(indent+1)), bits_per_pin);
    fprintf (file, "\n");
}

/* ------------------------------------- SignalHeaderScanRec Class functions ------------------------------------------- */


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderScanRec::
SignalHeaderScanRec(const char* name, EV_Pgid pin_id, int chainlength, const char* fillalias, SignalHeaderScanFillMode fillmode, int separator):
    BaseSignalHeaderRec(EV_SIGNAL_HEADER_SCAN_REC, name, 1),
    chain_length(chainlength),
    fill_alias(fillalias, BASE_SHARED_SHMINFO),
    fill_mode(fillmode)
    
  
{
    ws_index	 = (int)pin_id;
    if (separator)
        display_info = DISPLAY_SIGNAL_SEPARATOR; // set separator bit, not hidden, radix = 0; 
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderScanRec::
~SignalHeaderScanRec()

{
    if (fill_alias.dref() != NULL)
        fill_alias.free();                // free space for fill_alias of scan pin.
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderScanRec::
SignalHeaderScanRec( const SignalHeaderScanRec &obj): 
  BaseSignalHeaderRec(obj),
  chain_length (obj.chain_length),
  fill_alias (obj.fill_alias.dref(), BASE_SHARED_SHMINFO),
  fill_mode (obj.fill_mode)
  

{
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderScanRec &SignalHeaderScanRec::
operator=(const SignalHeaderScanRec &obj)

{

  (void) BaseSignalHeaderRec::operator=(obj);
  fill_alias.strcpy(obj.fill_alias.dref(), BASE_SHARED_SHMINFO) ;
  chain_length = obj.chain_length;
  fill_mode = obj.fill_mode;
  return *this;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
const char *SignalHeaderScanRec::
GetFillAlias() const

{
    return fill_alias.dref();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int SignalHeaderScanRec::
GetDisplaySize__vtl(int &hex_size) 
{
    if (SignalHidden()) return 0;
    hex_size = 0;
    int size = chain_length +1;
    
    return size;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void SignalHeaderScanRec::
DebugDump__vtl(FILE *file, int indent) const

{
    fprintf (file, "%sSignalHeaderScanRec Debug dump \n", EV_NS(Indent(indent)));
    BaseSignalHeaderRec::DebugDump__vtl(file,indent);
    fprintf (file, "%schain_length = %d\n", EV_NS(Indent(indent)), chain_length);
    fprintf (file, "%sfill_alias = %s\n", EV_NS(Indent(indent)), EV_NS(fill_alias.dref()));
    fprintf (file, "%sfill_mode = %d\n", EV_NS(Indent(indent)), (int)fill_mode);
    fprintf (file, "\n");
}

/* ------------------------------------- EVO_SignalHeader Class functions ------------------------------------------- */

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
EVO_SignalHeader::
EVO_SignalHeader(const char* hname, const PatternLV* parent, int number_signals, int old_header_id):
  BaseSymbol(hname, EV_SIGNAL_HEADER),
  ParentPtr(parent),
  num_signals(0), 
  signal_index(0), 
  num_sigs_copied(0), 
  max_chain_length(0), 
  max_data_ratio(0), 
  created(0), 
  signal_pins(), 
  display_pins(BASE_SYMBOL_SHMINFO, 32,number_signals), 
  header_id(), 
  vector_data(NULL), 
  vector_index(0), 
  cell_string_index(0),
  ErrorPtr(),
  cache_recs(NULL), 
  cache_error_ptr(NULL), 
  pins_to_parse(0),
  multi_data_element_num (0),
  elements_in_scan_chain(0),
  cache_for_decompile(FALSE),
  cached_vec_size_sep_false(0),
  cached_vec_size_sep_true(0),
  cached_pins_to_parse(0),
  cached_rec_index(NULL),
  cached_ws_index(NULL),
  cached_num_spaces(NULL),
  cached_separator(NULL),
  cached_data_ratio(NULL),
  cached_signal_type(NULL),
  user_name(),
  save_to_eva(TRUE),
  contains_bus(FALSE)
{
  //    CHECK_SEM;

  // Add new header to list if old does not exist, otherwise replace the
  // existing entry when ovelaying the object.
    if ( old_header_id < 0 )
      header_id = EV_HeaderId::Allocate(*this);
    else
#if !defined(STAND_ALONE)
      header_id = EV_HeaderId::Replace(*this, old_header_id);
#else
      header_id = EV_HeaderId::Allocate(*this);
#endif
    signal_pins.Allocate();
    signal_index = 0;                        

#if !defined(STAND_ALONE)    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
    PutFlavorFilter("VLSI");
    Status_Reserved();
#endif

}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
EVO_SignalHeader::
~EVO_SignalHeader()
{
    Clear(true);
    EV_HeaderId::Deallocate(header_id);
}


//-------------------------------------------------------------------------------------------------------
// Removes all the signal records from this SignalHeader used by ResyncPinListData when the pin list
// is modified. The contents are removed and it is ready to add new signals.
//-------------------------------------------------------------------------------------------------------
void EVO_SignalHeader::
Clear(bool isDestruct)
{
    for (int index = 0; index < num_signals; index++) {
	BaseSignalHeaderRec *rec = display_pins[index].dref();
	if (rec != NULL)
	    if (rec->DecrementUsageCount() == 0) {
		if (isDestruct == false)
		    rec->Clear();
		rec->Destruct();            // free space used by the HeaderSignal record
	    }
	display_pins[index] = NULL;
    }
    display_pins.Zap();

    if (isDestruct) {
        signal_pins.Deallocate();
	user_name.free();
    }
    else
        signal_pins.Clear();

    //    tr_assert (vector_data == NULL);                // vector data will be deleted by ParsingComplete
    if (cache_recs != NULL)
	DisableCache();

    created = 0;
    signal_index = 0;
    num_signals = 0;
    num_sigs_copied = 0;
    max_chain_length = 0;
    max_data_ratio = 0;
    vector_data = NULL;
    vector_index = 0;
    cell_string_index = 0;
    pins_to_parse = 0;
    multi_data_element_num = 0;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
EVO_SignalHeader::
EVO_SignalHeader(const char* shname, const EVO_SignalHeader &obj) : 
  BaseSymbol(shname, EV_SIGNAL_HEADER),
  ParentPtr(obj.ParentPtr),
  num_signals(obj.num_signals), 
  signal_index(0), 
  num_sigs_copied(obj.num_sigs_copied),
  max_chain_length(obj.max_chain_length), 
  max_data_ratio(obj.max_data_ratio),
  created(obj.created),
  signal_pins(obj.signal_pins), 
  display_pins(BASE_SYMBOL_SHMINFO, 32, obj.num_signals), 
  header_id(), 
  vector_data(NULL), 
  vector_index(0), 
  cell_string_index(0),
  ErrorPtr(), 
  cache_recs(NULL), 
  cache_error_ptr(NULL),
  pins_to_parse(0),
  multi_data_element_num (0),
  elements_in_scan_chain(0),
  cache_for_decompile(FALSE),
  cached_vec_size_sep_false(0),
  cached_vec_size_sep_true(0),
  cached_pins_to_parse(0),
  cached_rec_index(NULL),
  cached_ws_index(NULL),
  cached_num_spaces(NULL),
  cached_separator(NULL),
  cached_data_ratio(NULL),
  cached_signal_type(NULL),
  user_name(),
  save_to_eva(TRUE),
  contains_bus(obj.contains_bus)
{
  //    CHECK_SEM;
    header_id = EV_HeaderId::Allocate(*this);

    for (int index = 0; index < obj.num_signals; index++)  // copy the display pins
        {
        if (obj.display_pins[index].dref() != NULL)
            {
		// copy the display pin array, to do this it is necessary to get the type of the record and
		// create a new record based on it. Downcasting in this operation it might not be the best way
		// to do this but at least it works.
            switch (obj.display_pins[index]->GetType()) {
                case EV_SIGNAL_HEADER_PIN_REC: 
                    {
                    SignalHeaderPinRec *pin_rec	= (SignalHeaderPinRec*) obj.display_pins[index].dref();
#if !defined (STAND_ALONE)
                    display_pins[index]		= new(BASE_SYMBOL_SHMINFO) SignalHeaderPinRec(*pin_rec);
#else		    
                    display_pins[index]		= new SignalHeaderPinRec(*pin_rec);
#endif // !defined (STAND_ALONE)
                    }
                    break;
                case EV_SIGNAL_HEADER_SCAN_REC:
                    {
                    SignalHeaderScanRec *scan_rec = (SignalHeaderScanRec*) obj.display_pins[index].dref();
#if !defined (STAND_ALONE)
                    display_pins[index]		  = new(BASE_SYMBOL_SHMINFO) SignalHeaderScanRec(*scan_rec);
#else
                    display_pins[index]		  = new SignalHeaderScanRec(*scan_rec);
#endif //!defined (STAND_ALONE)
                    }
                    break;
                case EV_SIGNAL_HEADER_BUS_REC:
                    {
                    SignalHeaderBusRec *bus_rec	= (SignalHeaderBusRec*) obj.display_pins[index].dref();
#if !defined (STAND_ALONE)
                    display_pins[index]		= new(BASE_SYMBOL_SHMINFO) SignalHeaderBusRec(*bus_rec);
#else
                    display_pins[index]		= new SignalHeaderBusRec(*bus_rec);
#endif //!defined (STAND_ALONE)
                    }
                    break;
	    }
            }
        }

    if (num_sigs_copied > 0) // link the each copied signal to one record
        {
	int* signal_cloned = new int[obj.num_signals];
	memset (signal_cloned, FALSE, num_signals*sizeof(int));
        for (int index_inner = 0; index_inner < obj.num_signals; index_inner++) 
            {
            if (obj.display_pins[index_inner].dref() != NULL && signal_cloned[index_inner] == FALSE)
                {
                int usage_count	= obj.display_pins[index_inner]->GetUsageCount();
                if (usage_count > 1)
                    {
		    // diana, 8/2004 - separating this into two lines solved a strange 
		    // inline problem, so don't recombine them into 
                    // BaseSignalHeaderRecPtr orig_ptr = obj.display_pins[index_inner];
		    // BaseSignalHeaderRecPtr new_ptr  = display_pins[index_inner];

		    const BaseSignalHeaderRecPtr &orig_ptr_ref = obj.display_pins[index_inner];
                    BaseSignalHeaderRecPtr orig_ptr(orig_ptr_ref);  // get the pointer to the record		      
		    BaseSignalHeaderRecPtr &new_ptr_ref  = display_pins[index_inner];
		    BaseSignalHeaderRecPtr new_ptr(new_ptr_ref);    // get the pointer to the cloned record
			// now search the array for other occurances of this record
                    int recs_found = 0;
                    for (int si = index_inner+1; recs_found < usage_count -1; si++)
                        {
                        if (obj.display_pins[si] == orig_ptr)
                            {
                            recs_found++;
                            display_pins[si]->Destruct();      // remove copy of record
                            display_pins[si] = new_ptr;        // copy the pointer
			    signal_cloned[si] = TRUE;          // this signal has been copied.
                            }
                        }
        
                    }
                }
            }

	delete[] signal_cloned;
        }

#if !defined(STAND_ALONE)    
    Status_Reserved();
#endif // !defined(STAND_ALONE)   

}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
BaseSignalHeaderRec* EVO_SignalHeader::
GetSignalHeaderRec(int rec_index) const
{
    if (cache_recs == NULL)
        return (BaseSignalHeaderRec*) display_pins[rec_index].dref();
    else
        return cache_recs[rec_index];
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void EVO_SignalHeader::
SetErrorPtr (const PatternErrorObject* error_ptr)

{
    ErrorPtr = error_ptr;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
AddSignal (EV_Pgid pin_id, int separator, int data_ratio)

{
    if (created) return -1;                                            // error cannot add signals to an existing header
    if (data_ratio > max_data_ratio)
	max_data_ratio = data_ratio;

    //    CHECK_SEM;
    if (signal_index >0 && pin_id <= signal_pins)
        return -2;                                                    // duplicate pins added error
    signal_pins.GetData()->AddPin(pin_id);                            // add pin to signal list

#if !defined (STAND_ALONE)
    display_pins[signal_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderPinRec( pin_id.GetName(), pin_id, separator, data_ratio);

#else
    display_pins[signal_index] = new SignalHeaderPinRec( pin_id.GetName(), pin_id, separator, data_ratio);
#endif // !defined (STAND_ALONE)
    signal_index++;        
    num_signals++;
    return 0;                        // signal was added correctly
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
AddBus (const char* busname, EV_Pgid group_id, int display_radix, int separator, int data_ratio)

{
    if (created) return -1;                                            // error cannot add signals to an existing header
    if (data_ratio > max_data_ratio)
	max_data_ratio = data_ratio;

    //    CHECK_SEM;
    if (group_id.IsPin() || !group_id.IsGroup())
        return -1;

	// add pins in the bus to the signal_pins list

    int num_pins		 = 0;
    int* pin_list		 = group_id.GetPinList(num_pins);                        // get the list of pins in the bus
    EV_PinGroupData *signal_data = signal_pins.GetData();
    for (int pin_index = 0; pin_index < num_pins; pin_index++)
        {
        EV_Pgid pin_id = pin_list[pin_index];
        if (signal_index >0 && pin_id <= signal_pins)                    // check for duplicate pins
            return -1;                                                    // duplicate pins added error
        signal_data->AddPin(pin_id);                                    // add pin to signal list
        } 
    
#if !defined (STAND_ALONE)
    display_pins[signal_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderBusRec(busname, display_radix,group_id, separator, data_ratio); 
#else
    display_pins[signal_index] = new SignalHeaderBusRec(busname, display_radix,group_id, separator, data_ratio); 
#endif // !defined (STAND_ALONE)
						  
    signal_index++;        
    num_signals++;
    contains_bus = TRUE;
    return 0;                        // signal was added correctly
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
AddScanData (EV_Pgid pin_id, int chainlength, const char* fillalias, SignalHeaderScanFillMode fillmode, int separator)

{
    if (created) return -1;                                            // error cannot add signals to an existing header

    //    CHECK_SEM;
    if (signal_index >0 && pin_id <= signal_pins)
        return -2;                                                    // duplicate pins added error

    signal_pins.GetData()->AddPin(pin_id);                            // add pin to signal list
#if !defined (STAND_ALONE)
    display_pins[signal_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderScanRec(pin_id.GetName(),  pin_id,chainlength, fillalias, fillmode, separator); 
#else
    display_pins[signal_index] = new SignalHeaderScanRec(pin_id.GetName(),  pin_id,chainlength, fillalias, fillmode, separator); 
#endif // !defined (STAND_ALONE)

    if (chainlength > max_chain_length)
      max_chain_length = chainlength;
    signal_index++;        
    num_signals++;
    return 0;                        // signal was added correctly
}


#if !defined(STAND_ALONE)
    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void EVO_SignalHeader::
SetDisplayRadix(int radix)
    
{
  //    CHECK_SEM;
    BaseSignalHeaderRec *signal_rec = display_pins[signal_index -1].dref();
    //    tr_assert (signal_rec != NULL);

    signal_rec->SetDisplayRadix(radix);
}
#endif // !defined(STAND_ALONE)



    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
SignalDefinitionComplete ()

{
  //    tr_assert (signal_index >=0);
    signal_index  = 0;
    created	  = 1;

    // set the pins to parse data member
    pins_to_parse = 0;
    BaseSignalHeaderRec* signal_rec = NULL;
    for (int index = 0; index < num_signals; index++)
        {
        signal_rec = display_pins[index].dref();
	if (signal_rec && !signal_rec->SignalHidden()) 
	  pins_to_parse++;
        }

    return 0;
}
        
#if !defined(STAND_ALONE)

int EVO_SignalHeader::
RemoveSignalRec(int rec_index)

{
    if (created) return -1;                                            // error cannot add signals to an existing header

    //    CHECK_SEM;
    if (rec_index >= signal_index) return -1;

    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
        {
        if (signal_rec->DecrementUsageCount() == 0)
            {
                // remove the pin from the signal_pins Pgid

            if (signal_rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
                {
                SignalHeaderBusRec* bus_rec = (SignalHeaderBusRec*)signal_rec;
                EV_Pgid pins		    = bus_rec->GetPgid(); 
                signal_pins.DifferenceEquals(pins);
                }
            else
                {
                int ws_index = signal_rec->GetWSIndex();
                signal_pins.DifferenceEquals(ws_index);

                }
            
            signal_rec->Destruct();            // free space used by the HeaderSignal record
            }
        }

    display_pins.Zap(rec_index);
    display_pins.Squeeze(rec_index);                // get rid of the old pointer
    num_signals--;
    signal_index--;                                 // removed a signal
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
RemoveSeparatorI(int rec_index)

{
  //    CHECK_SEM;

    int st = 0;  // status is ok
    //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();

    if (signal_rec != NULL)
        signal_rec->RemoveSeparator();
    else
        st = -1;
    return st;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
InsertSeparator(int display_index)

{
  //    CHECK_SEM;

    int rec_index = GetRecIndex(display_index);
    if (rec_index == -1) return -1;

    display_pins[rec_index]->InsertSeparator();
    return 0;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
HideSignal(int display_index)

{
  //    CHECK_SEM;

    int rec_index = GetRecIndex(display_index);
    if (rec_index == -1) return -1;

    display_pins[rec_index]->HideSignal();
    pins_to_parse--;
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
UnHideSignalI (int rec_index)

{
  //    CHECK_SEM;

    int st = 0;  // status is ok
    //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
      {
        signal_rec->UnHideSignal();
	pins_to_parse++;
      }
    else
        st = -1;
    return st;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
CopySignalI (int from_rec_index, int to_rec_index, boolean before)

{
  //    CHECK_SEM;

    int copy_index = to_rec_index;
    if (!before)    
        copy_index++;                                         // copy after the signal at to_rec_index
    display_pins.Skootch(copy_index);                         // make room for the copy
    if (from_rec_index > copy_index)
        from_rec_index++;                                       // from locatoion was moved by the Skootch
    display_pins[copy_index] = display_pins[from_rec_index];    // copy the pointers
    display_pins[copy_index]->IncrementUsageCount();            // increment the usage count
    num_signals++;                                              // account for new signals
    num_sigs_copied++;
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
CopySignal (int from_disp_index, int to_disp_index, boolean before)

{
  //    CHECK_SEM;

    int from_rec_index = GetRecIndex(from_disp_index);
    if (from_rec_index == -1) return -1;
    int to_rec_index = GetRecIndex(to_disp_index);
    if (to_rec_index == -1) return -1;

    return CopySignalI(from_rec_index, to_rec_index, before);
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
MoveSignalI (int from_index, int to_index, boolean before)

{
  //    CHECK_SEM;

    int copy_index = to_index;
    if (!before)    
        copy_index++;                                        // copy after the signal at to_index
    display_pins.Skootch(copy_index);                         // make room for the copy
    if (from_index > copy_index)
        from_index++;                                        // from locatoion was moved by the Skootch
    display_pins[copy_index] = display_pins[from_index];    // copy the pointers
    display_pins.Zap(from_index);
    display_pins.Squeeze(from_index);                        // get rid of the old pointer
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
MoveSignal (int from_disp_index, int to_disp_index, boolean before)

{
  //    CHECK_SEM;

    int from_rec_index = GetRecIndex(from_disp_index);
    if (from_rec_index == -1) return -1;
    int to_rec_index = GetRecIndex(to_disp_index);
    if (to_rec_index == -1) return -1;

    return MoveSignalI(from_rec_index, to_rec_index, before);
}



//-------------------------------------------------------------------------------------------------------
// insert a empty signal at the specified index.
//-------------------------------------------------------------------------------------------------------
int EVO_SignalHeader::
InsertSignal(int rec_index)
{
  if (rec_index < 0) return -1;
  display_pins.Skootch(rec_index);                         // make room for the new signal
  num_signals++;
  return 0;
}

//-------------------------------------------------------------------------------------------------------
// change the signal name for the specified index. The name must be a pin
// name. The return status will be 0 on success, and non zero if the pin
// name or index are not valid.
//-------------------------------------------------------------------------------------------------------
int EVO_SignalHeader::
SetSignal (int rec_index, const char* signal_name)
{

  if (rec_index < 0) return -1;
  EV_Pgid pgid = EV_Pgid::NameToPin(signal_name);
  if (pgid.Valid() == FALSE)
    return -1;


  BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();

  if (pgid <= signal_pins)
    {
      // the signal is a duplicate pin
      if (rec_index < num_signals)
	{
	  // the signal is either being inserted or modified
	  // remove the siganl rec entry
	  if (signal_rec == NULL)
	    {
	      // Insert Signal was called, and we need to decrement the number of pins.
	      // and remove the empty slot created by the insert
	      display_pins.Zap(rec_index);
	      display_pins.Squeeze(rec_index);                // get rid of the old pointer
	      num_signals--;
	    }
	  else
	    {
	      // check to see if this pin is the same as the existing pin
	      // if so return with 0 status and do nothing.
	      if (signal_rec->GetWSIndex() == (int)pgid) return 0;
	    }
	}
      return -2;                                                    // duplicate pins added error
    }

  // signal is not a duplicate, remove the old signal for this index.
  if (signal_rec != NULL)
    {
      if (signal_rec->DecrementUsageCount() == 0)
	{
	  // remove the pin from the signal_pins Pgid
	  
	  if (signal_rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
	    {
	      SignalHeaderBusRec* bus_rec = (SignalHeaderBusRec*)signal_rec;
	      EV_Pgid pins		    = bus_rec->GetPgid(); 
	      signal_pins.DifferenceEquals(pins);
	    }
	  else
	    {
	      int ws_index = signal_rec->GetWSIndex();
	      signal_pins.DifferenceEquals(ws_index);
	      
	    }
	  
	  signal_rec->Destruct();            // free space used by the HeaderSignal record
	}
    }


  // we are adding a new signal at the end of the list
  if (rec_index == num_signals)
    num_signals++;

  if (pgid.IsPin())
    {
      signal_pins.GetData()->AddPin(pgid);   
      display_pins[rec_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderPinRec( pgid.GetName(), pgid, FALSE, 1);
    }
  else if (pgid.IsGroup())
    {
      int num_pins = 0;
      int* pin_list		 = pgid.GetPinList(num_pins);                        // get the list of pins in the bus
      EV_PinGroupData *signal_data = signal_pins.GetData();
      for (int pin_index = 0; pin_index < num_pins; pin_index++)
        {
	  EV_Pgid pin_id = pin_list[pin_index];
	  if (pin_id <= signal_pins)                    // check for duplicate pins
            return -1;                                                    // duplicate pins added error
	  signal_data->AddPin(pin_id);                                    // add pin to signal list
        } 
    
      display_pins[rec_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderBusRec(pgid.GetName(), 16, pgid, FALSE, 1); 

      // create a signal bus for the pgid.
    }


  return 0;
}


//-------------------------------------------------------------------------------------------------------
// Temporarily for the bus radix to 1. Used by patternDebug tool when modifying vector data
//-------------------------------------------------------------------------------------------------------
void  EVO_SignalHeader::
ForceBusRadixTo1() 
{
    for (int index = 0; index < num_signals; index++)  {
        BaseSignalHeaderRec *rec = GetSignalHeaderRec(index);
        if (rec != NULL) {
	    if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
		rec->ForceBusRadixTo1();
	}
    }
}

//-------------------------------------------------------------------------------------------------------
// Restore the bus radix to the original value. Used by patternDebug tool when modifying vector data
//-------------------------------------------------------------------------------------------------------
void  EVO_SignalHeader::
RestoreBusRadix()
{
    for (int index = 0; index < num_signals; index++)  {
        BaseSignalHeaderRec *rec = GetSignalHeaderRec(index);
        if (rec != NULL) {
	    if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
		rec->RestoreBusRadix();
	}
    }
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
SetDisplayRadixI(int rec_index, int radix)
    
{
  //    CHECK_SEM;
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    //    tr_assert (signal_rec != NULL);
    if (signal_rec == NULL || signal_rec->GetType() != EV_SIGNAL_HEADER_BUS_REC)
        return -1;

    signal_rec->SetDisplayRadix(radix);
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
SetDisplayRadix (int display_index, int radix)
    
{
  //    CHECK_SEM;
    int rec_index = GetRecIndex(display_index);
    if (rec_index == -1) return -1;

    return SetDisplayRadixI(rec_index, radix);
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
ExpandBusI (int rec_index)

{

    SignalHeaderBusRec *rec = (SignalHeaderBusRec*)display_pins[rec_index].dref();
    if (rec == NULL) return -1;

    EV_Pgid group_id	    = rec->GetPgid();
    if (group_id.IsPin() || !group_id.IsGroup())
        return -1;

    int num_pins = 0;
    int* pin_list = group_id.GetPinList(num_pins);
    for (int count = 0; count < num_pins-1; display_pins.Skootch(rec_index), count++) // create space
      num_signals++; // account for new signals added to the SignalHeader.
    int record_index = rec_index;
    for (int pin_index = 0; pin_index < num_pins; pin_index++)
        {
        EV_Pgid pin_id = pin_list[pin_index];
        int separator  = 0;
        if (pin_index == 0 && rec->ContainsSeparator())
            separator		   = 1;

        display_pins[record_index] = new(BASE_SYMBOL_SHMINFO) SignalHeaderPinRec(pin_id.GetName(),pin_id, separator, rec->GetDataRatio());
        record_index++;
        } 

    // destruct the old bus record.
    rec->Destruct();
    return 0;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader:: 
ExpandBus (int display_index)

{
  //    CHECK_SEM;

    int rec_index = GetRecIndex(display_index);
    if (rec_index == -1) return -1;
    if (display_pins[rec_index]->GetType() != EV_SIGNAL_HEADER_BUS_REC)
        return -1;

    return ExpandBusI(rec_index);
}

#endif // !defined(STAND_ALONE)

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
InsertSeparatorI(int rec_index)

{
  //    CHECK_SEM;

    int st			    = 0;  // status is ok
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    //    tr_assert (rec_index < num_signals && rec_index >=0);
    if (signal_rec != NULL)
        signal_rec->InsertSeparator();
    else
        st = -1;
    return st;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void EVO_SignalHeader::
EnableCache(PatternErrorObject* error_ptr, int decompile_cache)

{
  // if caching is already enabled return;
    if (cache_recs) return;

    cache_recs = new BaseSignalHeaderRec*[num_signals];
    for (int index = 0; index < num_signals; index++)
        cache_recs[index] = display_pins[index].dref();

    cache_error_ptr = error_ptr;
    cache_for_decompile = decompile_cache;

    // cache  InitHeaderSearch info
    cached_pins_to_parse = InitHeaderSearchI(cached_vec_size_sep_false, FALSE);
    cached_pins_to_parse = InitHeaderSearchI(cached_vec_size_sep_true, TRUE);

    // cache GetNextSignalInfo
    cached_rec_index = new int[cached_pins_to_parse];
    cached_ws_index = new int[cached_pins_to_parse];
    cached_num_spaces = new int[cached_pins_to_parse];
    cached_separator = new int[cached_pins_to_parse];
    cached_data_ratio = new int[cached_pins_to_parse];
    cached_signal_type = new ev_signal_header_type[cached_pins_to_parse];
    for (int count = 0; count <  cached_pins_to_parse; count++)
      {
	cached_rec_index[count] = GetNextPinI(cached_ws_index[count], cached_num_spaces[count], cached_separator[count],
					      cached_signal_type[count], cached_data_ratio[count]);
      }
}


void EVO_SignalHeader::
CleanCacheDataArrays()
{
	delete[] cached_rec_index;
	delete[] cached_num_spaces;
	delete[] cached_ws_index;
	delete[] cached_separator;
	delete[] cached_data_ratio;
	delete[] cached_signal_type;

	cached_rec_index = NULL;
	cached_ws_index = NULL;
	cached_num_spaces = NULL;
	cached_separator = NULL;
	cached_signal_type = NULL;
	cached_data_ratio = NULL;
}

void EVO_SignalHeader::
DisableCache()

{
    CleanCacheDataArrays();

    delete[] cache_recs;
    cache_recs	    = NULL;
    cache_error_ptr = NULL;
    cache_for_decompile = FALSE;
}


//-------------------------------------------------------------------------------------------------------
// Setup the Default Pin Spacing for DMSD patterns. Returns 0 if there were no errors
// and non zero if there are errors (either too many or not enough signals defined).
//-------------------------------------------------------------------------------------------------------
int EVO_SignalHeader::
SetPinSpacing (const char* vec_data)
{
  if (vec_data == NULL) return -1;
  int status = 0;
  int index = 0;
  int pin_index = 0;
  int done = FALSE;
  int vecSize = strlen(vec_data);
  while (isspace(vec_data[index])) index++;
  if (vec_data[index] == '\0') done = true;
  while (pin_index < num_signals && done == FALSE)
    {
      int display_size = GetDisplaySize(pin_index, FALSE);
      index += display_size;
      pin_index++;
      if (index < vecSize && isspace(vec_data[index]))
	{
	  // add a seperator to this pin location
	  if (pin_index < num_signals)
	    InsertSeparatorI(pin_index);
	  while (isspace(vec_data[index])) index++;
	  
	}
      if (index >= vecSize || vec_data[index] == '\0')
	done = TRUE;
    }

  if ((index < vecSize &&  vec_data[index] == '\0') && pin_index == num_signals)
    status = 0;
  else
    {
      status = -1;
      // either not enought signals in the vector or to many signals in the vector
    }

  return status;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderParseError EVO_SignalHeader::
InitializeParsing(const char* data, int& num_pins_to_parse)

{
  //    CHECK_SEM;
    signal_index = 0;
    vector_index = 0;
    cell_string_index = 0;
    vector_data	= (char*)data;
    int vector_len = (data != NULL) ? strlen(data) : 0;

    // if we are caching already, the arrays have been created and filled in
    // by the EnableCache method.
    if (cache_recs == NULL)
      {
	// create cache arrays for rec_index, ws_index, signal_type and separators.
	cached_pins_to_parse = InitHeaderSearchI(cached_vec_size_sep_true, TRUE);

	// cache GetNextSignalInfo
	cached_rec_index = new int[cached_pins_to_parse];
	cached_ws_index = new int[cached_pins_to_parse];
	cached_num_spaces = new int[cached_pins_to_parse];
	cached_separator = new int[cached_pins_to_parse];
	cached_data_ratio = new int[cached_pins_to_parse];
	cached_signal_type = new ev_signal_header_type[cached_pins_to_parse];
	for (int count = 0; count <  cached_pins_to_parse; count++)
	  {

	    cached_rec_index[count] = GetNextPinI(cached_ws_index[count], cached_num_spaces[count], cached_separator[count],
						  cached_signal_type[count], cached_data_ratio[count]);
	  }
      }


    num_pins_to_parse = pins_to_parse;

    PatternLV* pattern_lv = ParentPtr.dref();
    EVP_PinAliasMapSupportData* pinAliasMapSupData = NULL;

    if (pattern_lv)
        pinAliasMapSupData = pattern_lv->GetPinAliasMapSupportData();

    //======================================================================
    // check the vector data string for basic errors (number of signals)
    //======================================================================
    PatternErrorObject *error_ptr = GetErrorPtr();
    SignalHeaderParseError return_value = SH_NO_PARSE_ERROR;
    
    vector_index = 0;
    for (int index = 0; index < pins_to_parse; index++)
      {
	
	// get the first alias char for this signal
        if (vector_index >= vector_len) {
	    error_ptr->SetErrorDataNum(cached_rec_index[index]);                  // report the string index to the error obj
	    SetVectorParseError(EVP_Error_ParseNotEnoughData, vector_index);
	    return_value = SH_EXPECTED_CELL_NAME;
	    goto displayerror;
	}

	char vector_pin_data  = vector_data[vector_index];
	while (EVO_SignalHeaderWhiteSpace[vector_pin_data]) 
	  {
	    vector_index++;
	    vector_pin_data = vector_data[vector_index];
	  }
	
	// if end of string, need more alias charcters in the vector;
	if (vector_pin_data == 0)
	  {
	    error_ptr->SetErrorDataNum(cached_rec_index[index]);                  // report the string index to the error obj
	    SetVectorParseError(EVP_Error_ParseNotEnoughData, vector_index);
	    return_value = SH_EXPECTED_CELL_NAME;
	    goto displayerror;
	  }
	
	BaseSignalHeaderRec* signal_rec = NULL;
	SignalHeaderBusRec* bus_signal_rec = NULL;

	int rec_index = 0;
	switch (cached_signal_type[index]) 
	  {
	  case EV_SIGNAL_HEADER_BUS_REC:
	    {
	      // Get the SignalHeaderRec of the next pin to be parsed.
	      rec_index = cached_rec_index[index];
	      bus_signal_rec = static_cast<SignalHeaderBusRec*>(GetSignalHeaderRec(rec_index));
	      int data_ratio = cached_data_ratio[index];
	      if (data_ratio > 1) {
		  // check to make sure the radix is  == 1, AliasRadix if not error
		  int radix = bus_signal_rec->GetDisplayRadix();
		  if (radix != 1) {
		      SetVectorParseError(EVP_Error_ParseBusInvalidDataRatioRadix, vector_index);
		      return_value = SH_BUS_INVALID_DATA_RATIO_RADIX;
		      goto displayerror;
		  }

		  // currently we are only supporting a radix of Alias if data_ratio is > 1, the GetDisplaySize
		  // method returns the number of pins in the bus, we need to loop through each pin and make
		  // sure the number of DataRatio aliases are defined for each pin.
		  int hex_size =0;
		  int num_bus_pins = bus_signal_rec->GetDisplaySize(hex_size, FALSE);    // get size of cell, not including separator
		  for (int bus_pin_index = 0; bus_pin_index < num_bus_pins; bus_pin_index++) {
		      char vector_pin_data  = vector_data[vector_index];
		      // eat white space between the pins in the bus (pins with data ratios > 1 are usually seperated by white space
		      while (EVO_SignalHeaderWhiteSpace[vector_pin_data])  {
			  vector_index++;
			  vector_pin_data = vector_data[vector_index];
		      }

		      // now make sure the there are data_ratio number of aliases with no white space for this pin
		      for (int dr_index = 0; dr_index < data_ratio; dr_index++) {
			  char vdata = vector_data[vector_index];
			  if (EVO_SignalHeaderWhiteSpace[vdata])  {
			      SetVectorParseError(EVP_Error_ParseBusDataRatioCellSize, vector_index);
			      return_value = SH_EXPECTED_CELL_NAME;
			      goto displayerror;
			  }
			  
			  if (vdata == 0) {
			      SetVectorParseError(EVP_Error_ParseBusSigNumEOV, vector_index);
			      return_value =  SH_EXPECTED_CELL_NAME;
			      goto displayerror;
			  }
		      vector_index++;
		      }
		  }
		  

	      }
	      else {

		  if (pinAliasMapSupData)  {
		      const EV_Pgid pgid = bus_signal_rec->GetPgid();
		      int pin = pgid.GetPin(0);
		      const PerPinAliasMap& perPinAliasMap = pinAliasMapSupData->GetPerPinAliasMap();
		      int num_bits_per_pin = perPinAliasMap.GetNumDataBits(pin, vector_pin_data);
		      
		      if (num_bits_per_pin > 0)
			  bus_signal_rec->SetBitsPerPin(num_bits_per_pin);
		  }
	      
		  // check for the correct number of HexDigits
		  int hex_size =0;
		  int size = bus_signal_rec->GetDisplaySize(hex_size, FALSE);    // get size of cell, not including separator
		  
		  // check to make sure the correct number of hex digits are there
		  for (int count = 0; count < size; count++) {
		      char vdata = vector_data[vector_index];
		      if (EVO_SignalHeaderWhiteSpace[vdata])  {
			  SetVectorParseError(EVP_Error_ParseBusSigNum, vector_index);
			  return_value = SH_CELL_NAME_SIZE_ERROR;
			  goto displayerror;
		      }
		      
		      if (vdata == 0) {
			  SetVectorParseError(EVP_Error_ParseBusSigNumEOV, vector_index);
			  return_value =  SH_EXPECTED_CELL_NAME;
			  goto displayerror;
		      }
		      vector_index++;
		  }
	      }
	    }
	    break;


	  case EV_SIGNAL_HEADER_SCAN_REC:
	    {
	      // check scan chain size make sure no more signals than the largest scan
	      // chain in the signal header.
	      rec_index = cached_rec_index[index];
	      signal_rec = GetSignalHeaderRec(rec_index);
	      
	      SignalHeaderScanRec* scan_rec = (SignalHeaderScanRec*)signal_rec;
	      int chain_length = GetMaxScanChainLength();
	      
	      if (multi_data_element_num == 0)
		{
                    const char* fill_alias = scan_rec->GetFillAlias();

		  // check to see if the scan chain is greater than the scan chain size
		  // of the maximum scan chain
		  elements_in_scan_chain = GetScanChainLength(vector_index, max_chain_length);
		  if (elements_in_scan_chain == -1)
		    {
		      SetVectorParseError(EVP_Error_ParseScanSize, vector_index);
		      multi_data_element_num = 0;
		      return_value = SH_SCAN_CHAIN_TO_BIG;
		      goto displayerror;
		    }
                    if (elements_in_scan_chain < chain_length && fill_alias == NULL) {
                        PatternErrorObject *error_ptr = GetErrorPtr(); 
                        if (error_ptr)
                            error_ptr->SetErrorDataNum(rec_index);
                        
                        SetVectorParseError(EVP_Error_ParseScanChainToSmall, vector_index);
                        multi_data_element_num = 0;
                        return_value = SH_SCAN_CHAIN_TO_SMALL;
                        goto displayerror;
                    }
		  
		}
	      vector_index++;
	    }
	  break;

	  case EV_SIGNAL_HEADER_PIN_REC:
	    int data_ratio = cached_data_ratio[index];
	    // check to make sure there are data_ratio number of aliases if not error.
	    int dr_index = 0;
	    for (dr_index = 0; dr_index < data_ratio && vector_data[vector_index] != '\0'; dr_index++) {
		while (EVO_SignalHeaderWhiteSpace[vector_data[vector_index]]) 
		    vector_index++;
		vector_index++;
	    }
	    if (dr_index < data_ratio-1) {
		error_ptr->SetErrorDataNum(cached_rec_index[index]);                  // report the string index to the error obj
		SetVectorParseError(EVP_Error_ParseNotEnoughData, vector_index);
		return_value = SH_EXPECTED_CELL_NAME;
		goto displayerror;
	    }
	    break;
	  }
	  
      }
    
    vector_index = 0;
    signal_index = 0;

displayerror:

    if (return_value != SH_NO_PARSE_ERROR && cache_recs == NULL)
      CleanCacheDataArrays();

    return return_value;
}


void EVO_SignalHeader::
SetVectorParseError(PatternObjErrors error_type, int l_vector_index)
    
{
    PatternErrorObject *error_ptr = GetErrorPtr();
    if (error_ptr == NULL) return;

    int rec_index	       = 0;
    rec_index		       = error_ptr->GetErrorDataNum();
    BaseSignalHeaderRec* rec   = NULL;
    const char* signame	       = NULL;

    ERROR_PinInfoType sig_type = EVP_PinNameUnused;
    if (rec_index >= 0 && rec_index < num_signals)
      {
	rec   = GetSignalHeaderRec(rec_index);
	signame	       = rec->GetSignalName();                    // get the name of the signal it was parsing    

	if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
	  sig_type = EVP_PinGroupData;                            // set the signal type to Group
	else
	  sig_type = EVP_PinNameData;                             // set the signal type to Pin
      }

        // report to error handler name of signal that was being processed when the error occured.
    error_ptr->SetPinInfo(sig_type, signame);
    error_ptr->SetErrorData(vector_data);                        // report the vector string to the error obj
    error_ptr->SetErrorDataNum(l_vector_index);                  // report the string index to the error obj
    error_ptr->SetErrorType(error_type);                         // set the error type
}


//--------------------------------------------------------------------------------
// get the number of elements that are defined in the scan chain. 
// This method scans the input string to look for the ";" (end of chain)
// character. If there are too many elements defined, the return value
// will be -1, otherwise the return value is the chain length.
//--------------------------------------------------------------------------------
int EVO_SignalHeader::
GetScanChainLength(int& vindex, int maximum_chain_length)
{
  int chain_length = 0;
  
  while (vector_data[vindex] != ';' && vector_data[vindex] && chain_length < maximum_chain_length)
    {
      // scan the string until a valid character is found 
      while (EVO_SignalHeaderWhiteSpace[vector_data[vindex]]) 
	vindex++;

      if (vector_data[vindex] != ';')
	{
	  chain_length++;
	  vindex++;
	}
    }

  // scan the string until a valid character is found 
  while (EVO_SignalHeaderWhiteSpace[vector_data[vindex]]) 
    vindex++;
  
  if (vector_data[vindex] != ';')
    return -1;
  else
    return chain_length;

}



    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
SignalHeaderParseError EVO_SignalHeader::
GetCellName(char* cell_name, int , int& bus_start_index, int &rec_index, 
            int &ws_index, ev_signal_header_type& signal_type, int& more_elements, 
	    int chain_size_warning)

{
    bus_start_index = 0;
    int size = 1;
    more_elements = FALSE;
    signal_type = EV_SIGNAL_HEADER_PIN_REC;
    rec_index = 0;
    SignalHeaderParseError return_value = SH_NO_PARSE_ERROR;
    
    // Get the signal information for the next pin to be parsed;
    ws_index = cached_ws_index[signal_index];
    rec_index = cached_rec_index[signal_index];

    // Get the vector data for this signal
    char vector_pin_data  = vector_data[vector_index];
    while (EVO_SignalHeaderWhiteSpace[vector_pin_data]) {
	vector_index++;
	vector_pin_data = vector_data[vector_index];
    }
    cell_string_index = vector_index; // preserve this index for calling functions
    
    signal_type = cached_signal_type[signal_index];
    int data_ratio =  cached_data_ratio[signal_index];


    if (signal_type == EV_SIGNAL_HEADER_PIN_REC)   {

	cell_name[0] = vector_pin_data;
	
	// move the pointer to prepare for the next alias
	vector_index++;
    }
    else {

	// process Bus and Scan records.
	
	// Get the SignalHeaderRec of the next pin to be parsed.
	BaseSignalHeaderRec* signal_rec = NULL;
	signal_rec = GetSignalHeaderRec(rec_index);
	
	
	
	// if this signal is a bus, get the index in the cell where the bus data starts
	bus_start_index = 0;
	switch (signal_type) {
	case EV_SIGNAL_HEADER_BUS_REC:  {
	    
	    int hex_size =0;
	    size		= signal_rec->GetDisplaySize(hex_size, FALSE);    // get size of cell, not including separator
	    bus_start_index	= size - hex_size;

	    if (data_ratio == 1) {
	    
		// copy the data into the cell_name
		for (int count = 0; count < size; count++)   {
		    char data = vector_data[vector_index];
		    cell_name[count] = data;
		    vector_index++;
		}
	    }
	    else {
		// for buses with DataRatio > 1, the Radix will only be 1, in this case the data for the bus
		// is layed out by pin, with all the data ratio data for each pin for example a data ratio 8
                // bus with 2 pins would look like this : 0011 0110 (two pins of data ratio 4). The GetCellName
		// method returns the aliases for the current data ratio index, if the index is 1 in this example
		// 01 would be returned (data ratio 1 index for pin 0, data ratio 1 index for pin 1, this code
		// with grab the aliases from the string based on the current data ratio index.
		int bus_pin_index = vector_index;
		for (int count = 0; count < size; count++)   {
		    char data = vector_data[bus_pin_index];
		    cell_name[count] = data;
		    if (count < size -1) {
			// get index of cell for multi_data_element_num of the next pin in the bus
			bus_pin_index += (data_ratio - multi_data_element_num);
			// eat white space this will put us at the begining of the next pin.
			char vector_pin_data  = vector_data[bus_pin_index];
			// eat white space between the pins in the bus (pins with data ratios > 1 are usually seperated by white space
			while (EVO_SignalHeaderWhiteSpace[vector_pin_data])  {
			    bus_pin_index++;
			    vector_pin_data = vector_data[bus_pin_index];
			}
			// point to the correct data ratio index for this pin
			bus_pin_index += multi_data_element_num;
		    }
		}
		if (multi_data_element_num+1 == data_ratio) {
		    // we are done processsing all the data ratios move the vector_index pointer
		    // to the end of the data for this bus.
		    vector_index = bus_pin_index+1;
		}
		else {
		    // we are still processing the data ratios for this bus, move vector_index to 
		    // the next data_ratio element;
		    vector_index++;
		}
	    }
	}
	break;
	case EV_SIGNAL_HEADER_SCAN_REC: {
	    SignalHeaderScanRec* scan_rec = (SignalHeaderScanRec*)signal_rec;
	    int chain_length = GetMaxScanChainLength();
	    SignalHeaderScanFillMode fill_mode = scan_rec->GetFillMode();
	    const char* fill_alias = scan_rec->GetFillAlias();
	    
	    if (multi_data_element_num == 0)  {
		
		// check to see if the scan chain is greater than the scan chain size
		// defined in the signal header record.
		if ((chain_size_warning == TRUE) || (fill_mode == SCAN_PREFILL))  {
		    int vindex = vector_index;
		    elements_in_scan_chain = GetScanChainLength(vindex, chain_length);
		    if (elements_in_scan_chain == -1)  {
			// set a warning that the scan chain is larger than the chain size
			// defined in the signalheader record (continue processing the chain).
			SetVectorParseError(EVP_Warning_ParseScanSize, vindex);
			return_value = SH_SCAN_CHAIN_SIZE_WARNING;
		    }
		}
	    }
	    
	    // end of the scan chain, process the POSTFILL option if required
	    if (vector_pin_data == ';')  {
		// Process PREFILL and POSTFILL 
		if (multi_data_element_num < max_chain_length)   {
		    multi_data_element_num++;
		    cell_name[0] = fill_alias[0];
		    more_elements = TRUE;
		}
		else  {
		    more_elements = FALSE;
		    multi_data_element_num = 0;
		    signal_index++;        // start processing the next signal.
		    vector_index++;
		}
	    }
	    else  {
		
		// Process the PREFILL mode 
		if (fill_mode == SCAN_PREFILL && (multi_data_element_num < max_chain_length - elements_in_scan_chain))   {
		    // increment the scan element, leave the vector_index where it is so the
		    // first not PREFILL alias will be at this vector_index.
		    multi_data_element_num++;
		    cell_name[0] = fill_alias[0];
		    more_elements = TRUE;
		}
		else  {
		    multi_data_element_num++;
		    cell_name[0] = vector_pin_data;
		    more_elements = TRUE;
		    vector_index++;
		}
	    }
	}
	break;
	}
    }

    
    if (signal_type != EV_SIGNAL_HEADER_SCAN_REC) {
	if (data_ratio > 1 && multi_data_element_num < cached_data_ratio[signal_index]-1) {
	    // This is a pin with a DataRatio > 1 and we have not got all the data yet
	    // stay on the same signal header record and tell the parser there are more elements.
	    multi_data_element_num++;
	    more_elements = true;       
	}
	else {
	    // done with all the elements for this pin, move to the next signal header rec, and
	    // tell the parser there are no more elements for this signal.
	    signal_index++;
	    multi_data_element_num = 0;
	    more_elements = false;
	}
    }


    cell_name[size] = 0;
  return return_value;
}



    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
GetNextPinI(int &ws_index, int &num_spaces, int &separator, ev_signal_header_type& sigtype, int& data_ratio)

{
  //    tr_assert(occurance > 0);
  //    CHECK_SEM;
    PatternErrorObject *error_ptr = GetErrorPtr();

    int found	 = 0;
    num_spaces	 = 0;
    int hex_size = 0;
    int index = 0;
    for (index = signal_index; index < num_signals && !found; index++)
        {
        BaseSignalHeaderRec *rec = GetSignalHeaderRec(index);
	if (!rec->SignalHidden())
	  {
	    separator = rec->ContainsSeparator();
	    found    = 1;
	    ws_index = rec->GetWSIndex();
	    sigtype = rec->GetType();
	    data_ratio = rec->GetDataRatio();
	  }
        }

    if (!found) 
        {
        if (error_ptr != NULL)
            error_ptr->SetErrorType(EVP_Error_ParseErrorIntEndOfVector);
        return -1;
        }
    
    if (error_ptr != NULL)
        error_ptr->SetErrorDataNum(index -1);     // report the record number (pin/group) that is being parsed

    signal_index = index;
    return index-1;
}



    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
ParsingComplete(int st)

{
    int status = st;
    if (st == 0)
        {
        if (vector_index < strlen(vector_data))        // check for data beyond the end of the vector
            {
            for (int index = vector_index; vector_data[index] != 0; index++)
                {
                if (EVO_SignalHeaderWhiteSpace[vector_data[index]] == FALSE)
                    {
                    SetVectorParseError(EVP_Error_ParseExtraData, index);
                    status = -1;
                    break;
                    }
                }
            }
        }
    else
      multi_data_element_num = 0;

    // clean up data used for parsing this vector, if we are caching (ie doing a complete
    // pattern compile, cache_recs will be not NULL, and the cache data arrays will be
    // cleaned up when caching is disabled.
    if (cache_recs == NULL)
      CleanCacheDataArrays();

    vector_index = 0;
    cell_string_index = 0;
    signal_index = 0;
    vector_data	 = NULL;
    return status;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
InitHeaderSearch(int &vector_size, int include_separators)

{
    signal_index       = 0;
    if (cache_for_decompile)
      {
	vector_size = (include_separators) ? cached_vec_size_sep_true : cached_vec_size_sep_false;
	return cached_pins_to_parse;
      }
    else
      return InitHeaderSearchI(vector_size, include_separators);
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
InitHeaderSearchI(int &vector_size, int include_separators)

{
  //    CHECK_SEM;
    signal_index       = 0;
    vector_size	       = 0;
    int hex_size       = 0;
    pins_to_parse = 0;
    
    for (int index = 0; index < num_signals; index++)
        {
        BaseSignalHeaderRec *rec = GetSignalHeaderRec(index);
        if (rec != NULL)
            if (!rec->SignalHidden())
                {
 	        if (include_separators == FALSE && rec->GetType() == EV_SIGNAL_HEADER_SCAN_REC)
		  vector_size += GetMaxScanChainLength()+1;
		else
		  vector_size += rec->GetDisplaySize(hex_size, include_separators); // calculate number of character in vector
                pins_to_parse++;
                }
        }
    return pins_to_parse;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetNextSignal(int displayable) const            

{
  //    CHECK_SEM;
    int found = 0;
    int index = 0;
    for (index = signal_index; index < num_signals && !found; index++)
        {
        BaseSignalHeaderRec *rec = GetSignalHeaderRec(index);
        if (rec != NULL)
            if ((displayable && !rec->SignalHidden()) || (!displayable && rec->SignalHidden()))
                found = 1;
        }
    if (!found) return -1;

    EVO_SignalHeader* const non_const = (EVO_SignalHeader * const) this;
    non_const->signal_index	      = index;
    return index -1;
}


#if !defined (STAND_ALONE)
    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetHeaderRecNum (int index, int& ps_index_num) const

{
  //    CHECK_SEM;
  ps_index_num = 0;
  int loc	 = 0;
  for (int rec_index = 0; rec_index < num_signals; rec_index++)
    {
      BaseSignalHeaderRec *rec = GetSignalHeaderRec(rec_index);
      if (rec != NULL)
	if (!rec->SignalHidden())
	  {
	    int separator = rec->ContainsSeparator();
	    int size      = 0;
	    int hex_size  = 0;
	    if (separator)
	      {
		if (index == loc)
		  return -1;                // index is pointing to a separator
		loc++;
	      }
	    size = rec->GetDisplaySize(hex_size, FALSE);    // get the size of the cell, not including separator
	    if (index >= loc && index < loc+size)
	      {
		ps_index_num = index - loc;
		return rec_index;
	      }
	    loc	+= size;
	  }
    }
  return -1;
}
#endif // !defined (STAND_ALONE)


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
IsScanPinI(int rec_index) const

{
  BaseSignalHeaderRec *signal_rec = NULL;
  signal_rec = GetSignalHeaderRec(rec_index);

  if (signal_rec->GetType() == EV_SIGNAL_HEADER_SCAN_REC)
    return TRUE;
  else
    return FALSE;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
GetRecIndex(int display_index) const

{
    ReInitHeaderSearch();        // start the search for the Nth (display_index) signal
    int rec_index = 0;
    for (int count = 0; count <= display_index; count++)
        rec_index = GetNextSignal();
    return rec_index;
}


#if !defined (STAND_ALONE)

int EVO_SignalHeader::
GetMaxVectorSize()
{
    int max_vector_size = 0;
    if (max_chain_length  > 0) {
	//  this is a scan vector get the maximum vector size for all the scan pins.
	max_vector_size = num_signals*(max_chain_length +2);
    }
    else if (contains_bus) {
        const int max_bits_per_pin = 8; // May need to be adjusted
        max_vector_size = signal_pins.NumPins() * (max_bits_per_pin + 2); // Worst case for bus - num_pins * max_bits_per_pin + 1 separator + 1 alias char prefix.
    }
    else {
	max_vector_size = num_signals*max_data_ratio + num_signals /* To handle space between signals */;
    }
    return max_vector_size;
}

int EVO_SignalHeader::
ValidLocation (int string_index) const

{
    int ps_index_num = 0;
    int rec_num	= GetHeaderRecNum(string_index, ps_index_num);
    if (rec_num == -1)
        return FALSE;
    else
        return TRUE;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
IsScanPin(int wsindex) const

{
  BaseSignalHeaderRec *signal_rec = NULL;
  
  // Find the SignalHeaderRec with the specified wsindex
  int index	 = 0;
  int found = FALSE;
  while (index < num_signals && found == FALSE)
    {
      signal_rec = GetSignalHeaderRec(index);
      if (signal_rec->ws_index == wsindex)
	found = TRUE;
      index++;
    }

  if (found && signal_rec->GetType() == EV_SIGNAL_HEADER_SCAN_REC)
    return TRUE;
  else
    return FALSE;
}




    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
const char*    EVO_SignalHeader::
GetSignalNameI(int rec_index) const

{
  //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();

    if (signal_rec != NULL)
        return signal_rec->GetSignalName();
    else
        return NULL;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int EVO_SignalHeader::
GetDisplayIndex (int rec_index) const

{
    int display_index = 0;
    if (rec_index >= num_signals) return -1;
    if (display_pins[rec_index]->SignalHidden())
        return -1;
        

    for (int count = 0; count <= rec_index -1; count++)
        {
        BaseSignalHeaderRec* header_rec	= (BaseSignalHeaderRec*)GetSignalHeaderRec(count);
        if (!header_rec->SignalHidden())
            display_index++;
        }
    return display_index;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
const char*    EVO_SignalHeader::
GetSignalName(int display_index) const

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return NULL;

    return display_pins[rec_index]->GetSignalName();
}
    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
SetSignalName(int display_index, const char* new_name)

{
  //    CHECK_SEM;
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return -1;

    display_pins[rec_index]->SetSignalName(new_name);
    return 0;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetDisplaySizeI(int rec_index, int include_separator)

{
  //    tr_assert (rec_index < num_signals && rec_index >=0);
    int hex_size		    = 0;
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
        return signal_rec->GetDisplaySize(hex_size, include_separator);
    else
        return -1;
}


    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
ev_signal_header_type    EVO_SignalHeader::
GetSignalTypeI(int rec_index) const

{
    if (rec_index >=  num_signals) return EV_SIGNAL_HEADER_NOTHING;
    BaseSignalHeaderRec *signal_rec = GetSignalHeaderRec(rec_index);
    if (signal_rec != NULL)
        return signal_rec->GetType();
    else
        return EV_SIGNAL_HEADER_NOTHING;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
ev_signal_header_type    EVO_SignalHeader::
GetSignalType(int display_index) const

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return EV_SIGNAL_HEADER_NOTHING;

    return display_pins[rec_index]->GetType();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetDisplayRadixI(int rec_index) const

{
  //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
        {
        ev_signal_header_type type = signal_rec->GetType();
        if (type != EV_SIGNAL_HEADER_BUS_REC)
            return -1;
        return signal_rec->GetDisplayRadix();
        }
    else
        return -1;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetDisplayRadix(int display_index) const

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return -1;
    ev_signal_header_type type	= display_pins[rec_index]->GetType();
    if (type != EV_SIGNAL_HEADER_BUS_REC)
        return -1;

    return display_pins[rec_index]->GetDisplayRadix();
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
SignalHiddenI(int rec_index) const

{
  //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
        return signal_rec->SignalHidden();
    else
        return -1;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
SignalHidden(int display_index) const

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return -1;

    return display_pins[rec_index]->SignalHidden();
}
    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
ContainsSeparatorI(int rec_index) const

{
  //    tr_assert (rec_index < num_signals && rec_index >=0);
    BaseSignalHeaderRec *signal_rec = display_pins[rec_index].dref();
    if (signal_rec != NULL)
        return signal_rec->ContainsSeparator();
    else
        return -1;
}

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
ContainsSeparator(int display_index) const

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return -1;

    return display_pins[rec_index]->ContainsSeparator();
}

#endif // !defined(STAND_ALONE)

    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
int    EVO_SignalHeader::
GetDisplaySize(int display_index, int include_separator)

{
    int rec_index = GetRecIndex(display_index);
    if ( rec_index == -1) return -1;

    int hex_size = 0;
    return display_pins[rec_index]->GetDisplaySize(hex_size, include_separator);
}



    /****************************************************************************/
    /*                                                                          */
    /****************************************************************************/
void EVO_SignalHeader::
DebugDump__vtl (FILE *file, unsigned int indent, const char* selector) const

{
  //    CHECK_SEM;
    fprintf (file, "%sEVO_SignalHeader Debug dump, selector = %s \n", EV_NS(Indent(indent)), EV_NS(selector));
//    BaseSymbol::DebugDump__vtl(file, indent);
    fprintf (file, "%sObject Name = %s \n", EV_NS(Indent(indent)), EV_NS(GetName()));
    fprintf (file, "%ssignal_index = %d\n", EV_NS(Indent(indent)), signal_index);
    fprintf (file, "%snum_sigs_copied = %d\n", EV_NS(Indent(indent)), num_sigs_copied);
    fprintf (file, "%smax_chain_length = %d\n", EV_NS(Indent(indent)), max_chain_length);
    fprintf (file, "%screated = %d\n", EV_NS(Indent(indent)), created);
    fprintf (file, "%ssignal_pins = %d\n", EV_NS(Indent(indent)), (int)signal_pins);
    fprintf (file, "%sheader_id = %d\n", EV_NS(Indent(indent)), (int)header_id);
    fprintf (file, "%svector_data = %s\n", EV_NS(Indent(indent)), EV_NS(vector_data));
    fprintf (file, "%svector_index = %d\n", EV_NS(Indent(indent)), vector_index);
    fprintf (file, "%scell_string_index = %d\n", EV_NS(Indent(indent)), cell_string_index);
    fprintf (file, "%spins_to_parse = %d\n", EV_NS(Indent(indent)), pins_to_parse);
    fprintf (file, "%smulti_data_element_num = %d\n", EV_NS(Indent(indent)), multi_data_element_num);
    fprintf (file, "%selements_in_scan_chain = %d\n", EV_NS(Indent(indent)), elements_in_scan_chain);
    fprintf (file, "%ssave_to_eva = %d\n", EV_NS(Indent(indent)), save_to_eva);

    fprintf (file, "%snum_signals = %d\n", EV_NS(Indent(indent)), num_signals);
    for (int index = 0; index < num_signals; index++) {
        fprintf (file, "%sSignal for index = %d\n", EV_NS(Indent(indent)),index);
        if (display_pins[index].dref() != NULL)
            display_pins[index]->DebugDump(file, indent+1);
        fprintf (file, "\n");
    }
}

#if defined (STAND_ALONE)
//Save__vtl (FILE * out_file, int indent)

void EVO_SignalHeader::
Save__vtl (FILE *, int)
{
}
#endif

// ---------------------------------------------------------------------------
// SignalHeader is named using the <PatName>__sh or <PatName>_<SubSetPins>__sh, so as unique signal header could be created.
// The GetDisplayName__vtl virtual method returns the true SignalHeader names.
// "Default" for main PinList signal header.
// "SubSetPins" or "ScanName" for sub-set pins signal header.
// ---------------------------------------------------------------------------
const char *EVO_SignalHeader::
GetDisplayName__vtl() const
{
    // Remove the trailing "__sh" (if present)
    const char* shname = GetName();
#if !defined(STAND_ALONE)
    shname = GetNameSafe();
#endif
    std::string sh_str = shname;
    std::string trail_str = "__sh";
    if (sh_str.compare(sh_str.length() - trail_str.length(), std::string::npos, trail_str) == 0) {
        sh_str.erase(sh_str.length() - trail_str.length(), std::string::npos);
    }
    // Remove the beginning "<pat_name>_" (if present)
    PatternLV* pattern_lv = ParentPtr.dref();
    if (pattern_lv != NULL) {
	EVO_TIPattern* tipat = pattern_lv->GetParentObj();
	if (tipat != NULL) {
	    int segIndex = tipat->GetSegmentIndex(pattern_lv->GetSegmentId());
	    const char* domainName =  tipat->GetDomainName(segIndex);
	    std::string domainName_str = domainName;
	    if (sh_str.compare(0, domainName_str.length(), domainName_str) == 0) {
		sh_str.erase(0, domainName_str.length()+2); // Additional 2 for '__' (underscore)
	    }

	    std::string lv_name_str = pattern_lv->GetName();
	    if (sh_str.compare(0, std::string::npos, lv_name_str) == 0) {
		// Replace the default signal header "<pat_name>__sh" with "Default"
		sh_str = "Default";
	    }
	    else if (sh_str.compare(0, lv_name_str.length(), lv_name_str) == 0) {
		// Replace sub-set pins signal header "<pat_name>_<sub_set_name>__sh" with "<sub_set_name>".
		sh_str.erase(0, lv_name_str.length() + 1); // Additional 1 for '_' (underscore)
	    }
	}
    }
#if !defined(STAND_ALONE)
    return EV_Buffer::Submit(sh_str.c_str());
#else
    static char subsetName[256];
    strcpy(subsetName, sh_str.c_str());
    return subsetName;
#endif
}

// ---------------------------------------------------------------------------
