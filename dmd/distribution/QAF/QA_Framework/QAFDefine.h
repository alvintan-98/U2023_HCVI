#ifndef _QAF_DEDINE_
#define _QAF_DEDINE_

// --
enum QAFErrorStatus {
  QAF_OK             = 0,
  QAF_PASS           = 0, 
  QAF_PARAM_ERR      = (1 << 0),  //    1 0x   1
  QAF_FILE_NOT_FOUND = (1 << 1),  //    2 0x   2
  QAF_MAKE_ERR       = (1 << 2),  //    4 0x   4
  QAF_CRITERIA_ERR   = (1 << 3),  //    8 0x   8

  /* Options below need to be written to file because the exit status is not handled correctly */
  QAF_DSC_ERR        = (1 << 4),  //   16 0x  10
  QAF_APG_ERR        = (1 << 5),  //   32 0x  20
  QAF_DMD_EXE_ERR    = (1 << 6),  //   64 0x  40
  QAF_CMP_FILE_ERR   = (1 << 7),  //  128 0x  80
  QAF_XPCT_PASS_ERR  = (1 << 8),  //  256 0x 100
  QAF_XPCT_FAIL_ERR  = (1 << 9),  //  512 0x 200
  QAF_LINK_ERR       = (1 << 10), // 1024 0x 400
  QAF_BENCHMARK_ERR  = (1 << 11), // 2048 0x 800
  QAF_SCRIPT_ERR     = (1 << 12), // 4096 0x1000
  QAF_UNIT_TEST_ERR  = (1 << 13), // 8192 0x2000
};

typedef enum QaTestResultType {
    QA_RESULT_NONE = 0,
    QA_EXPECT_PASS = 1,
    QA_EXPECT_FAIL = 2,
    QA_DONT_CARE = 4,
    QA_CMP_FILE = 8,
    QA_CMP_STDF = 16,
    QA_CMP_LAST = 0xFFFF
} QaTestResultType;


#endif   //_QAF_DEDINE_

