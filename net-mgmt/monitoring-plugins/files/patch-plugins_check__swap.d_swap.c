--- plugins/check_swap.d/swap.c.orig	2026-12-24 10:49:24 UTC
+++ plugins/check_swap.d/swap.c
@@ -244,7 +244,7 @@ swap_result getSwapFromSwapCommand(swap_config config, const char swap_command[]
 
 	result.metrics.free = free_swap_mb * 1024 * 1024;
 	result.metrics.used = used_swap_mb * 1024 * 1024;
-	result.metrics.total = free_swap_mb * 1024 * 1024;
+	result.metrics.total = total_swap_mb * 1024 * 1024;
 
 	/* If we get anything on STDERR, at least set warning */
 	while (fgets(input_buffer, MAX_INPUT_BUFFER - 1, child_stderr)) {
