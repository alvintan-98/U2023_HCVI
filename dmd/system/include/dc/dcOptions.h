#ifndef __DC_OPTIONS__H__
#define __DC_OPTIONS__H__

// Options to manage GUI/Batch mode behaviour

struct CDCOptions
{
    enum teStdModel
    {
        keOpt_GUI,
        keOpt_CmdLine
    };

    enum teOptions
    {
        ke_First = 0,
        ke_OptTotal
    };

    enum teOptValue
    {
        ke_Not_Set,
        ke_OFF,
        ke_ON
    };

    teOptValue*       m_parrOptions;

    CDCOptions(teStdModel stdModel = keOpt_GUI);
    ~CDCOptions() {  if(m_parrOptions) free(m_parrOptions);  }

    void Set(teOptions option, teOptValue value)  {  m_parrOptions[option] = value;  }
    teOptValue Get(teOptions option)   {  return m_parrOptions[option];  }
};



#endif  //  __DC_OPTIONS__H__
