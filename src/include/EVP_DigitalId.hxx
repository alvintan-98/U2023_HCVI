//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_DigitalId.hxx
// Created: June 32, 2010
// Description:
//
//   This class is a integer that is used to represent a digital sys system
//   type. The class uses a EVD_SymbolTable to provide a fast lookup
//   between the DigitalId name and the Id. The DigitalId is used
//   by the Pattern Compile and Load  and Translationsoftware.

#ifndef EVP_DIGITALID_HXX
#define EVP_DIGITALID_HXX



#define EVP_DigitalId_INVALID -1


class UTL_Pattern;

//=====================================================================
// EVP_DigitalId - This class is used to convert between a digital
// sub sytem name and an integer value which represents that name. From the 
// EVP_DigitalId  object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// pattern compile, translate and load for unison.
//=====================================================================
class EVP_DigitalId {
 public:

  //--------------------------------------------------------------
  // Default Constructor.
  //--------------------------------------------------------------
  EVP_DigitalId();
  
  //--------------------------------------------------------------
  // Constructor - returns EVP_DigitalId from the digital sub system
  // name. If the name exists, its id is returned otherwise the id
  // will not be valid.
  //--------------------------------------------------------------
  EVP_DigitalId(const char* digital_name);

  //--------------------------------------------------------------
  // Constructor - Creates a EVP_DigitalId from and integer which
  // represents that Id.
  //--------------------------------------------------------------
  EVP_DigitalId(int digital_id);

  //--------------------------------------------------------------
  // Copy Constructor.
  //--------------------------------------------------------------
  EVP_DigitalId (const EVP_DigitalId& other);

  //--------------------------------------------------------------
  // Destructor
  //--------------------------------------------------------------
  ~EVP_DigitalId();

  //--------------------------------------------------------------
  // Converts a EVP_DigitalId into an integer.
  //--------------------------------------------------------------
  operator int() const;

  //--------------------------------------------------------------
  // copy operator.
  //--------------------------------------------------------------
  EVP_DigitalId& operator=(const EVP_DigitalId& obj);

  //--------------------------------------------------------------
  // Returns TRUE if the EVP_DigitalId object contains a valid id.
  //--------------------------------------------------------------
  bool Valid() const;

  //--------------------------------------------------------------
  // Returns the name that corresponds to the EVP_DigitalId.
  //--------------------------------------------------------------
  const char* GetName() const;


  //--------------------------------------------------------------
  // Returns true if the digital type represented by this Id is 
  // installed (driver is installed for translation/etc.).
  //--------------------------------------------------------------
  bool IsInstalled();

  //--------------------------------------------------------------
  // Returns the EVP_DigitalId if it exists. If it does not an
  // invalid id is returned.
  //--------------------------------------------------------------
  static int GetId(const char* name);


   //--------------------------------------------------------------
  // Used by the system to create new digital ids. A new Id will
  // be created for the name that was passed in, if the name does
  // not already exist in the system. 
  //--------------------------------------------------------------
    EVP_DigitalId(const char* digital_name, bool create);
 private:

  friend class UTLPatternSupport;

  int id;

};

inline EVP_DigitalId::EVP_DigitalId(): id (EVP_DigitalId_INVALID) { }
inline EVP_DigitalId::EVP_DigitalId(int digital_id): id(digital_id) { }
inline EVP_DigitalId::EVP_DigitalId(const EVP_DigitalId& other): id(other.id) { }
inline EVP_DigitalId::~EVP_DigitalId() { }
inline EVP_DigitalId:: operator int() const { return id; }
inline EVP_DigitalId& EVP_DigitalId::operator=(const EVP_DigitalId& obj) { id = obj.id; return *this; }
inline bool EVP_DigitalId::Valid() const { return id != EVP_DigitalId_INVALID; }
  


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

#endif




