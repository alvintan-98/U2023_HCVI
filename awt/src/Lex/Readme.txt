Command File Definition for the Advanced Waveform Toolkit (awt_cmd_parser.jj)
------- ---- ---------- --- --- -------- -------- ------- -------------------

This is a Java Compiler Compiler (JavaCC v2.0) definition, which JavaCC uses to generate Java source code to tokenize a given input stream. JavaCC can be obtained free from WebGain at http://www.webgain.com/products/metamata/java_doc.html. It is distributed as a Java installer package that gives you a .class file to process the .jj definition. You should use all the default options when asked. It will give the result of "Successfully Completed" in the text area of JavaCC when the Java source code has been successfully generated.

A Java source file is generated, called "CmdParser.java" which needs to be compiled with a Java compiler (javac.exe for example). The class CmdParser takes one parameter in it's constructor - an InputStreamReader or an InputStream. This is the stream from which it will apply the tokenization rules. The class gives you three basic things: 

1) All the AWT command constants as static final integers.

2) The "int term()" function which returns the command constant for the current token in the input file and moves to the next token.

3) The value functions "getDouble()", "getLong()", and "getString()" which return respectively, the double from the last time a "DOUBLE_TOK" was returned, a long from the last time a "DEC_TOK" or "HEX_TOK" was returned, and a String from the last time a "STRING_TOK" was returned.

The CmdParser class will throw a ParseException when there is an error parsing the file (it gets an input that is not anything which the format supports) and the "term()" function will return the command constant 0 (zero) when an <EOF> has been reached. This should allow for easy error handling from the surrounding class.