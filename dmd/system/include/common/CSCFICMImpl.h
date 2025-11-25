#ifndef _CSC_FICM_IMPL_
#define _CSC_FICM_IMPL_

#include <vector>
#include "CSCFICMTbl.h"

class CSCFICMImpl {
 public:
  ~CSCFICMImpl();
  static CSCFICMImpl *getInstance();

  // return keEven enum num
  int getEvent( csc::UINT08 &data, int data_size );
  std::string getEventName( csc::UINT08 &data, int data_size );

 private:

  CSCFICMImpl();
  CSCFICMImpl( CSCFICMImpl &src );

  void init();
  void clear();
  bool isTrans( csc::UINT08 &data, int data_size);
  std::vector<CSCFICMTbl *> m_vecFICMTbl;
  static CSCFICMImpl *m_pInstance;
};

#endif
