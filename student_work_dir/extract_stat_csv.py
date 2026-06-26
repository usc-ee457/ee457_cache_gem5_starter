import re
import csv
import sys

def parse_results(filename):
    data = {}

    current_algo = None
    current_arg = None

    with open(filename, "r") as f:
        for line in f:
            line = line.strip()

            # Match:
            # Running bubble_sort with argument 16
            m = re.match(r"Running\s./+(\w+)\s+with\s+argument\s+(\d+)", line)
            if m:
                current_algo = m.group(1)
                current_arg = int(m.group(2))

                if current_arg not in data:
                    data[current_arg] = {}

                data[current_arg][current_algo] = {}
                continue

            if current_algo is None:
                continue

            # simSeconds
            m = re.match(r"simSeconds\s+([0-9.eE+-]+)", line)
            if m:
                data[current_arg][current_algo]["sim_us"] = (
                    float(m.group(1)) * 1e6
                )
                continue

            # numInsts
            m = re.match(
                r"system\.cpu\.commitStats0\.numInsts\s+([0-9.eE+-]+)",
                line,
            )
            if m:
                data[current_arg][current_algo]["numInsts"] = int(float(m.group(1)))
                continue

            # miss rate
            m = re.match(
                r"system\.cpu\.dcache\.overallMissRate::total\s+([0-9.eE+-]+)",
                line,
            )
            if m:
                data[current_arg][current_algo]["missRate"] = float(m.group(1))
                continue

            # accesses
            m = re.match(
                r"system\.cpu\.dcache\.overallAccesses::total\s+([0-9.eE+-]+)",
                line,
            )
            if m:
                data[current_arg][current_algo]["accesses"] = int(float(m.group(1)))
                continue

    return data


def write_csv(data, output_file):
    algos = ["bubble_sort", "merge_sort"]

    header = ["arg"]

    for algo in algos:
        header.extend([
            f"{algo}_sim_us",
            f"{algo}_numInsts",
            f"{algo}_missRate",
            f"{algo}_accesses",
        ])

    with open(output_file, "w", newline="") as csvfile:
        writer = csv.writer(csvfile)

        writer.writerow(header)

        for arg in sorted(data.keys()):
            row = [arg]

            for algo in algos:
                entry = data[arg].get(algo, {})

                row.extend([
                    entry.get("sim_us", ""),
                    entry.get("numInsts", ""),
                    entry.get("missRate", ""),
                    entry.get("accesses", ""),
                ])

            writer.writerow(row)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage:")
        print("    python extract_gem5.py results.txt output.csv")
        sys.exit(1)

    results = parse_results(sys.argv[1])
    write_csv(results, sys.argv[2])

    print(f"Wrote {sys.argv[2]}")
