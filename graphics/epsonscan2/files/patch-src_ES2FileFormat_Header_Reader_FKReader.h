--- src/ES2FileFormat/Header/Reader/FKReader.h.orig	2026-11-13 08:55:16 UTC
+++ src/ES2FileFormat/Header/Reader/FKReader.h
@@ -43,7 +43,7 @@ class CFKReader : public IFKReader (public)
 	//---------------------------------------------------------------------------------------
 	// 出力先オブジェクト
 	//--------------------------------------------------------------------------------------
-	IFKDestination* GetCFkDestionation()
+	IFKDestination* GetCFkDestionation() override
 	{
 		return m_piFkDestination;
 	}
@@ -68,8 +68,8 @@ class CFKReader : public IFKReader (public)
   // オプションをFKReaderOpenOptionDictで指定できる。
   //--------------------------------------------------------------------------------------
 
-	BOOL OpenWithDestination( IFKDestination* pcDestination, ENUM_FK_ERROR_CODE& eError );
-	BOOL OpenWithDestinationAsJson( IFKDestination* pcDestination, ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError );
+	BOOL OpenWithDestination( IFKDestination* pcDestination, ENUM_FK_ERROR_CODE& eError ) override;
+	BOOL OpenWithDestinationAsJson( IFKDestination* pcDestination, ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) override;
 
 
 	//---------------------------------------------------------------------------------------
@@ -85,26 +85,26 @@ class CFKReader : public IFKReader (public)
   // kFKReaderTypeJpeg : メモリ
   //  kFKReaderTypeTiff : ファイル
 	//---------------------------------------------------------------------------------------
-	virtual BOOL AppendSource(IFKSource* source, ENUM_FK_ERROR_CODE& eError);
+	virtual BOOL AppendSource(IFKSource* source, ENUM_FK_ERROR_CODE& eError) override;
 
 	//---------------------------------------------------------------------------------------
 	//  画像の読み込みを終了する。
 	//
 	// オプションをFKReaderCloseOptionDictで指定できる。
 	//---------------------------------------------------------------------------------------
-	BOOL CloseAndReturnError( ENUM_FK_ERROR_CODE& eError );
-	BOOL CloseWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError );
+	BOOL CloseAndReturnError( ENUM_FK_ERROR_CODE& eError ) override;
+	BOOL CloseWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) override;
 
 
 	//---------------------------------------------------------------------------------------
 	//	  サブクラスにてオーバライドする
 	//---------------------------------------------------------------------------------------
-	virtual BOOL OpenReaderWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) = 0;
-	virtual BOOL AppendSourceToReader( IFKSource* pcSource, ENUM_FK_ERROR_CODE& eError ) = 0;
-	virtual BOOL CloseReaderWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) = 0;
+	virtual BOOL OpenReaderWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) override = 0;
+	virtual BOOL AppendSourceToReader( IFKSource* pcSource, ENUM_FK_ERROR_CODE& eError ) override = 0;
+	virtual BOOL CloseReaderWithOptionAsJson( ES_CHAR_CPTR pszOptionAsJson, ENUM_FK_ERROR_CODE& eError ) override = 0;
 
 
-	void Destroy(){
+	void Destroy() override{
 		delete this;
 	}
 
