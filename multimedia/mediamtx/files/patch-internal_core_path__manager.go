--- internal/core/path_manager.go.orig	2026-12-02 18:21:06 UTC
+++ internal/core/path_manager.go
@@ -33,25 +33,25 @@ func pathConfCanBeUpdated(oldPathConf *conf.Path, newP
 	clone.RecordMaxPartSize = newPathConf.RecordMaxPartSize
 	clone.RecordSegmentDuration = newPathConf.RecordSegmentDuration
 	clone.RecordDeleteAfter = newPathConf.RecordDeleteAfter
-
-	clone.RPICameraBrightness = newPathConf.RPICameraBrightness
-	clone.RPICameraContrast = newPathConf.RPICameraContrast
-	clone.RPICameraSaturation = newPathConf.RPICameraSaturation
-	clone.RPICameraSharpness = newPathConf.RPICameraSharpness
-	clone.RPICameraExposure = newPathConf.RPICameraExposure
-	clone.RPICameraFlickerPeriod = newPathConf.RPICameraFlickerPeriod
-	clone.RPICameraAWB = newPathConf.RPICameraAWB
-	clone.RPICameraAWBGains = newPathConf.RPICameraAWBGains
-	clone.RPICameraDenoise = newPathConf.RPICameraDenoise
-	clone.RPICameraShutter = newPathConf.RPICameraShutter
-	clone.RPICameraMetering = newPathConf.RPICameraMetering
-	clone.RPICameraGain = newPathConf.RPICameraGain
-	clone.RPICameraEV = newPathConf.RPICameraEV
-	clone.RPICameraFPS = newPathConf.RPICameraFPS
-	clone.RPICameraTextOverlayEnable = newPathConf.RPICameraTextOverlayEnable
-	clone.RPICameraTextOverlay = newPathConf.RPICameraTextOverlay
-	clone.RPICameraIDRPeriod = newPathConf.RPICameraIDRPeriod
-	clone.RPICameraBitrate = newPathConf.RPICameraBitrate
+//
+//	clone.RPICameraBrightness = newPathConf.RPICameraBrightness
+//	clone.RPICameraContrast = newPathConf.RPICameraContrast
+//	clone.RPICameraSaturation = newPathConf.RPICameraSaturation
+//	clone.RPICameraSharpness = newPathConf.RPICameraSharpness
+//	clone.RPICameraExposure = newPathConf.RPICameraExposure
+//	clone.RPICameraFlickerPeriod = newPathConf.RPICameraFlickerPeriod
+//	clone.RPICameraAWB = newPathConf.RPICameraAWB
+//	clone.RPICameraAWBGains = newPathConf.RPICameraAWBGains
+//	clone.RPICameraDenoise = newPathConf.RPICameraDenoise
+//	clone.RPICameraShutter = newPathConf.RPICameraShutter
+//	clone.RPICameraMetering = newPathConf.RPICameraMetering
+//	clone.RPICameraGain = newPathConf.RPICameraGain
+//	clone.RPICameraEV = newPathConf.RPICameraEV
+//	clone.RPICameraFPS = newPathConf.RPICameraFPS
+//	clone.RPICameraTextOverlayEnable = newPathConf.RPICameraTextOverlayEnable
+//	clone.RPICameraTextOverlay = newPathConf.RPICameraTextOverlay
+//	clone.RPICameraIDRPeriod = newPathConf.RPICameraIDRPeriod
+//	clone.RPICameraBitrate = newPathConf.RPICameraBitrate
 
 	return newPathConf.Equal(clone)
 }
