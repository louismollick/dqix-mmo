# /// script
# requires-python = ">=3.12"
# dependencies = ["pymobiledevice3==11.70.0"]
# ///
"""
What an iPhone's hardware is doing, for e2e/iphone.ts meter(): one JSON line
on stdout per sample, until stopped. Over the cable or Wi-Fi, whichever
the phone is paired over; no root, no Xcode (pymobiledevice3: its DVT
services, which Instruments uses, through its own tunnel to the phone).

  {"t": "proc", "procs": [{"pid", "name", "cpu", "mb"}]}  Safari's processes (WebKit's and
      MobileSafari): CPU over the last second (100 = a core), footprint in MB (what iOS kills
      a tab over). Every second.
  {"t": "gpu", "busy", "renderer", "tiler", "fps"}  the GPU's utilization (%, the whole phone)
      and the screen's compositor frame rate. About every second.
  {"t": "battery", "mA", "mV", "c", "plugged"}  the battery's current (negative: drawn),
      voltage, temperature (degrees C), and whether a cable feeds it. Every second.
  {"t": "error", "error"}  then it exits 1.

  uv run --script e2e/iphone-meter.py <udid>
"""

import asyncio
import json
import sys

from pymobiledevice3.lockdown import create_using_usbmux
from pymobiledevice3.remote.rsd_tunnel import PreferredRsdTunnel
from pymobiledevice3.services.diagnostics import DiagnosticsService
from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.graphics import Graphics
from pymobiledevice3.services.dvt.instruments.sysmontap import Sysmontap


def out(line: dict) -> None:
    print(json.dumps(line), flush=True)


def safari_process(name: str) -> bool:
    return name.startswith("com.apple.WebKit.") or name == "MobileSafari"


async def processes(dvt: DvtProvider) -> None:
    tap = Sysmontap(dvt, ["pid", "name", "cpuUsage", "physFootprint"], ["vmFreeCount"], interval_ms=1000)
    async with tap:
        async for procs in tap.iter_processes():
            out({
                "t": "proc",
                "procs": [
                    {"pid": p["pid"], "name": p["name"], "cpu": p["cpuUsage"] or 0, "mb": (p["physFootprint"] or 0) / 2**20}
                    for p in procs
                    if safari_process(p["name"] or "")
                ],
            })


async def gpu(dvt: DvtProvider) -> None:
    async with Graphics(dvt) as g:
        async for s in g:
            if isinstance(s, dict) and "Device Utilization %" in s:
                out({
                    "t": "gpu",
                    "busy": s["Device Utilization %"],
                    "renderer": s.get("Renderer Utilization %"),
                    "tiler": s.get("Tiler Utilization %"),
                    "fps": s.get("CoreAnimationFramesPerSecond"),
                })


async def battery(udid: str) -> None:
    # (a classic lockdown service: through usbmuxd, which reaches a phone paired over Wi-Fi too)
    lockdown = await create_using_usbmux(serial=udid)
    async with lockdown:
        d = DiagnosticsService(lockdown=lockdown)
        while True:
            b = await d.get_battery() or {}
            out({
                "t": "battery",
                "mA": b.get("InstantAmperage"),
                "mV": b.get("Voltage"),
                "c": (b.get("Temperature") or 0) / 100,
                "plugged": bool(b.get("ExternalConnected")),
            })
            await asyncio.sleep(1)


async def main(udid: str) -> None:
    async with PreferredRsdTunnel(serial=udid) as rsd, DvtProvider(rsd) as dvt:
        await asyncio.gather(processes(dvt), gpu(dvt), battery(udid))


if __name__ == "__main__":
    try:
        asyncio.run(main(sys.argv[1]))
    except KeyboardInterrupt:
        pass
    except Exception as e:  # (one line the bench can show, not a traceback)
        out({"t": "error", "error": f"{type(e).__name__}: {e}"})
        sys.exit(1)
