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
    phase?: "enter" | "loop" | "exit";
    rate?: number;
  };
  body:
    | { kind: "hero" | "companion" | "guest" | "visitor" | "ghost"; look: Look }
    | { kind: "npc"; style: string }
    | { kind: "monster"; species: number; scale: number };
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
    minimap: string;
    time: number;
    props: Placement[];
    floor?: {
      environment: number;
      level: number;
      cells: { index: number; group: number; yaw: number }[];
      revealed: { index: number; variant: number }[];
      stairs: (Point & { up: boolean; group: number; yaw: number })[];
    };
    chests: (Point & { id: number; yaw: number; lid: number; blue: boolean; closed: boolean })[];
  };
  ship?: Point & { yaw: number; scale: number; aboard: boolean };
  actors: FieldActor[];
  leader: string;
  steering: number;
  prompt?: { kind: number; icon: number; target: string };
  contacts?: {
    pieces: Piece[];
    pose: Pose;
    blockers: Blocker[];
    accepted: number;
    step: boolean;
    paused: boolean;
  };
};
