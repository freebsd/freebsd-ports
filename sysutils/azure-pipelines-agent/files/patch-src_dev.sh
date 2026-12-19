--- src/dev.sh.orig	2026-11-30 16:21:49 UTC
+++ src/dev.sh
@@ -75,10 +75,6 @@ restore_dotnet_install_script() {
 
     DOTNET_INSTALL_SCRIPT_NAME="dotnet-install.${ext}"
     DOTNET_INSTALL_SCRIPT_PATH="./Misc/${DOTNET_INSTALL_SCRIPT_NAME}"
-
-    if [[ ! -e "${DOTNET_INSTALL_SCRIPT_PATH}" ]]; then
-        curl -sSL "https://builds.dotnet.microsoft.com/dotnet/scripts/v1/${DOTNET_INSTALL_SCRIPT_NAME}" -o "${DOTNET_INSTALL_SCRIPT_PATH}"
-    fi
 }
 
 function restore_sdk_and_runtime() {
@@ -101,12 +97,6 @@ function restore_sdk_and_runtime() {
 
         printf "\nInstalling Runtime...\n"
         powershell -NoLogo -Sta -NoProfile -NonInteractive -ExecutionPolicy Unrestricted -Command "& \"${DOTNET_INSTALL_SCRIPT_PATH}\" -Runtime dotnet -Version ${DOTNET_RUNTIME_VERSION} -InstallDir \"${dotnet_windows_dir}\" -Architecture ${architecture} -SkipNonVersionedFiles -NoPath; exit \$LastExitCode;" || checkRC "${DOTNET_INSTALL_SCRIPT_NAME} (Runtime)"
-    else
-        printf "\nInstalling SDK...\n"
-        bash "${DOTNET_INSTALL_SCRIPT_PATH}" --version "${DOTNET_SDK_VERSION}" --install-dir "${DOTNET_DIR}" --no-path || checkRC "${DOTNET_INSTALL_SCRIPT_NAME} (SDK)"
-
-        printf "\nInstalling Runtime...\n"
-        bash "${DOTNET_INSTALL_SCRIPT_PATH}" --runtime dotnet --version "${DOTNET_RUNTIME_VERSION}" --install-dir "${DOTNET_DIR}" --skip-non-versioned-files --no-path || checkRC "${DOTNET_INSTALL_SCRIPT_NAME} (Runtime)"
     fi
 }
 
@@ -500,7 +490,7 @@ fi
     RUNTIME_ID=$DETECTED_RUNTIME_ID
 fi
 
-_VALID_RIDS='linux-x64:linux-arm:linux-arm64:linux-musl-x64:linux-musl-arm64:freebsd-x64:osx-x64:osx-arm64:win-x64:win-x86:win-arm64'
+_VALID_RIDS='linux-x64:linux-arm:linux-arm64:linux-musl-x64:linux-musl-arm64:freebsd-x64:freebsd.14-x64:freebsd.15-x64:freebsd.16-x64:freebsd.14-arm64:freebsd.15-arm64:freebsd.16-arm64:freebsd.14-ppc64le:freebsd.15-ppc64le:freebsd.16-ppc64le:osx-x64:osx-arm64:win-x64:win-x86:win-arm64'
 if [[ ":$_VALID_RIDS:" != *:$RUNTIME_ID:* ]]; then
     failed "must specify a valid target runtime ID (one of: $_VALID_RIDS)"
 fi
