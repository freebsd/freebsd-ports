--- src/ES2FileFormat/Header/IO/FKDestination.h.orig	2026-11-13 08:55:16 UTC
+++ src/ES2FileFormat/Header/IO/FKDestination.h
@@ -32,7 +32,7 @@ class CFKDestination : public IFKDestination (public)
 	//---------------------------------------------------------------------------------------
   //	 データの保存オブジェクト
   //---------------------------------------------------------------------------------------
-	FKDestinationType GetFKDestinationType()
+	FKDestinationType GetFKDestinationType() override
 	{
 		return m_eFKDestinationType;
 	}
@@ -40,12 +40,12 @@ class CFKDestination : public IFKDestination (public)
 	//---------------------------------------------------------------------------------------
   //データの保存オブジェクト　具体形式はFKDestinationTypeで決まる
   //---------------------------------------------------------------------------------------
-	ES_CMN_FUNCS::BUFFER::IESBuffer& GetSource();
+	ES_CMN_FUNCS::BUFFER::IESBuffer& GetSource() override;
 
 	//---------------------------------------------------------------------------------------
 	//  データ入力通知量のデリゲート
 	//---------------------------------------------------------------------------------------
-	void SetDelegate(IFKDestinationDelegate* piDelegate){
+	void SetDelegate(IFKDestinationDelegate* piDelegate) override{
 		m_pcDelegate = piDelegate ;
 	}
 
@@ -74,11 +74,11 @@ class CFKDestination : public IFKDestination (public)
 	static IFKDestination* CreateAndInitInstanceWithType( FKDestinationType eType, ES_CMN_FUNCS::BUFFER::IESBuffer& cSource );
 
 
-	void NotifyDidBeginReceivingForImageInfo( ES_CHAR_CPTR pszImageInfoAsJson );
-	void NotifyDidEndReceivingForImageInfo( ES_CHAR_CPTR pszImageInfoAsJson );
+	void NotifyDidBeginReceivingForImageInfo( ES_CHAR_CPTR pszImageInfoAsJson ) override;
+	void NotifyDidEndReceivingForImageInfo( ES_CHAR_CPTR pszImageInfoAsJson ) override;
 	void NotifyReceiveImageData( ES_CMN_FUNCS::BUFFER::IESBuffer& cData, ES_CHAR_CPTR pszImageInfoAsJson ) override;
 
-	void Destroy(){
+	void Destroy() override{
 		delete this;
 	}
 
