"""Run black-box tests against a compiled copy of Library Manager."""
from pathlib import Path
import subprocess
import sys

exe = Path(sys.argv[1] if len(sys.argv) > 1 else "./library").resolve()
add = ["1", "17", "The Hobbit", "J. R. R. Tolkien"]
book = "#17 | The Hobbit | J. R. R. Tolkien | "
other = ["1", "29", "The Time Machine", "H. G. Wells"]
second = "#29 | The Time Machine | H. G. Wells | "


def check(name, entries, expected, absent=()):
    data = "\n".join(entries + ["0"]) + "\n"
    result = subprocess.run([str(exe)], input=data, text=True, capture_output=True,
                            check=True, timeout=5)
    rest = result.stdout
    for message in list(expected) + ["Goodbye."]:
        if message not in rest:
            raise AssertionError(f"{name}: missing {message!r}\n{result.stdout}")
        rest = rest.split(message, 1)[1]
    for message in absent:
        if message in result.stdout:
            raise AssertionError(f"{name}: unexpected {message!r}\n{result.stdout}")
    print("PASS", name)


check("0  Exit", [], [])
check("2  Empty catalogue", ["2"], ["Catalogue is empty."])
check("1  Add books and list both", add + other + ["2"],
      ["Book added.", "Book added.", book + "Available", second + "Available"])
check("1  Reject duplicate and zero IDs", add + ["1", "17", "1", "0", "2"],
      ["ID already in use.", "ID must be positive.", book + "Available"])
check("1  Reject blank titles and authors", ["1", "1", " ", "1", "2", "Dune", " ", "2"],
      ["cannot be blank.", "cannot be blank.", "Catalogue is empty."])
check("3  Search for one record", add + other + ["3", "29"],
      [second + "Available"], [book])
check("3  Report an unknown ID", add + ["3", "99"], ["Book not found."])
check("4  Issue only the selected book", add + other + ["4", "17", "2"],
      ["Book issued.", book + "Issued", second + "Available"])
check("4  Reject a second issue", add + ["4", "17", "4", "17", "3", "17"],
      ["Book issued.", "Already issued.", book + "Issued"])
check("5  Return and search again", add + ["4", "17", "5", "17", "3", "17"],
      ["Book issued.", "Book returned.", book + "Available"])
check("5  Reject an extra return", add + ["5", "17", "2"],
      ["Already available.", book + "Available"])
check("4/5  Leave other IDs intact", add + ["4", "88", "5", "88", "2"],
      ["Book not found.", "Book not found.", book + "Available"])
check("Menu recovery after invalid input", ["7", "x", "2"],
      ["Unknown option.", "Enter a whole number.", "Catalogue is empty."])
check("Reject a malformed loan ID", add + ["4", "17abc", "3", "17"],
      ["Enter a whole number.", book + "Available"], ["Book issued."])
check("Reject decimal choices but allow spaces", ["2.5", "  2  "],
      ["Enter a whole number.", "Catalogue is empty."])
