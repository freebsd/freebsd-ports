--- internal/conf/path.go.orig	1979-11-29 23:00:00 UTC
+++ internal/conf/path.go
@@ -296,60 +296,60 @@ type Path struct {
 	SourceRedirect string `json:"sourceRedirect"`
 
 	// Raspberry Pi Camera source
-	RPICameraCamID                 uint      `json:"rpiCameraCamID"`
-	RPICameraSecondary             bool      `json:"rpiCameraSecondary"`
-	RPICameraWidth                 uint      `json:"rpiCameraWidth"`
-	RPICameraHeight                uint      `json:"rpiCameraHeight"`
-	RPICameraHFlip                 bool      `json:"rpiCameraHFlip"`
-	RPICameraVFlip                 bool      `json:"rpiCameraVFlip"`
-	RPICameraBrightness            float64   `json:"rpiCameraBrightness"`
-	RPICameraContrast              float64   `json:"rpiCameraContrast"`
-	RPICameraSaturation            float64   `json:"rpiCameraSaturation"`
-	RPICameraSharpness             float64   `json:"rpiCameraSharpness"`
-	RPICameraExposure              string    `json:"rpiCameraExposure"`
-	RPICameraAWB                   string    `json:"rpiCameraAWB"`
-	RPICameraAWBGains              []float64 `json:"rpiCameraAWBGains"`
-	RPICameraDenoise               string    `json:"rpiCameraDenoise"`
-	RPICameraShutter               uint      `json:"rpiCameraShutter"`
-	RPICameraMetering              string    `json:"rpiCameraMetering"`
-	RPICameraGain                  float64   `json:"rpiCameraGain"`
-	RPICameraEV                    float64   `json:"rpiCameraEV"`
-	RPICameraROI                   string    `json:"rpiCameraROI"`
-	RPICameraHDR                   bool      `json:"rpiCameraHDR"`
-	RPICameraTuningFile            string    `json:"rpiCameraTuningFile"`
-	RPICameraMode                  string    `json:"rpiCameraMode"`
-	RPICameraFPS                   float64   `json:"rpiCameraFPS"`
-	RPICameraAfMode                string    `json:"rpiCameraAfMode"`
-	RPICameraAfRange               string    `json:"rpiCameraAfRange"`
-	RPICameraAfSpeed               string    `json:"rpiCameraAfSpeed"`
-	RPICameraLensPosition          float64   `json:"rpiCameraLensPosition"`
-	RPICameraAfWindow              string    `json:"rpiCameraAfWindow"`
-	RPICameraFlickerPeriod         uint      `json:"rpiCameraFlickerPeriod"`
-	RPICameraTextOverlayEnable     bool      `json:"rpiCameraTextOverlayEnable"`
-	RPICameraTextOverlay           string    `json:"rpiCameraTextOverlay"`
-	RPICameraCodec                 string    `json:"rpiCameraCodec"`
-	RPICameraIDRPeriod             uint      `json:"rpiCameraIDRPeriod"`
-	RPICameraBitrate               uint      `json:"rpiCameraBitrate"`
-	RPICameraProfile               *string   `json:"rpiCameraProfile,omitempty" deprecated:"true"`
-	RPICameraLevel                 *string   `json:"rpiCameraLevel,omitempty" deprecated:"true"`
-	RPICameraHardwareH264Profile   *string   `json:"rpiCameraHardwareH264Profile,omitempty" deprecated:"true"`
-	RPICameraHardwareH264Level     *string   `json:"rpiCameraHardwareH264Level,omitempty" deprecated:"true"`
-	RPICameraSoftwareH264Profile   *string   `json:"rpiCameraSoftwareH264Profile,omitempty" deprecated:"true"`
-	RPICameraSoftwareH264Level     *string   `json:"rpiCameraSoftwareH264Level,omitempty" deprecated:"true"`
-	RPICameraH264Profile           string    `json:"rpiCameraH264Profile"`
-	RPICameraH264Level             string    `json:"rpiCameraH264Level"`
-	RPICameraJPEGQuality           *uint     `json:"rpiCameraJPEGQuality,omitempty" deprecated:"true"`
-	RPICameraMJPEGQuality          uint      `json:"rpiCameraMJPEGQuality"`
-	RPICameraPrimaryName           string    `json:"-"` // filled by Validate()
-	RPICameraSecondaryCodec        string    `json:"-"` // filled by Validate()
-	RPICameraSecondaryWidth        uint      `json:"-"` // filled by Validate()
-	RPICameraSecondaryHeight       uint      `json:"-"` // filled by Validate()
-	RPICameraSecondaryFPS          float64   `json:"-"` // filled by Validate()
-	RPICameraSecondaryIDRPeriod    uint      `json:"-"` // filled by Validate()
-	RPICameraSecondaryBitrate      uint      `json:"-"` // filled by Validate()
-	RPICameraSecondaryH264Profile  string    `json:"-"` // filled by Validate()
-	RPICameraSecondaryH264Level    string    `json:"-"` // filled by Validate()
-	RPICameraSecondaryMJPEGQuality uint      `json:"-"` // filled by Validate()
+//	RPICameraCamID                 uint      `json:"rpiCameraCamID"`
+//	RPICameraSecondary             bool      `json:"rpiCameraSecondary"`
+//	RPICameraWidth                 uint      `json:"rpiCameraWidth"`
+//	RPICameraHeight                uint      `json:"rpiCameraHeight"`
+//	RPICameraHFlip                 bool      `json:"rpiCameraHFlip"`
+//	RPICameraVFlip                 bool      `json:"rpiCameraVFlip"`
+//	RPICameraBrightness            float64   `json:"rpiCameraBrightness"`
+//	RPICameraContrast              float64   `json:"rpiCameraContrast"`
+//	RPICameraSaturation            float64   `json:"rpiCameraSaturation"`
+//	RPICameraSharpness             float64   `json:"rpiCameraSharpness"`
+//	RPICameraExposure              string    `json:"rpiCameraExposure"`
+//	RPICameraAWB                   string    `json:"rpiCameraAWB"`
+//	RPICameraAWBGains              []float64 `json:"rpiCameraAWBGains"`
+//	RPICameraDenoise               string    `json:"rpiCameraDenoise"`
+//	RPICameraShutter               uint      `json:"rpiCameraShutter"`
+//	RPICameraMetering              string    `json:"rpiCameraMetering"`
+//	RPICameraGain                  float64   `json:"rpiCameraGain"`
+//	RPICameraEV                    float64   `json:"rpiCameraEV"`
+//	RPICameraROI                   string    `json:"rpiCameraROI"`
+//	RPICameraHDR                   bool      `json:"rpiCameraHDR"`
+//	RPICameraTuningFile            string    `json:"rpiCameraTuningFile"`
+//	RPICameraMode                  string    `json:"rpiCameraMode"`
+//	RPICameraFPS                   float64   `json:"rpiCameraFPS"`
+//	RPICameraAfMode                string    `json:"rpiCameraAfMode"`
+//	RPICameraAfRange               string    `json:"rpiCameraAfRange"`
+//	RPICameraAfSpeed               string    `json:"rpiCameraAfSpeed"`
+//	RPICameraLensPosition          float64   `json:"rpiCameraLensPosition"`
+//	RPICameraAfWindow              string    `json:"rpiCameraAfWindow"`
+//	RPICameraFlickerPeriod         uint      `json:"rpiCameraFlickerPeriod"`
+//	RPICameraTextOverlayEnable     bool      `json:"rpiCameraTextOverlayEnable"`
+//	RPICameraTextOverlay           string    `json:"rpiCameraTextOverlay"`
+//	RPICameraCodec                 string    `json:"rpiCameraCodec"`
+//	RPICameraIDRPeriod             uint      `json:"rpiCameraIDRPeriod"`
+//	RPICameraBitrate               uint      `json:"rpiCameraBitrate"`
+//	RPICameraProfile               *string   `json:"rpiCameraProfile,omitempty" deprecated:"true"`
+//	RPICameraLevel                 *string   `json:"rpiCameraLevel,omitempty" deprecated:"true"`
+//	RPICameraHardwareH264Profile   *string   `json:"rpiCameraHardwareH264Profile,omitempty" deprecated:"true"`
+//	RPICameraHardwareH264Level     *string   `json:"rpiCameraHardwareH264Level,omitempty" deprecated:"true"`
+//	RPICameraSoftwareH264Profile   *string   `json:"rpiCameraSoftwareH264Profile,omitempty" deprecated:"true"`
+//	RPICameraSoftwareH264Level     *string   `json:"rpiCameraSoftwareH264Level,omitempty" deprecated:"true"`
+//	RPICameraH264Profile           string    `json:"rpiCameraH264Profile"`
+//	RPICameraH264Level             string    `json:"rpiCameraH264Level"`
+//	RPICameraJPEGQuality           *uint     `json:"rpiCameraJPEGQuality,omitempty" deprecated:"true"`
+//	RPICameraMJPEGQuality          uint      `json:"rpiCameraMJPEGQuality"`
+//	RPICameraPrimaryName           string    `json:"-"` // filled by Validate()
+//	RPICameraSecondaryCodec        string    `json:"-"` // filled by Validate()
+//	RPICameraSecondaryWidth        uint      `json:"-"` // filled by Validate()
+//	RPICameraSecondaryHeight       uint      `json:"-"` // filled by Validate()
+//	RPICameraSecondaryFPS          float64   `json:"-"` // filled by Validate()
+//	RPICameraSecondaryIDRPeriod    uint      `json:"-"` // filled by Validate()
+//	RPICameraSecondaryBitrate      uint      `json:"-"` // filled by Validate()
+//	RPICameraSecondaryH264Profile  string    `json:"-"` // filled by Validate()
+//	RPICameraSecondaryH264Level    string    `json:"-"` // filled by Validate()
+//	RPICameraSecondaryMJPEGQuality uint      `json:"-"` // filled by Validate()
 
 	// Hooks
 	RunOnInit                  string   `json:"runOnInit"`
@@ -407,27 +407,27 @@ func (pconf *Path) setDefaults() {
 	pconf.WHEPTrackGatherTimeout = Duration(2 * time.Second)
 
 	// Raspberry Pi Camera source
-	pconf.RPICameraWidth = 1920
-	pconf.RPICameraHeight = 1080
-	pconf.RPICameraContrast = 1
-	pconf.RPICameraSaturation = 1
-	pconf.RPICameraSharpness = 1
-	pconf.RPICameraExposure = "normal"
-	pconf.RPICameraAWB = "auto"
-	pconf.RPICameraAWBGains = []float64{0, 0}
-	pconf.RPICameraDenoise = "off"
-	pconf.RPICameraMetering = "centre"
-	pconf.RPICameraFPS = 30
-	pconf.RPICameraAfMode = "continuous"
-	pconf.RPICameraAfRange = "normal"
-	pconf.RPICameraAfSpeed = "normal"
-	pconf.RPICameraTextOverlay = "%Y-%m-%d %H:%M:%S - MediaMTX"
-	pconf.RPICameraCodec = "auto"
-	pconf.RPICameraIDRPeriod = 60
-	pconf.RPICameraBitrate = 5000000
-	pconf.RPICameraH264Profile = "auto"
-	pconf.RPICameraH264Level = "4.1"
-	pconf.RPICameraMJPEGQuality = 60
+//	pconf.RPICameraWidth = 1920
+//	pconf.RPICameraHeight = 1080
+//	pconf.RPICameraContrast = 1
+//	pconf.RPICameraSaturation = 1
+//	pconf.RPICameraSharpness = 1
+//	pconf.RPICameraExposure = "normal"
+//	pconf.RPICameraAWB = "auto"
+//	pconf.RPICameraAWBGains = []float64{0, 0}
+//	pconf.RPICameraDenoise = "off"
+//	pconf.RPICameraMetering = "centre"
+//	pconf.RPICameraFPS = 30
+//	pconf.RPICameraAfMode = "continuous"
+//	pconf.RPICameraAfRange = "normal"
+//	pconf.RPICameraAfSpeed = "normal"
+//	pconf.RPICameraTextOverlay = "%Y-%m-%d %H:%M:%S - MediaMTX"
+//	pconf.RPICameraCodec = "auto"
+//	pconf.RPICameraIDRPeriod = 60
+//	pconf.RPICameraBitrate = 5000000
+//	pconf.RPICameraH264Profile = "auto"
+//	pconf.RPICameraH264Level = "4.1"
+//	pconf.RPICameraMJPEGQuality = 60
 
 	// Hooks
 	pconf.RunOnDemandStartTimeout = 10 * Duration(time.Second)
@@ -483,41 +483,41 @@ func (pconf *Path) logDeprecations(l logger.Writer) {
 		l.Log(logger.Warn, "parameter 'sourceAnyPortEnable' is deprecated and has been replaced with 'rtspAnyPort'")
 	}
 
-	if pconf.RPICameraProfile != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraProfile' is deprecated"+
-			" and has been replaced with 'rpiCameraHardwareH264Profile'")
-	}
+//	if pconf.RPICameraProfile != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraProfile' is deprecated"+
+//			" and has been replaced with 'rpiCameraHardwareH264Profile'")
+//	}
+//
+//	if pconf.RPICameraLevel != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraLevel' is deprecated"+
+//			" and has been replaced with 'rpiCameraHardwareH264Level'")
+//	}
+//
+//	if pconf.RPICameraHardwareH264Profile != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraHardwareH264Profile' is deprecated"+
+//			" and has been replaced with 'rpiCameraH264Profile'")
+//	}
+//
+//	if pconf.RPICameraHardwareH264Level != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraHardwareH264Level' is deprecated"+
+//			" and has been replaced with 'rpiCameraH264Level'")
+//	}
+//
+//	if pconf.RPICameraSoftwareH264Profile != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraSoftwareH264Profile' is deprecated"+
+//			" and has been replaced with 'rpiCameraH264Profile'")
+//	}
+//
+//	if pconf.RPICameraSoftwareH264Level != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraSoftwareH264Level' is deprecated"+
+//			" and has been replaced with 'rpiCameraH264Level'")
+//	}
+//
+//	if pconf.RPICameraJPEGQuality != nil {
+//		l.Log(logger.Warn, "parameter 'rpiCameraJPEGQuality' is deprecated"+
+//			" and has been replaced with 'rpiCameraMJPEGQuality'")
+//	}
 
-	if pconf.RPICameraLevel != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraLevel' is deprecated"+
-			" and has been replaced with 'rpiCameraHardwareH264Level'")
-	}
-
-	if pconf.RPICameraHardwareH264Profile != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraHardwareH264Profile' is deprecated"+
-			" and has been replaced with 'rpiCameraH264Profile'")
-	}
-
-	if pconf.RPICameraHardwareH264Level != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraHardwareH264Level' is deprecated"+
-			" and has been replaced with 'rpiCameraH264Level'")
-	}
-
-	if pconf.RPICameraSoftwareH264Profile != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraSoftwareH264Profile' is deprecated"+
-			" and has been replaced with 'rpiCameraH264Profile'")
-	}
-
-	if pconf.RPICameraSoftwareH264Level != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraSoftwareH264Level' is deprecated"+
-			" and has been replaced with 'rpiCameraH264Level'")
-	}
-
-	if pconf.RPICameraJPEGQuality != nil {
-		l.Log(logger.Warn, "parameter 'rpiCameraJPEGQuality' is deprecated"+
-			" and has been replaced with 'rpiCameraMJPEGQuality'")
-	}
-
 	if pconf.RunOnReady != nil {
 		l.Log(logger.Warn, "parameter 'runOnReady' is deprecated and has been replaced with 'runOnAvailable'")
 	}
@@ -630,120 +630,120 @@ func (pconf *Path) validateShared(conf *Conf) error {
 		}
 	}
 
-	// Raspberry Pi Camera source
+//	// Raspberry Pi Camera source
+//
+//	if pconf.RPICameraWidth == 0 {
+//		return fmt.Errorf("invalid 'rpiCameraWidth' value")
+//	}
+//
+//	if pconf.RPICameraHeight == 0 {
+//		return fmt.Errorf("invalid 'rpiCameraHeight' value")
+//	}
+//
+//	switch pconf.RPICameraExposure {
+//	case "normal", "short", "long", "custom":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraExposure' value")
+//	}
+//
+//	switch pconf.RPICameraAWB {
+//	case "auto", "incandescent", "tungsten", "fluorescent", "indoor", "daylight", "cloudy", "custom":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraAWB' value")
+//	}
+//
+//	if len(pconf.RPICameraAWBGains) != 2 {
+//		return fmt.Errorf("invalid 'rpiCameraAWBGains' value")
+//	}
+//
+//	switch pconf.RPICameraDenoise {
+//	case "off", "cdn_off", "cdn_fast", "cdn_hq":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraDenoise' value")
+//	}
+//
+//	switch pconf.RPICameraMetering {
+//	case "centre", "spot", "matrix", "custom":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraMetering' value")
+//	}
+//
+//	switch pconf.RPICameraAfMode {
+//	case "auto", "manual", "continuous":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraAfMode' value")
+//	}
+//
+//	switch pconf.RPICameraAfRange {
+//	case "normal", "macro", "full":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraAfRange' value")
+//	}
+//
+//	switch pconf.RPICameraAfSpeed {
+//	case "normal", "fast":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraAfSpeed' value")
+//	}
+//
+//	switch pconf.RPICameraCodec {
+//	case "auto", "hardwareH264", "softwareH264", "mjpeg":
+//	default:
+//		return fmt.Errorf("supported codecs for a RPI Camera stream are auto, hardwareH264, softwareH264, mjpeg")
+//	}
+//
+//	switch pconf.RPICameraH264Profile {
+//	case "auto", "baseline", "main", "high":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraH264Profile' value")
+//	}
+//
+//	switch pconf.RPICameraH264Level {
+//	case "4.0", "4.1", "4.2":
+//	default:
+//		return fmt.Errorf("invalid 'rpiCameraH264Level' value")
+//	}
+//
+//	profile := pconf.RPICameraProfile
+//	if profile == nil {
+//		profile = pconf.RPICameraHardwareH264Profile
+//	}
+//	if profile != nil {
+//		switch *profile {
+//		case "baseline", "main", "high":
+//		default:
+//			return fmt.Errorf("invalid 'rpiCameraHardwareH264Profile' value")
+//		}
+//	}
+//
+//	level := pconf.RPICameraLevel
+//	if level == nil {
+//		level = pconf.RPICameraHardwareH264Level
+//	}
+//	if level != nil {
+//		switch *level {
+//		case "4.0", "4.1", "4.2":
+//		default:
+//			return fmt.Errorf("invalid 'rpiCameraHardwareH264Level' value")
+//		}
+//	}
+//
+//	if pconf.RPICameraSoftwareH264Profile != nil {
+//		switch *pconf.RPICameraSoftwareH264Profile {
+//		case "baseline", "main", "high":
+//		default:
+//			return fmt.Errorf("invalid 'rpiCameraSoftwareH264Profile' value")
+//		}
+//	}
+//
+//	if pconf.RPICameraSoftwareH264Level != nil {
+//		switch *pconf.RPICameraSoftwareH264Level {
+//		case "4.0", "4.1", "4.2":
+//		default:
+//			return fmt.Errorf("invalid 'rpiCameraSoftwareH264Level' value")
+//		}
+//	}
 
-	if pconf.RPICameraWidth == 0 {
-		return fmt.Errorf("invalid 'rpiCameraWidth' value")
-	}
-
-	if pconf.RPICameraHeight == 0 {
-		return fmt.Errorf("invalid 'rpiCameraHeight' value")
-	}
-
-	switch pconf.RPICameraExposure {
-	case "normal", "short", "long", "custom":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraExposure' value")
-	}
-
-	switch pconf.RPICameraAWB {
-	case "auto", "incandescent", "tungsten", "fluorescent", "indoor", "daylight", "cloudy", "custom":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraAWB' value")
-	}
-
-	if len(pconf.RPICameraAWBGains) != 2 {
-		return fmt.Errorf("invalid 'rpiCameraAWBGains' value")
-	}
-
-	switch pconf.RPICameraDenoise {
-	case "off", "cdn_off", "cdn_fast", "cdn_hq":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraDenoise' value")
-	}
-
-	switch pconf.RPICameraMetering {
-	case "centre", "spot", "matrix", "custom":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraMetering' value")
-	}
-
-	switch pconf.RPICameraAfMode {
-	case "auto", "manual", "continuous":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraAfMode' value")
-	}
-
-	switch pconf.RPICameraAfRange {
-	case "normal", "macro", "full":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraAfRange' value")
-	}
-
-	switch pconf.RPICameraAfSpeed {
-	case "normal", "fast":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraAfSpeed' value")
-	}
-
-	switch pconf.RPICameraCodec {
-	case "auto", "hardwareH264", "softwareH264", "mjpeg":
-	default:
-		return fmt.Errorf("supported codecs for a RPI Camera stream are auto, hardwareH264, softwareH264, mjpeg")
-	}
-
-	switch pconf.RPICameraH264Profile {
-	case "auto", "baseline", "main", "high":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraH264Profile' value")
-	}
-
-	switch pconf.RPICameraH264Level {
-	case "4.0", "4.1", "4.2":
-	default:
-		return fmt.Errorf("invalid 'rpiCameraH264Level' value")
-	}
-
-	profile := pconf.RPICameraProfile
-	if profile == nil {
-		profile = pconf.RPICameraHardwareH264Profile
-	}
-	if profile != nil {
-		switch *profile {
-		case "baseline", "main", "high":
-		default:
-			return fmt.Errorf("invalid 'rpiCameraHardwareH264Profile' value")
-		}
-	}
-
-	level := pconf.RPICameraLevel
-	if level == nil {
-		level = pconf.RPICameraHardwareH264Level
-	}
-	if level != nil {
-		switch *level {
-		case "4.0", "4.1", "4.2":
-		default:
-			return fmt.Errorf("invalid 'rpiCameraHardwareH264Level' value")
-		}
-	}
-
-	if pconf.RPICameraSoftwareH264Profile != nil {
-		switch *pconf.RPICameraSoftwareH264Profile {
-		case "baseline", "main", "high":
-		default:
-			return fmt.Errorf("invalid 'rpiCameraSoftwareH264Profile' value")
-		}
-	}
-
-	if pconf.RPICameraSoftwareH264Level != nil {
-		switch *pconf.RPICameraSoftwareH264Level {
-		case "4.0", "4.1", "4.2":
-		default:
-			return fmt.Errorf("invalid 'rpiCameraSoftwareH264Level' value")
-		}
-	}
-
 	// Source-dependent checks
 
 	switch {
@@ -809,7 +809,7 @@ func (pconf *Path) validateShared(conf *Conf) error {
 
 	case pconf.Source == "redirect":
 
-	case pconf.Source == "rpiCamera":
+//	case pconf.Source == "rpiCamera":
 
 	default:
 		return fmt.Errorf("'source': unsupported source type")
@@ -933,20 +933,20 @@ func (pconf *Path) validate(
 		pconf.RTSPAnyPort = *pconf.SourceAnyPortEnable
 	}
 
-	// Raspberry Pi Camera source
-
-	if pconf.RPICameraProfile != nil {
-		pconf.RPICameraHardwareH264Profile = pconf.RPICameraProfile
-	}
-
-	if pconf.RPICameraLevel != nil {
-		pconf.RPICameraHardwareH264Level = pconf.RPICameraLevel
-	}
-
-	if pconf.RPICameraJPEGQuality != nil {
-		pconf.RPICameraMJPEGQuality = *pconf.RPICameraJPEGQuality
-	}
-
+//	// Raspberry Pi Camera source
+//
+//	if pconf.RPICameraProfile != nil {
+//		pconf.RPICameraHardwareH264Profile = pconf.RPICameraProfile
+//	}
+//
+//	if pconf.RPICameraLevel != nil {
+//		pconf.RPICameraHardwareH264Level = pconf.RPICameraLevel
+//	}
+//
+//	if pconf.RPICameraJPEGQuality != nil {
+//		pconf.RPICameraMJPEGQuality = *pconf.RPICameraJPEGQuality
+//	}
+//
 	// Authentication (deprecated)
 
 	internalAuth := conf.AuthMethod == AuthMethodInternal
@@ -1023,64 +1023,64 @@ func (pconf *Path) validate(
 			return fmt.Errorf("source redirect must be filled")
 		}
 
-	case pconf.Source == "rpiCamera":
-		if pconf.RPICameraCodec == "mjpeg" ||
-			(pconf.RPICameraSecondary && pconf.RPICameraCodec == "auto") {
-			if pconf.RPICameraWidth >= 2048 || (pconf.RPICameraWidth%8) != 0 {
-				return fmt.Errorf("'rpiCameraWidth' must be a multiple of 8 and less than 2048 when using MJPEG")
-			}
-
-			if pconf.RPICameraHeight >= 2048 || (pconf.RPICameraHeight%8) != 0 {
-				return fmt.Errorf("'rpiCameraHeight' must be a multiple of 8 and less than 2048 when using MJPEG")
-			}
-		}
-
-		if !pconf.RPICameraSecondary {
-			for otherName, otherPath := range conf.Paths {
-				if otherPath != pconf &&
-					otherPath != nil &&
-					otherPath.Source == "rpiCamera" &&
-					otherPath.RPICameraCamID == pconf.RPICameraCamID &&
-					!otherPath.RPICameraSecondary {
-					return fmt.Errorf("'rpiCamera' with same camera ID %d is used as source in two paths, '%s' and '%s'",
-						pconf.RPICameraCamID, name, otherName)
-				}
-			}
-		} else {
-			var primaryName string
-			var primary *Path
-
-			for otherPathName, otherPath := range conf.Paths {
-				if otherPath != pconf &&
-					otherPath != nil &&
-					otherPath.Source == "rpiCamera" &&
-					otherPath.RPICameraCamID == pconf.RPICameraCamID &&
-					!otherPath.RPICameraSecondary {
-					primaryName = otherPathName
-					primary = otherPath
-					break
-				}
-			}
-
-			if primary == nil {
-				return fmt.Errorf("cannot find a primary RPI Camera stream to associate with the secondary stream")
-			}
-
-			if primary.RPICameraSecondaryWidth != 0 {
-				return fmt.Errorf("a primary RPI Camera stream is associated with multiple secondary streams")
-			}
-
-			pconf.RPICameraPrimaryName = primaryName
-			primary.RPICameraSecondaryWidth = pconf.RPICameraWidth
-			primary.RPICameraSecondaryHeight = pconf.RPICameraHeight
-			primary.RPICameraSecondaryFPS = pconf.RPICameraFPS
-			primary.RPICameraSecondaryMJPEGQuality = pconf.RPICameraMJPEGQuality
-			primary.RPICameraSecondaryCodec = pconf.RPICameraCodec
-			primary.RPICameraSecondaryIDRPeriod = pconf.RPICameraIDRPeriod
-			primary.RPICameraSecondaryBitrate = pconf.RPICameraBitrate
-			primary.RPICameraSecondaryH264Profile = pconf.RPICameraH264Profile
-			primary.RPICameraSecondaryH264Level = pconf.RPICameraH264Level
-		}
+//	case pconf.Source == "rpiCamera":
+//		if pconf.RPICameraCodec == "mjpeg" ||
+//			(pconf.RPICameraSecondary && pconf.RPICameraCodec == "auto") {
+//			if pconf.RPICameraWidth >= 2048 || (pconf.RPICameraWidth%8) != 0 {
+//				return fmt.Errorf("'rpiCameraWidth' must be a multiple of 8 and less than 2048 when using MJPEG")
+//			}
+//
+//			if pconf.RPICameraHeight >= 2048 || (pconf.RPICameraHeight%8) != 0 {
+//				return fmt.Errorf("'rpiCameraHeight' must be a multiple of 8 and less than 2048 when using MJPEG")
+//			}
+//		}
+//
+//		if !pconf.RPICameraSecondary {
+//			for otherName, otherPath := range conf.Paths {
+//				if otherPath != pconf &&
+//					otherPath != nil &&
+//					otherPath.Source == "rpiCamera" &&
+//					otherPath.RPICameraCamID == pconf.RPICameraCamID &&
+//					!otherPath.RPICameraSecondary {
+//					return fmt.Errorf("'rpiCamera' with same camera ID %d is used as source in two paths, '%s' and '%s'",
+//						pconf.RPICameraCamID, name, otherName)
+//				}
+//			}
+//		} else {
+//			var primaryName string
+//			var primary *Path
+//
+//			for otherPathName, otherPath := range conf.Paths {
+//				if otherPath != pconf &&
+//					otherPath != nil &&
+//					otherPath.Source == "rpiCamera" &&
+//					otherPath.RPICameraCamID == pconf.RPICameraCamID &&
+//					!otherPath.RPICameraSecondary {
+//					primaryName = otherPathName
+//					primary = otherPath
+//					break
+//				}
+//			}
+//
+//			if primary == nil {
+//				return fmt.Errorf("cannot find a primary RPI Camera stream to associate with the secondary stream")
+//			}
+//
+//			if primary.RPICameraSecondaryWidth != 0 {
+//				return fmt.Errorf("a primary RPI Camera stream is associated with multiple secondary streams")
+//			}
+//
+//			pconf.RPICameraPrimaryName = primaryName
+//			primary.RPICameraSecondaryWidth = pconf.RPICameraWidth
+//			primary.RPICameraSecondaryHeight = pconf.RPICameraHeight
+//			primary.RPICameraSecondaryFPS = pconf.RPICameraFPS
+//			primary.RPICameraSecondaryMJPEGQuality = pconf.RPICameraMJPEGQuality
+//			primary.RPICameraSecondaryCodec = pconf.RPICameraCodec
+//			primary.RPICameraSecondaryIDRPeriod = pconf.RPICameraIDRPeriod
+//			primary.RPICameraSecondaryBitrate = pconf.RPICameraBitrate
+//			primary.RPICameraSecondaryH264Profile = pconf.RPICameraH264Profile
+//			primary.RPICameraSecondaryH264Level = pconf.RPICameraH264Level
+//		}
 	}
 
 	// Common configuration errors
