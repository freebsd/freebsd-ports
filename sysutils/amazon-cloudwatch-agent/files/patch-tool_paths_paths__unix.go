--- tool/paths/paths_unix.go.orig	1979-11-29 23:00:00 UTC
+++ tool/paths/paths_unix.go
@@ -10,6 +10,10 @@ const (
 
 const (
 	AgentDir             = "/opt/aws/amazon-cloudwatch-agent"
+	agentBinDir          = "/opt/aws/amazon-cloudwatch-agent/bin"
+	agentEtcDir          = "/opt/aws/amazon-cloudwatch-agent/etc"
+	agentLogsDir         = "/opt/aws/amazon-cloudwatch-agent/logs"
+	AgentPidFilePath     = "/opt/aws/amazon-cloudwatch-agent/var/amazon-cloudwatch-agent.pid"
 	BinaryDir            = "bin"
 	ConfigDir            = "amazon-cloudwatch-agent.d"
 	TranslatorBinaryName = "config-translator"
@@ -21,15 +25,15 @@ func init() {
 )
 
 func init() {
-	JsonConfigPath = filepath.Join(AgentDir, "etc", JSON)
-	ConfigDirPath = filepath.Join(AgentDir, "etc", ConfigDir)
-	EnvConfigPath = filepath.Join(AgentDir, "etc", ENV)
-	TomlConfigPath = filepath.Join(AgentDir, "etc", TOML)
-	CommonConfigPath = filepath.Join(AgentDir, "etc", COMMON_CONFIG)
-	YamlConfigPath = filepath.Join(AgentDir, "etc", YAML)
-	AgentLogFilePath = filepath.Join(AgentDir, "logs", AGENT_LOG_FILE)
-	TranslatorBinaryPath = filepath.Join(AgentDir, "bin", TranslatorBinaryName)
-	AgentBinaryPath = filepath.Join(AgentDir, "bin", AgentBinaryName)
-	JMXJarPath = filepath.Join(AgentDir, "bin", JMXJarName)
-	OIDCTokenPath = filepath.Join(AgentDir, "etc", OIDCToken)
+	JsonConfigPath = filepath.Join(agentEtcDir, JSON)
+	ConfigDirPath = filepath.Join(agentEtcDir, ConfigDir)
+	EnvConfigPath = filepath.Join(agentEtcDir, ENV)
+	TomlConfigPath = filepath.Join(agentEtcDir, TOML)
+	CommonConfigPath = filepath.Join(agentEtcDir, COMMON_CONFIG)
+	YamlConfigPath = filepath.Join(agentEtcDir, YAML)
+	AgentLogFilePath = filepath.Join(agentLogsDir, AGENT_LOG_FILE)
+	TranslatorBinaryPath = filepath.Join(agentBinDir, TranslatorBinaryName)
+	AgentBinaryPath = filepath.Join(agentBinDir, AgentBinaryName)
+	JMXJarPath = filepath.Join(agentBinDir, JMXJarName)
+	OIDCTokenPath = filepath.Join(agentEtcDir, OIDCToken)
 }
