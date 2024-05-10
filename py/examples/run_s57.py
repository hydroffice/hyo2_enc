import pyximport

pyximport.install()

from hyo2.enc.lib.s57.s57 import S57


def test_iso():
    test_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000"
    s57 = S57()

    # set the file to open
    s57.set_input_filename(test_enc)
    file_from_s57 = s57.input_filename()
    print("file: %s" % file_from_s57)

    # read and parse the content
    s57.read()
    print("size: %s" % s57.input_blob_size())
    print("parsed")

    # inspect the read S57File
    s57file = s57.input_s57file
    print("%s" % s57file)
    print("is valid: %s\n" % s57file.is_valid)

    # inspect the read REC1
    rec01s = s57file.rec01s
    for rec in rec01s:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

    # inspect the read REC2
    rec02s = s57file.rec02s
    for rec in rec02s:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

    # inspect the read REC10
    rec10s = s57file.rec10s
    for rec in rec10s[:2]:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

    # inspect the read REC11
    rec11s = s57file.rec11s
    for rec in rec11s[:2]:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

    # inspect the read REC12
    rec12s = s57file.rec12s
    for rec in rec12s[:2]:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

    # inspect the read REC13
    rec13s = s57file.rec13s
    for rec in rec13s[:2]:
        print("%s" % rec)
        print("is valid: %s" % rec.is_valid)

test_iso()
