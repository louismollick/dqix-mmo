/**
 * The Visit rooms' Worker (wrangler.visits.jsonc): VisitRoom alone, so it
 * can keep its code across deploys. A running Visit room can't hibernate (it
 * relays every frame, and holds a socket to the shadow host), so a deploy of
 * the Worker it runs in would end the Visit; this one takes code updates only
 * once a room is done (deferred, up to a day), and deploys only when its code
 * changes. The main Worker reaches the rooms through its VISIT_ROOM binding;
 * this Worker has no route of its own.
 */
export { VisitRoom } from "./visit-room";

export default { fetch: () => new Response("not found", { status: 404 }) };
