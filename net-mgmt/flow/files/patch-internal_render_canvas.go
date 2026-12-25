--- internal/render/canvas.go.orig
+++ internal/render/canvas.go
@@ -130,7 +130,7 @@
 }
 
 func quantize16(r, g, b uint8) int {
-	best, bestDist := 0, 1<<62
+	best, bestDist := 0, math.MaxInt
 	for i, c := range paletteRGB {
 		dr := int(r) - int(c[0])
 		dg := int(g) - int(c[1])
