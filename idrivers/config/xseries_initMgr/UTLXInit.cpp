
void UTL_XInit()
{
  //TODO need to be thread safe
  static bool isDone(false);
  if (isDone)
    return;
  isDone = true;
}
