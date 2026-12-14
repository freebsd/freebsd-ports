--- usr/lib/python3/dist-packages/privleap/leaprun.py.orig	2026-12-14 23:49:00 UTC
+++ usr/lib/python3/dist-packages/privleap/leaprun.py
@@ -288,8 +288,8 @@ def monitor_action_ipc() -> NoReturn:
     if stdin_fileno is not None:
         os.set_blocking(stdin_fileno, False)
 
-    epoll_obj: select.epoll = select.epoll()
-    epoll_obj.register(socket_fileno, select.EPOLLIN)
+    epoll_obj: select.poll = select.poll()
+    epoll_obj.register(socket_fileno, select.POLLIN)
 
     while True:
         check_terminate_session()
@@ -417,7 +417,7 @@ def monitor_action_ipc() -> NoReturn:
                 ## server.
                 if stdin_fileno is not None:
                     try:
-                        epoll_obj.register(stdin_fileno, select.EPOLLIN)
+                        epoll_obj.register(stdin_fileno, select.POLLIN)
                     except Exception:
                         ## stdin might be closed or provided by /dev/null.
                         send_stdin_end()
