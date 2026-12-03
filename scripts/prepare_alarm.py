import csv
import re
from pathlib import Path

data_dir = Path(__file__).resolve().parents[1] / "data"
raw_dir = data_dir / "alarm" / "raw"

bif = (raw_dir / "alarm.bif").read_text(encoding="utf-8")
csv_path = raw_dir / "alarm.csv"

variable_pattern = (
    r"variable\s+(\w+)\s*\{\s*type\s+discrete\s*"
    r"\[\s*(\d+)\s*\]\s*\{([^}]+)\}"
)
states = {} 
for name, cardinality, labels in re.findall(variable_pattern, bif):
    values = [label.strip() for label in labels.split(",")]
    if name in states or len(set(values)) != len(values) or "" in values:
        raise SystemExit(f"Invalid variable or states in BIF: {name}")
    if len(values) != int(cardinality) or len(values) not in (2, 3, 4):
        raise SystemExit(f"Invalid cardinality in BIF: {name}")
    states[name] = values

probability_pattern = r"probability\s*\(\s*(\w+)\s*(?:\|\s*([^)]*))?\)"
arcs = []
for child, parents in re.findall(probability_pattern, bif):
    if parents:
        for parent in parents.split(","):
            arcs.append((parent.strip(), child))

if len(states) != 37 or len(arcs) != 46 or len(set(arcs)) != 46:
    raise SystemExit("Expected 37 variables and 46 distinct arcs in the ALARM BIF.")
if any(parent not in states or child not in states for parent, child in arcs):
    raise SystemExit("The BIF contains an arc with an unknown variable.")

with (raw_dir / "alarm.csv").open(encoding="utf-8-sig", newline="") as sample:
    reader = csv.reader(sample, strict=True)
    header = next(reader, [])
    if len(header) != len(states) or set(header) != set(states):
        raise SystemExit("Sample columns must match the 37 BIF variables.")

    count = 0
    for row in reader:
        if len(row) != len(header):
            raise SystemExit(f"Line {reader.line_num}: incorrect number of fields.")
        # Check that every cell value is a valid state for its corresponding variable
        for name, value in zip(header, row):
            if value not in states[name]:
                raise SystemExit(f"Line {reader.line_num}, column {name}: invalid state {value!r}.")
        count += 1

if count != 5000:
    raise SystemExit(f"Expected 5000 records, found {count}.")

with (data_dir / "alarm_states.csv").open("w", encoding="utf-8", newline="") as output:
    writer = csv.writer(output)
    writer.writerow(["variable_id", "variable", "state_id", "state"])
    for variable_id, (name, values) in enumerate(states.items()):
        for state_id, value in enumerate(values):
            writer.writerow([variable_id, name, state_id, value])

with (data_dir / "alarm_arcs.csv").open("w", encoding="utf-8", newline="") as output:
    writer = csv.writer(output)
    writer.writerow(["parent", "child"])
    writer.writerows(arcs)

print(f"ALARM validated: {count} records, {len(states)} variables, {len(arcs)} arcs.")