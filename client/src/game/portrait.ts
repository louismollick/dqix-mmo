import { MODEL_CONFIG } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { ModelDraw } from "@dqix/wire/model/drawing";
import type { DisplayGhost } from "@dqix/wire/stream";
import type { Rig } from "./appearance.ts";

type Eye = readonly [number, number, number];
const fullBody: Eye = [13 * 4096, 15.5 * 4096, 0x42ccc];
const closeUp: Eye = [9 * 4096, 18.5 * 4096, 47 * 4096];
const dressingRoom: Eye = [0xb666, 0xa800, 0x42ccc];

export const front = (78 * Math.PI) / 2048;

// Both previews use the same perspective and light rig. Each independently
// animated garment starts from the camera, with the torso's rotation and pose.
export function portrait(
  rig: Rig,
  camera: "body" | "face" | "equipment" = "equipment",
  angle = front,
  time = 4096,
): DisplayGhost {
  const eye = camera === "body" ? fullBody : camera === "face" ? closeUp : dressingRoom;
  const { parts, width, height, motion, slots } = rig;
  const words: number[] = [];
  const models = new Map<number, ModelDraw>();
  function draw(data: Uint8Array | undefined, animated = false) {
    if (!data) return;
    const resources = new Map([[1, data]]);
    if (animated) resources.set(2, motion);
    const at = words.length;
    words.push(MODEL);
    models.set(at, {
      resources,
      record: {
        model: 1,
        flags: 0,
        single: undefined,
        hook: 0,
        refresh: true,
        upright: [0, 4096, 0],
        joints: {
          model: 1,
          clips: animated
            ? [
                {
                  handle: 2,
                  time,
                  weight: 4096,
                  texture: 0,
                  tracks: Uint16Array.from({ length: motion[6] ?? 0 }, (_, i) => 256 + i),
                },
              ]
            : [],
        },
        materials: {
          model: 1,
          diffuse: camera === "equipment" ? 0x7fff : 0x4210c210,
          specular: 0x4210c210,
          polygon: 0x1f008f,
          clips: [],
        },
        end: at + 1,
      },
    });
  }
  function root(data: Uint8Array | undefined) {
    if (!data) return;
    const c = Math.round(4096 * Math.cos(angle)),
      s = Math.round(4096 * Math.sin(angle));
    words.push(
      MODEL_CONFIG,
      11584,
      0,
      0,
      0,
      0,
      15444,
      0,
      0,
      0,
      0,
      -4117,
      -4096,
      0,
      0,
      -8213,
      0,
      4096,
      0,
      0,
      0,
      4096,
      0,
      0,
      0,
      4096,
      -eye[0],
      -eye[1],
      -eye[2],
      0x2d8b62d8,
      0x40000200,
      0x800001ff,
      0xc0080000,
      0x7fff,
      0x4000001f,
      0x800003e0,
      0xc0007c00,
      0xbfff0000,
      0xc19,
      c,
      0,
      -s,
      0,
      4096,
      0,
      s,
      0,
      c,
      0,
      0,
      0,
      0x31b,
      width,
      height,
      width,
      0x113,
      1,
    );
    draw(data, true);
  }
  function attach(bone: string) {
    const slot = slots.get(bone);
    if (slot === undefined) return false;
    words.push(0x114, slot);
    return true;
  }
  root(parts.torso);
  if (attach("head")) {
    const inverse = Math.round(4096 ** 2 / width);
    words.push(0x31b, inverse, Math.round(4096 ** 2 / height), inverse);
    draw(parts.face);
    draw(parts.hair);
    draw(parts.helmet);
    if (parts.weapon) {
      if (rig.paired) {
        if (attach("arm2R")) draw(parts.weapon);
        if (attach("arm2L")) {
          words.push(0x91a, -4096, 0, 0, 0, 4096, 0, 0, 0, -4096);
          draw(parts.weapon);
        }
      } else if (attach("weaponR")) draw(parts.weapon);
    }
    if (parts.shield && attach("weaponL")) draw(parts.shield);
  }
  if (camera !== "face") root(parts.feet);
  root(parts.legs);
  root(parts.arms);
  words.push(0x150, 1);
  return { drawing: Uint32Array.from(words), models, textures: rig.textures };
}
