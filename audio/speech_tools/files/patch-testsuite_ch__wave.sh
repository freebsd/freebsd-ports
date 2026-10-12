--- testsuite/ch_wave.sh	2022-04-06 12:33:45 UTC
+++ testsuite/ch_wave.sh
@@ -174,9 +174,14 @@ test_keylab()
 test_keylab()
 {
   echo keylab divide and extract >&2
-  (cd tmp; ../$CH_WAVE -divide -key "$DATA"/key.lab "$DATA"/ch_wave.wav -otype nist -ext .wav)
+  # meson passes an absolute path, the old Makefiles -- a relative one
+  case "$CH_WAVE" in
+  /*)	TMP_CH_WAVE="$CH_WAVE";;
+  *)	TMP_CH_WAVE="../$CH_WAVE";;
+  esac
+  (cd tmp; $TMP_CH_WAVE -divide -key "$DATA"/key.lab "$DATA"/ch_wave.wav -otype nist -ext .wav)
   $CH_WAVE -info tmp/w*.wav
-  (cd tmp; ../$CH_WAVE -extract w2 -key  "$DATA"/key.lab "$DATA"/ch_wave.wav -otype nist -o w2.w2)
+  (cd tmp; $TMP_CH_WAVE -extract w2 -key  "$DATA"/key.lab "$DATA"/ch_wave.wav -otype nist -o w2.w2)
   if cmp tmp/w2.wav tmp/w2.w2
      then echo ch_wave key extract : pass
      else echo ch_wave ket extract : fail
