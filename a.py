# https://github.com/foobarkok/atcoder-template
# python3 a.py
# pypy -X int_max_str_digits=0 a.py

# import atcoder as at
import sys

# from collections import deque
# from itertools import permutations

# from atcoder.dsu import DSU
# from sortedcontainers import SortedDict, SortedList, SortedSet

sys.setrecursionlimit(10**6)
sys.set_int_max_str_digits(0)


def input(*args):
    if args:
        return __builtins__.input(*args)
    return sys.stdin.readline().rstrip()
