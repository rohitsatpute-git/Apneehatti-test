#!/usr/bin/env python3
"""Stepping cycle generator.

Walk an integer iterable as a circle, jumping `step` positions each time.
Yields `(idx, pass_num, elem)` forever (or until a finite empty iterable).

`idx` is the 0-based count of yielded items.
`pass_num` starts at 1 and increases each time the walk wraps past the end
of the original sequence.
`elem` is the value at the current position.

The iterable may be a one-shot generator or infinite; elements are cached
lazily so later passes can reuse them without requiring a sequence type.
"""

from typing import Iterable, Iterator, Tuple


def stepping_cycle(
    iterable: Iterable[int], step: int
) -> Iterator[Tuple[int, int, int]]:
    cache = []
    source = iter(iterable)
    exhausted = False
    idx = 0
    pos = 0

    while True:
        if not exhausted:
            while len(cache) <= pos:
                try:
                    cache.append(next(source))
                except StopIteration:
                    exhausted = True
                    break

        if not cache:
            return

        if exhausted:
            n = len(cache)
            yield (idx, pos // n + 1, cache[pos % n])
        else:
            yield (idx, 1, cache[pos])

        idx += 1
        pos += step


if __name__ == "__main__":
    iterable_expr = input().strip()
    step = int(input().strip())
    count = int(input().strip())

    iterable = eval(iterable_expr)
    gen = stepping_cycle(iterable, step)
    for _ in range(count):
        idx, pass_num, elem = next(gen)
        print(idx, pass_num, elem)
