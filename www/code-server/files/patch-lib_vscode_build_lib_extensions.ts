--- lib/vscode/build/lib/extensions.ts.orig
+++ lib/vscode/build/lib/extensions.ts
@@ -87,7 +87,7 @@
 	let isBundled = false;

 	if (hasEsbuild) {
-		const typeCheckRoots = getBuildRootsForExtension(extensionPath);
+		const typeCheckRoots = process.platform === 'freebsd' ? [] : getBuildRootsForExtension(extensionPath);
 		input = esbuildScript?.typeCheckAfterBuild
 			? fromLocalEsbuild(extensionPath, esbuildConfigFileName, esbuildScript.args, () => Promise.all(typeCheckRoots.map(root => typeCheckExtension(root, forWeb))))
 			: merge(
@@ -757,7 +757,7 @@
 		outputRoot: outputRoot ? path.join(root, outputRoot, path.dirname(script)) : undefined
 	})));

-	const typeCheckTasks = esbuildMediaScripts.map(({ tsconfig }) => {
+	const typeCheckTasks = process.platform === 'freebsd' ? [] : esbuildMediaScripts.map(({ tsconfig }) => {
 		const tsconfigPath = path.join(extensionsPath, tsconfig);
 		const config = { taskName: 'typechecking extension media (tsgo)', noEmit: true };
 		if (!isWatch) {
