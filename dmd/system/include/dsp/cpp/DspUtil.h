//utility template-class. Desigend to free pointer arrays


template<class T> class auto_ptrs
{
public:
	auto_ptrs(T* t)
		:ptrs(t)
	{		
	}

	void zeroize(unsigned int i)
	{
		memset(ptrs, 0, sizeof(T) * i );
	}

	~auto_ptrs()
	{
		delete[] ptrs;
	}

	T& operator[](int i)
	{
		return *(ptrs + i);
	}

	operator T*()
	{
		return ptrs;
	}

private:
	T* const ptrs;
};

