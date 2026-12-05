/**
 * A shadow host that a newer slot replaced (SIGTERM from the VPS deploy
 * script's `commit`, outside this repo: .github/workflows/deploy.yml): it
 * goes on serving whatever still reaches it, lets go of games idle for
 * `idleMs` (a hidden tab: its last save is stored as it leaves), and calls
 * `exit` once nothing is left (`empty`: no socket, game, starting game or
 * Visit; a game ends only after its last save is stored). Checks every `everyMs`.
 */
export function drain(o: {
  sessions: () => Iterable<{ heard: number; leave(why: string): void }>;
  empty: () => boolean;
  exit: () => void;
  idleMs: number;
  everyMs?: number;
  now?: () => number;
}): () => void {
  const now = o.now ?? Date.now;
  const check = () => {
    for (const s of o.sessions())
      if (now() - s.heard >= o.idleMs) s.leave("let go: idle while the host drained");
    if (o.empty()) {
      clearInterval(timer);
      o.exit();
    }
  };
  const timer = setInterval(check, o.everyMs ?? 5000);
  check();
  return check;
}
