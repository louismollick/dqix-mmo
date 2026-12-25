import { firstEndingAfter, lzOrigin, type Origin } from "@dqix/wire/art";

function clip(o: Origin, start: number, end: number, delta = 0): Origin {
  return { start: start + delta, end: end + delta, archive: o.archive, offset: o.offset + start - o.start };
}

/** Sorted non-overlapping spans. These are candidates only. Direct writes to
 * a texture can change it, so the encoder must still compare the actual bytes. */
export class Origins {
  ranges: Origin[] = [];

  *overlapping(start: number, end: number) {
    for (let i = firstEndingAfter(this.ranges, start); ; i++) {
      const span = this.ranges[i];
      if (!span || span.start >= end) return;
      yield span;
    }
  }

  read(start: number, length: number, offset: number, archive = 0) {
    if (length > 0) this.#replace(start, start + length, [{ start, end: start + length, offset, archive }]);
  }

  decompress(src: number, dst: number, length: number) {
    // A loader can assemble one header with several smaller transfers.
    let at = src;
    let first: Origin | undefined;
    for (const span of this.overlapping(src, src + 4)) {
      first ??= span;
      if (
        span.start > at ||
        span.archive < 0 ||
        span.archive >= 2 ** 28 ||
        span.archive !== first.archive ||
        span.offset - span.start !== first.offset - first.start
      )
        break;
      at = span.end;
      if (at >= src + 4)
        return this.read(dst, length, 0, lzOrigin(first.archive, first.offset + src - first.start));
    }
    this.copy(0, dst, length);
  }

  copy(src: number, dst: number, length: number) {
    if (src === dst || !length) return;
    const spans: Origin[] = [];
    if (src)
      for (const o of this.overlapping(src, src + length))
        spans.push(clip(o, Math.max(src, o.start), Math.min(src + length, o.end), dst - src));
    this.#replace(dst, dst + length, spans);
  }

  #replace(start: number, end: number, spans: Origin[]) {
    const first = firstEndingAfter(this.ranges, start);
    let last = first;
    while (last < this.ranges.length && (this.ranges[last]?.start ?? end) < end) last++;
    if (last > first) {
      const left = this.ranges[first],
        right = this.ranges[last - 1];
      if (left && left.start < start) spans.unshift(clip(left, left.start, start));
      if (right && right.end > end) spans.push(clip(right, end, right.end));
    } else if (!spans.length) return;
    this.ranges.splice(first, last - first, ...spans);
  }
}
