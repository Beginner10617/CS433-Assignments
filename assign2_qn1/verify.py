#!/usr/bin/env python3
import sys


def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <file>")
        sys.exit(1)
    passed = True
    file = open(sys.argv[1], "r")
    line = file.readline()
    file.close()
    outp = line.split()
    outp = [int(i) for i in outp]
    n_times_P = len(outp)
    P = outp.count(1)
    n = n_times_P // P
    print(f"n = {n} P = {P}")
    for i in range(1, n + 1):
        if outp.count(i) != P:
            print(f"count({i}) = {outp.count(i)}")
            passed = False
    if passed:
        print("PASSED")
    else:
        print("FAILED")
    return


main()
