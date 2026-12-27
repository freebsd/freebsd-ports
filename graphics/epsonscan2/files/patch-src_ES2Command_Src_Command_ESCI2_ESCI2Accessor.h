--- src/ES2Command/Src/Command/ESCI2/ESCI2Accessor.h.orig	2026-11-13 08:55:15 UTC
+++ src/ES2Command/Src/Command/ESCI2/ESCI2Accessor.h
@@ -51,7 +51,7 @@ class CESCI2Accessor : public CESCI2Command (protecte
 
 	ESErrorCode UnlockAdministratorLock();
 	ESErrorCode LockAdministratorLock();
-	bool	RequestingUnlockAdminLock();
+	virtual bool RequestingUnlockAdminLock() override;
 
 
 	BOOL IsScannableDeviceConfig();
@@ -530,7 +530,7 @@ class CESCI2Accessor : public CESCI2Command (protecte
 	//
 	// 傾き補正が有効か？
 	//
-	bool IsSkewCorrectionEnabled();
+	bool IsSkewCorrectionEnabled() override;
 	//
 	// 傾き補正を設定します
 	//
@@ -583,7 +583,7 @@ class CESCI2Accessor : public CESCI2Command (protecte
 
 
     ESAny GetSupportedBackGroundRemoval();
-    ESNumber GetBackGroundRemoval();
+    virtual ESNumber GetBackGroundRemoval() override;
     ESErrorCode SetBackGroundRemoval( ESNumber nBackGroundRemoval );
     
 	//
@@ -636,14 +636,14 @@ class CESCI2Accessor : public CESCI2Command (protecte
 	//
 	//
 	bool IsAutoCroppingSupported();
-	bool IsAutoCroppingEnabled();
+	virtual bool IsAutoCroppingEnabled() override;
 	ESErrorCode SetAutoCroppingEnabled( bool bAutoCroppingEnabled );
 
 	//
 	//
 	//
 	bool IsAutoCroppingInscribedSupported();
-	bool IsAutoCroppingInscribedEnabled();
+	virtual bool IsAutoCroppingInscribedEnabled() override;
 	ESErrorCode SetAutoCroppingInscribedEnabled( bool bAutoCroppingEnabled );
 
 	//
@@ -1146,7 +1146,7 @@ class CESCI2Accessor : public CESCI2Command (protecte
 	ESAny GetSupportedCapability(const UInt32& key);
 
 	// パスワードハッシュの種類を取得する
-	ENUM_ES_HASH_TYPE GetMaintenanceHashType();
+	ENUM_ES_HASH_TYPE GetMaintenanceHashType() override;
 	
 private :
 	template <typename Function>
