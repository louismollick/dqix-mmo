/** The one ROM we support for now: DQIX, USA (En/Fr/Es). Players' pages and the shadow host (apps/shadow) both check it. */
export const SUPPORTED_ROM = {
  code: "YDQE",
  sha1: "c7c3014c237900c8281289b8bc76a781969b6278",
  size: 256 << 20,
} as const;
