#include <vector>
#include <iostream>


template <typename ValueType = double >
class VectorMap 
{
public:
  typedef std::pair<std::string,double> ValuePair;

  VectorMap ( ) {;}

  VectorMap ( const std::string&, ValueType value);

  ValueType& operator[ ]( const std::string& name );
  const std::string& key( size_t i) const { return m_valuePair[ i ].first; }
  const ValueType& value( size_t i) const { return m_valuePair[ i ].second; }

  size_t size ( ) const { return static_cast<int>( m_valuePair.size ( ) ); }

private:

    std::vector<ValuePair> m_valuePair;
};


template <typename ValueType>
VectorMap<ValueType>::VectorMap ( const std::string& nameIndex, ValueType theValue)
{
	m_valuePair.push_back ( std::pair <std::string, ValueType>( nameIndex, theValue ) );

}


template <typename ValueType>
ValueType& VectorMap<ValueType>::operator[] ( const std::string& nameIndex)
{
	m_valuePair.push_back ( ValuePair ( nameIndex, 0.0 ) );
	size_t index = m_valuePair.size ( ) - 1;
	return m_valuePair[ index ].second;
}


typedef VectorMap<double> SeqCommand ;

/*
main ( int argc, char** argv)
{
	std::cout << "OK " << std::endl;
	
	SeqCommand ma;

	ma["yes"] = 6;
	ma["no"] = 10.5;
	ma["gg"] = 20.7;
	ma["dd"];
	ma["dd"] = 5;

	double a = ma.value(0);

	std::cout << a << " " << ma.value( 0 )
		<< " " << ma.key(1) << " " << ma.value(1)
		<< " " << ma.key(2) << " " << ma.value(3)
		<< " " << ma.key(3) << " " << ma.value(2)
		<< std::endl;

		for ( size_t i = 0 ; i < ma.size ( ); ++i ) {
			std::cout << ma.key( i ) << " " << ma.value( i ) << std::endl;
		}

}
*/
