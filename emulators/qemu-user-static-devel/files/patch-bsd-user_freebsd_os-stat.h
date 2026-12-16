--- bsd-user/freebsd/os-stat.h.orig	2022-02-04 18:27:07 UTC
+++ bsd-user/freebsd/os-stat.h
@@ -685,8 +685,6 @@ static inline abi_long do_freebsd_fcntl(abi_long arg1,
 }
 
 #if defined(__FreeBSD_version) && __FreeBSD_version >= 1300080
-extern int __realpathat(int fd, const char *path, char *buf, size_t size,
-        int flags);
 // https://svnweb.freebsd.org/base?view=revision&revision=358172
 // no man page
 static inline abi_long do_freebsd_realpathat(abi_long arg1, abi_long arg2,
@@ -702,7 +700,7 @@ static inline abi_long do_freebsd_realpathat(abi_long 
         return -TARGET_EFAULT;
     }
 
-    ret = get_errno(__realpathat(arg1, p, b, arg4, arg5));
+    ret = get_errno(syscall(SYS___realpathat, arg1, p, b, arg4, arg5));
     UNLOCK_PATH(p, arg2);
     unlock_user(b, arg3, ret);
 
