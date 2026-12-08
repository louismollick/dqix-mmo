/** The one ROM we support for now: DQIX, USA (its text in all five languages: CONTEXT.md "Game language"). Players' pages and the shadow host (apps/shadow) both check it. */
export const SUPPORTED_ROM = {
  code: "YDQE",
  sha1: "c7c3014c237900c8281289b8bc76a781969b6278",
  size: 256 << 20,
  /**
   * The SHA-1 of each 16 MiB of it in turn, so a page checks the ROM a piece
   * at a time as it reads it (apps/web/src/rom-worker.ts), never holding all
   * of it: WebCrypto hashes only whole buffers.
   */
  pieceSha1: [
    "09e421cda19acce779c73ca663bba8aac48b632b",
    "34c6ac47b9046f9bb2cc48b348b59f37905657fe",
    "b05988b36541b1ef546c6ecc4e321dd1a9cf2bb9",
    "5878f714b5f3e2ee9400722d6aa938c049743f86",
    "eeb16b93237036134ad24100ddea965ce2c26a79",
    "416a65c04817d6098beda4978cd6f79323c657c2",
    "3d61e9932045322cf8c0f0f1fae1b3302fcddf70",
    "d202bd1b1d05b66c3a4d0a20071af348aaab2e18",
    "2175149871810513099911210c1e119b257a316a",
    "ad1dca0ddd5261b0c5f4e6a1e64251440c1e460f",
    "4c7801f2bb57f15011b395fec0a0d13bcd5616cc",
    "9f4b5d543808702c3ed42a0f92d302184caa633e",
    "f0ee54f7cf615f5959a6428dc45db5dcb288f097",
    "c2493d1b116dd6f57a244966cd326b29a629cd33",
    "322fca08f9e3a96f1b3038dd8dc11b0404c94b49",
    "344bce7e41d597da9d1361452ecf958ff2a996c2",
  ],
  pieceSize: 16 << 20,
} as const;
