#ifndef FORCE_SRAM_H
#define FORCE_SRAM_H

typedef struct sram_entry {
	char	pad[3];	/* 3 bytes of unusable pad */
	char	data;	/* 1 byte of data */
} sram_t_byte;

typedef struct rtc_struct {
	sram_t_byte	seconds;
	sram_t_byte	minutes;
	sram_t_byte	hour;
	sram_t_byte	day;
	sram_t_byte	date;
	sram_t_byte	month;
	sram_t_byte	year;
} rtc_t;

typedef struct timer_cal_struct {
	sram_t_byte	clk1_tk_m[4];	/* converts ticks to seconds for clock 1 */
	sram_t_byte	clk2_tk_m[4];	/* converts ticks to seconds for clock 2 */
	sram_t_byte	loop_tk_d[4];	/* converts seconds # of loops */
	sram_t_byte	clk1_offset[4];	/* error correction for clock 1 */
	sram_t_byte	ct1_min_tick[4];	/* minimum tick for clock 1 */
} timer_cal;

					/* remember to change the SB_MAX_CONFIG in sram.h */
#define SB_MAX_CONFIG	1758		/* maximum configuration memory location */

typedef struct config_struct {		/* must add up to 1792 */
	sram_t_byte	board_type;	/* type of TPA board */
	sram_t_byte	prom_release;	/* the release number of the prom firmware */
	sram_t_byte	prom_level;	/* the level number of the prom firmware */
	sram_t_byte	tpa_number;	/* the slot number of the board - 1 */

	sram_t_byte	dual_port_size;	/* size of the dual port memory in Megabytes */

	sram_t_byte	VME_base[2];	/* upper 16 bits of the VME base address */

	sram_t_byte	host_ether[6];	/* ether address of the host TC */ /* 14 */

	sram_t_byte	config[SB_MAX_CONFIG];	/* configuration stuff 1792 - other stuff */
	timer_cal	timer;		/* timer calibration values */
	sram_t_byte	checksum;	/* checksum for the above block if not correct zero all*/
} config_t;

typedef struct sram_struct {
	config_t	config;
	sram_t_byte	hex_sw;
	sram_t_byte	hex_dpy;
	sram_t_byte	csr[4];
	sram_t_byte	pi_t[18];
	sram_t_byte	duscc[3];
	sram_t_byte	duscc0[23];
	sram_t_byte	duscc1[23];
	sram_t_byte	mc68155[9];
	rtc_t		rtc_static;
	sram_t_byte	scsi[11];
	sram_t_byte	prompt[16];
	sram_t_byte	tty_port[4];
	sram_t_byte	down_port[4];
	sram_t_byte	display_port[4];
	sram_t_byte	printer_port[4];
	sram_t_byte	control_port[4];
	sram_t_byte	status_port[4];
	sram_t_byte	stderr_port[4];
	sram_t_byte	reserved[96];
	sram_t_byte	autostart[4];
	sram_t_byte	board_num;
	sram_t_byte	sram_table_cksum;
	sram_t_byte	sram_user_cksum;
	sram_t_byte	bit_bucket;
	sram_t_byte	rtc_reserved;
	rtc_t	rtc;
} sram_t;

#define USER_SRAM_START	config.board_type /* starting address of user sram area */
#define USER_SRAM_END 	hex_sw		/* ending address of user sram area */
#define TPA_SRAM_START	config.board_type /* starting address of TPA sram area */
#define TPA_SRAM_END 	config.checksum	/* ending address of TPA sram area */
#define TBL_SRAM_START 	hex_sw		/* starting address of setup value table */
#define TBL_SRAM_END	sram_table_cksum	/* ending address of setup value table */
#define SRAM_SIZE	0x2000		/* size of the sram area total, see documentation */
#define USER_SRAM_SIZE	0x1C00		/* size of the user sram area, see documentation */

extern int check_sram();

#ifdef __STDC__
extern char user_byte_read(sram_t_byte *addr);
#else
extern char user_byte_read();
#endif

#ifdef __STDC__
extern int user_byte_write(sram_t_byte *addr,char data);
#else
extern int user_byte_write();
#endif

#ifdef __STDC__
extern char tbl_config_read(sram_t_byte *addr);
#else
extern char tbl_config_read();
#endif

#ifdef __STDC__
extern int tbl_config_write(sram_t_byte *addr,char data);
#else
extern int tbl_config_write();
#endif

#ifdef __STDC__
extern int user_long_read(sram_t_byte *addr, unsigned int *data);
#else
extern int user_long_read();
#endif

#ifdef __STDC__
extern int user_long_write(sram_t_byte *addr, unsigned int *data);
#else
extern int user_long_write();
#endif

#endif
