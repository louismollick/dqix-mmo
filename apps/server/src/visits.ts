/** The Visit rooms' Worker: VisitRoom alone, so a deploy doesn't end running Visits (wrangler.visits.jsonc). */
export { VisitRoom } from "./visit-room";

export default { fetch: () => new Response("not found", { status: 404 }) };
