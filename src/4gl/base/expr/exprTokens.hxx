keyword
NAME_NO_DOT                    "!*@&#%%%"
DOT_INDEX_VAL                  "!*@&#*%%"
B_CONST                        "TRUE" "FALSE"
;
token   PLUS, MINUS, MULT, DIV, COLON, QUESTION_MARK, DOT_DOT, SIMPLE_SUBRANGE, F_CONST,
        NAME, NAME_COLON_COLON, L_PAREN, R_PAREN, L_S_BRACKET, R_S_BRACKET, EQUAL,
        GTR_EQUAL, LSS_EQUAL, GTR_THEN, LSS_THEN, NOT_EQUAL, AND, OR, XOR, NOT, STR_CONST,
        COMMA, ASSIGN_TO, ASSIGN_TO_HIDDEN, JAMMED_VALUE, ENUM_CONST, VALUE_MEM_PTR,
        OBJECT_REF, TEST_NUMBER_REF, OUTPUT_REF;
keyword
END_OF_RPN                    
FUNCTION                      
RATIO_PLUS                    
RATIO_MINUS                   
OCTAVE_PLUS                   
OCTAVE_MINUS                  
DECADE_PLUS                   
DECADE_MINUS                  
DB_PLUS                       
DB_MINUS                      
DB_POWER_PLUS                 
DB_POWER_MINUS                
ERROR                         
PIN_UNION                     
PIN_UNION_EQUALS              
PIN_DIFFERENCE                
PIN_DIFFERENCE_EQUALS         
PIN_INTERSECTION              
PIN_INTERSECTION_EQUALS       
PIN_EQUAL                     
PIN_NOT_EQUAL                 
PIN_SUB_SET                   
PIN_SUPER_SET                 
PIN_SUB_SET_EQUAL             
PIN_SUPER_SET_EQUAL           
PIN_CONST                     
ARRAY_OF_EXPR                 
ARRAY_AT_INDEX                
ARRAY_INDEX_BY_VALUE          
ARRAY_INDEX_VALUE             
ARRAY_INDEX_VALUES            
ARRAY_SUBARRAY                
ARRAY_SIZE                    
ARRAY_PLUS                    
ARRAY_RATIO_PLUS              
ARRAY_OCTAVE_PLUS             
ARRAY_DECADE_PLUS             
ARRAY_DB_PLUS                 
ARRAY_DB_POWER_PLUS           
ARRAY_MINUS                   
ARRAY_RATIO_MINUS             
ARRAY_OCTAVE_MINUS            
ARRAY_DECADE_MINUS            
ARRAY_DB_MINUS                
ARRAY_DB_POWER_MINUS          
ARRAY_MULT                    
ARRAY_DIV                     
ARRAY_AND                     
ARRAY_OR                      
ARRAY_XOR                     
ARRAY_NOT                     
ARRAY_SUBRANGE                
ARRAY_INDEX_SUBRANGE          
ARRAY_CONST                   
ARRAY_MULTI_CONST             
ARRAY_FUNCTION                
PL_EQUAL                      
PL_GTR_EQUAL                  
PL_LSS_EQUAL                  
PL_GTR_THEN                   
PL_LSS_THEN                   
PL_NOT_EQUAL                  
PL_CONST                      
PL_PLUS_SCALAR                
PL_MINUS_SCALAR               
PL_MINUS_LABEL                
FLOAT_REFERENCE               
STRING_REFERENCE              
ARRAY_REFERENCE               
OBJECT_REFERENCE              
USER_FUNCTION                 
UTL_USER_FUNCTION             
MACRO_FUNCTION                
SKIP_INDEX                    
SKIP_FALSE                    
SKIP_POINT                    
SKIP_OTHER                    
SKIP_END                      
SHARED_MEM_PTR                 "shm"
EDGE_TIMING_PTR                "etp"
ASSIGN_TO_EXPR                
EXPR_PTR                      
;
token   EXPR_X_INPUT, UNARY_MINUS, UNARY_PLUS;
