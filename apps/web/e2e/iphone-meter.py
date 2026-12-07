# /// script
# requires-python = ">=3.12"
# dependencies = ["pymobiledevice3==11.70.0"]
# ///
"""
What an iPhone's hardware is doing, for e2e/iphone.ts meter(): one JSON line
on stdout per sample, until stopped. Over the cable or Wi-Fi, whichever
the phone is paired over; no root, no Xcode (pymobiledevice3: its DVT
services, which Instruments uses, through its own tunnel to the phone).

  {"t": "proc", "procs": [{"pid", "name", "cpu", "mb", "power"}]}  Safari's processes
      (WebKit's and MobileSafari): over the last second, CPU (100 = a core) and energy
      impact (sysmon's powerScore, as Xcode's energy gauge); footprint in MB (what iOS
      kills a tab over). Every second.
  {"t": "gpu", "busy"}  the GPU's utilization, %, the whole phone's. About every second.
  {"t": "battery", "mA", "mV", "c", "plugged"}  a new reading of the battery (iOS updates
      it every 10-20 s): its current (negative: drawn), voltage, temperature (degrees C),
      and whether a cable feeds it. Only readings with all of them.
  {"t": "error", "error"}  then it exits 1.

  uv run --script e2e/iphone-meter.py <udid>
"""

import asyncio
import json
import sys

from pymobiledevice3.lockdown import create_using_usbmux
from pymobiledevice3.remote.rsd_tunnel import PreferredRsdTunnel
from pymobiledevice3.services.diagnostics import BatteryInfo, DiagnosticsService
from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.graphics import Graphics
from pymobiledevice3.services.dvt.instruments.sysmontap import Sysmontap


def out(line: dict) -> None:
    print(json.dumps(line), flush=True)


def safari_process(name: str) -> bool:
    return name.startswith("com.apple.WebKit.") or name == "MobileSafari"


async def processes(dvt: DvtProvider) -> None:
    attrs = ["pid", "name", "cpuUsage", "physFootprint", "powerScore"]
    async with Sysmontap(dvt, attrs, ["vmFreeCount"], interval_ms=1000) as tap:
        async for procs in tap.iter_processes():
            out({
                "t": "proc",
                "procs": [
                    {
                        "pid": p["pid"],
                        "name": p["name"],
                        "cpu": p["cpuUsage"] or 0,
                        "mb": (p["physFootprint"] or 0) / 2**20,
                        "power": p["powerScore"] or 0,
                    }
                    for p in procs
                    if safari_process(p["name"] or "")
                ],
            })


async def gpu(dvt: DvtProvider) -> None:
    async with Graphics(dvt) as g:
        async for s in g:
            if isinstance(s, dict) and "Device Utilization %" in s:
                out({"t": "gpu", "busy": s["Device Utilization %"]})


async def battery(udid: str) -> None:
    # (a classic lockdown service: through usbmuxd, which reaches a phone paired over Wi-Fi too)
    async with await create_using_usbmux(serial=udid) as lockdown:
        d = DiagnosticsService(lockdown=lockdown)
        last = None
        while True:
            raw = await d.get_battery() or {}
            b = BatteryInfo.from_ioregistry(raw)
            fresh = raw.get("UpdateTime") is None or raw.get("UpdateTime") != last
            last = raw.get("UpdateTime")
            values = (b.instant_amperage, b.voltage, b.temperature, b.external_connected)
            if fresh and None not in values:
                out({"t": "battery", "mA": b.instant_amperage, "mV": b.voltage, "c": b.temperature, "plugged": b.external_connected})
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
