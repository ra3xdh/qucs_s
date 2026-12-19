#!/usr/bin/env python3
"""Exercise the default SDTF model using ngspice (requires XSPICE support)."""

import argparse
import math
from pathlib import Path
import re
import subprocess
import tempfile


def test_sdtf_defaults(ngspice):
    source = Path(__file__).resolve().parents[1] / 'qucs/spicecomponents/SDTF.cpp'
    properties = re.findall(r'new Property\("A(?:_Line \d)?", "([^"\n]*)"',
                            source.read_text(encoding='utf-8'))
    if len(properties) != 7:
        raise ValueError('Expected seven SDTF XSPICE properties')
    model = '\n'.join(properties[1:])
    circuit = ('SDTF default regression\nV1 in 0 DC 0 AC 1\n'
               f'A1 in out {properties[0].strip()}\n{model}\n'
               'Rload out 0 1k\n.control\nac dec 10 100 1000\n'
               'wrdata result.dat mag(v(out))\nquit\n.endc\n.end\n')
    with tempfile.TemporaryDirectory() as directory:
        folder = Path(directory)
        (folder / 'case.cir').write_text(circuit, encoding='utf-8')
        result = subprocess.run([ngspice, '-b', 'case.cir'], cwd=folder,
                                capture_output=True, text=True, timeout=30)
        samples = folder / 'result.dat'
        if result.returncode or not samples.exists():
            raise AssertionError(result.stdout + result.stderr)
        rows = [list(map(float, line.split())) for line in samples.read_text().splitlines()]
        if len(rows) < 2 or any(len(row) != 2 for row in rows):
            raise AssertionError(f'Unexpected AC sample grid: {rows}')
        if not math.isclose(rows[0][0], 100) or not math.isclose(rows[-1][0], 1000):
            raise AssertionError(f'Unexpected AC endpoints: {rows[0][0]}, {rows[-1][0]}')
        for frequency, magnitude in rows:
            if not math.isfinite(magnitude) or magnitude <= 0:
                raise AssertionError(f'Invalid response: {frequency}, {magnitude}')
        print('SDTF default AC simulation passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ngspice', default='ngspice', help='Path to ngspice executable')
    test_sdtf_defaults(parser.parse_args().ngspice)
