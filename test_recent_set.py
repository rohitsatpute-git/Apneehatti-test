#!/usr/bin/env python3
import io
import unittest
from unittest.mock import patch

from recent_set import RecentSet, main


class RecentSetTests(unittest.TestCase):
    def test_example_1(self):
        rs = RecentSet(3)
        self.assertTrue(rs.add("a"))
        self.assertTrue(rs.add("b"))
        self.assertTrue(rs.add("c"))
        self.assertTrue(rs.add("d"))
        self.assertEqual(str(rs), "[b, c, d]")
        self.assertFalse("a" in rs)
        self.assertTrue("d" in rs)
        self.assertEqual(len(rs), 3)
        self.assertEqual(list(rs), ["b", "c", "d"])

    def test_duplicate_is_rejected_and_does_not_refresh_order(self):
        rs = RecentSet(2)
        self.assertTrue(rs.add("a"))
        self.assertTrue(rs.add("b"))
        self.assertFalse(rs.add("a"))
        self.assertEqual(list(rs), ["a", "b"])
        self.assertTrue(rs.add("c"))
        self.assertEqual(list(rs), ["b", "c"])
        self.assertFalse("a" in rs)

    def test_repr_uses_python_list_quotes(self):
        rs = RecentSet(3)
        rs.add("a")
        rs.add("b")
        self.assertEqual(repr(rs), "RecentSet(capacity=3, items=['a', 'b'])")

    def test_empty_str_and_len(self):
        rs = RecentSet(5)
        self.assertEqual(str(rs), "[]")
        self.assertEqual(len(rs), 0)
        self.assertEqual(list(rs), [])

    def test_capacity_one(self):
        rs = RecentSet(1)
        self.assertTrue(rs.add("x"))
        self.assertTrue(rs.add("y"))
        self.assertEqual(list(rs), ["y"])
        self.assertFalse("x" in rs)

    def test_stdin_example_1(self):
        stdin = "\n".join(
            [
                "3",
                "7",
                "ADD a",
                "ADD b",
                "ADD c",
                "ADD d",
                "STR",
                "CONTAINS a",
                "CONTAINS d",
                "",
            ]
        )
        with patch("sys.stdin", io.StringIO(stdin)), patch("sys.stdout", io.StringIO()) as stdout:
            main()
        self.assertEqual(
            stdout.getvalue(),
            "True\nTrue\nTrue\nTrue\n[b, c, d]\nFalse\nTrue\n",
        )


if __name__ == "__main__":
    unittest.main()
