Carry DSH's pnpm patch for Gemini tool call replay into the npm deployment.

--- dsh/node_modules/@earendil-works/pi-ai/dist/api/openai-completions.js.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/@earendil-works/pi-ai/dist/api/openai-completions.js
@@ -388,6 +388,11 @@ export const stream = (model, context, options) => {
                             if (!block.name && name) {
                                 block.name = name;
                             }
+                            // Gemini OpenAI-compatible endpoints require this signature on replay.
+                            const geminiThoughtSignature = toolCall.extra_content?.google?.thought_signature;
+                            if (typeof geminiThoughtSignature === "string" && geminiThoughtSignature.length > 0) {
+                                block.thoughtSignature = geminiThoughtSignature;
+                            }
                             let delta = "";
                             const input = state.input;
                             if (toolCall.function?.arguments && input.kind === "json") {
@@ -967,6 +972,9 @@ export function convertMessages(model, context, compat
                             },
                         };
                     }
+                    const geminiThoughtSignature = tc.thoughtSignature && !decodeLegacyToolCallReasoningDetail(tc.thoughtSignature)
+                        ? tc.thoughtSignature
+                        : undefined;
                     return {
                         id: tc.id,
                         type: "function",
@@ -974,6 +982,7 @@ export function convertMessages(model, context, compat
                             name: tc.name,
                             arguments: JSON.stringify(tc.arguments),
                         },
+                        ...(geminiThoughtSignature && { extra_content: { google: { thought_signature: geminiThoughtSignature } } }),
                     };
                 });
             }
