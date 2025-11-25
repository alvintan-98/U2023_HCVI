int funcDive(int depth)
{
	if (--depth > 0) 
		return funcDive(depth);
	return depth;
}
