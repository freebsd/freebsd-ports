--- src/Platform.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Platform.cpp
@@ -2,6 +2,11 @@
 #include "CommonUtility/utils/PathUtils.h"
 #include <fstream>
 
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#define	pthread_tryjoin_np(tid,st)	pthread_peekjoin_np(tid,st)
+#endif
+
 #ifndef WIN32
 errno_t fopen_s(
 				FILE** pFile,
@@ -122,7 +127,7 @@ DWORD ES2WaitForSingleObject(
 		case THREAD_HANDLE_ID:
 		{
 			LPTHREAD_HANDLE hThreadHandle = (LPTHREAD_HANDLE) hHandle;
-			if(	(int)NULL == hThreadHandle->threadID ) {
+			if( 0 == hThreadHandle->threadID ) {
 				return WAIT_OBJECT_0;
 			}
 
@@ -149,7 +154,7 @@ DWORD ES2WaitForSingleObject(
 					// pthread_joinした後にスレッドのメモリが解放されたため
 					// システムから新規のスレッドを作る時に同じスレッドIDが作られた可能性がある
 					// そのため、スレッドのIDも無効にセットする必要
-					hThreadHandle->threadID = (int)NULL;
+					hThreadHandle->threadID = 0;
 				}
 			}
 			while (EBUSY == thread_status);
@@ -252,7 +257,7 @@ BOOL CloseHandle(HANDLE hObject)
 				LPTHREAD_HANDLE pThreadHandle = (LPTHREAD_HANDLE)hObject;
 
 				pThreadHandle->dwThreadStatus = 0;
-				pThreadHandle->threadID = (int)NULL;
+				pThreadHandle->threadID = 0;
 #endif
 			}
 				break;
