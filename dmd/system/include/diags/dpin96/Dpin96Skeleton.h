#pragma once
#if !defined( __DPIN96_SKELETON_H__ )
#define __DPIN96_SKELETON_H__ 

#include <string>
#include "CBoardInfo.h"
#include "dcTaskBase.h"
#include "CDiagBaseClass.h"
#include "DiagDisplayUtil.h"

#include "DiagCommonValues.h"
#include "CDPIN96Nvm.h"

#include "DPIN96Type.h"
#include "DPIN96CardImp.h"
#include "CSCDiagSigGroup.h"

#define U08 csc::UINT08
#define U32 csc::UINT32 
#define U64 csc::UINT64
#define RtU csc_rt::UINT

#define CHAN_PER_LINE 8
#define PE_LEVEL_RANGE	8.0

			     //default trace length for AC CAL LoadBoard directly on D-10 */
#define AC_CAL_LB_PROP_DELAY	(1760e-12/2) //based on email from Jim A. 6/1/07 the round trip prop
			     // delay for the AC cal load board is 1760ps
#define IF_TRACE_LENGTH	((int)( AC_CAL_LB_PROP_DELAY / 180.0e-15 )) //from Johnson, this computes
							     // to about 4.89" for Diamond AC CAL Load Board
							     //this will assume
							     //diff. value for diff.
							     //config's, returns length in milli inch
#define MAX_CH_QTY N_BOARD_CHNL
#define COMPULSE_ACTIVE_TIME 200e-9
#define ESET_PRECON 255
#define MAX_SANE_DESKEW 70e-9
#define MIN_SANE_DESKEW 10e-9
#define MAX_SANE_EDGE_DESKEW -0.6e-9
#define MIN_SANE_EDGE_DESKEW -18.0e-9
#define SRCH_RULE 128
#define PAT_LOOPS (2 * SRCH_RULE)
#define MIN_REFLECTED_PULSE 1.2e-9
#define REFLECTED_PULSE_JITTER 500e-12
#define V_SWING 2.0 /* vih-vil */





typedef enum { D_ONLY, E_ONLY, BOTH_D_E, NEITHER_D_E } DataPorts ;
typedef enum { REGULAR_FMTS, OW_FMTS, DBLDDATA_FMTS, DBL_D_E_FMTS, DBL_E_D_FMTS, TRPL_E_FMTS, 
	HLX_DU_FMTS, DUZ_TX_FMTS, PZ_LX  } FormatTypes ;
/*
regualr formats are either driven by a single data bit or are completely static (DL,DH)
OW_FMTS is for Open Window format special handling
DBL_D_E_FMTS is the group of diags that deal with data formats driven by 2 data bits and
strobed by a fomrat driven by the 3rd data bit...
*/

namespace CSC {
	    namespace Diag {

		typedef void (*rt_search_callback)(U32*);
		typedef unsigned char       BYTE;
		typedef struct pe_levels {
			double range ;
			double vih ;
			double vil ;
			double voh ;
			double vol ;
		};
		typedef struct test_case {
			std::string drive_format ;
			std::string expect_format ;
			U32* dram_data_set ;
			U32* dram_data_clear ;
			bool set_is_fail ;
			DataPorts ports ;
			bool invert ;
			FormatTypes fmtType ;
		};

		//timing stuff
		typedef enum {COM_PULSE_STEP = 2, COM_PULSE_PULSE, COM_PULSE_WINDOW, 
				ODD_EVEN_STEP, ODD_EVEN_QUIET} CdCpPattern ;
		typedef struct {
			U32 val; 
			bool valid ;
		} CalTlsbTime;
		typedef struct { CalTlsbTime dl, dh; } CalTimeVary;
		typedef struct {
			CalTimeVary unmux, muxOut, muxBorrow;
			CalTlsbTime el, eh, ow, dz, dvhh;
		} CalTimeChannel;

		class Dpin96Skeleton // : public  CSCDiagBaseClass
	    {
	    public:
		Dpin96Skeleton(unsigned int slot);
		~Dpin96Skeleton ( );
		void initForAlltestRuns(csc::UINT32 signalId);
		void initForAtestRun (csc::UINT32 signalId, int testcase );
		void test ( );

	    protected:
		CSCDPIN96Type*  m_dpin96Type;
		CSCDiagSigGroup* m_cscSigGroup;

		bool adjustCalValues ;
		int adjustEL, adjustEH, adjustDH, adjustDL ;
		std::string ptestTag;
		bool en_datalogIntoFile ;
		bool spreadSheetFormat ; //spread out pptest96 to multiple ptest's
		FILE* datalogFileP ;
		bool precondition;
		U32 CdTgAllCh[2] ;
		U32 m_count ;
		U32 m_expectLFSR ;
		unsigned int m_failCount ;
		DiagDisplayUtil* m_displayUtil;
		std::stringstream m_strStrm;
		int m_histCycCnt[S_PG_HST_RAM_ALL];
		std::stringstream sout;
		std::string serialNum ;
		int m_BoardOffset ;
		int m_skip_loadAllPins ;
		CSCDPIN96CardImp  *pDPIN96;
		CSCKalosRT        *pRT;
		int iSlot;
		csc::SignalID m_SignalID ;
		double term_tweak, prop_delay ;
		int traceLength ;
		
		void adjustCal();
		double lstdev(U32 n, double* v);
		double lmax(U32 num, double* nums);
		double lavr(U32 num, double* nums);
		double lmin(U32 num, double* nums);
		char* dateTimeStr();
		int readCalDataFromDisk();
		int writeCalDataToDisk();
		void Diag_cleanup();
		void checkDatalogFile(char* fnamePrefix);
		void getlastfail(U32* vplist, BYTE* pResult);
		RtAddress edge2addr (RtTgEdge edge);
		void save_deskew(RtTgFmt fmt);
		void fill_vec (double fill, double *x);
		void scale_vec (double factor, double *x);
		double compound_pulse_expect_time();
		void compound_pulse_restore_cmp_edge (RtTgEdge cmp_edge, double lead_skew);
		RtTgEdge compound_pulse_leading_edge (RtTgEdge drv_edge, RtTgEdge cmp_edge);
		void compound_pulse_tweak_cmp_edge (RtTgEdge drv_edge, RtTgEdge cmp_edge, double *width);
		void save_deskew (RtTgFmt fmt, RtTgEdge edge, U32 *vallist);
		void writeCalRam();
		void  unused_edges (RtTgEdge edgea, RtTgEdge edgeb, RtTgEdge *edgec, RtTgEdge *edged);
		void  cd_tset_pick (U32* vp, U32 es, double per, RtTgEdge edgea, RtTgEdge edgeb, 
				    double ta, double tb, double tc, double td);
		void cd_fset_pick(U32* vp, U32 es, RtTgEdge edgea, RtTgEdge edgeb,
				  RtTgFmt fa, RtTgFmt fb, RtTgFmt fc, RtTgFmt fd);
		void chans_out();
		int ntest(U32 act, U32 lolim, U32 hilim);
		void my_printf(const char* fmt, ...);
		void set_period(U32 addr, double period);

		void setup_tset(csc::UINT32 signalId, 
				unsigned int offset,
				unsigned int t0TimeInPecoSecond,
				unsigned int t1TimeInPecoSecond,
				unsigned int t2TimeInPecoSecond,
				unsigned int t3TimeInPecoSecond );

		void setup_tset(U32* vp, U32 tsetAddr, double period, double t1, double t2, double t3, double t4);
		void setup_tset(U32* vp, U32 tsetAddr, double t1, double t2, double t3, double t4);

		void setup_fset(csc::UINT32 signalId, 
				unsigned int offset,
				unsigned int fset0,
				unsigned int fset1,
				unsigned int fset2,
				unsigned int fset3);

		void setup_fset(U32* vp, U32 fsetAddr, RtTgFmt f1, RtTgFmt f2, RtTgFmt f3, RtTgFmt f4);
		int check_bi_fifo_busy(unsigned int timeout);
		void setup_pe(csc::UINT32 signalId, pe_levels& levels);
		void cd_init_fp(U32 start_stor, U32 stor_vect, bool stv_mode, bool sof_mode);
		void setup_history_ram();
		bool cd_inv_btest(U32* vp, RtAddress addr, U32 mask, U32 offset, U32 exp);
		void init_calram();
		void stop_pg();
		void pg_action();
		void prime_from_dram(U32 pageData, U32 addr, U32 count );
		void setup_deep_capture(U32 pageData, U32 addr, U32 count);
		void flushVLCtoDram(unsigned int pageData);
		void writeDramWord(unsigned int pageData, unsigned int wordOffset, unsigned int data);
		void setVectorAddress(unsigned int pageData, unsigned int startAddr);
		bool check_VLD_busy(unsigned int page, unsigned int csr_timeout=100);
		void mc_init(U32 pageData);
		void convertPer(double per, RtU& period );
		void setup_period_ram();
		int setup_uram(U32 pageData, int uramaddr, int lvmaddr, U32 cycCount);
		void initDpin96Board();
		int Dpin96_init(unsigned int slot, unsigned int slice);
		int pbtest96(U32 addr, U32 *vplist, U32 *actlist, U32 exp);
		int pptest96(UINT *vplist, REAL *vallist, double hilim, double lolim, char* unit);
		int flat_pptest96(U32 *vplist, double *vallist, double hilim, double lolim, char* unit);
		void cleanup ( );
		teTaskResult pgAndDatalog();
		void  compound_pulse_get_prop_delay();
		double compound_pulse_drive_time();
		void load_time(U32 ch, U32 es, U32 edge, double time);
		bool compound_pulse_pattern(CdCpPattern pat, RtTgFmt drv_fmt, RtTgEdge drv_edge, RtTgFmt cmp_fmt, RtTgEdge cmp_edge, double offset);
		double compound_pulse_period ();

	    private:
		void createSgnalGroup ( bool initInstrument = true );
		CSCDPIN96CardImp* dpinCardImpForSigId ( unsigned int signalId );

		void getCalRamImage(U32 ch, RtTgEdge t, U32 fmt_idx, U32 data_bit);
		int getFmtIndex( RtTgFmt fmt_out);
		int runTask();
		void registerTask();
		void dramSetups(int testcase);
		void setup_fset_pz_lx(U08& drv_fmt, U08& exp_fmt, U08& drv_prime_fmt, U08& drv_pz_fmt);
		void setup_fset(csc::UINT32 signalId, U08& drv_fmt, U08& exp_fmt);
		void setup_fset_trpl_e(U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt, U08& drv_lo_fmt);
		void setup_fset_dbl_e_d(U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt);
		void setup_fset_ow(U08& drv_fmt, U08& exp_fmt);
		void setup_tset_pz_lx();
		void setup_tset(csc::UINT32 signalId);
		void setup_tset_dbl_e_d();
		void setDLEL(U08& drv_lo, U08& exp_hi);
		void setup_tset_ow();
		bool loadFormats_pz_lx(int testcase, U08& drv_fmt, U08& exp_fmt, U08& drv_prime_fmt, U08& drv_pz_fmt);
		bool loadFormats_duz(int testcase, U08& drv_fmt, U08& exp_fmt);
		bool loadFormats_hlx(int testcase, U08& drv_fmt, U08& exp_fmt);
		bool loadFormats_trpl_e(int testcase, U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt, U08& drv_lo_fmt);
		bool loadFormats_dbl_e_d(int testcase, U08& drv_fmt, U08& exp_fmt, U08& exp_fmt);
		bool loadFormats_dbl_d_e(int testcase, U08& drv_fmt, U08& exp_fmt);
		bool loadFormats(int testcase, U08& drv_fmt, U08& exp_fmt);
		void setDramPattern_pz_lx(U32 Page_MemCtrl_All, int testcase);
		void setDramPattern_duz(U32 pageData,int testcase);
		void setDramPattern_hlx(U32 pageData,int testcase);
		void setDramPattern_trpl_e(U32 pageData,int testcase);
		void setDramPattern_dbl_d_e(U32 pageData,int testcase);
		void setDramPattern_dbl_e_d(U32 pageData,int testcase);
		void setDramPattern(U32 pageData, int testcase); 
		std::vector<test_case> m_stTestcase ;
	    };
	
	    } // namespace Diag
} // namespace CSC

#endif //__DPIN96_SKELETON_H__ 
