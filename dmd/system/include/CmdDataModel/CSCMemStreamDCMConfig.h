#ifndef _CSC_MEM_STREAM_DCMCONFIG_H_

#include <vector>
#include "CSCMemStream.h"

class CSCMemStreamDCMConfig : public CSCMemStream
{
public:
	
	CSCMemStreamDCMConfig()	{
		cleanUp();
	}
	CSCMemStreamDCMConfig(const CSCMemStreamDCMConfig& source) {
		if (&source != this) {
			copyData(source);
		}
	}
	~CSCMemStreamDCMConfig(){
		cleanUp();
	}
	CSCMemStreamDCMConfig& operator=(const CSCMemStreamDCMConfig& source) {
		if (&source != this) {
			copyData(source);
			}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDCMConfig;
	}

public:

	std::string getConfigName() {return m_configName;}
	void setConfigName(std::string name) {m_configName = name;}

	bool getDeserialize(){return m_deserialize;}
	void setDeserialize(bool deserialize) {m_deserialize = deserialize;}

	bool getHideRowColBits() {return m_hideRowColBits;}
	void setHideRowColBits(bool hideRowColBits){m_hideRowColBits = hideRowColBits;}

	bool isMsbToLsb() {return m_msbToLsb;}
	void setMsbToLsb(bool msbToLsb) {m_msbToLsb = msbToLsb;}

	int getRowsCount() {return m_rowsCount;}
	void setRowsCount(int rowsCount) {m_rowsCount = rowsCount;}
	
	int getColumnsCount() {return m_columnsCount;}
	void setColumnsCount(int columnsCount) {m_columnsCount = columnsCount;}

	std::vector<std::string> getRowColBits() {return m_rowColBits;}
	void setRowColBits(std::vector<std::string> rowColBits) {m_rowColBits = rowColBits;}
	void addRowColBits(std::string rowColBits) {m_rowColBits.push_back(rowColBits);}
	void removeAllRowColBits() {m_rowColBits.clear();}

	void cleanUp();

	// original user device config
	std::vector<std::string> getRows() {return m_rows;}
	void setRows(std::vector<std::string> rows) {m_rows = rows;}
	void addRow(std::string row) {m_rows.push_back(row);}
	void removeAllRows() {m_rows.clear();}

	std::vector<std::string> getColumns() {return m_columns;}
	void setColumns(std::vector<std::string> columns) {m_columns = columns;}
	void addColumn(std::string column) {m_columns.push_back(column);}
	void removeAllColumns() {m_columns.clear();}

	int isFastRow() {return m_fastRow;}
	void setFastRow(int fastRow) {m_fastRow = fastRow;}

	std::vector<std::string> getDataSegments() {return m_dataSegments;}
	void setDataSegments(std::vector<std::string> dataSegments) {m_dataSegments = dataSegments;}
	void addDataSegment(std::string dataSegment) {m_dataSegments.push_back(dataSegment);}
	void removeAllDataSegments() {m_dataSegments.clear();}

	int getCaptureWidth() {return m_captureWidth;}
	void setCaptureWidth(int captureWidth) {m_captureWidth = captureWidth;}

	int getRowWidth() {return m_rowWidth;}
	void setRowWidth(int rowWidth) {m_rowWidth = rowWidth;}

	int getColumnWidth() {return m_columnWidth;}
	void setColumnWidth(int columnWidth) {m_columnWidth = columnWidth;}

	int getInternalDataWidth() {return m_internalDataWidth;}
	void setInternalDataWidth(int internalDataWidth) {m_internalDataWidth = internalDataWidth;}

protected:
	
	void copyData(const CSCMemStreamDCMConfig& source);
	virtual void serialize();
	virtual void unserialize();

private:

	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamDCMConfig& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamDCMConfig& object);

	std::string					m_configName;

	bool						m_deserialize;		// true - enable deserialize; false - disable deserialize
	bool						m_hideRowColBits;   // true - hide row bol bits; false - show row col bits as 0
	bool						m_msbToLsb;			// true - msb to lsb; false - lsb to msb
	int							m_rowsCount;		// row number
	int							m_columnsCount;		// column number
	std::vector<std::string>	m_rowColBits;		// data segment bits [0]lsb to [n]msb, 

	// original user device config
	std::vector<std::string>	m_rows;
	std::vector<std::string>	m_columns;
	bool						m_fastRow;			// true - FastRow;	 false - FastColumn;
	std::vector<std::string>	m_dataSegments;
	int							m_captureWidth;		

	int							m_rowWidth;
	int							m_columnWidth;
	int							m_internalDataWidth;

};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMConfig& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMConfig& object);

#define  _CSC_MEM_STREAM_DCMCONFIG_H_
#endif //_CSC_MEM_STREAM_DCMCONFIG_H_



