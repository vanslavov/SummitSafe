"""Save SummitSafe USB-serial [DATA] messages as CSV-formatted .txt files."""

import csv
import math
import re
from datetime import datetime
from pathlib import Path

import serial  # Install with: py -m pip install pyserial

# Change this if Arduino IDE shows a different COM port.
SERIAL_PORT = "COM4"
BAUD_RATE = 115200

# A .txt extension is intentional. Its contents are already CSV-formatted.
OUTPUT_FOLDER = Path(__file__).resolve().parent / "sensor_logs"

# Matches the name=value pairs printed by SummitSafe's current main.cpp.
VALUE_PATTERN = re.compile(r"\b(t|Temp|X|Y|Z|RED|IR)=(N/A|[-+]?\d+(?:\.\d+)?)")
REQUIRED_FIELDS = ("t", "Temp", "X", "Y", "Z", "RED", "IR")


def cell(value):
    """Use an empty CSV cell for unavailable measurements."""
    return "" if value == "N/A" else value


def parse_data_line(line):
    """Return an Excel-friendly row, or None if the line is incomplete."""
    if not line.startswith("[DATA]"):
        return None

    values = dict(VALUE_PATTERN.findall(line))
    if not all(key in values for key in REQUIRED_FIELDS):
        return None

    timestamp_ms = int(values["t"])

    # Acceleration magnitude is useful for motion/orientation plots.
    acceleration_magnitude = ""
    if all(values[k] != "N/A" for k in ("X", "Y", "Z")):
        x, y, z = (float(values[k]) for k in ("X", "Y", "Z"))
        acceleration_magnitude = f"{math.sqrt(x*x + y*y + z*z):.4f}"

    return [
        timestamp_ms,
        f"{timestamp_ms / 1000:.3f}",
        cell(values["Temp"]),
        cell(values["X"]),
        cell(values["Y"]),
        cell(values["Z"]),
        acceleration_magnitude,
        cell(values["RED"]),
        cell(values["IR"]),
    ]


def main():
    OUTPUT_FOLDER.mkdir(exist_ok=True)
    filename = f"summitsafe_{datetime.now():%Y%m%d_%H%M%S}.txt"
    output_path = OUTPUT_FOLDER / filename
    rows_saved = 0

    try:
        # Close Arduino Serial Monitor before running this script.
        with serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1) as arduino:
            with output_path.open("w", newline="", encoding="utf-8-sig") as outfile:
                writer = csv.writer(outfile)
                writer.writerow([
                    "time_ms", "time_s", "temp_C",
                    "accel_x_g", "accel_y_g", "accel_z_g", "accel_magnitude_g",
                    "red_raw", "ir_raw",
                ])
                outfile.flush()

                print(f"Connected to {SERIAL_PORT} at {BAUD_RATE} baud")
                print(f"Saving to: {output_path}")
                print("Press Ctrl+C to stop and keep the file.\n")

                while True:
                    line = arduino.readline().decode("utf-8", errors="replace").strip()
                    if not line:
                        continue

                    row = parse_data_line(line)
                    if row is None:
                        # Show status and error messages without mixing them into CSV.
                        if line.startswith(("[TEMP]", "[ACCEL]", "[PULSE]", "[STATUS]", "[STATE]")):
                            print(line)
                        elif line.startswith("[DATA]"):
                            print(f"Skipped unrecognized data line: {line}")
                        continue

                    writer.writerow(row)
                    outfile.flush()  # Preserve data even if recording stops unexpectedly.
                    rows_saved += 1

                    if rows_saved % 20 == 0:
                        print(f"Saved {rows_saved} rows (latest t={row[1]} s)")

    except KeyboardInterrupt:
        print("\nRecording stopped by user.")
    except serial.SerialException as exc:
        print(f"\nCould not access {SERIAL_PORT}: {exc}")
        print("Check the COM port and close Arduino Serial Monitor/Plotter.")
    finally:
        print(f"Rows saved: {rows_saved}")
        if rows_saved:
            print(f"File saved: {output_path}")


if __name__ == "__main__":
    main()
