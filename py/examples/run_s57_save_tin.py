import pyximport

pyximport.install()

import random
from hyo2.enc.lib.s57.s57 import S57


def run():
    test_enc = "C:/code/hyo/basics/enc/tests/created/pyTIN.000"
    geo2edges_a = [[], []]
    geo2edges_b = [[], []]

    for i in range(3):
        geo2edges_a[0].append(33.0 + random.uniform(1, 10))
        geo2edges_a[1].append(24.0 + random.uniform(1, 10))

    geo2edges_b[0].append(geo2edges_a[0][1])
    geo2edges_b[1].append(geo2edges_a[1][1])

    geo2edges_b[0].append(geo2edges_a[0][2])
    geo2edges_b[1].append(geo2edges_a[1][2])

    geo2edges_b[0].append(geo2edges_a[0][0])
    geo2edges_b[1].append(geo2edges_a[1][0])

    print(geo2edges_a)
    print(geo2edges_b)

    s57 = S57()
    s57.create_tin_file(filename=test_enc, geo2edges_a=geo2edges_a, geo2edges_b=geo2edges_b)

run()
