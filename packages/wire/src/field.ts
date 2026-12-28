import type { Blocker, Piece, Point, Pose } from "@dqix/rom/walk";
import type { Look } from "./appearance.ts";

export type FieldActor = Point & {
  id: string;
  yaw: number;
  height: number;
  activity: {
    kind: "idle" | "run" | "walk" | "climb" | "ride" | "gesture" | "script";
    start: number;
    speed: number;
  };
  body:
    | { kind: "hero" | "companion" | "guest" | "visitor" | "ghost"; look: Look }
    | { kind: "npc"; style: string }
    | { kind: "monster"; species: number };
};

export type Placement = Point & {
  group: number;
  entry: number;
  yaw: number;
  scale: Point;
};

export type Field = {
  tick: number;
  place: {
    id: number;
    map: string;
    time: number;
    props: Placement[];
    floor?: {
      environment: number;
      level: number;
      cells: { index: number; group: number; yaw: number }[];
      revealed: number[];
      stairs: (Point & { up: boolean; group: number; yaw: number })[];
    };
    chests: (Point & { id: number; yaw: number; lid: number; blue: boolean; closed: boolean })[];
  };
  actors: FieldActor[];
  leader: string;
  steering: number;
  prompt?: { kind: number; target: string };
  contacts?: {
    pieces: Piece[];
    pose: Pose;
    blockers: Blocker[];
    accepted: number;
    step: boolean;
  };
};
