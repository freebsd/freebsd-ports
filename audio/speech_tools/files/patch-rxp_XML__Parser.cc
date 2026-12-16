--- rxp/XML_Parser.cc	2022-04-06 12:33:45 UTC
+++ rxp/XML_Parser.cc
@@ -258,7 +258,7 @@ XML_Parser::XML_Parser(XML_Parser_Class &pc, 
   p = NewParser();
   ParserSetEntityOpener(p, XML_Parser_Class::open_entity);
   ParserSetFlag(p, ReturnDefaultedAttributes, 1);
-  ParserSetCallbackArg(p, (void *)this);
+  ParserSetEntityOpenerArg(p, (void *)this);
 }
 
 XML_Parser::~XML_Parser()
