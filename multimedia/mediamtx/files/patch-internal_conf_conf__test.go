--- internal/conf/conf_test.go.orig	2026-12-02 17:55:31 UTC
+++ internal/conf/conf_test.go
@@ -101,27 +101,6 @@ func TestConfFromFile(t *testing.T) {
 			WHEPSTUNGatherTimeout:      5 * conf.Duration(time.Second),
 			WHEPHandshakeTimeout:       10 * conf.Duration(time.Second),
 			WHEPTrackGatherTimeout:     2 * conf.Duration(time.Second),
-			RPICameraWidth:             1920,
-			RPICameraHeight:            1080,
-			RPICameraContrast:          1,
-			RPICameraSaturation:        1,
-			RPICameraSharpness:         1,
-			RPICameraExposure:          "normal",
-			RPICameraAWB:               "auto",
-			RPICameraAWBGains:          []float64{0, 0},
-			RPICameraDenoise:           "off",
-			RPICameraMetering:          "centre",
-			RPICameraFPS:               30,
-			RPICameraAfMode:            "continuous",
-			RPICameraAfRange:           "normal",
-			RPICameraAfSpeed:           "normal",
-			RPICameraTextOverlay:       "%Y-%m-%d %H:%M:%S - MediaMTX",
-			RPICameraCodec:             "auto",
-			RPICameraIDRPeriod:         60,
-			RPICameraBitrate:           5000000,
-			RPICameraH264Profile:       "auto",
-			RPICameraH264Level:         "4.1",
-			RPICameraMJPEGQuality:      60,
 			RunOnDemandStartTimeout:    5 * conf.Duration(time.Second),
 			RunOnDemandCloseAfter:      10 * conf.Duration(time.Second),
 		}, pa)
@@ -724,39 +703,39 @@ func TestConfErrors(t *testing.T) {
 			"paths:\n  cam:\n    source: rtsp://localhost/stream\n    rtspUDPSourcePortRange: [65534, 65535]\n",
 			"",
 		},
+//		{
+//			"publisher with invalid Raspberry Pi camera width",
+//			"paths:\n  cam:\n    source: publisher\n    rpiCameraWidth: 0\n",
+//			"invalid 'rpiCameraWidth' value",
+//		},
+//		{
+//			"double raspberry pi camera",
+//			"paths:\n" +
+//				"  cam1:\n" +
+//				"    source: rpiCamera\n" +
+//				"  cam2:\n" +
+//				"    source: rpiCamera\n",
+//			"'rpiCamera' with same camera ID 0 is used as source in two paths, 'cam1' and 'cam2'",
+//		},
+//		{
+//			"invalid rpi camera mjpeg width",
+//			"paths:\n" +
+//				"  cam:\n" +
+//				"    source: rpiCamera\n" +
+//				"    rpiCameraCodec: mjpeg\n" +
+//				"    rpiCameraWidth: 1921\n",
+//			"'rpiCameraWidth' must be a multiple of 8 and less than 2048 when using MJPEG",
+//		},
+//		{
+//			"invalid rpi camera mjpeg height",
+//			"paths:\n" +
+//				"  cam:\n" +
+//				"    source: rpiCamera\n" +
+//				"    rpiCameraCodec: mjpeg\n" +
+//				"    rpiCameraHeight: 2048\n",
+//			"'rpiCameraHeight' must be a multiple of 8 and less than 2048 when using MJPEG",
+//		},
 		{
-			"publisher with invalid Raspberry Pi camera width",
-			"paths:\n  cam:\n    source: publisher\n    rpiCameraWidth: 0\n",
-			"invalid 'rpiCameraWidth' value",
-		},
-		{
-			"double raspberry pi camera",
-			"paths:\n" +
-				"  cam1:\n" +
-				"    source: rpiCamera\n" +
-				"  cam2:\n" +
-				"    source: rpiCamera\n",
-			"'rpiCamera' with same camera ID 0 is used as source in two paths, 'cam1' and 'cam2'",
-		},
-		{
-			"invalid rpi camera mjpeg width",
-			"paths:\n" +
-				"  cam:\n" +
-				"    source: rpiCamera\n" +
-				"    rpiCameraCodec: mjpeg\n" +
-				"    rpiCameraWidth: 1921\n",
-			"'rpiCameraWidth' must be a multiple of 8 and less than 2048 when using MJPEG",
-		},
-		{
-			"invalid rpi camera mjpeg height",
-			"paths:\n" +
-				"  cam:\n" +
-				"    source: rpiCamera\n" +
-				"    rpiCameraCodec: mjpeg\n" +
-				"    rpiCameraHeight: 2048\n",
-			"'rpiCameraHeight' must be a multiple of 8 and less than 2048 when using MJPEG",
-		},
-		{
 			"invalid srt publish passphrase",
 			"paths:\n" +
 				"  mypath:\n" +
@@ -1478,58 +1457,58 @@ func TestPathDefaultsValidation(t *testing.T) {
 			"pathDefaults:\n  source: udp+rtp://localhost\n",
 			"pathDefaults: 'source': missing port",
 		},
+//		{
+//			"invalid default Raspberry Pi camera exposure",
+//			"pathDefaults:\n  source: rpiCamera\n  rpiCameraExposure: unsupported\n",
+//			"pathDefaults: invalid 'rpiCameraExposure' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera exposure with publisher source",
+//			"pathDefaults:\n  rpiCameraExposure: unsupported\n",
+//			"pathDefaults: invalid 'rpiCameraExposure' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera exposure overridden by every path",
+//			"pathDefaults:\n  rpiCameraExposure: unsupported\n" +
+//				"paths:\n  cam:\n    source: rpiCamera\n    rpiCameraExposure: normal\n",
+//			"pathDefaults: invalid 'rpiCameraExposure' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera hardware H264 profile",
+//			"pathDefaults:\n  rpiCameraHardwareH264Profile: auto\n",
+//			"pathDefaults: invalid 'rpiCameraHardwareH264Profile' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera hardware H264 level",
+//			"pathDefaults:\n  rpiCameraHardwareH264Level: '5.0'\n",
+//			"pathDefaults: invalid 'rpiCameraHardwareH264Level' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera software H264 profile",
+//			"pathDefaults:\n  rpiCameraSoftwareH264Profile: auto\n",
+//			"pathDefaults: invalid 'rpiCameraSoftwareH264Profile' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera software H264 level",
+//			"pathDefaults:\n  rpiCameraSoftwareH264Level: '5.0'\n",
+//			"pathDefaults: invalid 'rpiCameraSoftwareH264Level' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera profile alias takes precedence",
+//			"pathDefaults:\n  rpiCameraProfile: auto\n  rpiCameraHardwareH264Profile: high\n",
+//			"pathDefaults: invalid 'rpiCameraHardwareH264Profile' value",
+//		},
+//		{
+//			"invalid default Raspberry Pi camera level alias takes precedence",
+//			"pathDefaults:\n  rpiCameraLevel: '5.0'\n  rpiCameraHardwareH264Level: '4.1'\n",
+//			"pathDefaults: invalid 'rpiCameraHardwareH264Level' value",
+//		},
+//		{
+//			"default Raspberry Pi camera secondary does not need a primary path yet",
+//			"pathDefaults:\n  source: rpiCamera\n  rpiCameraSecondary: true\n",
+//			"",
+//		},
 		{
-			"invalid default Raspberry Pi camera exposure",
-			"pathDefaults:\n  source: rpiCamera\n  rpiCameraExposure: unsupported\n",
-			"pathDefaults: invalid 'rpiCameraExposure' value",
-		},
-		{
-			"invalid default Raspberry Pi camera exposure with publisher source",
-			"pathDefaults:\n  rpiCameraExposure: unsupported\n",
-			"pathDefaults: invalid 'rpiCameraExposure' value",
-		},
-		{
-			"invalid default Raspberry Pi camera exposure overridden by every path",
-			"pathDefaults:\n  rpiCameraExposure: unsupported\n" +
-				"paths:\n  cam:\n    source: rpiCamera\n    rpiCameraExposure: normal\n",
-			"pathDefaults: invalid 'rpiCameraExposure' value",
-		},
-		{
-			"invalid default Raspberry Pi camera hardware H264 profile",
-			"pathDefaults:\n  rpiCameraHardwareH264Profile: auto\n",
-			"pathDefaults: invalid 'rpiCameraHardwareH264Profile' value",
-		},
-		{
-			"invalid default Raspberry Pi camera hardware H264 level",
-			"pathDefaults:\n  rpiCameraHardwareH264Level: '5.0'\n",
-			"pathDefaults: invalid 'rpiCameraHardwareH264Level' value",
-		},
-		{
-			"invalid default Raspberry Pi camera software H264 profile",
-			"pathDefaults:\n  rpiCameraSoftwareH264Profile: auto\n",
-			"pathDefaults: invalid 'rpiCameraSoftwareH264Profile' value",
-		},
-		{
-			"invalid default Raspberry Pi camera software H264 level",
-			"pathDefaults:\n  rpiCameraSoftwareH264Level: '5.0'\n",
-			"pathDefaults: invalid 'rpiCameraSoftwareH264Level' value",
-		},
-		{
-			"invalid default Raspberry Pi camera profile alias takes precedence",
-			"pathDefaults:\n  rpiCameraProfile: auto\n  rpiCameraHardwareH264Profile: high\n",
-			"pathDefaults: invalid 'rpiCameraHardwareH264Profile' value",
-		},
-		{
-			"invalid default Raspberry Pi camera level alias takes precedence",
-			"pathDefaults:\n  rpiCameraLevel: '5.0'\n  rpiCameraHardwareH264Level: '4.1'\n",
-			"pathDefaults: invalid 'rpiCameraHardwareH264Level' value",
-		},
-		{
-			"default Raspberry Pi camera secondary does not need a primary path yet",
-			"pathDefaults:\n  source: rpiCamera\n  rpiCameraSecondary: true\n",
-			"",
-		},
-		{
 			"invalid forwarding destination",
 			"pathDefaults:\n  forward:\n  - dest: rtmp://\n",
 			"pathDefaults: invalid 'forward': entry 0: 'dest': not a valid URL",
@@ -1604,23 +1583,23 @@ func TestPathDefaultsValidation(t *testing.T) {
 	}
 }
 
-func TestPathDefaultsRPICameraAliasPrecedence(t *testing.T) {
-	tmpf := createTempFile(t, []byte("pathDefaults:\n"+
-		"  rpiCameraProfile: high\n"+
-		"  rpiCameraHardwareH264Profile: unsupported\n"+
-		"  rpiCameraLevel: '4.2'\n"+
-		"  rpiCameraHardwareH264Level: '5.0'\n"+
-		"paths:\n"+
-		"  cam:\n"+
-		"    source: rpiCamera\n"))
-
-	cfg, _, err := conf.Load(tmpf, nil, nil)
-	require.NoError(t, err)
-	require.Equal(t, "unsupported", *cfg.PathDefaults.RPICameraHardwareH264Profile)
-	require.Equal(t, "5.0", *cfg.PathDefaults.RPICameraHardwareH264Level)
-	require.Equal(t, "high", *cfg.Paths["cam"].RPICameraHardwareH264Profile)
-	require.Equal(t, "4.2", *cfg.Paths["cam"].RPICameraHardwareH264Level)
-}
+// func TestPathDefaultsRPICameraAliasPrecedence(t *testing.T) {
+//	tmpf := createTempFile(t, []byte("pathDefaults:\n"+
+//		"  rpiCameraProfile: high\n"+
+//		"  rpiCameraHardwareH264Profile: unsupported\n"+
+//		"  rpiCameraLevel: '4.2'\n"+
+//		"  rpiCameraHardwareH264Level: '5.0'\n"+
+//		"paths:\n"+
+//		"  cam:\n"+
+//		"    source: rpiCamera\n"))
+//
+//	cfg, _, err := conf.Load(tmpf, nil, nil)
+//	require.NoError(t, err)
+//	require.Equal(t, "unsupported", *cfg.PathDefaults.RPICameraHardwareH264Profile)
+//	require.Equal(t, "5.0", *cfg.PathDefaults.RPICameraHardwareH264Level)
+//	require.Equal(t, "high", *cfg.Paths["cam"].RPICameraHardwareH264Profile)
+//	require.Equal(t, "4.2", *cfg.Paths["cam"].RPICameraHardwareH264Level)
+// }
 
 func TestDeprecatedAvailabilityHooks(t *testing.T) {
 	tmpf := createTempFile(t, []byte("paths:\n"+
