

#define EEPROM_DATA     0x01    /* bit 0 */
#define EEPROM_CLK      0x02    /* bit 1 */
#define EEPROM_CE       0x04    /* bit 2 */

#define SET_EEPROM_DATA EEPROM_DATA 
#define CLR_EEPROM_DATA ~EEPROM_DATA  

#define SET_EEPROM_CLK  EEPROM_CLK     
#define CLR_EEPROM_CLK  ~EEPROM_CLK 

#define SET_EEPROM_CE   EEPROM_CE
#define CLR_EEPROM_CE   ~EEPROM_CE
        
/* eeprom_cmd commands */

#define ENABLE_WRITE    1
#define DISABLE_WRITE   2
#define RECALL          3
#define STORE           4
#define SLEEP           5

/* eeprom instruction bit definitions */

#define EEPROM_WR_DIS   0x00    /* .....000 */
#define EEPROM_STORE    0x01    /* .....001 */
#define EEPROM_SLEEP    0x02    /* .....010 */
#define EEPROM_WRITE    0x03    /* .....011 */
#define EEPROM_WR_EN    0x04    /* .....100 */
#define EEPROM_RECALL   0x05    /* .....101 */
#define EEPROM_READ     0x06    /* .....11x */
#define EEPROM_ADDR     0x78    /* .AAAA... */
#define EEPROM_CMD      0x80    /* 1....... */  

#define EEPROM_SIZE     16     
