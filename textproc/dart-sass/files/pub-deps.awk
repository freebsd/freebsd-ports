# Print Makefile.pubs (the DART_PUBS list) for a pubspec.lock; used by
# the pub-deps target. Only packages hosted on pub.dev are supported.
/^packages:/ { inpkgs = 1; next }
/^[^ ]/ { inpkgs = 0 }
!inpkgs { next }
/^  [A-Za-z0-9_]+:$/ {
	name = $1; sub(":", "", name)
	url = ""; source = ""; version = ""
	next
}
/^      url:/ { url = $2; gsub("\"", "", url) }
/^    source:/ { source = $2 }
/^    version:/ {
	version = $2; gsub("\"", "", version)
	if (source != "hosted" || url != "https://pub.dev") {
		printf("%s: unsupported source %s %s\n", name, source, url) > "/dev/stderr"
		bad = 1
	}
	pubs[++n] = name "-" version
}
END {
	if (bad) exit 1
	printf("DART_PUBS=\t")
	for (i = 1; i <= n; i++)
		printf("%s%s", pubs[i], i < n ? " \\\n\t\t" : "\n")
}
