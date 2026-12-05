--- src/Controller/Src/KeysValues/All/ScanHeightMax.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/KeysValues/All/ScanHeightMax.cpp
@@ -52,6 +52,8 @@ void ScanHeightMax::GetValue(SDIInt& intVal)
 		case kSDIFunctionalUnitDocumentFeeder:
 		 	intVal = ADFValue();
 			return;
+		 	case kSDIFunctionalUnitCarrierSheet:
+		 	 break;
 	}
 }
 
