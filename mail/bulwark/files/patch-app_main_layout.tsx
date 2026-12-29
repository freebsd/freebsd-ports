--- app/(main)/layout.tsx.orig	2026-12-26 22:07:34 UTC
+++ app/(main)/layout.tsx
@@ -1,6 +1,10 @@
 import type { Metadata, Viewport } from "next";
 import { getLocaleDirection } from "@/i18n/direction";
-import { Hanken_Grotesk } from "next/font/google";
+// FreeBSD port: the font comes from an @fontsource-variable package that
+// is part of the prefetched node modules, as next/font/google downloads it
+// from Google at build time and the ports build has no network access.
+import "@fontsource-variable/hanken-grotesk";
+import "../freebsd-fonts.css";
 import { headers } from "next/headers";
 import { getLocale, getTranslations } from "next-intl/server";
 import { ServiceWorkerRegistration } from "@/components/service-worker-registration";
@@ -41,16 +45,9 @@ async function resolveRequestLocale(): P
   return (locales as readonly string[]).includes(seg) ? seg : await getLocale();
 }
 
-// The "Flat fields" theme's family. Not preloaded and no metric-adjusted
-// fallback: the file is only fetched once that theme renders text in it, and
-// scripts Hanken does not cover fall through to the theme's system stack.
-const hankenGrotesk = Hanken_Grotesk({
-  variable: "--font-hanken",
-  subsets: ["latin", "latin-ext"],
-  display: "swap",
-  preload: false,
-  adjustFontFallback: false,
-});
+// Class that sets --font-hanken (app/freebsd-fonts.css), like the variable
+// class of next/font did.
+const hankenGrotesk = { variable: "freebsd-font-hanken" };
 
 // Resolve a branding value for the requesting host: per-domain override first,
 // then the global admin/env/default value (same precedence as app/manifest.ts).
