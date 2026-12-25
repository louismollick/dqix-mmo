import {
  createAnkiConnectTransport,
  createDisplayController,
  type ProfileOptions,
  type Yomitan,
} from "yomitan-core";
import type { Result } from "./dictionary";
import { readBlob, writeFile } from "./storage";

function object(value: unknown): Record<string, unknown> {
  if (!value || typeof value !== "object" || Array.isArray(value))
    throw new Error("Invalid Yomitan settings");
  return value as Record<string, unknown>;
}

function termFormat(anki: ProfileOptions["anki"]) {
  const format = anki.cardFormats.find(
    ({ type, deck, model, fields }) =>
      type === "term" &&
      deck.trim() &&
      model.trim() &&
      Object.values(fields).some((field) => field.value?.trim()),
  );
  if (!format || Object.values(format.fields).some((field) => typeof field.value !== "string")) {
    throw new Error("Set up a term card in Yomitan first");
  }
  return format;
}

function localServer(server: unknown) {
  if (typeof server !== "string") throw new Error("Missing Anki server");
  const url = new URL(server);
  if (
    !["http:", "https:"].includes(url.protocol) ||
    url.username ||
    url.password ||
    !["localhost", "127.0.0.1", "[::1]"].includes(url.hostname)
  )
    throw new Error("Choose a local AnkiConnect server.");
  return url;
}

// Migrating the whole export into the live profile disables dictionaries missing from it.
export async function importSettings(client: Yomitan, json: unknown) {
  const options = object(object(json).options ?? json);
  const index = options.profileCurrent ?? 0;
  if (!Array.isArray(options.profiles) || typeof index !== "number" || !Number.isInteger(index)) {
    throw new Error("Invalid Yomitan profile");
  }
  const selected = object(object(options.profiles[index]).options);
  const raw = object(selected.anki);
  const url = localServer(raw.server);

  const {
    version,
    options: { anki },
  } = await client.profile.migrate({
    version: options.version ?? (await client.profile.defaults()).version,
    options: selected,
  });
  // Yomitan repairs invalid fields silently. Never silently change credentials or duplicate behavior.
  for (const key of [
    "apiKey",
    "duplicateScope",
    "duplicateScopeCheckAllModels",
    "duplicateBehavior",
    "checkForDuplicates",
  ] as const) {
    if (key in raw && raw[key] !== anki[key]) throw new Error("Invalid Anki settings");
  }
  if ("tags" in raw && (!Array.isArray(raw.tags) || raw.tags.some((tag) => typeof tag !== "string"))) {
    throw new Error("Invalid Anki tags");
  }
  const { deck } = termFormat(anki);
  const revision = crypto.randomUUID();
  await writeFile("anki.json", new Blob([JSON.stringify({ revision, version, options: { anki } })]));
  return { server: url.host, deck, revision };
}

export async function addNote(
  client: Yomitan,
  { entry, sentence }: Result,
  screenshot: Blob | null,
  revision: string,
) {
  const settings = await readBlob("anki.json");
  if (!settings) throw new Error("Import your Yomitan settings first");
  const profile = client.profile.get();
  const stored = object(JSON.parse(await settings.text()));
  if (!revision || stored.revision !== revision) throw new Error("Anki settings changed. Reopen the reader.");
  const saved = await client.profile.migrate(stored);
  profile.options.anki = saved.options.anki;
  // A dictionary lookup and a card must never fetch audio from external sources.
  profile.options.audio.sources = [];
  profile.options.audio.enableDefaultAudioSources = false;
  const {
    options: { anki },
  } = await client.profile.set(profile);
  localServer(anki.server);
  const transport = createAnkiConnectTransport({
    server: anki.server,
    apiKey: anki.apiKey || null,
    fetch: (url, init) =>
      fetch(url, {
        ...init,
        credentials: "omit",
        referrerPolicy: "no-referrer",
        redirect: "error",
        signal: AbortSignal.timeout(15000),
      }),
  });
  const controller = createDisplayController(client, { anki: transport });
  await controller.addNote(
    entry,
    anki.cardFormats.indexOf(termFormat(anki)),
    {
      // Segment boundaries count UTF-16 units. Yomitan's cloze template slices code points.
      sentence: { text: sentence.text, offset: [...sentence.text.slice(0, sentence.offset)].length },
      fullQuery: sentence.text,
      documentTitle: "",
    },
    {},
    screenshot ? { screenshot: { data: screenshot, mediaType: screenshot.type } } : undefined,
  );
}
