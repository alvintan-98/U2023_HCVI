
#ifndef _CSCCP_REST_DATA_H
#define _CSCCP_REST_DATA_H


class CSCCP_RestData {
 public:

  enum keDataType {
    keDataType_Cap,
    keDataType_Drv
  };
  
  CSCCP_RestData();
  CSCCP_RestData( CSCCP_RestData &src);
  virtual ~CSCCP_RestData();
  
  CSCCP_RestData& operator = ( CSCCP_RestData & rhs);


  void setDataType( CSCCP_RestData::keDataType dataType );

  
 protected:

  keDataType m_dataType;

};



#endif
