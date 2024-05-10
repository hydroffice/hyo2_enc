import pyximport

pyximport.install()

from hyo2.enc.lib.s57.s57 import Geo2, Geo3


#  @profile
def run():
    geo2 = Geo2()
    print(geo2)

    geo3 = Geo3()
    print(geo3)

run()
