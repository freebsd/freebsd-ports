--- sentinel.c.orig	2003-10-26 23:03:32 UTC
+++ sentinel.c
@@ -20,7 +20,7 @@
 #include <netdb.h>
 #include <signal.h>
 #include <libmilter/mfapi.h>
-#include <pcreposix.h>
+#include <pcre2posix.h>
 
 #define SMF_VERSION	"1.7b"
 
@@ -248,6 +248,7 @@ sfsistat mlfi_abort(SMFICTX*);
 sfsistat mlfi_eom(SMFICTX*);
 sfsistat mlfi_close(SMFICTX*);
 sfsistat mlfi_abort(SMFICTX*);
+sfsistat mlfi_cleanup(SMFICTX*, sfsistat);
 void mlfi_log(SMFMESSAGE*);
 
 void smfUSR1handler(int);
@@ -310,7 +311,7 @@ void smfError(int code, const char *fmt, ...) {
     vsnprintf(ErrBuf, sizeof(ErrBuf), fmt, ap);
     va_end(ap);
     if (runDaemon)
-	syslog(LOG_ERR, ErrBuf);
+	syslog(LOG_ERR, "%s", ErrBuf);
     else
 	fprintf(stderr, "%s\n", ErrBuf);
     if (code > 0)
@@ -345,7 +346,7 @@ void smfPrintDebug(int debug, char *dbuf, const char *
 		fflush(stdout);
 	}
 	else
-	    syslog(LOG_DEBUG, dbuf + 32);
+	    syslog(LOG_DEBUG, "%s", dbuf + 32);
     }
 }
 
@@ -421,7 +422,7 @@ void smfFlushLog(SMFMESSAGE *message) {
 	    if (message->queueID)
 		syslog(LOG_INFO, "%s: %s", message->queueID, message->log);
 	    else
-		syslog(LOG_INFO, message->log);
+		syslog(LOG_INFO, "%s", message->log);
 	}
 	free(message->log);
 	message->log = NULL;
@@ -799,20 +800,20 @@ int smfParseConfig(char* cfile, int ndx) {
     smfMimeType_list[ndx] = NULL;
     smfBody_list[ndx] = NULL;
     if (globalQuarantineDir) {
-	free(globalQuarantineDir);
-	globalQuarantineDir = NULL;
+	    free(globalQuarantineDir);
+	    globalQuarantineDir = NULL;
     }
     if (!(buf = (char*) malloc(MAX_STRING_SIZE + 1))) {
-	smfError(0, "smfconfig: memory exhausted");
-	return -1;
+	    smfError(0, "smfconfig: memory exhausted");
+	    return -1;
     }
     if (!(fp = fopen(cfile, "r"))) {
-	smfError(0, "smfconfig: config file %s is inaccessible.", cfile);
-	return -1;
+	    smfError(0, "smfconfig: config file %s is inaccessible.", cfile);
+	    return -1;
     }
     if (!(config = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
-	smfError(0, "smfconfig: memory exhausted");
-	return -1;
+	    smfError(0, "smfconfig: memory exhausted");
+	    return -1;
     }
     config->fp = fp;
     config->name = strdup(cfile);
@@ -820,307 +821,307 @@ int smfParseConfig(char* cfile, int ndx) {
     config->next = NULL;
     /* first pass, just get all actions and collect names for further links */
     while (config) {
-	if (fgets(buf, MAX_STRING_SIZE, config->fp))
-	    config->str_num++;
-	else {
-	    free(config->name);
-	    if (config->fp != fp)
-		fclose(config->fp);
-	    config_prev = config;
-	    config = config->next;
-	    free(config_prev);
-	    continue;
-	}
-	p = buf;
-	for (i = 0; *(buf + i); i++) {
-	    if (*(buf + i) == '\n')
-		*(buf + i) = 0;
-	    if (p == (buf + i) && (*(buf + i) == '\t' || *(buf + i) == ' '))
-		p++; /* skip all spaces in a front */
-	}
-	if (*p == '#') continue; /* skip comments */
-	if ((*buf)) {
-	    if (!strncmp(p, INCLUDE_DIRECTIVE, sizeof(INCLUDE_DIRECTIVE) - 1)) {
-		if ((p = strtok_r(p, " \t", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
-		    if (!(config_next = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
-			smfError(0, "smfconfig: memory exhausted");
-			return -1;
-		    }
-		    if (!(config_next->fp = fopen(p2, "r"))) {
-			smfError(0, "smfconfig: INCLUDE file %s is inaccessible (string %d in %s).", p2, config->str_num, config->name);
-			free(config_next);
-			return -1;
-		    }
-		    config_next->name = strdup(p2);
-		    config_next->str_num = 0;
-		    config_next->next = config;
-		    config = config_next;
+	    if (fgets(buf, MAX_STRING_SIZE, config->fp))
+		    config->str_num++;
+	    else {
+		    free(config->name);
+		    if (config->fp != fp)
+			    fclose(config->fp);
+		    config_prev = config;
+		    config = config->next;
+		    free(config_prev);
 		    continue;
-		} else {
-		    smfError(0, "smfconfig: incomplete INCLUDE directive (string %d in %s).", config->str_num, config->name);
-		    return -1;
-		}
 	    }
-	    for (i = 0; i < C_NUMBER; i++)
-		if (!strcasecmp(buf, chapter_list[i].name)) {
-		    chapter = chapter_list[i].type;
-		    break;
-		}
-	    if (i == C_NUMBER) {
-		switch (chapter) {
-		    case C_GLOBAL:
-			if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
-			    if (!strcmp(p, "tmp")) {
-				if (tmpDir)
-				    free(tmpDir);
-				tmpDir = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "log")) {
-				if (logFile)
-				    free(logFile);
-				logFile = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "debug")) {
-				if (debugFile)
-				    free(debugFile);
-				debugFile = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "quarantine")) {
-				if (globalQuarantineDir)
-				    free(globalQuarantineDir);
-				globalQuarantineDir = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "user")) {
-				if (setUser)
-				    free(setUser);
-				setUser = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "group")) {
-				if (setGroup)
-				    free(setGroup);
-				setGroup = strdup(p2);
-			    }
-			    else
-			    if (!strcmp(p, "max_nofiles")) {
-				max_nofiles = atoi(p2);
-				if (max_nofiles < 0) {
-				    smfError(0, "smfconfig: max_nofiles parameter must be positive (string %d in %s)", config->str_num, config->name);
+	    p = buf;
+	    for (i = 0; *(buf + i); i++) {
+		    if (*(buf + i) == '\n')
+			    *(buf + i) = 0;
+		    if (p == (buf + i) && (*(buf + i) == '\t' || *(buf + i) == ' '))
+			    p++; /* skip all spaces in a front */
+	    }
+	    if (*p == '#') continue; /* skip comments */
+	    if ((*buf)) {
+		    if (!strncmp(p, INCLUDE_DIRECTIVE, sizeof(INCLUDE_DIRECTIVE) - 1)) {
+			    if ((p = strtok_r(p, " \t", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
+				    if (!(config_next = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
+					    smfError(0, "smfconfig: memory exhausted");
+					    return -1;
+				    }
+				    if (!(config_next->fp = fopen(p2, "r"))) {
+					    smfError(0, "smfconfig: INCLUDE file %s is inaccessible (string %d in %s).", p2, config->str_num, config->name);
+					    free(config_next);
+					    return -1;
+				    }
+				    config_next->name = strdup(p2);
+				    config_next->str_num = 0;
+				    config_next->next = config;
+				    config = config_next;
+				    continue;
+			    } else {
+				    smfError(0, "smfconfig: incomplete INCLUDE directive (string %d in %s).", config->str_num, config->name);
 				    return -1;
-				}
-				if (getrlimit(RLIMIT_NOFILE, &rlp)) {
-				    smfError(0, "smfconfig: getrlimit() error (string %d in %s)", config->str_num, config->name);
-				    return -1;
-				}
-				if (max_nofiles > rlp.rlim_max) {
-				    smfError(0, "smfconfig: max_nofiles > OS limit (%d) (string %d in %s)", rlp.rlim_max, config->str_num, config->name);
-				    return -1;
-				}
 			    }
-			    else
-			    if (!strcmp(p, "max_soconn")) {
-				max_soconn = atoi(p2);
-				if (max_soconn < MI_SOMAXCONN) {
-				    smfError(0, "smfconfig: max_soconn parameter must be at least %d (string %d in %s)", MI_SOMAXCONN, config->str_num, config->name);
-				    return -1;
-				}
-			    }
-			    else
-			    if (!strcmp(p, "max_parse_txt")) {
-				max_parse_txt = atoi(p2);
-			    }
-			    else {
-				smfError(0, "smfconfig: unknown parameter %s (string %d in %s)", p, config->str_num, config->name);
-				return -1;
-			    }
-			}
-			else {
-			    smfError(0, "smfconfig: wrong parameter definition (string %d in %s)", config->str_num, config->name);
-			    return -1;
-			}
-			break;
-		    case C_HEADERS:
-			if (isalpha((int) *(p2 = buf)) &&
-			    (p = strtok_r(buf, ":", &lasts))) { /* new header */
-			    for (smfhl = smfHeader_list[ndx]; smfhl; smfhl = smfhl->next) {
-				if (!strcasecmp(smfhl->name, p)) {
-				    smfError(0, "smfconfig: duplicated header %s (string %d in %s)", p, config->str_num, config->name);
-				    return -1;
-				}
-			    }
-			    if (!(smfhl = (SMFHEADERLIST*) malloc(sizeof(SMFHEADERLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfhl->name = strdup(p);
-			    smfhl->entr = NULL;
-			    smfhl->next = smfHeader_list[ndx];
-			    smfHeader_list[ndx] = smfhl;
-			    if (!(p2 = strtok_r(NULL, "", &lasts)))
-				break;
-    			}
-			if (!(smfhl = smfHeader_list[ndx])) {
-			    smfError(0, "smfconfig: undefined header (string %d in %s)", config->str_num, config->name);
-			    return -1;
-			}
-			while (*p2 != '\0' && (*p2 == ' ' || *p2 == '\t')) p2++;
-			if ((p = strtok_r(p2, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern  = strtok_r(NULL, "", &lasts))) {
-			    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
-				!(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfe->name = strdup(p);
-			    if (smfAddPattern(smfe, pattern, config) == -1)
-				return -1;
-			    smfe->action = NULL;
-			    smfe->pos_event = NULL;
-			    smfe->neg_event = NULL;
-			    smfe->chapter = C_HEADERS;
-			    smfel->event = smfe;
-			    smfel->next = smfhl->entr;
-			    smfhl->entr = smfel;
-			}
-			break;
-		    case C_ATTACHMENTS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
-				!(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfe->name = strdup(p);
-			    if (smfAddPattern(smfe, pattern, config) == -1)
-				return -1;
-			    smfe->action = NULL;
-			    smfe->pos_event = NULL;
-			    smfe->neg_event = NULL;
-			    smfe->chapter = C_ATTACHMENTS;
-			    smfel->event = smfe;
-			    smfel->next = smfAttachment_list[ndx];
-			    smfAttachment_list[ndx] = smfel;
-			}
-			break;
-		    case C_MIMETYPES:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
-				!(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfe->name = strdup(p);
-			    if (smfAddPattern(smfe, pattern, config) == -1)
-				return -1;
-			    smfe->action = NULL;
-			    smfe->pos_event = NULL;
-			    smfe->neg_event = NULL;
-			    smfe->chapter = C_MIMETYPES;
-			    smfel->event = smfe;
-			    smfel->next = smfMimeType_list[ndx];
-			    smfMimeType_list[ndx] = smfel;
-			}
-			break;
-		    case C_HOSTS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
-				!(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfe->name = strdup(p);
-			    if (smfAddPattern(smfe, pattern, config) == -1)
-				return -1;
-			    smfe->action = NULL;
-			    smfe->pos_event = NULL;
-			    smfe->neg_event = NULL;
-			    smfe->chapter = C_HOSTS;
-			    smfel->event = smfe;
-			    smfel->next = smfHost_list[ndx];
-			    smfHost_list[ndx] = smfel;
-			}
-			break;
-		    case C_BODY:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
-				!(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    smfe->name = strdup(p);
-			    if (smfAddPattern(smfe, pattern, config) == -1)
-				return -1;
-			    smfe->action = NULL;
-			    smfe->pos_event = NULL;
-			    smfe->neg_event = NULL;
-			    smfe->chapter = C_BODY;
-			    smfel->event = smfe;
-			    smfel->next = smfBody_list[ndx];
-			    smfBody_list[ndx] = smfel;
-			}
-			break;
-		    case C_ACTIONS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, ":", &lasts))) {
-			    if (!(smfa = (SMFACTION*) malloc(sizeof(SMFACTION))) ||
-				!(smfal = (SMFACTIONLIST*) malloc(sizeof(SMFACTIONLIST)))) {
-				smfError(0, "smfconfig: memory exhausted");
-				return -1;
-			    }
-			    for (i = 0; actions[i]; i++)
-				if (!strcmp(p2, actions[i])) {
-				    smfa->name = strdup(p);
-				    smfa->opcode = actions_id[i];
+		    }
+		    for (i = 0; i < C_NUMBER; i++)
+			    if (!strcasecmp(buf, chapter_list[i].name)) {
+				    chapter = chapter_list[i].type;
 				    break;
-				}
-			    if (!actions[i]) {
-				smfError(0, "smfconfig: unknown action %s (string %d in %s)", p2, config->str_num, config->name);
-				return -1;
 			    }
-			    if ((p = strtok_r(NULL, "", &lasts)))
-				smfa->value = strdup(p);
-			    else
-				smfa->value = NULL;
-			    smfa->list = NULL;
-			    if (smfa->opcode == A_ACL && smfa->value)
-				if (smfAddACL(smfa, config) == -1)
-				    return -1;
-			    smfa->final = NULL;
-			    smfa->event = NULL;
-			    smfal->action = smfa;
-			    smfal->next = smfAction_list[ndx];
-			    smfAction_list[ndx] = smfal;
-			    if (smfa->opcode == A_PROGRAM || smfa->opcode == A_RBL || smfa->opcode == A_RESOLV || A_ACL) {
-				if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT)))) {
-				    smfError(0, "smfconfig: memory exhausted");
-				    return -1;
-				}
-				smfe->name = smfa->name;
-				smfe->pattern = NULL;
-				smfe->action = NULL;
-				smfe->pos_event = NULL;
-				smfe->neg_event = NULL;
-				smfa->event = smfe;
+		    if (i == C_NUMBER) {
+			    switch (chapter) {
+				    case C_GLOBAL:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
+						    if (!strcmp(p, "tmp")) {
+							    if (tmpDir)
+								    free(tmpDir);
+							    tmpDir = strdup(p2);
+						    }
+						    else
+							    if (!strcmp(p, "log")) {
+								    if (logFile)
+									    free(logFile);
+								    logFile = strdup(p2);
+							    }
+							    else
+								    if (!strcmp(p, "debug")) {
+									    if (debugFile)
+										    free(debugFile);
+									    debugFile = strdup(p2);
+								    }
+								    else
+									    if (!strcmp(p, "quarantine")) {
+										    if (globalQuarantineDir)
+											    free(globalQuarantineDir);
+										    globalQuarantineDir = strdup(p2);
+									    }
+									    else
+										    if (!strcmp(p, "user")) {
+											    if (setUser)
+												    free(setUser);
+											    setUser = strdup(p2);
+										    }
+										    else
+											    if (!strcmp(p, "group")) {
+												    if (setGroup)
+													    free(setGroup);
+												    setGroup = strdup(p2);
+											    }
+											    else
+												    if (!strcmp(p, "max_nofiles")) {
+													    max_nofiles = atoi(p2);
+													    if (max_nofiles < 0) {
+														    smfError(0, "smfconfig: max_nofiles parameter must be positive (string %d in %s)", config->str_num, config->name);
+														    return -1;
+													    }
+													    if (getrlimit(RLIMIT_NOFILE, &rlp)) {
+														    smfError(0, "smfconfig: getrlimit() error (string %d in %s)", config->str_num, config->name);
+														    return -1;
+													    }
+													    if (max_nofiles > rlp.rlim_max) {
+														    smfError(0, "smfconfig: max_nofiles > OS limit (%d) (string %d in %s)", rlp.rlim_max, config->str_num, config->name);
+														    return -1;
+													    }
+												    }
+												    else
+													    if (!strcmp(p, "max_soconn")) {
+														    max_soconn = atoi(p2);
+														    if (max_soconn < MI_SOMAXCONN) {
+															    smfError(0, "smfconfig: max_soconn parameter must be at least %d (string %d in %s)", MI_SOMAXCONN, config->str_num, config->name);
+															    return -1;
+														    }
+													    }
+													    else
+														    if (!strcmp(p, "max_parse_txt")) {
+															    max_parse_txt = atoi(p2);
+														    }
+														    else {
+															    smfError(0, "smfconfig: unknown parameter %s (string %d in %s)", p, config->str_num, config->name);
+															    return -1;
+														    }
+					    }
+					    else {
+						    smfError(0, "smfconfig: wrong parameter definition (string %d in %s)", config->str_num, config->name);
+						    return -1;
+					    }
+					    break;
+				    case C_HEADERS:
+					    if (isalpha((int) *(p2 = buf)) &&
+							    (p = strtok_r(buf, ":", &lasts))) { /* new header */
+						    for (smfhl = smfHeader_list[ndx]; smfhl; smfhl = smfhl->next) {
+							    if (!strcasecmp(smfhl->name, p)) {
+								    smfError(0, "smfconfig: duplicated header %s (string %d in %s)", p, config->str_num, config->name);
+								    return -1;
+							    }
+						    }
+						    if (!(smfhl = (SMFHEADERLIST*) malloc(sizeof(SMFHEADERLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfhl->name = strdup(p);
+						    smfhl->entr = NULL;
+						    smfhl->next = smfHeader_list[ndx];
+						    smfHeader_list[ndx] = smfhl;
+						    if (!(p2 = strtok_r(NULL, "", &lasts)))
+							    break;
+					    }
+					    if (!(smfhl = smfHeader_list[ndx])) {
+						    smfError(0, "smfconfig: undefined header (string %d in %s)", config->str_num, config->name);
+						    return -1;
+					    }
+					    while (*p2 != '\0' && (*p2 == ' ' || *p2 == '\t')) p2++;
+					    if ((p = strtok_r(p2, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern  = strtok_r(NULL, "", &lasts))) {
+						    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
+								    !(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfe->name = strdup(p);
+						    if (smfAddPattern(smfe, pattern, config) == -1)
+							    return -1;
+						    smfe->action = NULL;
+						    smfe->pos_event = NULL;
+						    smfe->neg_event = NULL;
+						    smfe->chapter = C_HEADERS;
+						    smfel->event = smfe;
+						    smfel->next = smfhl->entr;
+						    smfhl->entr = smfel;
+					    }
+					    break;
+				    case C_ATTACHMENTS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
+								    !(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfe->name = strdup(p);
+						    if (smfAddPattern(smfe, pattern, config) == -1)
+							    return -1;
+						    smfe->action = NULL;
+						    smfe->pos_event = NULL;
+						    smfe->neg_event = NULL;
+						    smfe->chapter = C_ATTACHMENTS;
+						    smfel->event = smfe;
+						    smfel->next = smfAttachment_list[ndx];
+						    smfAttachment_list[ndx] = smfel;
+					    }
+					    break;
+				    case C_MIMETYPES:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
+								    !(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfe->name = strdup(p);
+						    if (smfAddPattern(smfe, pattern, config) == -1)
+							    return -1;
+						    smfe->action = NULL;
+						    smfe->pos_event = NULL;
+						    smfe->neg_event = NULL;
+						    smfe->chapter = C_MIMETYPES;
+						    smfel->event = smfe;
+						    smfel->next = smfMimeType_list[ndx];
+						    smfMimeType_list[ndx] = smfel;
+					    }
+					    break;
+				    case C_HOSTS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
+								    !(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfe->name = strdup(p);
+						    if (smfAddPattern(smfe, pattern, config) == -1)
+							    return -1;
+						    smfe->action = NULL;
+						    smfe->pos_event = NULL;
+						    smfe->neg_event = NULL;
+						    smfe->chapter = C_HOSTS;
+						    smfel->event = smfe;
+						    smfel->next = smfHost_list[ndx];
+						    smfHost_list[ndx] = smfel;
+					    }
+					    break;
+				    case C_BODY:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT))) ||
+								    !(smfel = (SMFEVENTLIST*) malloc(sizeof(SMFEVENTLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    smfe->name = strdup(p);
+						    if (smfAddPattern(smfe, pattern, config) == -1)
+							    return -1;
+						    smfe->action = NULL;
+						    smfe->pos_event = NULL;
+						    smfe->neg_event = NULL;
+						    smfe->chapter = C_BODY;
+						    smfel->event = smfe;
+						    smfel->next = smfBody_list[ndx];
+						    smfBody_list[ndx] = smfel;
+					    }
+					    break;
+				    case C_ACTIONS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, ":", &lasts))) {
+						    if (!(smfa = (SMFACTION*) malloc(sizeof(SMFACTION))) ||
+								    !(smfal = (SMFACTIONLIST*) malloc(sizeof(SMFACTIONLIST)))) {
+							    smfError(0, "smfconfig: memory exhausted");
+							    return -1;
+						    }
+						    for (i = 0; actions[i]; i++)
+							    if (!strcmp(p2, actions[i])) {
+								    smfa->name = strdup(p);
+								    smfa->opcode = actions_id[i];
+								    break;
+							    }
+						    if (!actions[i]) {
+							    smfError(0, "smfconfig: unknown action %s (string %d in %s)", p2, config->str_num, config->name);
+							    return -1;
+						    }
+						    if ((p = strtok_r(NULL, "", &lasts)))
+							    smfa->value = strdup(p);
+						    else
+							    smfa->value = NULL;
+						    smfa->list = NULL;
+						    if (smfa->opcode == A_ACL && smfa->value)
+							    if (smfAddACL(smfa, config) == -1)
+								    return -1;
+						    smfa->final = NULL;
+						    smfa->event = NULL;
+						    smfal->action = smfa;
+						    smfal->next = smfAction_list[ndx];
+						    smfAction_list[ndx] = smfal;
+						    if (smfa->opcode == A_PROGRAM || smfa->opcode == A_RBL || smfa->opcode == A_RESOLV || smfa->opcode == A_ACL) {
+							    if (!(smfe = (SMFEVENT*) malloc(sizeof(SMFEVENT)))) {
+								    smfError(0, "smfconfig: memory exhausted");
+								    return -1;
+							    }
+							    smfe->name = smfa->name;
+							    smfe->pattern = NULL;
+							    smfe->action = NULL;
+							    smfe->pos_event = NULL;
+							    smfe->neg_event = NULL;
+							    smfa->event = smfe;
+						    }
+					    } else {
+						    smfError(0, "smfconfig: wrong action entry %s (string %d in %s)", buf, config->str_num, config->name);
+						    return -1;
+					    }
 			    }
-			} else {
-			    smfError(0, "smfconfig: wrong action entry %s (string %d in %s)", buf, config->str_num, config->name);
-			    return -1;
-			}
-		}
+		    }
 	    }
-	}
     }
     /* second pass, just verify and link all names */
     if (!(config = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
-	smfError(0, "smfconfig: memory exhausted");
-	return -1;
+	    smfError(0, "smfconfig: memory exhausted");
+	    return -1;
     }
     fseek(fp, 0, SEEK_SET);
     config->fp = fp;
@@ -1129,207 +1130,207 @@ int smfParseConfig(char* cfile, int ndx) {
     config->next = NULL;
     smfhl = NULL;
     while (config) {
-	if (fgets(buf, MAX_STRING_SIZE, config->fp))
-	    config->str_num++;
-	else {
-	    free(config->name);
-	    fclose(config->fp);
-	    config_prev = config;
-	    config = config->next;
-	    free(config_prev);
-	    continue;
-	}
-	p = buf;
-	for (i = 0; *(buf + i); i++) {
-	    if (*(buf + i) == '\n')
-		*(buf + i) = 0;
-	    if (p == (buf + i) && (*(buf + i) == '\t' || *(buf + i) == ' '))
-		p++; /* skip all spaces in a front */
-	}
-	if (*p == '#') continue; /* skip comments */
-	if ((*buf)) {
-	    if (!strncmp(p, INCLUDE_DIRECTIVE, sizeof(INCLUDE_DIRECTIVE) - 1)) {
-		if ((p = strtok_r(p, " \t", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
-		    if (!(config_next = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
-			smfError(0, "smfconfig: memory exhausted");
-			return -1;
-		    }
-		    if (!(config_next->fp = fopen(p2, "r"))) {
-			smfError(0, "smfconfig: INCLUDE file %s is inaccessible (string %d in %s).", p2, config->str_num, config->name);
-			free(config_next);
-			return -1;
-		    }
-		    config_next->name = strdup(p2);
-		    config_next->str_num = 0;
-		    config_next->next = config;
-		    config = config_next;
+	    if (fgets(buf, MAX_STRING_SIZE, config->fp))
+		    config->str_num++;
+	    else {
+		    free(config->name);
+		    fclose(config->fp);
+		    config_prev = config;
+		    config = config->next;
+		    free(config_prev);
 		    continue;
-		} else {
-		    smfError(0, "smfconfig: incomplete INCLUDE directive (string %d in %s).", config->str_num, config->name);
-		    return -1;
-		}
 	    }
-	    for (i = 0; i < C_NUMBER; i++)
-		if (!strcasecmp(buf, chapter_list[i].name)) {
-		    chapter = chapter_list[i].type;
-		    break;
-		}
-	    if (i == C_NUMBER) {
-		switch (chapter) {
-		    /* skip "global" chapter on the second pass */
-		    case C_GLOBAL:
-		    case C_ACTIONS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, ":", &lasts))) {
-			    if ((p3 = strchr(p, '(')) && (p4 = strrchr(p, ')'))) {
-				for (smfal = smfAction_list[ndx]; smfal; smfal = smfal->next) {
-				    if (!strcmp(p, smfal->action->name)) {
-					if (smfal->action->opcode == A_PROGRAM ||
-					    smfal->action->opcode == A_RBL ||
-					    smfal->action->opcode == A_RESOLV ||
-					    smfal->action->opcode == A_ACL ||
-					    smfal->action->opcode == A_QUARANTINE) {
-					    *p4 = '\0';
-					    p3++;
-					    for (smfal2 = smfAction_list[ndx]; smfal2; smfal2 = smfal2->next) {
-						if (!strcmp(p3, smfal2->action->name)) {
-						    if ((smfal->action->opcode == A_PROGRAM &&
-							 smfal2->action->opcode != A_PROGRAM) ||
-							(smfal->action->opcode == A_RBL &&
-							 smfal2->action->opcode != A_RBL) ||
-							(smfal->action->opcode == A_RESOLV &&
-							 smfal2->action->opcode != A_RESOLV) ||
-							(smfal->action->opcode == A_ACL &&
-							 smfal2->action->opcode != A_ACL) ||
-							(smfal->action->opcode == A_QUARANTINE &&
-							 (smfal2->action->opcode == A_DISCARD ||
-							  smfal2->action->opcode == A_REJECT ||
-							  smfal2->action->opcode == A_NULL))) {
-							smfal->action->final = smfal2->action;
-							break;
-						    }
-						    else {
-							smfError(0, "smfconfig: unappropriate action for %s (string %d in %s)", p, config->str_num, config->name);
-							return -1;
-						    }
-						}
-					    }
-					    break;
-					}
-					else {
-					    smfError(0, "smfconfig: you cannot use an action %s with an argument (string %d in %s)", p, config->str_num, config->name);
+	    p = buf;
+	    for (i = 0; *(buf + i); i++) {
+		    if (*(buf + i) == '\n')
+			    *(buf + i) = 0;
+		    if (p == (buf + i) && (*(buf + i) == '\t' || *(buf + i) == ' '))
+			    p++; /* skip all spaces in a front */
+	    }
+	    if (*p == '#') continue; /* skip comments */
+	    if ((*buf)) {
+		    if (!strncmp(p, INCLUDE_DIRECTIVE, sizeof(INCLUDE_DIRECTIVE) - 1)) {
+			    if ((p = strtok_r(p, " \t", &lasts)) && (p2 = strtok_r(NULL, "", &lasts))) {
+				    if (!(config_next = (SMFCONFIG*) malloc(sizeof(SMFCONFIG)))) {
+					    smfError(0, "smfconfig: memory exhausted");
 					    return -1;
-					}
 				    }
-				}
+				    if (!(config_next->fp = fopen(p2, "r"))) {
+					    smfError(0, "smfconfig: INCLUDE file %s is inaccessible (string %d in %s).", p2, config->str_num, config->name);
+					    free(config_next);
+					    return -1;
+				    }
+				    config_next->name = strdup(p2);
+				    config_next->str_num = 0;
+				    config_next->next = config;
+				    config = config_next;
+				    continue;
+			    } else {
+				    smfError(0, "smfconfig: incomplete INCLUDE directive (string %d in %s).", config->str_num, config->name);
+				    return -1;
 			    }
-			}
-			break;
-		    case C_HEADERS:
-			if (isalpha((int) *(p2 = buf)) &&
-			    (p = strtok_r(buf, ":", &lasts))) {
-			    for (smfhl = smfHeader_list[ndx]; smfhl; smfhl = smfhl->next)
-				if (!strcmp(smfhl->name, p))
+		    }
+		    for (i = 0; i < C_NUMBER; i++)
+			    if (!strcasecmp(buf, chapter_list[i].name)) {
+				    chapter = chapter_list[i].type;
 				    break;
-			    if (!(p2 = strtok_r(NULL, "", &lasts)))
-				break;
-    			}
-			while (*p2 != '\0' && (*p2 == ' ' || *p2 == '\t')) p2++;
-			if (smfhl && (p = strtok_r(p2, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern  = strtok_r(NULL, "", &lasts))) {
-			    for (smfel = smfhl->entr; smfel; smfel = smfel->next)
-				if (!strcmp(smfel->event->name, p)) {
-				    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
-					smfAddAction(smfel, action, ndx, config) == -1)
-					return -1;
-				    break;
-				}
-			}
-			break;
-		    case C_HOSTS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    for (smfel = smfHost_list[ndx]; smfel; smfel = smfel->next)
-				if (!strcmp(smfel->event->name, p)) {
-				    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
-					smfAddAction(smfel, action, ndx, config) == -1)
-					return -1;
-				    break;
-				}
-			}
-			break;
-		    case C_ATTACHMENTS:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    for (smfel = smfAttachment_list[ndx]; smfel; smfel = smfel->next)
-				if (!strcmp(smfel->event->name, p)) {
-				    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
-					smfAddAction(smfel, action, ndx, config) == -1)
-					return -1;
-				    break;
-				}
-			}
-			break;
-		    case C_MIMETYPES:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    for (smfel = smfMimeType_list[ndx]; smfel; smfel = smfel->next)
-				if (!strcmp(smfel->event->name, p)) {
-				    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
-					smfAddAction(smfel, action, ndx, config) == -1)
-					return -1;
-				    break;
-				}
-			}
-			break;
-		    case C_BODY:
-			if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
-			    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
-			    for (smfel = smfBody_list[ndx]; smfel; smfel = smfel->next)
-				if (!strcmp(smfel->event->name, p)) {
-				    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
-					smfAddAction(smfel, action, ndx, config) == -1)
-					return -1;
-				    break;
-				}
-			}
-		}
+			    }
+		    if (i == C_NUMBER) {
+			    switch (chapter) {
+				    /* skip "global" chapter on the second pass */
+				    case C_GLOBAL:
+				    case C_ACTIONS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (p2 = strtok_r(NULL, ":", &lasts))) {
+						    if ((p3 = strchr(p, '(')) && (p4 = strrchr(p, ')'))) {
+							    for (smfal = smfAction_list[ndx]; smfal; smfal = smfal->next) {
+								    if (!strcmp(p, smfal->action->name)) {
+									    if (smfal->action->opcode == A_PROGRAM ||
+											    smfal->action->opcode == A_RBL ||
+											    smfal->action->opcode == A_RESOLV ||
+											    smfal->action->opcode == A_ACL ||
+											    smfal->action->opcode == A_QUARANTINE) {
+										    *p4 = '\0';
+										    p3++;
+										    for (smfal2 = smfAction_list[ndx]; smfal2; smfal2 = smfal2->next) {
+											    if (!strcmp(p3, smfal2->action->name)) {
+												    if ((smfal->action->opcode == A_PROGRAM &&
+															    smfal2->action->opcode != A_PROGRAM) ||
+														    (smfal->action->opcode == A_RBL &&
+														     smfal2->action->opcode != A_RBL) ||
+														    (smfal->action->opcode == A_RESOLV &&
+														     smfal2->action->opcode != A_RESOLV) ||
+														    (smfal->action->opcode == A_ACL &&
+														     smfal2->action->opcode != A_ACL) ||
+														    (smfal->action->opcode == A_QUARANTINE &&
+														     (smfal2->action->opcode == A_DISCARD ||
+														      smfal2->action->opcode == A_REJECT ||
+														      smfal2->action->opcode == A_NULL))) {
+													    smfal->action->final = smfal2->action;
+													    break;
+												    }
+												    else {
+													    smfError(0, "smfconfig: unappropriate action for %s (string %d in %s)", p, config->str_num, config->name);
+													    return -1;
+												    }
+											    }
+										    }
+										    break;
+									    }
+									    else {
+										    smfError(0, "smfconfig: you cannot use an action %s with an argument (string %d in %s)", p, config->str_num, config->name);
+										    return -1;
+									    }
+								    }
+							    }
+						    }
+					    }
+					    break;
+				    case C_HEADERS:
+					    if (isalpha((int) *(p2 = buf)) &&
+							    (p = strtok_r(buf, ":", &lasts))) {
+						    for (smfhl = smfHeader_list[ndx]; smfhl; smfhl = smfhl->next)
+							    if (!strcmp(smfhl->name, p))
+								    break;
+						    if (!(p2 = strtok_r(NULL, "", &lasts)))
+							    break;
+					    }
+					    while (*p2 != '\0' && (*p2 == ' ' || *p2 == '\t')) p2++;
+					    if (smfhl && (p = strtok_r(p2, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern  = strtok_r(NULL, "", &lasts))) {
+						    for (smfel = smfhl->entr; smfel; smfel = smfel->next)
+							    if (!strcmp(smfel->event->name, p)) {
+								    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
+										    smfAddAction(smfel, action, ndx, config) == -1)
+									    return -1;
+								    break;
+							    }
+					    }
+					    break;
+				    case C_HOSTS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    for (smfel = smfHost_list[ndx]; smfel; smfel = smfel->next)
+							    if (!strcmp(smfel->event->name, p)) {
+								    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
+										    smfAddAction(smfel, action, ndx, config) == -1)
+									    return -1;
+								    break;
+							    }
+					    }
+					    break;
+				    case C_ATTACHMENTS:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    for (smfel = smfAttachment_list[ndx]; smfel; smfel = smfel->next)
+							    if (!strcmp(smfel->event->name, p)) {
+								    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
+										    smfAddAction(smfel, action, ndx, config) == -1)
+									    return -1;
+								    break;
+							    }
+					    }
+					    break;
+				    case C_MIMETYPES:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    for (smfel = smfMimeType_list[ndx]; smfel; smfel = smfel->next)
+							    if (!strcmp(smfel->event->name, p)) {
+								    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
+										    smfAddAction(smfel, action, ndx, config) == -1)
+									    return -1;
+								    break;
+							    }
+					    }
+					    break;
+				    case C_BODY:
+					    if ((p = strtok_r(buf, ":", &lasts)) && (event = strtok_r(NULL, ":", &lasts)) &&
+							    (action  = strtok_r(NULL, ":", &lasts)) && (pattern = strtok_r(NULL, "", &lasts))) {
+						    for (smfel = smfBody_list[ndx]; smfel; smfel = smfel->next)
+							    if (!strcmp(smfel->event->name, p)) {
+								    if (smfAddEvent(smfel, event, ndx, config) == -1 ||
+										    smfAddAction(smfel, action, ndx, config) == -1)
+									    return -1;
+								    break;
+							    }
+					    }
+			    }
+		    }
 	    }
-	}
     }
     free(buf);
     if (!tmpDir) {
-	smfError(0, "smfconfig: parameter tmp is not defined");
-	return -1;
+	    smfError(0, "smfconfig: parameter tmp is not defined");
+	    return -1;
     }
     if (!logFile)
-	logFile = "syslog";
+	    logFile = "syslog";
     else
-	if (!strcmp(logFile, "syslog"))
-	    logTOsyslog = 1;
+	    if (!strcmp(logFile, "syslog"))
+		    logTOsyslog = 1;
     if (!debugFile)
-	debugFile = "syslog";
+	    debugFile = "syslog";
     if (!strcmp(debugFile, "syslog"))
-	debugTOsyslog = 1;
+	    debugTOsyslog = 1;
     /* just specify xxfi_flags by necessity */
     for (smfal = smfAction_list[ndx]; smfal; smfal = smfal->next) {
-	switch (smfal->action->opcode) {
-	    case A_CHGRCPT:
-		smfilter.xxfi_flags |= SMFIF_DELRCPT;
-	    case A_ADDRCPT:
-		smfilter.xxfi_flags |= SMFIF_ADDRCPT;
-		break;
-	    case A_DELRCPT:
-		smfilter.xxfi_flags |= SMFIF_DELRCPT;
-		break;
-	    case A_ADDHDR:
-		smfilter.xxfi_flags |= SMFIF_ADDHDRS;
-		break;
-	    case A_STRIP:
-		smfilter.xxfi_flags |= SMFIF_CHGBODY;
-	    case A_DELHDR:
-	    case A_CHGHDR:
-		smfilter.xxfi_flags |= SMFIF_CHGHDRS;
-	}
+	    switch (smfal->action->opcode) {
+		    case A_CHGRCPT:
+			    smfilter.xxfi_flags |= SMFIF_DELRCPT;
+		    case A_ADDRCPT:
+			    smfilter.xxfi_flags |= SMFIF_ADDRCPT;
+			    break;
+		    case A_DELRCPT:
+			    smfilter.xxfi_flags |= SMFIF_DELRCPT;
+			    break;
+		    case A_ADDHDR:
+			    smfilter.xxfi_flags |= SMFIF_ADDHDRS;
+			    break;
+		    case A_STRIP:
+			    smfilter.xxfi_flags |= SMFIF_CHGBODY;
+		    case A_DELHDR:
+		    case A_CHGHDR:
+			    smfilter.xxfi_flags |= SMFIF_CHGHDRS;
+	    }
     }
     return 0;
 }
@@ -1611,7 +1612,7 @@ char* smfGetDecodedURL(char*  pin, size_t in_len, size
     eol = pin + in_len;
     *out_len = 0;
     p1 = pin;
-    while (p2 = smfStrNCaseStrNL(p1, "http://", (eol - p1))) {
+    while ((p2 = smfStrNCaseStrNL(p1, "http://", (eol - p1)))) {
 	for (p2 += 7; p2 < eol; p2++) {
 	    c = *p2;
 	    switch (c) {
@@ -1688,7 +1689,7 @@ char* smfGetHeaderValue(char *line, char *header, char
 	ptr2 = ++ptr1;
 	while (*ptr1 && *ptr1 != '\r' && *ptr1 != '\n' && *ptr1 != '"')
 	    if (*ptr1++ == '\\')
-		*ptr1++;
+		ptr1++;
     } else
 	while (*ptr1 && !isspace(*ptr1) && *ptr1 != ';' && *ptr1 != '\r' && *ptr1 != '\n')
 		ptr1++;
@@ -1723,7 +1724,7 @@ char* smfGetHeaderAttribute(char *line, char *attribut
 	ptr2 = ++ptr1;
 	while (*ptr1 && *ptr1 != '\r' && *ptr1 != '\n' && *ptr1 != '"')
 	    if (*ptr1++ == '\\')
-		*ptr1++;
+		ptr1++;
     } else {
 	/* special symb. from RFC1521 */
 	while (*ptr1 &&
@@ -1996,7 +1997,7 @@ size_t smfParseMimeMultipart(SMFMESSAGE *message, char
 			break;
 		    }
 		}
-	    } else
+	    } else {
 		if (!strncasecmp(ptr1, "Content-Disposition", 19) &&
 		    (smfGetHeaderAttribute(ptr1, "filename", message->buf) ||
 		    (isspace(*ptr2) && smfGetHeaderAttribute(ptr2, "filename", message->buf)))) {
@@ -2005,17 +2006,21 @@ size_t smfParseMimeMultipart(SMFMESSAGE *message, char
 			break;
 		    }
 		}
-		else
+		else {
 		    if (!strncasecmp(ptr1, "Content-Transfer-Encoding", 25)) {
-			if ((mpart_enc = smfGetHeaderValue(ptr1, "Content-Transfer-Encoding", message->buf)))
-			    if (!strcasecmp(mpart_enc, "base64"))
+			if ((mpart_enc = smfGetHeaderValue(ptr1, "Content-Transfer-Encoding", message->buf))) {
+			    if (!strcasecmp(mpart_enc, "base64")) {
 				encoding = ENC_BASE64;
-			    else
+			    } else {
 				if (!strcasecmp(mpart_enc, "quoted-printable"))
 				    encoding = ENC_QPRINTABLE;
 				else
 				    encoding = ENC_BINARY;
+			    }
+			}
 		    }
+		}
+	    }
 	}
 	else
 	    if (part_offset > 0)
@@ -2588,12 +2593,12 @@ sfsistat smfDoAction(SMFICTX *ctx, MSGEVENT *event, SM
 			    } else
 				if (h_errno != HOST_NOT_FOUND) {
 				    syslog(LOG_ERR, "gethostbyname_r() for %s returned code %d", p, h_errno);
-				    rc == SMFIS_TEMPFAIL;
+				    rc = SMFIS_TEMPFAIL;
 				}
 			    free(p);
 			}
 			else
-			    rc == SMFIS_TEMPFAIL;
+			    rc = SMFIS_TEMPFAIL;
 			if (event->status != E_WAITING)
 			    event->status = E_PROCESSED;
 		    }
@@ -2691,12 +2696,12 @@ sfsistat smfDoAction(SMFICTX *ctx, MSGEVENT *event, SM
 					syslog(LOG_ERR, "gethostbyname_r() for %s returned code %d", p, h_errno);
 				    else
 					syslog(LOG_ERR, "gethostbyaddr_r() for %s returned code %d", p, h_errno);
-				    rc == SMFIS_TEMPFAIL;
+				    rc = SMFIS_TEMPFAIL;
 				}
 			    free(p);
 			}
 			else
-			    rc == SMFIS_TEMPFAIL;
+			    rc = SMFIS_TEMPFAIL;
 			if (event->status != E_WAITING)
 			    event->status = E_PROCESSED;
 		    }
@@ -2716,7 +2721,7 @@ sfsistat smfDoAction(SMFICTX *ctx, MSGEVENT *event, SM
 	    break;
 	case A_STRIP:
 	    /* does not make any sence to call it second time or after accept/reject */
-	    if (!(message->amask & (A_ACCEPT | A_REJECT | A_DISCARD | A_STRIP)))
+	    if (!(message->amask & (A_ACCEPT | A_REJECT | A_DISCARD | A_STRIP))) {
 		if (event->part && action->value) {
 		    if (message->phase == EOM_PHASE) {
 			event->status = E_PROCESSED;
@@ -2767,6 +2772,7 @@ sfsistat smfDoAction(SMFICTX *ctx, MSGEVENT *event, SM
 		    }
 		    return SMFIS_CONTINUE;
 		}
+	    }
 	    break;
     }
     message->amask |= action->opcode;
@@ -3073,7 +3079,7 @@ sfsistat mlfi_header(SMFICTX *ctx, char *headerf, char
 			message->type = MTYPE_OTHER;
 			for (len = 0, ptr1 = headerv; len < headerlen; ptr1 = ptr2) {
 			    ptr2 = smfGetLine(ptr1, &str_len);
-			    if (mimename = smfGetHeaderAttribute(ptr1, "name", message->buf))
+			    if ((mimename = smfGetHeaderAttribute(ptr1, "name", message->buf)))
 				break;
 			    len += ptr2 - ptr1;
 			}
@@ -3102,7 +3108,7 @@ sfsistat mlfi_header(SMFICTX *ctx, char *headerf, char
 	if (!strcasecmp(headerf, "Content-Disposition")) {
 	    for (len = 0, ptr1 = headerv; len < headerlen; ptr1 = ptr2) {
 		ptr2 = smfGetLine(ptr1, &str_len);
-		if (filename = smfGetHeaderAttribute(ptr1, "filename", message->buf))
+		if ((filename = smfGetHeaderAttribute(ptr1, "filename", message->buf)))
 		    break;
 		len += ptr2 - ptr1;
 	    }
@@ -3135,8 +3141,10 @@ sfsistat mlfi_header(SMFICTX *ctx, char *headerf, char
     /* check if a rule defined for this header in [headers] section */
     for (smfhl = smfHeader_list[message->cfgNdx]; smfhl; smfhl = smfhl->next) {
 	if (!strcasecmp(smfhl->name, headerf)) {
+#ifndef DO_NOT_DECODE_SUBJECT
 	    if (!strcasecmp(headerf, "Subject"))
 		headerv = smfMimeDecodeString(headerv, message->buf);
+#endif
 	    if (headerv) {
 		for (smfel = smfhl->entr; smfel; smfel = smfel->next) {
 		    if (!smfPatternMatch(message, headerv, smfel->event)) {
