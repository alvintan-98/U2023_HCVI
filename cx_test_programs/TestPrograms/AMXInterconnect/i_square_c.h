////////////////////////////////////////////////////////////////////////////////////////////////
/*
	I^2C July 20,2003
	Supports 7 bit addressable devices 
	Single master multiple slaves
	High Level 
	Supports Routines for use with PCA9501    
	Supports DS1077 (Pending)

*/
////////////////////////////////////////////////////////////////////////////////////////////////

enum qack
{	
	NOACK=0,
	ACK =1
};

enum transType
{
	READ,
	WRITE
};

struct iiceeprom
{
	char company[32]; 
	char partnumber[32];
	char version[32];
	char revision[32];
	char serialNumber[32];
	char timeStamp[32];
	char checksum[32];
};

union shortUchar
{
	short shortUcharSHORT;
	char shortUcharCHAR[4];
};


const PCA9501_EEPROM_LOCATIONS = 256;	
const MAXEEPROMstructureLocations = 0x3D;

class iic 
{
	int m_instrumentSlotTouse;
	int m_sda_portAddress;
	int m_scl_portAddress;
	int m_sda_out_bit_word;
	int m_sda_in_bit_word;
	int m_scl_bit_word;
	
	double m_min_wait_Seconds;
	void spend_time(void);

	char m_eepromData[PCA9501_EEPROM_LOCATIONS];
	qack iic::PCA9501_EEPROMOut (int address, char data[]); 
	qack iic::PCA9501_EEPROMIn (int address, char data[]); 
	
	void sendByte (int data);
	void recByte (int *data);
	qack didSlaveAck(void);
	void AckTheSlave(void);
	qack start7bitaddress(int addr, transType trans);
	void stop(void);
	void start(void);

	void set_scl(int);
	void set_sda(int);
	unsigned short get_scl(void);
	unsigned short get_sda(void);

	public:
	void iic::set_medium(int instrumentSlot, int sdaPortAddress, int sclPortAddress, 
		 int sda_bit, int sda_in_bit, int scl_bit, double min_wait_Seconds);
	void iic::package_struct_to_eeprom(char data[]);
	bool iic::eeprom_to_struct_unpack_chxsumValid(char data[]);
	iiceeprom m_iicEEPROM;
	qack iic::PCA9501_PortOut (int address, int byte);
	qack iic::PCA9501_PortIn  (int address, int * byte);
	qack iic::PCA9501_Write_BoardInfo (int address);
	qack iic::PCA9501_Read_BoardInfo (int address, bool * CxSumValid);
	qack iic::SerialBitBangPCA9501port (int address, long data, int clockposition, int dataPosition, int CSPosition, int numOfbitstoBang);
	void iic::bo(int * data, int onezero, int position);
	qack iic::BitPortOut (int address, int onezero, int position);	
};

