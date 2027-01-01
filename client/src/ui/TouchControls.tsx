import { type PointerEvent, type ReactNode, useEffect, useRef, useState, useSyncExternalStore } from "react";
import { DS_BIT, type DsButton } from "../game/input";
import { touchMode, touchPad } from "../game/touch";
import { gamePoint } from "./turn";

/** How far the knob goes from the stick's centre (CSS px): there, the stick is pushed all the way. */
const REACH = 35;
/** Closer to the centre than this, the stick is let go (a resting thumb doesn't walk). */
const DEAD = 6;

/**
 * The on-screen controls of a touch screen (game/touch.ts): a stick on the
 * left that appears where the thumb lands (it walks any way, and moves the
 * cursor in menus); A, B, X (Menu) and Y (Map) on the right; L and R turn
 * the camera. Each control follows its own finger,
 * so walking and pressing A go together. Hidden while a text field is typed
 * in (chat): its buttons let go.
 */
export function TouchControls({ sort }: { sort: boolean }) {
  const on = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  const [typing, setTyping] = useState(false);
  const [pad, setPad] = useState(0);
  useEffect(() => {
    // Switching apps can swallow pointerup. Drop the captured pointers,
    // the stick's origin and the highlighted buttons along with the input.
    const reset = () => {
      touchPad.clear();
      setPad((n) => n + 1);
    };
    addEventListener("blur", reset);
    addEventListener("orientationchange", reset);
    document.addEventListener("visibilitychange", reset);
    return () => {
      removeEventListener("blur", reset);
      removeEventListener("orientationchange", reset);
      document.removeEventListener("visibilitychange", reset);
    };
  }, []);
  useEffect(() => {
    const focus = () =>
      setTyping(
        document.activeElement instanceof HTMLInputElement ||
          document.activeElement instanceof HTMLTextAreaElement,
      );
    addEventListener("focusin", focus);
    addEventListener("focusout", focus);
    return () => {
      removeEventListener("focusin", focus);
      removeEventListener("focusout", focus);
    };
  }, []);
  const root = useRef<HTMLDivElement>(null);
  const shown = on && !typing;
  useEffect(() => {
    if (!shown) touchPad.clear();
    // Quick taps make iOS select the nearest text and open its menu over
    // the stick. React listens passively, so it cannot stop that.
    const node = root.current;
    const stop = (e: TouchEvent) => e.preventDefault();
    node?.addEventListener("touchstart", stop, { passive: false });
    return () => node?.removeEventListener("touchstart", stop);
  }, [shown, pad]);
  if (!shown) return null;
  return (
    <div key={pad} ref={root} className="touch-controls contents select-none [&>*]:z-[15]">
      <Stick />
      <Button b="l" className="bottom-[164px] left-4 h-[30px] w-11 rounded-[9px] text-[13px]">
        L
      </Button>
      <div className="touch-buttons pointer-events-none absolute right-0 bottom-0 h-[194px] w-[162px]">
        {sort && (
          <Button b="select" className="right-[158px] bottom-[164px] h-[30px] w-11 rounded-[9px] text-[13px]">
            Sort
          </Button>
        )}
        <Button b="r" className="right-[106px] bottom-[164px] h-[30px] w-11 rounded-[9px] text-[13px]">
          R
        </Button>
        <Button b="a" className="right-6 bottom-10 size-[74px] rounded-full text-2xl">
          A
        </Button>
        <Button b="b" className="right-[110px] bottom-[22px] size-[52px] rounded-full text-lg">
          B
        </Button>
        <Button b="x" className="right-[106px] bottom-[92px] size-[46px] rounded-full text-xs leading-none">
          X<small className="text-[10px]">Menu</small>
        </Button>
        <Button b="y" className="right-12 bottom-[130px] size-[46px] rounded-full text-xs leading-none">
          Y<small className="text-[10px]">Map</small>
        </Button>
      </div>
    </div>
  );
}

/** The controls' look: see-through, rimmed like the game's windows; gold while held. */
const LOOK =
  "border-[2.5px] border-rim/75 bg-[rgb(8_9_18/.38)] shadow-[0_0_0_1px_rgb(0_0_0/.45)] [text-shadow:0_1px_2px_#000]";

/** One DS button: held while its finger is down. */
function Button({ b, className, children }: { b: DsButton; className: string; children: ReactNode }) {
  const [down, setDown] = useState(false);
  const bit = DS_BIT[b];
  const fingers = useRef(new Map<number, string>());
  const up = (e: PointerEvent) => {
    if (!fingers.current.delete(e.pointerId) || fingers.current.size) return;
    touchPad.release(bit);
    setDown(false);
  };
  useEffect(() => {
    // A new primary touch means all previous fingers lifted, even if
    // their releases went missing and this gesture starts elsewhere.
    const start = (e: globalThis.PointerEvent) => {
      if (!e.isPrimary || e.pointerType !== "touch" || !fingers.current.size) return;
      for (const [id, type] of fingers.current) if (type === "touch") fingers.current.delete(id);
      if (!fingers.current.size) {
        touchPad.release(bit);
        setDown(false);
      }
    };
    addEventListener("pointerdown", start, true);
    return () => {
      removeEventListener("pointerdown", start, true);
      touchPad.release(bit);
    };
  }, [bit]);
  return (
    <div
      data-button={b}
      className={`pointer-events-auto absolute flex flex-col items-center justify-center font-extrabold ${LOOK} ${down ? "border-gold bg-[rgb(242_193_58/.45)]" : ""} ${className}`}
      onPointerDown={(e) => {
        e.preventDefault();
        e.currentTarget.setPointerCapture(e.pointerId);
        fingers.current.set(e.pointerId, e.pointerType);
        if (fingers.current.size > 1) return;
        touchPad.press(bit);
        setDown(true);
      }}
      onPointerUp={up}
      onPointerCancel={up}
      onLostPointerCapture={up}
    >
      {children}
    </div>
  );
}

/**
 * The stick: its area is the lower left of the screen; the stick shows at its
 * rest spot until a thumb lands, then centres on it and follows the thumb up
 * to REACH away.
 */
function Stick() {
  // React positions the ring once on contact. Only the small knob layer moves.
  const [thumb, setThumb] = useState<{ id: number; x: number; y: number } | null>(null);
  const knob = useRef<HTMLDivElement>(null);
  useEffect(() => () => touchPad.stick(0, 0), []);
  /** A finger's point in the area (its layout offsets: unturned, like gamePoint's). */
  const inArea = (e: PointerEvent<HTMLElement>) => {
    const p = gamePoint(e.clientX, e.clientY);
    return { x: p.x - e.currentTarget.offsetLeft, y: p.y - e.currentTarget.offsetTop };
  };
  const move = (e: PointerEvent<HTMLElement>) => {
    if (!thumb || e.pointerId !== thumb.id) return;
    const p = inArea(e);
    let dx = p.x - thumb.x;
    let dy = p.y - thumb.y;
    const d = Math.hypot(dx, dy);
    if (d > REACH) {
      dx = (dx / d) * REACH;
      dy = (dy / d) * REACH;
    }
    if (knob.current) knob.current.style.transform = `translate3d(${dx}px,${dy}px,0)`;
    const push = d < DEAD ? 0 : 32767 / REACH;
    touchPad.stick(Math.round(dx * push), Math.round(dy * push));
  };
  const up = (e: PointerEvent) => {
    if (e.pointerId !== thumb?.id) return;
    if (knob.current) knob.current.style.transform = "";
    setThumb(null);
    touchPad.stick(0, 0);
  };
  return (
    <div
      className="stick-area pointer-events-auto absolute bottom-0 left-0 h-[62%] w-[45%]"
      onPointerDown={(e) => {
        if (thumb) return;
        e.preventDefault();
        e.currentTarget.setPointerCapture(e.pointerId);
        setThumb({ id: e.pointerId, ...inArea(e) });
      }}
      onPointerMove={move}
      onPointerUp={up}
      onPointerCancel={up}
      onLostPointerCapture={up}
    >
      {thumb ? (
        <StickDrawn handle={knob} x={thumb.x} y={thumb.y} ring={124} knob={54} />
      ) : (
        <StickDrawn rest ring={112} knob={50} />
      )}
    </div>
  );
}

/** The stick's ring and knob: centred on (x, y) of its area, or at rest in the area's lower left. */
function StickDrawn(props: {
  handle?: React.Ref<HTMLDivElement>;
  x?: number;
  y?: number;
  rest?: boolean;
  ring: number;
  knob: number;
}) {
  const { ring, knob } = props;
  const place = props.rest ? {} : { left: (props.x ?? 0) - ring / 2, top: (props.y ?? 0) - ring / 2 };
  return (
    <div
      className={`pointer-events-none absolute rounded-full border-[2.5px] border-rim/55 bg-[rgb(8_9_18/.25)] ${props.rest ? "stick-rest left-7 bottom-12 opacity-60" : ""}`}
      style={{ ...place, width: ring, height: ring, transform: "translateZ(0)" }}
    >
      <div
        ref={props.handle}
        className="absolute rounded-full border-[2.5px] border-rim/90 bg-rim/55 shadow-[0_0_0_1px_rgb(0_0_0/.45)]"
        style={{
          willChange: !props.rest ? "transform" : undefined,
          width: knob,
          height: knob,
          left: (ring - knob) / 2 - 2.5,
          top: (ring - knob) / 2 - 2.5,
        }}
      />
    </div>
  );
}
