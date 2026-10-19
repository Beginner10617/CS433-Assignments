import re
import sys


def main(filename):
    with open(filename, "r") as f:
        lines = f.readlines()

    # Key: (program, ratio) -> time when nthreads = 1
    baseline = {}

    # Parse experiment rows
    pattern = re.compile(
        r"^\s*(Prog\w+)\s+"
        r"(\d+\s+\d+\s+\d+)\s+"
        r"(\d+)\s+"
        r"(\d+)\s*$"
    )

    for line in lines:
        match = pattern.match(line)
        if match:
            prog, ratio, nthreads, time_ns = match.groups()
            if int(nthreads) == 1:
                baseline[(prog, ratio)] = int(time_ns)

    # Add speed-up column to the header
    updated_lines = []

    for line in lines:
        if re.match(r"^\s*Progx\s+", line):
            updated_lines.append(line.rstrip("\n") + "    Speed-up\n")
            continue

        match = pattern.match(line)

        if match:
            prog, ratio, nthreads, time_ns = match.groups()
            time_ns = int(time_ns)
            nthreads = int(nthreads)

            key = (prog, ratio)

            if key not in baseline:
                raise ValueError(f"Missing single-thread baseline for {key}")

            speedup = baseline[key] / time_ns

            updated_lines.append(
                f"{prog:<10} {ratio:<18} {nthreads:<10} {time_ns:<16} {speedup:.4f}\n"
            )
        else:
            updated_lines.append(line)

    with open(filename, "w") as f:
        f.writelines(updated_lines)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <experiment_file>")
        sys.exit(1)

    main(sys.argv[1])
