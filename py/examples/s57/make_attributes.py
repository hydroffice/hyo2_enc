from __future__ import absolute_import, division, print_function, unicode_literals

import os
import csv

codes = dict()
# ag_tokens = dict()

path = os.path.join(os.path.dirname(__file__), 'attributes.csv')
if not os.path.exists(path):
    raise RuntimeError('unable to retrieve agency file: %s' % path)

is_first = True
with open(path) as csvfile:
    reader = csv.reader(csvfile, delimiter=b',')
    for row in reader:
        # skip the headers
        if is_first:
            is_first = False
            continue

        codes[int(row[0])] = row[2]  # ",".join(row[2:])
        # ag_tokens[row[0]] = ",".join(row[2:])

for code in codes:
    print("ATTLs[%d] = \"%s\";" % (code, codes[code]))
