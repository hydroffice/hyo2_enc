import pyximport

pyximport.install()

import random
from hyo2.enc.lib.s57.s57 import S57


def run():
    test_enc = "C:/code/hyo/qc2/enc/tests/created/pyBLUE_NOTES.000"
    geo2notes = [[], [], []]
    for i in range(1000):
        geo2notes[0].append(33.0 + random.uniform(1, 10))
        geo2notes[1].append(-23.4543 + random.uniform(1, 10))
        geo2notes[2].append('test_%s' % i)
    print(geo2notes)

    s57 = S57()
    s57.create_blue_notes_file(filename=test_enc, geo2notes=geo2notes)


run()

