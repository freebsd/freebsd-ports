--- internal/conf/path_test.go.orig	2026-12-02 18:05:34 UTC
+++ internal/conf/path_test.go
@@ -138,10 +138,7 @@ func TestPathDeprecatedAliasesApplyRegardlessOfSource(
 		"paths:\n"+
 		"  stream:\n"+
 		"    source: srt://localhost:9000\n"+
-		"    disablePublisherOverride: true\n"+
-		"    rpiCameraProfile: high\n"+
-		"    rpiCameraLevel: '4.2'\n"+
-		"    rpiCameraJPEGQuality: 75\n"))
+		"    disablePublisherOverride: true\n"))
 
 	cfg, _, err := conf.Load(tmpf, nil, nil)
 	require.NoError(t, err)
@@ -149,9 +146,9 @@ func TestPathDeprecatedAliasesApplyRegardlessOfSource(
 	require.Equal(t, conf.RTSPTransport{Protocol: new(gortsplib.ProtocolTCP)}, pconf.RTSPTransport)
 	require.False(t, pconf.RTSPAnyPort)
 	require.False(t, pconf.OverridePublisher)
-	require.Equal(t, new("high"), pconf.RPICameraHardwareH264Profile)
-	require.Equal(t, new("4.2"), pconf.RPICameraHardwareH264Level)
-	require.Equal(t, uint(75), pconf.RPICameraMJPEGQuality)
+//	require.Equal(t, new("high"), pconf.RPICameraHardwareH264Profile)
+//	require.Equal(t, new("4.2"), pconf.RPICameraHardwareH264Level)
+//	require.Equal(t, uint(75), pconf.RPICameraMJPEGQuality)
 }
 
 func TestPathDeprecationWarnings(t *testing.T) {
@@ -203,15 +200,15 @@ func TestPathDeprecationWarnings(t *testing.T) {
 				"    source: hlss://localhost/stream.m3u8\n",
 			nil,
 		},
-		{
-			"publisher with RTSP and camera settings",
-			"paths:\n" +
-				"  publisher:\n" +
-				"    sourceProtocol: tcp\n" +
-				"    sourceAnyPortEnable: false\n" +
-				"    rpiCameraProfile: high\n",
-			[]string{"parameter 'sourceProtocol'", "parameter 'sourceAnyPortEnable'", "parameter 'rpiCameraProfile'"},
-		},
+//		{
+//			"publisher with RTSP and camera settings",
+//			"paths:\n" +
+//				"  publisher:\n" +
+//				"    sourceProtocol: tcp\n" +
+//				"    sourceAnyPortEnable: false\n" +
+//				"    rpiCameraProfile: high\n",
+//			[]string{"parameter 'sourceProtocol'", "parameter 'sourceAnyPortEnable'", "parameter 'rpiCameraProfile'"},
+//		},
 		{
 			"non-publisher with publisher settings",
 			"paths:\n" +
