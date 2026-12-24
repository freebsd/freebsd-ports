commit 7f90e65a2b6a25b1d0f38eb03daca2e440a2de4d
Author: Matthew D. Fuller <fullermd@over-yonder.net>
Date:   Fri Dec 4 19:22:13 2026 -0600

    Don't fetch the rwhich database from external package repositories.
    
    This isn't needed for pulling in externally-built dependancies, and
    downloading and processing it is quite expensive.

--- src/share/poudriere/common.sh.orig	2026-04-26 12:37:26 UTC
+++ src/share/poudriere/common.sh
@@ -4786,6 +4786,7 @@ download_from_repo() {
 
 	Poudriere: {
 		url: ${packagesite},
+		rwhich_database: no,
 		mirror_type: $(if [ "${packagesite#pkg+}" = "${packagesite}" ]; then echo "none"; else echo "srv"; fi)
 	}
 	EOF
