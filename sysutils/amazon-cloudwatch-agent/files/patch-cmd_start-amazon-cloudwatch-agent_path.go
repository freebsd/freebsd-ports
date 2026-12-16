--- cmd/start-amazon-cloudwatch-agent/path.go.orig	1979-11-29 23:00:00 UTC
+++ cmd/start-amazon-cloudwatch-agent/path.go
@@ -31,7 +31,7 @@ func startAgent(writer io.WriteCloser) error {
 			"-envconfig", paths.EnvConfigPath,
 		}
 		execArgs = append(execArgs, config.GetOTELConfigArgs(paths.CONFIG_DIR_IN_CONTAINER)...)
-		execArgs = append(execArgs, "-pidfile", paths.AgentDir+"/var/amazon-cloudwatch-agent.pid")
+		execArgs = append(execArgs, "-pidfile", paths.AgentPidFilePath)
 		if err := syscall.Exec(paths.AgentBinaryPath, execArgs, os.Environ()); err != nil {
 			return fmt.Errorf("error exec as agent binary: %w", err)
 		}
@@ -72,7 +72,7 @@ func startAgent(writer io.WriteCloser) error {
 		"-envconfig", paths.EnvConfigPath,
 	}
 	agentCmd = append(agentCmd, config.GetOTELConfigArgs(paths.ConfigDirPath)...)
-	agentCmd = append(agentCmd, "-pidfile", paths.AgentDir+"/var/amazon-cloudwatch-agent.pid")
+	agentCmd = append(agentCmd, "-pidfile", paths.AgentPidFilePath)
 	if err = syscall.Exec(name, agentCmd, os.Environ()); err != nil {
 		// log file is closed, so use fmt here
 		fmt.Printf("E! Exec failed: %v \n", err)
