/** Catch common contact details before any chat fan-out, including the sender echo.
 * Free text can still contain disguised or split disclosures. */
export function personalDetails(text: string) {
  const line = text.normalize("NFKC").replace(/\p{Cf}/gu, "");
  return (
    /@|(?:https?:\/\/|www\.)|\b[\w-]+\.(?:com|net|org|io|gg|me|app|co|dev|xyz)\b/i.test(line) ||
    /(?:\p{Nd}[\s().+\-/]*){7}/u.test(line) ||
    /\b(?:\d{1,3}\.){3}\d{1,3}\b/.test(line) ||
    /\b(?:my (?:real |full |last )?name is|my (?:address|school|phone|number|email|password|discord|snapchat|instagram)\b|i live (?:at|in)\b|i(?: am|['’]m) \d{1,2}(?: years? old)?)\b/i.test(
      line,
    ) ||
    /\b\d+\s+(?:[\w'-]+\s+){1,4}(?:street|st|road|rd|avenue|ave|lane|ln|drive|dr|blvd)\b/i.test(line) ||
    /\b[a-f\d]{5}-?[a-f\d]{5}\b/i.test(line) ||
    /[A-Za-z0-9_-]{32}/.test(line)
  );
}
