--- autorespond.c.orig	2025-03-12 19:58:45 UTC
+++ autorespond.c
@@ -335,8 +335,12 @@
 
 		switch( *ptr )
 		{
+		case '\0' :
+			break;
 		case ' ' :
 		case '\t' : /* header continued */
+			if ( act_header == (headers *)NULL )
+				break;
 			len = strlen( ptr ) + strlen(act_header->content);
 			act_header->content = safe_realloc( act_header->content, len + 1 );
 			strncat( act_header->content, ptr, len );
@@ -353,7 +357,7 @@
 
 			act_header->next = (headers *)NULL;
 
-			while( *ptr != ' ' && *ptr != '\t' )
+			while( *ptr != ' ' && *ptr != '\t' && *ptr != '\0' )
 				ptr++;
 
 			/* strip a possible : */
@@ -555,7 +559,6 @@
 FILE * f;
 unsigned int message_handling = DEFAULT_MH;
 char buffer[256];
-char buffer2[256];
 char *content_boundary;
 char *rpath = DEFAULT_FROM;
 char *TheUser;
@@ -602,8 +605,9 @@
 		rpath = "";
 	if ( *rpath == '$' )
 	{
-		sprintf(buffer2, "%s@%s", TheUser, TheDomain);
-		rpath = buffer2;
+		size_t len = strlen(TheUser) + strlen(TheDomain) + 2;
+		rpath = safe_malloc( len );
+		snprintf( rpath, len, "%s@%s", TheUser, TheDomain );
 	}
 
 	timer = time(NULL);
