import pyximport

pyximport.install()

from hyo2.enc.lib.s57.s57 import S57


def run():
    # test_enc = "C:/_hydroffice/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000"
    test_enc = "D:/test_data/sarscan/H12679_fake_features.000"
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
    print("S57file valid: %s\n" % s57file.is_valid)

    # inspect the read REC10
    recs = s57file.rec10s
    for rec in recs:
        print(" - [%s] %s (%s)" % (rec.code, rec.acronym, rec.label))
        print("   - attributes")
        for attr in rec.attributes:
            print("     [%s] %s (%s): %s" % (attr.code, attr.acronym, attr.name, attr.value))
        print("   - points:")
        for geo2 in rec.geo2s:
            print("     (%s, %s)" % (geo2.x, geo2.y))
        for geo3 in rec.geo3s:
            print("     (%s, %s, %s)" % (geo3.x, geo3.y, geo3.z))
        print("   - centroid: %s" % rec.centroid)

    # inspect the read REC2
    recs = s57file.rec02s
    for rec in recs:
        print("rec02:\n%s" % rec)
        print("dspm:\n%s" % rec.dspm)
        print("cscl:\n%d" % rec.dspm.cscl)

run()
