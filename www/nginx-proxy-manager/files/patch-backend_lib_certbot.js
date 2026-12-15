--- backend/lib/certbot.js.orig
+++ backend/lib/certbot.js
@@ -16,38 +16,15 @@
 		throw new errs.ItemNotFoundError(pluginKey);
 	}
 
 	const plugin = dnsPlugins[pluginKey];
-	logger.start(`Installing ${pluginKey}...`);
-
-	plugin.version = plugin.version.replace(/{{certbot-version}}/g, process.env.CERTBOT_VERSION);
-	plugin.dependencies = plugin.dependencies.replace(/{{certbot-version}}/g, process.env.CERTBOT_VERSION);
-
-	// SETUPTOOLS_USE_DISTUTILS=local uses setuptools' own bundled distutils.
-	// "stdlib" breaks Python 3.13+ where distutils was removed from the standard library.
-	let env = Object.assign({}, process.env, { SETUPTOOLS_USE_DISTUTILS: "local" });
-	if (typeof plugin.env === "object") {
-		env = Object.assign(env, plugin.env);
-	}
-
-	const quotedDeps = plugin.dependencies.trim()
-		? plugin.dependencies
-				.trim()
-				.split(/\s+/)
-				.filter(Boolean)
-				.map((d) => `'${d}'`)
-				.join(" ")
-		: "";
-
-	const cmd = `. /opt/certbot/bin/activate && pip install --no-cache-dir ${quotedDeps} '${plugin.package_name}${plugin.version}' && deactivate`;
-	return utils
-		.exec(cmd, { env })
-		.then((result) => {
-			logger.complete(`Installed ${pluginKey}`);
-			return result;
-		})
-		.catch((err) => {
-			throw err;
-		});
+	const check =
+		"import sys, importlib.metadata as m; sys.exit(sys.argv[1] not in {e.name for e in m.entry_points(group='certbot.plugins')})";
+	return utils.execFile("%%PYTHON_CMD%%", ["-c", check, plugin.full_plugin_name]).catch(() => {
+		throw new errs.CommandError(
+			`The certbot plugin ${plugin.full_plugin_name} is not installed, install the package %%PYTHON_PKGNAMEPREFIX%%${plugin.package_name}`,
+			1,
+		);
+	});
 };
 
 /**
