import { afterEach, expect, mock, test } from "bun:test";
import { strToU8, zipSync } from "fflate";
import { createMemoryStorage, createYomitan } from "yomitan-core";

const readBlob = mock<() => Promise<File | null>>(() => Promise.resolve(null));
const removeFile = mock(() => Promise.resolve());
const writeFile = mock((_name: string, _blob: Blob) => Promise.resolve());
mock.module("./storage", () => ({ readBlob, removeFile, writeFile }));
const { reader } = await import("./engine");

const originalFetch = globalThis.fetch;
afterEach(() => {
  globalThis.fetch = originalFetch;
  for (const fn of [readBlob, removeFile, writeFile]) fn.mockClear();
});

const encode = (data: unknown) => strToU8(JSON.stringify(data));
const gloss = (text: string) => ({
  tag: "ul",
  data: { content: "glossary" },
  content: { tag: "li", content: text },
});
const meanings = {
  type: "structured-content",
  content: [
    {
      tag: "li",
      data: { content: "sense" },
      content: [
        gloss("eat"),
        {
          tag: "div",
          data: { content: "example-sentence-a" },
          content: [{ tag: "ruby", content: ["食", { tag: "rt", content: "た" }] }, "べた。"],
        },
        {
          tag: "div",
          data: { content: "example-sentence-b" },
          content: ["I ate.", { tag: "span", data: { content: "attribution-footnote" }, content: "[1]" }],
        },
      ],
    },
    { tag: "li", data: { content: "sense" }, content: gloss("live on") },
  ],
};

function archive(title: string, name: string, rows: unknown[]) {
  return zipSync({
    "index.json": encode({ title, format: 3, revision: "1" }),
    [`${name}_bank_1.json`]: encode(rows),
  });
}
const files = [
  archive("Jitendex", "term", [["食べる", "たべる", "", "v1", 0, [meanings], 1, ""]]),
  archive("KANJIDIC", "kanji", [["食", "ショク", "た.べる", "", ["eat", "food"], {}]]),
  archive("JPDBv2", "term_meta", [["食べる", "freq", 23]]),
  archive("JPDB Kanji", "kanji", [["食", "", "", "", ["食事", "食べる"], {}]]),
] as const;
const text = "🍣 食べた。";
const create = () => createYomitan({ storage: createMemoryStorage() });
const progress = mock();

test("resumes a failed download, preserves selected spans and removes all local data", async () => {
  const client = await create();
  const download = mock(async (url: string) => new Response(files[Number(url.at(-1))]?.slice()));
  Object.assign(globalThis, { fetch: download });
  download
    .mockResolvedValueOnce(new Response(files[0]?.slice()))
    .mockResolvedValueOnce(new Response(null, { status: 503 }));
  await expect(reader(client)({ type: "install" }, progress)).rejects.toThrow("KANJIDIC");
  const run = reader(client);
  await run({ type: "install" }, progress);
  expect(download.mock.calls.flat()).toEqual([0, 1, 1, 2, 3].map((i) => `/api/dictionaries/${i}`));
  expect(await run({ type: "segment", text }, progress)).toEqual(["🍣 ", "食べた", "。"]);
  expect(await run({ type: "lookup", text, offset: 0 }, progress)).toBeNull();
  expect(await run({ type: "lookup", text, offset: 4 }, progress)).toMatchObject({
    word: "食べる",
    reading: "たべる",
    meanings: ["eat\n食べた。\nI ate.", "live on"],
    frequency: "23",
    kanji: ["食 · eat, food · 食事、食べる"],
    sentence: { text, offset: 3 },
  });
  removeFile.mockRejectedValue(new DOMException("Missing settings", "NotFoundError"));
  await run({ type: "remove" }, progress);
  expect(await client.dictionaries.list()).toEqual([]);
  expect(removeFile).toHaveBeenCalledWith("anki.json");
  expect(client.profile.get().options.audio.enableDefaultAudioSources).toBeFalse();
  expect(await run({ type: "lookup", text, offset: 4 }, progress)).toBeNull();
});

test("a second tab can reinstall dictionaries after a removal without a stale lookup", async () => {
  const storage = createMemoryStorage();
  const a = await createYomitan({ storage }),
    b = await createYomitan({ storage });
  const run = reader(a);
  await a.dictionaries.import({ source: files[0] });
  await run({ type: "remove" }, progress);
  const lookup = () => run({ type: "lookup", text, offset: 4 }, progress);
  expect(await lookup()).toBeNull();
  await b.dictionaries.import({ source: files[0] });
  expect(await lookup()).toBeNull();
  await run({ type: "refresh" }, progress);
  expect(await lookup()).toMatchObject({ word: "食べる" });
});

const field = (value: string) => ({ value, overwriteMode: "overwrite" });
const anki = {
  server: "https://127.0.0.1:8765/path?private=1",
  apiKey: "test-key",
  tags: ["Japanese"],
  duplicateBehavior: "prevent",
  duplicateScope: "deck",
  duplicateScopeCheckAllModels: true,
  cardFormats: [
    {
      type: "term",
      deck: "Japanese",
      model: "Basic",
      fields: {
        Front: field("{expression}"),
        Sentence: field("{sentence}"),
        Word: field("{cloze-body}"),
        Picture: field("{screenshot}"),
      },
    },
  ],
};
const settings = (data: unknown) => ({
  options: {
    profileCurrent: 1,
    profiles: [
      {},
      {
        options: {
          anki: data,
          audio: { enableDefaultAudioSources: true, sources: [] },
          dictionaries: [],
          general: { customPopupCss: "unused" },
        },
      },
    ],
  },
});

test("only imports Anki settings, then sends the selected word, sentence and screenshot on add", async () => {
  const client = await create();
  await client.dictionaries.import({ source: files[0] });
  const run = reader(client);
  let duplicate = false;
  const post = mock(async (_url: string, init: RequestInit) => {
    const { action, params } = JSON.parse(String(init.body));
    const responses: Record<string, unknown> = {
      version: 6,
      canAddNotesWithErrorDetail: [
        { canAdd: !duplicate, error: duplicate ? "cannot create note because it is a duplicate" : null },
      ],
      multi: [[123]],
      storeMediaFile: params?.filename,
      addNote: 123,
    };
    return Response.json(responses[action]);
  });
  Object.assign(globalThis, { fetch: post });
  const saved = await run({ type: "importAnki", json: settings(anki) }, progress);
  if (!saved || !("revision" in saved)) throw new Error("Missing revision");
  const { revision } = saved;
  expect(saved).toEqual({ revision, server: "127.0.0.1:8765", deck: "Japanese" });
  const stored = writeFile.mock.calls[0]?.[1];
  if (!(stored instanceof Blob)) throw new Error("Missing Anki settings");
  expect(await stored.text()).not.toContain("customPopupCss");
  expect(await stored.text()).not.toContain("enableDefaultAudioSources");
  readBlob.mockResolvedValue(new File([stored], "anki.json"));
  const result = await run({ type: "lookup", text, offset: 3 }, progress);
  if (!result || !("word" in result)) throw new Error("Missing entry");
  await expect(run({ type: "add", result, screenshot: null, revision: "stale" }, progress)).rejects.toThrow(
    "settings changed",
  );
  expect(post).not.toHaveBeenCalled();
  await run(
    { type: "add", revision, result, screenshot: new Blob(["abc"], { type: "image/png" }) },
    progress,
  );
  expect(client.profile.get().options.dictionaries[0]?.enabled).toBe(true);
  expect(client.profile.get().options.anki).toMatchObject(anki);
  expect(client.profile.get().options.audio.enableDefaultAudioSources).toBe(false);
  const requests = post.mock.calls.map(([url, init]) => {
    expect(url).toBe(anki.server);
    const body = JSON.parse(String(init.body));
    expect(body.key).toBe(anki.apiKey);
    return body;
  });
  expect(requests).toContainEqual(
    expect.objectContaining({ action: "storeMediaFile", params: expect.objectContaining({ data: "YWJj" }) }),
  );
  expect(requests.at(-1)).toMatchObject({
    action: "addNote",
    params: {
      note: {
        deckName: "Japanese",
        modelName: "Basic",
        tags: ["Japanese"],
        options: { duplicateScope: "deck", duplicateScopeOptions: { checkAllModels: true } },
        fields: {
          Front: "食べる",
          Sentence: text,
          Word: "食べた",
          Picture: expect.stringContaining("screenshot"),
        },
      },
    },
  });
  duplicate = true;
  await expect(run({ type: "add", revision, result, screenshot: null }, progress)).rejects.toThrow(
    "Duplicate notes",
  );
});

test("rejects missing cards, unsafe endpoints and invalid duplicate rules without replacing settings", async () => {
  const run = reader(await create());
  for (const json of [
    null,
    {},
    settings({ ...anki, server: "file:///tmp/x" }),
    settings({ ...anki, server: "https://remote.invalid" }),
    settings({ ...anki, cardFormats: [] }),
    settings({ ...anki, duplicateBehavior: "typo" }),
  ]) {
    await expect(run({ type: "importAnki", json }, progress)).rejects.toThrow();
  }
  expect(writeFile).not.toHaveBeenCalled();
});
