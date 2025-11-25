#include <string>
#include "hssdev.h"
#include "edtinc.h"
#include "cosmlib/thread_support/Mutex.h"
#include "eeio.h"

using namespace LTXC;

namespace {
    //------------------------------------------------------------------------------
    enum { DMA_BUFSIZE = 1024 * 1024,
           NUM_READ_BUFFS  = 4,
           NUM_WRITE_BUFFS = 4,
           BIG_BOX_NUM = 256,
           HUGE_BOX_NUM = 512,

           HUGE_ADDR_MASK = 0xfffffc, //16Meg 32bit aligned address.
           BIG_ADDR_MASK  = 0x0ffffe, // 1Meg 16bit aligned address.
           PCI_ADDR_MASK  = 0x0ffffc, // 1Meg 16bit aligned address.
           SB2_ADDR_MASK32  = 0x03FFFFFC,
           SB2_ADDR_MASK16  = 0x03FFFFFE,
           PCI_ADDR_OFFS  = 0x0f00000,
           BIG_ADDR_OFFS  = 0x1000000,  // 256 << 16
           HUGE_ADDR_OFFS = 0x2000000,  // 512 << 16

           BCMD_PCI_ADDR  = 0xf50000,
           BCSR_PCI_ADDR  = 0xf90000,
           BCMD_XON_XOFF_THRESHOLDS = BCMD_PCI_ADDR + 0x10,

           SSBI_RTFIFO_BKOFF = 0x10f8028,

           LASTLCLENUM };

    //------------------------------------------------------------------------------
    // wait routine to replace edt_msleep
    void mSleep(unsigned int msecs) {	
        struct timespec rqtp,rmtp;
	
        rqtp.tv_sec=0;
        rqtp.tv_nsec=msecs*1000*1000;
        while(nanosleep(&rqtp,&rmtp));
    }

    const char *extractBase(const char *name) {
        const char *lptr(name);
        char c;
        for(const char *cptr(name); (c = *cptr++) != 0; )
            if (c == ':') lptr = cptr;
        return lptr; // Pointer to base name= Pre::Base
    }

    class Null_BigBox : public hssbigbox {
        const char *_name;
        const char *name() const { return _name; }
        void poke ( const unsigned int, const unsigned short) {}
        void peek ( const unsigned int, unsigned short &data ) { data = 0; }
        void burst_read(const unsigned int, const unsigned int count, unsigned short * data ) {
            for(int i(0); i<count; ++i)
                *data++ = 0;
        }
        ~Null_BigBox() {}
    public: 
        Null_BigBox(): _name("NullHss::BigBox") {}
    private: // Disallow copies of any kind
        Null_BigBox(const Null_BigBox&);
        Null_BigBox &operator=(const Null_BigBox&);
    };

    class Null_HugeBox : public hsshugebox {
        const char *_name;
        const char *name() const { return _name; }
        void poke ( const unsigned int, const unsigned int)  {}
        void peek ( const unsigned int, unsigned int  &data ) { data = 0; }
        ~Null_HugeBox() {}
    public: 
        Null_HugeBox(): _name("NullHss::HugeBox") {}
    private: // Disallow copies of any kind
        Null_HugeBox(const Null_HugeBox&);
        Null_HugeBox &operator=(const Null_HugeBox&);
    };

    // 32bit access, used for HugeBus and Pci32 access.
    class edt32bAccess : public hsshugebox, public Core::RegisterBus {
        const char      *_fullName;
        volatile caddr_t _baseAddr;
        unsigned int     _addrMask;
        Core::HwAccess  _tmpReg; // Needed for traceCheck call, not actually used.

        //-------------------------------------------------------
        // hsshugebox virtual methods:
        const char                *name() const { return _fullName; }
        LTXC::Core::RegisterBus *rawBus() { return this; }
        // Assure old-style access gets traced.
        void poke (unsigned int addr, unsigned int data)   { 
            tracedSelf().traceCheck(_tmpReg);
            tracedSelf().write(addr,data); 
        }
        void peek (unsigned int addr, unsigned int &data ) { 
            tracedSelf().traceCheck(_tmpReg);
            data= tracedSelf().read(addr); 
        }

        //-------------------------------------------------------
        // Core::RegisterBus virtual methods:
        std::string getName(bool fullName) const { return fullName?name():extractBase(name()); }
        void setResource(const Core::Resource&, Core::Register &reg) { reg.setRsrcCode(0); }
        void write(unsigned int hwaddr, unsigned int data) {
            *((volatile unsigned int *)((hwaddr&_addrMask) + _baseAddr)) = data ;            
        }
        unsigned int read(unsigned int hwaddr) {
            return *((volatile unsigned int *)((hwaddr&_addrMask)+ _baseAddr));
        }
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            read(0); // Dummy read to interlock the data stream.
            return new Core::BasicDelayTag(usDly);
        }

    public:
        edt32bAccess(const char *n, caddr_t a, unsigned int m):
            _fullName(n), _baseAddr(a), _addrMask(m) { }
        ~edt32bAccess() {}

    private: // Disallow copies of any kind.
        edt32bAccess(const edt32bAccess&);
        edt32bAccess &operator=(const edt32bAccess&);
    };
            
    // 16bit access, used for BigBus access.
    class edt16bAccess : public hssbigbox, public Core::RegisterBus {
        edtDevHelper    &_edt;
        const char      *_fullName;
        volatile caddr_t _baseAddr;
        unsigned int     _addrMask;
        int _iringIdx;
        Core::HwAccess  _tmpReg; // Needed for traceCheck call, not actually used.

        //-------------------------------------------------------
        // hssbigbox virtual methods:
        const char                *name() const { return _fullName; }
        LTXC::Core::RegisterBus *rawBus() { return this; }
        // Assure old-style access gets traced.
        void poke (unsigned int addr, unsigned short data)   { 
            tracedSelf().traceCheck(_tmpReg);
            tracedSelf().write(addr,data); 
        }
        void peek (unsigned int addr, unsigned short &data ) {
            tracedSelf().traceCheck(_tmpReg);
            data= tracedSelf().read(addr); 
        }

        //-------------------------------------------------------
        // Core::RegisterBus virtual methods:
        std::string getName(bool fullName) const { return fullName?name():extractBase(name()); }
        void setResource(const Core::Resource&, Core::Register &reg) { reg.setRsrcCode(0); }
        void write(unsigned int hwaddr, unsigned int data) {
            *((volatile unsigned short *)((hwaddr&_addrMask) + _baseAddr)) = (unsigned short) data;
        }
        unsigned int read(unsigned int hwaddr) {
            return *((volatile unsigned short *)((hwaddr&_addrMask) + _baseAddr));
        }
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            read(0); // Dummy read to interlock the data stream.
            return new Core::BasicDelayTag(usDly);
        }
        void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);

    public:
        edt16bAccess(edtDevHelper&, const char*, caddr_t, unsigned int);
        ~edt16bAccess() {}

    private: // Disallow copies of any kind.
        edt16bAccess(const edt16bAccess&);
        edt16bAccess &operator=(const edt16bAccess&);
    };

    // 8bit access, used for Pci8 access.
    class edt8bAccess : public Core::RegisterBus {
        edtDevHelper &_edt;
        //-------------------------------------------------------
        // Core::RegisterBus virtual methods:
        std::string getName(bool fullName) const { return fullName?"HssIf::Edt8":"Edt8"; }
        void setResource(const Core::Resource&, Core::Register &reg) { reg.setRsrcCode(0); }
        void write(unsigned int hwaddr, unsigned int data);
        unsigned int read(unsigned int hwaddr);
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            read(0); // Dummy read to interlock the data stream.
            return new Core::BasicDelayTag(usDly);
        }

    public:
        edt8bAccess(edtDevHelper &p): _edt(p) {}
        ~edt8bAccess() {}

    private: // Disallow copies of any kind.
        edt8bAccess(const edt8bAccess&);
        edt8bAccess &operator=(const edt8bAccess&);
    };
}

namespace LTXC {
    class edtDevHelper {

        int  bitload_prog_xilinx(char * bitpath, char *header, int size);
        int  bitload_loadit(char *bitpath, int , int );
        void load_user_fpga ();
        void enable_pci_board();
        void setupDma();

    public:
        Cosmos::Mutex Mu; // Mutex to lock config and dma access to driver
        EdtDev *idev;
        EdtDev *odev;
        volatile caddr_t g_mapaddr;

        int iringBufIdx;
        int oringBufIdx;

        Core::RegisterBus *_pci32; // Pci access with 32bit data
        Core::RegisterBus *_pci16;
        Core::RegisterBus *_pci8;  // Pci access with 8bit data

        edtDevHelper();
        ~edtDevHelper();

        bool openDevice();

        bool check_for_command_fifo_overflow();

    private: // Disallow copies of any kind
        edtDevHelper(const edtDevHelper&);
        edtDevHelper &operator=(const edtDevHelper&);
    };
}

hssbigbox &hssdevice::nullBigBox() {
    static Null_BigBox *self(new Null_BigBox); // Compiler assures 1 time thread-safe instantiation.
    return *self;
}

hsshugebox &hssdevice::nullHugeBox() {
    static Null_HugeBox *self(new Null_HugeBox); // Compiler assures 1 time thread-safe instantiation.
    return *self;
}

hssdevice &hssdevice::get() {
    static hssdevice *self(new hssdevice); // Compiler assures 1 time thread-safe instantiation.
    return *self;
}

//#define DEBUG(stmt) stmt ;
#define OLD_DEBUG(stmt) ;

//------------------------------------------------------------------------------
// Pci8 access using defined edtDevHelper:

void edt8bAccess::write(unsigned int hwaddr, unsigned int data)
{
    edt_intfc_write(_edt.idev, (hwaddr&0xff), data);
}

unsigned int edt8bAccess::read(unsigned int hwaddr)
{
    unsigned char data(0);
    data = edt_intfc_read(_edt.idev, (hwaddr&0xff));
    return data;
}

//------------------------------------------------------------------------------
// edt16bAccess dma handling:
edt16bAccess::edt16bAccess(edtDevHelper &p, const char *n, caddr_t a, unsigned int m):
    _edt(p), _fullName(n), _baseAddr(a), _addrMask(m), _iringIdx(p.iringBufIdx) 
{
}

void edt16bAccess::dmaRead(unsigned int addr, Cosmos::ArrayOfInt &arr)
{
    Cosmos::Mutex::Lock lock(_edt.Mu); // Lock access to dma.  Only 1 can run at a time.

    // Unpack data access from registerBus int interface.
    unsigned short *data = (unsigned short*)arr.getBuffer();
    unsigned int  count = arr.size() *2;

	// check for command fifo overflow problem
	if ((_iringIdx >= 0) && _edt.check_for_command_fifo_overflow()) 
        _iringIdx = -3;

    if (_iringIdx < 0) { // No dma simply do cpu transfer.
        for(int i(0); i<count; ++i)
            data[i] = read(addr); // Use raw interface, we are already under the tracer.
        return;
    }

    unsigned int numBytes = count*sizeof(unsigned short);
	/* Start DMA in the HSS FPGA */
	_edt._pci32->write( 0x10 + PCI_ADDR_OFFS, 0x0c000000 + (BIG_BOX_NUM << 16)+(addr&_addrMask)); 
	_edt._pci32->write( 0x10 + PCI_ADDR_OFFS, numBytes); 
	
	/* Start DMA in the PCI FPGA */
	unsigned int bufsize = ( numBytes + 3 ) & 0xfffffffc;
	if (-1==edt_set_buffer_size(_edt.idev, _iringIdx, bufsize, EDT_READ)) {
        _iringIdx = -2; // signal DMA failure.
        return;
	}
	_iringIdx = (_iringIdx+1)%NUM_READ_BUFFS; // Inc for next exec WHY since locked.
 
	if (-1==edt_start_buffers(_edt.idev, 1) ) {
        _iringIdx = -2; // signal DMA failure.
        return;
	}
    /* Wait for the DMA to complete */
	unsigned char *buf_p = edt_wait_for_buffers(_edt.idev, 1);
	memcpy(data,buf_p,numBytes);
}

//-------------------------------------------------------------------------------------
// edt device driver helper::

edtDevHelper::edtDevHelper():
    idev(0), odev(0), g_mapaddr(0), iringBufIdx(-1), oringBufIdx(-1), _pci32(0), _pci16(0), _pci8(0) 
{
}

edtDevHelper::~edtDevHelper()
{
	if(idev) {
        if (iringBufIdx >= 0)
            edt_disable_ring_buffers(idev);

		edt_close(idev);
    }

    if (odev) {
        if (oringBufIdx >= 0)
            edt_disable_ring_buffers(odev);
        edt_close(odev);
    }
}

bool edtDevHelper::openDevice() 
{
    if ( access( "/dev/edt0", F_OK ) != 0 ) //	if this is not X series
		return false; //	device does not exist

    // channel for peeks, pokes, block reads
    idev = edt_open_channel(const_cast<char *>(EDT_INTERFACE), 0, 1);
    if(!idev) {
        edt_perror(const_cast<char *>("edt_open_channel"));
        return false; // could not open
    }
        
    // channel for block writes
    odev = edt_open_channel(const_cast<char *>(EDT_INTERFACE), 0, 2);
    if(!odev) {
        edt_perror(const_cast<char *>("edt_open_channel"));
        return false; // could not open
    }

	edt_set_kernel_buffers(idev,EDT_MMAP_KBUFS);
	edt_set_kernel_buffers(odev,EDT_MMAP_KBUFS);	

	// set timeout
	unsigned short timeout = 1000;
    OLD_DEBUG(printf("setting timeout to %d ms\n",timeout) ;)
		(void)edt_set_rtimeout(idev, timeout) ;

	// map hss space into memory
	// according to EDT folks this needs to happen only once per process
    g_mapaddr = (volatile caddr_t)edt_mapmem(idev, 0x10000, edt_get_mappable_size(idev));
    if (g_mapaddr == 0) {
        printf("edt_mapmem failed\n");
        return false;
    }
    OLD_DEBUG(printf("mapped %lX\n",edt_get_mappable_size(idev));) 
    // pt - this one is to ensure that the handles aren't passed through to child processes
	fcntl(idev->fd, F_SETFD,FD_CLOEXEC);
	fcntl(odev->fd, F_SETFD,FD_CLOEXEC);		

    _pci32 = &(new edt32bAccess("HssIf::Edt32", g_mapaddr, SB2_ADDR_MASK32))->registerToBusManager();//want whole space for 32 and 16b access
    _pci16 = &(new edt16bAccess(*this, "HssIf::Edt16", g_mapaddr, SB2_ADDR_MASK16))->registerToBusManager();
    _pci8  = &(new edt8bAccess (*this))->registerToBusManager();

    { // Initializes the registerBus name for tracing when the legacy hssbus peek/poke methods are used.
      LTXC::Core::HwAccess tmpReg;  // If tracing is not enabled, this becomes a no-op.
      LTXC::Core::RegisterBus::RegException tmpExp;
      tmpReg.setRegisterBus(*_pci32);
      _pci32->mapToHw(0, tmpExp, tmpReg, false);
      tmpReg.setRegisterBus(*_pci16);
      _pci16->mapToHw(0, tmpExp, tmpReg, false);
    }

    /* Moved to after edt_mapmem to prevent crash at workstation reboot */
    load_user_fpga ();

	// pt - temporary hack to reset DMA process ID inside the driver.
	// Currently the driver sometimes doesn't clear DMA process ID after the process finishes execution
    setupDma();

	// kick off hss pci board
    enable_pci_board();

    return true;
}

void edtDevHelper::setupDma()
{
    int i = 0;                                                                               
    edt_ioctl(idev, EDTS_CLEAR_DMAID, &i);                                                                                
    i= 0;
    edt_ioctl(odev, EDTS_CLEAR_DMAID, &i);                                                                                

    iringBufIdx = -1; // Disable read dma.
    int retval = edt_configure_ring_buffers(idev, DMA_BUFSIZE, NUM_READ_BUFFS, EDT_READ, NULL) ;
    if (retval == -1) 
        edt_perror(const_cast<char *>("configure input ring buffers failed."));
    else {
	    edt_flush_fifo(idev) ;
	    mSleep(200);
        iringBufIdx = 0;
    }

    oringBufIdx = -1; // Disable write dma.
    retval = edt_configure_ring_buffers(odev, DMA_BUFSIZE, NUM_WRITE_BUFFS, EDT_WRITE, NULL) ;
    if (retval == -1) 
        edt_perror(const_cast<char *>("configure input ring buffers failed."));
    else {
	    edt_flush_fifo(odev) ;
	    mSleep(200);
        oringBufIdx = 0;
    }
}

/* shorthand debug level */
#define DEBUG1 EDTLIB_MSG_INFO_1
#define DEBUG2 EDTLIB_MSG_INFO_2
extern "C" int EDTAPI edt_get_x_header(FILE * xfile, char *header, int *size);

/*
 * program the xilinx part
 */
int edtDevHelper::bitload_prog_xilinx(char * bitpath, char *header, int size)
{
    int  got;
    FILE *xfd;

    if ((xfd = fopen(bitpath, "rb")) == NULL) {
        edt_msg_perror(DEBUG2, bitpath);
        edt_msg(DEBUG2, const_cast<char *>("could not open file <%s>\n"), bitpath);
        return -1;
    }

    if ((got=edt_get_x_file_header(bitpath, header, &size)) < 0) {
        fclose(xfd);
        return -1;
    }

    u_char *Prombuf;
    size -= got;
    fseek(xfd, got, SEEK_SET);
    if ((Prombuf = (u_char *) malloc(size)) == NULL) {
        fclose(xfd);
        edt_msg(EDT_MSG_FATAL, const_cast<char *>("Error allocating memory for bitfile!\n"));
        return -1;
    }
    if ((got = fread(Prombuf, 1, size, xfd)) < size) {
        fclose(xfd);
        edt_msg(EDT_MSG_FATAL, const_cast<char *>("Error -- xilinx file truncated!\n"));
        return -1;
    }
    fclose(xfd);
    // Linux
    // Version 4.1.5.4-1 api updated to include do_sleep argument
    int stat = edt_program_xilinx(idev, Prombuf, size, 0);  
    free(Prombuf);

    return stat;
}

/*
 * edt_bitload_loadit
 * 
 * return 0 on success, -1 on failure
 */
int edtDevHelper::bitload_loadit(char *bitpath, int , int )
{
    FILE   *xfd;		/* file for xilinx test load */
    int     ret = -1;
    char    header[256];

	edt_msg(DEBUG2, const_cast<char *>("trying <%s>...\n"), bitpath);

    if (bitload_prog_xilinx(bitpath, header, sizeof(header)) == 0) {
        edt_msg(DEBUG1, const_cast<char *>("file <%s>\n"), bitpath);
        edt_msg(DEBUG1, const_cast<char *>("id: \"%s\" loaded\n"), header);
        edt_set_bitpath(idev, bitpath) ;
        ret = 0;
    }
    else {
        edt_msg(DEBUG2, const_cast<char *>("file <%s>\n"), bitpath);
        edt_msg(DEBUG2, const_cast<char *>("id: \"%s\" -- file/device mismatch\n"), header);
        edt_set_bitpath(idev, const_cast<char *>("")) ;
    }
    return ret;
}

void edtDevHelper::load_user_fpga ()
{
    unsigned char data = _pci8->read(0);
    if (data != 0x08) { // Not loaded.

		char pathbuffer[500];
        /* As of R14 release EDTpcd version 3.3.5.9, ssltx_v1.bit is installed as /opt/EDTpcd/ssltx.bit   (1 board set) 
           The ssltx_v0.bit and ssltx_v1.bit  files are from the EDTpcd prior, that way this OS will run on older EDTpcd that
           do not have the ssltx.bit file installed in /opt/EDTpcd, it will pick it up from /ltx/lib */

        strcpy(pathbuffer, "/opt/EDTpcd/ssltx.bit");
		if (bitload_loadit(pathbuffer, 0, 0)) {

			OLD_DEBUG(printf("ssltx.bit load failed\n") ;)
			int board_type = edt_device_id(idev);
			if(( PSS16_ID == board_type )||( PSS4_ID == board_type ))
				strcpy(pathbuffer, "/ltx/lib/ssltx_v0.bit");
			else if( PCDHSS_ID == board_type )
				strcpy(pathbuffer, "/ltx/lib/ssltx_v1.bit");
			else {
				OLD_DEBUG(printf("hss invalid board type, bitload failed\n") ;)
				return;
			}
			if (bitload_loadit(pathbuffer, 0, 0)) {
				OLD_DEBUG(printf("ssltx.bit load failed\n") ;)
				return;
			}
		}			
        enable_pci_board();
    }
    return;
}

void edtDevHelper::enable_pci_board ()
{
    _pci8->write(0,8);			// enable the bitfile
	_pci8->write(0x3c,0x0f);	// enable TLK1501 with PC peek/poke swap
	_pci8->write(0x0f, 0x00);	// set up PC DMA swap

	/* Moved back to 256 us because of SPR 100071 */ 
    _pci32->write(4 + PCI_ADDR_OFFS,0x000000FF); // set timeout to 4096us.

    _pci32->write(BCMD_XON_XOFF_THRESHOLDS, 0x007F0001);   // Upper 16 XOFF, Lower 16 XON.
    _pci16->write(SSBI_RTFIFO_BKOFF, 0x003F);              // Real time fifo backoff threshold.
}

bool edtDevHelper::check_for_command_fifo_overflow()
{ 
	int count=0;
	while(count++<1000) {
		// read current status
    	unsigned int status = _pci32->read(0 + PCI_ADDR_OFFS);
		// extract count of entries in fifo
		status =  (status & 0x01f00000) >> 20;
		// check if room available
		if (15>status) return false;
		// otherwise wait a while
		mSleep( 1 /*msecs*/);
	}
	// bad times..never could get room in fifo
    return true;   
}

//------------------------------------------------------------------------------
// HssDevice::
bool hssdevice::hwIsAvailable() const 
{
    return _edtInfo != 0;
}

hsshugebox &hssdevice::getHugeBox()
{
    if (!_hugeRegBus) return nullHugeBox();
    return *_hugeRegBus;
}

hssbigbox &hssdevice::getBigBox() 
{
    if (!_bigRegBus) return nullBigBox();
    return *_bigRegBus;
}

Core::RegisterBus *hssdevice::getEdtBus(const std::string &name)
{
    if (!_edtInfo)
        return 0;
    if (name == "Edt8")
        return _edtInfo->_pci8;

    if (name == "Edt16")
        return _edtInfo->_pci16;

    if (name == "Edt32")
        return _edtInfo->_pci32;

    return 0;
}

const char* hssdevice::name() const
{
    return "HssBox::Interface";
}

bool hssdevice::configDmaBuffer()
{
    if (!_edtInfo) 
        return false;

    Cosmos::Mutex::Lock lock(_edtInfo->Mu); // Lock access to dma.  Only 1 can run at a time.
	if (_edtInfo->oringBufIdx < 0) 
        return false;

    // Unpack data access from registerBus int interface.
    unsigned short data[2];
    data[0] = 1;
    data[1] = 2;
    unsigned int count = 1; // only send one short.

	// check for command fifo overflow problem
    if (_edtInfo->check_for_command_fifo_overflow()) {
        _edtInfo->oringBufIdx = -3;
        return false;
    }

    // Fixme. offset/mask
    unsigned int numBytes = count*sizeof(unsigned short);
	/* Start DMA in the HSS FPGA */
	_edtInfo->_pci32->write( 0x10 + PCI_ADDR_OFFS, 0x18000000 + (BIG_BOX_NUM << 16) + 0x4);
	_edtInfo->_pci32->write( 0x10 + PCI_ADDR_OFFS, numBytes);	
	
        /* Start DMA in the PCI FPGA */
	unsigned int bufsize = ( numBytes + 3 ) & 0xfffffffc;
	if (-1==edt_set_buffer_size(_edtInfo->odev, _edtInfo->oringBufIdx, bufsize, EDT_WRITE)) {
        _edtInfo->oringBufIdx = -3;
        return false;
	}
    _edtInfo->oringBufIdx = (_edtInfo->oringBufIdx+1)%NUM_WRITE_BUFFS; // Inc for next exec
 
 	/* copy data to buffer */
	unsigned char *buf_p = edt_next_writebuf(_edtInfo->odev);
	memcpy(buf_p,data,numBytes);

	edt_start_buffers(_edtInfo->odev, 1) ;

	/* Wait for the DMA to complete */
	edt_wait_for_buffers(_edtInfo->odev, 1);
	unsigned int count_word, i=11000;
	do{
        count_word = _edtInfo->_pci32->read(BCSR_PCI_ADDR); //peek_bcsr(0);
	}
	while ((0!=(count_word&0xffff))&&(i--));

    return true; // Dma properly configured.
}

bool hssdevice::enableHugeBox() 
{
    if (_edtInfo)  //enable huge box in ssba
        _edtInfo->_pci32->write(BCMD_PCI_ADDR | 0x30,0x60); // poke_bcmd(0x30,0x60); 
    return true;
}

namespace {
    bool EE_ReadBlock (eeio &eeprom, const unsigned short addr, unsigned char *bytes) {
        bool retval=true; // assume ok
        eeprom.ReadBlock(addr*32,bytes);
        eeprom.ReadBlock(addr*32+16,bytes+16);
        unsigned int i,j;
        for(i=0,j=0;i<29;i++) j+=bytes[i];
        if(bytes[30]!=(j&0xff00)>>8) retval=false;
        if(bytes[31]!=(j&0xff)) retval=false;
        bytes[30]=0;
        return retval;
    }

    Core::InstrumentId readMyId(edtDevHelper *edt) {
        if (edt)  {
            Core::InstrumentId myId;
            Core::InstrumentId::Updater upId(myId);
            upId.setPartName("ID");

            Core::HwAccess reg;
            reg.setRegisterBus(*edt->_pci32);
            eeio eeprom(reg, 0x50000 + PCI_ADDR_OFFS);
            bool eeStat = true;
            unsigned char eePromData[32];
            if (eeStat && EE_ReadBlock (eeprom, 0, eePromData))  // SetCompany
                upId.setParent((char*)eePromData);
            else eeStat = false;

            if (eeStat && EE_ReadBlock (eeprom, 1, eePromData)) // SetPartNumber
                upId.setPartNum((char*)eePromData);
            else eeStat = false;

            if (eeStat && EE_ReadBlock (eeprom, 2, eePromData)) // SetBoardVersion
                upId.setVarId((char*)eePromData);
            else eeStat = false;
    
            if (eeStat && EE_ReadBlock (eeprom, 3, eePromData)) // SetBoardRevision
                upId.setRevId((char*)eePromData);
            else eeStat = false;

            if (eeStat && EE_ReadBlock (eeprom, 4, eePromData)) // SetSerialNumber
                upId.setSerialNum((char*)eePromData);
            else eeStat = false;

            if (eeStat) {
                upId.initNames();
                return myId;
            }
        }
        return Core::InstrumentId(); // return empty id if err or no HW.
    }
}

const Core::InstrumentId &hssdevice::getInterfaceId() const
{
    static Core::InstrumentId myId(readMyId(_edtInfo)); // Compiler assures 1time thread-safe execution.
    return myId;
}

hssdevice::hssdevice():
    _edtInfo(0), _bigRegBus(0), _hugeRegBus(0)
{
    edtDevHelper *edt(new edtDevHelper);

    if (!edt->openDevice()) {
        delete edt;
        return;
    }
    _edtInfo = edt;

    edt32bAccess *b32(new edt32bAccess(     "HssIf::RawHuge", edt->g_mapaddr+HUGE_ADDR_OFFS, HUGE_ADDR_MASK));
    edt16bAccess *b16(new edt16bAccess(*edt, "HssIf::RawBig", edt->g_mapaddr+BIG_ADDR_OFFS,  BIG_ADDR_MASK));
    _hugeRegBus = b32;
    _bigRegBus  = b16;
    b32->registerToBusManager();
    b16->registerToBusManager();

    { // Initializes the registerBus name for tracing when the legacy hssbus peek/poke methods are used.
      LTXC::Core::HwAccess tmpReg;  // If tracing is not enabled, this becomes a no-op.
      LTXC::Core::RegisterBus::RegException tmpExp;
      tmpReg.setRegisterBus(*b32);
      b32->tracedSelf().mapToHw(0, tmpExp, tmpReg, false);
      tmpReg.setRegisterBus(*b16);
      b16->tracedSelf().mapToHw(0, tmpExp, tmpReg, false);
    }
}

hssdevice::~hssdevice()
{
    delete _hugeRegBus;
    delete _bigRegBus;
    delete _edtInfo; // Destroy help last.
}
