import pyximport

pyximport.install()

import numpy as np
import random
from hyo2.enc.lib.s57.s57 import S57


#  @profile
def run():
    list_of_list = True

    test_enc = "C:/code/hyo/qc2/enc/tests/created/pySOUNDINGS.000"

    if list_of_list:

        flagged = [[], [], []]
        for i in range(1000):
            flagged[0].append(33.0 + random.uniform(1, 10))
            flagged[1].append(-23.4543 + random.uniform(1, 10))
            flagged[2].append(233.3 + random.uniform(0, 100))
        print(flagged)

    else:

        lonlat = np.zeros((1000, 3), np.float64)
        for i in range(lonlat.shape[0]):
            lonlat[i][0] = 33.0 + random.uniform(1, 10)
            lonlat[i][1] = -23.4543 + random.uniform(1, 10)
            lonlat[i][2] = 233.3 + random.uniform(0, 100)
        flagged = lonlat.tolist()
        print(flagged)

    s57 = S57()
    s57.create_soundings_file(filename=test_enc, geo3s=flagged, list_of_list=list_of_list)


run()
