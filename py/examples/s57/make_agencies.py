from __future__ import absolute_import, division, print_function, unicode_literals

import os
import csv

ag_codes = dict()
ag_tokens = dict()

agn_path = os.path.join(os.path.dirname(__file__), 'agencies.csv')
if not os.path.exists(agn_path):
    raise RuntimeError('unable to retrieve agency file: %s' % agn_path)

is_first = True
with open(agn_path) as csvfile:
    reader = csv.reader(csvfile, delimiter=b',')
    for row in reader:
        # skip the headers
        if is_first:
            is_first = False
            continue

        ag_codes[int(row[1])] = ",".join(row[2:])
        ag_tokens[row[0]] = ",".join(row[2:])

for code in ag_codes:
    print("AGENs[%d] = \"%s\";" % (code, ag_codes[code]))
