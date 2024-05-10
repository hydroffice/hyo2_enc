import pyximport

pyximport.install()

from hyo2.enc.lib.s57.s57 import S57


def run():

    test_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000"
    out_enc = "C:/code/hyo/basics/enc/tests/created/pyTRUNCATED.000"
    s57 = S57()

    # set the file to open
    s57.set_input_filename(test_enc)
    file_from_s57 = s57.input_filename()
    print("file: %s" % file_from_s57)

    # read and parse the content
    s57.read()
    print("size: %s" % s57.input_blob_size())

    s57.depth_truncate(out_enc)
    print("truncated")

run()
