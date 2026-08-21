#!/usr/bin/env python3
"""Fixed-capacity unique collection that evicts the oldest item on overflow."""

from collections import OrderedDict
from typing import Iterator, Optional


class RecentSet:
    def __init__(self, capacity: int) -> None:
        self.capacity = capacity
        self.items: OrderedDict[str, None] = OrderedDict()

    def add(self, item: str) -> bool:
        if item in self.items:
            return False
        self.items[item] = None
        if len(self.items) > self.capacity:
            self.items.popitem(last=False)
        return True

    def __contains__(self, item: object) -> bool:
        return item in self.items

    def __len__(self) -> int:
        return len(self.items)

    def __iter__(self) -> Iterator[str]:
        return iter(self.items)

    def __repr__(self) -> str:
        return f"RecentSet(capacity={self.capacity}, items={list(self.items)!r})"

    def __str__(self) -> str:
        return "[" + ", ".join(self.items) + "]"


def main() -> None:
    capacity = int(input().strip())
    n = int(input().strip())
    recent = RecentSet(capacity)

    for _ in range(n):
        parts = input().split()
        op = parts[0]
        arg: Optional[str] = parts[1] if len(parts) > 1 else None

        if op == "ADD":
            print(recent.add(arg))
        elif op == "CONTAINS":
            print(arg in recent)
        elif op == "LEN":
            print(len(recent))
        elif op == "ITER":
            print(*recent)
        elif op == "REPR":
            print(repr(recent))
        elif op == "STR":
            print(str(recent))


if __name__ == "__main__":
    main()
