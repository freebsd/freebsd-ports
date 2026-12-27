--- act/container/docker_run.go.orig	2026-12-05 10:36:58 UTC
+++ act/container/docker_run.go
@@ -416,6 +416,7 @@ type containerReference struct {
	input      *NewContainerInput
	pullPolicy string
	daemonOS   string
+	imageOS    string // a daemon can run images of other systems, e.g. FreeBSD's Podman
	UID        int
	GID        int
	// attachDone is closed by the attach() streaming goroutine once it has
@@ -765,6 +766,15 @@ func (cr *containerReference) create(capAdd, capDrop [
			return err
		}

+		if cr.imageOS = cr.inspectImageOS(ctx, platform); cr.imageOS != "" {
+			config.Env = slices.Clone(config.Env)
+			for i, env := range config.Env {
+				if strings.HasPrefix(env, "RUNNER_OS=") {
+					config.Env[i] = "RUNNER_OS=" + goOsToActionOs(cr.imageOS)
+				}
+			}
+		}
+
		hostConfig := &container.HostConfig{
			CapAdd:       capAdd,
			CapDrop:      capDrop,
@@ -814,6 +824,27 @@ func (cr *containerReference) create(capAdd, capDrop [
		cr.id = resp.ID
		return nil
	}
+}
+
+func (cr *containerReference) inspectImageOS(ctx context.Context, platform *specs.Platform) string {
+	var options []client.ImageInspectOption
+	if platform != nil && !versions.LessThan(cr.cli.ClientVersion(), "1.49") {
+		options = append(options, client.ImageInspectWithPlatform(platform))
+	}
+	image, err := cr.cli.ImageInspect(ctx, cr.input.Image, options...)
+	if err != nil {
+		common.Logger(ctx).Debugf("failed to inspect image %s for its OS: %v", cr.input.Image, err)
+		return ""
+	}
+	return image.Os
+}
+
+func (cr *containerReference) GetRunnerContext(ctx context.Context) map[string]any {
+	runnerContext := cr.LinuxContainerEnvironmentExtensions.GetRunnerContext(ctx)
+	if cr.imageOS != "" {
+		runnerContext["os"] = goOsToActionOs(cr.imageOS)
+	}
+	return runnerContext
 }

 func (cr *containerReference) containerPlatform(ctx context.Context) (*specs.Platform, error) {
