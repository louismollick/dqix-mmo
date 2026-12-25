import { titleName } from "@dqix/wire/collection";
import { useLayoutEffect, useRef, useState } from "react";
import { vocationName } from "../game/vocations";
import type { ChatEvent } from "../game/worker";
import { CollectionPage } from "./Collection";
import { Menu, type MenuItem, NameTab, useModal } from "./kit";

export type Card = Extract<ChatEvent, { type: "card" }> & { at: { x: number; y: number } };

/** Keep the menu in the game's coordinates, including on a turned phone. */
export function HeroCard({ card, items, close }: { card: Card; items: MenuItem[]; close: () => void }) {
  const panel = useModal();
  const box = useRef<HTMLDivElement>(null);
  const [progress, setProgress] = useState(false);
  const { at, hero, collection, tables } = card;
  const title = collection?.titles[0];
  useLayoutEffect(() => {
    const el = box.current,
      parent = el?.parentElement;
    if (!el || !parent) return;
    const position = () => {
      el.style.left = `${Math.max(0, Math.min(at.x, parent.clientWidth - el.offsetWidth - 8))}px`;
      el.style.top = `${Math.max(0, Math.min(at.y + 8, parent.clientHeight - el.offsetHeight - 8))}px`;
    };
    position();
    const observer = new ResizeObserver(position);
    observer.observe(parent);
    observer.observe(el);
    return () => observer.disconnect();
  }, [at]);
  return (
    <dialog
      ref={panel}
      aria-label="Hero card"
      onCancel={close}
      onKeyDown={(e) => {
        if (e.repeat && (e.key === "Enter" || e.key === " ")) e.preventDefault();
        e.stopPropagation();
      }}
      className="fixed inset-0 h-dvh max-h-none w-screen max-w-none bg-transparent text-white backdrop:bg-transparent"
    >
      <div
        className={`turns relative h-full touch-pan-y overflow-auto overscroll-contain ${progress ? "bg-black/60" : ""}`}
        onPointerDown={(e) => {
          if (e.target === e.currentTarget) close();
        }}
      >
        {progress && collection ? (
          <CollectionPage hero={{ hero, collection }} tables={tables} onClose={close} />
        ) : (
          <div
            ref={box}
            className="card absolute flex max-w-full items-start gap-2.5 text-[clamp(14px,1vw,17px)]"
          >
            <div className="win relative mt-[19px] min-w-[150px] px-3.5 pt-3 pb-2">
              <NameTab>{hero.name}</NameTab>
              {title && <div className="font-extrabold text-title">{titleName(title)}</div>}
              <div className="font-bold">
                {vocationName(hero.vocation)} Lv {hero.level}
              </div>
            </div>
            <Menu
              className="win menu-inset mt-[19px] py-1.5 pr-3.5 leading-[1.55]"
              items={[
                ...items,
                { label: "Progress", disabled: !collection, onClick: () => setProgress(true) },
              ]}
            />
          </div>
        )}
      </div>
    </dialog>
  );
}
