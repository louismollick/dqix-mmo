/** The one ROM we support for now: DQIX, USA (its text in all five languages: CONTEXT.md "Game language"). Players' pages and the shadow host (apps/shadow) both check it. */
export const SUPPORTED_ROM = {
  code: "YDQE",
  sha1: "c7c3014c237900c8281289b8bc76a781969b6278",
  size: 256 << 20,
} as const;
