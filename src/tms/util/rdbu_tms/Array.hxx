#ifndef ARRAY_HXX
#define ARRAY_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Template class for dynamicly sized arrays.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************


#include <stddef.h>

template<class T> class Array {
protected:
    T *arr;
	static T null_elem;
    int real_len, arr_len;

    void copy(const T&);
    void copy(const Array<T>&);
	void append(const T&);
	void append(const Array<T>&);
    void clean(void);
	T* array(void) const;
	int calculate_real_len(int);
public:
    Array();
    Array(int);
    Array(const T&);
    Array(const Array<T>&);
    ~Array();

    Array<T>& allocate(int);
    Array<T>& resize(int);
	Array<T>& clear(void);
	int member(const T&) const;
	int length(void) const;

    Array<T>& operator =(const Array<T>&);
    Array<T>& operator +=(const T&);
    Array<T>& operator +=(const Array<T>&);

    Array<T> operator +(const Array&) const;
    Array<T> operator +(const T&) const;
  //friend Array<T> operator +(const T&, const Array<T>&);
    Array<T> operator ()(int, int) const;
    T& operator [](int) const;
};

template<class T> T Array<T>::null_elem;

template <class T>
Array<T>::Array() : arr(NULL), real_len(0), arr_len(0) {
}

template <class T>
inline
int Array<T>::length(void) const {
	return arr_len;
}

template <class T>
inline
int Array<T>::calculate_real_len(int len) {
	return ( ( len / 16 ) + ( len % 16 != 0 ) ) * 16;
}

template <class T>
inline
T* Array<T>::array(void) const {
	return arr;
}

template <class T>
void Array<T>::copy(const T &copy_s) {
   clean();
	real_len = calculate_real_len( 1 );
	arr_len  = 1;

	arr = new T[real_len];
        for( int ii = 0; ii < real_len; ii++ )
           arr[ii] = (( ii == 0 ) ? copy_s : null_elem );
}

template <class T>
void Array<T>::copy(const Array &copy_sarr) {
   clean();
	real_len = copy_sarr.real_len;
	arr_len  = copy_sarr.arr_len;

	if( copy_sarr.arr ) {
           arr = new T[real_len];
           for(int iter=0; iter<real_len; iter++) {
              arr[iter] = (( iter < arr_len ) ? copy_sarr.arr[iter] : null_elem );
           }
	} else {
		arr = NULL;
	}
}

template <class T>
int Array<T>::member(const T &str) const {
	for(int iter = 0; iter<length(); iter++) {
		if( arr[iter] == str )
			return iter;
	}
	return -1;
}
	
template <class T>
void Array<T>::clean(void) {
	if( arr ) delete[] arr;
	arr = NULL;
	arr_len = real_len = 0;
}

template <class T>
Array<T>& Array<T>::clear(void) {
	clean();
	return *this;
}

template <class T>
Array<T>& Array<T>::allocate(int num) {
	clean();
	real_len = calculate_real_len( num );
	arr_len = num;
	arr = new T[ real_len ];
        for( int ii = 0; ii < real_len; ii++ )
           arr[ii] = null_elem;
	return *this;
}

template <class T>
Array<T>& Array<T>::resize(int num) {
	int new_real_len = calculate_real_len( num );
	if( new_real_len != real_len ) {
		T *new_arr = new T[ new_real_len ]/*,  *new_p = new_arr, *old_p = arr*/;
		int len = ( num < arr_len ? num : arr_len );
								
		for(int iter = 0; iter < new_real_len; iter++)
                   new_arr[iter] = (( iter < len ) ? arr[iter] : null_elem );

		clean();

		arr = new_arr;
		arr_len = num;
		real_len = new_real_len;
	} else if( num < arr_len ) {
		T *arr_p = &arr[num];
								
		for(int iter = num; iter < arr_len; iter++)
			arr_p->clear();

		arr_len = num;
	} else {
		arr_len = num;
	}
	return *this;
}


template <class T>
Array<T>::~Array() {
	clean();
}

template <class T>
Array<T>::Array(int num)
   : arr( NULL ),
     real_len( 0 ),
     arr_len( num )
{
	allocate(num);
}

template <class T>
Array<T>::Array(const T &copy_s)
   : arr( NULL ),
     real_len( 0 ),
     arr_len( 0 )
{
	copy(copy_s);
}

template <class T>
Array<T>::Array(const Array<T> &copy_sarr)
   : arr( NULL ),
     real_len( 0 ),
     arr_len( 0 )
{
	copy(copy_sarr);
}

template <class T>
Array<T>& Array<T>::operator =(const Array<T> &copy_sarr) {
	if (this==&copy_sarr) return *this;
	clean();
	copy(copy_sarr);
	return *this;
}

template <class T>
Array<T>& Array<T>::operator +=(const Array<T> &app_sarr) {
	if( app_sarr.arr ) {
		if( arr ) {
			int iter;
			int new_arr_len = length() + app_sarr.length();
			int new_real_len = calculate_real_len( new_arr_len );

			if( new_real_len != real_len ) {
				T *new_arr = new T[new_real_len], *new_p = new_arr, *old_p;
				int iter = 0;
	
				for(iter=0, old_p = arr ; iter < arr_len ; iter++ )
					*new_p++ = *old_p++;
				for(old_p = app_sarr.arr ; iter < new_arr_len ; iter++ )
					*new_p++ = *old_p++;
				clean();

				arr_len = new_arr_len;
				real_len = new_real_len;
				arr = new_arr;
			} else {
				T *new_p = arr + arr_len, *old_p = app_sarr.arr;
				for(iter = arr_len ; iter < new_arr_len ; iter++ )
					*new_p++ = *old_p++;
				arr_len = new_arr_len;
			}
		} else {
			copy(app_sarr);
		}
	}

	return *this;
}

template <class T>
Array<T>& Array<T>::operator +=(const T &app_s) {
	resize( arr_len + 1 );
	arr[arr_len - 1] = app_s;

	return *this;
}

template <class T>
T& Array<T>::operator [](int off) const {
	if( off < 0 ) off += arr_len;

	if( arr && off >= 0 && off < arr_len ) {
		return arr[off];
	}
	return null_elem;
}

template <class T>
Array<T> Array<T>::operator ()(int off1, int off2) const {
	int tmp_len;
	T *poff1 = arr, *poff2 = arr;

	if( off1 < 0 )        off1 += length();
	if( off1 < 0 )        off1 = 0;
	if( off1 > length() ) off1 = length() - 1;

	if( off2 < 0 )        off2 += length();
	if( off2 < 0 )        off2 = 0;
	if( off2 > length() ) off2 = length() - 1;

	if( off1 > off2 )
		return Array<T>();

	tmp_len = off2 - off1 + 1;
	poff1 += off1;
	poff2 += off2;

	Array<T> tmp(tmp_len);
	T* noff = tmp.arr;

	while( poff1 <= poff2 ) {
		*noff++ = *poff1++;
	}

	return tmp;
}

#if 0
template <class T>
Array<T> Array<T>::operator +(const Array<T>&) const;
template <class T>
Array<T> Array<T>::operator +(const T&) const;
template <class T>
Array<T> operator +(const T&, const Array<T>&);
template <class T>
Array<T> Array<T>::operator ()(int, int) const;
#endif

#endif /* ARRAY_HXX */
