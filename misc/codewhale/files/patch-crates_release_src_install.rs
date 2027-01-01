--- crates/release/src/install.rs.orig	2026-12-30 00:00:00 UTC
+++ crates/release/src/install.rs	2027-01-01 12:00:00 UTC
@@ -221,6 +221,7 @@
         let system_prefix = [
             "/usr/bin",
             "/usr/sbin",
+            "%%PREFIX%%/bin",
             "/bin",
             "/sbin",
             "/nix/store",
@@ -270,7 +271,7 @@
             Self::Scoop => "scoop update codewhale",
             Self::WinGet => "winget upgrade --id HunterBown.CodeWhale",
             Self::DesktopApp => DESKTOP_APP_UPDATE,
-            Self::System => "the package manager that installed it",
+            Self::System => "pkg upgrade %%PKGBASE%%",
             Self::ReadOnly => "the installer, into a folder you own",
             Self::WindowsInstaller | Self::Binary => "codewhale update",
         }
@@ -290,7 +291,7 @@
             Self::Scoop => "scoop uninstall codewhale",
             Self::WinGet => "winget uninstall --id HunterBown.CodeWhale",
             Self::DesktopApp => "remove the Codewhale app; this Engine is part of it",
-            Self::System => "remove it with the package manager that installed it",
+            Self::System => "pkg delete %%PKGBASE%%",
             Self::ReadOnly => "remove it as the account that owns its folder",
             Self::WindowsInstaller => "Settings > Apps > CodeWhale > Uninstall",
             Self::Binary => "codewhale uninstall --yes",
