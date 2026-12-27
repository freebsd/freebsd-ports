--- src/Controller/Src/KeysValues/All/ScanWidthMax.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/KeysValues/All/ScanWidthMax.cpp
@@ -51,6 +51,8 @@ void ScanWidthMax::GetValue(SDIInt& intVal)
 		case kSDIFunctionalUnitDocumentFeeder:
 		 	intVal = ADFValue();
 			return;
+		 	case kSDIFunctionalUnitCarrierSheet:
+		 	 break;
 	}
 }
 
