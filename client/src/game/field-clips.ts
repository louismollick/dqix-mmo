import { Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { ModelRecord } from "@dqix/wire/model";
import { dictionary, name } from "@dqix/wire/model/materials";

export type FieldClip = {
  bytes: Uint8Array;
  tracks: Uint16Array;
  frames: number;
  joint: boolean;
  texture: Uint8Array | undefined;
};

function names(d: DataView, at: number) {
  const table = at + d.getUint16(at + 6, true);
  let next = table + d.getUint16(table + 2, true);
  return dictionary(d, at, () => {
    const id = name(d, next);
    next += 16;
    return id;
  });
}

// The skeleton uses the target encoded in each track. Material, pattern
// and texture transform tracks instead bind by the model's material names.
export function fieldClip(model: Uint8Array, bytes: Uint8Array, texture?: Uint8Array): FieldClip {
  const d = view(bytes),
    m = view(model),
    joint = bytes[0] === 74,
    pattern = d.getUint32(0, true) === 0x5450004d;
  const tracks = new Uint16Array(m.getUint8(joint ? 23 : 24));
  if (joint) {
    for (let i = 0; i < d.getUint16(6, true); i++)
      tracks[i] = 256 + d.getUint8(d.getUint16(20 + 2 * i, true) + 3);
  } else {
    const materials = names(m, m.getUint32(8, true) + 4);
    for (const [i, key] of names(d, pattern ? 12 : 8).entries()) {
      const index = materials.indexOf(key);
      if (index >= 0) tracks[index] = 256 + i;
    }
  }
  return { bytes, tracks, joint, texture: pattern ? texture : undefined, frames: d.getUint16(4, true) };
}

export function animateFieldClips(
  record: ModelRecord,
  resources: Map<number, Uint8Array>,
  clips: FieldClip[],
  elapsed: number,
  actionTime?: number,
) {
  for (const { bytes, tracks, joint, texture, frames } of clips) {
    const handle = resources.size + 1;
    resources.set(handle, bytes);
    if (texture) resources.set(handle + 1, texture);
    const target = joint ? record.joints : record.materials;
    // Nitro3D's AddAnimationToList leaves the first equal-priority
    // animation in place and inserts later ones immediately after it.
    target.clips.splice(1, 0, {
      handle,
      // An Object3D shares its action timer across all clips. A short
      // material track can hold its last frame until the action ends.
      time: actionTime ?? elapsed % (frames * Q),
      weight: Q,
      texture: texture ? handle + 1 : 0,
      tracks,
    });
  }
}
