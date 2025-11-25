#if !defined( __CSCS_FORMAT_NUMBER_H__ )
#define __CSCS_FORMAT_NUMBER_H__

#include <iostream>

namespace CSC {

	class CSCFormatNumber {
	public:
	    CSCFormatNumber ( double value, const std::string& unit, int precision = 3 );

	    friend std::ostream& operator<<( std::ostream& os, const CSCFormatNumber& formater );

	    const std::string& formatedString ( ) const { return m_frmtdValue; }
    
	    static std::string& valToString( double value, std::string& strValue, 
					      int precision = 3 );

	    static void setFormatFlag ( bool doFormat ) { m_formatValue = doFormat; }

	private:
	    CSCFormatNumber ( );

	private:
	    std::string m_frmtdValue;

	private:
		static bool        m_formatValue;
	};


	inline std::ostream& operator<<( std::ostream& os, const CSCFormatNumber& formater ) {
	    std::string tmp ( formater.formatedString ( ) );
	    return os << tmp;
	}

} // namespace CSC

#endif // __CSCS_FORMAT_NUMBER_H__
