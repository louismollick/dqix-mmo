import { SAMPLE_RATE } from "./mixer.ts";

/**
 * Starts the sound of a page. `worklet` is the address of worklet.ts, bundled;
 * `port` leads to `feed` in the ROM's worker. The context runs at the DS's own
 * rate and the browser converts it for the speakers.
 *
 * Browsers keep it suspended until the player touches the page, and phones
 * suspend it in the background. What the server sent meanwhile is stale: each
 * time it starts running, ask the server for a "state" message.
 */
export async function startSound(worklet: string, port: MessagePort) {
  const context = new AudioContext({ sampleRate: SAMPLE_RATE, latencyHint: "interactive" });
  await context.audioWorklet.addModule(worklet);
  const node = new AudioWorkletNode(context, "dqix-sound", { numberOfInputs: 0, outputChannelCount: [2] });
  node.port.postMessage(port, [port]);
  node.connect(context.destination);
  return {
    context,
    stop() {
      context.onstatechange = null;
      // Closing a context with an active source can leave the entire worklet
      // alive. Let it finish a render quantum first, unless audio is suspended.
      const close = () => {
        clearTimeout(timer);
        node.port.onmessage = null;
        void context.close();
      };
      const timer = setTimeout(close, 250);
      node.port.onmessage = close;
      node.port.postMessage(null);
    },
  };
}
